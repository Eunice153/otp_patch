#include "otp_patch.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
// #include <stdint.h>//伪随机数
// #include <string.h>//str伪随机数
#include "qsh.h"
#include "cpu.h"
#include "log.h"
#include "boot.h"
#include "ls_dbg.h"
#include "csi_rv32_gcc.h"
#include "core_rv32.h"

#include "ls_hal_sm4.h"
#include "ls_msp_sm4.h"
#include"reg_sha_type.h"
#include "field_manipulate.h"

#include "compile_flag.h"
#include "ls_hal_otbn_sm2.h"
#include "ls_hal_otbn_sha.h"
#include "ls_hal_otbn_ecc256.h"

#include "ls_hal_iwdgv2.h"
#include "ls_hal_trng.h"
#include "platform.h"
#include "reg_sec_pmu_rg.h"
#include "ls_hal_otp_ctrl.h"
#include "ls_msp_otp_ctrl.h"

#include "ls_msp_dwtrng.h"     /* 包含 DWTRNG 寄存器定义 */
#include "reg_sysc_sec_cpu.h"  /* 包含 SYSC_SEC_CPU 寄存器定义 */

#include "swint_call_asm.h"
#include "v2_swint_request.h"


// static bool password_status = false;

#define ACK_SUCCESS 0 //操作成功完成
#define ACK_ERR_GENERIC -1//通用错误（如硬件超时、TRNG 失败）
#define ACK_ERR_INVALID_ID -2//密钥 ID 越界或该 ID 不支持此操作
#define ACK_ERR_NO_PERMISSION -3//权限不足（密码未校验或校验失败)
#define ACK_ERR_DECRYPT_FAIL -4//解密失败（密文损坏或私钥不匹配）
// #define ACK_ERR_NO_PUBKEY -5//外部公钥未加载（针对导出操作）
#define ACK_ERR_OTP -6//OTP被破坏
#define ACK_SLOT_EXISTED -7//密码或密钥已经存在
#define ACK_SLOT_NO_SET -8//密码或密钥未设置、没有有效数据

#define SM4_BLOCK_SIZE     (0x10)
#define SM2_OVERHEAD       (0x60)
#define SM2_MAX_ENCRYPT    (0xFF)
#define SM2_MAX_DECRYPT    (0x40)
#define OTP_BASE           0x280
#define OTP_PWD_ADDR       (OTP_BASE + 0x00)        // 0x280-0x2A0：hash 32B + flag 1B
#define OTP_SM2_DEC_ADDR   (OTP_PWD_ADDR + 33)      // 0x280 + 32 + 1 = 0x2A1
#define OTP_SM2_SIGN_ADDR  (OTP_SM2_DEC_ADDR + 37)  // 0x2A1 + 32 + 4 + 1 = 0x2C6
#define OTP_SM4_KEY_ADDR   (OTP_SM2_SIGN_ADDR + 37) // 0x2C6 + 32 + 4 + 1 = 0x2EB
/* 密钥区 0x280~0x2FF，代码源偏移 0x300（运行时仍 0x1013f14e）；代码最大 0xD00(3328B)，镜像大小见构建报告 */
/* SM4 缓冲区最后一个字节是 SRAM 槽状态，不属于密钥。 */
static struct {
	_Alignas(uint32_t) uint8_t otp_sm2_dec[32];              // ID 0 0x2A1-0x2C0
	_Alignas(uint32_t) uint8_t otp_sm2_sign[32];             // ID 1 0x2C6-0x2E5
	_Alignas(uint32_t) uint8_t otp_sm4[SM4_BLOCK_SIZE + 1];  // ID 2 0x2EB-0x2FA（槽到 0x2FF）
	_Alignas(uint32_t) uint8_t tmp_sm2_dec[32];              // ID 3
	_Alignas(uint32_t) uint8_t tmp_sm2_sign[32];             // ID 4
	_Alignas(uint32_t) uint8_t tmp_sm4[SM4_BLOCK_SIZE + 1];  // ID 5
	_Alignas(uint32_t) uint8_t pubkey[64];                   // ID 6
} key_buffers;

/* 密钥映射表：将 key_id_x 映射到物理地址 */
_Static_assert(sizeof(key_buffers) <= 0x100, "key offsets must fit in a byte");
static const uint8_t key_offset[] = {
	[IDx_OTP_SM2_DEC] = offsetof(__typeof__(key_buffers), otp_sm2_dec),
	[IDx_OTP_SM2_SIGN] = offsetof(__typeof__(key_buffers), otp_sm2_sign),
	[IDx_OTP_SM4] = offsetof(__typeof__(key_buffers), otp_sm4),
	[IDx_TMP_SM2_DEC] = offsetof(__typeof__(key_buffers), tmp_sm2_dec),
	[IDx_TMP_SM2_SIGN] = offsetof(__typeof__(key_buffers), tmp_sm2_sign),
	[IDx_TMP_SM4] = offsetof(__typeof__(key_buffers), tmp_sm4),
	[IDx_LOAD_PUBKEY] = offsetof(__typeof__(key_buffers), pubkey),
};

__attribute__((noipa))
static uint8_t *key_buffer(key_id_x id)
{
	return (uint8_t *)&key_buffers + key_offset[id];
}


/**
 * @brief 通用 SM3 哈希封装函数
 * @param data 输入数据指针
 * @param len  数据长度
 * @param out_hash 输出 32 字节哈希值
 */
int SM3_cal(const uint8_t *data, uint32_t len, uint8_t *out_hash)
{
    HAL_OTBN_SM3_Init(); // 确保每次计算从初始向量开始
    HAL_OTBN_SM3_Update((uint8_t *)data, len);
    HAL_OTBN_SM3_Final(out_hash);
    return ACK_SUCCESS;
}

#ifndef CO_BIT
#define CO_BIT(pos) (1UL << (pos))
#endif

#define CMD_GEN_NOISE    0x1/* 采熵/自播种 */
#define CMD_CREATE_STATE 0x3/* 实例化状态 */
#define CMD_GEN_RANDOM   0x6/* 生成 128 bit 到 RANDx */
#define CMD_ADVANCE_STATE 0x7/* 收尾推进状态（结束一次 Generate ） */

void HAL_TRNG_MSP_Init(void)
{
	SYSC_SEC_CPU->PD_CPU_CLKG[1] = SYSC_SEC_CPU_CLKG_CLR_NIST_TRNG_MASK;
	SYSC_SEC_CPU->PD_CPU_SRST[1] = SYSC_SEC_CPU_SRST_CLR_NIST_TRNG_MASK;
	SYSC_SEC_CPU->PD_CPU_SRST[1] = SYSC_SEC_CPU_SRST_SET_NIST_TRNG_MASK;
	SYSC_SEC_CPU->PD_CPU_CLKG[1] = SYSC_SEC_CPU_CLKG_SET_NIST_TRNG_MASK;
}

/* 每段最多轮询 62500 次。当前板上约 45–50 ms（25 MHz）。 */
#define TRNG_POLL_LIMIT 0xF424

static bool send_cmd(uint8_t cmd)
{
	uint32_t limit = TRNG_POLL_LIMIT;

	while (DWTRNG->STAT & CO_BIT(31))
		if (--limit == 0)
			return false;
	DWTRNG->CTRL = cmd;
	limit = TRNG_POLL_LIMIT;
	while (!(DWTRNG->ISTAT & CO_BIT(4)))
		if (--limit == 0)
			return false;
	DWTRNG->ISTAT = CO_BIT(4);
	return true;
}

static void trng_clear(void *buffer, size_t len)
{
	volatile uint8_t *bytes = buffer;

	while (len--)
		*bytes++ = 0;
}

