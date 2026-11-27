ENTRY(flash_entry)
SECTIONS
{
    .text 0x10080000 :
    {
        KEEP(*(.text.entry))
        *(.text*)
        *(.rodata* .srodata*)
        /* Keep the following NO3 Flash header word-aligned. */
        . = ALIGN(4);
        flash_payload_end = .;
    }
    .data : { *(.data* .sdata*) }
    .bss (NOLOAD) : { *(.bss* .sbss* COMMON) }
    ASSERT(ADDR(.text) == flash_entry, "Flash loader entry must be first")
    ASSERT(SIZEOF(.data) == 0 && SIZEOF(.bss) == 0,
           "Flash loader has no separate initialized or zeroed storage")
}
