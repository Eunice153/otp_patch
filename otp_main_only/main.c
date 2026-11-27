#include <string.h>
#include <stdlib.h>
#include "ls_hal_sm4.h"
#include "platform.h"
#include "ls_soc_gpio.h"
#include "log.h"
#include "otp_patch.h"
#include "ls_hal_sha.h"

#include <stddef.h>//null
#include "log.h"
#include "ls_hal_sm4.h"
#include "ls_msp_sm4.h"

#include "ls_hal_sha.h"
#include "ls_msp_sha.h"
#include"reg_sha_type.h"
#include "field_manipulate.h"
#include "ls_dbg.h"
#include "compile_flag.h"

#include "ls_hal_otbn_sm2.h"
#include "ls_hal_otbn_sha.h"
#include "ls_hal_otbn_ecc256.h"
#include "ls_hal_otbn_ecc384.h"
#include "boot.h"
#include "ls_otbn_ecc.h"
#include "ls_hal_iwdgv2.h"
#include "ls_hal_trng.h"
#include "platform.h"
#include "reg_sec_pmu_rg.h"

/*new_include*/
#include "ls_hal_otp_ctrl.h"
#include "ls_msp_otp_ctrl.h"

#include "ls_hal_otbn_sha.h"

#include "otp_patch.h"

#define SM2_DECRYPT_C1C3C2_STANDARD_MODE        (true)
/* Exercise cryptographic services through the shared V2 request gate. */
#include "asm_swint.h"
#include "ls_hal_flash.h"
#include "ls_soc_gpio.h"
#include "platform.h"
// #include "sleep.h"
#include "log.h"
#include <stdio.h>
#include <string.h>
#include "hal_flash_int.h"
#include "otp_patch.h"
#include "swint_call_asm.h"

#define DERIVED_KEY_LEN 32
#define SESSION_KEY_LEN 32
#define SALT_LEN 32

// 定义一个全局变量来记录抓取到的中断号
volatile uint32_t trapped_irq = 0;
volatile uint32_t final_irq = 0;

// 分开写两个处理函数
void handler_26(void) {
    final_irq = 26;
    cpu_intr_sec_clr(); // 清除 0x40022028
}

void handler_27(void) {
    final_irq = 27;
    cpu_intr_sec_clr(); // 清除 0x40022028
}


void debug_verify_irq_number(void) {
	rv_set_int_isr(26, handler_26);
	rv_set_int_isr(27, handler_27);

	// 使用字节指针，操作偏移为 1 的使能位
	uint32_t ids[] = {26,27};
	for(int i=0; i<2; i++) {
		uint32_t base = 0xE0801000 + ids[i] * 4;
		*(volatile uint8_t *)(base + 1) = 0x1;    // IE: 使能
		*(volatile uint8_t *)(base + 2) = 0x03;    // ATTR: 电平触发, M-Mode
		// *(volatile uint8_t *)(base + 3) = 0xEE;   // CTL: 设置较高优先级
	}
	cpu_intr_sec_unmask();

	enable_global_irq();

	LOG_I("Triggering...");
	cpu_intr_sec_activate();

	for(volatile int i=0; i<1000; i++) __asm("nop");

	int found_any = 0;
	for(int i = 16; i < IRQN_MAX; i++) {
		// 读取 CLICINTIP (Pending 寄存器)
		uint8_t pending = *(volatile uint8_t *)(0xE0801000 + i * 4);
		if(pending& 0x1) {
		LOG_I("!!! SUCCESS: Found Active IRQ ID: %d !!!", i);
		found_any = 1;
		}
	}

	if(!found_any) {
		LOG_E("Even with full scan, no Pending bit found. The trigger signal might not be reaching CLIC.");
	}

	if (final_irq != 0) {
		LOG_I("Verified! Target IRQ is %d", final_irq);
		trapped_irq = final_irq; // 传回全局变量
	}
}

#include "field_manipulate.h"//reg

/*设置密码（预期结果）
 1.OTP未初始化密码直接密码校验返回未设置密码错误码
 2.第一次设置密码
 3.再次设置同样密码，返回密码已经存在错误码
 4.用正确密码校验
 5.用错误密码校验，返回权限不足错误码
 */