int trng_derive_key(uint8_t *derived_key, size_t key_len)
{
	uint32_t rand[4];
	size_t offset;
	int ret = ACK_ERR_GENERIC;

	if (derived_key == NULL || (key_len != 16 && key_len != 32))
		return ACK_ERR_INVALID_ID;

	// 使能 TRNG 时钟并复位
	HAL_TRNG_MSP_Init();
	// 初始化 TRNG 状态机
	if (!send_cmd(CMD_GEN_NOISE) || !send_cmd(CMD_CREATE_STATE))
		goto out;

	for (offset = 0; offset < key_len; offset += sizeof(rand)) {
		if (!send_cmd(CMD_GEN_RANDOM))
			goto out;
		rand[0] = DWTRNG->RAND[0];
		rand[1] = DWTRNG->RAND[1];
		rand[2] = DWTRNG->RAND[2];
		rand[3] = DWTRNG->RAND[3];
		if (!send_cmd(CMD_ADVANCE_STATE))
			goto out;
		memcpy(derived_key + offset, rand, sizeof(rand));
	}
	ret = ACK_SUCCESS;

out:
	trng_clear(rand, sizeof(rand));
	if (ret != ACK_SUCCESS)
		trng_clear(derived_key, key_len);
	// 关闭 TRNG 时钟
	SYSC_SEC_CPU->PD_CPU_CLKG[1] = SYSC_SEC_CPU_CLKG_CLR_NIST_TRNG_MASK;
	return ret;
}

__attribute__((noinline))
static int write_otp_record(uint32_t address, uint8_t *data, uint32_t size)
{
	uint8_t marker = 0;

	if (HAL_OTP_Write(address, data, size) == HAL_OK &&
	    HAL_OTP_Write(address + size, &marker, 1) == HAL_OK)
		return ACK_SUCCESS;
	return ACK_ERR_GENERIC;
}

typedef enum {
	PWD_OP_SET = 0,
	PWD_OP_CHECK = 1,
} pwd_op_t;

/**
 * @brief 内部统一处理：设置密码 / 校验密码
 * @param input_password_str 输入密码字符串
 * @param op PWD_OP_SET 或 PWD_OP_CHECK
 * @return
 */
static int Password_op(const char *password, pwd_op_t op)
{
	uint8_t hash[64];
	uint32_t len = 0;
	int ret = ACK_ERR_GENERIC;

	if (!password)
		return ACK_ERR_INVALID_ID;
	while (password[len] != '\0')
		if (++len == 33)
			return ACK_ERR_INVALID_ID;
	if (len < 12)
		return ACK_ERR_INVALID_ID;
	uint8_t lock_flag = 0xFF;
	if (HAL_OTP_Read(OTP_PWD_ADDR + 0x20, &lock_flag, 1) != 0)
		return ACK_ERR_GENERIC;
	if (lock_flag != 0xFF && lock_flag != 0)
		return ACK_ERR_OTP;
	if (op == PWD_OP_SET ? lock_flag == 0 : lock_flag == 0xFF)
		return op == PWD_OP_SET ? ACK_SLOT_EXISTED : ACK_SLOT_NO_SET;
	SM3_cal((const uint8_t *)password, len, hash);
	if (op == PWD_OP_SET) {
		ret = write_otp_record(OTP_PWD_ADDR, hash, 32);
	} else if (HAL_OTP_Read(OTP_PWD_ADDR, (hash + 32), 32) == 0) {
		ret = memcmp(hash, (hash + 32), 32) == 0 ?
			ACK_SUCCESS : ACK_ERR_NO_PERMISSION;
	}
	trng_clear(hash, sizeof(hash));
	return ret;
}

/**
 * @brief Set_password: 设置用户密码
 */
int Set_password(const char *input_password_str)
{
	return Password_op(input_password_str, PWD_OP_SET);
}

/**
 * @brief Check_password: 校验用户密码
 */
int Check_password(const char *input_password_str)
{
	return Password_op(input_password_str, PWD_OP_CHECK);
}

/**
 * @brief GenerateKey: 通过随机数生成密钥并填充到相应的逻辑数组中
 * @param id 目标 ID (支持IDx_TMP_SM2_DEC、IDx_TMP_SM2_SIGN、IDx_TMP_SM4)
 * @return
 */
static uint32_t key_len_for_slot(key_id_x id);

int GenerateKey(key_id_x id)
{
	size_t key_len;
	int32_t ret;

	// 范围校验：GenerateKey 仅允许生成临时密钥 (3, 4, 5)
	// OTP 固化密钥 (0, 1, 2) 只能由系统初始化加载，不能被随机数覆盖
	if (id < IDx_TMP_SM2_DEC || id > IDx_TMP_SM4) {
		return ACK_ERR_INVALID_ID;
	}

	// 长度判定
	// ID 5 (TMP_SM4_KEY) 为 16 字节
	// ID 3/4 (TMP_SM2_DEC/SIGN) 为 32 字节私钥
	key_len = key_len_for_slot(id);

	// 直接填充对应的数组
	// key_buffer(id) 指的是 key_buffers.tmp_sm2_dec 这样的
	ret = trng_derive_key(key_buffer(id), key_len);
	if (id == IDx_TMP_SM4)
		key_buffers.tmp_sm4[SM4_BLOCK_SIZE] = (ret == ACK_SUCCESS);

	// if (ret == 0) {
	// 	LOG_I("Success! Key ID %d (Array: %s) generated successfully.",
	// 	id, (id == 5) ? "TMP_SM4_KEY" : "TMP_SM2_KEY");
	// }else {
	// 	LOG_E("Failed! Key ID %d generation failed (array: %s).",
	// 	id, (id == 5) ? "TMP_SM4_KEY" : "TMP_SM2_KEY");
	// }

	return ret;
}

static const uint16_t otp_slot_addr[] = {
	[IDx_OTP_SM2_DEC] = OTP_SM2_DEC_ADDR,
	[IDx_OTP_SM2_SIGN] = OTP_SM2_SIGN_ADDR,
	[IDx_OTP_SM4] = OTP_SM4_KEY_ADDR,
};

/**
 * @brief StoreKey: 将 TMP 数组下载到otp
 * @param id 源 ID (必须是 IDx_TMP_SM2_DEC, IDx_TMP_SM2_SIGN, 或 IDx_TMP_SM4)
 *	  input_password 传入的密码
 * @return
 */
__attribute__((noipa))
static uint32_t key_len_for_slot(key_id_x id)
{
	return id == IDx_OTP_SM4 || id == IDx_TMP_SM4 ? 0x10 : 0x20;
}

int StoreKey(key_id_x id, const char *password)
{
	uint8_t record[64], flag;
	uint32_t address, len;
	int ret = ACK_ERR_GENERIC;

	if (Check_password(password) != ACK_SUCCESS)
		return ACK_ERR_NO_PERMISSION;
	if (id < IDx_TMP_SM2_DEC || id > IDx_TMP_SM4)
		return ACK_ERR_INVALID_ID;
	address = otp_slot_addr[id - IDx_TMP_SM2_DEC];
	len = key_len_for_slot(id);
	if (HAL_OTP_Read(address + len + 4, &flag, 1) != HAL_OK)
		return ACK_ERR_GENERIC;
	if (flag != 0xFF)
		return flag == 0 ? ACK_SLOT_EXISTED : ACK_ERR_OTP;
	memcpy(record, key_buffer(id), len);
	SM3_cal(record, len, record + len);
	ret = write_otp_record(address, record, len + 4);
	trng_clear(record, sizeof(record));
	return ret;
}

