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
enum { KEY_SLOT_BYTES = 32, PUBLIC_KEY_BYTES = 64 };
static struct {
	_Alignas(uint32_t) uint8_t bytes[IDx_LOAD_PUBKEY * KEY_SLOT_BYTES + PUBLIC_KEY_BYTES];
	uint8_t valid[IDx_LOAD_PUBKEY + 1];
} v2_key_buffers __attribute__((used));

/* The M-mode entry sets s11 to the SRAM slot base and restores it on return. */
register __typeof__(v2_key_buffers) *v2_slots __asm__("s11");
#define key_buffers (*v2_slots)

/**
 * @brief 按槽号计算安全 SRAM 中的密钥缓冲区地址。
 * @param id 调用方已校验的槽号，也可为公钥槽 IDx_LOAD_PUBKEY。
 * @return 对应槽的缓冲区首地址。
 */
__attribute__((noipa))
static uint8_t *key_buffer(key_id_x id)
{
	return key_buffers.bytes + id * KEY_SLOT_BYTES;
}


/**
 * @brief 对一段数据计算完整的 SM3 摘要。
 * @param data 输入数据。
 * @param len 输入数据的字节数。
 * @param out_hash 输出缓冲区，至少 32 字节。
 * @retval ACK_SUCCESS 已输出摘要。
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

/**
 * @brief 关闭 TRNG 时钟，复位外设，再重新打开时钟。
 */
void HAL_TRNG_MSP_Init(void)
{
	SYSC_SEC_CPU->PD_CPU_CLKG[1] = SYSC_SEC_CPU_CLKG_CLR_NIST_TRNG_MASK;
	SYSC_SEC_CPU->PD_CPU_SRST[1] = SYSC_SEC_CPU_SRST_CLR_NIST_TRNG_MASK;
	SYSC_SEC_CPU->PD_CPU_SRST[1] = SYSC_SEC_CPU_SRST_SET_NIST_TRNG_MASK;
	SYSC_SEC_CPU->PD_CPU_CLKG[1] = SYSC_SEC_CPU_CLKG_SET_NIST_TRNG_MASK;
}

/* 每段最多轮询 62500 次。当前板上约 45–50 ms（25 MHz）。 */
#define TRNG_POLL_LIMIT 0xF424

/**
 * @brief 等待 TRNG 空闲，发送硬件命令，再等待并清除完成标志。
 * @param cmd 写入 TRNG 控制寄存器的命令码。
 * @return 两段等待均在轮询上限内完成时返回 true，任一段超时返回 false。
 */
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

/**
 * @brief 通过 volatile 逐字节写零，擦除缓冲区中的敏感数据。
 * @param buffer 待清零的缓冲区。
 * @param len 清零的字节数。
 */
static void trng_clear(void *buffer, size_t len)
{
	volatile uint8_t *bytes = buffer;

	while (len--)
		*bytes++ = 0;
}

/**
 * @brief 初始化 TRNG，将生成的随机字节写入内部缓冲区。
 * @param derived_key 4 字节对齐的输出缓冲区。
 * @param key_len 输出长度，取 16 或 32 字节。
 * @retval ACK_SUCCESS 已生成所需数据。
 * @retval ACK_ERR_GENERIC TRNG 命令失败，已清除可能写入的部分数据。
 */
static int trng_derive_key(uint8_t *derived_key, size_t key_len)
{
	typedef uint32_t random_word __attribute__((may_alias));
	random_word *output = (random_word *)derived_key;
	int ret = ACK_ERR_GENERIC;

	/* 私有调用点保证缓冲区有效且对齐，长度固定为 16 或 32 字节。 */
	// 使能 TRNG 时钟并复位
	HAL_TRNG_MSP_Init();
	// 初始化 TRNG 状态机
	if (!send_cmd(CMD_GEN_NOISE) || !send_cmd(CMD_CREATE_STATE))
		goto out;

	for (size_t offset = 0; offset < key_len; offset += 16) {
		if (!send_cmd(CMD_GEN_RANDOM))
			goto out;
		for (size_t i = 0; i < 4; i++)
			*output++ = DWTRNG->RAND[i];
		if (!send_cmd(CMD_ADVANCE_STATE))
			goto out;
	}
	ret = ACK_SUCCESS;

out:
	/* 命令失败时清掉可能已经写出的一部分随机数据。 */
	if (ret != ACK_SUCCESS)
		trng_clear(derived_key, key_len);
	// 关闭 TRNG 时钟
	SYSC_SEC_CPU->PD_CPU_CLKG[1] = SYSC_SEC_CPU_CLKG_CLR_NIST_TRNG_MASK;
	return ret;
}

_Static_assert(OTP_BASE % 32 == 0 && OTP_SM4_KEY_ADDR + 21 == 0x300 &&
	       OTP_SM4_KEY_ADDR - OTP_SM2_SIGN_ADDR == OTP_SM2_SIGN_ADDR - OTP_SM2_DEC_ADDR,
	       "OTP records must occupy 0x280–0x2ff");

static inline __attribute__((always_inline))
bool v2_otp_read_is_masked(uint32_t start, uint32_t span);

/**
 * @brief 按完整的 32 字节保护块读取 OTP，再定位所需的记录字节。
 * @param address 所需字节在 OTP 中的起始偏移。
 * @param block 调用方的临时缓冲区，按记录布局预留 32 或 64 字节。
 * @param length 所需数据的字节数。
 * @return 指向 block 内所需字节的指针。读取失败或命中读保护时返回 NULL。
 */
static uint8_t *otp_record_bytes(uint32_t address, uint8_t *block, uint32_t length)
{
	uint32_t offset = address & 31u;
	uint32_t start = address - offset;
	uint32_t span = (offset + length + 31u) & ~31u;

	if (HAL_OTP_Read(start, block, span) != HAL_OK)
		return NULL;
	/* Reject masked data before interpreting it as an erased record or flag. */
	if (v2_otp_read_is_masked(start, span))
		return NULL;
	return block + offset;
}

/**
 * @brief 读取并解释 OTP 记录末尾的单字节提交标志。
 * @param address 提交标志在 OTP 中的偏移。
 * @retval ACK_SUCCESS 标志为 0，记录已提交。
 * @retval ACK_SLOT_NO_SET 标志为 0xFF，记录尚未提交。
 * @retval ACK_ERR_OTP 标志值无效。
 * @retval ACK_ERR_GENERIC 读取失败或命中读保护。
 */
static int read_otp_flag(uint32_t address)
{
	uint8_t block[32];
	const uint8_t *byte = otp_record_bytes(address, block, 1);
	int flag = ACK_ERR_GENERIC;

	if (byte) {
		flag = *byte;
		flag = flag == 0 ? ACK_SUCCESS : (flag == 0xff ? ACK_SLOT_NO_SET : ACK_ERR_OTP);
	}
	trng_clear(block, sizeof(block));
	return flag;
}

/**
 * @brief 检查 OTP 位能否写入，写入记录并读回一致后再写入和核对提交标志。
 * @param address 记录在 OTP 中的起始偏移。
 * @param data 要写入的记录内容。
 * @param size 记录内容的字节数，提交标志位于其后一个字节。
 * @retval ACK_SUCCESS 记录及提交标志均已读回确认。
 * @retval ACK_ERR_OTP 写入与现有位冲突，或读回内容、标志有误。
 * @retval ACK_SLOT_NO_SET 提交标志读回仍为 0xFF。
 * @retval ACK_ERR_GENERIC OTP 读写失败或命中读保护。
 */
