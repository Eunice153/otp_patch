#include "asm_swint.h"
#include "v2_swint_request.h"
#include "cmd_dispatch.h"

extern int no3_v2_call(uint32_t operation, const struct v2_request *request);

/**
 * @brief 提交 V2 请求，并在 SM2/SM3/SM4 运算期间拉高 PH00 状态脚。
 * @param operation V2 操作号，仅密码运算的 Invoke 使用本包装。
 * @param request V2 请求参数。
 * @return V2 返回的状态码，软件中断传输失败时返回传输错误。
 */
static int v2_call_sm_busy(uint32_t operation, const struct v2_request *request)
{
	int ret;

	crypto_busy_enter();
	ret = no3_v2_call(operation, request);
	crypto_busy_exit();
	return ret;
}

/**
 * @brief 封装设置口令请求，由 V2 将口令摘要写入 OTP。
 * @param input_password_str 以 NUL 结尾的口令字符串。
 * @return V2 返回的状态码，软件中断传输失败时返回传输错误。
 */
int Invoke_Set_password(const char *input_password_str)
{
	const struct v2_request call = { .arg = {
		[V2_SET_PASSWORD_PASSWORD] = (uint32_t)(uintptr_t)(input_password_str),
	} };
	return no3_v2_call(V2_SET_PASSWORD, &call);
}

/**
 * @brief 把本次口令交给 V2 核验。
 * @param input_password_str 以 NUL 结尾的口令字符串。
 * @return V2 返回的状态码，软件中断传输失败时返回传输错误。
 */
int Invoke_Check_password(const char *input_password_str)
{
	const struct v2_request call = { .arg = {
		[V2_CHECK_PASSWORD_PASSWORD] = (uint32_t)(uintptr_t)(input_password_str),
	} };
	return no3_v2_call(V2_CHECK_PASSWORD, &call);
}

/**
 * @brief 请求 V2 用硬件 TRNG 生成指定 TMP 槽的密钥。
 * @param id 目标 TMP 密钥槽。
 * @return V2 返回的状态码，软件中断传输失败时返回传输错误。
 */
int Invoke_GenerateKey(key_id_x id)
{
	const struct v2_request call = { .arg = {
		[V2_GENERATE_KEY_SLOT] = (uint32_t)(uintptr_t)(id),
	} };
	return no3_v2_call(V2_GENERATE_KEY, &call);
}

/**
 * @brief 请求 V2 将 TMP 密钥固化到对应的 OTP 槽。
 * @param id 源 TMP 密钥槽。
 * @param input_password_str 本次固化使用的口令。
 * @return V2 返回的状态码，软件中断传输失败时返回传输错误。
 */
int Invoke_StoreKey(key_id_x id,const char *input_password_str)
{
	const struct v2_request call = { .arg = {
		[V2_STORE_KEY_SLOT] = (uint32_t)(uintptr_t)(id),
		[V2_STORE_KEY_PASSWORD] = (uint32_t)(uintptr_t)(input_password_str),
	} };
	return no3_v2_call(V2_STORE_KEY, &call);
}

/**
 * @brief 请求 V2 校验 OTP 记录并将密钥加载到安全 SRAM。
 * @param id 源 OTP 密钥槽。
 * @param input_password_str 本次加载使用的口令。
 * @return V2 返回的状态码，软件中断传输失败时返回传输错误。
 */
int Invoke_Load_sram_otp(key_id_x id, const char *input_password_str)
{
	const struct v2_request call = { .arg = {
		[V2_LOAD_KEY_SLOT] = (uint32_t)(uintptr_t)id,
		[V2_LOAD_KEY_PASSWORD] = (uint32_t)(uintptr_t)input_password_str,
	} };
	return no3_v2_call(V2_LOAD_KEY, &call);
}

/**
 * @brief 请求 V2 清空 TMP 槽或销毁 OTP 密钥。
 * @param id 待销毁的 OTP 或 TMP 密钥槽。
 * @param input_password_str 销毁 OTP 槽使用的口令，销毁 TMP 槽时可传 NULL。
 * @return V2 返回的状态码，软件中断传输失败时返回传输错误。
 */