int Varify_Set_password_or_check()
{
	const char *ok_pwd    = "Abcd1234Efghijkm";   // 12字节，满足 12~32
	const char *wrong_pwd = "Wrong1234Abc";
	int ret;

	//如果 OTP 未初始化密码，直接校验
	ret=Invoke_Check_password(ok_pwd);
	if (ret!=(-8)) {
		LOG_I("init Check_password failed = %d", ret);
		while(1);
	}

	ret = Invoke_Set_password(ok_pwd);
	if (ret!=0) {
		LOG_I("init password failed = %d", ret);
		while (1);
	}

	//再次调用同一密码：报错密码已经设置
	ret = Invoke_Set_password(ok_pwd);
	if (ret!=(-7)) {
		LOG_I("Varify1 password failed = %d", ret);
		while (1);
	}

	//校验密码密码正确
	ret=Invoke_Check_password(ok_pwd);
	if (ret!=0) {
		LOG_I("Varify1 Check_password failed = %d", ret);
		while(1);
	}

	// 错误密码：应返回 -3 (ACK_ERR_NO_PERMISSION)
	ret = Invoke_Check_password(wrong_pwd);
	if (ret !=-3) {
		LOG_I("Varify2 Check_password failed = %d", ret);
		while (1);
	}
	LOG_I("====Set_password、Check_password PASS ====");
	return 0;
}


int Verify_Key_Lifecycle_Flow(void)
{
	const char *ok_pwd    = "Abcd1234Efghijkm";
	const char *wrong_pwd = "Wrong1234Abc";
	int ret;

	/* 选一个完整流程 ID：TMP_SM4 <-> OTP_SM4 */
	key_id_x tmp_id = IDx_TMP_SM4;   // 5
	key_id_x otp_id = IDx_OTP_SM4;   // 2


	/* 生成 TMP key */
	ret = Invoke_GenerateKey(tmp_id);
	if (ret != 0) {
		LOG_I("GenerateKey failed = %d", ret);
		while (1);
	}

	/* 错误密码销毁 OTP，拒绝（槽位已空则先返回 SLOT_NO_SET） */
	ret = Invoke_DestroyKey(otp_id, ok_pwd);
	if (ret != -8) {
		LOG_I("DestroyKey(otp ok_pwd1) failed = %d", ret);
		while (1);
	}

	/* 用错误密码 StoreKey，拒绝 */
	ret = Invoke_StoreKey(tmp_id, wrong_pwd);
	if (ret != -3) {
		LOG_I("StoreKey(wrong pwd) failed = %d", ret);
		while (1);
	}

	/* 将 TMP key 存入 OTP（首次应成功） */
	ret = Invoke_StoreKey(tmp_id, ok_pwd);
	if (ret != 0) {
		LOG_I("StoreKey(ok pwd1) failed = %d", ret);
		while (1);
	}

	/* 将 TMP key 存入 OTP（重复 ACK_SLOT_EXISTED） */
	ret = Invoke_StoreKey(tmp_id, ok_pwd);
	if (ret != -7) {
		LOG_I("StoreKey(ok pwd2) failed = %d", ret);
		while (1);
	}

	/* 错误密码加载拒绝 */
	ret = Invoke_Load_sram_otp(otp_id, wrong_pwd);
	if (ret != -3) {
		LOG_I("Load_sram_otp(wrong pwd) failed = %d", ret);
		while (1);
	}

	/* 从 OTP 槽加载到 SRAM（正确密码） */
	ret = Invoke_Load_sram_otp(otp_id, ok_pwd);
	if (ret != 0) {
		LOG_I("Load_sram_otp failed = %d", ret);
		while (1);
	}


	/* 先销毁 TMP key（不需要密码） */
	ret = Invoke_DestroyKey(tmp_id, ok_pwd);   // 参数会被忽略（TMP 分支）
	if (ret != 0) {
		LOG_I("DestroyKey(tmp) failed = %d", ret);
		while (1);
	}

	/* 错误密码销毁 OTP，拒绝 */
	ret = Invoke_DestroyKey(otp_id, wrong_pwd);
	if (ret != -3) {
		LOG_I("DestroyKey(otp wrong pwd) failed = %d", ret);
		while (1);
	}

	/* 销毁 OTP key（需要正确密码） */
	ret = Invoke_DestroyKey(otp_id, ok_pwd);
	if (ret != 0) {
		LOG_I("DestroyKey(otp ok_pwd2) failed = %d", ret);
		while (1);
	}

	LOG_I("====SM4 GenerateKey、StoreKey、Load_sram_otp、DestroyKey PASS ====");
	return 0;
}