__attribute__((noinline))
static int write_otp_record(uint32_t address, uint8_t *data, uint32_t size)
{
	uint8_t block[64], marker = 0;
	const uint8_t *stored = otp_record_bytes(address, block, size);
	int ret = ACK_ERR_GENERIC;

	if (!stored)
		goto out;
	for (uint32_t i = 0; i < size; i++) {
		/* A retry may clear more bits, but it cannot restore any bit to one. */
		if ((stored[i] & data[i]) != data[i]) {
			ret = ACK_ERR_OTP;
			goto out;
		}
	}
	if (HAL_OTP_Write(address, data, size) != HAL_OK)
		goto out;
	stored = otp_record_bytes(address, block, size);
	if (!stored)
		goto out;
	if (memcmp(stored, data, size)) {
		ret = ACK_ERR_OTP;
		goto out;
	}
	if (HAL_OTP_Write(address + size, &marker, 1) == HAL_OK)
		ret = read_otp_flag(address + size);
out:
	trng_clear(block, sizeof(block));
	return ret;
}

/**
 * @brief 累积每个字节的置位情况，判断整段数据是否全零。
 * @param data 待检查的数据。
 * @param length 检查的字节数。
 * @return 所有字节均为零时返回 true，有任一非零字节时返回 false。
 */
static bool is_all_zero(const uint8_t *data, uint32_t length)
{
	uint8_t bits = 0;

	for (uint32_t i = 0; i < length; i++)
		bits |= data[i];
	return bits == 0;
}

typedef enum {
	PWD_OP_SET = 0,
	PWD_OP_CHECK = 1,
} pwd_op_t;

/**
 * @brief 设置 OTP 中的口令摘要，或核验输入口令是否与已有摘要一致。
 * @param password 以 NUL 结尾的口令，长度为 12 到 32 字节。
 * @param op PWD_OP_SET 表示设置，PWD_OP_CHECK 表示核验。
 * @return 成功返回 ACK_SUCCESS。输入无效、口令不匹配、标志状态或 OTP 读写失败时返回对应错误码。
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
	/* 设置口令要求提交标志未写入，核验口令要求标志已写入。 */
	int lock_flag = read_otp_flag(OTP_PWD_ADDR + 0x20);
	if (op == PWD_OP_SET) {
		if (lock_flag != ACK_SLOT_NO_SET)
			return lock_flag ? lock_flag : ACK_SLOT_EXISTED;
	} else if (lock_flag) {
		return lock_flag;
	}
	SM3_cal((const uint8_t *)password, len, hash);
	if (op == PWD_OP_SET) {
		ret = write_otp_record(OTP_PWD_ADDR, hash, 32);
	} else if (otp_record_bytes(OTP_PWD_ADDR, hash + 32, 32)) {
		ret = memcmp(hash, (hash + 32), 32) == 0 ?
			ACK_SUCCESS : ACK_ERR_NO_PERMISSION;
	}
	trng_clear(hash, sizeof(hash));
	return ret;
}

/**
 * @brief 将用户口令的 SM3 摘要写入 OTP，并在读回确认后提交。
 * @param input_password_str 以 NUL 结尾的口令，长度为 12 到 32 字节。
 * @return 成功返回 ACK_SUCCESS，已设置时返回 ACK_SLOT_EXISTED，其余失败返回对应错误码。
 */
int Set_password(const char *input_password_str)
{
	return Password_op(input_password_str, PWD_OP_SET);
}

/**
 * @brief 将输入口令的 SM3 摘要与 OTP 中已提交的摘要比较。
 * @param input_password_str 以 NUL 结尾的口令，长度为 12 到 32 字节。
 * @return 匹配时返回 ACK_SUCCESS，不匹配时返回 ACK_ERR_NO_PERMISSION，
 *         口令未设置、输入无效或 OTP 读取失败时返回对应错误码。
 */
int Check_password(const char *input_password_str)
{
	return Password_op(input_password_str, PWD_OP_CHECK);
}

static uint32_t key_len_for_slot(key_id_x id);
/* Private ROM primitives take only the nonce produced on the M-mode stack. */
bool boot_sm2_encrypt(uint8_t *plaintext, uint8_t *ciphertext, uint32_t klen, uint8_t *random_num, uint8_t *public_key, bool standard_mode);
bool boot_sm2_sign(uint8_t *private_key, uint8_t *msg, uint8_t *random_num, uint8_t *sign);

static bool sm2_scalar_valid(const uint8_t key[32], bool for_signing);

/**
 * @brief 用硬件 TRNG 为指定的 TMP 槽生成密钥，并更新槽的有效标志。
 * @param id IDx_TMP_SM2_DEC、IDx_TMP_SM2_SIGN 或 IDx_TMP_SM4。
 * @retval ACK_SUCCESS 已生成有效密钥。
 * @retval ACK_ERR_INVALID_ID 槽号无效或生成的 SM2 私钥超出允许范围。
 * @retval ACK_ERR_GENERIC TRNG 命令失败。
 */
int GenerateKey(key_id_x id)
{
	uint8_t *key;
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
	key = key_buffer(id);
	ret = trng_derive_key(key, key_len);
	if (ret == ACK_SUCCESS && id != IDx_TMP_SM4 &&
	    !sm2_scalar_valid(key, id == IDx_TMP_SM2_SIGN)) {
		trng_clear(key, key_len);
		ret = ACK_ERR_INVALID_ID;
	}
	key_buffers.valid[id] = (ret == ACK_SUCCESS);

	// if (ret == 0) {
	// 	LOG_I("Success! Key ID %d (Array: %s) generated successfully.",
	// 	id, (id == 5) ? "TMP_SM4_KEY" : "TMP_SM2_KEY");
	// }else {
	// 	LOG_E("Failed! Key ID %d generation failed (array: %s).",
	// 	id, (id == 5) ? "TMP_SM4_KEY" : "TMP_SM2_KEY");
	// }

	return ret;
}

/**
 * @brief 按固定记录间距计算 OTP 密钥槽的首地址。
 * @param index OTP 槽的编号，取 0 到 2。
 * @return 该槽在 OTP 中的起始偏移。
 */
__attribute__((noipa))
static uint32_t otp_slot_address(uint32_t index)
{
	/* The three OTP slots have equal spacing and indices 0 through 2. */
	return OTP_SM2_DEC_ADDR + index * (OTP_SM2_SIGN_ADDR - OTP_SM2_DEC_ADDR);
}

/**
 * @brief 根据密钥槽的类型确定密钥长度。
 * @param id 已校验的 SM2 或 SM4 密钥槽编号。
 * @return SM4 为 16 字节，SM2 私钥为 32 字节。
 */
__attribute__((noipa))
static uint32_t key_len_for_slot(key_id_x id)
{
	return id == IDx_OTP_SM4 || id == IDx_TMP_SM4 ? 0x10 : 0x20;
}

typedef enum {
	KEY_SLOT_STORE,
	KEY_SLOT_LOAD,
	KEY_SLOT_DESTROY,
} key_slot_operation_t;

/**
 * @brief 共用槽位和口令校验，按操作固化、加载或销毁密钥。
 * @param id 固化时为源 TMP 槽，加载时为 OTP 槽，销毁时为目标槽。
 * @param password OTP 操作使用的口令，销毁 TMP 槽时可传 NULL。
 * @param op KEY_SLOT_STORE、KEY_SLOT_LOAD 或 KEY_SLOT_DESTROY。
 * @return 成功返回 ACK_SUCCESS，槽状态、口令或 OTP 校验失败时返回对应错误码。
 */