int Invoke_DestroyKey(key_id_x id,const char *input_password_str)
{
	const struct v2_request call = { .arg = {
		[V2_DESTROY_KEY_SLOT] = (uint32_t)(uintptr_t)(id),
		[V2_DESTROY_KEY_PASSWORD] = (uint32_t)(uintptr_t)(input_password_str),
	} };
	return no3_v2_call(V2_DESTROY_KEY, &call);
}

/**
 * @brief 请求 V2 用指定槽内的 SM2 私钥计算对应公钥。
 * @param id 源 SM2 私钥槽。
 * @param pubkey 公钥输出缓冲区，至少 64 字节。
 * @return V2 返回的状态码，软件中断传输失败时返回传输错误。
 */
int Invoke_GetPubKey(key_id_x id, uint8_t *pubkey)
{
	const struct v2_request call = { .arg = {
		[V2_GET_PUBLIC_KEY_SLOT] = (uint32_t)(uintptr_t)(id),
		[V2_GET_PUBLIC_KEY_PUBLIC_KEY] = (uint32_t)(uintptr_t)(pubkey),
		[V2_GET_PUBLIC_KEY_CAPACITY] = (uint32_t)(uintptr_t)(0x40),
	} };
	return no3_v2_call(V2_GET_PUBLIC_KEY, &call);
}

/**
 * @brief 把固定 64 字节的外部 SM2 公钥交给 V2 校验并加载。
 * @param pubkey 64 字节 SM2 公钥，依次存放大端 X 和 Y 坐标。
 * @return V2 返回的状态码，软件中断传输失败时返回传输错误。
 */
int Invoke_LoadPublicKey(uint8_t *pubkey)
{
	const struct v2_request call = { .arg = {
		[V2_LOAD_PUBLIC_KEY_PUBLIC_KEY] = (uint32_t)(uintptr_t)(pubkey),
		[V2_LOAD_PUBLIC_KEY_LENGTH] = (uint32_t)(uintptr_t)(0x40),
	} };
	return no3_v2_call(V2_LOAD_PUBLIC_KEY, &call);
}

/**
 * @brief 向 V2 转发密钥导出请求，由已加载的外部公钥加密目标密钥。
 * @param request 包含槽号、密文格式、输出地址及容量和所需口令的请求。
 * @return V2 返回的状态码，软件中断传输失败时返回传输错误。
 */
int Invoke_ExportKey(const struct otp_export_request *request)
{
	const struct v2_request call = { .arg = {
		[V2_EXPORT_KEY_SLOT] = (uint32_t)(uintptr_t)(request->id),
		[V2_EXPORT_KEY_CIPHERTEXT] = (uint32_t)(uintptr_t)(request->ciphertext),
		[V2_EXPORT_KEY_MODE] = (uint32_t)(uintptr_t)(request->standard_mode),
		[V2_EXPORT_KEY_CAPACITY] = (uint32_t)(uintptr_t)(request->capacity),
		[V2_EXPORT_KEY_PASSWORD] = (uint32_t)(uintptr_t)(request->password),
	} };
	return no3_v2_call(V2_EXPORT_KEY, &call);
}

/**
 * @brief 向 V2 转发密钥包，由指定 SM2 私钥解包后加载到 TMP 槽。
 * @param request 包含目标槽、解包槽、密文及其长度、密文格式和所需口令的请求。
 * @return V2 返回的状态码，软件中断传输失败时返回传输错误。
 */
int Invoke_ImportKey(const struct otp_import_request *request)
{
	const struct v2_request call = { .arg = {
		[V2_IMPORT_KEY_TARGET] = (uint32_t)(uintptr_t)(request->target),
		[V2_IMPORT_KEY_ROOT] = (uint32_t)(uintptr_t)(request->root),
		[V2_IMPORT_KEY_CIPHERTEXT] = (uint32_t)(uintptr_t)(request->ciphertext),
		[V2_IMPORT_KEY_MODE] = (uint32_t)(uintptr_t)(request->standard_mode),
		[V2_IMPORT_KEY_LENGTH] = (uint32_t)(uintptr_t)(request->length),
		[V2_IMPORT_KEY_PASSWORD] = (uint32_t)(uintptr_t)(request->password),
	} };
	return no3_v2_call(V2_IMPORT_KEY, &call);
}