int Verify_All_Key_Slots_Flow(void)
{
	const char *ok_pwd = "Abcd1234Efghijkm";
	int ret;

	key_id_x tmp_ids[3] = {IDx_TMP_SM2_DEC, IDx_TMP_SM2_SIGN, IDx_TMP_SM4};
	key_id_x otp_ids[3] = {IDx_OTP_SM2_DEC, IDx_OTP_SM2_SIGN, IDx_OTP_SM4};

	// ret = Invoke_Set_password(ok_pwd);
	// if (ret != ACK_SUCCESS && ret != ACK_SLOT_EXISTED) {
	// 	LOG_I("Set_password failed = %d", ret);
	// 	while (1);
	// }

	for (int i = 0; i < 3; i++) {
		ret = Invoke_GenerateKey(tmp_ids[i]);
		if (ret != 0) {
			LOG_I("GenerateKey[%d] failed = %d", i, ret);
			while (1);
		}

		ret = Invoke_StoreKey(tmp_ids[i], ok_pwd);
		if (ret != 0 && ret != -7) {
			LOG_I("StoreKey[%d] failed = %d", i, ret);
			while (1);
		}

		ret = Invoke_Load_sram_otp(otp_ids[i], ok_pwd);
		if (ret != 0) {
			LOG_I("Load_sram_otp[%d] failed = %d", i, ret);
			while (1);
		}
		// ret = Invoke_DestroyKey(otp_ids[i], ok_pwd);
		// if (ret != 0) {
		// 	LOG_I("DestroyKey(otp ok) failed = %d", ret);
		// 	while (1);
		// }
	}

	LOG_I("====All_key GenerateKey、StoreKey、Load_sram_otp PASS ====");
	return 0;
}
/**
 * @brief 按调用方提供的长度打印十六进制字节，每 32 字节换行。
 * @param header 日志标签。
 * @param data 待打印的数据。
 * @param length 可读数据的字节数。
 */
