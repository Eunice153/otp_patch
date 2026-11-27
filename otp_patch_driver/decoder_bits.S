/* 构建时通过 -D 传入展开结束地址和预期 CRC，汇编器将它们编码为立即数。 */
#if !defined(V2_EXPANDED_END) || !defined(V2_EXPANDED_CRC)
#error "Missing expanded V2 end address or CRC"
#endif

/* A literal run is followed by a match or the end of output.
 * Match prefixes are 1 (two-byte local), 00x (three/four-byte local),
 * 010 (long local) and 011 (ROM). Local distances and ROM offsets are
 * represented in halfwords. The bounds checks work in bytes.
 */
.section .text.otp_entry,"ax",@progbits
.global otp_patch_init
.type otp_patch_init,@function
/* 从 OTP 搬运区读取压缩流，把 V2 展开到 0x1011C000。 */
otp_patch_init:
    addi sp, sp, -0x10
    sw ra, 0xC(sp)
    la a0, packed
    la t3, packed_end
    li t2, 0x1011C000
    mv a1, t2
    li t6, V2_EXPANDED_END
    /* 用带哨兵的位寄存器记录当前字节剩余的控制位。 */
    li a2, 1
.Lnext:
    jal .Lbit
    bnez a3, .Lmatch
    /* Copy literals before falling through to their following match. */
.Lliteral:
    li a5, 1
    jal .Lnumber
    addi a7, a4, -1
    mv a6, a0
    add a0, a0, a7
    bgtu a0, t3, .Lfailed
    jal .Lcopy
/* 根据前缀区分短距离匹配、长距离匹配或 ROM 字典引用。 */
.Lmatch:
    jal .Lbit
    li a7, 2
    bnez a3, .Lbackref
    jal .Lbit
    bnez a3, .Llong
    jal .Lbit
    addi a7, a3, 3
    /* The short local match falls through to its distance decoder. */
/* 将编码距离换算成字节，在已展开数据中定位复制源。 */
.Lbackref:
    li a5, 6
    jal .Lnumber
    addi a4, a4, -63
    slli a4, a4, 1
    sub a6, a1, a4
    bltu a6, t2, .Lfailed
.Lcopy_match:
    jal .Lcopy
    j .Lnext
/* 先检查输出上界，再逐字节拷贝，以支持源和目标重叠。 */
.Lcopy:
    /* Reuse the run length register as the checked destination end. */
    add a7, a7, a1
    bgtu a7, t6, .Lfailed
.Lbyte:
    th.lbuia t4, (a6), 1, 0
    th.sbia t4, (a1), 1, 0
    bne a1, a7, .Lbyte
    beq a1, t6, .Lfinish
    ret

.Llong:
    jal .Lbit
    li a5, 0
    bnez a3, .Lrom
    jal .Lnumber
    addi a7, a4, 4
    j .Lbackref
.Lrom:
    jal .Lnumber
    addi a7, a4, 3
    li a4, 0
    li a5, 15
    jal .Lbits
    /* The ROM index is in halfwords. Check the complete source span. */
    th.addsl a6, a7, a4, 1
    li t4, 0xBB40
    bgtu a6, t4, .Lfailed
    lui t4, 0x1000
    th.addsl a6, t4, a4, 1
    j .Lcopy_match



/* 检查输入恰好用完并校验展开数据，刷新指令缓存后跳到 V2。 */
.Lfinish:
    bne a0, t3, .Lfailed
    mv a0, t2
    sub a1, a1, t2
    call boot_crc32
    li a7, V2_EXPANDED_CRC
    bne a0, a7, .Lfailed
    fence.i
    lw ra, 0xC(sp)
    addi sp, sp, 0x10
    j v2_expanded_entry

/* a2 holds unread bits plus a sentinel. a3 receives the next bit. */
.Lbit:
    mv a3, a2
    srli a2, a2, 1
    bnez a2, .Lshift
    beq a0, t3, .Lfailed
    th.lbuia a3, (a0), 1, 0
    ori a2, a3, 0x100
    srli a2, a2, 1
.Lshift:
    andi a3, a3, 1
    ret

/* Interlaced Elias code followed by a5 low bits, returning biased a4. */
.Lnumber:
    mv t0, ra
    li a4, 1
.Lgamma:
    jal .Lbit
    bnez a3, .Llow
    li t4, 0x1000
    bgeu a4, t4, .Lfailed
    jal .Lbit
    slli a4, a4, 1
    or a4, a4, a3
    j .Lgamma
.Lbits:
    mv t0, ra
.Llow:
    beqz a5, .Lnum_end
    jal .Lbit
    slli a4, a4, 1
    or a4, a4, a3
    addi a5, a5, -1
    j .Llow
.Lnum_end:
    jr t0
/* 长度、边界或 CRC 校验失败时停在解压器，避免进入不完整的 V2。 */
.Lfailed:
    j .Lfailed
.size otp_patch_init, .-otp_patch_init

.section .rodata.pack,"a",@progbits
.global packed
.global packed_end
packed:
.incbin "short-data.bin"
packed_end:
