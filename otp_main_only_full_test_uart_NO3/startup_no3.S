/* Entered in U mode by ROM/OTP. Preserve ROM's gp and interrupt environment;
 * never write mtvec, mtvt, mstatus or CLIC here. */
    .section .text.Reset_Handler,"ax",@progbits
    .align 2
    .global Reset_Handler
    .type Reset_Handler, @function
Reset_Handler:
    .option push
    .option norelax
    la sp, __StackTop
    .option pop
    la t0, __bss_start__
    la t1, __bss_end__
1:
    bgeu t0, t1, 2f
    sw zero, 0(t0)
    addi t0, t0, 4
    j 1b
2:
    la t0, __data_lma__
    la t1, __data_start__
    la t2, __data_end__
3:
    bgeu t1, t2, 4f
    lw t3, 0(t0)
    sw t3, 0(t1)
    addi t0, t0, 4
    addi t1, t1, 4
    j 3b
4:
    call main
5:
    j 5b
    .size Reset_Handler, .-Reset_Handler