static void dump_hex(const char *header, const uint8_t *data, size_t length)
{
	LOG_I("%s: ", header);
	for (size_t i = 0; i < length; i++) {
		LOG_RAW("%02X ", data[i]);
		if ((i + 1) % 32 == 0 && i + 1 < length)
			LOG_RAW("\r\n");
	}
	LOG_RAW("\r\n");
}
int Verify_Driver_Integrity_Loopback(const char *password)
{
	int ret;
	uint8_t pubkey_ref[64] = {0};   // 参考公钥 (来自 ID 3)
	uint8_t pubkey_otp[64] = {0};   // 根公钥 (来自 ID 0)
	uint8_t ciphertext[128] = {0};
	uint8_t pubkey_final[64] = {0}; // 最终解密后的公钥 (来自 ID 4)

	// 获取 ID 0 的公钥，加载到 ID 6，作为后续解密包的“加密者”
	ret = Invoke_GetPubKey(0, pubkey_otp);
	if (ret != 0) { LOG_I("Get ID0 PubKey fail: %d", ret); while(1); }

	ret = Invoke_LoadPublicKey(pubkey_otp);
	if (ret != 0) { LOG_I("Load ID6 PubKey fail: %d", ret); while(1); }

	// 在临时槽位 ID 3 生成一个新密钥（驱动允许导出 ID 3）
	ret = Invoke_GenerateKey(3);
	if (ret != 0) { LOG_I("Gen ID3 Key fail: %d", ret); while(1); }

	// 记录 ID 3 的公钥，用于最后比对
	ret = Invoke_GetPubKey(3, pubkey_ref);
	if (ret != 0) { LOG_I("Get ID3 PubKey fail: %d", ret); while(1); }

	//  导出 ID 3：用 ID 6 的公钥加密 ID 3 的私钥
	/* Keep the exported private key wrapped to the OTP slot 0 public key. */
	const struct otp_export_request export = {
		.id = IDx_TMP_SM2_DEC, .ciphertext = ciphertext,
		.capacity = sizeof(ciphertext), .standard_mode = true,
	};
	ret = Invoke_ExportKey(&export);
	if (ret != 0) {
		LOG_I("Invoke_ExportKey ID3 failed = %d", ret);
		while (1);
	}

	// 解密导入：使用 ID 0 的私钥解密刚才的包，存入 ID 4
	// decryption_id=0, target_id=4，符合驱动 ImportKey 逻辑
	const struct otp_import_request import = {
		.target = IDx_TMP_SM2_SIGN, .root = IDx_OTP_SM2_DEC,
		.ciphertext = ciphertext, .length = sizeof(ciphertext),
		.standard_mode = true, .password = password,
	};
	ret = Invoke_ImportKey(&import);
	if (ret != 0) {
		LOG_I("Invoke_ImportKey failed = %d", ret);
		while (1);
	}

	// 导出 ID 4 的公钥，看它是否等于 ID 3 的公钥
	ret = Invoke_GetPubKey(4, pubkey_final);
	if (ret != 0) {
		LOG_I("Get ID4 PubKey failed = %d", ret);
		while (1);
	}

	// 最终比对
	dump_hex("pubkey_ref", pubkey_ref, sizeof(pubkey_ref));
	dump_hex("pubkey_final", pubkey_final, sizeof(pubkey_final));
	for (int i = 0; i < 64; i++) {
		if (pubkey_ref[i] != pubkey_final[i]) {
			LOG_I("Data mismatch! Decryption failed to restore key.");
			while (1);
		}

	}

	LOG_I("==== GetPubKey、LoadPublicKey、ExportKey、ImportKey PASS ====");
	return 0;
}
/**
 * @brief 自动化验证 SM2 加解密、签名验签以及 SM4 ECB/CBC 链路
 * 验证逻辑：
 * 1. SM2: 使用 ID 0 公钥加密 -> 使用 ID 0 私钥解密 -> 比对明文
 * 2. SM2: 使用 ID 1 私钥签名 -> 使用 ID 1 公钥验签 -> 校验结果
 * 3. SM4: 使用 ID 2 (OTP) 密钥进行 ECB/CBC 加解密 -> 比对明文
 */