__attribute__((noipa))
static int handle_key_slot(key_id_x id, const char *password, key_slot_operation_t op)
{
	_Alignas(uint32_t) uint8_t block[64], digest[32];
	const uint8_t *record;
	uint8_t *key;
	uint32_t len, address;
	int ret;

	/* A temporary slot is cleared in SRAM. OTP operations check the password. */
	if (op == KEY_SLOT_DESTROY) {
		if ((unsigned)id > IDx_TMP_SM4)
			return ACK_ERR_INVALID_ID;
		if (id > IDx_OTP_SM4)
			goto destroy_sram;
	}

	if (Check_password(password) != ACK_SUCCESS)
		return ACK_ERR_NO_PERMISSION;

	if (op == KEY_SLOT_STORE) {
		if (id < IDx_TMP_SM2_DEC || id > IDx_TMP_SM4)
			return ACK_ERR_INVALID_ID;
		/* 用 TMP 槽相对编号选择对应的 OTP 槽。 */
		address = otp_slot_address(id - IDx_TMP_SM2_DEC);
	} else {
		if ((unsigned)id > IDx_OTP_SM4)
			return ACK_ERR_INVALID_ID;
		address = otp_slot_address(id);
	}
	len = key_len_for_slot(id);

	/* Check the programmed flag, the digest, and the SM2 scalar when required. */
	if (op == KEY_SLOT_LOAD) {
		ret = ACK_ERR_GENERIC;
		record = otp_record_bytes(address, block, len + 5);
		if (!record)
			goto load_done;
		ret = ACK_SLOT_NO_SET;
		if (record[len + 4] == 0xff)
			goto load_done;
		ret = ACK_ERR_OTP;
		if (record[len + 4] != 0 ||
		    (id != IDx_OTP_SM4 && !sm2_scalar_valid(record, id == IDx_OTP_SM2_SIGN)))
			goto load_done;
		SM3_cal(record, len, digest);
		if (memcmp(record + len, digest, 4))
			goto load_done;
		memcpy(key_buffer(id), record, len);
		ret = ACK_SUCCESS;
load_done:
		/* 加载失败时同时清除旧的 SRAM 密钥与有效标志。 */
		key_buffers.valid[id] = (ret == ACK_SUCCESS);
		if (ret != ACK_SUCCESS)
			trng_clear(key_buffer(id), len);
		trng_clear(block, sizeof(block));
		trng_clear(digest, sizeof(digest));
		return ret;
	}

	ret = read_otp_flag(address + len + 4);
	if (op == KEY_SLOT_STORE) {
		if (ret != ACK_SLOT_NO_SET)
			return ret ? ret : ACK_SLOT_EXISTED;
		/* 用有效标志判断 TMP 槽已配置，允许 SM4 密钥本身为全零。 */
		if (!key_buffers.valid[id])
			return ACK_SLOT_NO_SET;
		memcpy(block, key_buffer(id), len);
		SM3_cal(block, len, block + len);
		/* Verify the key and digest in OTP before programming the slot flag. */
		ret = write_otp_record(address, block, len + 4);
		trng_clear(block, sizeof(block));
		return ret;
	}

	if (ret)
		return ret;
	/* 把 OTP 中的密钥和校验字节写成零，再擦掉 SRAM 副本。 */
	memset(block, 0, len + 4);
	if (HAL_OTP_Write(address, block, len + 4) != HAL_OK)
		return ACK_ERR_GENERIC;

destroy_sram:
	key_buffers.valid[id] = 0;
	key = key_buffer(id);
	trng_clear(key, key_len_for_slot(id));
	return ACK_SUCCESS;
}

/**
 * @brief 校验口令后，把已配置的 TMP 密钥及其校验值固化到对应 OTP 槽。
 * @param id 源 TMP 槽，取 IDx_TMP_SM2_DEC、IDx_TMP_SM2_SIGN 或 IDx_TMP_SM4。
 * @param password 本次固化使用的口令。
 * @return 成功返回 ACK_SUCCESS，源槽为空、目标已固化、鉴权或 OTP 校验失败时返回对应错误码。
 */
int StoreKey(key_id_x id, const char *password)
{
	return handle_key_slot(id, password, KEY_SLOT_STORE);
}

/**
 * @brief 校验 OTP 记录后，将密钥加载到对应的安全 SRAM 槽。
 * @param id 源 OTP 密钥槽编号。
 * @param password 本次加载使用的口令。
 * @return 成功返回 ACK_SUCCESS，槽状态、鉴权或记录校验失败时返回对应错误码。
 */
int Load_sram_otp(key_id_x id, const char *password)
{
	return handle_key_slot(id, password, KEY_SLOT_LOAD);
}

/**
 * @brief 清空 TMP 槽，或鉴权后将 OTP 密钥及校验值清零，再清空对应的 SRAM 槽。
 * @param id 待销毁的 OTP 或 TMP 密钥槽编号。
 * @param password 销毁 OTP 槽时使用的口令，销毁 TMP 槽时可传 NULL。
 * @return 成功返回 ACK_SUCCESS，槽状态、鉴权或 OTP 写入失败时返回对应错误码。
 */
int DestroyKey(key_id_x id, const char *password)
{
	return handle_key_slot(id, password, KEY_SLOT_DESTROY);
}

/**
 * @brief 逆序复制字节，用于在大端和小端字节序之间转换。
 * @param dest 输出缓冲区，至少有 length 字节。
 * @param src 输入缓冲区，与 dest 使用独立存储。
 * @param length 复制的字节数。
 */
static void copy_reverse(uint8_t *dest, const uint8_t *src, uint32_t length)
{
	uint32_t i;

	for (i = 0; i < length; i++)
	{
		dest[i] = src[length - i - 1];
	}
}

/* The ROM OTBN SM2 table stores both base-point coordinates as LE words. */
extern const uint32_t v2_sm2_base_le[16];

/**
 * @brief 用槽内 SM2 私钥计算对应的公钥。
 * @param id 源 SM2 私钥槽，可为 OTP 槽或 TMP 槽。
 * @param pubkey 输出 64 字节公钥，依次为两个 32 字节大端坐标 X 和 Y。
 * @retval ACK_SUCCESS 已输出公钥。
 * @retval ACK_ERR_INVALID_ID 槽号无效或计算出的坐标全零。
 * @retval ACK_SLOT_NO_SET 源槽没有有效私钥。
 */
int GetPubKey(key_id_x id, uint8_t *pubkey)
{
	uint8_t *src_priv_key = NULL;
	_Alignas(uint32_t) uint8_t priv_reversed[32];
	//定义局部变量存储处理后的基点坐标
	_Alignas(uint32_t) uint8_t point[64];
	uint8_t *Gx = point, *Gy = point + 32;
	struct HAL_OTBN_ECC256_ScalarMult_Param scalar_p;

	if ((unsigned)id > IDx_TMP_SM2_SIGN || id == IDx_OTP_SM4)
		return ACK_ERR_INVALID_ID;
	if (!key_buffers.valid[id])
		return ACK_SLOT_NO_SET;
	src_priv_key = key_buffer(id);

	// HAL_OTBN_Init();
	// 反转私钥 (大端 -> 小端)
	copy_reverse(priv_reversed, src_priv_key, 32);

	//设置硬件参数
	scalar_p.scalar   = (uint32_t *)priv_reversed;
	scalar_p.point_x  = (uint32_t *)v2_sm2_base_le;
	scalar_p.point_y  = (uint32_t *)(v2_sm2_base_le + 8);
	scalar_p.result_x = (uint32_t *)Gx;
	scalar_p.result_y = (uint32_t *)Gy;

	//执行计算
	HAL_OTBN_ECC256_ScalarMult_Polling(HAL_OTBN_ECC256_CURVE_SM2, &scalar_p);
	trng_clear(priv_reversed, sizeof(priv_reversed));
	if (is_all_zero(point, sizeof(point)))
		return ACK_ERR_INVALID_ID;

	//将结果反转回标准大端格式给应用层
	copy_reverse(pubkey, Gx, 32);
	copy_reverse(pubkey + 32, Gy, 32);

	return ACK_SUCCESS;
}

/**
 * @brief 用 OTBN 检查公钥是否为有效的 SM2 曲线点。
 * @param pubkey 64 字节大端公钥，依次存放 X 和 Y。
 * @return 公钥有效时返回 true，空指针、全零坐标或曲线点校验失败时返回 false。
 */
static bool valid_sm2_point(const uint8_t *pubkey)
{
	uint32_t x[8], y[8];

	if (!pubkey || is_all_zero(pubkey, 64))
		return false;
	copy_reverse((uint8_t *)x, pubkey, 32);
	copy_reverse((uint8_t *)y, pubkey + 32, 32);
	/* 坐标按硬件字节序排列后，交给 OTBN 检查是否在曲线上。 */
	HAL_OTBN_Init();
	return HAL_OTBN_SM2_ValidPoint_Polling_v2((uint8_t *)x, (uint8_t *)y);
}

