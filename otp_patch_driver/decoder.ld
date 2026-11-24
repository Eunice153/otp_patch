ENTRY(otp_patch_init)
boot_crc32 = 0x0100a42c;
SECTIONS {
    .text 0x1013f14e : {
        KEEP(*(.text.otp_entry))
        *(.text* .rodata*)
    }
    .data : { *(.data* .sdata*) }
    .bss (NOLOAD) : { *(.bss* .sbss* COMMON) }
    ASSERT(ADDR(.text) == otp_patch_init, "decoder entry mismatch")
    ASSERT(SIZEOF(.data) == 0 && SIZEOF(.bss) == 0, "decoder static RAM unexpected")
}

v2_expanded_entry = 0x1011C000;