int Load_sram_otp(key_id_x id, const char *password)
{
	_Alignas(uint32_t) uint8_t record[40], digest[32];
	uint32_t len;
	int ret;

	if (Check_password(password) != ACK_SUCCESS)
		return ACK_ERR_NO_PERMISSION;
	if ((unsigned)id > IDx_OTP_SM4)
		return ACK_ERR_INVALID_ID;
	len = key_len_for_slot(id);
	if (id == IDx_OTP_SM4)
		key_buffers.otp_sm4[SM4_BLOCK_SIZE] = 0;
	ret = ACK_ERR_GENERIC;
	if (HAL_OTP_Read(otp_slot_addr[id], record, len + 5) != HAL_OK)
		goto out;
	ret = ACK_SLOT_NO_SET;
	if (record[len + 4] == 0xFF)
		goto out;
	ret = ACK_ERR_OTP;
	if (record[len + 4] != 0)
		goto out;
	SM3_cal(record, len, digest);
	if (memcmp(record + len, digest, 4))
		goto out;
	memcpy(key_buffer(id), record, len);
	if (id == IDx_OTP_SM4)
		key_buffers.otp_sm4[SM4_BLOCK_SIZE] = 1;
	ret = ACK_SUCCESS;
out:
	if (ret != ACK_SUCCESS)
		trng_clear(key_buffer(id), len);
	trng_clear(record, sizeof(record));
	trng_clear(digest, sizeof(digest));
	return ret;
}

int DestroyKey(key_id_x id, const char *password)
{
	uint8_t flag;
	uint32_t address, len;

	if ((unsigned)id > IDx_TMP_SM4)
		return ACK_ERR_INVALID_ID;
	if (Check_password(password) != ACK_SUCCESS)
		return ACK_ERR_NO_PERMISSION;
	len = key_len_for_slot(id);
	if (id <= IDx_OTP_SM4) {
		address = otp_slot_addr[id];
		if (HAL_OTP_Read(address + len + 4, &flag, 1) != HAL_OK)
			return ACK_ERR_GENERIC;
		if (flag == 0xFF)
			return ACK_SLOT_NO_SET;
		if (flag != 0)
			return ACK_ERR_OTP;
		uint8_t zero_buf[36] = {0};
		if (HAL_OTP_Write(address, zero_buf, len + 4) != HAL_OK)
			return ACK_ERR_GENERIC;
	}
	trng_clear(key_buffer(id), len + (len == SM4_BLOCK_SIZE));
	return ACK_SUCCESS;
}

/* --- 局部辅助函数，绕过 ROM static 限制 --- */
static void copy_reverse(uint8_t *dest, const uint8_t *src, uint32_t length)
{
	uint32_t i;

	for (i = 0; i < length; i++)
	{
		dest[i] = src[length - i - 1];
	}
}

/**
 * @brief 检查 key_buffer(id) 指向的数组是否已填充有效数据
 */
static int is_key_empty(const uint8_t *key, uint32_t len)
{
	uint32_t i;

	// 检查 len 长度
	for (i = 0; i < len; i++) {
		if ((key[i] != 0)&&(key[i] != 0xFF)) return ACK_SUCCESS; // 不为空
	}
	return ACK_SLOT_NO_SET; // 全为空
}

/**
 * @brief GetPubKey: 根据相应槽位的私钥导出对应的公钥。
 * @param id 源 ID (必须是 IDx_OTP_SM2_DEC, IDx_OTP_SM2_SIGN, 或 IDx_TMP_SM2_DEC，IDx_TMP_SM2_SIGN)
 *	pubkey 输出的公钥结果
 * @return
 */
int GetPubKey(key_id_x id, uint8_t *pubkey)
{
	uint8_t *src_priv_key = NULL;
	_Alignas(uint32_t) uint8_t priv_reversed[32];
	//定义局部变量存储处理后的基点坐标
	_Alignas(uint32_t) uint8_t Gx[32], Gy[32];
	struct HAL_OTBN_ECC256_ScalarMult_Param scalar_p;

	if ((unsigned)id > IDx_TMP_SM2_SIGN || id == IDx_OTP_SM4)
		return ACK_ERR_INVALID_ID;
	src_priv_key = key_buffer(id);
	if((is_key_empty(src_priv_key,32))!=ACK_SUCCESS)   return ACK_SLOT_NO_SET;

	// HAL_OTBN_Init();
	// 反转私钥 (大端 -> 小端)
	copy_reverse(priv_reversed, src_priv_key, 32);

	//从 SM2_G 提取基点并处理 (参考 boot_sm2_encrypt 逻辑)
	copy_reverse(Gx, SM2_G, 32); // OTBN 硬件需要小端基点
	copy_reverse(Gy, SM2_G + 32, 32);

	//设置硬件参数
	scalar_p.scalar   = (uint32_t *)priv_reversed;
	scalar_p.point_x  = (uint32_t *)Gx;
	scalar_p.point_y  = (uint32_t *)Gy;
	scalar_p.result_x = (uint32_t *)Gx;
	scalar_p.result_y = (uint32_t *)Gy;

	//执行计算
	HAL_OTBN_ECC256_ScalarMult_Polling(HAL_OTBN_ECC256_CURVE_SM2, &scalar_p);
	trng_clear(priv_reversed, sizeof(priv_reversed));

	//将结果反转回标准大端格式给应用层
	copy_reverse(pubkey, Gx, 32);
	copy_reverse(pubkey + 32, Gy, 32);

	return ACK_SUCCESS;
}

/**
 * @brief LoadPublicKey: 加载外部公钥到指定的存储区域
 * @param pubkey 指向 64 字节外部公钥的指针 (X 32字节 + Y 32字节)
 * @return
 */
static bool valid_sm2_point(const uint8_t *pubkey)
{
	uint32_t x[8], y[8];

	if (!pubkey)
		return false;
	copy_reverse((uint8_t *)x, pubkey, 32);
	copy_reverse((uint8_t *)y, pubkey + 32, 32);
	HAL_OTBN_Init();
	return HAL_OTBN_SM2_ValidPoint_Polling_v2((uint8_t *)x, (uint8_t *)y);
}

int LoadPublicKey(uint8_t *pubkey, size_t pubkey_len)
{
	uint8_t *dest;

	if (pubkey_len != 64 || !valid_sm2_point(pubkey))
		return ACK_ERR_INVALID_ID;

	//获取存储公钥的物理地址 (IDx_LOAD_PUBKEY)
	dest = key_buffers.pubkey;

	// 拷贝公钥数据 (SM2 公钥固定为 64 字节)
	memcpy(dest, pubkey, 64);


	return ACK_SUCCESS;
}


/**
 * @brief ExportKey:     使用ID6外部公钥加密导出内部 TMP 密钥即将TMP_KEY用LOAD_PUBKEY加密导出
 * @param id             待导出的 ID (支持 IDx_OTP_SM4,IDx_TMP_SM2_DEC, IDx_TMP_SM2_SIGN, IDx_TMP_SM4)
 * @param input_password 调用者传入的 4 字节口令
 * @param ciphertext     输出密文
 * @param standard_mode     0旧国标；1新国标
 * @return 0: 成功; -2: ID 非法; -3: 密码错误; -5: 公钥未加载; -1: 硬件/TRNG 错误
 */