/**
 * @brief 把公钥和明文交给 V2，由 V2 生成随机数并加密。
 * @param public_key 64 字节 SM2 公钥，依次存放大端 X 和 Y 坐标。
 * @param plaintext 待加密的明文。
 * @param pt_len 明文长度。
 * @param ciphertext 密文输出缓冲区。
 * @param ct_len 输出容量。
 * @param standard_mode 密文格式，false 用旧格式，true 用新格式。
 * @return V2 返回的状态码，软件中断传输失败时返回传输错误。
 */
int Invoke_SM2_encrypt(const uint8_t *public_key,const uint8_t *plaintext, size_t pt_len,
		uint8_t *ciphertext,size_t ct_len,bool standard_mode)
{
	const struct v2_request call = { .arg = {
		[V2_SM2_ENCRYPT_PUBLIC_KEY] = (uint32_t)(uintptr_t)(public_key),
		[V2_SM2_ENCRYPT_PLAINTEXT] = (uint32_t)(uintptr_t)(plaintext),
		[V2_SM2_ENCRYPT_LENGTH] = (uint32_t)(uintptr_t)(pt_len),
		[V2_SM2_ENCRYPT_CIPHERTEXT] = (uint32_t)(uintptr_t)(ciphertext),
		[V2_SM2_ENCRYPT_CAPACITY] = (uint32_t)(uintptr_t)(ct_len),
		[V2_SM2_ENCRYPT_MODE] = (uint32_t)(uintptr_t)(standard_mode),
		[V2_SM2_ENCRYPT_PUBLIC_KEY_LENGTH] = (uint32_t)(uintptr_t)(0x40),
	} };
	return v2_call_sm_busy(V2_SM2_ENCRYPT, &call);
}

/**
 * @brief 封装不附带口令的 SM2 解密请求。
 * @param id 解密私钥槽。此接口用于 TMP 解密槽。
 * @param ciphertext 待解密的密文。
 * @param ct_len 输入密文的字节数。
 * @param plaintext 明文输出缓冲区。
 * @param pt_len 预期明文长度，也是传给 V2 的输出容量。
 * @param standard_mode 密文格式，false 用旧格式，true 用新格式。
 * @return V2 返回的状态码，软件中断传输失败时返回传输错误。
 */
int Invoke_SM2_decrypt(key_id_x id, const uint8_t *ciphertext, size_t ct_len,
		uint8_t *plaintext, size_t pt_len, bool standard_mode)
{
	const struct v2_request call = { .arg = {
		[V2_SM2_DECRYPT_SLOT] = (uint32_t)(uintptr_t)(id),
		[V2_SM2_DECRYPT_CIPHERTEXT] = (uint32_t)(uintptr_t)(ciphertext),
		[V2_SM2_DECRYPT_CIPHERTEXT_LENGTH] = (uint32_t)(uintptr_t)(ct_len),
		[V2_SM2_DECRYPT_PLAINTEXT] = (uint32_t)(uintptr_t)(plaintext),
		[V2_SM2_DECRYPT_LENGTH] = (uint32_t)(uintptr_t)(pt_len),
		[V2_SM2_DECRYPT_MODE] = (uint32_t)(uintptr_t)(standard_mode),
		[V2_SM2_DECRYPT_CAPACITY] = (uint32_t)(uintptr_t)(pt_len),
		[V2_SM2_DECRYPT_PASSWORD] = (uint32_t)(uintptr_t)(0),
	} };
	return v2_call_sm_busy(V2_SM2_DECRYPT, &call);
}

/**
 * @brief 提交摘要和签名槽，由 V2 在设备内生成签名随机数并签名。
 * @param id OTP 或 TMP 的 SM2 签名槽。
 * @param digest 待签名的 32 字节摘要。
 * @param signature 输出缓冲区，至少 64 字节，依次存放 r 和 s。
 * @param password 使用 OTP 签名槽时提供本次口令，TMP 签名槽可传 NULL。
 * @return V2 返回的状态码，软件中断传输失败时返回传输错误。
 */