/**
 * @brief 验证外部 SM2 公钥，再存入供密钥导出使用的公钥槽。
 * @param pubkey 输入公钥，依次存放两个 32 字节大端坐标 X 和 Y。
 * @param pubkey_len 公钥长度，必须为 64 字节。
 * @retval ACK_SUCCESS 已更新公钥槽。
 * @retval ACK_ERR_INVALID_ID 公钥长度或曲线点无效。
 */
int LoadPublicKey(uint8_t *pubkey, size_t pubkey_len)
{
	uint8_t *dest;

	if (pubkey_len != 64 || !valid_sm2_point(pubkey))
		return ACK_ERR_INVALID_ID;

	//获取存储公钥的物理地址 (IDx_LOAD_PUBKEY)
	dest = key_buffer(IDx_LOAD_PUBKEY);

	// 拷贝公钥数据 (SM2 公钥固定为 64 字节)
	memcpy(dest, pubkey, 64);
	key_buffers.valid[IDx_LOAD_PUBKEY] = 1;


	return ACK_SUCCESS;
}


/**
 * @brief 用已加载的外部 SM2 公钥加密指定槽的密钥，输出加密后的密钥包。
 * @param id 待导出的 OTP SM4 槽或任一 TMP 密钥槽。
 * @param ciphertext 输出密钥包。
 * @param standard_mode false 使用旧国标格式，true 使用新国标格式。
 * @param capacity 输出容量，至少为 96 字节加密开销加上密钥长度。
 * @param password 导出 OTP SM4 时用的口令，导出 TMP 槽时可传 NULL。
 * @return 成功返回 ACK_SUCCESS，槽状态、鉴权或加密失败时返回对应错误码。
 */
int ExportKey(key_id_x id, uint8_t *ciphertext,bool standard_mode, size_t capacity, const char *password)
{
	uint32_t key_len;
	int ret;

	if (id < IDx_OTP_SM4 || id > IDx_TMP_SM4)
		return ACK_ERR_INVALID_ID;

	key_len = key_len_for_slot(id);
	if (capacity < SM2_OVERHEAD + key_len)
		return ACK_ERR_INVALID_ID;
	if (id == IDx_OTP_SM4) {
		ret = Load_sram_otp(id, password);
		if (ret != ACK_SUCCESS)
			return ret;
	}
	if (!key_buffers.valid[id] || !key_buffers.valid[IDx_LOAD_PUBKEY])
		return ACK_SLOT_NO_SET;

	/* 导出封装复用 V2 加密，由同一条路径生成一次性随机数。 */
	return SM2_encrypt(key_buffer(IDx_LOAD_PUBKEY), key_buffer(id), key_len,
			   ciphertext, capacity, standard_mode);
}

/**
 * @brief 用槽内 SM2 私钥解开密钥包，校验后把密钥写入指定的 TMP 槽。
 * @param target_id 目标 TMP 槽，取 IDx_TMP_SM2_DEC、IDx_TMP_SM2_SIGN 或 IDx_TMP_SM4。
 * @param decryption_id 解包私钥槽，取 OTP 解密槽、OTP 签名槽或 TMP 解密槽。
 * @param ciphertext 输入的加密密钥包。
 * @param standard_mode false 使用旧国标格式，true 使用新国标格式。
 * @param ciphertext_len 密钥包的字节数，等于 96 加目标密钥长度。
 * @param password 使用 OTP 私钥解包时的口令，使用 TMP 私钥时可传 NULL。
 * @return 成功返回 ACK_SUCCESS，槽状态、鉴权、密钥包或解出的密钥无效时返回对应错误码。
 * @note OTP 签名槽仅在 OTP 解密槽尚未固化时可用于解包。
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
	if ((unsigned)decryption_id > IDx_OTP_SM2_SIGN &&
	    decryption_id != IDx_TMP_SM2_DEC)
		return ACK_ERR_INVALID_ID;

	//确定预期解密长度 ---
	// SM4 槽位需要 16 字节明文，SM2 槽位需要 32 字节明文
	key_len = key_len_for_slot(target_id);
	if (ciphertext_len != SM2_OVERHEAD + key_len)
		return ACK_ERR_INVALID_ID;

	/* Authorize every import that uses an OTP private key. */
	if (decryption_id != IDx_TMP_SM2_DEC) {
		ret = Load_sram_otp(decryption_id, password);
		if (ret != ACK_SUCCESS)
			return ret;
		if (decryption_id == IDx_OTP_SM2_SIGN) {
			uint32_t address = OTP_SM2_DEC_ADDR + KEY_SLOT_BYTES + 4;
			int flag = read_otp_flag(address);

			/* The signing key is a bootstrap root until slot 0 is provisioned. */
			if (flag != ACK_SLOT_NO_SET)
				return flag ? flag : ACK_ERR_NO_PERMISSION;
		}
	}
	if (!key_buffers.valid[decryption_id])
		return ACK_SLOT_NO_SET;
	root_dec_prikey = key_buffer(decryption_id);

	// 临时缓冲区，解密成功后再写入槽位

	ret = boot_sm2_decrypt(ciphertext, decrypted_plain, key_len, root_dec_prikey, standard_mode);

	/* 解包成功后还要验证 SM2 标量，通过才覆盖目标槽。 */
	if (ret && (target_id == IDx_TMP_SM4 ||
		    sm2_scalar_valid(decrypted_plain, target_id == IDx_TMP_SM2_SIGN))) {
		// 注入槽位
		// 将解密出的明文密钥存入对应的物理存储空间
		memcpy(key_buffer(target_id), decrypted_plain, key_len);
		key_buffers.valid[target_id] = 1;
		ret = ACK_SUCCESS;
	} else {
		ret = ACK_ERR_INVALID_ID;
	}

	//清理现场
	trng_clear(decrypted_plain, sizeof(decrypted_plain)); // 抹除栈上的明文碎片

	return ret;
}

/**
 * @brief 从硬件 TRNG 采样，最多四次，直到生成范围为 1 到 n-1 的 SM2 随机数。
 * @param nonce 32 字节、按 4 字节对齐的 M 模式缓冲区，由调用方清除。
 * @return 成功返回 true，TRNG 命令失败或采样次数耗尽返回 false。
 */
__attribute__((noinline))
static bool sm2_generate_nonce(uint8_t nonce[32])
{
	for (unsigned int attempt = 4; attempt; --attempt) {
		if (trng_derive_key(nonce, 32) != ACK_SUCCESS)
			return false;
		if (sm2_scalar_valid(nonce, false))
			return true;
	}
	return false;
}

/**
 * @brief 用指定的 SM2 公钥和硬件 TRNG 产生的一次性随机数加密明文。
 * @param public_key 64 字节大端公钥，依次存放 X 和 Y。
 * @param plaintext 待加密的明文。
 * @param pt_len 明文长度，允许 1 到 255 字节。
 * @param ciphertext 输出密文。
 * @param ct_len 输出容量，至少为 96 加明文长度。
 * @param standard_mode false 使用旧国标格式，true 使用新国标格式。
 * @retval ACK_SUCCESS 已输出密文。
 * @retval ACK_ERR_INVALID_ID 明文长度、输出容量或公钥无效。
 * @retval ACK_ERR_GENERIC 随机数生成失败或 ROM 加密失败。
 */