int ExportKey(key_id_x id, uint8_t *ciphertext,bool standard_mode, size_t capacity, const char *password)
{
	uint32_t key_len;
	uint8_t random_k[32];
	uint8_t *plain_key_source;
	uint8_t *wrap_pub_key;
	int ret;

	//导出策略与长度判定
	if (id < IDx_OTP_SM4 || id > IDx_TMP_SM4) {
		return ACK_ERR_INVALID_ID;
	}

	key_len = key_len_for_slot(id);
	if (capacity < SM2_OVERHEAD + key_len)
		return ACK_ERR_INVALID_ID;
	if (id == IDx_OTP_SM4) {
		ret = Load_sram_otp(id, password);
		if (ret != ACK_SUCCESS)
			return ret;
	}

	// 准备资源
	plain_key_source = key_buffer(id);
	wrap_pub_key = key_buffers.pubkey;

	// 检查 ID 6 槽位是否加载了外部公钥
	if((is_key_empty(plain_key_source, key_len))!=ACK_SUCCESS)return ACK_SLOT_NO_SET;
	if((is_key_empty(wrap_pub_key, 64))!=ACK_SUCCESS)return ACK_SLOT_NO_SET;

	//生成随机数 k
	ret = trng_derive_key(random_k, 32);
	if (ret != 0) {return ACK_ERR_GENERIC;}

	// 调用 SM2 算法接口
	ret = (int32_t)boot_sm2_encrypt(plain_key_source, ciphertext, key_len, random_k, wrap_pub_key, standard_mode);

	if (ret == 1) {
		ret = ACK_SUCCESS;
	} else {
		ret = ACK_ERR_GENERIC;
	}

	// 清理现场
	memset(random_k, 0, 32);     // 抹除敏感随机数

	return ret;
}

/**
 * @brief ImportKey: 使用内部 ID 0/1 私钥解密外部密文包，并存入指定 TMP 槽位
 * @param target_id      解密数据注入目标槽位 ID (IDx_TMP_SM2_DEC, IDx_TMP_SM2_SIGN, IDx_TMP_SM4)
 * @param decryption_id  使用ID解密 (IDx_OTP_SM2_DEC,IDx_OTP_SM2_SIGN)
 * @param ciphertext     输入的加密密钥包
 * @param standard_mode  旧国标0，新国标1
 * @return 0: 成功; -2: 目标 ID 非法; -3: 密码错误; -4: 解密失败;
 */
int ImportKey(key_id_x target_id,key_id_x decryption_id, uint8_t *ciphertext, bool standard_mode, size_t ciphertext_len, const char *password)
{
	uint32_t key_len;
	uint8_t decrypted_plain[32];
	uint8_t *root_dec_prikey;
	int ret;

	//目标槽位合法性检查 ---
	// 仅允许导入到临时槽位 3, 4, 5
	if (target_id < IDx_TMP_SM2_DEC || target_id > IDx_TMP_SM4) {return ACK_ERR_INVALID_ID;}
	// 仅允许槽位 0,1解密
	if (decryption_id < IDx_OTP_SM2_DEC || decryption_id > IDx_OTP_SM2_SIGN) {return ACK_ERR_INVALID_ID;}

	//确定预期解密长度 ---
	// SM4 槽位需要 16 字节明文，SM2 槽位需要 32 字节明文
	key_len = key_len_for_slot(target_id);
	if (ciphertext_len != SM2_OVERHEAD + key_len)
		return ACK_ERR_INVALID_ID;

	// 准备解密密钥 ---
	// 根据设计，统一使用 ID 0/1 (OTP_SM2_DEC_KEY/IDx_OTP_SM2_SIGN) 进行拆包
	ret = Load_sram_otp(decryption_id, password);
	if (ret != ACK_SUCCESS)
		return ret;
	root_dec_prikey = key_buffer(decryption_id);
	if((is_key_empty(root_dec_prikey, 32))!=ACK_SUCCESS)return ACK_SLOT_NO_SET;

	// 临时缓冲区，解密成功后再写入槽位

	ret = boot_sm2_decrypt(ciphertext, decrypted_plain, key_len, root_dec_prikey, standard_mode);

	if (ret) {
		// 注入槽位
		// 将解密出的明文密钥存入对应的物理存储空间
		memcpy(key_buffer(target_id), decrypted_plain, key_len);
		if (target_id == IDx_TMP_SM4)
			key_buffers.tmp_sm4[SM4_BLOCK_SIZE] = 1;
		ret = ACK_SUCCESS;
	} else {
		ret = ACK_ERR_INVALID_ID;
	}

	//清理现场
	trng_clear(decrypted_plain, sizeof(decrypted_plain)); // 抹除栈上的明文碎片

	return ret;
}

/**
 * @brief sm2_encrypt: SM2加密
 * @param public_key     公钥
 * @param plaintext      明文
 * @param pt_len         明文长度
 * @param ciphertext     密文
 * @param ct_len         密文长度
 * @param random_num         随机数
 * @param standard_mode  旧国标0，新国标1
 * @return
 */
int SM2_encrypt(const uint8_t *public_key,const uint8_t *plaintext, size_t pt_len,
		uint8_t *ciphertext,size_t ct_len,uint8_t *random_num,bool standard_mode)
{
	if (!pt_len ||
	    pt_len > SM2_MAX_ENCRYPT || ct_len < SM2_OVERHEAD + pt_len ||
	    !valid_sm2_point(public_key))
		return ACK_ERR_INVALID_ID;
	if (!boot_sm2_encrypt((uint8_t *)plaintext, ciphertext, pt_len, random_num, (uint8_t *)public_key, standard_mode))
	{
		return ACK_ERR_GENERIC;
	}
	return ACK_SUCCESS;
	// bool boot_sm2_encrypt(uint8_t *plaintext, uint8_t *ciphertext, uint32_t klen,
	// 	 uint8_t *random_num, uint8_t *public_key, standard_mode);
}

/**
 * @brief SM2 非对称解密接口
 * * @param key_id        密钥索引：仅支持 KEYID_0 (OTP_SM2_DEC_KEY) 或 KEYID_3 (TMP_SM2_DEC_KEY)
 * @param ciphertext    指向待解密的密文缓冲区指针
 * @param ct_len        密文数据的字节长度
 * @param plaintext     指向存储解密后明文的结果缓冲区
 * @param pt_len        期望输出的明文长度（或明文缓冲区大小）
 * @param standard_mode 旧国标0，新国标1
 * * @return int          0: 成功; -1: 无效的 KEYID或 参数; -2: 硬件解密执行失败
 */
int SM2_decrypt(key_id_x id, const uint8_t *ciphertext, size_t ct_len,
            uint8_t *plaintext, size_t pt_len, bool standard_mode)
{
	uint8_t *pri_key;

	if (id != IDx_OTP_SM2_DEC && id != IDx_TMP_SM2_DEC) {return ACK_ERR_INVALID_ID;}

	// 参数基础校验
	if (!pt_len || pt_len > SM2_MAX_DECRYPT ||
	    ct_len != SM2_OVERHEAD + pt_len)
		return ACK_ERR_INVALID_ID;

	// 直接从指针数组获取地址
	pri_key = key_buffer(id);
	if((is_key_empty(pri_key, 32))!=ACK_SUCCESS)return ACK_SLOT_NO_SET;

	//调用底层硬件解密
	if (!boot_sm2_decrypt((uint8_t *)ciphertext, plaintext, (uint32_t)pt_len,pri_key, standard_mode))
	{
		return ACK_ERR_GENERIC;
	}

	return ACK_SUCCESS;
}

/**
 * @brief SM2 签名接口
 * * @param id               密钥索引：仅支持 IDx_OTP_SM2_SIGN (1) 或 IDx_TMP_SM2_SIGN (4)
 * @param message_digest   待签名的消息摘要
 * @param k                签名随机数 (32 字节)
 * @param signature        输出缓冲区：存储签名结果 (通常为 64 字节，含 r, s)
 * * @return int             0: 成功; -1: 无效的 KEYID 或参数; -2: 硬件签名执行失败
 */