int Invoke_SM2_sign(key_id_x id, const uint8_t *digest, uint8_t *signature,
                    const char *password)
{
	/* Pack the digest and signature buffer at the shared V2 ABI offsets. */
	const struct v2_request call = { .arg = {
		[V2_SM2_SIGN_SLOT] = id,
		[V2_SM2_SIGN_DIGEST] = (uint32_t)(uintptr_t)digest,
		[V2_SM2_SIGN_SIGNATURE] = (uint32_t)(uintptr_t)signature,
		[V2_SM2_SIGN_DIGEST_LENGTH] = 32,
		[V2_SM2_SIGN_CAPACITY] = 64,
		[V2_SM2_SIGN_PASSWORD] = (uint32_t)(uintptr_t)password,
	} };
	return v2_call_sm_busy(V2_SM2_SIGN, &call);
}

/**
 * @brief 把外部公钥、摘要和签名交给 V2 验证。
 * @param public_key 64 字节 SM2 公钥，依次存放大端 X 和 Y 坐标。
 * @param message_digest 32 字节消息摘要。
 * @param signature 待验证的签名，依次存放 r 和 s。
 * @param sig_len 签名字节数，有效长度为 64。
 * @return V2 返回的状态码，软件中断传输失败时返回传输错误。
 */
int Invoke_SM2_verify(const uint8_t *public_key, const uint8_t *message_digest, const uint8_t *signature, size_t sig_len)
{
	const struct v2_request call = { .arg = {
		[V2_SM2_VERIFY_PUBLIC_KEY] = (uint32_t)(uintptr_t)(public_key),
		[V2_SM2_VERIFY_DIGEST] = (uint32_t)(uintptr_t)(message_digest),
		[V2_SM2_VERIFY_SIGNATURE] = (uint32_t)(uintptr_t)(signature),
		[V2_SM2_VERIFY_SIGNATURE_LENGTH] = (uint32_t)(uintptr_t)(sig_len),
		[V2_SM2_VERIFY_PUBLIC_KEY_LENGTH] = (uint32_t)(uintptr_t)(0x40),
		[V2_SM2_VERIFY_DIGEST_LENGTH] = (uint32_t)(uintptr_t)(0x20),
	} };
	return v2_call_sm_busy(V2_SM2_VERIFY, &call);
}

/**
 * @brief 请求 V2 对输入数据计算 SM3 摘要。
 * @param data 待计算摘要的数据。
 * @param len 输入字节数。
 * @param out_hash 摘要输出缓冲区，至少 32 字节。
 * @return V2 返回的状态码，软件中断传输失败时返回传输错误。
 */
int Invoke_SM3_cal(const uint8_t *data, uint32_t len, uint8_t *out_hash)
{
	const struct v2_request call = { .arg = {
		[V2_SM3_INPUT] = (uint32_t)(uintptr_t)(data),
		[V2_SM3_LENGTH] = (uint32_t)(uintptr_t)(len),
		[V2_SM3_HASH] = (uint32_t)(uintptr_t)(out_hash),
		[V2_SM3_CAPACITY] = (uint32_t)(uintptr_t)(0x20),
	} };
	return v2_call_sm_busy(V2_SM3, &call);
}

/**
 * @brief 提交 ECB/CBC 的 SM4 请求，输出容量取输入长度。
 * @param id SM4 密钥槽。此接口不附带口令。
 * @param mode SM4_MODE_ECB 或 SM4_MODE_CBC。
 * @param op SM4_OP_ENCRYPT 或 SM4_OP_DECRYPT。
 * @param iv ECB 传 NULL，CBC 指向 16 字节 IV。
 * @param input 待加密或解密的数据。
 * @param output 可容纳 length 字节的输出缓冲区。
 * @param length 输入字节数，必须是非零且为 16 的倍数。
 * @return V2 返回的状态码，软件中断传输失败时返回传输错误。
 */