int SM2_encrypt(const uint8_t *public_key, const uint8_t *plaintext, size_t pt_len,
		uint8_t *ciphertext, size_t ct_len, bool standard_mode)
{
	_Alignas(uint32_t) uint8_t nonce[32];
	int ret = ACK_ERR_GENERIC;

	/* 先校验输入，再在 M 模式栈上生成随机数并交给 ROM。 */
	if (!plaintext || !ciphertext || !pt_len ||
	    pt_len > SM2_MAX_ENCRYPT || ct_len < SM2_OVERHEAD + pt_len ||
	    !valid_sm2_point(public_key))
		return ACK_ERR_INVALID_ID;
	if (sm2_generate_nonce(nonce) &&
	    boot_sm2_encrypt((uint8_t *)plaintext, ciphertext, pt_len, nonce,
			     (uint8_t *)public_key, standard_mode))
		ret = ACK_SUCCESS;
	trng_clear(nonce, sizeof(nonce));
	return ret;
}

/**
 * @brief 用指定槽内的 SM2 解密私钥解密密文。
 * @param id IDx_OTP_SM2_DEC（0）或 IDx_TMP_SM2_DEC（3）。
 * @param ciphertext 输入密文。
 * @param ct_len 密文长度，必须为 96 加预期明文长度。
 * @param plaintext 输出明文，至少有 pt_len 字节空间。
 * @param pt_len 预期的明文长度，允许 1 到 64 字节。
 * @param standard_mode false 使用旧国标格式，true 使用新国标格式。
 * @retval ACK_SUCCESS 已输出明文。
 * @retval ACK_ERR_INVALID_ID 槽号或长度无效。
 * @retval ACK_SLOT_NO_SET 所选槽没有有效私钥。
 * @retval ACK_ERR_GENERIC ROM 解密失败。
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
	if (!key_buffers.valid[id])
		return ACK_SLOT_NO_SET;
	pri_key = key_buffer(id);

	//调用底层硬件解密
	if (!boot_sm2_decrypt((uint8_t *)ciphertext, plaintext, (uint32_t)pt_len,pri_key, standard_mode))
	{
		return ACK_ERR_GENERIC;
	}

	return ACK_SUCCESS;
}

/* The reference ROM SM2 domain table stores n in little-endian order. */
extern const uint8_t v2_sm2_group_order_le[32];

/**
 * @brief 从 ROM 的 v2_sm2_group_order_le 读取固定值 n，检查输入值的范围。
 * @param key 待检查的 32 字节大端私钥或签名随机数。
 * @param for_signing 签名私钥传 true，解密私钥和签名随机数传 false。
 * @return 签名私钥在 1 到 n - 2、其他输入在 1 到 n - 1 时返回 true。
 *         输入为零或超出对应范围时返回 false。
 */
static bool sm2_scalar_valid(const uint8_t key[32], bool for_signing)
{
	uint32_t borrow = 0;
	uint32_t nonzero = 0;
	const uint8_t *order = v2_sm2_group_order_le;
	const uint8_t *byte = key + 32;

	/* SM2 signing private keys are strictly below n - 1. */
	do {
		uint32_t value = *--byte;
		uint32_t limit = *order++ - for_signing;

		for_signing = false;
		nonzero |= value;
		borrow = value < limit + borrow;
	} while (byte != key);
	return borrow && nonzero;
}

/**
 * @brief 用指定槽内的 SM2 签名私钥和设备生成的随机数签名。
 * @param id IDx_OTP_SM2_SIGN（1）或 IDx_TMP_SM2_SIGN（4）。
 * @param message_digest 待签名的 32 字节摘要。
 * @param signature 输出 64 字节签名，依次存放 r 和 s。
 * @retval ACK_SUCCESS 已输出签名。
 * @retval ACK_ERR_INVALID_ID 槽号无效。
 * @retval ACK_SLOT_NO_SET 所选槽没有有效私钥。
 * @retval ACK_ERR_GENERIC 随机数生成、范围检查或 ROM 签名失败。
 */
int SM2_sign(key_id_x id, const uint8_t *message_digest, uint8_t *signature)
{
	uint8_t *pri_key;
	_Alignas(uint32_t) uint8_t k[32];
	int ret = ACK_ERR_GENERIC;

	//权限校验：根据规范，仅 ID 1 和 ID 4 具备签名功能
	if (id != IDx_OTP_SM2_SIGN && id != IDx_TMP_SM2_SIGN) {
		return ACK_ERR_INVALID_ID;
	}

	// 从映射表获取私钥物理地址
	if (!key_buffers.valid[id])
		return ACK_SLOT_NO_SET;
	pri_key = key_buffer(id);

	/* 签名随机数也在 M 模式栈上生成，ROM 调用结束后清除。 */
	if (sm2_generate_nonce(k) &&
	    boot_sm2_sign(pri_key, (uint8_t *)message_digest, k, signature))
		ret = ACK_SUCCESS;
	trng_clear(k, sizeof(k));
	return ret;
}

/**
 * @brief 检查输入公钥，再用它验证 SM2 签名。
 * @param public_key 64 字节大端公钥，依次存放 X 和 Y。
 * @param message_digest 待验证的 32 字节消息摘要。
 * @param signature 64 字节签名，依次存放 r 和 s。
 * @param sig_len 签名长度，必须为 64 字节。
 * @retval ACK_SUCCESS 签名有效。
 * @retval ACK_ERR_INVALID_ID 公钥或签名长度无效。
 * @retval ACK_ERR_GENERIC 验签失败。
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

/**
 * @brief 初始化硬件 SM3 状态，开始一次分段摘要计算。
 */
void SM3_init()
{
	// HAL_OTBN_Init();
	HAL_OTBN_SM3_Init();
}

/**
 * @brief 将一段数据送入当前的 SM3 摘要计算。
 * @param data 输入数据。
 * @param data_len 输入数据的字节数。
 */
void SM3_update(const uint8_t *data, size_t data_len)
{
	// HAL_OTBN_SM3_Update(data,data_len);
	HAL_OTBN_SM3_Update((uint8_t *)data, (uint32_t)data_len);
}

/**
 * @brief 结束当前的 SM3 摘要计算并读取结果。
 * @param digest 输出缓冲区，至少 32 字节。
 */
void SM3_final(uint8_t *digest)
{
	HAL_OTBN_SM3_Final(digest);
}


/**
 * @brief 将两个 16 字节块逐字节异或，用于 CBC 加密或解密。
 * @param out 异或结果，可与输入指向同一个完整块。
 * @param left 左侧输入块。
 * @param right 右侧输入块。
 */
__attribute__((noinline))
static void xor_sm4_block(uint8_t *out, const uint8_t *left, const uint8_t *right)
{
	for (unsigned i = 0; i < SM4_BLOCK_SIZE; i++)
		out[i] = left[i] ^ right[i];
}

/**
 * @brief 对连续缓冲区中的数据执行 SM4-GCM 原地加解密。
 * @param encrypt true 表示加密，false 表示解密。
 * @param metadata 依次存放 12 字节 IV、16 字节认证标签和附加认证数据（AAD）。
 *                 加密时写入标签，解密时用该标签校验密文和 AAD。
 * @param data 紧跟在 metadata 后的数据缓冲区。加密时原地写入密文，
 *             解密时通过标签校验后才原地写入明文。
 * @param length 数据字节数，允许 0 到 512。
 * @param metadata_size IV、标签和 AAD 的总字节数（28 + AAD 长度），AAD 最多 512 字节。
 * @retval ACK_SUCCESS 成功（0）。
 * @retval ACK_ERR_INVALID_ID 元数据长度、数据长度或缓冲区布局有误。
 * @retval ACK_ERR_DECRYPT_FAIL 认证标签校验失败。
 * @note 调用前由 SM4_enc_dec_process() 完成密钥扩展。
 */