int SM2_sign(key_id_x id, const uint8_t *message_digest, const uint8_t *k, uint8_t *signature)
{
	uint8_t *pri_key;

	//权限校验：根据规范，仅 ID 1 和 ID 4 具备签名功能
	if (id != IDx_OTP_SM2_SIGN && id != IDx_TMP_SM2_SIGN) {
		return ACK_ERR_INVALID_ID;
	}

	// 基础参数校验
	if (message_digest == NULL || k == NULL || signature == NULL) {
		return ACK_ERR_INVALID_ID;
	}

	// 从映射表获取私钥物理地址
	pri_key = key_buffer(id);
	if((is_key_empty(pri_key, 32))!=ACK_SUCCESS)return ACK_SLOT_NO_SET;

	//调用底层硬件驱动函数
	if (!boot_sm2_sign(pri_key, (uint8_t *)message_digest, (uint8_t *)k, signature)) {
		return ACK_ERR_GENERIC;
	}

	return ACK_SUCCESS;
}

/**
 * @brief SM2 验签接口
 * @param id               公钥索引：通常使用 IDx_LOAD_PUBKEY (6)
 * @param message_digest   消息摘要 (32 字节)
 * @param signature        签名值 (64 字节，r + s)
 * @param sig_len          签名长度
 * @return int             0: 成功; -2: 验签失败; -1: 参数错误
 */
int SM2_verify(const uint8_t *public_key, const uint8_t *message_digest, const uint8_t *signature, size_t sig_len)
{

	if (sig_len != 64 || !valid_sm2_point(public_key)) {
		return ACK_ERR_INVALID_ID;
	}

	// 提供的底层验签逻辑
	// public_key + 0x20 分离出 X 和 Y 分量
	if (!(boot_ecc_verify(BOOT_ECC_Curve_SM2, (uint8_t *)public_key, (uint8_t *)(public_key + 0x20),
				(uint8_t *)message_digest, (uint8_t *)signature)))
	{
		return ACK_ERR_GENERIC;
	}

	return ACK_SUCCESS;
}

void SM3_init()
{
	// HAL_OTBN_Init();
	HAL_OTBN_SM3_Init();
}
void SM3_update(const uint8_t *data, size_t data_len)
{
	// HAL_OTBN_SM3_Update(data,data_len);
	HAL_OTBN_SM3_Update((uint8_t *)data, (uint32_t)data_len);
}
void SM3_final(uint8_t *digest)
{
	HAL_OTBN_SM3_Final(digest);
}


/**
 * @brief SM4-CBC 加密函数
 */
__attribute__((noinline))
static void xor_sm4_block(uint8_t *out, const uint8_t *left, const uint8_t *right)
{
	for (unsigned i = 0; i < SM4_BLOCK_SIZE; i++)
		out[i] = left[i] ^ right[i];
}

int SM4_enc_dec_process(key_id_x id, sm4_mode_t mode, sm4_op_t op,
			uint8_t *iv, uint8_t *input, uint8_t *output, uint32_t length,
			uint32_t iv_len)
{
	uint8_t feedback[16], block[16];
	uint8_t *key;
	const uint8_t *source;
	bool cbc = mode == SM4_MODE_CBC;
	bool encrypt = op == SM4_OP_ENCRYPT;
	HAL_StatusTypeDef (*crypt)(const uint8_t *, uint8_t *, uint32_t);

	if ((id != IDx_OTP_SM4 && id != IDx_TMP_SM4) ||
	    (!cbc && mode != SM4_MODE_ECB) || (!encrypt && op != SM4_OP_DECRYPT) ||
	    (cbc && iv_len != SM4_BLOCK_SIZE) ||
	    !length || length % SM4_BLOCK_SIZE)
		return ACK_ERR_INVALID_ID;
	key = key_buffer(id);
	if (!key[SM4_BLOCK_SIZE])
		return ACK_SLOT_NO_SET;
	if (HAL_SM4_KeyExpansion(key) != HAL_OK)
		return ACK_ERR_GENERIC;

	crypt = encrypt ? HAL_SM4_Encrypt : HAL_SM4_Decrypt;
	if (cbc)
		memcpy(feedback, iv, sizeof(feedback));
	for (; length; length -= SM4_BLOCK_SIZE, input += SM4_BLOCK_SIZE,
	     output += SM4_BLOCK_SIZE) {
		source = input;
		if (cbc) {
			if (encrypt)
				xor_sm4_block(block, input, feedback);
			else
				memcpy(block, input, sizeof(block));
			source = block;
		}
		if (crypt(source, output, SM4_BLOCK_SIZE) != HAL_OK)
			return ACK_ERR_GENERIC;
		if (cbc) {
			if (!encrypt)
				xor_sm4_block(output, output, feedback);
			memcpy(feedback, encrypt ? output : block, sizeof(feedback));
		}
	}
	return ACK_SUCCESS;
}

/**
 * @brief 随机数发生器自检 (外部实现)
 * 满足要求：数据量 256-bit，包含单比特、扑克、游程测试
 * @return 0: 自检通过; 其他: 错误码
 */
int Security_TRNG_SelfTest(void)
{
	uint8_t test_buf[32]; // 32字节 = 256比特
	uint8_t b;
	int n1;                    // 单比特统计
	int f[16];                 // 扑克统计 (4-bit 块频数)
	int curr_run, last_bit;
	int i, j, bit;
	uint32_t sum_sq;
	int ret;

	// 调用原函数获取 32 字节原始随机数
	ret = trng_derive_key(test_buf, 32);
	if (ret != 0) return ret;

	// 初始化统计变量
	n1 = 0;
	memset(f, 0, sizeof(f));
	curr_run = 1;
	last_bit = -1;

	// 执行三项统计分析
	for (i = 0; i < 32; i++) {
		b = test_buf[i];

		// 统计单比特和游程
		for (j = 0; j < 8; j++) {
		bit = (b >> j) & 1;

		// --- 单比特计数 ---
		n1 += bit;

		// --- 游程统计 ---
		if (bit == last_bit) {
			if (++curr_run == 0x20) {
				ret = -1;
				goto out;
			}
		} else {
			curr_run = 1;
		}
		last_bit = bit;
		}

		// --- 扑克测试统计 (将字节拆分为两个4-bit块) ---
		f[b & 0x0F]++;
		f[(b >> 4) & 0x0F]++;
	}

	// 计算扑克测试平方和 (用于评估均匀性)
	sum_sq = 0;
	for (i = 0; i < 16; i++) sum_sq += f[i] * f[i];

	// 结果判定
	// 单比特理想值 128 (允许波动); 游程禁止过长; 扑克分布需均匀
	if ((n1 <= 103 || n1 >= 153) || (sum_sq > 450)) {
		ret = -1; // 自检不合格
	}

	// 物理清理：按照安全要求，自检产生的临时数据必须清零
out:
	memset(test_buf, 0, 32);

	return ret;
}
#define SYSC_SEC_CPU_IRQN    26

#define PMP_R   (1 << 0)
#define PMP_W   (1 << 1)
#define PMP_X   (1 << 2)
#define PMP_A_NAPOT (3 << 3)   /* A=11 */
#define PMP_L   (1 << 7)
#define RAM_PMPADDR_4M  0x0407FFFF //ram起始地址0x10000000，4MB NAPOT
#define RAM_PMPADDR_2M  0x0403FFFF
#define RAM_PMPADDR_1M  0x0401FFFF
#define RAM_PMPADDR_64K  0x04001FFF //ram起始地址0x10000000，64KB NAPOT
#define Peri_PMPADDR_256M 0x11FFFFFF //外设起始地址0x40000000，256MB NAPOT
#define ISR_PMPADDR_E000  0x383FFFFF//中断覆盖 0xE000000(NAPOT)

int v2_identity_read(uint32_t address, uint8_t *identity, uint32_t size)
{
	if (size != 8 || (address != 0 && address != 0x170))
		return ACK_ERR_INVALID_ID;
	return HAL_OTP_Read(address, identity, size);
}