int Invoke_SM4_enc_dec_process(key_id_x id, sm4_mode_t mode, sm4_op_t op,
                                          uint8_t *iv, uint8_t *input, uint8_t *output, uint32_t length)
{
	const struct v2_request call = { .arg = {
		[V2_SM4_SLOT] = (uint32_t)(uintptr_t)(id),
		[V2_SM4_MODE] = (uint32_t)(uintptr_t)(mode),
		[V2_SM4_DIRECTION] = (uint32_t)(uintptr_t)(op),
		[V2_SM4_IV] = (uint32_t)(uintptr_t)(iv),
		[V2_SM4_INPUT] = (uint32_t)(uintptr_t)(input),
		[V2_SM4_OUTPUT] = (uint32_t)(uintptr_t)(output),
		[V2_SM4_LENGTH] = (uint32_t)(uintptr_t)(length),
		[V2_SM4_IV_LENGTH] = (uint32_t)(uintptr_t)((iv ? 0x10 : 0)),
		[V2_SM4_CAPACITY] = (uint32_t)(uintptr_t)(length),
		[V2_SM4_PASSWORD] = (uint32_t)(uintptr_t)(0),
	} };
	return v2_call_sm_busy(V2_SM4, &call);
}

/**
 * @brief 通过无参数请求运行 V2 的 TRNG 自检。
 * @return V2 返回的状态码，软件中断传输失败时返回传输错误。
 */
int Invoke_Security_TRNG_SelfTest(void)
{
	const struct v2_request call = {0};
	return no3_v2_call(V2_TRNG_SELFTEST, &call);
}

/**
 * @brief 通过 V2 读取 OTP 中的 UID 或批次号。
 * @param offset UID 的起始偏移为 0x170，批次号为 0。
 * @param data 接收数据的缓冲区。
 * @param length 读取字节数，取 8。
 * @return V2 返回的状态码，软件中断传输失败时返回传输错误。
 */
int Invoke_HAL_OTP_Read(uint32_t offset, uint8_t *data, uint32_t length)
{
	const struct v2_request call = { .arg = {
		[V2_UID_OFFSET] = (uint32_t)(uintptr_t)(offset),
		[V2_UID_OUTPUT] = (uint32_t)(uintptr_t)(data),
		[V2_UID_LENGTH] = (uint32_t)(uintptr_t)(length),
	} };
	return no3_v2_call(V2_UID, &call);
}

/**
 * @brief 提交一个 SM4 已知答案测试块，由 V2 执行硬件加密。
 * @param key 同时用作密钥和明文的 16 字节测试向量。
 * @param out 密文输出缓冲区，至少 16 字节。
 * @param length 加密长度，取 16 字节。
 * @return V2 返回的状态码，软件中断传输失败时返回传输错误。
 */
int Invoke_SM4_KAT(const uint8_t *key, uint8_t *out, uint32_t length)
{
	const struct v2_request call = { .arg = {
		[V2_SM4_KAT_KEY] = (uint32_t)(uintptr_t)(key),
		[V2_SM4_KAT_OUTPUT] = (uint32_t)(uintptr_t)(out),
		[V2_SM4_KAT_LENGTH] = (uint32_t)(uintptr_t)(length),
	} };
	return v2_call_sm_busy(V2_SM4_KAT, &call);
}

/**
 * @brief 转发外部 SM2 公钥和实际长度，由 V2 校验并加载。
 * @param pubkey 64 字节 SM2 公钥，依次存放大端 X 和 Y 坐标。
 * @param length 收到的公钥字节数。
 * @return V2 返回的状态码，软件中断传输失败时返回传输错误。
 */
int Invoke_LoadPublicKeySized(const uint8_t *pubkey, size_t length)
{
	const struct v2_request call = { .arg = {
		[V2_LOAD_PUBLIC_KEY_PUBLIC_KEY] = (uint32_t)(uintptr_t)(pubkey),
		[V2_LOAD_PUBLIC_KEY_LENGTH] = (uint32_t)(uintptr_t)(length),
	} };
	return no3_v2_call(V2_LOAD_PUBLIC_KEY, &call);
}