int Verify_Crypto_Full_Path(const char *password)
{
	int ret;
	uint8_t i;

	uint8_t test_plain[16] = {0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x99, 0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF};
	uint8_t cipher_buf[128] = {0};
	uint8_t recover_buf[128] = {0};
	uint8_t pubkey_otp0[64] = {0};
	uint8_t pubkey_otp1[64] = {0};
	uint8_t signature[64] = {0};
	uint8_t digest[32];
	// static uint8_t iv[16] = {0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f};
	uint8_t sm4_iv[16] = {0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f};

	// 获取 ID 0 的公钥用于加密
	ret = Invoke_GetPubKey(0, pubkey_otp0);
	if (ret != 0) { LOG_E("GetPubKey Fail: %d\n", ret); while(1); }

	// V2 生成随机数后使用公钥加密 test_plain。
	ret = Invoke_SM2_encrypt(pubkey_otp0, test_plain, sizeof(test_plain),
				 cipher_buf, sizeof(cipher_buf), true);
	if (ret != 0) { LOG_E("SM2_Enc Fail: %d\n", ret); while(1); }

	// 解密：使用 ID 0 私钥解密
	ret = Invoke_SM2_decryptForward(0, cipher_buf, 96 + sizeof(test_plain),
					 recover_buf, sizeof(test_plain), true,
					 sizeof(recover_buf), password);
	if (ret != 0) { LOG_E("SM2_Dec Fail: %d\n", ret); while(1); }

	// 验证数据
	for (i = 0; i < 16; i++) {
		if (test_plain[i] != recover_buf[i]) {
			LOG_E("SM2 Data Mismatch at %d! (Ref:%02X, Fin:%02X)\n", i, test_plain[i], recover_buf[i]);
			while(1);
		}
	}

	// 对固定明文的完整 SM3 摘要签名，V2 生成随机数。
	Invoke_SM3_cal(test_plain, sizeof(test_plain), digest);
	ret = Invoke_SM2_sign(1, digest, signature, password);
	if (ret != 0) { LOG_E("SM2_Sign Fail: %d\n", ret); while(1); }

	// 获取 ID 1 的公钥用于验签。
	ret = Invoke_GetPubKey(1, pubkey_otp1);
	if (ret != 0) { LOG_E("GetPubKey Fail: %d\n", ret); while(1); }
	ret = Invoke_SM2_verify(pubkey_otp1, digest, signature, sizeof(signature));
	if (ret != 0) { LOG_E("SM2_Verify Fail: %d\n", ret); while(1); }

	/*模拟错误签名验签*/
	signature[0] ^= 0xFF;
	ret = Invoke_SM2_verify(pubkey_otp1, digest, signature, sizeof(signature));

	if(ret!=-1) {
		LOG_E("Failed! correct signature");
		while (1);
	}

	memset(recover_buf, 0, 16);
	// SM4 ECB 加密
	ret = Invoke_SM4_forward(IDx_OTP_SM4, SM4_MODE_ECB, SM4_OP_ENCRYPT, NULL, test_plain, cipher_buf, 16, 0, 16, password);
	if (ret != 0) { LOG_E("SM4_ECB_Enc Fail: %d\n", ret); while(1); }

	// SM4 ECB 解密
	ret = Invoke_SM4_forward(IDx_OTP_SM4, SM4_MODE_ECB, SM4_OP_DECRYPT, NULL, cipher_buf, recover_buf, 16, 0, 16, password);
	if (ret != 0) { LOG_E("SM4_ECB_Dec Fail: %d\n", ret); while(1); }

	// 验证
	for (i = 0; i < 16; i++) {
		if (test_plain[i] != recover_buf[i]) {
			LOG_E("SM4_ECB Mismatch at %d!\n", i);
			while(1);
		}
	}

	memset(recover_buf, 0, 16);

	// SM4 CBC 加密
	ret = Invoke_SM4_forward(IDx_OTP_SM4, SM4_MODE_CBC, SM4_OP_ENCRYPT, sm4_iv, test_plain, cipher_buf, 16, sizeof(sm4_iv), 16, password);
	if (ret != 0) { LOG_E("SM4_CBC_Enc Fail: %d\n", ret); while(1); }

	// SM4 CBC 解密 (注意：IV 在加密后会被更新，解密前需重置为初始状态)
	// memset(sm4_iv, 0, 16);
	ret = Invoke_SM4_forward(IDx_OTP_SM4, SM4_MODE_CBC, SM4_OP_DECRYPT, sm4_iv, cipher_buf, recover_buf, 16, sizeof(sm4_iv), 16, password);
	if (ret != 0) { LOG_E("SM4_CBC_Dec Fail: %d\n", ret); while(1); }

	//验证
	for (i = 0; i < 16; i++) {
		if (test_plain[i] != recover_buf[i]) {
			LOG_E("SM4_CBC Mismatch at %d!\n", i);
			while(1);
		}
	}
	ret = Invoke_SM4_forward(IDx_OTP_SM4, SM4_MODE_CBC, SM4_OP_ENCRYPT, NULL, test_plain, cipher_buf, 16, 0, 16, password);
	if (ret != -2) { LOG_E("SM4_CBC_Enc INVALID_ID Fail: %d\n", ret); while(1); }
	ret = Invoke_SM4_forward(IDx_OTP_SM4, SM4_MODE_CBC, SM4_OP_DECRYPT, NULL, cipher_buf, recover_buf, 16, 0, 16, password);
	if (ret != -2) { LOG_E("SM4_CBC_Dec INVALID_ID Fail: %d\n", ret); while(1); }
	LOG_I("==== SM2、SM4 PASS ====");
	return 0;
}
/**
 * @brief SM3 标准向量测试 (字符串 "abc")
 */
