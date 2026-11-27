    .section .text.Reset_Handler,"ax",@progbits
    .align 2
    .global Reset_Handler
    .type Reset_Handler, @function
/**
 * @brief 在 U 模式建立 NO3 栈，初始化 BSS 和带初值数据，再调用 main。
 * @note 保留 ROM 的 gp 和中断配置。main 返回后停在入口循环。
 */
Reset_Handler:
    .option push
    .option norelax
    /* 先把 sp 指向 NO3 自己的用户栈顶。 */
    la sp, __StackTop
    .option pop
    /* 清零应用的未初始化数据区。 */
    la t0, __bss_start__
    la t1, __bss_end__
1:
    bgeu t0, t1, 2f
    sw zero, 0(t0)
    addi t0, t0, 4
    j 1b
2:
    /* 把带初值的数据从加载地址复制到运行地址。 */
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
    /* 运行 NO3 主程序，若返回则停在入口循环。 */
    call main
5:
    j 5b
    .size Reset_Handler, .-Reset_Handler
