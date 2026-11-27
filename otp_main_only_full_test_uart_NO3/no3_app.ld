/* OTP's PMP entry permits the application to use the low 1 MiB only.
 * ROM state and the OTP patch above this region are never app RAM. */
MEMORY
{
    RAM (rwx) : ORIGIN = 0x10000000, LENGTH = 0x100000
}
ENTRY(Reset_Handler)
SECTIONS
{
    .text :
    {
        KEEP(*(.text.Reset_Handler))
        *(.text* .srodata* .rodata*)
        *(.xip_banned* .ABS*)
        . = ALIGN(8);
    } > RAM
    .data :
    {
        . = ALIGN(8);
        __data_start__ = .;
        *(vtable)
        *(.data* .sdata*)
        . = ALIGN(8);
        __data_end__ = .;
    } > RAM
    __data_lma__ = LOADADDR(.data);
    .bss (NOLOAD) :
    {
        . = ALIGN(8);
        __bss_start__ = .;
        *(.bss* .sbss* COMMON)
        . = ALIGN(8);
        __bss_end__ = .;
    } > RAM
    end = .;
    __heap_start__ = .;
    /* 在用户 SRAM 顶部预留 32 KiB 栈，堆止于栈底。 */
    __StackTop = ORIGIN(RAM) + LENGTH(RAM);
    __StackLimit = __StackTop - 0x8000;
    __heap_end__ = __StackLimit;
    /* Existing ROM HAL functions require this gp; do not allocate app data here. */
    __global_pointer$ = 0x10138800;
    .stack __StackLimit (NOLOAD) :
    {
        . += 0x8000;
    } > RAM
    ASSERT(__heap_start__ <= __StackLimit, "NO3 data overlaps reserved 32 KiB stack")
    ASSERT(__StackTop <= 0x10100000, "NO3 must stay inside OTP user PMP region")
    ASSERT(Reset_Handler == ORIGIN(RAM), "Application entry must match image header")
}