void Verify_SM3_Standard_Vector(void)
{
	//定义输入数据 "abc" (十六进制: 61 62 63)
	const uint8_t test_data[] = "abc";
	uint32_t test_len = 3;

	// 定义国标预期的 32 字节哈希值
	const uint8_t expected_hash[32] = {
		0x66, 0xC7, 0xF0, 0xF4, 0x62, 0xEE, 0xED, 0xD9,
		0xD1, 0xF2, 0xD4, 0x6B, 0xDC, 0x10, 0xE4, 0xE2,
		0x41, 0x67, 0xC4, 0x87, 0x5C, 0xF2, 0xF7, 0xA2,
		0x29, 0x7D, 0xA0, 0x2B, 0x8F, 0x4B, 0xA8, 0xE0
	};

	uint8_t out_hash[32] = {0};
	int mismatch = 0;

	Invoke_SM3_cal(test_data, test_len, out_hash);
	dump_hex("SM3 CAL", out_hash, sizeof(out_hash));
	// 比对逻辑
	for (int i = 0; i < 32; i++) {
		if (out_hash[i] != expected_hash[i]) {
		mismatch = 1;
		LOG_E("Mismatch found at index [%d]: Expected 0x%02X, Got 0x%02X\n", i, expected_hash[i], out_hash[i]);
		while (1);
		}
	}

	// 最终结论输出
	if (mismatch == 0) {
		LOG_I("==== SM3 PASS ====");
	} else {
		LOG_E("!!!! SM3 FAIL !!!!");
		while(1);
	}
}
int main()
{
	// sys_init_none();
	// otp_patch_init();
	log_en = true;
	LOG_INIT();
	LOG_I("enter_main");
	io_cfg_output(PC07);//fpga pin
	io_clr_pin(PC07);//fpga pin
	io_cfg_output(PA12);//fpga pin
	io_clr_pin(PA12);//fpga pin
	io_toggle_pin(PA12);//fpga pin
	// HAL_OTP_CTRL_Init();
	// HAL_OTBN_Init();
	// HAL_OTBN_SM3_Init();
	// HAL_SM4_Init();
	LOG_I("init finished");
/*isr_num*/
	// debug_verify_irq_number();
	//// 如果 trapped_irq 拿到了值，说明中断成功触发
	// if(trapped_irq == 0) {
	// 	LOG_E("No IRQ trapped! Check CLIC or Trigger Source.");
	// } else {
	// 	LOG_I("Verified! IRQ Number is: %d", trapped_irq);
	// }

	const char *password = "Abcd1234Efghijkm";
	int value;

	value =Varify_Set_password_or_check();
	if (value!=0) {
		LOG_E("Varify_Set_password_or_check failed = %d", value);
	}
	// value =Verify_Key_Lifecycle_Flow();//SM4生成随机数、
	// if (value!=0) {
	// 	LOG_E("Varify_Set_password_or_check failed = %d", value);
	// }
	value =Verify_All_Key_Slots_Flow();
	if (value!=0) {
		LOG_E("Verify_All_Key_Slots_Flow failed = %d", value);
	}
	value =Verify_Driver_Integrity_Loopback(password);
	if (value!=0) {
		LOG_E("Verify_Driver_Integrity_Loopback failed = %d", value);
	}
	value =Verify_Crypto_Full_Path(password);
	if (value!=0) {
		LOG_E("Verify_Crypto_Full_Path failed = %d", value);
	}
	Verify_SM3_Standard_Vector();

	/*跑完代码后让看门狗不复位*/
	uint32_t before = READ_REG(*(volatile uint32_t *)0x400A7C00);//0x400A7C00:wdg clk
	WRITE_REG(*(volatile uint32_t *)0x400A7C00, 0x2000);
	uint32_t after = READ_REG(*(volatile uint32_t *)0x400A7C00);
	if (before == after) {
	// 如果值没变，说明在用户模式下没有写权限！
		LOG_E("Write 0x400A7C00 Failed: Unprivileged Access\n");
	} else {
		LOG_I("Write 0x400A7C00 Success!\n");
	}
	before = READ_REG(*(volatile uint32_t *)0x400A7C10);//0x400A7C10:wdg reset
	WRITE_REG(*(volatile uint32_t *)0x400A7C10, 0x2000);
	after = READ_REG(*(volatile uint32_t *)0x400A7C10);
	if (before == after) {
	// 如果值没变，说明在用户模式下没有写权限！
		LOG_E("Write 0x400A7C10 Failed: Unprivileged Access\n");
	} else {
		LOG_I("Write 0x400A7C10 Success!\n");
	}
	return 0;
}
