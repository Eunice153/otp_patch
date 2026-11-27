__riscv_restore_2 = v2_rom_save + 0x4c;
__riscv_save_2 = v2_rom_save + 0x28;
__riscv_save_3 = v2_rom_save + 0x28;
__riscv_restore_3 = v2_rom_save + 0x4c;
__riscv_restore_0 = v2_rom_save + 0x4c;
boot_ecc_verify = 0x0100ab56;
__riscv_save_0 = v2_rom_save + 0x28;
boot_sm2_decrypt = 0x100a04c;
__riscv_restore_1 = v2_rom_save + 0x4c;
HAL_SM4_KeyExpansion = 0x010054ce;
__riscv_save_1 = v2_rom_save + 0x28;
HAL_SM4_Encrypt = 0x010054ec;

/* HAL_TRNG_DeInit = 0x01234567;
HAL_TRNG_GenerateRandomNumber = 0x01234567;
HAL_TRNG_Init = 0x01234567;
HAL_IWDG_DeInit = 0x01234567; */
boot_sm2_sign = 0x0100a140;
/* sm2_dmem + 0x60, the SM2 base-point order in the reference ROM. */
v2_sm2_group_order_le = 0x01002b30;
/* sm2_dmem + 0xa0, aligned little-endian Gx and Gy. */
v2_sm2_base_le = 0x01002b70;
boot_sm2_encrypt = 0x01009e30;
HAL_SM4_Decrypt = 0x0100550e;
goto_next_mstatus = 0x10138fc8;

/*new add*/
__riscv_save_4 = v2_rom_save + 0xe;
__riscv_restore_4 = v2_rom_save + 0x42;

SWINT_Handler_ASM = 0x010000c8;
rv_set_int_isr = 0x1000952;
/*no use*/
HAL_LSSHA_Final = 0x010048b6;
HAL_LSSHA_Update = 0x01004862;
HAL_LSSHA_SM3_Init = 0x01004848;
HAL_LSSHA_Final = 0x010048b6;
HAL_LSSHA_Update = 0x1004862;
HAL_LSSHA_SM3_Init = 0x01004848;
/*new func*/


HAL_OTBN_SM3_Init = 0x01003796;
HAL_OTBN_SM3_Update = 0x010037ea;
HAL_OTBN_SM3_Final = 0x0100388e;
__riscv_save_5 = v2_rom_save + 0xe;
__riscv_restore_5 = v2_rom_save + 0x42;
SM2_G = 0x0100b888;
HAL_OTBN_ECC256_ScalarMult_Polling = 0x01004cc8;
__riscv_save_6 = v2_rom_save + 0xe;
__riscv_restore_6 = v2_rom_save + 0x42;
HAL_OTBN_Init = 0x01007e84;
memset = v2_rom_memory + 0x3e;
memcpy = v2_rom_memory + 0x26;
__riscv_save_9 = v2_rom_save + 0x0;
__riscv_restore_9 = v2_rom_save + 0x38;

memcmp = v2_rom_memory + 0x0;
__riscv_save_10 = v2_rom_save + 0x0;
__riscv_restore_10 = v2_rom_save + 0x38;

/*hidden*/
__riscv_save_7 = v2_rom_save + 0xe;
__riscv_restore_7 = v2_rom_save + 0x42;
HAL_OTBN_SM2_ValidPoint_Polling_v2 = 0x010036a0;
__riscv_save_8 = v2_rom_save + 0x0;
__riscv_restore_8 = v2_rom_save + 0x38;

HAL_SM4_Init = 0x0100548e;
/* 模拟启动只替换 OTP 读写，GCM 继续调用 ECO ROM。 */
HAL_SM4_CTR_Crypt = 0x01005532;
HAL_SM4_GCM_Decrypt_Init = 0x010059a4;
HAL_SM4_GCM_Decrypt_Update = 0x01005a2c;
HAL_SM4_GCM_Decrypt_Final = 0x01005c52;

rom_goto_next = 0x01009c24;
rom_log_en = 0x10138514;
otp_decoder_entry = 0x1013f14e;
rom_crc32 = 0x0100a42c;
rom_boot_flash_read = 0x0100a428;

HAL_IWDG_Init = 0x01007e6c;

/* Pre-decoder test support calls the original ROM entries directly. */
mock_rom_memcpy = 0x0100bb14;
mock_rom_memset = 0x0100bb2c;
