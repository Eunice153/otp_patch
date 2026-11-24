#include "asm_swint.h"
#include "v2_swint_request.h"

extern int no3_v2_call(uint32_t operation, const struct v2_request *request);

int Invoke_Set_password(const char *input_password_str)
{
	const struct v2_request call = { .arg = {
		[V2_SET_PASSWORD_PASSWORD] = (uint32_t)(uintptr_t)(input_password_str),
	} };
	return no3_v2_call(V2_SET_PASSWORD, &call);
}

int Invoke_Check_password(const char *input_password_str)
{
	const struct v2_request call = { .arg = {
		[V2_CHECK_PASSWORD_PASSWORD] = (uint32_t)(uintptr_t)(input_password_str),
	} };
	return no3_v2_call(V2_CHECK_PASSWORD, &call);
}

int Invoke_GenerateKey(key_id_x id)
{
	const struct v2_request call = { .arg = {
		[V2_GENERATE_KEY_SLOT] = (uint32_t)(uintptr_t)(id),
	} };
	return no3_v2_call(V2_GENERATE_KEY, &call);
}

int Invoke_StoreKey(key_id_x id,const char *input_password_str)
{
	const struct v2_request call = { .arg = {
		[V2_STORE_KEY_SLOT] = (uint32_t)(uintptr_t)(id),
		[V2_STORE_KEY_PASSWORD] = (uint32_t)(uintptr_t)(input_password_str),
	} };
	return no3_v2_call(V2_STORE_KEY, &call);
}

int Invoke_Load_sram_otp(key_id_x id, const char *input_password_str)
{
	const struct v2_request call = { .arg = {
		[V2_LOAD_KEY_SLOT] = (uint32_t)(uintptr_t)id,
		[V2_LOAD_KEY_PASSWORD] = (uint32_t)(uintptr_t)input_password_str,
	} };
	return no3_v2_call(V2_LOAD_KEY, &call);
}

int Invoke_DestroyKey(key_id_x id,const char *input_password_str)
{
	const struct v2_request call = { .arg = {
		[V2_DESTROY_KEY_SLOT] = (uint32_t)(uintptr_t)(id),
		[V2_DESTROY_KEY_PASSWORD] = (uint32_t)(uintptr_t)(input_password_str),
	} };
	return no3_v2_call(V2_DESTROY_KEY, &call);
}

int Invoke_GetPubKey(key_id_x id, uint8_t *pubkey)
{
	const struct v2_request call = { .arg = {
		[V2_GET_PUBLIC_KEY_SLOT] = (uint32_t)(uintptr_t)(id),
		[V2_GET_PUBLIC_KEY_PUBLIC_KEY] = (uint32_t)(uintptr_t)(pubkey),
		[V2_GET_PUBLIC_KEY_CAPACITY] = (uint32_t)(uintptr_t)(0x40),
	} };
	return no3_v2_call(V2_GET_PUBLIC_KEY, &call);
}

int Invoke_LoadPublicKey(uint8_t *pubkey)
{
	const struct v2_request call = { .arg = {
		[V2_LOAD_PUBLIC_KEY_PUBLIC_KEY] = (uint32_t)(uintptr_t)(pubkey),
		[V2_LOAD_PUBLIC_KEY_LENGTH] = (uint32_t)(uintptr_t)(0x40),
	} };
	return no3_v2_call(V2_LOAD_PUBLIC_KEY, &call);
}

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

int Invoke_SM2_encrypt(const uint8_t *public_key,const uint8_t *plaintext, size_t pt_len,
		uint8_t *ciphertext,size_t ct_len,uint8_t *random_num,bool standard_mode)
{
	const struct v2_request call = { .arg = {
		[V2_SM2_ENCRYPT_PUBLIC_KEY] = (uint32_t)(uintptr_t)(public_key),
		[V2_SM2_ENCRYPT_PLAINTEXT] = (uint32_t)(uintptr_t)(plaintext),
		[V2_SM2_ENCRYPT_LENGTH] = (uint32_t)(uintptr_t)(pt_len),
		[V2_SM2_ENCRYPT_CIPHERTEXT] = (uint32_t)(uintptr_t)(ciphertext),
		[V2_SM2_ENCRYPT_CAPACITY] = (uint32_t)(uintptr_t)(ct_len),
		[V2_SM2_ENCRYPT_NONCE] = (uint32_t)(uintptr_t)(random_num),
		[V2_SM2_ENCRYPT_MODE] = (uint32_t)(uintptr_t)(standard_mode),
		[V2_SM2_ENCRYPT_PUBLIC_KEY_LENGTH] = (uint32_t)(uintptr_t)(0x40),
		[V2_SM2_ENCRYPT_NONCE_LENGTH] = (uint32_t)(uintptr_t)(0x20),
	} };
	return no3_v2_call(V2_SM2_ENCRYPT, &call);
}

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
	return no3_v2_call(V2_SM2_DECRYPT, &call);
}