static int sm4_gcm(bool encrypt, uint8_t *metadata,
			uint8_t *data, uint32_t length, uint32_t metadata_size)
{
	uint32_t aad_size = metadata_size - V2_SM4_GCM_HEADER_BYTES;
	uint8_t *aad, *tag;
	sm4_gcm_env ctx;
	int result = ACK_SUCCESS;

	if (aad_size > 512 || length > 512 ||
	    (uintptr_t)data != (uintptr_t)metadata + metadata_size)
		return ACK_ERR_INVALID_ID;

	aad = metadata + V2_SM4_GCM_HEADER_BYTES;
	tag = metadata + V2_SM4_GCM_IV_BYTES;
	HAL_SM4_GCM_Decrypt_Init(&ctx, metadata, V2_SM4_GCM_IV_BYTES);
	ctx.counter[15] = 2;
	if (encrypt && length)
		HAL_SM4_CTR_Crypt(ctx.counter, data, length, data);

	/* Feed AAD and ciphertext as separate GHASH inputs with padding. */
	HAL_SM4_GCM_Decrypt_Update(&ctx, NULL, NULL, 0, aad, aad_size);
	HAL_SM4_GCM_Decrypt_Update(&ctx, NULL, NULL, 0, data, length);
	ctx.aad_size = aad_size;
	ctx.data_size = length;
	HAL_SM4_GCM_Decrypt_Final(&ctx, ctx.prime, 0);

	if (encrypt) {
		memcpy(tag, ctx.prime, V2_SM4_GCM_TAG_BYTES);
	} else {
		/* 累积比较整个标签，通过后才把密文原地解密。 */
		unsigned int diff = 0;

		for (unsigned int i = 0; i < V2_SM4_GCM_TAG_BYTES; ++i)
			diff |= tag[i] ^ ctx.prime[i];
		if (diff)
			result = ACK_ERR_DECRYPT_FAIL;
		else if (length)
			HAL_SM4_CTR_Crypt(ctx.counter, data, length, data);
	}

	trng_clear(&ctx, sizeof(ctx));
	return result;
}

/**
 * @brief SM4 通用加解密接口，按密钥槽执行 ECB、CBC 或 GCM。
 * @param id 密钥槽，IDx_OTP_SM4（2）或 IDx_TMP_SM4（5）。
 * @param mode 加密模式，SM4_MODE_ECB、SM4_MODE_CBC 或 SM4_MODE_GCM。
 * @param op 操作类型，SM4_OP_ENCRYPT 或 SM4_OP_DECRYPT。
 * @param iv ECB 可传 NULL。CBC 指向 16 字节 IV。GCM 依次存放 12 字节 IV、
 *           16 字节认证标签和附加认证数据（AAD），加密时写入标签，解密时校验标签。
 * @param input 输入明文或密文。GCM 数据紧跟在 IV、标签和 AAD 后面。
 * @param output 输出缓冲区，至少容纳 length 字节。GCM 要求与 input 指向同一地址。
 * @param length 数据字节数。ECB 和 CBC 要求非零且是 16 的倍数。
 *               GCM 的数据和 AAD 各允许 0 到 512 字节。
 * @param iv_len ECB 传 0，CBC 传 16，GCM 传 IV、标签和 AAD 的总字节数（28 + AAD 长度）。
 * @retval ACK_SUCCESS 成功（0）。
 * @retval ACK_ERR_INVALID_ID 槽位、模式、方向、缓冲区布局或长度参数有误。
 * @retval ACK_SLOT_NO_SET 密钥槽中没有有效密钥。
 * @retval ACK_ERR_GENERIC 密钥扩展或 ECB、CBC 分组运算失败。
 * @retval ACK_ERR_DECRYPT_FAIL GCM 认证标签校验失败。
 */
int SM4_enc_dec_process(key_id_x id, sm4_mode_t mode, sm4_op_t op,
			uint8_t *iv, uint8_t *input, uint8_t *output, uint32_t length,
			uint32_t iv_len)
{
	uint8_t feedback[16], block[16];
	uint8_t *key;
	const uint8_t *source;
	bool cbc = mode == SM4_MODE_CBC;
	bool gcm = mode == SM4_MODE_GCM;
	bool encrypt = op == SM4_OP_ENCRYPT;
	HAL_StatusTypeDef (*crypt)(const uint8_t *, uint8_t *, uint32_t);

	if ((id != IDx_OTP_SM4 && id != IDx_TMP_SM4) ||
	    (unsigned)mode > SM4_MODE_GCM || (unsigned)op > SM4_OP_DECRYPT ||
	    (cbc && iv_len != SM4_BLOCK_SIZE) ||
	    (!gcm && (!length || length % SM4_BLOCK_SIZE)))
		return ACK_ERR_INVALID_ID;
	if (!key_buffers.valid[id])
		return ACK_SLOT_NO_SET;
	key = key_buffer(id);
	if (HAL_SM4_KeyExpansion(key) != HAL_OK)
		return ACK_ERR_GENERIC;

	if (gcm) {
		if (input != output)
			return ACK_ERR_INVALID_ID;
		return sm4_gcm(encrypt, iv, output, length, iv_len);
	}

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
			/* 下一块 CBC 运算使用这一块的密文作为反馈。 */
			memcpy(feedback, encrypt ? output : block, sizeof(feedback));
		}
	}
	return ACK_SUCCESS;
}

/**
 * @brief 采集 256 位 TRNG 数据，执行单比特、扑克和游程自检。
 * @param attempts 允许的采样总次数，至少为 1。
 * @retval ACK_SUCCESS 三项自检通过。
 * @retval ACK_ERR_GENERIC 硬件采样失败或统计检查耗尽次数。
 */
static int trng_selftest(unsigned int attempts)
{
	_Alignas(uint32_t) uint8_t sample[32];
	unsigned int freq[16];
	uint32_t history;
	unsigned int ones, pairs;
	int ret;

retry:
	/* 只重试统计异常，每次从硬件重新取一个完整样本。 */
	ret = trng_derive_key(sample, sizeof(sample));
	if (ret != ACK_SUCCESS)
		return ret;

	/* 用首位的反值填充历史，避免未满 32 位时误报长游程。 */
	history = (sample[0] & 1u) - 1u;
	ones = 0;
	pairs = 0;
	memset(freq, 0, sizeof(freq));
	for (size_t i = 0; i < sizeof(sample); i++) {
		unsigned int b = sample[i];

		/* 累计同类半字节对数，等价于最终比较各频数的平方和。 */
		pairs += freq[b & 15u]++;
		pairs += freq[b >> 4]++;
		for (unsigned int j = 0; j < 8; j++) {
			unsigned int bit = b & 1u;

			b >>= 1;
			ones += bit;
			history = (history << 1) | bit;
			if (history + 1u <= 1u)
				goto fail;
		}
	}
	/* 平方和等于 64 + 2*pairs，保留原来的门限 450。 */
	if (ones < 104 || ones > 152 || pairs > 193)
		goto fail;
out:
	/* 只复检统计失败。下次取数会覆盖完整样本，取数失败会清除缓冲区。 */
	if (ret != ACK_SUCCESS && --attempts)
		goto retry;
	memset(sample, 0, sizeof(sample));
	return ret;
fail:
	ret = ACK_ERR_GENERIC;
	goto out;
}

