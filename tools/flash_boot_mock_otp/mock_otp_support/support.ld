SECTIONS {
    .sram_support 0x10120000 : {
        KEEP(start.o(.text.sram_no3_start))
        mock_otp.o(.text* .rodata* .srodata*)
        support_boot.o(.text* .rodata* .srodata*)
    }
    .mock_storage 0x10123F00 (NOLOAD) : { mock_otp.o(.bss.mock_storage) }
}
ASSERT(sram_no3_start == 0x10120000, "wrong support entry")
ASSERT(ADDR(.sram_support) + SIZEOF(.sram_support) < ADDR(.mock_storage), "test support too large")
ASSERT(SIZEOF(.mock_storage) == 0x80, "wrong mock storage size")