int Invoke_SM2_sign(key_id_x id, const uint8_t *message_digest, const uint8_t *k, uint8_t *signature)
{
	const struct v2_request call = { .arg = {
		[V2_SM2_SIGN_SLOT] = (uint32_t)(uintptr_t)(id),
		[V2_SM2_SIGN_DIGEST] = (uint32_t)(uintptr_t)(message_digest),
		[V2_SM2_SIGN_NONCE] = (uint32_t)(uintptr_t)(k),
		[V2_SM2_SIGN_SIGNATURE] = (uint32_t)(uintptr_t)(signature),
		[V2_SM2_SIGN_DIGEST_LENGTH] = (uint32_t)(uintptr_t)(0x20),
		[V2_SM2_SIGN_CAPACITY] = (uint32_t)(uintptr_t)(0x40),
		[V2_SM2_SIGN_PASSWORD] = (uint32_t)(uintptr_t)(0),
	} };
	return no3_v2_call(V2_SM2_SIGN, &call);
}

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
	return no3_v2_call(V2_SM2_VERIFY, &call);
}

int Invoke_SM3_cal(const uint8_t *data, uint32_t len, uint8_t *out_hash)
{
	const struct v2_request call = { .arg = {
		[V2_SM3_INPUT] = (uint32_t)(uintptr_t)(data),
		[V2_SM3_LENGTH] = (uint32_t)(uintptr_t)(len),
		[V2_SM3_HASH] = (uint32_t)(uintptr_t)(out_hash),
		[V2_SM3_CAPACITY] = (uint32_t)(uintptr_t)(0x20),
	} };
	return no3_v2_call(V2_SM3, &call);
}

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
	return no3_v2_call(V2_SM4, &call);
}

int Invoke_Security_TRNG_SelfTest(void)
{
	const struct v2_request call = {0};
	return no3_v2_call(V2_TRNG_SELFTEST, &call);
}

int Invoke_HAL_OTP_Read(uint32_t offset, uint8_t *data, uint32_t length)
{
	const struct v2_request call = { .arg = {
		[V2_UID_OFFSET] = (uint32_t)(uintptr_t)(offset),
		[V2_UID_OUTPUT] = (uint32_t)(uintptr_t)(data),
		[V2_UID_LENGTH] = (uint32_t)(uintptr_t)(length),
	} };
	return no3_v2_call(V2_UID, &call);
}

int Invoke_SM4_KAT(const uint8_t *key, uint8_t *out, uint32_t length)
{
	const struct v2_request call = { .arg = {
		[V2_SM4_KAT_KEY] = (uint32_t)(uintptr_t)(key),
		[V2_SM4_KAT_OUTPUT] = (uint32_t)(uintptr_t)(out),
		[V2_SM4_KAT_LENGTH] = (uint32_t)(uintptr_t)(length),
	} };
	return no3_v2_call(V2_SM4_KAT, &call);
}

int Invoke_LoadPublicKeySized(const uint8_t *pubkey, size_t length)
{
	const struct v2_request call = { .arg = {
		[V2_LOAD_PUBLIC_KEY_PUBLIC_KEY] = (uint32_t)(uintptr_t)(pubkey),
		[V2_LOAD_PUBLIC_KEY_LENGTH] = (uint32_t)(uintptr_t)(length),
	} };
	return no3_v2_call(V2_LOAD_PUBLIC_KEY, &call);
}

int Invoke_SM2_encryptForward(const uint8_t *pubkey, const uint8_t *plaintext,
    size_t length, uint8_t *ciphertext, size_t capacity, uint8_t *random, uint32_t standard)
{
	const struct v2_request call = { .arg = {
		[V2_SM2_ENCRYPT_PUBLIC_KEY] = (uint32_t)(uintptr_t)(pubkey),
		[V2_SM2_ENCRYPT_PLAINTEXT] = (uint32_t)(uintptr_t)(plaintext),
		[V2_SM2_ENCRYPT_LENGTH] = (uint32_t)(uintptr_t)(length),
		[V2_SM2_ENCRYPT_CIPHERTEXT] = (uint32_t)(uintptr_t)(ciphertext),
		[V2_SM2_ENCRYPT_CAPACITY] = (uint32_t)(uintptr_t)(capacity),
		[V2_SM2_ENCRYPT_NONCE] = (uint32_t)(uintptr_t)(random),
		[V2_SM2_ENCRYPT_MODE] = (uint32_t)(uintptr_t)(standard),
		[V2_SM2_ENCRYPT_PUBLIC_KEY_LENGTH] = (uint32_t)(uintptr_t)(0x40),
		[V2_SM2_ENCRYPT_NONCE_LENGTH] = (uint32_t)(uintptr_t)(0x20),
	} };
	return no3_v2_call(V2_SM2_ENCRYPT, &call);
}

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
	return no3_v2_call(V2_SM2_DECRYPT, &call);
}

int Invoke_SM2_signForward(key_id_x id, const uint8_t *digest, const uint8_t *k,
                           uint8_t *signature, const char *password)
{
	const struct v2_request call = { .arg = {
		[V2_SM2_SIGN_SLOT] = (uint32_t)(uintptr_t)(id),
		[V2_SM2_SIGN_DIGEST] = (uint32_t)(uintptr_t)(digest),
		[V2_SM2_SIGN_NONCE] = (uint32_t)(uintptr_t)(k),
		[V2_SM2_SIGN_SIGNATURE] = (uint32_t)(uintptr_t)(signature),
		[V2_SM2_SIGN_DIGEST_LENGTH] = (uint32_t)(uintptr_t)(0x20),
		[V2_SM2_SIGN_CAPACITY] = (uint32_t)(uintptr_t)(0x40),
		[V2_SM2_SIGN_PASSWORD] = (uint32_t)(uintptr_t)(password),
	} };
	return no3_v2_call(V2_SM2_SIGN, &call);
}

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
	return no3_v2_call(V2_SM4, &call);
}