/* 串口自检返回当次结果，启动复检由启动路径单独启用。 */
int Security_TRNG_SelfTest(void)
{
	return trng_selftest(1);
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

/**
 * @brief 从 OTP 读取 8 字节批次号或 UID。
 * @param address 批次号偏移 0，或 UID 偏移 0x170。
 * @param identity 输出缓冲区，至少 8 字节。
 * @param size 要读取的字节数，必须为 8。
 * @return 成功或读取失败时返回 HAL 状态。偏移或长度无效、命中读保护时返回对应错误码。
 */
int v2_identity_read(uint32_t address, uint8_t *identity, uint32_t size)
{
	uint8_t block[32];
	int ret;

	if (size != 8 || (address != 0 && address != 0x170))
		return ACK_ERR_INVALID_ID;
	/* 先检查所在块的读保护，避免把 ROM 屏蔽后的 0xFF 当作有效标识。 */
	if (v2_otp_read_is_masked(address & ~31u, sizeof(block)))
		return ACK_ERR_GENERIC;
	/* Each identity field lies in one OTP block. The ROM may fill all 32 bytes. */
	ret = HAL_OTP_Read(address, block, 8);
	if (ret == HAL_OK)
		memcpy(identity, block, 8);
	return ret;
}

/**
 * @brief 使用自检输入的密钥执行一次 SM4 单块加密，供 NO3 对照结果。
 * @param key 16 字节测试向量，同时作为密钥和明文。
 * @param out 密文输出缓冲区，至少 16 字节。
 * @param size 加密长度，必须为 16 字节。
 * @retval ACK_SUCCESS 已输出密文。
 * @retval ACK_ERR_INVALID_ID 长度无效。
 * @retval ACK_ERR_GENERIC 密钥扩展或加密失败。
 */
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
	EQ(V2_SM2_ENCRYPT_PUBLIC_KEY_LENGTH, SIZE_64),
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
/* 用命令号定位该命令在 rules 中的首字节。 */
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
	[V2_SM2_DECRYPT] = 0x23,
	[V2_SM2_SIGN] = 0x2d,
	[V2_SM2_VERIFY] = 0x37,
	[V2_SM3] = 0x3f,
	[V2_SM4] = 0x46,
	[V2_UID] = 0x4f,
	[V2_SM4_KAT] = 0x51,
};

/**
 * @brief 按命令规则校验共享缓冲区、参数长度，以及所需的 OTP 槽口令。
 * @param operation 已确认在范围内的 V2 命令编号。
 * @param a 已复制到 M 模式栈上的请求字数组。
 * @return 校验通过返回 ACK_SUCCESS，参数有误返回 ACK_ERR_INVALID_ID，
 *         口令校验或装载 OTP 槽失败时返回其错误码。
 */
int v2_check_request(uint32_t operation, const uint32_t *a)
{
	const uint8_t *r = rules + rule_offset[operation];
	uint8_t rule;

	while ((rule = *r++) != 0) {
		uint32_t value = a[rule & 0x0f];
		uint32_t code = rule >> 4;
		uint32_t kind = CHECK_RANGE;

		if (code == 0x0f) {
			code = *r++;
			kind = code >> 5;
			code &= 0x1f;
			/* For an OTP key, check the password and load the matching slot. */
			if (kind == CHECK_AUTH) {
				if (a[0] == code)
					return Load_sram_otp(a[0], (const char *)(uintptr_t)value);
				continue;
			}
		}
		uint32_t rhs = code < SIZE_8 ? a[code] :
			code == MAX_BULK ? 0x20000 : constants[code - SIZE_8];
		switch (kind) {
		case CHECK_RANGE:
			if (value == 0 && (!rhs || code == PASSWORD))
				break;
			/* 用偏移和剩余空间比较，避免用地址加长度时发生回绕。 */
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
		}
	}
	return ACK_SUCCESS;
}

/* Expand numeric C macros before turning them into assembly text. */
#define ASM_VALUE_(value) #value
#define ASM_VALUE(value) ASM_VALUE_(value)
#define V2_LOCAL_FRAME 0x40
/* M 模式中断栈帧中 a0 和 a1 的保存偏移。 */
#define MACHINE_SAVED_A0 0x3c
#define MACHINE_SAVED_A1 0x38

/* Reserve IWDT1 during V2 services. Leave an already-running ROM watchdog alone. */
#define V2_WATCHDOG_TICKS 0x10000

extern void v2_fatal_reset(void) __attribute__((noreturn));


/**
 * @brief 在 IWDT1 空闲时启动看门狗。
 * @return 本次请求启动时返回 1，IWDT1 已在运行时返回 0。
 */
__attribute__((used, noipa, section(".text.v2_watchdog")))
int v2_watchdog_start(void)
{
    volatile uint32_t *control = (volatile uint32_t *)(SEC_IWDT1_ADDR + 4u);

    if (*control & 1u)
        return 0;

    (void)HAL_IWDG_Init((reg_iwdg_t *)SEC_IWDT1_ADDR, V2_WATCHDOG_TICKS);
    return 1;
}

/**
 * @brief 关闭全局中断，启动或沿用看门狗并等待复位。
 */
__attribute__((used, noipa, noreturn, section(".text.v2_watchdog")))
void v2_fatal_reset(void)
{
    __disable_irq();
    (void)v2_watchdog_start();
    for (;;)
        ;
}

/**
 * @brief 切换到 M 模式栈，保存中断现场，分发中断后恢复现场并返回。
 */
extern void v2_machine_entry(void);
extern uint8_t v2_machine_stack_top[];
extern uint8_t v2_machine_stack_guard[];

__asm__(
	".pushsection .text.v2_machine_entry,\"ax\",@progbits\n"
	/* 按 256 字节对齐直连中断入口，供 mtvec 使用。 */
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
	/* 在新 M 模式栈上建帧，把 mscratch 中的原栈指针取出。 */
	".Lmachine_outer:\n"
	"addi sp, sp, -0x60\n"
	"sw t0, 0x1c(sp)\n"
	"csrrw t0, mscratch, zero\n"
	/* 保存原栈指针、参数寄存器和临时寄存器，供中断返回时恢复。 */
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
	/* Preserve the interrupted context and select the service key buffers. */
	"sw s11, 0x54(sp)\n"
	"la s11, v2_key_buffers\n"
	"li gp, 0x10138800\n"
	/* 保存返回地址、中断原因和状态，嵌套中断也各自保存一份。 */
	"csrr t0, mepc\n"
	"sw t0, 0x48(sp)\n"
	"csrr t1, mcause\n"
	"sw t1, 0x44(sp)\n"
	"csrr t2, mstatus\n"
	"sw t2, 0x40(sp)\n"
	/* Reject synchronous faults before dispatching pending CLIC interrupts. */
	"bgez t1, v2_fatal_reset\n"
	/* ROM IRQ30 reads the interrupted registers at fixed offsets from sp. */
	".Lmachine_dispatch:\n"
	"csrrwi t0, 0x345, 8\n"
	"beqz t0, .Lmachine_exit\n"
	"lw t0, 0(t0)\n"
	"jalr t0\n"
	"csrci mstatus, 8\n"
	"j .Lmachine_dispatch\n"
	/* 仅在最外层返回时把 M 模式栈顶重新装入 mscratch。 */
	".Lmachine_exit:\n"
	/* The linker checks the alignment needed to load the stack top with LUI. */
	"lui t0, %hi(v2_machine_stack_top)\n"
	"addi t1, sp, 0x60\n"
	"bne t0, t1, .Lmachine_restore\n"
	"csrw mscratch, t0\n"
	/* 恢复通用寄存器，再恢复异常状态和被中断代码的栈。 */
	".Lmachine_restore:\n"
	"lw gp, 0x50(sp)\n"
	"lw s11, 0x54(sp)\n"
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
	/* 用 a0 暂存待恢复的 CSR，最后才恢复 a0 及 sp 并执行 mret。 */
	"lw a0, 0x40(sp)\n"
	"csrw mstatus, a0\n"
	"lw a0, 0x44(sp)\n"
	"csrw mcause, a0\n"
	"lw a0, 0x48(sp)\n"
	"csrw mepc, a0\n"
	"lw a0, " ASM_VALUE(MACHINE_SAVED_A0) "(sp)\n"
	"lw sp, 0x4c(sp)\n"
	"mret\n"
	/* 检测到 M 栈越过保留区时，切到栈顶进入复位流程。 */
	".Lmachine_overflow:\n"
	"lui sp, %hi(v2_machine_stack_top)\n"
	"li gp, 0x10138800\n"
	"j v2_fatal_reset\n"
	".option pop\n"
	".size v2_machine_entry, .-v2_machine_entry\n"
	".popsection\n"
);


/**
 * @brief 把已校验的请求参数装入寄存器，再按命令号跳转到对应服务。
 * @param op 已确认在范围内的 V2 命令编号。
 * @param args M 模式栈中保存的请求参数，前 8 项用于 a0 到 a7。
 * @return 目标服务返回的状态码。
 */