int v2_sm4_kat(const uint8_t *key, uint8_t *out, uint32_t size)
{
	if (size != SM4_BLOCK_SIZE)
		return ACK_ERR_INVALID_ID;
	HAL_SM4_Init();
	if (HAL_SM4_KeyExpansion(key) != HAL_OK ||
	    HAL_SM4_Encrypt(key, out, size) != HAL_OK)
		return ACK_ERR_GENERIC;
	return ACK_SUCCESS;
}


/* A range rule fits in one byte (source, argument). A 0xf high nibble
 * introduces a second byte with the comparison kind and source. Zero ends a rule list.
 */
enum { SIZE_8 = V2_REQUEST_WORDS, SIZE_16, SIZE_32, PASSWORD, SIZE_64, ONE, MAX_BULK };
enum { CHECK_RANGE, CHECK_LE, CHECK_GE, CHECK_EQ, CHECK_AUTH };
#define RULE(kind, arg, source) (0xf0 | (arg)), (((kind) << 5) | (source))
#define RANGE(arg, source) (((source) << 4) | (arg))
#define LE(arg, source) RULE(CHECK_LE, arg, source)
#define GE(arg, source) RULE(CHECK_GE, arg, source)
#define EQ(arg, source) RULE(CHECK_EQ, arg, source)
#define AUTH(arg, slot) RULE(CHECK_AUTH, arg, slot)
static const uint8_t constants[] = {0x08, 0x10, 0x20, 0x21, 0x40, 0x01};
static const uint8_t rules[] = {
	0,
	RANGE(V2_SET_PASSWORD_PASSWORD, PASSWORD), 0,
	RANGE(V2_CHECK_PASSWORD_PASSWORD, PASSWORD), 0,
	/* V2_GENERATE_KEY has no rules beyond its service checks. */
	RANGE(V2_STORE_KEY_PASSWORD, PASSWORD), 0,
	RANGE(V2_LOAD_KEY_PASSWORD, PASSWORD), 0,
	RANGE(V2_DESTROY_KEY_PASSWORD, PASSWORD), 0,
	RANGE(V2_GET_PUBLIC_KEY_PUBLIC_KEY, V2_GET_PUBLIC_KEY_CAPACITY),
	GE(V2_GET_PUBLIC_KEY_CAPACITY, SIZE_64),
	0,
	RANGE(V2_LOAD_PUBLIC_KEY_PUBLIC_KEY, V2_LOAD_PUBLIC_KEY_LENGTH), 0,
	RANGE(V2_EXPORT_KEY_CIPHERTEXT, V2_EXPORT_KEY_CAPACITY),
	RANGE(V2_EXPORT_KEY_PASSWORD, PASSWORD),
	LE(V2_EXPORT_KEY_MODE, ONE),
	0,
	RANGE(V2_IMPORT_KEY_CIPHERTEXT, V2_IMPORT_KEY_LENGTH),
	LE(V2_IMPORT_KEY_MODE, ONE),
	RANGE(V2_IMPORT_KEY_PASSWORD, PASSWORD),
	0,
	RANGE(V2_SM2_ENCRYPT_PUBLIC_KEY, SIZE_64),
	RANGE(V2_SM2_ENCRYPT_PLAINTEXT, V2_SM2_ENCRYPT_LENGTH),
	RANGE(V2_SM2_ENCRYPT_CIPHERTEXT, V2_SM2_ENCRYPT_CAPACITY),
	RANGE(V2_SM2_ENCRYPT_NONCE, SIZE_32),
	EQ(V2_SM2_ENCRYPT_PUBLIC_KEY_LENGTH, SIZE_64),
	EQ(V2_SM2_ENCRYPT_NONCE_LENGTH, SIZE_32),
	LE(V2_SM2_ENCRYPT_MODE, ONE),
	0,
	RANGE(V2_SM2_DECRYPT_CIPHERTEXT, V2_SM2_DECRYPT_CIPHERTEXT_LENGTH),
	RANGE(V2_SM2_DECRYPT_PLAINTEXT, V2_SM2_DECRYPT_CAPACITY),
	RANGE(V2_SM2_DECRYPT_PASSWORD, PASSWORD),
	LE(V2_SM2_DECRYPT_MODE, ONE),
	LE(V2_SM2_DECRYPT_LENGTH, V2_SM2_DECRYPT_CAPACITY),
	AUTH(V2_SM2_DECRYPT_PASSWORD, IDx_OTP_SM2_DEC),
	0,
	RANGE(V2_SM2_SIGN_DIGEST, SIZE_32),
	RANGE(V2_SM2_SIGN_NONCE, SIZE_32),
	RANGE(V2_SM2_SIGN_SIGNATURE, V2_SM2_SIGN_CAPACITY),
	RANGE(V2_SM2_SIGN_PASSWORD, PASSWORD),
	EQ(V2_SM2_SIGN_DIGEST_LENGTH, SIZE_32),
	GE(V2_SM2_SIGN_CAPACITY, SIZE_64),
	AUTH(V2_SM2_SIGN_PASSWORD, IDx_OTP_SM2_SIGN),
	0,
	RANGE(V2_SM2_VERIFY_PUBLIC_KEY, SIZE_64),
	RANGE(V2_SM2_VERIFY_DIGEST, SIZE_32),
	RANGE(V2_SM2_VERIFY_SIGNATURE, V2_SM2_VERIFY_SIGNATURE_LENGTH),
	EQ(V2_SM2_VERIFY_PUBLIC_KEY_LENGTH, SIZE_64),
	EQ(V2_SM2_VERIFY_DIGEST_LENGTH, SIZE_32),
	0,
	RANGE(V2_SM3_INPUT, V2_SM3_LENGTH),
	RANGE(V2_SM3_HASH, V2_SM3_CAPACITY),
	LE(V2_SM3_LENGTH, MAX_BULK),
	GE(V2_SM3_CAPACITY, SIZE_32),
	0,
	RANGE(V2_SM4_INPUT, V2_SM4_LENGTH),
	RANGE(V2_SM4_OUTPUT, V2_SM4_CAPACITY),
	RANGE(V2_SM4_IV, V2_SM4_IV_LENGTH),
	RANGE(V2_SM4_PASSWORD, PASSWORD),
	LE(V2_SM4_LENGTH, V2_SM4_CAPACITY),
	AUTH(V2_SM4_PASSWORD, IDx_OTP_SM4),
	0,
	/* V2_TRNG_SELFTEST has no arguments. */
	RANGE(V2_UID_OUTPUT, SIZE_8), 0,
	RANGE(V2_SM4_KAT_KEY, SIZE_16), RANGE(V2_SM4_KAT_OUTPUT, SIZE_16), 0,
};
static const uint8_t rule_offset[V2_OPERATION_COUNT] = {
	[V2_SET_PASSWORD] = 0x1,
	[V2_CHECK_PASSWORD] = 0x3,
	[V2_STORE_KEY] = 0x5,
	[V2_LOAD_KEY] = 0x7,
	[V2_DESTROY_KEY] = 0x9,
	[V2_GET_PUBLIC_KEY] = 0xb,
	[V2_LOAD_PUBLIC_KEY] = 0xf,
	[V2_EXPORT_KEY] = 0x11,
	[V2_IMPORT_KEY] = 0x16,
	[V2_SM2_ENCRYPT] = 0x1b,
	[V2_SM2_DECRYPT] = 0x26,
	[V2_SM2_SIGN] = 0x30,
	[V2_SM2_VERIFY] = 0x3b,
	[V2_SM3] = 0x43,
	[V2_SM4] = 0x4a,
	[V2_UID] = 0x53,
	[V2_SM4_KAT] = 0x55,
};

