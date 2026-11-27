ENTRY(otp_patch_init)
SECTIONS
{
	.text 0x1011c000 :
	{
		KEEP(*(.text.otp_patch_init))
		/* Fit SM3_cal between startup and the 256-byte-aligned M-mode entry. */
		KEEP(*(.text.SM3_cal))
		KEEP(*(.text.v2_machine_entry))
		KEEP(*(.text.rom_stubs))
		KEEP(*(.text.sm3_final))
		KEEP(*(.text.v2_swint_entry))
		KEEP(*(.text.GenerateKey))
		*(.text.v2_check_request)
		KEEP(*(.text.Check_password))
		KEEP(*(.text.StoreKey))
		*(.text.write_otp_record)
		KEEP(*(.text.DestroyKey))
		*(.text.handle_key_slot)
		*(.text.key_len_for_slot)
		*(.text.otp_slot_address)
		*(.text.key_buffer)
		KEEP(*(.text.Set_password))
		*(.text.Password_op)
		KEEP(*(.text.read_otp_flag))
		KEEP(*(.text.sm3_update))
		*(.text.otp_record_bytes)
		KEEP(*(.text.SM2_sign))
		KEEP(*(.text.ImportKey))
		KEEP(*(.text.SM2_encrypt))
		KEEP(*(.text.SM2_decrypt))
		*(.text.is_all_zero)
		*(.text.v2_identity_read)
		KEEP(*(.text.Load_sram_otp))
		KEEP(*(.text.SM2_verify))
		KEEP(*(.text.LoadPublicKey))
		KEEP(*(.text.sm3_init))
		*(.text.trng_clear)
		/* Place the nonce generator beside key export to reduce the packed image. */
		*(.text.sm2_generate_nonce)
		KEEP(*(.text.ExportKey))
		KEEP(*(.text.GetPubKey))
		*(.text.valid_sm2_point)
		KEEP(*(.text.rom_memory))
		*(.text.sm2_scalar_valid)
		/* 将启动自检放在 TRNG 采样代码旁，减少压缩后的大小。 */
		*(.text.trng_selftest)
		KEEP(*(.text.trng_derive_key))
		*(.text.Security_TRNG_SelfTest)
		KEEP(*(.text.SM4_enc_dec_process))
		*(.text.xor_sm4_block)
		*(.text.send_cmd)
		KEEP(*(.text.rom_save))
		*(.text.copy_reverse.constprop.0)
		*(.text.v2_sm4_kat)
		*(.text.v2_watchdog)
		*(.text.v2_invoke)
		/* 收集剩余代码和只读常量，随 V2 一起压缩。 */
		*(.text* .rodata*)
	}
	.bss : ALIGN(4)/* 确保整个段从 4 字节对齐的地址开始 */
	{
		. = ALIGN(4);
		_bss_start = .;
		*(.bss*)         /* 核心：这一行会将所有 .bss.xxx 整合进一个大的 .bss 段 */
		*(COMMON)        /* 收集未初始化的全局变量 */
		. = ALIGN(4);   /* 确保结束地址也是对齐的，方便 memset 按字清零 */
		_bss_end = .;
	}
}
/* The V2 entry stack is above the U-mode PMP window. It occupies SRAM only. */
v2_machine_stack_bottom = 0x1011e000;
v2_machine_stack_guard = v2_machine_stack_bottom + 0x400;
v2_machine_stack_top = 0x10120000;
/* 链接时检查静态数据与 M 模式栈分离，并验证入口和栈顶对齐。 */
ASSERT(_bss_end <= v2_machine_stack_bottom, "expanded V2 overlaps its machine entry stack")
ASSERT((v2_machine_entry & 0xff) == 0, "V2 mtvec alignment")

ASSERT((v2_machine_stack_top & 0xfff) == 0, "M stack top must be page aligned")