/**
 * @brief 转发 SM2 解密参数、输出容量和 OTP 操作所需的口令。
 * @param id SM2 解密私钥槽。
 * @param ciphertext 输入密文。
 * @param ct_len 密文字节数。
 * @param plaintext 明文输出缓冲区。
 * @param pt_len 预期明文字节数。
 * @param standard 串口传入的密文格式选择值。
 * @param capacity 明文缓冲区的容量。
 * @param password 使用 OTP 解密槽时的本次口令，使用 TMP 槽时可传 NULL。
 * @return V2 返回的状态码，软件中断传输失败时返回传输错误。
 */
int Invoke_SM2_decryptForward(key_id_x id, const uint8_t *ciphertext, size_t ct_len,
    uint8_t *plaintext, size_t pt_len, uint32_t standard, size_t capacity, const char *password)
{
	const struct v2_request call = { .arg = {
		[V2_SM2_DECRYPT_SLOT] = (uint32_t)(uintptr_t)(id),
		[V2_SM2_DECRYPT_CIPHERTEXT] = (uint32_t)(uintptr_t)(ciphertext),
		[V2_SM2_DECRYPT_CIPHERTEXT_LENGTH] = (uint32_t)(uintptr_t)(ct_len),
		[V2_SM2_DECRYPT_PLAINTEXT] = (uint32_t)(uintptr_t)(plaintext),
		[V2_SM2_DECRYPT_LENGTH] = (uint32_t)(uintptr_t)(pt_len),
		[V2_SM2_DECRYPT_MODE] = (uint32_t)(uintptr_t)(standard),
		[V2_SM2_DECRYPT_CAPACITY] = (uint32_t)(uintptr_t)(capacity),
		[V2_SM2_DECRYPT_PASSWORD] = (uint32_t)(uintptr_t)(password),
	} };
	return v2_call_sm_busy(V2_SM2_DECRYPT, &call);
}

/**
 * @brief 向 V2 转发 SM4 ECB、CBC 或 GCM 请求。
 * @param id SM4 密钥槽。
 * @param mode ECB、CBC 或 GCM 模式。
 * @param op 加密或解密方向。
 * @param iv ECB 传 NULL，CBC 指向 IV，GCM 指向依次存放 IV、标签和 AAD 的元数据。
 * @param input 输入缓冲区。GCM 数据紧跟在元数据之后。
 * @param output 输出缓冲区。GCM 与 input 指向同一地址。
 * @param length 输入数据字节数。
 * @param iv_len ECB 传 0，CBC 传 16，GCM 传元数据总长度。
 * @param capacity 输出缓冲区的容量。
 * @param password 使用 OTP SM4 槽时的本次口令，使用 TMP 槽时可传 NULL。
 * @return V2 返回的状态码，软件中断传输失败时返回传输错误。
 */
int Invoke_SM4_forward(key_id_x id, sm4_mode_t mode, sm4_op_t op, uint8_t *iv,
    uint8_t *input, uint8_t *output, uint32_t length, uint32_t iv_len,
    uint32_t capacity, const char *password)
{
	const struct v2_request call = { .arg = {
		[V2_SM4_SLOT] = (uint32_t)(uintptr_t)(id),
		[V2_SM4_MODE] = (uint32_t)(uintptr_t)(mode),
		[V2_SM4_DIRECTION] = (uint32_t)(uintptr_t)(op),
		[V2_SM4_IV] = (uint32_t)(uintptr_t)(iv),
		[V2_SM4_INPUT] = (uint32_t)(uintptr_t)(input),
		[V2_SM4_OUTPUT] = (uint32_t)(uintptr_t)(output),
		[V2_SM4_LENGTH] = (uint32_t)(uintptr_t)(length),
		[V2_SM4_IV_LENGTH] = (uint32_t)(uintptr_t)(iv_len),
		[V2_SM4_CAPACITY] = (uint32_t)(uintptr_t)(capacity),
		[V2_SM4_PASSWORD] = (uint32_t)(uintptr_t)(password),
	} };
	return v2_call_sm_busy(V2_SM4, &call);
}

