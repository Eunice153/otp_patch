/* Maximum number of reads while the software interrupt stays pending. */
#define SWINT_POLL_LIMIT 0x400000
#define SWINT_TRANSPORT_FAILURE -1

.section .text.no3_v2_call,"ax",@progbits
.balign 2
.global no3_v2_call
.type no3_v2_call,@function
no3_v2_call:
    la t2, .Llink_failed
    lbu t1, 0(t2)
    bnez t1, .Lfailure

    li t0, 0x40022028
    li t1, 1
    li t4, SWINT_POLL_LIMIT
    sw t1, 0(t0)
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
.Llink_failed:
    .zero 1