int v2_check_request(uint32_t operation, const uint32_t *a)
{
	const uint8_t *r = rules + rule_offset[operation];
	uint32_t code, value, rhs, kind;
	uint8_t rule;

	while ((rule = *r++) != 0) {
		value = a[rule & 0x0f];
		code = rule >> 4;
		kind = CHECK_RANGE;
		if (code == 0x0f) {
			code = *r++;
			kind = code >> 5;
			code &= 0x1f;
		}
		rhs = code < SIZE_8 ? a[code] :
		      code == MAX_BULK ? 0x20000 : constants[code - SIZE_8];
		switch (kind) {
		case CHECK_RANGE:
			if ((!value && code == PASSWORD) || (!rhs && !value))
				break;
			if (rhs > V2_SHARED_BYTES || value - V2_SHARED_BASE > V2_SHARED_BYTES - rhs)
				return ACK_ERR_INVALID_ID;
			break;
		case CHECK_LE:
			if (value > rhs)
				return ACK_ERR_INVALID_ID;
			break;
		case CHECK_GE:
			if (value < rhs)
				return ACK_ERR_INVALID_ID;
			break;
		case CHECK_EQ:
			if (value != rhs)
				return ACK_ERR_INVALID_ID;
			break;
		case CHECK_AUTH:
			if (a[0] == code)
				return Load_sram_otp(a[0], (const char *)(uintptr_t)value);
			break;
		}
	}
	return ACK_SUCCESS;
}

#define ASM_VALUE_(value) #value
#define ASM_VALUE(value) ASM_VALUE_(value)
/* a0 and a1 in the machine interrupt frame, after the V2 local frame. */
#define V2_LOCAL_FRAME 0x40
#define MACHINE_SAVED_A0 0x3c
#define MACHINE_SAVED_A1 0x38

/* Reserve IWDT1 during V2 services. Leave an already-running ROM watchdog alone. */
#define V2_WATCHDOG_TICKS 0x10000

extern void v2_fatal_reset(void) __attribute__((noreturn));

/* This helper has a single ROM call and needs only an ra stack slot. */
__asm__(
	".pushsection .text.v2_watchdog,\"ax\",@progbits\n"
	".globl v2_watchdog_start, v2_fatal_reset\n"
	"v2_watchdog_start:\n"
	"li a0, " ASM_VALUE(SEC_IWDT1_ADDR) "\n"
	"lw a1, 4(a0)\n"
	"andi a1, a1, 1\n"
	"beqz a1, .Lwatchdog_arm\n"
	"li a0, 0\n"
	"ret\n"
	".Lwatchdog_arm:\n"
	"addi sp, sp, -0x10\n"
	"sw ra, 0x0c(sp)\n"
	"li a1, " ASM_VALUE(V2_WATCHDOG_TICKS) "\n"
	"call HAL_IWDG_Init\n"
	"li a0, 1\n"
	"lw ra, 0x0c(sp)\n"
	"addi sp, sp, 0x10\n"
	"ret\n"
	"v2_fatal_reset:\n"
	"csrci mstatus, 8\n"
	"jal v2_watchdog_start\n"
	".Lwatchdog_wait: j .Lwatchdog_wait\n"
	".popsection\n"
);

/* Non-vectored CLIC entry. The saved a0/a1 offsets are also used by IRQ26. */
extern void v2_machine_entry(void);
extern uint8_t v2_machine_stack_top[];
extern uint8_t v2_machine_stack_guard[];

__asm__(
	".pushsection .text.v2_machine_entry,\"ax\",@progbits\n"
	".balign 0x100\n"
	".global v2_machine_entry\n"
	".type v2_machine_entry,@function\n"
	".option push\n"
	".option norelax\n"
	"v2_machine_entry:\n"
	/* Outermost trap switches stacks before any load or store. */
	"csrrw sp, mscratch, sp\n"
	"bnez sp, .Lmachine_outer\n"
	"csrrw sp, mscratch, sp\n"
	/* Nested IRQs keep the active M stack and check it before their first store. */
	"csrrw t0, mscratch, t0\n"
	"la t0, v2_machine_stack_guard\n"
	"bltu sp, t0, .Lmachine_overflow\n"
	"csrrw t0, mscratch, zero\n"
	"addi sp, sp, -0x60\n"
	"sw t0, 0x1c(sp)\n"
	"addi t0, sp, 0x60\n"
	"j .Lmachine_save\n"
	".Lmachine_outer:\n"
	"addi sp, sp, -0x60\n"
	"sw t0, 0x1c(sp)\n"
	"csrrw t0, mscratch, zero\n"
	".Lmachine_save:\n"
	"sw t0, 0x4c(sp)\n"
	"sw a0, " ASM_VALUE(MACHINE_SAVED_A0) "(sp)\n"
	"sw a1, " ASM_VALUE(MACHINE_SAVED_A1) "(sp)\n"
	"sw a2, 0x34(sp)\n"
	"sw a3, 0x30(sp)\n"
	"sw a4, 0x2c(sp)\n"
	"sw a5, 0x28(sp)\n"
	"sw a6, 0x24(sp)\n"
	"sw a7, 0x20(sp)\n"
	"sw t1, 0x18(sp)\n"
	"sw t2, 0x14(sp)\n"
	"sw t3, 0x10(sp)\n"
	"sw t4, 0x0c(sp)\n"
	"sw t5, 0x08(sp)\n"
	"sw t6, 0x04(sp)\n"
	"sw ra, 0x00(sp)\n"
	"sw gp, 0x50(sp)\n"
	"li gp, 0x10138800\n"
	"csrr t0, mepc\n"
	"sw t0, 0x48(sp)\n"
	"csrr t1, mcause\n"
	"sw t1, 0x44(sp)\n"
	"csrr t2, mstatus\n"
	"sw t2, 0x40(sp)\n"
	"bgez t1, v2_fatal_reset\n"
	".Lmachine_dispatch:\n"
	/* mnxti supplies the next entry from the ROM CLIC vector table. */
	"csrrwi t0, 0x345, 8\n"
	"beqz t0, .Lmachine_exit\n"
	"lw t0, 0(t0)\n"
	"jalr t0\n"
	"csrci mstatus, 8\n"
	"j .Lmachine_dispatch\n"
	".Lmachine_exit:\n"
	"la t0, v2_machine_stack_top\n"
	"addi t1, sp, 0x60\n"
	"bne t0, t1, .Lmachine_restore\n"
	"csrw mscratch, t0\n"
	".Lmachine_restore:\n"
	"lw gp, 0x50(sp)\n"
	"lw ra, 0x00(sp)\n"
	"lw t6, 0x04(sp)\n"
	"lw t5, 0x08(sp)\n"
	"lw t4, 0x0c(sp)\n"
	"lw t3, 0x10(sp)\n"
	"lw t2, 0x14(sp)\n"
	"lw t1, 0x18(sp)\n"
	"lw t0, 0x1c(sp)\n"
	"lw a7, 0x20(sp)\n"
	"lw a6, 0x24(sp)\n"
	"lw a5, 0x28(sp)\n"
	"lw a4, 0x2c(sp)\n"
	"lw a3, 0x30(sp)\n"
	"lw a2, 0x34(sp)\n"
	"lw a1, " ASM_VALUE(MACHINE_SAVED_A1) "(sp)\n"
	"lw a0, 0x40(sp)\n"
	"csrw mstatus, a0\n"
	"lw a0, 0x44(sp)\n"
	"csrw mcause, a0\n"
	"lw a0, 0x48(sp)\n"
	"csrw mepc, a0\n"
	"lw a0, " ASM_VALUE(MACHINE_SAVED_A0) "(sp)\n"
	"lw sp, 0x4c(sp)\n"
	"mret\n"
	".Lmachine_overflow:\n"
	"la sp, v2_machine_stack_top\n"
	"li gp, 0x10138800\n"
	"j v2_fatal_reset\n"
	".option pop\n"
	".size v2_machine_entry, .-v2_machine_entry\n"
	".popsection\n"
);

