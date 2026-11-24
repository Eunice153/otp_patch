    .section .text.sram_no3_start,"ax",@progbits
    .balign 4
    .global sram_no3_start
    .type sram_no3_start, @function

/* The ROM downloader calls this in M mode using the ROM stack and gp. */
sram_no3_start:
    .option push
    .option norelax
    fence.i
    call mock_otp_reset
    call erase_expand_area
    call otp_decoder_entry
    call check_expand_area
    call test_release_boot_watchdog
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
    li a0, 0x10000000
    tail rom_goto_next
    .option pop
    .size sram_no3_start, .-sram_no3_start