int v2_invoke(uint32_t op, const uint32_t *args);

__asm__(
    ".pushsection .text.v2_invoke,\"ax\",@progbits\n"
    ".global v2_invoke\n"
    ".type v2_invoke,@function\n"
    "v2_invoke:\n"
    /* 按命令号取 16 位有符号偏移，再加表基址得到目标函数。 */
    "slli a0, a0, 1\n"
    "la t1, .Lswint_ops\n"
    "add t0, a0, t1\n"
    "lh t0, 0(t0)\n"
    "add t0, t0, t1\n"
    /* 从请求副本加载 a0–a7，最后加载 a1 以保留数组基址。 */
    "lw a0, 0(a1)\n"
    "lw a2, 8(a1)\n"
    "lw a3, 12(a1)\n"
    "lw a4, 16(a1)\n"
    "lw a5, 20(a1)\n"
    "lw a6, 24(a1)\n"
    "lw a7, 28(a1)\n"
    "lw a1, 4(a1)\n"
    "jr t0\n"
    ".size v2_invoke, .-v2_invoke\n"
    ".balign 2\n"
	/* 表顺序与共享接口的命令枚举一致，每项存到表首的偏移。 */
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

/**
 * @brief 处理 IRQ26 请求，校验并执行命令，再把返回状态写回保存的 a0。
 * @param frame M 模式入口保存的寄存器现场。a0 保存命令号，a1 保存共享请求地址。
 */
__attribute__((used, noipa, aligned(4), section(".text.v2_swint_entry")))
void v2_dispatch_request(uint32_t *frame)
{
    uint32_t op = frame[MACHINE_SAVED_A0 / sizeof(*frame)];
    uint32_t address = frame[MACHINE_SAVED_A1 / sizeof(*frame)];
    uint32_t a[V2_REQUEST_WORDS];
    int result = ACK_ERR_INVALID_ID;
    int owns_watchdog = 0;

    /* 先检查命令号、完整请求的共享内存范围和 4 字节对齐。 */
    if (op < V2_OPERATION_COUNT &&
        address - V2_SHARED_BASE <= V2_SHARED_BYTES - sizeof(a) &&
        !(address & (V2_REQUEST_ALIGNMENT - 1))) {
        owns_watchdog = v2_watchdog_start();
        /* 在 M 模式栈上拷贝请求，再对同一份副本做校验和分发。 */
        memcpy(a, (const void *)(uintptr_t)address, sizeof(a));
        result = v2_check_request(op, a);
        if (result == ACK_SUCCESS)
            result = v2_invoke(op, a);
    }

    /* 把状态放进调用方的 a0，只停自己启动的看门狗，最后清除 IRQ26 请求。 */
    frame[MACHINE_SAVED_A0 / sizeof(*frame)] = (uint32_t)result;
    if (owns_watchdog)
        *(volatile uint32_t *)(SEC_IWDT1_ADDR + 4u) = 0;
    *(volatile uint32_t *)0x40022028u = 0;
}


/**
 * @brief Pass the interrupt frame to the C handler for NO3 IRQ26.
 */
extern void v2_swint_entry(void);

__asm__(
    ".pushsection .text.v2_swint_entry,\"ax\",@progbits\n"
    ".balign 4\n"
    ".global v2_swint_entry\n"
    ".type v2_swint_entry,@function\n"
    "v2_swint_entry:\n"
    "mv a0, sp\n"
    "j v2_dispatch_request\n"
    ".size v2_swint_entry, .-v2_swint_entry\n"
    ".popsection\n"
);

/**
 * @brief 初始化安全 SRAM、PMP 和中断入口，执行 TRNG 启动自检。
 * @note 自检通过后设置 ROM 下一阶段使用 U 模式。
 */
void otp_patch_init(void)
{
	uint32_t cfg, clic_base, otbn_base;

	memset(&v2_key_buffers, 0, sizeof(v2_key_buffers));
	// next_random = 1;

	/* Deny U-mode access to the secure TRNG and OTBN MMIO window. */
	__set_PMPADDRx(0, RAM_PMPADDR_1M);
	__set_PMPADDRx(1, (PERIPH_ADDR >> 2) | ((0x20000 - 1) >> 3));
	__set_PMPADDRx(2, Peri_PMPADDR_256M);
	__set_PMPADDRx(3, ISR_PMPADDR_E000);
	/* 按规则编号写入四组权限。高优先级规则 1 屏蔽安全外设窗口。 */
	cfg = ((PMP_A_NAPOT | PMP_R | PMP_W) << 24) |
	      ((PMP_A_NAPOT | PMP_R | PMP_W) << 16) | (PMP_A_NAPOT << 8) |
	      (PMP_A_NAPOT | PMP_R | PMP_W | PMP_X);
	__asm__ volatile ("csrw pmpcfg0, %0" :: "r"(cfg) : "memory");

	/* The IRQ26 entry passes the protected frame to the C service dispatcher. */
	rv_set_int_isr(SYSC_SEC_CPU_IRQN, v2_swint_entry);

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
	/* 关中断期间安装安全栈顶和 M 模式中断入口。 */
	__asm__ volatile("csrw mscratch, %0\n\tcsrw mtvec, %1"
	                 :: "r"(v2_machine_stack_top), "r"(v2_machine_entry) : "memory");
	__enable_irq();

	/* 启动统计检查最多采样三次，包含首次采样和两次复检。 */
	if (trng_selftest(3) != ACK_SUCCESS)
		v2_fatal_reset();

	goto_next_mstatus.mpp = 0;

	// uint32_t mstatus = __get_MSTATUS();
	// MODIFY_REG(mstatus, 3<<11, 0);
	// __set_MSTATUS(mstatus);
}


#include "ls_msp_otp_ctrl.h"

/* 硬件 OTP 使用寄存器判断读保护，读写调用 ECO ROM。 */

/**
 * @brief 从硬件读保护位判断本次 OTP 读取是否有数据被 ROM 屏蔽。
 * @param start 32 字节对齐的 OTP 起始偏移。
 * @param span 读取覆盖的字节数，取 32 或 64。
 * @return 任一块受读保护时返回 true，否则返回 false。
 */
static inline bool v2_otp_read_is_masked(uint32_t start, uint32_t span)
{
    return ((OTP_CTRL->RD_FORBIDDEN_ADDR[0] >> (start / 32)) & (span / 16 - 1u)) != 0;
}

/* Preserve the SDK call signatures while using the fixed ECO ROM entry points. */
typedef HAL_StatusTypeDef (*otp_rom_call)(uint32_t, uint8_t *, uint32_t);

/**
 * @brief 按 SDK 的参数顺序调用 ECO ROM 的 OTP 读取入口。
 * @param offset OTP 起始偏移。
 * @param data 接收缓冲区。调用方按 ROM 读保护行为为涉及的保护块预留空间。
 * @param length 请求读取的字节数。
 * @return ECO ROM 返回的 HAL 状态。
 */
__attribute__((used, noipa, section(".text.rom_stubs")))
HAL_StatusTypeDef v2_otp_read_veneer(uint32_t offset, uint8_t *data, uint32_t length)
{
    return ((otp_rom_call)(uintptr_t)0x010080beu)(offset, data, length);
}

/**
 * @brief 按 SDK 的参数顺序调用 ECO ROM 的 OTP 编程入口。
 * @param offset OTP 起始偏移。
 * @param data 待编程的数据。
 * @param length 请求编程的字节数。
 * @return ECO ROM 返回的 HAL 状态。
 */
__attribute__((used, noipa, section(".text.rom_stubs")))
HAL_StatusTypeDef v2_otp_write_veneer(uint32_t offset, uint8_t *data, uint32_t length)
{
    return ((otp_rom_call)(uintptr_t)0x01008230u)(offset, data, length);
}

/* 构建脚本从已验证的 QSH ROM 清单生成辅助例程。 */
#include "v2_rom_helpers.inc"