extern void v2_swint_entry(void);
__asm__(
	".pushsection .text.v2_swint_entry,\"ax\",@progbits\n"
	".balign 4\n"
	".globl v2_swint_entry\n"
	".type v2_swint_entry,@function\n"
	".option push\n"
	".option norelax\n"
	"v2_swint_entry:\n"
	"addi sp, sp, -" ASM_VALUE(V2_LOCAL_FRAME) "\n"
	"sw ra, 60(sp)\n"
	"sw zero, 48(sp)\n"
	"lw t1, " ASM_VALUE(V2_LOCAL_FRAME + MACHINE_SAVED_A0) "(sp)\n"
	"li t0, " ASM_VALUE(V2_OPERATION_COUNT) "\n"
	"bgeu t1, t0, .Lswint_invalid\n"
	"lw t0, " ASM_VALUE(V2_LOCAL_FRAME + MACHINE_SAVED_A1) "(sp)\n"
	"li t2, " ASM_VALUE(V2_SHARED_BASE) "\n"
	"sub t2, t0, t2\n"
	"li t3, " ASM_VALUE(V2_SHARED_BYTES - V2_REQUEST_BYTES) "\n"
	"bltu t3, t2, .Lswint_invalid\n"
	"andi t2, t0, " ASM_VALUE(V2_REQUEST_ALIGNMENT - 1) "\n"
	"bnez t2, .Lswint_invalid\n"
	"sw t1, 56(sp)\n"
	"sw t0, 52(sp)\n"
	"jal v2_watchdog_start\n"
	"sw a0, 48(sp)\n"
	"lw a1, 52(sp)\n"
	"mv a0, sp\n"
	"li a2, " ASM_VALUE(V2_REQUEST_BYTES) "\n"
	"call memcpy\n"
	"lw a0, 56(sp)\n"
	"mv a1, sp\n"
	"jal v2_check_request\n"
	"bnez a0, .Lswint_done\n"
	"lw t1, 56(sp)\n"
	"mv t0, sp\n"
	"la t2, .Lswint_ops\n"
	"slli t1, t1, 1\n"
	"add t1, t1, t2\n"
	"lh t1, 0(t1)\n"
	"add t1, t1, t2\n"
	"lw a0, 0(t0)\n"
	"lw a1, 4(t0)\n"
	"lw a2, 8(t0)\n"
	"lw a3, 12(t0)\n"
	"lw a4, 16(t0)\n"
	"lw a5, 20(t0)\n"
	"lw a6, 24(t0)\n"
	"lw a7, 28(t0)\n"
	"jalr t1\n"
	"j .Lswint_done\n"
	".Lswint_invalid:\n"
	"li a0, -2\n"
	".Lswint_done:\n"
	"sw a0, " ASM_VALUE(V2_LOCAL_FRAME + MACHINE_SAVED_A0) "(sp)\n"
	"lw t0, 48(sp)\n"
	"beqz t0, .Lswint_clear\n"
	"li t0, " ASM_VALUE(SEC_IWDT1_ADDR) "\n"
	"sw zero, 4(t0)\n"
	".Lswint_clear:\n"
	"li t0, 0x40022028\n"
	"sw zero, 0(t0)\n"
	"lw ra, 60(sp)\n"
	"addi sp, sp, " ASM_VALUE(V2_LOCAL_FRAME) "\n"
	"ret\n"
	".option pop\n"
	".size v2_swint_entry, .-v2_swint_entry\n"
	".balign 2\n"
	".Lswint_ops:\n"
	".half Set_password - .Lswint_ops\n"
	".half Check_password - .Lswint_ops\n"
	".half GenerateKey - .Lswint_ops\n"
	".half StoreKey - .Lswint_ops\n"
	".half Load_sram_otp - .Lswint_ops\n"
	".half DestroyKey - .Lswint_ops\n"
	".half GetPubKey - .Lswint_ops\n"
	".half LoadPublicKey - .Lswint_ops\n"
	".half ExportKey - .Lswint_ops\n"
	".half ImportKey - .Lswint_ops\n"
	".half SM2_encrypt - .Lswint_ops\n"
	".half SM2_decrypt - .Lswint_ops\n"
	".half SM2_sign - .Lswint_ops\n"
	".half SM2_verify - .Lswint_ops\n"
	".half SM3_cal - .Lswint_ops\n"
	".half SM4_enc_dec_process - .Lswint_ops\n"
	".half Security_TRNG_SelfTest - .Lswint_ops\n"
	".half v2_identity_read - .Lswint_ops\n"
	".half v2_sm4_kat - .Lswint_ops\n"
	".popsection\n"
);

void otp_patch_init(void)
{
	uint32_t cfg, clic_base, otbn_base;

	memset(&key_buffers, 0, sizeof(key_buffers));
	// next_random = 1;

	__set_PMPADDRx(0, RAM_PMPADDR_1M);
	__set_PMPADDRx(1, Peri_PMPADDR_256M);//外设pmp地址设置
	__set_PMPADDRx(2, ISR_PMPADDR_E000);//中断pmp地址设置

	//__set_PMPADDRx(0, RAM_PMPADDR_64K);
	__asm__ volatile ("csrr %0, pmpcfg0" : "=r"(cfg));
	cfg = (cfg & 0xFF000000) | 0x001B1B1F;
	__asm__ volatile ("csrw pmpcfg0, %0" :: "r"(cfg) : "memory");

	rv_set_int_isr(SYSC_SEC_CPU_IRQN, v2_swint_entry);//中断注册

	// rv_set_int_isr(SYSC_SEC_CPU_IRQN, SWINT_FUNC_CALL_INLINE_ASM_ADDR);//中断注册
	clic_base = 0xE0801000 + SYSC_SEC_CPU_IRQN * 4;
	*(volatile uint8_t *)(clic_base + 1) = 0x1; // IE = 1
	*(volatile uint8_t *)(clic_base + 2) = 0x02; // 上升沿触发

	otbn_base = 0xE0801000 + 55 * 4;
	*(volatile uint8_t *)(otbn_base + 3) = 0x2F;
	cpu_intr_sec_unmask();
	// enable_global_irq(); // 确保 mstatus.MIE = 1
	/* Match ROM's direct mtvec mode for non-vectored CLIC interrupts. */
	__disable_irq();
	__asm__ volatile("csrw mscratch, %0\n\tcsrw mtvec, %1"
	                 :: "r"(v2_machine_stack_top), "r"(v2_machine_entry) : "memory");
	__enable_irq();

	if (Security_TRNG_SelfTest() != ACK_SUCCESS)
		v2_fatal_reset();

	goto_next_mstatus.mpp = 0;

	// uint32_t mstatus = __get_MSTATUS();
	// MODIFY_REG(mstatus, 3<<11, 0);
	// __set_MSTATUS(mstatus);
}

#ifndef V2_MOCK_OTP
__asm__(
    ".pushsection .text.rom_stubs,\"ax\",@progbits\n"
    ".globl v2_otp_read_veneer\n"
    "v2_otp_read_veneer:\n"
    "li t1, 0x10080be\n"
    "jr t1\n"
    ".globl v2_otp_write_veneer\n"
    "v2_otp_write_veneer:\n"
    "li t1, 0x1008230\n"
    "jr t1\n"

    ".popsection\n"
);

#endif

/* Generated from the verified qsh ROM listing by both image builders. */
#include "v2_rom_helpers.inc"
