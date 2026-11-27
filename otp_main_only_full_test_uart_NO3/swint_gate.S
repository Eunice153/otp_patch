/* Maximum number of reads while the software interrupt stays pending. */
#define SWINT_POLL_LIMIT 0x400000
#define SWINT_TRANSPORT_FAILURE -1

.section .text.no3_v2_call,"ax",@progbits
.balign 2
.global no3_v2_call
.type no3_v2_call,@function
/**
 * @brief 按 RISC-V 调用约定触发 IRQ26，并等待 V2 清除请求位后取得结果。
 * @param operation a0 中的 V2 命令号。
 * @param request a1 中的共享 SRAM 请求地址。
 * @return 成功时返回 V2 写入 a0 的状态，超时或链路已失效时返回 -1。
 */
no3_v2_call:
    /* 如果先前请求已超时，直接返回传输错误，避免重复触发。 */
    la t2, .Llink_failed
    lbu t1, 0(t2)
    bnez t1, .Lfailure

    /* 写软件中断请求寄存器。a0 保持命令号，a1 保持请求地址。 */
    li t0, 0x40022028
    li t1, 1
    li t4, SWINT_POLL_LIMIT
    sw t1, 0(t0)
/* 轮询请求位，V2 清除该位时 a0 已是执行结果。 */
.Lpending:
    lbu t1, 0(t0)
    andi t1, t1, 1
    beqz t1, .Ldone
    addi t4, t4, -1
    bnez t4, .Lpending

    /* The outcome is unknown. Leave pending ownership with M and stop retrying. */
    sb t1, 0(t2)
.Lfailure:
    li a0, SWINT_TRANSPORT_FAILURE
.Ldone:
    ret
.size no3_v2_call, .-no3_v2_call

.section .bss.no3_v2_call,"aw",@nobits
/* 保存超时后的链路失效标志，随 NO3 的 BSS 一起清零。 */
.Llink_failed:
    .zero 1
