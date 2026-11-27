    .section .text.sram_no3_start,"ax",@progbits
    .balign 4
    .global sram_no3_start
    .type sram_no3_start, @function

/* Flash loader passes the NO3 header offset, image length and body CRC in a0–a2. */
sram_no3_start:
    .option push
    .option norelax
    fence.i
    /* 在 ROM 栈上保留三个 NO3 参数，等 V2 自解压结束再使用。 */
    addi sp, sp, -16
    sw a0, 0(sp)
    sw a1, 4(sp)
    sw a2, 8(sp)
    /* 初始化本次模拟 OTP，清空目标区后验证 V2 自解压。 */
    call mock_otp_reset
    call erase_expand_area
    call otp_decoder_entry
    call check_expand_area
    lw a0, 0(sp)
    lw a1, 4(sp)
    lw a2, 8(sp)
    call load_no3_after_v2
    call test_observe_boot_watchdog
    /* Check the ROM default before switching to U mode. */
    .option push
    .option norvc
    jal ra, test_report_cycle_access
    .option pop
    /* Preserve the patch's U-mode selection and enable interrupts at mret. */
    la t0, goto_next_mstatus
    li t1, 1
    sb t1, 1(t0)
    /* Keep ROM's handoff log out of the NO3 protocol stream. */
    la t0, rom_log_en
    sb zero, 0(t0)
    /* 交回 ROM 启动流程，再从用户 SRAM 入口进入 NO3。 */
    li a0, 0x10000000
    addi sp, sp, 16
    tail rom_goto_next
    .option pop
    .size sram_no3_start, .-sram_no3_start
