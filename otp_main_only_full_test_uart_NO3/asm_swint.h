#ifndef ASM_SWINT_H_
#define ASM_SWINT_H_
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "otp_patch.h"

struct otp_export_request {
    key_id_x id;
    uint8_t *ciphertext;
    size_t capacity;
    uint32_t standard_mode;
    const char *password;
};

struct otp_import_request {
    key_id_x target;
    key_id_x root;
    uint8_t *ciphertext;
    size_t length;
    uint32_t standard_mode;
    const char *password;
};


int Invoke_Set_password(const char *input_password_str);
int Invoke_Check_password(const char *input_password_str);
int Invoke_GenerateKey(key_id_x id);
int Invoke_StoreKey(key_id_x id,const char *input_password_str);
int Invoke_Load_sram_otp(key_id_x id,const char *input_password_str);
int Invoke_DestroyKey(key_id_x id,const char *input_password_str);
int Invoke_GetPubKey(key_id_x id, uint8_t *pubkey);
int Invoke_LoadPublicKey(uint8_t *pubkey);
int Invoke_ExportKey(const struct otp_export_request *request);
int Invoke_ImportKey(const struct otp_import_request *request);
int Invoke_SM2_encrypt(const uint8_t *public_key,const uint8_t *plaintext, size_t pt_len,
		uint8_t *ciphertext,size_t ct_len,uint8_t *random_num,bool standard_mode);
int Invoke_SM2_decrypt(key_id_x id, const uint8_t *ciphertext, size_t ct_len,
		uint8_t *plaintext, size_t pt_len, bool standard_mode);
int Invoke_SM2_sign(key_id_x id, const uint8_t *message_digest, const uint8_t *k, uint8_t *signature);
int Invoke_SM2_verify(const uint8_t *public_key, const uint8_t *message_digest, const uint8_t *signature, size_t sig_len);
int Invoke_SM3_cal(const uint8_t *data, uint32_t len, uint8_t *out_hash);
int Invoke_SM4_enc_dec_process(key_id_x id, sm4_mode_t mode, sm4_op_t op,
                                          uint8_t *iv, uint8_t *input, uint8_t *output, uint32_t length);
int Invoke_Security_TRNG_SelfTest(void);
int Invoke_HAL_OTP_Read(uint32_t offset, uint8_t *data, uint32_t length);
int Invoke_SM4_KAT(const uint8_t *key, uint8_t *out, uint32_t length);

int Invoke_LoadPublicKeySized(const uint8_t *pubkey, size_t length);
int Invoke_SM2_encryptForward(const uint8_t *pubkey, const uint8_t *plaintext,
    size_t length, uint8_t *ciphertext, size_t capacity, uint8_t *random, uint32_t standard);
int Invoke_SM2_decryptForward(key_id_x id, const uint8_t *ciphertext, size_t ct_len,
    uint8_t *plaintext, size_t pt_len, uint32_t standard, size_t capacity, const char *password);
int Invoke_SM2_signForward(key_id_x id, const uint8_t *digest, const uint8_t *k,
                           uint8_t *signature, const char *password);
int Invoke_SM4_forward(key_id_x id, sm4_mode_t mode, sm4_op_t op, uint8_t *iv,
    uint8_t *input, uint8_t *output, uint32_t length, uint32_t iv_len,
    uint32_t capacity, const char *password);

#endif
