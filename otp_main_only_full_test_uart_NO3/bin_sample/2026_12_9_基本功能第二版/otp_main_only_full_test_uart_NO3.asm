
build/qsh/otp_main_only_full_test_uart_NO3.elf:     file format elf32-littleriscv
build/qsh/otp_main_only_full_test_uart_NO3.elf
architecture: riscv:rv32, flags 0x00000112:
EXEC_P, HAS_SYMS, D_PAGED
start address 0x10000000

Program Header:
0x70000003 off    0x0002be55 vaddr 0x00000000 paddr 0x00000000 align 2**0
         filesz 0x000000e4 memsz 0x00000000 flags r--
    LOAD off    0x00001000 vaddr 0x10000000 paddr 0x10000000 align 2**12
         filesz 0x00002610 memsz 0x00042df8 flags rwx
    LOAD off    0x00000000 vaddr 0x100f8000 paddr 0x100f8000 align 2**12
         filesz 0x00000000 memsz 0x00008000 flags rw-
   STACK off    0x00000000 vaddr 0x00000000 paddr 0x00000000 align 2**4
         filesz 0x00000000 memsz 0x00000000 flags rw-

Sections:
Idx Name          Size      VMA       LMA       File off  Algn
  0 .text         00002610  10000000  10000000  00001000  2**2
                  CONTENTS, ALLOC, LOAD, READONLY, CODE
  1 .data         00000000  10002610  10002610  00003610  2**0
                  CONTENTS, ALLOC, LOAD, DATA
  2 .bss          000407b8  10002640  10002640  00003610  2**6
                  ALLOC
  3 .stack        00008000  100f8000  100f8000  00004000  2**0
                  ALLOC
  4 .debug_info   0000e64b  00000000  00000000  00003610  2**0
                  CONTENTS, READONLY, DEBUGGING, OCTETS
  5 .debug_abbrev 00002374  00000000  00000000  00011c5b  2**0
                  CONTENTS, READONLY, DEBUGGING, OCTETS
  6 .debug_loclists 0000458c  00000000  00000000  00013fcf  2**0
                  CONTENTS, READONLY, DEBUGGING, OCTETS
  7 .debug_aranges 00000870  00000000  00000000  00018560  2**3
                  CONTENTS, READONLY, DEBUGGING, OCTETS
  8 .debug_rnglists 00000855  00000000  00000000  00018dd0  2**0
                  CONTENTS, READONLY, DEBUGGING, OCTETS
  9 .debug_line   0000a3fc  00000000  00000000  00019625  2**0
                  CONTENTS, READONLY, DEBUGGING, OCTETS
 10 .debug_str    00007ad7  00000000  00000000  00023a21  2**0
                  CONTENTS, READONLY, DEBUGGING, OCTETS
 11 .debug_line_str 000008f4  00000000  00000000  0002b4f8  2**0
                  CONTENTS, READONLY, DEBUGGING, OCTETS
 12 .comment      00000069  00000000  00000000  0002bdec  2**0
                  CONTENTS, READONLY
 13 .riscv.attributes 000000e4  00000000  00000000  0002be55  2**0
                  CONTENTS, READONLY
 14 .debug_frame  000018a8  00000000  00000000  0002bf3c  2**2
                  CONTENTS, READONLY, DEBUGGING, OCTETS
SYMBOL TABLE:
10000000 l    d  .text	00000000 .text
10002610 l    d  .data	00000000 .data
10002640 l    d  .bss	00000000 .bss
100f8000 l    d  .stack	00000000 .stack
00000000 l    d  .debug_info	00000000 .debug_info
00000000 l    d  .debug_abbrev	00000000 .debug_abbrev
00000000 l    d  .debug_loclists	00000000 .debug_loclists
00000000 l    d  .debug_aranges	00000000 .debug_aranges
00000000 l    d  .debug_rnglists	00000000 .debug_rnglists
00000000 l    d  .debug_line	00000000 .debug_line
00000000 l    d  .debug_str	00000000 .debug_str
00000000 l    d  .debug_line_str	00000000 .debug_line_str
00000000 l    d  .comment	00000000 .comment
00000000 l    d  .riscv.attributes	00000000 .riscv.attributes
00000000 l    d  .debug_frame	00000000 .debug_frame
00000000 l    df *ABS*	00000000 startup_no3.o
00000000 l    df *ABS*	00000000 ls_msp_uart.c
00000000 l    df *ABS*	00000000 ls_soc_gpio.c
10002641 l     O .bss	00000001 uart1_txd
10002640 l     O .bss	00000001 uart1_rxd
1000043c l     F .text	0000003c uart_io_cfg
00000000 l    df *ABS*	00000000 platform.c
00000000 l    df *ABS*	00000000 log.c
100004ca l     F .text	0000001e uart_log_tx
10000504 l     F .text	0000004a uart_log_init
00000000 l    df *ABS*	00000000 mini-printf.c
10000754 l     F .text	0000007c mini_pad
100007d0 l     F .text	0000003e _puts
1000080e l     F .text	00000096 mini_itoa.part.0
00000000 l    df *ABS*	00000000 swint_gate.o
00000000 l    df *ABS*	00000000 main.c
00000000 l    df *ABS*	00000000 asm_swint.c
10000c24 l     F .text	00000038 v2_call_sm_busy
00000000 l    df *ABS*	00000000 cmd_uart.c
100010ce l     F .text	00000010 uart_tx_byte
100010de l     F .text	0000004e clear_bulk_password
10042d94 l     O .bss	00000001 s_cmd
10002950 l     O .bss	00000004 s_bulk_len
10022958 l     O .bss	00020034 s_bulk_in
1000112c l     F .text	0000006e check_bulk_timeout
1000294c l     O .bss	00000002 s_bulk_last_tick
1000294e l     O .bss	00000002 s_bulk_start_tick
1000294a l     O .bss	00000002 s_bulk_timeout_tick
10042d95 l     O .bss	00000001 s_state
10002954 l     O .bss	00000004 s_bulk_need
1000119a l     F .text	000000ce handle_bulk_frame
10002958 l     O .bss	00020000 s_bulk_out
10001268 l     F .text	000000b8 handle_frame
10042d90 l     O .bss	00000002 s_len
10042b8c l     O .bss	00000200 s_buf
1004298c l     O .bss	00000200 s_out
10042d98 l     O .bss	00000034 s_huart
10042d8c l     O .bss	00000004 s_idle_cnt
10042d92 l     O .bss	00000002 s_need
00000000 l    df *ABS*	00000000 cmd_dispatch.c
100016f8 l     F .text	00000012 clear_password
1000170a l     F .text	00000008 h_ping
10001712 l     F .text	0000001e h_get_info
10001730 l     F .text	00000064 copy_password
10001794 l     F .text	000000da sm4_crypt_common
10042dcc l     O .bss	00000021 s_req_pwd
1000186e l     F .text	0000003c h_sm4_crypt
100018aa l     F .text	0000004e take_password
100018f8 l     F .text	00000164 sm4_gcm_common
10001a5c l     F .text	0000000a h_sm4_gcm_dec
10001a66 l     F .text	0000000a h_sm4_gcm_enc
10001a70 l     F .text	00000036 h_sm3
10001aa6 l     F .text	00000038 h_genkey
10001ade l     F .text	000000ce h_v2_sm4_parameter_test
10001bac l     F .text	00000048 h_get_uid
10001bf4 l     F .text	00000046 h_getpubkey
10001c3a l     F .text	0000007c h_sm2_sign
10001cb6 l     F .text	00000132 h_selftest
100023e8 l     O .text	00000004 msg.3
100023c8 l     O .text	00000020 exp.2
100023b8 l     O .text	00000010 key.1
100023a8 l     O .text	00000010 exp.0
10001de8 l     F .text	0000004e h_sm2_verify
10001e36 l     F .text	000000a6 h_sm2_dec
10001edc l     F .text	00000072 h_sm2_enc
10001f4e l     F .text	0000004a h_key_destroy
10001f98 l     F .text	0000004a h_key_load
10001fe2 l     F .text	0000004a h_key_store
1000202c l     F .text	0000002a h_load_pubkey
10002056 l     F .text	00000080 h_key_import
100020d6 l     F .text	00000086 h_sm4_export
1000215c l     F .text	00000066 h_check_password
100021c2 l     F .text	00000072 h_auth
10002234 l     F .text	00000066 h_set_password
1000229a l     F .text	00000008 h_logout
10042df0 l     O .bss	00000004 s_busy_depth
100023ec l     O .text	000000c8 s_cmd_table
00000000 l    df *ABS*	00000000 uart_poll_init.c
00000000 l    df *ABS*	00000000 save-restore.o
00000000 l    df *ABS*	00000000 memchr.c
00000000 l    df *ABS*	00000000 memcmp.c
00000000 l    df *ABS*	00000000 lib_a-memcpy-asm.o
00000000 l    df *ABS*	00000000 lib_a-memset.o
10001096 g     F .text	00000038 Invoke_SM4_forward
10000342 g     F .text	00000028 per_func0_enable
10000d30 g     F .text	00000038 Invoke_Load_sram_otp
100024b4 g     F .text	0000006a no3_uart_poll_init
100002f0 g     F .text	00000026 per_func_disable
10002610 g       .data	00000000 __data_start__
10138800 g       *ABS*	00000000 __global_pointer$
10002526 g     F .text	00000028 .hidden __riscv_save_8
100000ce g     F .text	0000003a io_cfg_input
10002572 g     F .text	0000000c .hidden __riscv_restore_3
1000255e g     F .text	00000020 .hidden __riscv_restore_10
10000f0a g     F .text	00000042 Invoke_SM3_cal
10002526 g     F .text	00000028 .hidden __riscv_save_11
10000742 g     O .text	00000011 hex_num_tab
100004bc g     F .text	0000000e rv_set_int_isr
1000102a g     F .text	00000038 Invoke_LoadPublicKeySized
100003fa g     F .text	00000042 io_toggle_pin
10002940  w    O .bss	00000004 log_hex_output_fn
10000cf8 g     F .text	00000038 Invoke_StoreKey
10002572 g     F .text	0000000c .hidden __riscv_restore_2
10000ddc g     F .text	0000003e Invoke_ExportKey
100025c0 g     F .text	00000016 memcpy
1000251e g     F .text	00000030 .hidden __riscv_save_12
1000071a g     F .text	00000028 ls_log_init
10000e92 g     F .text	0000003c Invoke_SM2_sign
100f8000 g       *ABS*	00000000 __heap_end__
10002640 g       .bss	00000000 __bss_start__
10000316 g     F .text	0000002c per_func0_set
10000c5c g     F .text	00000034 Invoke_Set_password
1000255e g     F .text	00000020 .hidden __riscv_restore_11
10001320 g     F .text	000000d8 cmd_uart_init
1000254e g     F .text	0000000c .hidden __riscv_save_1
10002572 g     F .text	0000000c .hidden __riscv_restore_0
10002534 g     F .text	0000001a .hidden __riscv_save_7
10000a54 g     F .text	0000003c no3_v2_call
10002568 g     F .text	00000016 .hidden __riscv_restore_5
10000f4c g     F .text	0000003a Invoke_SM4_enc_dec_process
1000069a g     F .text	00000080 log_hex_output
100000ae g     F .text	00000020 io_cfg_output
10002568 g     F .text	00000016 .hidden __riscv_restore_6
1000005a  w    F .text	00000002 LL_UART1_Handler
10000000 g     F .text	00000058 Reset_Handler
10000e5a g     F .text	00000038 Invoke_SM2_encrypt
10002526 g     F .text	00000028 .hidden __riscv_save_9
10000e1a g     F .text	00000040 Invoke_ImportKey
10002534 g     F .text	0000001a .hidden __riscv_save_4
10002610 g       *ABS*	00000000 __data_lma__
10042df8 g       .bss	00000000 end
10002610 g       .data	00000000 __data_end__
1000257e g     F .text	0000001a memchr
10042df8 g       .bss	00000000 __bss_end__
1000254e g     F .text	0000000c .hidden __riscv_save_3
10000108 g     F .text	00000042 io_clr_pin
10000cc4 g     F .text	00000034 Invoke_GenerateKey
10002598 g     F .text	00000026 memcmp
10000ff0 g     F .text	0000003a Invoke_SM4_KAT
10002526 g     F .text	00000028 .hidden __riscv_save_10
10002352 g     F .text	00000056 cmd_dispatch
10002568 g     F .text	00000016 .hidden __riscv_restore_4
1000255e g     F .text	00000020 .hidden __riscv_restore_8
10000396 g     F .text	00000024 io_cfg_disable_output
10002534 g     F .text	0000001a .hidden __riscv_save_6
10000fb6 g     F .text	0000003a Invoke_HAL_OTP_Read
100008a4 g     F .text	000001b0 mini_vpprintf
10000652 g     F .text	00000048 log_output
100025d8 g     F .text	00000010 memset
1000255e g     F .text	00000020 .hidden __riscv_restore_9
10002568 g     F .text	00000016 .hidden __riscv_restore_7
10000a90 g     F .text	00000194 main
10042df8 g       .bss	00000000 __heap_start__
100013f8 g     F .text	000002d8 cmd_uart_poll
1000008c g     F .text	00000022 io_is_opendrain
10002680 g     O .bss	000002c0 interrupt_vector
10001062 g     F .text	00000034 Invoke_SM2_decryptForward
10000478 g     F .text	00000044 pinmux_uart1_init
100022e2 g     F .text	00000030 cmd_bulk_dispatch
100004e8 g     F .text	0000001c mini_puts
10002944  w    O .bss	00000004 log_output_fn
10100000 g       .bss	00000000 __StackTop
1000036a g     F .text	0000002c per_func_disable_all
100025ea g     F .text	00000022 per_func_enable
1000254e g     F .text	0000000c .hidden __riscv_save_2
100003ba g     F .text	00000040 io_set_pin
10002534 g     F .text	0000001a .hidden __riscv_save_5
1000014a g     F .text	0000017a io_pull_write
100f8000 g       *ABS*	00000000 __StackLimit
10000d68 g     F .text	00000038 Invoke_DestroyKey
10000c90 g     F .text	00000034 Invoke_Check_password
10000da0 g     F .text	0000003c Invoke_GetPubKey
1000255a g     F .text	00000024 .hidden __riscv_restore_12
100022a2 g     F .text	00000020 crypto_busy_enter
1000254e g     F .text	0000000c .hidden __riscv_save_0
10000f86 g     F .text	00000030 Invoke_Security_TRNG_SelfTest
10002948 g     O .bss	00000001 log_en
10000ece g     F .text	0000003c Invoke_SM2_verify
10002572 g     F .text	0000000c .hidden __riscv_restore_1
10002312 g     F .text	00000040 cmd_sm3_bulk_dispatch
1000005c g     F .text	00000030 LL_UART1_MSP_Init
100022c2 g     F .text	00000020 crypto_busy_exit



Disassembly of section .text:

10000000 <Reset_Handler>:
10000000:	00100117          	auipc	sp,0x100
10000004:	00010113          	mv	sp,sp
10000008:	00002297          	auipc	t0,0x2
1000000c:	63828293          	addi	t0,t0,1592 # 10002640 <uart1_rxd>
10000010:	00043317          	auipc	t1,0x43
10000014:	de830313          	addi	t1,t1,-536 # 10042df8 <__bss_end__>
10000018:	0062f663          	bgeu	t0,t1,10000024 <Reset_Handler+0x24>
1000001c:	0002a023          	sw	zero,0(t0)
10000020:	0291                	addi	t0,t0,4
10000022:	bfdd                	j	10000018 <Reset_Handler+0x18>
10000024:	00002297          	auipc	t0,0x2
10000028:	5ec28293          	addi	t0,t0,1516 # 10002610 <__data_end__>
1000002c:	00002317          	auipc	t1,0x2
10000030:	5e430313          	addi	t1,t1,1508 # 10002610 <__data_end__>
10000034:	00002397          	auipc	t2,0x2
10000038:	5dc38393          	addi	t2,t2,1500 # 10002610 <__data_end__>
1000003c:	00737963          	bgeu	t1,t2,1000004e <Reset_Handler+0x4e>
10000040:	0002ae03          	lw	t3,0(t0)
10000044:	01c32023          	sw	t3,0(t1)
10000048:	0291                	addi	t0,t0,4
1000004a:	0311                	addi	t1,t1,4
1000004c:	bfc5                	j	1000003c <Reset_Handler+0x3c>
1000004e:	00001097          	auipc	ra,0x1
10000052:	a42080e7          	jalr	-1470(ra) # 10000a90 <main>
10000056:	a001                	j	10000056 <Reset_Handler+0x56>
10000058:	0000                	unimp

1000005a <LL_UART1_Handler>:
1000005a:	8082                	ret

1000005c <LL_UART1_MSP_Init>:
1000005c:	00002317          	auipc	t1,0x2
10000060:	4f2302e7          	jalr	t0,1266(t1) # 1000254e <__riscv_save_0>
10000064:	100005b7          	lui	a1,0x10000
10000068:	05a58593          	addi	a1,a1,90 # 1000005a <LL_UART1_Handler>
1000006c:	07e00513          	li	a0,126
10000070:	00000097          	auipc	ra,0x0
10000074:	44c080e7          	jalr	1100(ra) # 100004bc <rv_set_int_isr>
10000078:	400a87b7          	lui	a5,0x400a8
1000007c:	10000713          	li	a4,256
10000080:	c0e7a023          	sw	a4,-1024(a5) # 400a7c00 <__global_pointer$+0x2ff6f400>
10000084:	00002317          	auipc	t1,0x2
10000088:	4ee30067          	jr	1262(t1) # 10002572 <__riscv_restore_0>

1000008c <io_is_opendrain>:
1000008c:	00455713          	srli	a4,a0,0x4
10000090:	4006f7b7          	lui	a5,0x4006f
10000094:	19878793          	addi	a5,a5,408 # 4006f198 <__global_pointer$+0x2ff36998>
10000098:	0716                	slli	a4,a4,0x5
1000009a:	40e7c70b          	th.lrw	a4,a5,a4,0
1000009e:	893d                	andi	a0,a0,15
100000a0:	67c1                	lui	a5,0x10
100000a2:	00a79533          	sll	a0,a5,a0
100000a6:	8d79                	and	a0,a0,a4
100000a8:	00a03533          	snez	a0,a0
100000ac:	8082                	ret

100000ae <io_cfg_output>:
100000ae:	00455713          	srli	a4,a0,0x4
100000b2:	4006f7b7          	lui	a5,0x4006f
100000b6:	06e7970b          	th.addsl	a4,a5,a4,3
100000ba:	36072683          	lw	a3,864(a4)
100000be:	893d                	andi	a0,a0,15
100000c0:	67c1                	lui	a5,0x10
100000c2:	00a797b3          	sll	a5,a5,a0
100000c6:	8fd5                	or	a5,a5,a3
100000c8:	36f72023          	sw	a5,864(a4)
100000cc:	8082                	ret

100000ce <io_cfg_input>:
100000ce:	00455793          	srli	a5,a0,0x4
100000d2:	4006f5b7          	lui	a1,0x4006f
100000d6:	06f5980b          	th.addsl	a6,a1,a5,3
100000da:	36082603          	lw	a2,864(a6)
100000de:	893d                	andi	a0,a0,15
100000e0:	4705                	li	a4,1
100000e2:	00a71733          	sll	a4,a4,a0
100000e6:	fff74693          	not	a3,a4
100000ea:	0796                	slli	a5,a5,0x5
100000ec:	8e75                	and	a2,a2,a3
100000ee:	97ae                	add	a5,a5,a1
100000f0:	36c82023          	sw	a2,864(a6)
100000f4:	18078793          	addi	a5,a5,384 # 10180 <Reset_Handler-0xffefe80>
100000f8:	47d0                	lw	a2,12(a5)
100000fa:	0742                	slli	a4,a4,0x10
100000fc:	8ef1                	and	a3,a3,a2
100000fe:	c7d4                	sw	a3,12(a5)
10000100:	47d4                	lw	a3,12(a5)
10000102:	8f55                	or	a4,a4,a3
10000104:	c7d8                	sw	a4,12(a5)
10000106:	8082                	ret

10000108 <io_clr_pin>:
10000108:	00002317          	auipc	t1,0x2
1000010c:	446302e7          	jalr	t0,1094(t1) # 1000254e <__riscv_save_0>
10000110:	00f57693          	andi	a3,a0,15
10000114:	00455793          	srli	a5,a0,0x4
10000118:	6741                	lui	a4,0x10
1000011a:	00d71733          	sll	a4,a4,a3
1000011e:	06c78793          	addi	a5,a5,108
10000122:	4006f6b7          	lui	a3,0x4006f
10000126:	06f6978b          	th.addsl	a5,a3,a5,3
1000012a:	c3d8                	sw	a4,4(a5)
1000012c:	842a                	mv	s0,a0
1000012e:	00000097          	auipc	ra,0x0
10000132:	f5e080e7          	jalr	-162(ra) # 1000008c <io_is_opendrain>
10000136:	c511                	beqz	a0,10000142 <io_clr_pin+0x3a>
10000138:	8522                	mv	a0,s0
1000013a:	00000097          	auipc	ra,0x0
1000013e:	f74080e7          	jalr	-140(ra) # 100000ae <io_cfg_output>
10000142:	00002317          	auipc	t1,0x2
10000146:	43030067          	jr	1072(t1) # 10002572 <__riscv_restore_0>

1000014a <io_pull_write>:
1000014a:	47a9                	li	a5,10
1000014c:	06b7ed63          	bltu	a5,a1,100001c6 <io_pull_write+0x7c>
10000150:	100007b7          	lui	a5,0x10000
10000154:	2c478793          	addi	a5,a5,708 # 100002c4 <io_pull_write+0x17a>
10000158:	44b7c68b          	th.lrw	a3,a5,a1,2
1000015c:	00f57793          	andi	a5,a0,15
10000160:	8111                	srli	a0,a0,0x4
10000162:	4006f737          	lui	a4,0x4006f
10000166:	0516                	slli	a0,a0,0x5
10000168:	953a                	add	a0,a0,a4
1000016a:	18050513          	addi	a0,a0,384
1000016e:	8682                	jr	a3
10000170:	4154                	lw	a3,4(a0)
10000172:	4705                	li	a4,1
10000174:	00f717b3          	sll	a5,a4,a5
10000178:	fff7c713          	not	a4,a5
1000017c:	8ef9                	and	a3,a3,a4
1000017e:	c154                	sw	a3,4(a0)
10000180:	4154                	lw	a3,4(a0)
10000182:	07c2                	slli	a5,a5,0x10
10000184:	fff7c793          	not	a5,a5
10000188:	8efd                	and	a3,a3,a5
1000018a:	c154                	sw	a3,4(a0)
1000018c:	4514                	lw	a3,8(a0)
1000018e:	8f75                	and	a4,a4,a3
10000190:	c518                	sw	a4,8(a0)
10000192:	4518                	lw	a4,8(a0)
10000194:	8ff9                	and	a5,a5,a4
10000196:	c51c                	sw	a5,8(a0)
10000198:	8082                	ret
1000019a:	4154                	lw	a3,4(a0)
1000019c:	4705                	li	a4,1
1000019e:	00f717b3          	sll	a5,a4,a5
100001a2:	00d7e733          	or	a4,a5,a3
100001a6:	c158                	sw	a4,4(a0)
100001a8:	4154                	lw	a3,4(a0)
100001aa:	01079713          	slli	a4,a5,0x10
100001ae:	fff74713          	not	a4,a4
100001b2:	8ef9                	and	a3,a3,a4
100001b4:	c154                	sw	a3,4(a0)
100001b6:	4514                	lw	a3,8(a0)
100001b8:	fff7c793          	not	a5,a5
100001bc:	8ff5                	and	a5,a5,a3
100001be:	c51c                	sw	a5,8(a0)
100001c0:	451c                	lw	a5,8(a0)
100001c2:	8f7d                	and	a4,a4,a5
100001c4:	c518                	sw	a4,8(a0)
100001c6:	8082                	ret
100001c8:	4154                	lw	a3,4(a0)
100001ca:	4705                	li	a4,1
100001cc:	00f717b3          	sll	a5,a4,a5
100001d0:	fff7c713          	not	a4,a5
100001d4:	8ef9                	and	a3,a3,a4
100001d6:	c154                	sw	a3,4(a0)
100001d8:	4154                	lw	a3,4(a0)
100001da:	07c2                	slli	a5,a5,0x10
100001dc:	8edd                	or	a3,a3,a5
100001de:	c154                	sw	a3,4(a0)
100001e0:	4514                	lw	a3,8(a0)
100001e2:	fff7c793          	not	a5,a5
100001e6:	8f75                	and	a4,a4,a3
100001e8:	c518                	sw	a4,8(a0)
100001ea:	4518                	lw	a4,8(a0)
100001ec:	b765                	j	10000194 <io_pull_write+0x4a>
100001ee:	4154                	lw	a3,4(a0)
100001f0:	4705                	li	a4,1
100001f2:	00f717b3          	sll	a5,a4,a5
100001f6:	00f6e733          	or	a4,a3,a5
100001fa:	c158                	sw	a4,4(a0)
100001fc:	4154                	lw	a3,4(a0)
100001fe:	01079713          	slli	a4,a5,0x10
10000202:	fff7c793          	not	a5,a5
10000206:	8ed9                	or	a3,a3,a4
10000208:	c154                	sw	a3,4(a0)
1000020a:	4514                	lw	a3,8(a0)
1000020c:	8ff5                	and	a5,a5,a3
1000020e:	c51c                	sw	a5,8(a0)
10000210:	451c                	lw	a5,8(a0)
10000212:	fff74713          	not	a4,a4
10000216:	b775                	j	100001c2 <io_pull_write+0x78>
10000218:	4705                	li	a4,1
1000021a:	4154                	lw	a3,4(a0)
1000021c:	00f717b3          	sll	a5,a4,a5
10000220:	fff7c713          	not	a4,a5
10000224:	8f75                	and	a4,a4,a3
10000226:	c158                	sw	a4,4(a0)
10000228:	4154                	lw	a3,4(a0)
1000022a:	01079713          	slli	a4,a5,0x10
1000022e:	fff74713          	not	a4,a4
10000232:	8ef9                	and	a3,a3,a4
10000234:	c154                	sw	a3,4(a0)
10000236:	4514                	lw	a3,8(a0)
10000238:	8fd5                	or	a5,a5,a3
1000023a:	b751                	j	100001be <io_pull_write+0x74>
1000023c:	4154                	lw	a3,4(a0)
1000023e:	4705                	li	a4,1
10000240:	00f717b3          	sll	a5,a4,a5
10000244:	00f6e733          	or	a4,a3,a5
10000248:	bff9                	j	10000226 <io_pull_write+0xdc>
1000024a:	4705                	li	a4,1
1000024c:	4154                	lw	a3,4(a0)
1000024e:	00f717b3          	sll	a5,a4,a5
10000252:	fff7c713          	not	a4,a5
10000256:	8f75                	and	a4,a4,a3
10000258:	c158                	sw	a4,4(a0)
1000025a:	4154                	lw	a3,4(a0)
1000025c:	01079713          	slli	a4,a5,0x10
10000260:	8ed9                	or	a3,a3,a4
10000262:	c154                	sw	a3,4(a0)
10000264:	4514                	lw	a3,8(a0)
10000266:	8fd5                	or	a5,a5,a3
10000268:	b75d                	j	1000020e <io_pull_write+0xc4>
1000026a:	4154                	lw	a3,4(a0)
1000026c:	4705                	li	a4,1
1000026e:	00f717b3          	sll	a5,a4,a5
10000272:	00f6e733          	or	a4,a3,a5
10000276:	b7cd                	j	10000258 <io_pull_write+0x10e>
10000278:	4154                	lw	a3,4(a0)
1000027a:	4705                	li	a4,1
1000027c:	00f717b3          	sll	a5,a4,a5
10000280:	fff7c713          	not	a4,a5
10000284:	8ef9                	and	a3,a3,a4
10000286:	c154                	sw	a3,4(a0)
10000288:	4150                	lw	a2,4(a0)
1000028a:	07c2                	slli	a5,a5,0x10
1000028c:	fff7c693          	not	a3,a5
10000290:	8ef1                	and	a3,a3,a2
10000292:	c154                	sw	a3,4(a0)
10000294:	4514                	lw	a3,8(a0)
10000296:	8f75                	and	a4,a4,a3
10000298:	c518                	sw	a4,8(a0)
1000029a:	4518                	lw	a4,8(a0)
1000029c:	8fd9                	or	a5,a5,a4
1000029e:	bde5                	j	10000196 <io_pull_write+0x4c>
100002a0:	4154                	lw	a3,4(a0)
100002a2:	4705                	li	a4,1
100002a4:	00f717b3          	sll	a5,a4,a5
100002a8:	00f6e733          	or	a4,a3,a5
100002ac:	c158                	sw	a4,4(a0)
100002ae:	4154                	lw	a3,4(a0)
100002b0:	01079713          	slli	a4,a5,0x10
100002b4:	8ed9                	or	a3,a3,a4
100002b6:	c154                	sw	a3,4(a0)
100002b8:	4514                	lw	a3,8(a0)
100002ba:	8fd5                	or	a5,a5,a3
100002bc:	c51c                	sw	a5,8(a0)
100002be:	451c                	lw	a5,8(a0)
100002c0:	8f5d                	or	a4,a4,a5
100002c2:	b709                	j	100001c4 <io_pull_write+0x7a>
100002c4:	0170                	addi	a2,sp,140
100002c6:	1000                	addi	s0,sp,32
100002c8:	019a                	slli	gp,gp,0x6
100002ca:	1000                	addi	s0,sp,32
100002cc:	01c8                	addi	a0,sp,196
100002ce:	1000                	addi	s0,sp,32
100002d0:	01ee                	slli	gp,gp,0x1b
100002d2:	1000                	addi	s0,sp,32
100002d4:	0218                	addi	a4,sp,256
100002d6:	1000                	addi	s0,sp,32
100002d8:	023c                	addi	a5,sp,264
100002da:	1000                	addi	s0,sp,32
100002dc:	024a                	slli	tp,tp,0x12
100002de:	1000                	addi	s0,sp,32
100002e0:	026a                	slli	tp,tp,0x1a
100002e2:	1000                	addi	s0,sp,32
100002e4:	0278                	addi	a4,sp,268
100002e6:	1000                	addi	s0,sp,32
100002e8:	019a                	slli	gp,gp,0x6
100002ea:	1000                	addi	s0,sp,32
100002ec:	02a0                	addi	s0,sp,328
100002ee:	1000                	addi	s0,sp,32

100002f0 <per_func_disable>:
100002f0:	00555793          	srli	a5,a0,0x5
100002f4:	06b7958b          	th.addsl	a1,a5,a1,3
100002f8:	400617b7          	lui	a5,0x40061
100002fc:	04b7958b          	th.addsl	a1,a5,a1,2
10000300:	0805a703          	lw	a4,128(a1) # 4006f080 <__global_pointer$+0x2ff36880>
10000304:	4785                	li	a5,1
10000306:	00a797b3          	sll	a5,a5,a0
1000030a:	fff7c793          	not	a5,a5
1000030e:	8ff9                	and	a5,a5,a4
10000310:	08f5a023          	sw	a5,128(a1)
10000314:	8082                	ret

10000316 <per_func0_set>:
10000316:	400907b7          	lui	a5,0x40090
1000031a:	0fc57713          	andi	a4,a0,252
1000031e:	c0078793          	addi	a5,a5,-1024 # 4008fc00 <__global_pointer$+0x2ff57400>
10000322:	973e                	add	a4,a4,a5
10000324:	890d                	andi	a0,a0,3
10000326:	4334                	lw	a3,64(a4)
10000328:	050e                	slli	a0,a0,0x3
1000032a:	0ff00793          	li	a5,255
1000032e:	00a797b3          	sll	a5,a5,a0
10000332:	fff7c793          	not	a5,a5
10000336:	8ff5                	and	a5,a5,a3
10000338:	00a595b3          	sll	a1,a1,a0
1000033c:	8fcd                	or	a5,a5,a1
1000033e:	c33c                	sw	a5,64(a4)
10000340:	8082                	ret

10000342 <per_func0_enable>:
10000342:	400906b7          	lui	a3,0x40090
10000346:	0fc57713          	andi	a4,a0,252
1000034a:	c0068693          	addi	a3,a3,-1024 # 4008fc00 <__global_pointer$+0x2ff57400>
1000034e:	9736                	add	a4,a4,a3
10000350:	4334                	lw	a3,64(a4)
10000352:	00357793          	andi	a5,a0,3
10000356:	078e                	slli	a5,a5,0x3
10000358:	00f595b3          	sll	a1,a1,a5
1000035c:	8dd5                	or	a1,a1,a3
1000035e:	c32c                	sw	a1,64(a4)
10000360:	4581                	li	a1,0
10000362:	00002317          	auipc	t1,0x2
10000366:	28830067          	jr	648(t1) # 100025ea <per_func_enable>

1000036a <per_func_disable_all>:
1000036a:	00002317          	auipc	t1,0x2
1000036e:	1e4302e7          	jalr	t0,484(t1) # 1000254e <__riscv_save_0>
10000372:	84aa                	mv	s1,a0
10000374:	4401                	li	s0,0
10000376:	4911                	li	s2,4
10000378:	85a2                	mv	a1,s0
1000037a:	0405                	addi	s0,s0,1
1000037c:	8526                	mv	a0,s1
1000037e:	0ff47413          	zext.b	s0,s0
10000382:	00000097          	auipc	ra,0x0
10000386:	f6e080e7          	jalr	-146(ra) # 100002f0 <per_func_disable>
1000038a:	ff2417e3          	bne	s0,s2,10000378 <per_func_disable_all+0xe>
1000038e:	00002317          	auipc	t1,0x2
10000392:	1e430067          	jr	484(t1) # 10002572 <__riscv_restore_0>

10000396 <io_cfg_disable_output>:
10000396:	00455713          	srli	a4,a0,0x4
1000039a:	4006f7b7          	lui	a5,0x4006f
1000039e:	06e7970b          	th.addsl	a4,a5,a4,3
100003a2:	36072683          	lw	a3,864(a4) # 4006f360 <__global_pointer$+0x2ff36b60>
100003a6:	893d                	andi	a0,a0,15
100003a8:	67c1                	lui	a5,0x10
100003aa:	00a797b3          	sll	a5,a5,a0
100003ae:	fff7c793          	not	a5,a5
100003b2:	8ff5                	and	a5,a5,a3
100003b4:	36f72023          	sw	a5,864(a4)
100003b8:	8082                	ret

100003ba <io_set_pin>:
100003ba:	00002317          	auipc	t1,0x2
100003be:	194302e7          	jalr	t0,404(t1) # 1000254e <__riscv_save_0>
100003c2:	842a                	mv	s0,a0
100003c4:	00000097          	auipc	ra,0x0
100003c8:	cc8080e7          	jalr	-824(ra) # 1000008c <io_is_opendrain>
100003cc:	c511                	beqz	a0,100003d8 <io_set_pin+0x1e>
100003ce:	8522                	mv	a0,s0
100003d0:	00000097          	auipc	ra,0x0
100003d4:	fc6080e7          	jalr	-58(ra) # 10000396 <io_cfg_disable_output>
100003d8:	00445793          	srli	a5,s0,0x4
100003dc:	4006f6b7          	lui	a3,0x4006f
100003e0:	883d                	andi	s0,s0,15
100003e2:	4705                	li	a4,1
100003e4:	06c78793          	addi	a5,a5,108 # 1006c <Reset_Handler-0xffeff94>
100003e8:	00871733          	sll	a4,a4,s0
100003ec:	06f6978b          	th.addsl	a5,a3,a5,3
100003f0:	c3d8                	sw	a4,4(a5)
100003f2:	00002317          	auipc	t1,0x2
100003f6:	18030067          	jr	384(t1) # 10002572 <__riscv_restore_0>

100003fa <io_toggle_pin>:
100003fa:	00002317          	auipc	t1,0x2
100003fe:	154302e7          	jalr	t0,340(t1) # 1000254e <__riscv_save_0>
10000402:	00455713          	srli	a4,a0,0x4
10000406:	4006f6b7          	lui	a3,0x4006f
1000040a:	06c70713          	addi	a4,a4,108
1000040e:	06e6970b          	th.addsl	a4,a3,a4,3
10000412:	4354                	lw	a3,4(a4)
10000414:	00f57793          	andi	a5,a0,15
10000418:	4705                	li	a4,1
1000041a:	00f717b3          	sll	a5,a4,a5
1000041e:	8ff5                	and	a5,a5,a3
10000420:	cb89                	beqz	a5,10000432 <io_toggle_pin+0x38>
10000422:	00000097          	auipc	ra,0x0
10000426:	ce6080e7          	jalr	-794(ra) # 10000108 <io_clr_pin>
1000042a:	00002317          	auipc	t1,0x2
1000042e:	14830067          	jr	328(t1) # 10002572 <__riscv_restore_0>
10000432:	00000097          	auipc	ra,0x0
10000436:	f88080e7          	jalr	-120(ra) # 100003ba <io_set_pin>
1000043a:	bfc5                	j	1000042a <io_toggle_pin+0x30>

1000043c <uart_io_cfg>:
1000043c:	00002317          	auipc	t1,0x2
10000440:	112302e7          	jalr	t0,274(t1) # 1000254e <__riscv_save_0>
10000444:	842e                	mv	s0,a1
10000446:	84aa                	mv	s1,a0
10000448:	00000097          	auipc	ra,0x0
1000044c:	f72080e7          	jalr	-142(ra) # 100003ba <io_set_pin>
10000450:	8526                	mv	a0,s1
10000452:	00000097          	auipc	ra,0x0
10000456:	c5c080e7          	jalr	-932(ra) # 100000ae <io_cfg_output>
1000045a:	8522                	mv	a0,s0
1000045c:	00000097          	auipc	ra,0x0
10000460:	c72080e7          	jalr	-910(ra) # 100000ce <io_cfg_input>
10000464:	45a5                	li	a1,9
10000466:	8522                	mv	a0,s0
10000468:	00000097          	auipc	ra,0x0
1000046c:	ce2080e7          	jalr	-798(ra) # 1000014a <io_pull_write>
10000470:	00002317          	auipc	t1,0x2
10000474:	10230067          	jr	258(t1) # 10002572 <__riscv_restore_0>

10000478 <pinmux_uart1_init>:
10000478:	00002317          	auipc	t1,0x2
1000047c:	0d6302e7          	jalr	t0,214(t1) # 1000254e <__riscv_save_0>
10000480:	10002437          	lui	s0,0x10002
10000484:	100024b7          	lui	s1,0x10002
10000488:	64a480a3          	sb	a0,1601(s1) # 10002641 <uart1_txd>
1000048c:	64b40023          	sb	a1,1600(s0) # 10002640 <uart1_rxd>
10000490:	00000097          	auipc	ra,0x0
10000494:	fac080e7          	jalr	-84(ra) # 1000043c <uart_io_cfg>
10000498:	6414c503          	lbu	a0,1601(s1)
1000049c:	45c1                	li	a1,16
1000049e:	00000097          	auipc	ra,0x0
100004a2:	ea4080e7          	jalr	-348(ra) # 10000342 <per_func0_enable>
100004a6:	64044503          	lbu	a0,1600(s0)
100004aa:	45c5                	li	a1,17
100004ac:	00000097          	auipc	ra,0x0
100004b0:	e96080e7          	jalr	-362(ra) # 10000342 <per_func0_enable>
100004b4:	00002317          	auipc	t1,0x2
100004b8:	0be30067          	jr	190(t1) # 10002572 <__riscv_restore_0>

100004bc <rv_set_int_isr>:
100004bc:	100027b7          	lui	a5,0x10002
100004c0:	68078793          	addi	a5,a5,1664 # 10002680 <interrupt_vector>
100004c4:	44a7d58b          	th.srw	a1,a5,a0,2
100004c8:	8082                	ret

100004ca <uart_log_tx>:
100004ca:	4781                	li	a5,0
100004cc:	00b78d63          	beq	a5,a1,100004e6 <uart_log_tx+0x1c>
100004d0:	400a16b7          	lui	a3,0x400a1
100004d4:	5298                	lw	a4,32(a3)
100004d6:	20077713          	andi	a4,a4,512
100004da:	df6d                	beqz	a4,100004d4 <uart_log_tx+0xa>
100004dc:	80f5470b          	th.lrbu	a4,a0,a5,0
100004e0:	0785                	addi	a5,a5,1
100004e2:	c2d8                	sw	a4,4(a3)
100004e4:	b7e5                	j	100004cc <uart_log_tx+0x2>
100004e6:	8082                	ret

100004e8 <mini_puts>:
100004e8:	00002317          	auipc	t1,0x2
100004ec:	066302e7          	jalr	t0,102(t1) # 1000254e <__riscv_save_0>
100004f0:	842e                	mv	s0,a1
100004f2:	00000097          	auipc	ra,0x0
100004f6:	fd8080e7          	jalr	-40(ra) # 100004ca <uart_log_tx>
100004fa:	8522                	mv	a0,s0
100004fc:	00002317          	auipc	t1,0x2
10000500:	07630067          	jr	118(t1) # 10002572 <__riscv_restore_0>

10000504 <uart_log_init>:
10000504:	00002317          	auipc	t1,0x2
10000508:	04a302e7          	jalr	t0,74(t1) # 1000254e <__riscv_save_0>
1000050c:	00000097          	auipc	ra,0x0
10000510:	b50080e7          	jalr	-1200(ra) # 1000005c <LL_UART1_MSP_Init>
10000514:	0c300593          	li	a1,195
10000518:	0c400513          	li	a0,196
1000051c:	00000097          	auipc	ra,0x0
10000520:	f5c080e7          	jalr	-164(ra) # 10000478 <pinmux_uart1_init>
10000524:	400a17b7          	lui	a5,0x400a1
10000528:	47d8                	lw	a4,12(a5)
1000052a:	08076713          	ori	a4,a4,128
1000052e:	c7d8                	sw	a4,12(a5)
10000530:	28b00713          	li	a4,651
10000534:	c798                	sw	a4,8(a5)
10000536:	47d8                	lw	a4,12(a5)
10000538:	f7f77713          	andi	a4,a4,-129
1000053c:	c7d8                	sw	a4,12(a5)
1000053e:	471d                	li	a4,7
10000540:	cfd8                	sw	a4,28(a5)
10000542:	470d                	li	a4,3
10000544:	c7d8                	sw	a4,12(a5)
10000546:	00002317          	auipc	t1,0x2
1000054a:	02c30067          	jr	44(t1) # 10002572 <__riscv_restore_0>
1000054e:	0a0d                	addi	s4,s4,3
10000550:	2500                	.insn	2, 0x2500
10000552:	2f490073          	.insn	4, 0x2f490073
10000556:	4f4e                	lw	t5,208(sp)
10000558:	545f 4741 653a      	.insn	6, 0x653a4741545f
1000055e:	746e                	flw	fs0,248(sp)
10000560:	7265                	lui	tp,0xffff9
10000562:	6d5f 6961 006e      	.insn	6, 0x006e69616d5f
10000568:	2f49                	jal	10000cfa <Invoke_StoreKey+0x2>
1000056a:	4f4e                	lw	t5,208(sp)
1000056c:	545f 4741 693a      	.insn	6, 0x693a4741545f
10000572:	696e                	flw	fs2,216(sp)
10000574:	2074                	.insn	2, 0x2074
10000576:	6966                	flw	fs2,88(sp)
10000578:	696e                	flw	fs2,216(sp)
1000057a:	64656873          	csrrsi	a6,hviprio1,10
1000057e:	4500                	lw	s0,8(a0)
10000580:	5f4f4e2f          	.insn	4, 0x5f4f4e2f
10000584:	4154                	lw	a3,4(a0)
10000586:	72573a47          	.insn	4, 0x72573a47
1000058a:	7469                	lui	s0,0xffffa
1000058c:	2065                	jal	10000634 <uart_log_init+0x130>
1000058e:	7830                	flw	fa2,112(s0)
10000590:	3034                	.insn	2, 0x3034
10000592:	4130                	lw	a2,64(a0)
10000594:	30304337          	lui	t1,0x30304
10000598:	4620                	lw	s0,72(a2)
1000059a:	6961                	lui	s2,0x18
1000059c:	656c                	flw	fa1,76(a0)
1000059e:	3a64                	.insn	2, 0x3a64
100005a0:	5520                	lw	s0,104(a0)
100005a2:	706e                	flw	ft0,248(sp)
100005a4:	6972                	flw	fs2,28(sp)
100005a6:	6976                	flw	fs2,92(sp)
100005a8:	656c                	flw	fa1,76(a0)
100005aa:	20646567          	.insn	4, 0x20646567
100005ae:	6341                	lui	t1,0x10
100005b0:	73736563          	bltu	t1,s7,10000cda <Invoke_GenerateKey+0x16>
100005b4:	000a                	c.slli	zero,0x2
100005b6:	2f49                	jal	10000d48 <Invoke_Load_sram_otp+0x18>
100005b8:	4f4e                	lw	t5,208(sp)
100005ba:	545f 4741 573a      	.insn	6, 0x573a4741545f
100005c0:	6972                	flw	fs2,28(sp)
100005c2:	6574                	flw	fa3,76(a0)
100005c4:	3020                	.insn	2, 0x3020
100005c6:	3478                	.insn	2, 0x3478
100005c8:	3030                	.insn	2, 0x3030
100005ca:	3741                	jal	1000054a <uart_log_init+0x46>
100005cc:	20303043          	fmadd.s	ft0,ft0,ft3,ft4,rup
100005d0:	63637553          	.insn	4, 0x63637553
100005d4:	7365                	lui	t1,0xffff9
100005d6:	000a2173          	csrrs	sp,0x0,s4
100005da:	2f45                	jal	10000d8a <Invoke_DestroyKey+0x22>
100005dc:	4f4e                	lw	t5,208(sp)
100005de:	545f 4741 573a      	.insn	6, 0x573a4741545f
100005e4:	6972                	flw	fs2,28(sp)
100005e6:	6574                	flw	fa3,76(a0)
100005e8:	3020                	.insn	2, 0x3020
100005ea:	3478                	.insn	2, 0x3478
100005ec:	3030                	.insn	2, 0x3030
100005ee:	3741                	jal	1000056e <uart_log_init+0x6a>
100005f0:	20303143          	fmadd.s	ft2,ft0,ft3,ft4,rup
100005f4:	6146                	flw	ft2,80(sp)
100005f6:	6c69                	lui	s8,0x1a
100005f8:	6465                	lui	s0,0x19
100005fa:	203a                	.insn	2, 0x203a
100005fc:	6e55                	lui	t3,0x15
100005fe:	7270                	flw	fa2,100(a2)
10000600:	7669                	lui	a2,0xffffa
10000602:	6c69                	lui	s8,0x1a
10000604:	6765                	lui	a4,0x19
10000606:	6465                	lui	s0,0x19
10000608:	4120                	lw	s0,64(a0)
1000060a:	73656363          	bltu	a0,s6,10000d30 <Invoke_Load_sram_otp>
1000060e:	49000a73          	.insn	4, 0x49000a73
10000612:	5f4f4e2f          	.insn	4, 0x5f4f4e2f
10000616:	4154                	lw	a3,4(a0)
10000618:	72573a47          	.insn	4, 0x72573a47
1000061c:	7469                	lui	s0,0xffffa
1000061e:	2065                	jal	100006c6 <log_hex_output+0x2c>
10000620:	7830                	flw	fa2,112(s0)
10000622:	3034                	.insn	2, 0x3034
10000624:	4130                	lw	a2,64(a0)
10000626:	30314337          	lui	t1,0x30314
1000062a:	5320                	lw	s0,96(a4)
1000062c:	6375                	lui	t1,0x1d
1000062e:	73736563          	bltu	t1,s7,10000d58 <Invoke_Load_sram_otp+0x28>
10000632:	0a21                	addi	s4,s4,8
10000634:	4900                	lw	s0,16(a0)
10000636:	5f4f4e2f          	.insn	4, 0x5f4f4e2f
1000063a:	4154                	lw	a3,4(a0)
1000063c:	61753a47          	fmsub.s	fs4,fa0,fs7,fa2,rup
10000640:	7472                	flw	fs0,60(sp)
10000642:	6320                	flw	fs0,64(a4)
10000644:	616d6d6f          	jal	s10,100d6c5a <__bss_end__+0x93e62>
10000648:	646e                	flw	fs0,216(sp)
1000064a:	7220                	flw	fs0,96(a2)
1000064c:	6165                	addi	sp,sp,112
1000064e:	7964                	flw	fs1,116(a0)
10000650:	0000                	unimp

10000652 <log_output>:
10000652:	7139                	addi	sp,sp,-64
10000654:	cc22                	sw	s0,24(sp)
10000656:	842a                	mv	s0,a0
10000658:	10000537          	lui	a0,0x10000
1000065c:	d432                	sw	a2,40(sp)
1000065e:	d636                	sw	a3,44(sp)
10000660:	862e                	mv	a2,a1
10000662:	1034                	addi	a3,sp,40
10000664:	4581                	li	a1,0
10000666:	4e850513          	addi	a0,a0,1256 # 100004e8 <mini_puts>
1000066a:	ce06                	sw	ra,28(sp)
1000066c:	d83a                	sw	a4,48(sp)
1000066e:	da3e                	sw	a5,52(sp)
10000670:	dc42                	sw	a6,56(sp)
10000672:	de46                	sw	a7,60(sp)
10000674:	c636                	sw	a3,12(sp)
10000676:	00000097          	auipc	ra,0x0
1000067a:	22e080e7          	jalr	558(ra) # 100008a4 <mini_vpprintf>
1000067e:	c811                	beqz	s0,10000692 <log_output+0x40>
10000680:	10000537          	lui	a0,0x10000
10000684:	4589                	li	a1,2
10000686:	54e50513          	addi	a0,a0,1358 # 1000054e <uart_log_init+0x4a>
1000068a:	00000097          	auipc	ra,0x0
1000068e:	e40080e7          	jalr	-448(ra) # 100004ca <uart_log_tx>
10000692:	40f2                	lw	ra,28(sp)
10000694:	4462                	lw	s0,24(sp)
10000696:	6121                	addi	sp,sp,64
10000698:	8082                	ret

1000069a <log_hex_output>:
1000069a:	00159793          	slli	a5,a1,0x1
1000069e:	07c5                	addi	a5,a5,17 # 400a1011 <__global_pointer$+0x2ff68811>
100006a0:	1141                	addi	sp,sp,-16 # 100ffff0 <__StackLimit+0x7ff0>
100006a2:	8391                	srli	a5,a5,0x4
100006a4:	c422                	sw	s0,8(sp)
100006a6:	c606                	sw	ra,12(sp)
100006a8:	0800                	addi	s0,sp,16
100006aa:	0792                	slli	a5,a5,0x4
100006ac:	10000737          	lui	a4,0x10000
100006b0:	40f10133          	sub	sp,sp,a5
100006b4:	860a                	mv	a2,sp
100006b6:	4781                	li	a5,0
100006b8:	74270713          	addi	a4,a4,1858 # 10000742 <hex_num_tab>
100006bc:	00110813          	addi	a6,sp,1
100006c0:	3c07b68b          	th.extu	a3,a5,15,0
100006c4:	02b6ec63          	bltu	a3,a1,100006fc <log_hex_output+0x62>
100006c8:	4729                	li	a4,10
100006ca:	02b6178b          	th.addsl	a5,a2,a1,1
100006ce:	02b6570b          	th.srb	a4,a2,a1,1
100006d2:	100006b7          	lui	a3,0x10000
100006d6:	10000537          	lui	a0,0x10000
100006da:	000780a3          	sb	zero,1(a5)
100006de:	55168693          	addi	a3,a3,1361 # 10000551 <uart_log_init+0x4d>
100006e2:	4581                	li	a1,0
100006e4:	4e850513          	addi	a0,a0,1256 # 100004e8 <mini_puts>
100006e8:	00000097          	auipc	ra,0x0
100006ec:	1bc080e7          	jalr	444(ra) # 100008a4 <mini_vpprintf>
100006f0:	ff040113          	addi	sp,s0,-16 # ffff9ff0 <__global_pointer$+0xefec17f0>
100006f4:	40b2                	lw	ra,12(sp)
100006f6:	4422                	lw	s0,8(sp)
100006f8:	0141                	addi	sp,sp,16
100006fa:	8082                	ret
100006fc:	80f5468b          	th.lrbu	a3,a0,a5,0
10000700:	0046d893          	srli	a7,a3,0x4
10000704:	8117488b          	th.lrbu	a7,a4,a7,0
10000708:	8abd                	andi	a3,a3,15
1000070a:	80d7468b          	th.lrbu	a3,a4,a3,0
1000070e:	02f6588b          	th.srb	a7,a2,a5,1
10000712:	02f8568b          	th.srb	a3,a6,a5,1
10000716:	0785                	addi	a5,a5,1
10000718:	b765                	j	100006c0 <log_hex_output+0x26>

1000071a <ls_log_init>:
1000071a:	100007b7          	lui	a5,0x10000
1000071e:	10003737          	lui	a4,0x10003
10000722:	65278793          	addi	a5,a5,1618 # 10000652 <log_output>
10000726:	94f72223          	sw	a5,-1724(a4) # 10002944 <log_output_fn>
1000072a:	100007b7          	lui	a5,0x10000
1000072e:	10003737          	lui	a4,0x10003
10000732:	69a78793          	addi	a5,a5,1690 # 1000069a <log_hex_output>
10000736:	94f72023          	sw	a5,-1728(a4) # 10002940 <log_hex_output_fn>
1000073a:	00000317          	auipc	t1,0x0
1000073e:	dca30067          	jr	-566(t1) # 10000504 <uart_log_init>

10000742 <hex_num_tab>:
10000742:	33323130 37363534 42413938 46454443     0123456789ABCDEF
10000752:	                                         ..

10000754 <mini_pad>:
10000754:	00068863          	beqz	a3,10000764 <mini_pad+0x10>
10000758:	4801                	li	a6,0
1000075a:	00b6d763          	bge	a3,a1,10000768 <mini_pad+0x14>
1000075e:	85b6                	mv	a1,a3
10000760:	4805                	li	a6,1
10000762:	a019                	j	10000768 <mini_pad+0x14>
10000764:	4801                	li	a6,0
10000766:	86ae                	mv	a3,a1
10000768:	8e8d                	sub	a3,a3,a1
1000076a:	4781                	li	a5,0
1000076c:	40f688b3          	sub	a7,a3,a5
10000770:	05104663          	bgtz	a7,100007bc <mini_pad+0x68>
10000774:	0006a793          	slti	a5,a3,0
10000778:	42f0168b          	th.mvnez	a3,zero,a5
1000077c:	96ba                	add	a3,a3,a4
1000077e:	4781                	li	a5,0
10000780:	40f58633          	sub	a2,a1,a5
10000784:	04c04063          	bgtz	a2,100007c4 <mini_pad+0x70>
10000788:	0005a793          	slti	a5,a1,0
1000078c:	42f0158b          	th.mvnez	a1,zero,a5
10000790:	95b6                	add	a1,a1,a3
10000792:	40e58533          	sub	a0,a1,a4
10000796:	02080263          	beqz	a6,100007ba <mini_pad+0x66>
1000079a:	02b77063          	bgeu	a4,a1,100007ba <mini_pad+0x66>
1000079e:	02a00793          	li	a5,42
100007a2:	86ae                	mv	a3,a1
100007a4:	09f6d78b          	th.sbib	a5,(a3),-1,0
100007a8:	00d77963          	bgeu	a4,a3,100007ba <mini_pad+0x66>
100007ac:	86ae                	mv	a3,a1
100007ae:	09e6d78b          	th.sbib	a5,(a3),-2,0
100007b2:	00d77463          	bgeu	a4,a3,100007ba <mini_pad+0x66>
100007b6:	fef58ea3          	sb	a5,-3(a1)
100007ba:	8082                	ret
100007bc:	00f7560b          	th.srb	a2,a4,a5,0
100007c0:	0785                	addi	a5,a5,1
100007c2:	b76d                	j	1000076c <mini_pad+0x18>
100007c4:	80f5460b          	th.lrbu	a2,a0,a5,0
100007c8:	00f6d60b          	th.srb	a2,a3,a5,0
100007cc:	0785                	addi	a5,a5,1
100007ce:	bf4d                	j	10000780 <mini_pad+0x2c>

100007d0 <_puts>:
100007d0:	86aa                	mv	a3,a0
100007d2:	852e                	mv	a0,a1
100007d4:	ce01                	beqz	a2,100007ec <_puts+0x1c>
100007d6:	00062883          	lw	a7,0(a2) # ffffa000 <__global_pointer$+0xefec1800>
100007da:	4701                	li	a4,0
100007dc:	425c                	lw	a5,4(a2)
100007de:	00a74863          	blt	a4,a0,100007ee <_puts+0x1e>
100007e2:	00078023          	sb	zero,0(a5)
100007e6:	4248                	lw	a0,4(a2)
100007e8:	41150533          	sub	a0,a0,a7
100007ec:	8082                	ret
100007ee:	00862803          	lw	a6,8(a2)
100007f2:	420c                	lw	a1,0(a2)
100007f4:	187d                	addi	a6,a6,-1
100007f6:	95c2                	add	a1,a1,a6
100007f8:	feb785e3          	beq	a5,a1,100007e2 <_puts+0x12>
100007fc:	00178593          	addi	a1,a5,1
10000800:	c24c                	sw	a1,4(a2)
10000802:	80e6c58b          	th.lrbu	a1,a3,a4,0
10000806:	0705                	addi	a4,a4,1
10000808:	00b78023          	sb	a1,0(a5)
1000080c:	bfc1                	j	100007dc <_puts+0xc>

1000080e <mini_itoa.part.0>:
1000080e:	4e01                	li	t3,0
10000810:	00055763          	bgez	a0,1000081e <mini_itoa.part.0+0x10>
10000814:	00069563          	bnez	a3,1000081e <mini_itoa.part.0+0x10>
10000818:	40a00533          	neg	a0,a0
1000081c:	4e05                	li	t3,1
1000081e:	00167793          	andi	a5,a2,1
10000822:	06100693          	li	a3,97
10000826:	04100613          	li	a2,65
1000082a:	40f6960b          	th.mveqz	a2,a3,a5
1000082e:	88ba                	mv	a7,a4
10000830:	4f25                	li	t5,9
10000832:	1659                	addi	a2,a2,-10
10000834:	02b57833          	remu	a6,a0,a1
10000838:	8eaa                	mv	t4,a0
1000083a:	0ff87793          	zext.b	a5,a6
1000083e:	03078313          	addi	t1,a5,48
10000842:	00c786b3          	add	a3,a5,a2
10000846:	0ff37313          	zext.b	t1,t1
1000084a:	0ff6f693          	zext.b	a3,a3
1000084e:	010f3833          	sltu	a6,t5,a6
10000852:	4103168b          	th.mveqz	a3,t1,a6
10000856:	87c6                	mv	a5,a7
10000858:	1817d68b          	th.sbia	a3,(a5),1,0
1000085c:	02b55533          	divu	a0,a0,a1
10000860:	02bef663          	bgeu	t4,a1,1000088c <mini_itoa.part.0+0x7e>
10000864:	000e0863          	beqz	t3,10000874 <mini_itoa.part.0+0x66>
10000868:	02d00693          	li	a3,45
1000086c:	00d78023          	sb	a3,0(a5)
10000870:	00288793          	addi	a5,a7,2
10000874:	40e78533          	sub	a0,a5,a4
10000878:	4609                	li	a2,2
1000087a:	00078023          	sb	zero,0(a5)
1000087e:	4681                	li	a3,0
10000880:	02c54633          	div	a2,a0,a2
10000884:	17fd                	addi	a5,a5,-1
10000886:	00c6c563          	blt	a3,a2,10000890 <mini_itoa.part.0+0x82>
1000088a:	8082                	ret
1000088c:	88be                	mv	a7,a5
1000088e:	b75d                	j	10000834 <mini_itoa.part.0+0x26>
10000890:	0007c803          	lbu	a6,0(a5)
10000894:	80d7458b          	th.lrbu	a1,a4,a3,0
10000898:	00d7580b          	th.srb	a6,a4,a3,0
1000089c:	00b78023          	sb	a1,0(a5)
100008a0:	0685                	addi	a3,a3,1
100008a2:	b7cd                	j	10000884 <mini_itoa.part.0+0x76>

100008a4 <mini_vpprintf>:
100008a4:	00002317          	auipc	t1,0x2
100008a8:	c82302e7          	jalr	t0,-894(t1) # 10002526 <__riscv_save_10>
100008ac:	7139                	addi	sp,sp,-64
100008ae:	8432                	mv	s0,a2
100008b0:	8d36                	mv	s10,a3
100008b2:	e905                	bnez	a0,100008e2 <mini_vpprintf+0x3e>
100008b4:	100004b7          	lui	s1,0x10000
100008b8:	4901                	li	s2,0
100008ba:	7d048493          	addi	s1,s1,2000 # 100007d0 <_puts>
100008be:	4981                	li	s3,0
100008c0:	02500a13          	li	s4,37
100008c4:	02000a93          	li	s5,32
100008c8:	4b29                	li	s6,10
100008ca:	8c22                	mv	s8,s0
100008cc:	981c478b          	th.lbuia	a5,(s8),1,0
100008d0:	00f107a3          	sb	a5,15(sp)
100008d4:	eb91                	bnez	a5,100008e8 <mini_vpprintf+0x44>
100008d6:	854e                	mv	a0,s3
100008d8:	6121                	addi	sp,sp,64
100008da:	00002317          	auipc	t1,0x2
100008de:	c8430067          	jr	-892(t1) # 1000255e <__riscv_restore_10>
100008e2:	84aa                	mv	s1,a0
100008e4:	892e                	mv	s2,a1
100008e6:	bfe1                	j	100008be <mini_vpprintf+0x1a>
100008e8:	01478c63          	beq	a5,s4,10000900 <mini_vpprintf+0x5c>
100008ec:	864a                	mv	a2,s2
100008ee:	4585                	li	a1,1
100008f0:	00f10513          	addi	a0,sp,15
100008f4:	9482                	jalr	s1
100008f6:	8bea                	mv	s7,s10
100008f8:	8462                	mv	s0,s8
100008fa:	99aa                	add	s3,s3,a0
100008fc:	8d5e                	mv	s10,s7
100008fe:	b7f1                	j	100008ca <mini_vpprintf+0x26>
10000900:	00144783          	lbu	a5,1(s0)
10000904:	8cd6                	mv	s9,s5
10000906:	0409                	addi	s0,s0,2
10000908:	fd078713          	addi	a4,a5,-48
1000090c:	40e79c8b          	th.mveqz	s9,a5,a4
10000910:	00f107a3          	sb	a5,15(sp)
10000914:	4681                	li	a3,0
10000916:	4701                	li	a4,0
10000918:	45a5                	li	a1,9
1000091a:	fd078613          	addi	a2,a5,-48
1000091e:	0ff67513          	zext.b	a0,a2
10000922:	04a5fe63          	bgeu	a1,a0,1000097e <mini_vpprintf+0xda>
10000926:	00068463          	beqz	a3,1000092e <mini_vpprintf+0x8a>
1000092a:	00f107a3          	sb	a5,15(sp)
1000092e:	01972693          	slti	a3,a4,25
10000932:	4c61                	li	s8,24
10000934:	06c00613          	li	a2,108
10000938:	42d71c0b          	th.mvnez	s8,a4,a3
1000093c:	4681                	li	a3,0
1000093e:	00c79763          	bne	a5,a2,1000094c <mini_vpprintf+0xa8>
10000942:	9814478b          	th.lbuia	a5,(s0),1,0
10000946:	4685                	li	a3,1
10000948:	00f107a3          	sb	a5,15(sp)
1000094c:	00f14603          	lbu	a2,15(sp)
10000950:	06400793          	li	a5,100
10000954:	06f60763          	beq	a2,a5,100009c2 <mini_vpprintf+0x11e>
10000958:	02c7ea63          	bltu	a5,a2,1000098c <mini_vpprintf+0xe8>
1000095c:	05800793          	li	a5,88
10000960:	0af60763          	beq	a2,a5,10000a0e <mini_vpprintf+0x16a>
10000964:	06300793          	li	a5,99
10000968:	0cf60763          	beq	a2,a5,10000a36 <mini_vpprintf+0x192>
1000096c:	f60605e3          	beqz	a2,100008d6 <mini_vpprintf+0x32>
10000970:	864a                	mv	a2,s2
10000972:	4585                	li	a1,1
10000974:	00f10513          	addi	a0,sp,15
10000978:	9482                	jalr	s1
1000097a:	8bea                	mv	s7,s10
1000097c:	bfbd                	j	100008fa <mini_vpprintf+0x56>
1000097e:	2167160b          	th.mula	a2,a4,s6
10000982:	9814478b          	th.lbuia	a5,(s0),1,0
10000986:	4685                	li	a3,1
10000988:	8732                	mv	a4,a2
1000098a:	bf41                	j	1000091a <mini_vpprintf+0x76>
1000098c:	07500793          	li	a5,117
10000990:	02f60963          	beq	a2,a5,100009c2 <mini_vpprintf+0x11e>
10000994:	07800793          	li	a5,120
10000998:	06f60b63          	beq	a2,a5,10000a0e <mini_vpprintf+0x16a>
1000099c:	07300793          	li	a5,115
100009a0:	fcf618e3          	bne	a2,a5,10000970 <mini_vpprintf+0xcc>
100009a4:	000d2503          	lw	a0,0(s10)
100009a8:	004d0b93          	addi	s7,s10,4
100009ac:	4581                	li	a1,0
100009ae:	80b5478b          	th.lrbu	a5,a0,a1,0
100009b2:	efd9                	bnez	a5,10000a50 <mini_vpprintf+0x1ac>
100009b4:	864a                	mv	a2,s2
100009b6:	04e05263          	blez	a4,100009fa <mini_vpprintf+0x156>
100009ba:	0818                	addi	a4,sp,16
100009bc:	86e2                	mv	a3,s8
100009be:	8666                	mv	a2,s9
100009c0:	a035                	j	100009ec <mini_vpprintf+0x148>
100009c2:	004d0b93          	addi	s7,s10,4
100009c6:	ce85                	beqz	a3,100009fe <mini_vpprintf+0x15a>
100009c8:	f8b60613          	addi	a2,a2,-117
100009cc:	1038                	addi	a4,sp,40
100009ce:	00163693          	seqz	a3,a2
100009d2:	000d2503          	lw	a0,0(s10)
100009d6:	4601                	li	a2,0
100009d8:	45a9                	li	a1,10
100009da:	00000097          	auipc	ra,0x0
100009de:	e34080e7          	jalr	-460(ra) # 1000080e <mini_itoa.part.0>
100009e2:	0818                	addi	a4,sp,16
100009e4:	86e2                	mv	a3,s8
100009e6:	8666                	mv	a2,s9
100009e8:	85aa                	mv	a1,a0
100009ea:	1028                	addi	a0,sp,40
100009ec:	00000097          	auipc	ra,0x0
100009f0:	d68080e7          	jalr	-664(ra) # 10000754 <mini_pad>
100009f4:	85aa                	mv	a1,a0
100009f6:	864a                	mv	a2,s2
100009f8:	0808                	addi	a0,sp,16
100009fa:	9482                	jalr	s1
100009fc:	bdfd                	j	100008fa <mini_vpprintf+0x56>
100009fe:	07500793          	li	a5,117
10000a02:	1038                	addi	a4,sp,40
10000a04:	4685                	li	a3,1
10000a06:	fcf606e3          	beq	a2,a5,100009d2 <mini_vpprintf+0x12e>
10000a0a:	4681                	li	a3,0
10000a0c:	b7d9                	j	100009d2 <mini_vpprintf+0x12e>
10000a0e:	000d2503          	lw	a0,0(s10)
10000a12:	fa860613          	addi	a2,a2,-88
10000a16:	00163613          	seqz	a2,a2
10000a1a:	1038                	addi	a4,sp,40
10000a1c:	4685                	li	a3,1
10000a1e:	45c1                	li	a1,16
10000a20:	00000097          	auipc	ra,0x0
10000a24:	dee080e7          	jalr	-530(ra) # 1000080e <mini_itoa.part.0>
10000a28:	004d0b93          	addi	s7,s10,4
10000a2c:	85aa                	mv	a1,a0
10000a2e:	0818                	addi	a4,sp,16
10000a30:	86e2                	mv	a3,s8
10000a32:	8666                	mv	a2,s9
10000a34:	bf5d                	j	100009ea <mini_vpprintf+0x146>
10000a36:	000d2783          	lw	a5,0(s10)
10000a3a:	004d0b93          	addi	s7,s10,4
10000a3e:	0818                	addi	a4,sp,16
10000a40:	00f107a3          	sb	a5,15(sp)
10000a44:	86e2                	mv	a3,s8
10000a46:	8666                	mv	a2,s9
10000a48:	4585                	li	a1,1
10000a4a:	00f10513          	addi	a0,sp,15
10000a4e:	bf79                	j	100009ec <mini_vpprintf+0x148>
10000a50:	0585                	addi	a1,a1,1
10000a52:	bfb1                	j	100009ae <mini_vpprintf+0x10a>

10000a54 <no3_v2_call>:
10000a54:	00002397          	auipc	t2,0x2
10000a58:	ef538393          	addi	t2,t2,-267 # 10002949 <log_en+0x1>
10000a5c:	0003c303          	lbu	t1,0(t2)
10000a60:	02031663          	bnez	t1,10000a8c <no3_v2_call+0x38>
10000a64:	400222b7          	lui	t0,0x40022
10000a68:	02828293          	addi	t0,t0,40 # 40022028 <__global_pointer$+0x2fee9828>
10000a6c:	4305                	li	t1,1
10000a6e:	00400eb7          	lui	t4,0x400
10000a72:	0062a023          	sw	t1,0(t0)
10000a76:	0002c303          	lbu	t1,0(t0)
10000a7a:	00137313          	andi	t1,t1,1
10000a7e:	00030863          	beqz	t1,10000a8e <no3_v2_call+0x3a>
10000a82:	1efd                	addi	t4,t4,-1 # 3fffff <Reset_Handler-0xfc00001>
10000a84:	fe0e99e3          	bnez	t4,10000a76 <no3_v2_call+0x22>
10000a88:	00638023          	sb	t1,0(t2)
10000a8c:	557d                	li	a0,-1
10000a8e:	8082                	ret

10000a90 <main>:
10000a90:	00002317          	auipc	t1,0x2
10000a94:	abe302e7          	jalr	t0,-1346(t1) # 1000254e <__riscv_save_0>
10000a98:	1141                	addi	sp,sp,-16
10000a9a:	10003437          	lui	s0,0x10003
10000a9e:	4505                	li	a0,1
10000aa0:	94a40423          	sb	a0,-1720(s0) # 10002948 <log_en>
10000aa4:	00000097          	auipc	ra,0x0
10000aa8:	c76080e7          	jalr	-906(ra) # 1000071a <ls_log_init>
10000aac:	94844783          	lbu	a5,-1720(s0)
10000ab0:	cb99                	beqz	a5,10000ac6 <main+0x36>
10000ab2:	100037b7          	lui	a5,0x10003
10000ab6:	9447a783          	lw	a5,-1724(a5) # 10002944 <log_output_fn>
10000aba:	100005b7          	lui	a1,0x10000
10000abe:	55458593          	addi	a1,a1,1364 # 10000554 <uart_log_init+0x50>
10000ac2:	4505                	li	a0,1
10000ac4:	9782                	jalr	a5
10000ac6:	02700513          	li	a0,39
10000aca:	fffff097          	auipc	ra,0xfffff
10000ace:	5e4080e7          	jalr	1508(ra) # 100000ae <io_cfg_output>
10000ad2:	02700513          	li	a0,39
10000ad6:	fffff097          	auipc	ra,0xfffff
10000ada:	632080e7          	jalr	1586(ra) # 10000108 <io_clr_pin>
10000ade:	4531                	li	a0,12
10000ae0:	fffff097          	auipc	ra,0xfffff
10000ae4:	5ce080e7          	jalr	1486(ra) # 100000ae <io_cfg_output>
10000ae8:	4531                	li	a0,12
10000aea:	fffff097          	auipc	ra,0xfffff
10000aee:	61e080e7          	jalr	1566(ra) # 10000108 <io_clr_pin>
10000af2:	4531                	li	a0,12
10000af4:	00000097          	auipc	ra,0x0
10000af8:	906080e7          	jalr	-1786(ra) # 100003fa <io_toggle_pin>
10000afc:	94844783          	lbu	a5,-1720(s0)
10000b00:	cb99                	beqz	a5,10000b16 <main+0x86>
10000b02:	100037b7          	lui	a5,0x10003
10000b06:	9447a783          	lw	a5,-1724(a5) # 10002944 <log_output_fn>
10000b0a:	100005b7          	lui	a1,0x10000
10000b0e:	56858593          	addi	a1,a1,1384 # 10000568 <uart_log_init+0x64>
10000b12:	4505                	li	a0,1
10000b14:	9782                	jalr	a5
10000b16:	07000513          	li	a0,112
10000b1a:	00000097          	auipc	ra,0x0
10000b1e:	850080e7          	jalr	-1968(ra) # 1000036a <per_func_disable_all>
10000b22:	4581                	li	a1,0
10000b24:	07000513          	li	a0,112
10000b28:	fffff097          	auipc	ra,0xfffff
10000b2c:	7ee080e7          	jalr	2030(ra) # 10000316 <per_func0_set>
10000b30:	07000513          	li	a0,112
10000b34:	fffff097          	auipc	ra,0xfffff
10000b38:	57a080e7          	jalr	1402(ra) # 100000ae <io_cfg_output>
10000b3c:	07000513          	li	a0,112
10000b40:	fffff097          	auipc	ra,0xfffff
10000b44:	5c8080e7          	jalr	1480(ra) # 10000108 <io_clr_pin>
10000b48:	400a87b7          	lui	a5,0x400a8
10000b4c:	c0078793          	addi	a5,a5,-1024 # 400a7c00 <__global_pointer$+0x2ff6f400>
10000b50:	6709                	lui	a4,0x2
10000b52:	4394                	lw	a3,0(a5)
10000b54:	c398                	sw	a4,0(a5)
10000b56:	4398                	lw	a4,0(a5)
10000b58:	94844783          	lbu	a5,-1720(s0)
10000b5c:	08e69863          	bne	a3,a4,10000bec <main+0x15c>
10000b60:	00078c63          	beqz	a5,10000b78 <main+0xe8>
10000b64:	100037b7          	lui	a5,0x10003
10000b68:	9447a783          	lw	a5,-1724(a5) # 10002944 <log_output_fn>
10000b6c:	100005b7          	lui	a1,0x10000
10000b70:	57f58593          	addi	a1,a1,1407 # 1000057f <uart_log_init+0x7b>
10000b74:	4505                	li	a0,1
10000b76:	9782                	jalr	a5
10000b78:	400a87b7          	lui	a5,0x400a8
10000b7c:	c1078793          	addi	a5,a5,-1008 # 400a7c10 <__global_pointer$+0x2ff6f410>
10000b80:	6709                	lui	a4,0x2
10000b82:	4394                	lw	a3,0(a5)
10000b84:	c398                	sw	a4,0(a5)
10000b86:	4398                	lw	a4,0(a5)
10000b88:	94844783          	lbu	a5,-1720(s0)
10000b8c:	06e69a63          	bne	a3,a4,10000c00 <main+0x170>
10000b90:	02078963          	beqz	a5,10000bc2 <main+0x132>
10000b94:	100037b7          	lui	a5,0x10003
10000b98:	9447a783          	lw	a5,-1724(a5) # 10002944 <log_output_fn>
10000b9c:	100005b7          	lui	a1,0x10000
10000ba0:	5da58593          	addi	a1,a1,1498 # 100005da <uart_log_init+0xd6>
10000ba4:	4505                	li	a0,1
10000ba6:	9782                	jalr	a5
10000ba8:	94844783          	lbu	a5,-1720(s0)
10000bac:	cb99                	beqz	a5,10000bc2 <main+0x132>
10000bae:	100037b7          	lui	a5,0x10003
10000bb2:	9447a783          	lw	a5,-1724(a5) # 10002944 <log_output_fn>
10000bb6:	100005b7          	lui	a1,0x10000
10000bba:	63558593          	addi	a1,a1,1589 # 10000635 <uart_log_init+0x131>
10000bbe:	4505                	li	a0,1
10000bc0:	9782                	jalr	a5
10000bc2:	000f47b7          	lui	a5,0xf4
10000bc6:	c602                	sw	zero,12(sp)
10000bc8:	23f78793          	addi	a5,a5,575 # f423f <Reset_Handler-0xff0bdc1>
10000bcc:	400a16b7          	lui	a3,0x400a1
10000bd0:	4732                	lw	a4,12(sp)
10000bd2:	04e7f163          	bgeu	a5,a4,10000c14 <main+0x184>
10000bd6:	94040423          	sb	zero,-1720(s0)
10000bda:	00000097          	auipc	ra,0x0
10000bde:	746080e7          	jalr	1862(ra) # 10001320 <cmd_uart_init>
10000be2:	00001097          	auipc	ra,0x1
10000be6:	816080e7          	jalr	-2026(ra) # 100013f8 <cmd_uart_poll>
10000bea:	bfe5                	j	10000be2 <main+0x152>
10000bec:	d7d1                	beqz	a5,10000b78 <main+0xe8>
10000bee:	100037b7          	lui	a5,0x10003
10000bf2:	100005b7          	lui	a1,0x10000
10000bf6:	9447a783          	lw	a5,-1724(a5) # 10002944 <log_output_fn>
10000bfa:	5b658593          	addi	a1,a1,1462 # 100005b6 <uart_log_init+0xb2>
10000bfe:	bf9d                	j	10000b74 <main+0xe4>
10000c00:	d3e9                	beqz	a5,10000bc2 <main+0x132>
10000c02:	100037b7          	lui	a5,0x10003
10000c06:	100005b7          	lui	a1,0x10000
10000c0a:	9447a783          	lw	a5,-1724(a5) # 10002944 <log_output_fn>
10000c0e:	61158593          	addi	a1,a1,1553 # 10000611 <uart_log_init+0x10d>
10000c12:	bf49                	j	10000ba4 <main+0x114>
10000c14:	5298                	lw	a4,32(a3)
10000c16:	04077713          	andi	a4,a4,64
10000c1a:	ff55                	bnez	a4,10000bd6 <main+0x146>
10000c1c:	4732                	lw	a4,12(sp)
10000c1e:	0705                	addi	a4,a4,1 # 2001 <Reset_Handler-0xfffdfff>
10000c20:	c63a                	sw	a4,12(sp)
10000c22:	b77d                	j	10000bd0 <main+0x140>

10000c24 <v2_call_sm_busy>:
10000c24:	00002317          	auipc	t1,0x2
10000c28:	92a302e7          	jalr	t0,-1750(t1) # 1000254e <__riscv_save_0>
10000c2c:	1141                	addi	sp,sp,-16
10000c2e:	c62a                	sw	a0,12(sp)
10000c30:	c42e                	sw	a1,8(sp)
10000c32:	00001097          	auipc	ra,0x1
10000c36:	670080e7          	jalr	1648(ra) # 100022a2 <crypto_busy_enter>
10000c3a:	45a2                	lw	a1,8(sp)
10000c3c:	4532                	lw	a0,12(sp)
10000c3e:	00000097          	auipc	ra,0x0
10000c42:	e16080e7          	jalr	-490(ra) # 10000a54 <no3_v2_call>
10000c46:	c42a                	sw	a0,8(sp)
10000c48:	00001097          	auipc	ra,0x1
10000c4c:	67a080e7          	jalr	1658(ra) # 100022c2 <crypto_busy_exit>
10000c50:	4522                	lw	a0,8(sp)
10000c52:	0141                	addi	sp,sp,16
10000c54:	00002317          	auipc	t1,0x2
10000c58:	91e30067          	jr	-1762(t1) # 10002572 <__riscv_restore_0>

10000c5c <Invoke_Set_password>:
10000c5c:	00002317          	auipc	t1,0x2
10000c60:	8f2302e7          	jalr	t0,-1806(t1) # 1000254e <__riscv_save_0>
10000c64:	7179                	addi	sp,sp,-48
10000c66:	842a                	mv	s0,a0
10000c68:	02400613          	li	a2,36
10000c6c:	4581                	li	a1,0
10000c6e:	0068                	addi	a0,sp,12
10000c70:	00002097          	auipc	ra,0x2
10000c74:	968080e7          	jalr	-1688(ra) # 100025d8 <memset>
10000c78:	002c                	addi	a1,sp,8
10000c7a:	4501                	li	a0,0
10000c7c:	c422                	sw	s0,8(sp)
10000c7e:	00000097          	auipc	ra,0x0
10000c82:	dd6080e7          	jalr	-554(ra) # 10000a54 <no3_v2_call>
10000c86:	6145                	addi	sp,sp,48
10000c88:	00002317          	auipc	t1,0x2
10000c8c:	8ea30067          	jr	-1814(t1) # 10002572 <__riscv_restore_0>

10000c90 <Invoke_Check_password>:
10000c90:	00002317          	auipc	t1,0x2
10000c94:	8be302e7          	jalr	t0,-1858(t1) # 1000254e <__riscv_save_0>
10000c98:	7179                	addi	sp,sp,-48
10000c9a:	842a                	mv	s0,a0
10000c9c:	02400613          	li	a2,36
10000ca0:	4581                	li	a1,0
10000ca2:	0068                	addi	a0,sp,12
10000ca4:	00002097          	auipc	ra,0x2
10000ca8:	934080e7          	jalr	-1740(ra) # 100025d8 <memset>
10000cac:	002c                	addi	a1,sp,8
10000cae:	4505                	li	a0,1
10000cb0:	c422                	sw	s0,8(sp)
10000cb2:	00000097          	auipc	ra,0x0
10000cb6:	da2080e7          	jalr	-606(ra) # 10000a54 <no3_v2_call>
10000cba:	6145                	addi	sp,sp,48
10000cbc:	00002317          	auipc	t1,0x2
10000cc0:	8b630067          	jr	-1866(t1) # 10002572 <__riscv_restore_0>

10000cc4 <Invoke_GenerateKey>:
10000cc4:	00002317          	auipc	t1,0x2
10000cc8:	88a302e7          	jalr	t0,-1910(t1) # 1000254e <__riscv_save_0>
10000ccc:	7179                	addi	sp,sp,-48
10000cce:	842a                	mv	s0,a0
10000cd0:	02400613          	li	a2,36
10000cd4:	4581                	li	a1,0
10000cd6:	0068                	addi	a0,sp,12
10000cd8:	00002097          	auipc	ra,0x2
10000cdc:	900080e7          	jalr	-1792(ra) # 100025d8 <memset>
10000ce0:	002c                	addi	a1,sp,8
10000ce2:	4509                	li	a0,2
10000ce4:	c422                	sw	s0,8(sp)
10000ce6:	00000097          	auipc	ra,0x0
10000cea:	d6e080e7          	jalr	-658(ra) # 10000a54 <no3_v2_call>
10000cee:	6145                	addi	sp,sp,48
10000cf0:	00002317          	auipc	t1,0x2
10000cf4:	88230067          	jr	-1918(t1) # 10002572 <__riscv_restore_0>

10000cf8 <Invoke_StoreKey>:
10000cf8:	00002317          	auipc	t1,0x2
10000cfc:	856302e7          	jalr	t0,-1962(t1) # 1000254e <__riscv_save_0>
10000d00:	7179                	addi	sp,sp,-48
10000d02:	842e                	mv	s0,a1
10000d04:	84aa                	mv	s1,a0
10000d06:	02000613          	li	a2,32
10000d0a:	4581                	li	a1,0
10000d0c:	0808                	addi	a0,sp,16
10000d0e:	00002097          	auipc	ra,0x2
10000d12:	8ca080e7          	jalr	-1846(ra) # 100025d8 <memset>
10000d16:	002c                	addi	a1,sp,8
10000d18:	450d                	li	a0,3
10000d1a:	c426                	sw	s1,8(sp)
10000d1c:	c622                	sw	s0,12(sp)
10000d1e:	00000097          	auipc	ra,0x0
10000d22:	d36080e7          	jalr	-714(ra) # 10000a54 <no3_v2_call>
10000d26:	6145                	addi	sp,sp,48
10000d28:	00002317          	auipc	t1,0x2
10000d2c:	84a30067          	jr	-1974(t1) # 10002572 <__riscv_restore_0>

10000d30 <Invoke_Load_sram_otp>:
10000d30:	00002317          	auipc	t1,0x2
10000d34:	81e302e7          	jalr	t0,-2018(t1) # 1000254e <__riscv_save_0>
10000d38:	7179                	addi	sp,sp,-48
10000d3a:	842e                	mv	s0,a1
10000d3c:	84aa                	mv	s1,a0
10000d3e:	02000613          	li	a2,32
10000d42:	4581                	li	a1,0
10000d44:	0808                	addi	a0,sp,16
10000d46:	00002097          	auipc	ra,0x2
10000d4a:	892080e7          	jalr	-1902(ra) # 100025d8 <memset>
10000d4e:	002c                	addi	a1,sp,8
10000d50:	4511                	li	a0,4
10000d52:	c426                	sw	s1,8(sp)
10000d54:	c622                	sw	s0,12(sp)
10000d56:	00000097          	auipc	ra,0x0
10000d5a:	cfe080e7          	jalr	-770(ra) # 10000a54 <no3_v2_call>
10000d5e:	6145                	addi	sp,sp,48
10000d60:	00002317          	auipc	t1,0x2
10000d64:	81230067          	jr	-2030(t1) # 10002572 <__riscv_restore_0>

10000d68 <Invoke_DestroyKey>:
10000d68:	00001317          	auipc	t1,0x1
10000d6c:	7e6302e7          	jalr	t0,2022(t1) # 1000254e <__riscv_save_0>
10000d70:	7179                	addi	sp,sp,-48
10000d72:	842e                	mv	s0,a1
10000d74:	84aa                	mv	s1,a0
10000d76:	02000613          	li	a2,32
10000d7a:	4581                	li	a1,0
10000d7c:	0808                	addi	a0,sp,16
10000d7e:	00002097          	auipc	ra,0x2
10000d82:	85a080e7          	jalr	-1958(ra) # 100025d8 <memset>
10000d86:	002c                	addi	a1,sp,8
10000d88:	4515                	li	a0,5
10000d8a:	c426                	sw	s1,8(sp)
10000d8c:	c622                	sw	s0,12(sp)
10000d8e:	00000097          	auipc	ra,0x0
10000d92:	cc6080e7          	jalr	-826(ra) # 10000a54 <no3_v2_call>
10000d96:	6145                	addi	sp,sp,48
10000d98:	00001317          	auipc	t1,0x1
10000d9c:	7da30067          	jr	2010(t1) # 10002572 <__riscv_restore_0>

10000da0 <Invoke_GetPubKey>:
10000da0:	00001317          	auipc	t1,0x1
10000da4:	7ae302e7          	jalr	t0,1966(t1) # 1000254e <__riscv_save_0>
10000da8:	7179                	addi	sp,sp,-48
10000daa:	842e                	mv	s0,a1
10000dac:	84aa                	mv	s1,a0
10000dae:	4671                	li	a2,28
10000db0:	4581                	li	a1,0
10000db2:	0848                	addi	a0,sp,20
10000db4:	00002097          	auipc	ra,0x2
10000db8:	824080e7          	jalr	-2012(ra) # 100025d8 <memset>
10000dbc:	04000793          	li	a5,64
10000dc0:	002c                	addi	a1,sp,8
10000dc2:	4519                	li	a0,6
10000dc4:	c426                	sw	s1,8(sp)
10000dc6:	c622                	sw	s0,12(sp)
10000dc8:	c83e                	sw	a5,16(sp)
10000dca:	00000097          	auipc	ra,0x0
10000dce:	c8a080e7          	jalr	-886(ra) # 10000a54 <no3_v2_call>
10000dd2:	6145                	addi	sp,sp,48
10000dd4:	00001317          	auipc	t1,0x1
10000dd8:	79e30067          	jr	1950(t1) # 10002572 <__riscv_restore_0>

10000ddc <Invoke_ExportKey>:
10000ddc:	00001317          	auipc	t1,0x1
10000de0:	772302e7          	jalr	t0,1906(t1) # 1000254e <__riscv_save_0>
10000de4:	411c                	lw	a5,0(a0)
10000de6:	7179                	addi	sp,sp,-48
10000de8:	002c                	addi	a1,sp,8
10000dea:	c43e                	sw	a5,8(sp)
10000dec:	415c                	lw	a5,4(a0)
10000dee:	ce02                	sw	zero,28(sp)
10000df0:	d002                	sw	zero,32(sp)
10000df2:	c63e                	sw	a5,12(sp)
10000df4:	455c                	lw	a5,12(a0)
10000df6:	d202                	sw	zero,36(sp)
10000df8:	d402                	sw	zero,40(sp)
10000dfa:	c83e                	sw	a5,16(sp)
10000dfc:	451c                	lw	a5,8(a0)
10000dfe:	d602                	sw	zero,44(sp)
10000e00:	ca3e                	sw	a5,20(sp)
10000e02:	491c                	lw	a5,16(a0)
10000e04:	4521                	li	a0,8
10000e06:	cc3e                	sw	a5,24(sp)
10000e08:	00000097          	auipc	ra,0x0
10000e0c:	c4c080e7          	jalr	-948(ra) # 10000a54 <no3_v2_call>
10000e10:	6145                	addi	sp,sp,48
10000e12:	00001317          	auipc	t1,0x1
10000e16:	76030067          	jr	1888(t1) # 10002572 <__riscv_restore_0>

10000e1a <Invoke_ImportKey>:
10000e1a:	00001317          	auipc	t1,0x1
10000e1e:	734302e7          	jalr	t0,1844(t1) # 1000254e <__riscv_save_0>
10000e22:	411c                	lw	a5,0(a0)
10000e24:	7179                	addi	sp,sp,-48
10000e26:	002c                	addi	a1,sp,8
10000e28:	c43e                	sw	a5,8(sp)
10000e2a:	415c                	lw	a5,4(a0)
10000e2c:	d002                	sw	zero,32(sp)
10000e2e:	d202                	sw	zero,36(sp)
10000e30:	c63e                	sw	a5,12(sp)
10000e32:	451c                	lw	a5,8(a0)
10000e34:	d402                	sw	zero,40(sp)
10000e36:	d602                	sw	zero,44(sp)
10000e38:	c83e                	sw	a5,16(sp)
10000e3a:	491c                	lw	a5,16(a0)
10000e3c:	ca3e                	sw	a5,20(sp)
10000e3e:	455c                	lw	a5,12(a0)
10000e40:	cc3e                	sw	a5,24(sp)
10000e42:	495c                	lw	a5,20(a0)
10000e44:	4525                	li	a0,9
10000e46:	ce3e                	sw	a5,28(sp)
10000e48:	00000097          	auipc	ra,0x0
10000e4c:	c0c080e7          	jalr	-1012(ra) # 10000a54 <no3_v2_call>
10000e50:	6145                	addi	sp,sp,48
10000e52:	00001317          	auipc	t1,0x1
10000e56:	72030067          	jr	1824(t1) # 10002572 <__riscv_restore_0>

10000e5a <Invoke_SM2_encrypt>:
10000e5a:	00001317          	auipc	t1,0x1
10000e5e:	6f4302e7          	jalr	t0,1780(t1) # 1000254e <__riscv_save_0>
10000e62:	7179                	addi	sp,sp,-48
10000e64:	c42a                	sw	a0,8(sp)
10000e66:	c62e                	sw	a1,12(sp)
10000e68:	ce3e                	sw	a5,28(sp)
10000e6a:	002c                	addi	a1,sp,8
10000e6c:	04000793          	li	a5,64
10000e70:	4529                	li	a0,10
10000e72:	c832                	sw	a2,16(sp)
10000e74:	ca36                	sw	a3,20(sp)
10000e76:	cc3a                	sw	a4,24(sp)
10000e78:	d03e                	sw	a5,32(sp)
10000e7a:	d202                	sw	zero,36(sp)
10000e7c:	d402                	sw	zero,40(sp)
10000e7e:	d602                	sw	zero,44(sp)
10000e80:	00000097          	auipc	ra,0x0
10000e84:	da4080e7          	jalr	-604(ra) # 10000c24 <v2_call_sm_busy>
10000e88:	6145                	addi	sp,sp,48
10000e8a:	00001317          	auipc	t1,0x1
10000e8e:	6e830067          	jr	1768(t1) # 10002572 <__riscv_restore_0>

10000e92 <Invoke_SM2_sign>:
10000e92:	00001317          	auipc	t1,0x1
10000e96:	6bc302e7          	jalr	t0,1724(t1) # 1000254e <__riscv_save_0>
10000e9a:	7179                	addi	sp,sp,-48
10000e9c:	02000713          	li	a4,32
10000ea0:	c42a                	sw	a0,8(sp)
10000ea2:	c62e                	sw	a1,12(sp)
10000ea4:	ca3a                	sw	a4,20(sp)
10000ea6:	002c                	addi	a1,sp,8
10000ea8:	04000713          	li	a4,64
10000eac:	4531                	li	a0,12
10000eae:	c832                	sw	a2,16(sp)
10000eb0:	cc3a                	sw	a4,24(sp)
10000eb2:	ce36                	sw	a3,28(sp)
10000eb4:	d002                	sw	zero,32(sp)
10000eb6:	d202                	sw	zero,36(sp)
10000eb8:	d402                	sw	zero,40(sp)
10000eba:	d602                	sw	zero,44(sp)
10000ebc:	00000097          	auipc	ra,0x0
10000ec0:	d68080e7          	jalr	-664(ra) # 10000c24 <v2_call_sm_busy>
10000ec4:	6145                	addi	sp,sp,48
10000ec6:	00001317          	auipc	t1,0x1
10000eca:	6ac30067          	jr	1708(t1) # 10002572 <__riscv_restore_0>

10000ece <Invoke_SM2_verify>:
10000ece:	00001317          	auipc	t1,0x1
10000ed2:	680302e7          	jalr	t0,1664(t1) # 1000254e <__riscv_save_0>
10000ed6:	7179                	addi	sp,sp,-48
10000ed8:	04000713          	li	a4,64
10000edc:	c42a                	sw	a0,8(sp)
10000ede:	c62e                	sw	a1,12(sp)
10000ee0:	cc3a                	sw	a4,24(sp)
10000ee2:	002c                	addi	a1,sp,8
10000ee4:	02000713          	li	a4,32
10000ee8:	4535                	li	a0,13
10000eea:	c832                	sw	a2,16(sp)
10000eec:	ca36                	sw	a3,20(sp)
10000eee:	ce3a                	sw	a4,28(sp)
10000ef0:	d002                	sw	zero,32(sp)
10000ef2:	d202                	sw	zero,36(sp)
10000ef4:	d402                	sw	zero,40(sp)
10000ef6:	d602                	sw	zero,44(sp)
10000ef8:	00000097          	auipc	ra,0x0
10000efc:	d2c080e7          	jalr	-724(ra) # 10000c24 <v2_call_sm_busy>
10000f00:	6145                	addi	sp,sp,48
10000f02:	00001317          	auipc	t1,0x1
10000f06:	67030067          	jr	1648(t1) # 10002572 <__riscv_restore_0>

10000f0a <Invoke_SM3_cal>:
10000f0a:	00001317          	auipc	t1,0x1
10000f0e:	644302e7          	jalr	t0,1604(t1) # 1000254e <__riscv_save_0>
10000f12:	7179                	addi	sp,sp,-48
10000f14:	8432                	mv	s0,a2
10000f16:	4661                	li	a2,24
10000f18:	892a                	mv	s2,a0
10000f1a:	84ae                	mv	s1,a1
10000f1c:	00c10533          	add	a0,sp,a2
10000f20:	4581                	li	a1,0
10000f22:	00001097          	auipc	ra,0x1
10000f26:	6b6080e7          	jalr	1718(ra) # 100025d8 <memset>
10000f2a:	02000713          	li	a4,32
10000f2e:	002c                	addi	a1,sp,8
10000f30:	4539                	li	a0,14
10000f32:	c44a                	sw	s2,8(sp)
10000f34:	c626                	sw	s1,12(sp)
10000f36:	c822                	sw	s0,16(sp)
10000f38:	ca3a                	sw	a4,20(sp)
10000f3a:	00000097          	auipc	ra,0x0
10000f3e:	cea080e7          	jalr	-790(ra) # 10000c24 <v2_call_sm_busy>
10000f42:	6145                	addi	sp,sp,48
10000f44:	00001317          	auipc	t1,0x1
10000f48:	62e30067          	jr	1582(t1) # 10002572 <__riscv_restore_0>

10000f4c <Invoke_SM4_enc_dec_process>:
10000f4c:	00001317          	auipc	t1,0x1
10000f50:	602302e7          	jalr	t0,1538(t1) # 1000254e <__riscv_save_0>
10000f54:	7179                	addi	sp,sp,-48
10000f56:	ca36                	sw	a3,20(sp)
10000f58:	00d036b3          	snez	a3,a3
10000f5c:	c42a                	sw	a0,8(sp)
10000f5e:	c62e                	sw	a1,12(sp)
10000f60:	0692                	slli	a3,a3,0x4
10000f62:	002c                	addi	a1,sp,8
10000f64:	453d                	li	a0,15
10000f66:	c832                	sw	a2,16(sp)
10000f68:	cc3a                	sw	a4,24(sp)
10000f6a:	ce3e                	sw	a5,28(sp)
10000f6c:	d042                	sw	a6,32(sp)
10000f6e:	d236                	sw	a3,36(sp)
10000f70:	d442                	sw	a6,40(sp)
10000f72:	d602                	sw	zero,44(sp)
10000f74:	00000097          	auipc	ra,0x0
10000f78:	cb0080e7          	jalr	-848(ra) # 10000c24 <v2_call_sm_busy>
10000f7c:	6145                	addi	sp,sp,48
10000f7e:	00001317          	auipc	t1,0x1
10000f82:	5f430067          	jr	1524(t1) # 10002572 <__riscv_restore_0>

10000f86 <Invoke_Security_TRNG_SelfTest>:
10000f86:	00001317          	auipc	t1,0x1
10000f8a:	5c8302e7          	jalr	t0,1480(t1) # 1000254e <__riscv_save_0>
10000f8e:	7179                	addi	sp,sp,-48
10000f90:	02800613          	li	a2,40
10000f94:	4581                	li	a1,0
10000f96:	0028                	addi	a0,sp,8
10000f98:	00001097          	auipc	ra,0x1
10000f9c:	640080e7          	jalr	1600(ra) # 100025d8 <memset>
10000fa0:	002c                	addi	a1,sp,8
10000fa2:	4541                	li	a0,16
10000fa4:	00000097          	auipc	ra,0x0
10000fa8:	ab0080e7          	jalr	-1360(ra) # 10000a54 <no3_v2_call>
10000fac:	6145                	addi	sp,sp,48
10000fae:	00001317          	auipc	t1,0x1
10000fb2:	5c430067          	jr	1476(t1) # 10002572 <__riscv_restore_0>

10000fb6 <Invoke_HAL_OTP_Read>:
10000fb6:	00001317          	auipc	t1,0x1
10000fba:	598302e7          	jalr	t0,1432(t1) # 1000254e <__riscv_save_0>
10000fbe:	7179                	addi	sp,sp,-48
10000fc0:	8432                	mv	s0,a2
10000fc2:	892a                	mv	s2,a0
10000fc4:	84ae                	mv	s1,a1
10000fc6:	4671                	li	a2,28
10000fc8:	4581                	li	a1,0
10000fca:	0848                	addi	a0,sp,20
10000fcc:	00001097          	auipc	ra,0x1
10000fd0:	60c080e7          	jalr	1548(ra) # 100025d8 <memset>
10000fd4:	002c                	addi	a1,sp,8
10000fd6:	4545                	li	a0,17
10000fd8:	c44a                	sw	s2,8(sp)
10000fda:	c626                	sw	s1,12(sp)
10000fdc:	c822                	sw	s0,16(sp)
10000fde:	00000097          	auipc	ra,0x0
10000fe2:	a76080e7          	jalr	-1418(ra) # 10000a54 <no3_v2_call>
10000fe6:	6145                	addi	sp,sp,48
10000fe8:	00001317          	auipc	t1,0x1
10000fec:	58a30067          	jr	1418(t1) # 10002572 <__riscv_restore_0>

10000ff0 <Invoke_SM4_KAT>:
10000ff0:	00001317          	auipc	t1,0x1
10000ff4:	55e302e7          	jalr	t0,1374(t1) # 1000254e <__riscv_save_0>
10000ff8:	7179                	addi	sp,sp,-48
10000ffa:	8432                	mv	s0,a2
10000ffc:	892a                	mv	s2,a0
10000ffe:	84ae                	mv	s1,a1
10001000:	4671                	li	a2,28
10001002:	4581                	li	a1,0
10001004:	0848                	addi	a0,sp,20
10001006:	00001097          	auipc	ra,0x1
1000100a:	5d2080e7          	jalr	1490(ra) # 100025d8 <memset>
1000100e:	002c                	addi	a1,sp,8
10001010:	4549                	li	a0,18
10001012:	c44a                	sw	s2,8(sp)
10001014:	c626                	sw	s1,12(sp)
10001016:	c822                	sw	s0,16(sp)
10001018:	00000097          	auipc	ra,0x0
1000101c:	c0c080e7          	jalr	-1012(ra) # 10000c24 <v2_call_sm_busy>
10001020:	6145                	addi	sp,sp,48
10001022:	00001317          	auipc	t1,0x1
10001026:	55030067          	jr	1360(t1) # 10002572 <__riscv_restore_0>

1000102a <Invoke_LoadPublicKeySized>:
1000102a:	00001317          	auipc	t1,0x1
1000102e:	524302e7          	jalr	t0,1316(t1) # 1000254e <__riscv_save_0>
10001032:	7179                	addi	sp,sp,-48
10001034:	842e                	mv	s0,a1
10001036:	84aa                	mv	s1,a0
10001038:	02000613          	li	a2,32
1000103c:	4581                	li	a1,0
1000103e:	0808                	addi	a0,sp,16
10001040:	00001097          	auipc	ra,0x1
10001044:	598080e7          	jalr	1432(ra) # 100025d8 <memset>
10001048:	002c                	addi	a1,sp,8
1000104a:	451d                	li	a0,7
1000104c:	c426                	sw	s1,8(sp)
1000104e:	c622                	sw	s0,12(sp)
10001050:	00000097          	auipc	ra,0x0
10001054:	a04080e7          	jalr	-1532(ra) # 10000a54 <no3_v2_call>
10001058:	6145                	addi	sp,sp,48
1000105a:	00001317          	auipc	t1,0x1
1000105e:	51830067          	jr	1304(t1) # 10002572 <__riscv_restore_0>

10001062 <Invoke_SM2_decryptForward>:
10001062:	00001317          	auipc	t1,0x1
10001066:	4ec302e7          	jalr	t0,1260(t1) # 1000254e <__riscv_save_0>
1000106a:	7179                	addi	sp,sp,-48
1000106c:	c42a                	sw	a0,8(sp)
1000106e:	c62e                	sw	a1,12(sp)
10001070:	452d                	li	a0,11
10001072:	002c                	addi	a1,sp,8
10001074:	c832                	sw	a2,16(sp)
10001076:	ca36                	sw	a3,20(sp)
10001078:	cc3a                	sw	a4,24(sp)
1000107a:	ce3e                	sw	a5,28(sp)
1000107c:	d042                	sw	a6,32(sp)
1000107e:	d246                	sw	a7,36(sp)
10001080:	d402                	sw	zero,40(sp)
10001082:	d602                	sw	zero,44(sp)
10001084:	00000097          	auipc	ra,0x0
10001088:	ba0080e7          	jalr	-1120(ra) # 10000c24 <v2_call_sm_busy>
1000108c:	6145                	addi	sp,sp,48
1000108e:	00001317          	auipc	t1,0x1
10001092:	4e430067          	jr	1252(t1) # 10002572 <__riscv_restore_0>

10001096 <Invoke_SM4_forward>:
10001096:	00001317          	auipc	t1,0x1
1000109a:	4b8302e7          	jalr	t0,1208(t1) # 1000254e <__riscv_save_0>
1000109e:	7179                	addi	sp,sp,-48
100010a0:	ce3e                	sw	a5,28(sp)
100010a2:	4786                	lw	a5,64(sp)
100010a4:	c42a                	sw	a0,8(sp)
100010a6:	c62e                	sw	a1,12(sp)
100010a8:	d43e                	sw	a5,40(sp)
100010aa:	4796                	lw	a5,68(sp)
100010ac:	002c                	addi	a1,sp,8
100010ae:	453d                	li	a0,15
100010b0:	c832                	sw	a2,16(sp)
100010b2:	ca36                	sw	a3,20(sp)
100010b4:	cc3a                	sw	a4,24(sp)
100010b6:	d042                	sw	a6,32(sp)
100010b8:	d246                	sw	a7,36(sp)
100010ba:	d63e                	sw	a5,44(sp)
100010bc:	00000097          	auipc	ra,0x0
100010c0:	b68080e7          	jalr	-1176(ra) # 10000c24 <v2_call_sm_busy>
100010c4:	6145                	addi	sp,sp,48
100010c6:	00001317          	auipc	t1,0x1
100010ca:	4ac30067          	jr	1196(t1) # 10002572 <__riscv_restore_0>

100010ce <uart_tx_byte>:
100010ce:	400a1737          	lui	a4,0x400a1
100010d2:	531c                	lw	a5,32(a4)
100010d4:	2007f793          	andi	a5,a5,512
100010d8:	dfed                	beqz	a5,100010d2 <uart_tx_byte+0x4>
100010da:	c348                	sw	a0,4(a4)
100010dc:	8082                	ret

100010de <clear_bulk_password>:
100010de:	100437b7          	lui	a5,0x10043
100010e2:	d947c703          	lbu	a4,-620(a5) # 10042d94 <s_cmd>
100010e6:	04000793          	li	a5,64
100010ea:	02f71c63          	bne	a4,a5,10001122 <clear_bulk_password+0x44>
100010ee:	100037b7          	lui	a5,0x10003
100010f2:	9507a783          	lw	a5,-1712(a5) # 10002950 <s_bulk_len>
100010f6:	4711                	li	a4,4
100010f8:	02f77563          	bgeu	a4,a5,10001122 <clear_bulk_password+0x44>
100010fc:	10023737          	lui	a4,0x10023
10001100:	95870713          	addi	a4,a4,-1704 # 10022958 <s_bulk_in>
10001104:	00170683          	lb	a3,1(a4)
10001108:	0006dd63          	bgez	a3,10001122 <clear_bulk_password+0x44>
1000110c:	00374683          	lbu	a3,3(a4)
10001110:	17f1                	addi	a5,a5,-4
10001112:	0711                	addi	a4,a4,4
10001114:	00f6b633          	sltu	a2,a3,a5
10001118:	42c6978b          	th.mvnez	a5,a3,a2
1000111c:	4681                	li	a3,0
1000111e:	00d79363          	bne	a5,a3,10001124 <clear_bulk_password+0x46>
10001122:	8082                	ret
10001124:	00d7500b          	th.srb	zero,a4,a3,0
10001128:	0685                	addi	a3,a3,1 # 400a1001 <__global_pointer$+0x2ff68801>
1000112a:	bfd5                	j	1000111e <clear_bulk_password+0x40>

1000112c <check_bulk_timeout>:
1000112c:	100037b7          	lui	a5,0x10003
10001130:	94c7d783          	lhu	a5,-1716(a5) # 1000294c <s_bulk_last_tick>
10001134:	47700713          	li	a4,1143
10001138:	40f507b3          	sub	a5,a0,a5
1000113c:	3c07b78b          	th.extu	a5,a5,15,0
10001140:	00f76f63          	bltu	a4,a5,1000115e <check_bulk_timeout+0x32>
10001144:	100037b7          	lui	a5,0x10003
10001148:	94e7d783          	lhu	a5,-1714(a5) # 1000294e <s_bulk_start_tick>
1000114c:	8d1d                	sub	a0,a0,a5
1000114e:	100037b7          	lui	a5,0x10003
10001152:	94a7d783          	lhu	a5,-1718(a5) # 1000294a <s_bulk_timeout_tick>
10001156:	3c05350b          	th.extu	a0,a0,15,0
1000115a:	02f56f63          	bltu	a0,a5,10001198 <check_bulk_timeout+0x6c>
1000115e:	00001317          	auipc	t1,0x1
10001162:	3f0302e7          	jalr	t0,1008(t1) # 1000254e <__riscv_save_0>
10001166:	10043437          	lui	s0,0x10043
1000116a:	d9544703          	lbu	a4,-619(s0) # 10042d95 <s_state>
1000116e:	47a5                	li	a5,9
10001170:	00f71663          	bne	a4,a5,1000117c <check_bulk_timeout+0x50>
10001174:	00000097          	auipc	ra,0x0
10001178:	f6a080e7          	jalr	-150(ra) # 100010de <clear_bulk_password>
1000117c:	100037b7          	lui	a5,0x10003
10001180:	9407aa23          	sw	zero,-1708(a5) # 10002954 <s_bulk_need>
10001184:	100037b7          	lui	a5,0x10003
10001188:	9407a823          	sw	zero,-1712(a5) # 10002950 <s_bulk_len>
1000118c:	d8040aa3          	sb	zero,-619(s0)
10001190:	00001317          	auipc	t1,0x1
10001194:	3e230067          	jr	994(t1) # 10002572 <__riscv_restore_0>
10001198:	8082                	ret

1000119a <handle_bulk_frame>:
1000119a:	00001317          	auipc	t1,0x1
1000119e:	39a302e7          	jalr	t0,922(t1) # 10002534 <__riscv_save_4>
100011a2:	10043437          	lui	s0,0x10043
100011a6:	d9444703          	lbu	a4,-620(s0) # 10042d94 <s_cmd>
100011aa:	1141                	addi	sp,sp,-16
100011ac:	100037b7          	lui	a5,0x10003
100011b0:	9547a583          	lw	a1,-1708(a5) # 10002954 <s_bulk_need>
100011b4:	10003937          	lui	s2,0x10003
100011b8:	10023537          	lui	a0,0x10023
100011bc:	c602                	sw	zero,12(sp)
100011be:	04000793          	li	a5,64
100011c2:	0074                	addi	a3,sp,12
100011c4:	95890613          	addi	a2,s2,-1704 # 10002958 <s_bulk_out>
100011c8:	95850513          	addi	a0,a0,-1704 # 10022958 <s_bulk_in>
100011cc:	08f71963          	bne	a4,a5,1000125e <handle_bulk_frame+0xc4>
100011d0:	00001097          	auipc	ra,0x1
100011d4:	112080e7          	jalr	274(ra) # 100022e2 <cmd_bulk_dispatch>
100011d8:	84aa                	mv	s1,a0
100011da:	00000097          	auipc	ra,0x0
100011de:	f04080e7          	jalr	-252(ra) # 100010de <clear_bulk_password>
100011e2:	d9444983          	lbu	s3,-620(s0)
100011e6:	05a00513          	li	a0,90
100011ea:	4432                	lw	s0,12(sp)
100011ec:	00000097          	auipc	ra,0x0
100011f0:	ee2080e7          	jalr	-286(ra) # 100010ce <uart_tx_byte>
100011f4:	854e                	mv	a0,s3
100011f6:	00000097          	auipc	ra,0x0
100011fa:	ed8080e7          	jalr	-296(ra) # 100010ce <uart_tx_byte>
100011fe:	0ff4f513          	zext.b	a0,s1
10001202:	00000097          	auipc	ra,0x0
10001206:	ecc080e7          	jalr	-308(ra) # 100010ce <uart_tx_byte>
1000120a:	01845513          	srli	a0,s0,0x18
1000120e:	00000097          	auipc	ra,0x0
10001212:	ec0080e7          	jalr	-320(ra) # 100010ce <uart_tx_byte>
10001216:	5d04350b          	th.extu	a0,s0,23,16
1000121a:	00000097          	auipc	ra,0x0
1000121e:	eb4080e7          	jalr	-332(ra) # 100010ce <uart_tx_byte>
10001222:	3c84350b          	th.extu	a0,s0,15,8
10001226:	00000097          	auipc	ra,0x0
1000122a:	ea8080e7          	jalr	-344(ra) # 100010ce <uart_tx_byte>
1000122e:	0ff47513          	zext.b	a0,s0
10001232:	00000097          	auipc	ra,0x0
10001236:	e9c080e7          	jalr	-356(ra) # 100010ce <uart_tx_byte>
1000123a:	cc09                	beqz	s0,10001254 <handle_bulk_frame+0xba>
1000123c:	4481                	li	s1,0
1000123e:	95890913          	addi	s2,s2,-1704
10001242:	8099450b          	th.lrbu	a0,s2,s1,0
10001246:	0485                	addi	s1,s1,1
10001248:	00000097          	auipc	ra,0x0
1000124c:	e86080e7          	jalr	-378(ra) # 100010ce <uart_tx_byte>
10001250:	fe8499e3          	bne	s1,s0,10001242 <handle_bulk_frame+0xa8>
10001254:	0141                	addi	sp,sp,16
10001256:	00001317          	auipc	t1,0x1
1000125a:	31230067          	jr	786(t1) # 10002568 <__riscv_restore_4>
1000125e:	00001097          	auipc	ra,0x1
10001262:	0b4080e7          	jalr	180(ra) # 10002312 <cmd_sm3_bulk_dispatch>
10001266:	bf8d                	j	100011d8 <handle_bulk_frame+0x3e>

10001268 <handle_frame>:
10001268:	00001317          	auipc	t1,0x1
1000126c:	2cc302e7          	jalr	t0,716(t1) # 10002534 <__riscv_save_4>
10001270:	10043a37          	lui	s4,0x10043
10001274:	100434b7          	lui	s1,0x10043
10001278:	d90a5603          	lhu	a2,-624(s4) # 10042d90 <s_len>
1000127c:	d944c503          	lbu	a0,-620(s1) # 10042d94 <s_cmd>
10001280:	1141                	addi	sp,sp,-16
10001282:	10043437          	lui	s0,0x10043
10001286:	10043937          	lui	s2,0x10043
1000128a:	00e10713          	addi	a4,sp,14
1000128e:	b8c40593          	addi	a1,s0,-1140 # 10042b8c <s_buf>
10001292:	98c90693          	addi	a3,s2,-1652 # 1004298c <s_out>
10001296:	00011723          	sh	zero,14(sp)
1000129a:	00001097          	auipc	ra,0x1
1000129e:	0b8080e7          	jalr	184(ra) # 10002352 <cmd_dispatch>
100012a2:	d90a5703          	lhu	a4,-624(s4)
100012a6:	89aa                	mv	s3,a0
100012a8:	4781                	li	a5,0
100012aa:	b8c40413          	addi	s0,s0,-1140
100012ae:	06e7e563          	bltu	a5,a4,10001318 <handle_frame+0xb0>
100012b2:	d944c403          	lbu	s0,-620(s1)
100012b6:	05a00513          	li	a0,90
100012ba:	00e15483          	lhu	s1,14(sp)
100012be:	00000097          	auipc	ra,0x0
100012c2:	e10080e7          	jalr	-496(ra) # 100010ce <uart_tx_byte>
100012c6:	8522                	mv	a0,s0
100012c8:	00000097          	auipc	ra,0x0
100012cc:	e06080e7          	jalr	-506(ra) # 100010ce <uart_tx_byte>
100012d0:	0ff9f513          	zext.b	a0,s3
100012d4:	00000097          	auipc	ra,0x0
100012d8:	dfa080e7          	jalr	-518(ra) # 100010ce <uart_tx_byte>
100012dc:	0084d513          	srli	a0,s1,0x8
100012e0:	00000097          	auipc	ra,0x0
100012e4:	dee080e7          	jalr	-530(ra) # 100010ce <uart_tx_byte>
100012e8:	0ff4f513          	zext.b	a0,s1
100012ec:	00000097          	auipc	ra,0x0
100012f0:	de2080e7          	jalr	-542(ra) # 100010ce <uart_tx_byte>
100012f4:	cc89                	beqz	s1,1000130e <handle_frame+0xa6>
100012f6:	4401                	li	s0,0
100012f8:	98c90913          	addi	s2,s2,-1652
100012fc:	8089450b          	th.lrbu	a0,s2,s0,0
10001300:	0405                	addi	s0,s0,1
10001302:	00000097          	auipc	ra,0x0
10001306:	dcc080e7          	jalr	-564(ra) # 100010ce <uart_tx_byte>
1000130a:	fe8499e3          	bne	s1,s0,100012fc <handle_frame+0x94>
1000130e:	0141                	addi	sp,sp,16
10001310:	00001317          	auipc	t1,0x1
10001314:	25830067          	jr	600(t1) # 10002568 <__riscv_restore_4>
10001318:	00f4500b          	th.srb	zero,s0,a5,0
1000131c:	0785                	addi	a5,a5,1
1000131e:	bf41                	j	100012ae <handle_frame+0x46>

10001320 <cmd_uart_init>:
10001320:	00001317          	auipc	t1,0x1
10001324:	22e302e7          	jalr	t0,558(t1) # 1000254e <__riscv_save_0>
10001328:	1141                	addi	sp,sp,-16
1000132a:	000f4737          	lui	a4,0xf4
1000132e:	c602                	sw	zero,12(sp)
10001330:	23f70713          	addi	a4,a4,575 # f423f <Reset_Handler-0xff0bdc1>
10001334:	400a16b7          	lui	a3,0x400a1
10001338:	47b2                	lw	a5,12(sp)
1000133a:	0af77763          	bgeu	a4,a5,100013e8 <cmd_uart_init+0xc8>
1000133e:	0c300593          	li	a1,195
10001342:	0c400513          	li	a0,196
10001346:	fffff097          	auipc	ra,0xfffff
1000134a:	132080e7          	jalr	306(ra) # 10000478 <pinmux_uart1_init>
1000134e:	45a5                	li	a1,9
10001350:	0c300513          	li	a0,195
10001354:	fffff097          	auipc	ra,0xfffff
10001358:	df6080e7          	jalr	-522(ra) # 1000014a <io_pull_write>
1000135c:	10043537          	lui	a0,0x10043
10001360:	d9850513          	addi	a0,a0,-616 # 10042d98 <s_huart>
10001364:	28b00793          	li	a5,651
10001368:	c15c                	sw	a5,4(a0)
1000136a:	00854783          	lbu	a5,8(a0)
1000136e:	400a1437          	lui	s0,0x400a1
10001372:	4495                	li	s1,5
10001374:	fc07f793          	andi	a5,a5,-64
10001378:	0037e793          	ori	a5,a5,3
1000137c:	d904                	sw	s1,48(a0)
1000137e:	c100                	sw	s0,0(a0)
10001380:	00f50423          	sb	a5,8(a0)
10001384:	00001097          	auipc	ra,0x1
10001388:	130080e7          	jalr	304(ra) # 100024b4 <no3_uart_poll_init>
1000138c:	cc04                	sw	s1,24(s0)
1000138e:	445c                	lw	a5,12(s0)
10001390:	4709                	li	a4,2
10001392:	56fd                	li	a3,-1
10001394:	1007e793          	ori	a5,a5,256
10001398:	c45c                	sw	a5,12(s0)
1000139a:	400907b7          	lui	a5,0x40090
1000139e:	c0078793          	addi	a5,a5,-1024 # 4008fc00 <__global_pointer$+0x2ff57400>
100013a2:	c398                	sw	a4,0(a5)
100013a4:	cb98                	sw	a4,16(a5)
100013a6:	4705                	li	a4,1
100013a8:	cb98                	sw	a4,16(a5)
100013aa:	c398                	sw	a4,0(a5)
100013ac:	400807b7          	lui	a5,0x40080
100013b0:	cb94                	sw	a3,16(a5)
100013b2:	66c1                	lui	a3,0x10
100013b4:	16fd                	addi	a3,a3,-1 # ffff <Reset_Handler-0xfff0001>
100013b6:	df94                	sw	a3,56(a5)
100013b8:	dfd4                	sw	a3,60(a5)
100013ba:	d3d8                	sw	a4,36(a5)
100013bc:	c398                	sw	a4,0(a5)
100013be:	100437b7          	lui	a5,0x10043
100013c2:	d8078aa3          	sb	zero,-619(a5) # 10042d95 <s_state>
100013c6:	100437b7          	lui	a5,0x10043
100013ca:	d8079823          	sh	zero,-624(a5) # 10042d90 <s_len>
100013ce:	100037b7          	lui	a5,0x10003
100013d2:	9407aa23          	sw	zero,-1708(a5) # 10002954 <s_bulk_need>
100013d6:	100037b7          	lui	a5,0x10003
100013da:	9407a823          	sw	zero,-1712(a5) # 10002950 <s_bulk_len>
100013de:	0141                	addi	sp,sp,16
100013e0:	00001317          	auipc	t1,0x1
100013e4:	19230067          	jr	402(t1) # 10002572 <__riscv_restore_0>
100013e8:	529c                	lw	a5,32(a3)
100013ea:	1007f793          	andi	a5,a5,256
100013ee:	dba1                	beqz	a5,1000133e <cmd_uart_init+0x1e>
100013f0:	47b2                	lw	a5,12(sp)
100013f2:	0785                	addi	a5,a5,1
100013f4:	c63e                	sw	a5,12(sp)
100013f6:	b789                	j	10001338 <cmd_uart_init+0x18>

100013f8 <cmd_uart_poll>:
100013f8:	00001317          	auipc	t1,0x1
100013fc:	13c302e7          	jalr	t0,316(t1) # 10002534 <__riscv_save_4>
10001400:	400a1737          	lui	a4,0x400a1
10001404:	5b1c                	lw	a5,48(a4)
10001406:	8bc1                	andi	a5,a5,16
10001408:	cf85                	beqz	a5,10001440 <cmd_uart_poll+0x48>
1000140a:	47c1                	li	a5,16
1000140c:	df1c                	sw	a5,56(a4)
1000140e:	10043637          	lui	a2,0x10043
10001412:	d9564783          	lbu	a5,-619(a2) # 10042d95 <s_state>
10001416:	470d                	li	a4,3
10001418:	17fd                	addi	a5,a5,-1
1000141a:	0ff7f793          	zext.b	a5,a5
1000141e:	02f76163          	bltu	a4,a5,10001440 <cmd_uart_poll+0x48>
10001422:	100436b7          	lui	a3,0x10043
10001426:	d906d583          	lhu	a1,-624(a3) # 10042d90 <s_len>
1000142a:	10043737          	lui	a4,0x10043
1000142e:	4781                	li	a5,0
10001430:	b8c70713          	addi	a4,a4,-1140 # 10042b8c <s_buf>
10001434:	04b7e263          	bltu	a5,a1,10001478 <cmd_uart_poll+0x80>
10001438:	d8060aa3          	sb	zero,-619(a2)
1000143c:	d8069823          	sh	zero,-624(a3)
10001440:	400a1437          	lui	s0,0x400a1
10001444:	501c                	lw	a5,32(s0)
10001446:	6705                	lui	a4,0x1
10001448:	80070713          	addi	a4,a4,-2048 # 800 <Reset_Handler-0xffff800>
1000144c:	8ff9                	and	a5,a5,a4
1000144e:	ebbd                	bnez	a5,100014c4 <cmd_uart_poll+0xcc>
10001450:	100435b7          	lui	a1,0x10043
10001454:	d955c683          	lbu	a3,-619(a1) # 10042d95 <s_state>
10001458:	4711                	li	a4,4
1000145a:	02d77363          	bgeu	a4,a3,10001480 <cmd_uart_poll+0x88>
1000145e:	400807b7          	lui	a5,0x40080
10001462:	5bc8                	lw	a0,52(a5)
10001464:	3c05350b          	th.extu	a0,a0,15,0
10001468:	00000097          	auipc	ra,0x0
1000146c:	cc4080e7          	jalr	-828(ra) # 1000112c <check_bulk_timeout>
10001470:	00001317          	auipc	t1,0x1
10001474:	0f830067          	jr	248(t1) # 10002568 <__riscv_restore_4>
10001478:	00f7500b          	th.srb	zero,a4,a5,0
1000147c:	0785                	addi	a5,a5,1 # 40080001 <__global_pointer$+0x2ff47801>
1000147e:	bf5d                	j	10001434 <cmd_uart_poll+0x3c>
10001480:	10043737          	lui	a4,0x10043
10001484:	ca8d                	beqz	a3,100014b6 <cmd_uart_poll+0xbe>
10001486:	d8c72683          	lw	a3,-628(a4) # 10042d8c <s_idle_cnt>
1000148a:	6615                	lui	a2,0x5
1000148c:	e2060613          	addi	a2,a2,-480 # 4e20 <Reset_Handler-0xfffb1e0>
10001490:	0685                	addi	a3,a3,1
10001492:	d8d72623          	sw	a3,-628(a4)
10001496:	fcd67de3          	bgeu	a2,a3,10001470 <cmd_uart_poll+0x78>
1000149a:	10043637          	lui	a2,0x10043
1000149e:	d9065503          	lhu	a0,-624(a2) # 10042d90 <s_len>
100014a2:	100436b7          	lui	a3,0x10043
100014a6:	b8c68693          	addi	a3,a3,-1140 # 10042b8c <s_buf>
100014aa:	00a7e963          	bltu	a5,a0,100014bc <cmd_uart_poll+0xc4>
100014ae:	d8058aa3          	sb	zero,-619(a1)
100014b2:	d8061823          	sh	zero,-624(a2)
100014b6:	d8072623          	sw	zero,-628(a4)
100014ba:	bf5d                	j	10001470 <cmd_uart_poll+0x78>
100014bc:	00f6d00b          	th.srb	zero,a3,a5,0
100014c0:	0785                	addi	a5,a5,1
100014c2:	b7e5                	j	100014aa <cmd_uart_poll+0xb2>
100014c4:	100437b7          	lui	a5,0x10043
100014c8:	100014b7          	lui	s1,0x10001
100014cc:	d807a623          	sw	zero,-628(a5) # 10042d8c <s_idle_cnt>
100014d0:	10043a37          	lui	s4,0x10043
100014d4:	4911                	li	s2,4
100014d6:	400809b7          	lui	s3,0x40080
100014da:	6d048493          	addi	s1,s1,1744 # 100016d0 <cmd_uart_poll+0x2d8>
100014de:	501c                	lw	a5,32(s0)
100014e0:	01479713          	slli	a4,a5,0x14
100014e4:	f80756e3          	bgez	a4,10001470 <cmd_uart_poll+0x78>
100014e8:	d95a4783          	lbu	a5,-619(s4) # 10042d95 <s_state>
100014ec:	00f97f63          	bgeu	s2,a5,1000150a <cmd_uart_poll+0x112>
100014f0:	0349aa83          	lw	s5,52(s3) # 40080034 <__global_pointer$+0x2ff47834>
100014f4:	3c0aba8b          	th.extu	s5,s5,15,0
100014f8:	8556                	mv	a0,s5
100014fa:	00000097          	auipc	ra,0x0
100014fe:	c32080e7          	jalr	-974(ra) # 1000112c <check_bulk_timeout>
10001502:	100037b7          	lui	a5,0x10003
10001506:	95579623          	sh	s5,-1716(a5) # 1000294c <s_bulk_last_tick>
1000150a:	401c                	lw	a5,0(s0)
1000150c:	d95a4683          	lbu	a3,-619(s4)
10001510:	4625                	li	a2,9
10001512:	0ff7f713          	zext.b	a4,a5
10001516:	08d66b63          	bltu	a2,a3,100015ac <cmd_uart_poll+0x1b4>
1000151a:	44d4c68b          	th.lrw	a3,s1,a3,2
1000151e:	8682                	jr	a3
10001520:	05a00793          	li	a5,90
10001524:	faf71de3          	bne	a4,a5,100014de <cmd_uart_poll+0xe6>
10001528:	400807b7          	lui	a5,0x40080
1000152c:	5bd8                	lw	a4,52(a5)
1000152e:	100037b7          	lui	a5,0x10003
10001532:	94e79723          	sh	a4,-1714(a5) # 1000294e <s_bulk_start_tick>
10001536:	4785                	li	a5,1
10001538:	d8fa0aa3          	sb	a5,-619(s4)
1000153c:	b74d                	j	100014de <cmd_uart_poll+0xe6>
1000153e:	100437b7          	lui	a5,0x10043
10001542:	d8e78a23          	sb	a4,-620(a5) # 10042d94 <s_cmd>
10001546:	fc070713          	addi	a4,a4,-64
1000154a:	0ff77713          	zext.b	a4,a4
1000154e:	4785                	li	a5,1
10001550:	02e7e663          	bltu	a5,a4,1000157c <cmd_uart_poll+0x184>
10001554:	100037b7          	lui	a5,0x10003
10001558:	9407aa23          	sw	zero,-1708(a5) # 10002954 <s_bulk_need>
1000155c:	400807b7          	lui	a5,0x40080
10001560:	5bd8                	lw	a4,52(a5)
10001562:	100037b7          	lui	a5,0x10003
10001566:	94e79623          	sh	a4,-1716(a5) # 1000294c <s_bulk_last_tick>
1000156a:	6785                	lui	a5,0x1
1000156c:	8f078793          	addi	a5,a5,-1808 # 8f0 <Reset_Handler-0xffff710>
10001570:	10003737          	lui	a4,0x10003
10001574:	94f71523          	sh	a5,-1718(a4) # 1000294a <s_bulk_timeout_tick>
10001578:	4795                	li	a5,5
1000157a:	bf7d                	j	10001538 <cmd_uart_poll+0x140>
1000157c:	4789                	li	a5,2
1000157e:	bf6d                	j	10001538 <cmd_uart_poll+0x140>
10001580:	100437b7          	lui	a5,0x10043
10001584:	0722                	slli	a4,a4,0x8
10001586:	d8e79923          	sh	a4,-622(a5) # 10042d92 <s_need>
1000158a:	478d                	li	a5,3
1000158c:	b775                	j	10001538 <cmd_uart_poll+0x140>
1000158e:	100437b7          	lui	a5,0x10043
10001592:	d927d683          	lhu	a3,-622(a5) # 10042d92 <s_need>
10001596:	8f55                	or	a4,a4,a3
10001598:	d8e79923          	sh	a4,-622(a5)
1000159c:	100437b7          	lui	a5,0x10043
100015a0:	d8079823          	sh	zero,-624(a5) # 10042d90 <s_len>
100015a4:	20000793          	li	a5,512
100015a8:	00e7f563          	bgeu	a5,a4,100015b2 <cmd_uart_poll+0x1ba>
100015ac:	d80a0aa3          	sb	zero,-619(s4)
100015b0:	b73d                	j	100014de <cmd_uart_poll+0xe6>
100015b2:	4791                	li	a5,4
100015b4:	f351                	bnez	a4,10001538 <cmd_uart_poll+0x140>
100015b6:	00000097          	auipc	ra,0x0
100015ba:	cb2080e7          	jalr	-846(ra) # 10001268 <handle_frame>
100015be:	b7fd                	j	100015ac <cmd_uart_poll+0x1b4>
100015c0:	100436b7          	lui	a3,0x10043
100015c4:	d906d603          	lhu	a2,-624(a3) # 10042d90 <s_len>
100015c8:	00160793          	addi	a5,a2,1
100015cc:	3c07b78b          	th.extu	a5,a5,15,0
100015d0:	d8f69823          	sh	a5,-624(a3)
100015d4:	100436b7          	lui	a3,0x10043
100015d8:	b8c68693          	addi	a3,a3,-1140 # 10042b8c <s_buf>
100015dc:	00c6d70b          	th.srb	a4,a3,a2,0
100015e0:	10043737          	lui	a4,0x10043
100015e4:	d9275703          	lhu	a4,-622(a4) # 10042d92 <s_need>
100015e8:	eee7ebe3          	bltu	a5,a4,100014de <cmd_uart_poll+0xe6>
100015ec:	b7e9                	j	100015b6 <cmd_uart_poll+0x1be>
100015ee:	07e2                	slli	a5,a5,0x18
100015f0:	10003737          	lui	a4,0x10003
100015f4:	94f72a23          	sw	a5,-1708(a4) # 10002954 <s_bulk_need>
100015f8:	4799                	li	a5,6
100015fa:	bf3d                	j	10001538 <cmd_uart_poll+0x140>
100015fc:	10003737          	lui	a4,0x10003
10001600:	00ff06b7          	lui	a3,0xff0
10001604:	07c2                	slli	a5,a5,0x10
10001606:	8ff5                	and	a5,a5,a3
10001608:	95472683          	lw	a3,-1708(a4) # 10002954 <s_bulk_need>
1000160c:	8fd5                	or	a5,a5,a3
1000160e:	94f72a23          	sw	a5,-1708(a4)
10001612:	479d                	li	a5,7
10001614:	b715                	j	10001538 <cmd_uart_poll+0x140>
10001616:	10003737          	lui	a4,0x10003
1000161a:	95472683          	lw	a3,-1708(a4) # 10002954 <s_bulk_need>
1000161e:	07a2                	slli	a5,a5,0x8
10001620:	3c07b78b          	th.extu	a5,a5,15,0
10001624:	8fd5                	or	a5,a5,a3
10001626:	94f72a23          	sw	a5,-1708(a4)
1000162a:	47a1                	li	a5,8
1000162c:	b731                	j	10001538 <cmd_uart_poll+0x140>
1000162e:	10003737          	lui	a4,0x10003
10001632:	95472683          	lw	a3,-1708(a4) # 10002954 <s_bulk_need>
10001636:	0ff7f793          	zext.b	a5,a5
1000163a:	8fd5                	or	a5,a5,a3
1000163c:	94f72a23          	sw	a5,-1708(a4)
10001640:	10003737          	lui	a4,0x10003
10001644:	94072823          	sw	zero,-1712(a4) # 10002950 <s_bulk_len>
10001648:	00020737          	lui	a4,0x20
1000164c:	03470713          	addi	a4,a4,52 # 20034 <Reset_Handler-0xffdffcc>
10001650:	f4f76ee3          	bltu	a4,a5,100015ac <cmd_uart_poll+0x1b4>
10001654:	00079763          	bnez	a5,10001662 <cmd_uart_poll+0x26a>
10001658:	00000097          	auipc	ra,0x0
1000165c:	b42080e7          	jalr	-1214(ra) # 1000119a <handle_bulk_frame>
10001660:	b7b1                	j	100015ac <cmd_uart_poll+0x1b4>
10001662:	6695                	lui	a3,0x5
10001664:	00039737          	lui	a4,0x39
10001668:	e2068693          	addi	a3,a3,-480 # 4e20 <Reset_Handler-0xfffb1e0>
1000166c:	6bf70713          	addi	a4,a4,1727 # 396bf <Reset_Handler-0xffc6941>
10001670:	20d7970b          	th.mula	a4,a5,a3
10001674:	67f1                	lui	a5,0x1c
10001676:	20078793          	addi	a5,a5,512 # 1c200 <Reset_Handler-0xffe3e00>
1000167a:	02f757b3          	divu	a5,a4,a5
1000167e:	47800713          	li	a4,1144
10001682:	02e787b3          	mul	a5,a5,a4
10001686:	3e800713          	li	a4,1000
1000168a:	3e778793          	addi	a5,a5,999
1000168e:	02e7d7b3          	divu	a5,a5,a4
10001692:	6705                	lui	a4,0x1
10001694:	8f070713          	addi	a4,a4,-1808 # 8f0 <Reset_Handler-0xffff710>
10001698:	97ba                	add	a5,a5,a4
1000169a:	10003737          	lui	a4,0x10003
1000169e:	94f71523          	sh	a5,-1718(a4) # 1000294a <s_bulk_timeout_tick>
100016a2:	47a5                	li	a5,9
100016a4:	bd51                	j	10001538 <cmd_uart_poll+0x140>
100016a6:	100037b7          	lui	a5,0x10003
100016aa:	9507a603          	lw	a2,-1712(a5) # 10002950 <s_bulk_len>
100016ae:	00160693          	addi	a3,a2,1
100016b2:	94d7a823          	sw	a3,-1712(a5)
100016b6:	100237b7          	lui	a5,0x10023
100016ba:	95878793          	addi	a5,a5,-1704 # 10022958 <s_bulk_in>
100016be:	00c7d70b          	th.srb	a4,a5,a2,0
100016c2:	100037b7          	lui	a5,0x10003
100016c6:	9547a783          	lw	a5,-1708(a5) # 10002954 <s_bulk_need>
100016ca:	e0f6eae3          	bltu	a3,a5,100014de <cmd_uart_poll+0xe6>
100016ce:	b769                	j	10001658 <cmd_uart_poll+0x260>
100016d0:	1520                	addi	s0,sp,680
100016d2:	1000                	addi	s0,sp,32
100016d4:	153e                	slli	a0,a0,0x2f
100016d6:	1000                	addi	s0,sp,32
100016d8:	1580                	addi	s0,sp,736
100016da:	1000                	addi	s0,sp,32
100016dc:	158e                	slli	a1,a1,0x23
100016de:	1000                	addi	s0,sp,32
100016e0:	15c0                	addi	s0,sp,740
100016e2:	1000                	addi	s0,sp,32
100016e4:	15ee                	slli	a1,a1,0x3b
100016e6:	1000                	addi	s0,sp,32
100016e8:	15fc                	addi	a5,sp,748
100016ea:	1000                	addi	s0,sp,32
100016ec:	1616                	slli	a2,a2,0x25
100016ee:	1000                	addi	s0,sp,32
100016f0:	162e                	slli	a2,a2,0x2b
100016f2:	1000                	addi	s0,sp,32
100016f4:	16a6                	slli	a3,a3,0x29
100016f6:	1000                	addi	s0,sp,32

100016f8 <clear_password>:
100016f8:	4781                	li	a5,0
100016fa:	02100713          	li	a4,33
100016fe:	00f5500b          	th.srb	zero,a0,a5,0
10001702:	0785                	addi	a5,a5,1
10001704:	fee79de3          	bne	a5,a4,100016fe <clear_password+0x6>
10001708:	8082                	ret

1000170a <h_ping>:
1000170a:	00069023          	sh	zero,0(a3)
1000170e:	4501                	li	a0,0
10001710:	8082                	ret

10001712 <h_get_info>:
10001712:	4785                	li	a5,1
10001714:	00f60023          	sb	a5,0(a2)
10001718:	47e9                	li	a5,26
1000171a:	00f60123          	sb	a5,2(a2)
1000171e:	000600a3          	sb	zero,1(a2)
10001722:	000601a3          	sb	zero,3(a2)
10001726:	4791                	li	a5,4
10001728:	00f69023          	sh	a5,0(a3)
1000172c:	4501                	li	a0,0
1000172e:	8082                	ret

10001730 <copy_password>:
10001730:	00001317          	auipc	t1,0x1
10001734:	e1e302e7          	jalr	t0,-482(t1) # 1000254e <__riscv_save_0>
10001738:	892a                	mv	s2,a0
1000173a:	842e                	mv	s0,a1
1000173c:	84b2                	mv	s1,a2
1000173e:	e691                	bnez	a3,1000174a <copy_password+0x1a>
10001740:	02000713          	li	a4,32
10001744:	57f9                	li	a5,-2
10001746:	02b76863          	bltu	a4,a1,10001776 <copy_password+0x46>
1000174a:	8622                	mv	a2,s0
1000174c:	4581                	li	a1,0
1000174e:	854a                	mv	a0,s2
10001750:	00001097          	auipc	ra,0x1
10001754:	e2e080e7          	jalr	-466(ra) # 1000257e <memchr>
10001758:	57f9                	li	a5,-2
1000175a:	ed11                	bnez	a0,10001776 <copy_password+0x46>
1000175c:	02000793          	li	a5,32
10001760:	0287f063          	bgeu	a5,s0,10001780 <copy_password+0x50>
10001764:	02100613          	li	a2,33
10001768:	85ca                	mv	a1,s2
1000176a:	8526                	mv	a0,s1
1000176c:	00001097          	auipc	ra,0x1
10001770:	e54080e7          	jalr	-428(ra) # 100025c0 <memcpy>
10001774:	4781                	li	a5,0
10001776:	853e                	mv	a0,a5
10001778:	00001317          	auipc	t1,0x1
1000177c:	dfa30067          	jr	-518(t1) # 10002572 <__riscv_restore_0>
10001780:	8622                	mv	a2,s0
10001782:	85ca                	mv	a1,s2
10001784:	8526                	mv	a0,s1
10001786:	00001097          	auipc	ra,0x1
1000178a:	e3a080e7          	jalr	-454(ra) # 100025c0 <memcpy>
1000178e:	0084d00b          	th.srb	zero,s1,s0,0
10001792:	b7cd                	j	10001774 <copy_password+0x44>

10001794 <sm4_crypt_common>:
10001794:	00001317          	auipc	t1,0x1
10001798:	d92302e7          	jalr	t0,-622(t1) # 10002526 <__riscv_save_10>
1000179c:	1101                	addi	sp,sp,-32
1000179e:	8b3a                	mv	s6,a4
100017a0:	0006a023          	sw	zero,0(a3)
100017a4:	4709                	li	a4,2
100017a6:	00b76863          	bltu	a4,a1,100017b6 <sm4_crypt_common+0x22>
100017aa:	5579                	li	a0,-2
100017ac:	6105                	addi	sp,sp,32
100017ae:	00001317          	auipc	t1,0x1
100017b2:	db030067          	jr	-592(t1) # 1000255e <__riscv_restore_10>
100017b6:	8a36                	mv	s4,a3
100017b8:	00154683          	lbu	a3,1(a0)
100017bc:	00054b83          	lbu	s7,0(a0)
100017c0:	00254a83          	lbu	s5,2(a0)
100017c4:	1c06a70b          	th.ext	a4,a3,7,0
100017c8:	07f6fc13          	andi	s8,a3,127
100017cc:	07e6f693          	andi	a3,a3,126
100017d0:	892a                	mv	s2,a0
100017d2:	fee1                	bnez	a3,100017aa <sm4_crypt_common+0x16>
100017d4:	84ae                	mv	s1,a1
100017d6:	87b2                	mv	a5,a2
100017d8:	430d                	li	t1,3
100017da:	08075163          	bgez	a4,1000185c <sm4_crypt_common+0xc8>
100017de:	ce32                	sw	a2,28(sp)
100017e0:	fc6585e3          	beq	a1,t1,100017aa <sm4_crypt_common+0x16>
100017e4:	00354583          	lbu	a1,3(a0)
100017e8:	00458413          	addi	s0,a1,4
100017ec:	fa84efe3          	bltu	s1,s0,100017aa <sm4_crypt_common+0x16>
100017f0:	ffeb8693          	addi	a3,s7,-2
100017f4:	100439b7          	lui	s3,0x10043
100017f8:	0016b693          	seqz	a3,a3
100017fc:	dcc98613          	addi	a2,s3,-564 # 10042dcc <s_req_pwd>
10001800:	0511                	addi	a0,a0,4
10001802:	00000097          	auipc	ra,0x0
10001806:	f2e080e7          	jalr	-210(ra) # 10001730 <copy_password>
1000180a:	f145                	bnez	a0,100017aa <sm4_crypt_common+0x16>
1000180c:	47f2                	lw	a5,28(sp)
1000180e:	8322                	mv	t1,s0
10001810:	dcc98993          	addi	s3,s3,-564
10001814:	4705                	li	a4,1
10001816:	04ec1563          	bne	s8,a4,10001860 <sm4_crypt_common+0xcc>
1000181a:	406488b3          	sub	a7,s1,t1
1000181e:	0118b613          	sltiu	a2,a7,17
10001822:	4741                	li	a4,16
10001824:	40c7188b          	th.mveqz	a7,a4,a2
10001828:	006906b3          	add	a3,s2,t1
1000182c:	9346                	add	t1,t1,a7
1000182e:	406484b3          	sub	s1,s1,t1
10001832:	c24e                	sw	s3,4(sp)
10001834:	c05a                	sw	s6,0(sp)
10001836:	8826                	mv	a6,s1
10001838:	00690733          	add	a4,s2,t1
1000183c:	8656                	mv	a2,s5
1000183e:	85e2                	mv	a1,s8
10001840:	855e                	mv	a0,s7
10001842:	00000097          	auipc	ra,0x0
10001846:	854080e7          	jalr	-1964(ra) # 10001096 <Invoke_SM4_forward>
1000184a:	cd11                	beqz	a0,10001866 <sm4_crypt_common+0xd2>
1000184c:	ffe50713          	addi	a4,a0,-2
10001850:	57f9                	li	a5,-2
10001852:	40e7950b          	th.mveqz	a0,a5,a4
10001856:	1c05250b          	th.ext	a0,a0,7,0
1000185a:	bf89                	j	100017ac <sm4_crypt_common+0x18>
1000185c:	4981                	li	s3,0
1000185e:	bf5d                	j	10001814 <sm4_crypt_common+0x80>
10001860:	4881                	li	a7,0
10001862:	4681                	li	a3,0
10001864:	b7e9                	j	1000182e <sm4_crypt_common+0x9a>
10001866:	009a2023          	sw	s1,0(s4)
1000186a:	4501                	li	a0,0
1000186c:	b781                	j	100017ac <sm4_crypt_common+0x18>

1000186e <h_sm4_crypt>:
1000186e:	00001317          	auipc	t1,0x1
10001872:	ce0302e7          	jalr	t0,-800(t1) # 1000254e <__riscv_save_0>
10001876:	1141                	addi	sp,sp,-16
10001878:	8436                	mv	s0,a3
1000187a:	20000713          	li	a4,512
1000187e:	0074                	addi	a3,sp,12
10001880:	00000097          	auipc	ra,0x0
10001884:	f14080e7          	jalr	-236(ra) # 10001794 <sm4_crypt_common>
10001888:	4781                	li	a5,0
1000188a:	e519                	bnez	a0,10001898 <h_sm4_crypt+0x2a>
1000188c:	4732                	lw	a4,12(sp)
1000188e:	66c1                	lui	a3,0x10
10001890:	00d77b63          	bgeu	a4,a3,100018a6 <h_sm4_crypt+0x38>
10001894:	3c07378b          	th.extu	a5,a4,15,0
10001898:	00f41023          	sh	a5,0(s0) # 400a1000 <__global_pointer$+0x2ff68800>
1000189c:	0141                	addi	sp,sp,16
1000189e:	00001317          	auipc	t1,0x1
100018a2:	cd430067          	jr	-812(t1) # 10002572 <__riscv_restore_0>
100018a6:	450d                	li	a0,3
100018a8:	bfc5                	j	10001898 <h_sm4_crypt+0x2a>

100018aa <take_password>:
100018aa:	00c5f963          	bgeu	a1,a2,100018bc <take_password+0x12>
100018ae:	5579                	li	a0,-2
100018b0:	8082                	ret
100018b2:	5579                	li	a0,-2
100018b4:	00001317          	auipc	t1,0x1
100018b8:	cbe30067          	jr	-834(t1) # 10002572 <__riscv_restore_0>
100018bc:	00001317          	auipc	t1,0x1
100018c0:	c92302e7          	jalr	t0,-878(t1) # 1000254e <__riscv_save_0>
100018c4:	87b2                	mv	a5,a2
100018c6:	8436                	mv	s0,a3
100018c8:	00c59663          	bne	a1,a2,100018d4 <take_password+0x2a>
100018cc:	0006a023          	sw	zero,0(a3) # 10000 <Reset_Handler-0xfff0000>
100018d0:	4501                	li	a0,0
100018d2:	b7cd                	j	100018b4 <take_password+0xa>
100018d4:	8d91                	sub	a1,a1,a2
100018d6:	100434b7          	lui	s1,0x10043
100018da:	86ba                	mv	a3,a4
100018dc:	dcc48613          	addi	a2,s1,-564 # 10042dcc <s_req_pwd>
100018e0:	3c05b58b          	th.extu	a1,a1,15,0
100018e4:	953e                	add	a0,a0,a5
100018e6:	00000097          	auipc	ra,0x0
100018ea:	e4a080e7          	jalr	-438(ra) # 10001730 <copy_password>
100018ee:	f171                	bnez	a0,100018b2 <take_password+0x8>
100018f0:	dcc48493          	addi	s1,s1,-564
100018f4:	c004                	sw	s1,0(s0)
100018f6:	bfe9                	j	100018d0 <take_password+0x26>

100018f8 <sm4_gcm_common>:
100018f8:	00001317          	auipc	t1,0x1
100018fc:	c2e302e7          	jalr	t0,-978(t1) # 10002526 <__riscv_save_10>
10001900:	15e9                	addi	a1,a1,-6
10001902:	dd010113          	addi	sp,sp,-560
10001906:	3c05bc8b          	th.extu	s9,a1,15,0
1000190a:	00069023          	sh	zero,0(a3)
1000190e:	1fa00793          	li	a5,506
10001912:	0197f963          	bgeu	a5,s9,10001924 <sm4_gcm_common+0x2c>
10001916:	5579                	li	a0,-2
10001918:	23010113          	addi	sp,sp,560
1000191c:	00001317          	auipc	t1,0x1
10001920:	c4230067          	jr	-958(t1) # 1000255e <__riscv_restore_10>
10001924:	893a                	mv	s2,a4
10001926:	00154703          	lbu	a4,1(a0)
1000192a:	47b1                	li	a5,12
1000192c:	fef715e3          	bne	a4,a5,10001916 <sm4_gcm_common+0x1e>
10001930:	00254703          	lbu	a4,2(a0)
10001934:	47c1                	li	a5,16
10001936:	fef710e3          	bne	a4,a5,10001916 <sm4_gcm_common+0x1e>
1000193a:	00454483          	lbu	s1,4(a0)
1000193e:	00354783          	lbu	a5,3(a0)
10001942:	00554b03          	lbu	s6,5(a0)
10001946:	04a2                	slli	s1,s1,0x8
10001948:	8cdd                	or	s1,s1,a5
1000194a:	00194c13          	xori	s8,s2,1
1000194e:	00cb0793          	addi	a5,s6,12
10001952:	97a6                	add	a5,a5,s1
10001954:	004c1713          	slli	a4,s8,0x4
10001958:	97ba                	add	a5,a5,a4
1000195a:	00054b83          	lbu	s7,0(a0)
1000195e:	00650413          	addi	s0,a0,6
10001962:	fafccae3          	blt	s9,a5,10001916 <sm4_gcm_common+0x1e>
10001966:	8ab2                	mv	s5,a2
10001968:	8a36                	mv	s4,a3
1000196a:	0a0b0463          	beqz	s6,10001a12 <sm4_gcm_common+0x11a>
1000196e:	ffeb8693          	addi	a3,s7,-2
10001972:	100439b7          	lui	s3,0x10043
10001976:	0016b693          	seqz	a3,a3
1000197a:	dcc98613          	addi	a2,s3,-564 # 10042dcc <s_req_pwd>
1000197e:	85da                	mv	a1,s6
10001980:	8522                	mv	a0,s0
10001982:	00000097          	auipc	ra,0x0
10001986:	dae080e7          	jalr	-594(ra) # 10001730 <copy_password>
1000198a:	f551                	bnez	a0,10001916 <sm4_gcm_common+0x1e>
1000198c:	945a                	add	s0,s0,s6
1000198e:	416c8b33          	sub	s6,s9,s6
10001992:	3c0b3c8b          	th.extu	s9,s6,15,0
10001996:	dcc98993          	addi	s3,s3,-564
1000199a:	02010b13          	addi	s6,sp,32
1000199e:	85a2                	mv	a1,s0
100019a0:	4631                	li	a2,12
100019a2:	855a                	mv	a0,s6
100019a4:	00001097          	auipc	ra,0x1
100019a8:	c1c080e7          	jalr	-996(ra) # 100025c0 <memcpy>
100019ac:	0431                	addi	s0,s0,12
100019ae:	85a2                	mv	a1,s0
100019b0:	8626                	mv	a2,s1
100019b2:	1868                	addi	a0,sp,60
100019b4:	00001097          	auipc	ra,0x1
100019b8:	c0c080e7          	jalr	-1012(ra) # 100025c0 <memcpy>
100019bc:	009405b3          	add	a1,s0,s1
100019c0:	409c8433          	sub	s0,s9,s1
100019c4:	3c04340b          	th.extu	s0,s0,15,0
100019c8:	04090763          	beqz	s2,10001a16 <sm4_gcm_common+0x11e>
100019cc:	1451                	addi	s0,s0,-12
100019ce:	04f1                	addi	s1,s1,28
100019d0:	3c04340b          	th.extu	s0,s0,15,0
100019d4:	009b0cb3          	add	s9,s6,s1
100019d8:	8622                	mv	a2,s0
100019da:	8566                	mv	a0,s9
100019dc:	00001097          	auipc	ra,0x1
100019e0:	be4080e7          	jalr	-1052(ra) # 100025c0 <memcpy>
100019e4:	88a6                	mv	a7,s1
100019e6:	c24e                	sw	s3,4(sp)
100019e8:	c022                	sw	s0,0(sp)
100019ea:	8822                	mv	a6,s0
100019ec:	87e6                	mv	a5,s9
100019ee:	8766                	mv	a4,s9
100019f0:	86da                	mv	a3,s6
100019f2:	8662                	mv	a2,s8
100019f4:	4589                	li	a1,2
100019f6:	855e                	mv	a0,s7
100019f8:	fffff097          	auipc	ra,0xfffff
100019fc:	69e080e7          	jalr	1694(ra) # 10001096 <Invoke_SM4_forward>
10001a00:	c515                	beqz	a0,10001a2c <sm4_gcm_common+0x134>
10001a02:	ffe50713          	addi	a4,a0,-2
10001a06:	57f9                	li	a5,-2
10001a08:	40e7950b          	th.mveqz	a0,a5,a4
10001a0c:	1c05250b          	th.ext	a0,a0,7,0
10001a10:	b721                	j	10001918 <sm4_gcm_common+0x20>
10001a12:	4981                	li	s3,0
10001a14:	b759                	j	1000199a <sm4_gcm_common+0xa2>
10001a16:	4641                	li	a2,16
10001a18:	1068                	addi	a0,sp,44
10001a1a:	ce2e                	sw	a1,28(sp)
10001a1c:	00001097          	auipc	ra,0x1
10001a20:	ba4080e7          	jalr	-1116(ra) # 100025c0 <memcpy>
10001a24:	45f2                	lw	a1,28(sp)
10001a26:	1411                	addi	s0,s0,-28
10001a28:	05c1                	addi	a1,a1,16
10001a2a:	b755                	j	100019ce <sm4_gcm_common+0xd6>
10001a2c:	8622                	mv	a2,s0
10001a2e:	85e6                	mv	a1,s9
10001a30:	8556                	mv	a0,s5
10001a32:	00001097          	auipc	ra,0x1
10001a36:	b8e080e7          	jalr	-1138(ra) # 100025c0 <memcpy>
10001a3a:	00090d63          	beqz	s2,10001a54 <sm4_gcm_common+0x15c>
10001a3e:	008a8533          	add	a0,s5,s0
10001a42:	4641                	li	a2,16
10001a44:	106c                	addi	a1,sp,44
10001a46:	0441                	addi	s0,s0,16
10001a48:	00001097          	auipc	ra,0x1
10001a4c:	b78080e7          	jalr	-1160(ra) # 100025c0 <memcpy>
10001a50:	3c04340b          	th.extu	s0,s0,15,0
10001a54:	008a1023          	sh	s0,0(s4)
10001a58:	4501                	li	a0,0
10001a5a:	bd7d                	j	10001918 <sm4_gcm_common+0x20>

10001a5c <h_sm4_gcm_dec>:
10001a5c:	4701                	li	a4,0
10001a5e:	00000317          	auipc	t1,0x0
10001a62:	e9a30067          	jr	-358(t1) # 100018f8 <sm4_gcm_common>

10001a66 <h_sm4_gcm_enc>:
10001a66:	4705                	li	a4,1
10001a68:	00000317          	auipc	t1,0x0
10001a6c:	e9030067          	jr	-368(t1) # 100018f8 <sm4_gcm_common>

10001a70 <h_sm3>:
10001a70:	00001317          	auipc	t1,0x1
10001a74:	ade302e7          	jalr	t0,-1314(t1) # 1000254e <__riscv_save_0>
10001a78:	8436                	mv	s0,a3
10001a7a:	fffff097          	auipc	ra,0xfffff
10001a7e:	490080e7          	jalr	1168(ra) # 10000f0a <Invoke_SM3_cal>
10001a82:	cd01                	beqz	a0,10001a9a <h_sm3+0x2a>
10001a84:	ffe50713          	addi	a4,a0,-2
10001a88:	57f9                	li	a5,-2
10001a8a:	40e7950b          	th.mveqz	a0,a5,a4
10001a8e:	1c05250b          	th.ext	a0,a0,7,0
10001a92:	00001317          	auipc	t1,0x1
10001a96:	ae030067          	jr	-1312(t1) # 10002572 <__riscv_restore_0>
10001a9a:	02000793          	li	a5,32
10001a9e:	00f41023          	sh	a5,0(s0)
10001aa2:	4501                	li	a0,0
10001aa4:	b7fd                	j	10001a92 <h_sm3+0x22>

10001aa6 <h_genkey>:
10001aa6:	00069023          	sh	zero,0(a3)
10001aaa:	4785                	li	a5,1
10001aac:	02f59763          	bne	a1,a5,10001ada <h_genkey+0x34>
10001ab0:	00001317          	auipc	t1,0x1
10001ab4:	a9e302e7          	jalr	t0,-1378(t1) # 1000254e <__riscv_save_0>
10001ab8:	00054503          	lbu	a0,0(a0)
10001abc:	fffff097          	auipc	ra,0xfffff
10001ac0:	208080e7          	jalr	520(ra) # 10000cc4 <Invoke_GenerateKey>
10001ac4:	ffe50713          	addi	a4,a0,-2
10001ac8:	57f9                	li	a5,-2
10001aca:	40e7950b          	th.mveqz	a0,a5,a4
10001ace:	1c05250b          	th.ext	a0,a0,7,0
10001ad2:	00001317          	auipc	t1,0x1
10001ad6:	aa030067          	jr	-1376(t1) # 10002572 <__riscv_restore_0>
10001ada:	5579                	li	a0,-2
10001adc:	8082                	ret

10001ade <h_v2_sm4_parameter_test>:
10001ade:	00001317          	auipc	t1,0x1
10001ae2:	a70302e7          	jalr	t0,-1424(t1) # 1000254e <__riscv_save_0>
10001ae6:	7179                	addi	sp,sp,-48
10001ae8:	c002                	sw	zero,0(sp)
10001aea:	c202                	sw	zero,4(sp)
10001aec:	c402                	sw	zero,8(sp)
10001aee:	c602                	sw	zero,12(sp)
10001af0:	d002                	sw	zero,32(sp)
10001af2:	d202                	sw	zero,36(sp)
10001af4:	d402                	sw	zero,40(sp)
10001af6:	d602                	sw	zero,44(sp)
10001af8:	00069023          	sh	zero,0(a3)
10001afc:	5579                	li	a0,-2
10001afe:	e1d5                	bnez	a1,10001ba2 <h_v2_sm4_parameter_test+0xc4>
10001b00:	4515                	li	a0,5
10001b02:	8432                	mv	s0,a2
10001b04:	84b6                	mv	s1,a3
10001b06:	fffff097          	auipc	ra,0xfffff
10001b0a:	1be080e7          	jalr	446(ra) # 10000cc4 <Invoke_GenerateKey>
10001b0e:	4841                	li	a6,16
10001b10:	010107b3          	add	a5,sp,a6
10001b14:	00a40023          	sb	a0,0(s0)
10001b18:	870a                	mv	a4,sp
10001b1a:	1014                	addi	a3,sp,32
10001b1c:	4601                	li	a2,0
10001b1e:	4585                	li	a1,1
10001b20:	4515                	li	a0,5
10001b22:	fffff097          	auipc	ra,0xfffff
10001b26:	42a080e7          	jalr	1066(ra) # 10000f4c <Invoke_SM4_enc_dec_process>
10001b2a:	00a400a3          	sb	a0,1(s0)
10001b2e:	483d                	li	a6,15
10001b30:	081c                	addi	a5,sp,16
10001b32:	870a                	mv	a4,sp
10001b34:	1014                	addi	a3,sp,32
10001b36:	4601                	li	a2,0
10001b38:	4585                	li	a1,1
10001b3a:	4515                	li	a0,5
10001b3c:	fffff097          	auipc	ra,0xfffff
10001b40:	410080e7          	jalr	1040(ra) # 10000f4c <Invoke_SM4_enc_dec_process>
10001b44:	4841                	li	a6,16
10001b46:	010107b3          	add	a5,sp,a6
10001b4a:	00a40123          	sb	a0,2(s0)
10001b4e:	870a                	mv	a4,sp
10001b50:	4681                	li	a3,0
10001b52:	4601                	li	a2,0
10001b54:	4585                	li	a1,1
10001b56:	4515                	li	a0,5
10001b58:	fffff097          	auipc	ra,0xfffff
10001b5c:	3f4080e7          	jalr	1012(ra) # 10000f4c <Invoke_SM4_enc_dec_process>
10001b60:	00a401a3          	sb	a0,3(s0)
10001b64:	4801                	li	a6,0
10001b66:	081c                	addi	a5,sp,16
10001b68:	870a                	mv	a4,sp
10001b6a:	4681                	li	a3,0
10001b6c:	4601                	li	a2,0
10001b6e:	4581                	li	a1,0
10001b70:	4515                	li	a0,5
10001b72:	fffff097          	auipc	ra,0xfffff
10001b76:	3da080e7          	jalr	986(ra) # 10000f4c <Invoke_SM4_enc_dec_process>
10001b7a:	4841                	li	a6,16
10001b7c:	00a40223          	sb	a0,4(s0)
10001b80:	010107b3          	add	a5,sp,a6
10001b84:	870a                	mv	a4,sp
10001b86:	1014                	addi	a3,sp,32
10001b88:	4601                	li	a2,0
10001b8a:	4585                	li	a1,1
10001b8c:	4519                	li	a0,6
10001b8e:	fffff097          	auipc	ra,0xfffff
10001b92:	3be080e7          	jalr	958(ra) # 10000f4c <Invoke_SM4_enc_dec_process>
10001b96:	00a402a3          	sb	a0,5(s0)
10001b9a:	4799                	li	a5,6
10001b9c:	00f49023          	sh	a5,0(s1)
10001ba0:	4501                	li	a0,0
10001ba2:	6145                	addi	sp,sp,48
10001ba4:	00001317          	auipc	t1,0x1
10001ba8:	9ce30067          	jr	-1586(t1) # 10002572 <__riscv_restore_0>

10001bac <h_get_uid>:
10001bac:	00001317          	auipc	t1,0x1
10001bb0:	9a2302e7          	jalr	t0,-1630(t1) # 1000254e <__riscv_save_0>
10001bb4:	87ae                	mv	a5,a1
10001bb6:	8436                	mv	s0,a3
10001bb8:	85b2                	mv	a1,a2
10001bba:	c781                	beqz	a5,10001bc2 <h_get_uid+0x16>
10001bbc:	00054783          	lbu	a5,0(a0)
10001bc0:	e39d                	bnez	a5,10001be6 <h_get_uid+0x3a>
10001bc2:	4621                	li	a2,8
10001bc4:	17000513          	li	a0,368
10001bc8:	fffff097          	auipc	ra,0xfffff
10001bcc:	3ee080e7          	jalr	1006(ra) # 10000fb6 <Invoke_HAL_OTP_Read>
10001bd0:	e909                	bnez	a0,10001be2 <h_get_uid+0x36>
10001bd2:	47a1                	li	a5,8
10001bd4:	00f41023          	sh	a5,0(s0)
10001bd8:	4501                	li	a0,0
10001bda:	00001317          	auipc	t1,0x1
10001bde:	99830067          	jr	-1640(t1) # 10002572 <__riscv_restore_0>
10001be2:	557d                	li	a0,-1
10001be4:	bfdd                	j	10001bda <h_get_uid+0x2e>
10001be6:	4705                	li	a4,1
10001be8:	5579                	li	a0,-2
10001bea:	fee798e3          	bne	a5,a4,10001bda <h_get_uid+0x2e>
10001bee:	4621                	li	a2,8
10001bf0:	4501                	li	a0,0
10001bf2:	bfd9                	j	10001bc8 <h_get_uid+0x1c>

10001bf4 <h_getpubkey>:
10001bf4:	4785                	li	a5,1
10001bf6:	04f59063          	bne	a1,a5,10001c36 <h_getpubkey+0x42>
10001bfa:	00001317          	auipc	t1,0x1
10001bfe:	954302e7          	jalr	t0,-1708(t1) # 1000254e <__riscv_save_0>
10001c02:	00054503          	lbu	a0,0(a0)
10001c06:	85b2                	mv	a1,a2
10001c08:	8436                	mv	s0,a3
10001c0a:	fffff097          	auipc	ra,0xfffff
10001c0e:	196080e7          	jalr	406(ra) # 10000da0 <Invoke_GetPubKey>
10001c12:	cd01                	beqz	a0,10001c2a <h_getpubkey+0x36>
10001c14:	ffe50713          	addi	a4,a0,-2
10001c18:	57f9                	li	a5,-2
10001c1a:	40e7950b          	th.mveqz	a0,a5,a4
10001c1e:	1c05250b          	th.ext	a0,a0,7,0
10001c22:	00001317          	auipc	t1,0x1
10001c26:	95030067          	jr	-1712(t1) # 10002572 <__riscv_restore_0>
10001c2a:	04000793          	li	a5,64
10001c2e:	00f41023          	sh	a5,0(s0)
10001c32:	4501                	li	a0,0
10001c34:	b7fd                	j	10001c22 <h_getpubkey+0x2e>
10001c36:	5579                	li	a0,-2
10001c38:	8082                	ret

10001c3a <h_sm2_sign>:
10001c3a:	00001317          	auipc	t1,0x1
10001c3e:	8fa302e7          	jalr	t0,-1798(t1) # 10002534 <__riscv_save_4>
10001c42:	1141                	addi	sp,sp,-16
10001c44:	c602                	sw	zero,12(sp)
10001c46:	02000713          	li	a4,32
10001c4a:	00b76863          	bltu	a4,a1,10001c5a <h_sm2_sign+0x20>
10001c4e:	5579                	li	a0,-2
10001c50:	0141                	addi	sp,sp,16
10001c52:	00001317          	auipc	t1,0x1
10001c56:	91630067          	jr	-1770(t1) # 10002568 <__riscv_restore_4>
10001c5a:	00054983          	lbu	s3,0(a0)
10001c5e:	4705                	li	a4,1
10001c60:	842a                	mv	s0,a0
10001c62:	8932                	mv	s2,a2
10001c64:	84b6                	mv	s1,a3
10001c66:	02e99d63          	bne	s3,a4,10001ca0 <h_sm2_sign+0x66>
10001c6a:	4701                	li	a4,0
10001c6c:	0074                	addi	a3,sp,12
10001c6e:	02100613          	li	a2,33
10001c72:	00000097          	auipc	ra,0x0
10001c76:	c38080e7          	jalr	-968(ra) # 100018aa <take_password>
10001c7a:	f971                	bnez	a0,10001c4e <h_sm2_sign+0x14>
10001c7c:	46b2                	lw	a3,12(sp)
10001c7e:	864a                	mv	a2,s2
10001c80:	00140593          	addi	a1,s0,1
10001c84:	854e                	mv	a0,s3
10001c86:	fffff097          	auipc	ra,0xfffff
10001c8a:	20c080e7          	jalr	524(ra) # 10000e92 <Invoke_SM2_sign>
10001c8e:	cd11                	beqz	a0,10001caa <h_sm2_sign+0x70>
10001c90:	ffe50713          	addi	a4,a0,-2
10001c94:	57f9                	li	a5,-2
10001c96:	40e7950b          	th.mveqz	a0,a5,a4
10001c9a:	1c05250b          	th.ext	a0,a0,7,0
10001c9e:	bf4d                	j	10001c50 <h_sm2_sign+0x16>
10001ca0:	02100713          	li	a4,33
10001ca4:	fce58ce3          	beq	a1,a4,10001c7c <h_sm2_sign+0x42>
10001ca8:	b75d                	j	10001c4e <h_sm2_sign+0x14>
10001caa:	04000793          	li	a5,64
10001cae:	00f49023          	sh	a5,0(s1)
10001cb2:	4501                	li	a0,0
10001cb4:	bf71                	j	10001c50 <h_sm2_sign+0x16>

10001cb6 <h_selftest>:
10001cb6:	00001317          	auipc	t1,0x1
10001cba:	87e302e7          	jalr	t0,-1922(t1) # 10002534 <__riscv_save_4>
10001cbe:	7135                	addi	sp,sp,-160
10001cc0:	8932                	mv	s2,a2
10001cc2:	89b6                	mv	s3,a3
10001cc4:	10058f63          	beqz	a1,10001de2 <h_selftest+0x12c>
10001cc8:	4709                	li	a4,2
10001cca:	87aa                	mv	a5,a0
10001ccc:	5579                	li	a0,-2
10001cce:	10e59563          	bne	a1,a4,10001dd8 <h_selftest+0x122>
10001cd2:	0007c703          	lbu	a4,0(a5)
10001cd6:	0017c783          	lbu	a5,1(a5)
10001cda:	4401                	li	s0,0
10001cdc:	07a2                	slli	a5,a5,0x8
10001cde:	8f5d                	or	a4,a4,a5
10001ce0:	0722                	slli	a4,a4,0x8
10001ce2:	83a1                	srli	a5,a5,0x8
10001ce4:	8fd9                	or	a5,a5,a4
10001ce6:	3c07b48b          	th.extu	s1,a5,15,0
10001cea:	8b85                	andi	a5,a5,1
10001cec:	c799                	beqz	a5,10001cfa <h_selftest+0x44>
10001cee:	fffff097          	auipc	ra,0xfffff
10001cf2:	298080e7          	jalr	664(ra) # 10000f86 <Invoke_Security_TRNG_SelfTest>
10001cf6:	00a03433          	snez	s0,a0
10001cfa:	0024f793          	andi	a5,s1,2
10001cfe:	cb95                	beqz	a5,10001d32 <h_selftest+0x7c>
10001d00:	10002537          	lui	a0,0x10002
10001d04:	1090                	addi	a2,sp,96
10001d06:	458d                	li	a1,3
10001d08:	3e850513          	addi	a0,a0,1000 # 100023e8 <msg.3>
10001d0c:	fffff097          	auipc	ra,0xfffff
10001d10:	1fe080e7          	jalr	510(ra) # 10000f0a <Invoke_SM3_cal>
10001d14:	ed09                	bnez	a0,10001d2e <h_selftest+0x78>
10001d16:	100025b7          	lui	a1,0x10002
10001d1a:	02000613          	li	a2,32
10001d1e:	3c858593          	addi	a1,a1,968 # 100023c8 <exp.2>
10001d22:	1088                	addi	a0,sp,96
10001d24:	00001097          	auipc	ra,0x1
10001d28:	874080e7          	jalr	-1932(ra) # 10002598 <memcmp>
10001d2c:	c119                	beqz	a0,10001d32 <h_selftest+0x7c>
10001d2e:	00246413          	ori	s0,s0,2
10001d32:	0044f793          	andi	a5,s1,4
10001d36:	cb8d                	beqz	a5,10001d68 <h_selftest+0xb2>
10001d38:	10002537          	lui	a0,0x10002
10001d3c:	4641                	li	a2,16
10001d3e:	108c                	addi	a1,sp,96
10001d40:	3b850513          	addi	a0,a0,952 # 100023b8 <key.1>
10001d44:	fffff097          	auipc	ra,0xfffff
10001d48:	2ac080e7          	jalr	684(ra) # 10000ff0 <Invoke_SM4_KAT>
10001d4c:	ed01                	bnez	a0,10001d64 <h_selftest+0xae>
10001d4e:	100025b7          	lui	a1,0x10002
10001d52:	4641                	li	a2,16
10001d54:	3a858593          	addi	a1,a1,936 # 100023a8 <exp.0>
10001d58:	1088                	addi	a0,sp,96
10001d5a:	00001097          	auipc	ra,0x1
10001d5e:	83e080e7          	jalr	-1986(ra) # 10002598 <memcmp>
10001d62:	c119                	beqz	a0,10001d68 <h_selftest+0xb2>
10001d64:	00446413          	ori	s0,s0,4
10001d68:	88a1                	andi	s1,s1,8
10001d6a:	c8b9                	beqz	s1,10001dc0 <h_selftest+0x10a>
10001d6c:	02000613          	li	a2,32
10001d70:	4581                	li	a1,0
10001d72:	850a                	mv	a0,sp
10001d74:	00001097          	auipc	ra,0x1
10001d78:	864080e7          	jalr	-1948(ra) # 100025d8 <memset>
10001d7c:	4511                	li	a0,4
10001d7e:	fffff097          	auipc	ra,0xfffff
10001d82:	f46080e7          	jalr	-186(ra) # 10000cc4 <Invoke_GenerateKey>
10001d86:	e91d                	bnez	a0,10001dbc <h_selftest+0x106>
10001d88:	100c                	addi	a1,sp,32
10001d8a:	4511                	li	a0,4
10001d8c:	fffff097          	auipc	ra,0xfffff
10001d90:	014080e7          	jalr	20(ra) # 10000da0 <Invoke_GetPubKey>
10001d94:	e505                	bnez	a0,10001dbc <h_selftest+0x106>
10001d96:	4681                	li	a3,0
10001d98:	1090                	addi	a2,sp,96
10001d9a:	858a                	mv	a1,sp
10001d9c:	4511                	li	a0,4
10001d9e:	fffff097          	auipc	ra,0xfffff
10001da2:	0f4080e7          	jalr	244(ra) # 10000e92 <Invoke_SM2_sign>
10001da6:	e919                	bnez	a0,10001dbc <h_selftest+0x106>
10001da8:	04000693          	li	a3,64
10001dac:	1090                	addi	a2,sp,96
10001dae:	858a                	mv	a1,sp
10001db0:	1008                	addi	a0,sp,32
10001db2:	fffff097          	auipc	ra,0xfffff
10001db6:	11c080e7          	jalr	284(ra) # 10000ece <Invoke_SM2_verify>
10001dba:	c119                	beqz	a0,10001dc0 <h_selftest+0x10a>
10001dbc:	00846413          	ori	s0,s0,8
10001dc0:	00090023          	sb	zero,0(s2)
10001dc4:	000900a3          	sb	zero,1(s2)
10001dc8:	00090123          	sb	zero,2(s2)
10001dcc:	008901a3          	sb	s0,3(s2)
10001dd0:	4791                	li	a5,4
10001dd2:	00f99023          	sh	a5,0(s3)
10001dd6:	4501                	li	a0,0
10001dd8:	610d                	addi	sp,sp,160
10001dda:	00000317          	auipc	t1,0x0
10001dde:	78e30067          	jr	1934(t1) # 10002568 <__riscv_restore_4>
10001de2:	64c1                	lui	s1,0x10
10001de4:	14fd                	addi	s1,s1,-1 # ffff <Reset_Handler-0xfff0001>
10001de6:	b721                	j	10001cee <h_selftest+0x38>

10001de8 <h_sm2_verify>:
10001de8:	05f00713          	li	a4,95
10001dec:	00b76963          	bltu	a4,a1,10001dfe <h_sm2_verify+0x16>
10001df0:	5579                	li	a0,-2
10001df2:	8082                	ret
10001df4:	5579                	li	a0,-2
10001df6:	00000317          	auipc	t1,0x0
10001dfa:	77c30067          	jr	1916(t1) # 10002572 <__riscv_restore_0>
10001dfe:	00000317          	auipc	t1,0x0
10001e02:	750302e7          	jalr	t0,1872(t1) # 1000254e <__riscv_save_0>
10001e06:	84b2                	mv	s1,a2
10001e08:	8436                	mv	s0,a3
10001e0a:	06050613          	addi	a2,a0,96
10001e0e:	fa058693          	addi	a3,a1,-96
10001e12:	04050593          	addi	a1,a0,64
10001e16:	fffff097          	auipc	ra,0xfffff
10001e1a:	0b8080e7          	jalr	184(ra) # 10000ece <Invoke_SM2_verify>
10001e1e:	57f9                	li	a5,-2
10001e20:	fcf50ae3          	beq	a0,a5,10001df4 <h_sm2_verify+0xc>
10001e24:	00153513          	seqz	a0,a0
10001e28:	00a48023          	sb	a0,0(s1)
10001e2c:	4785                	li	a5,1
10001e2e:	00f41023          	sh	a5,0(s0)
10001e32:	4501                	li	a0,0
10001e34:	b7c9                	j	10001df6 <h_sm2_verify+0xe>

10001e36 <h_sm2_dec>:
10001e36:	00000317          	auipc	t1,0x0
10001e3a:	6fe302e7          	jalr	t0,1790(t1) # 10002534 <__riscv_save_4>
10001e3e:	1101                	addi	sp,sp,-32
10001e40:	ce02                	sw	zero,28(sp)
10001e42:	478d                	li	a5,3
10001e44:	00b7e863          	bltu	a5,a1,10001e54 <h_sm2_dec+0x1e>
10001e48:	5579                	li	a0,-2
10001e4a:	6105                	addi	sp,sp,32
10001e4c:	00000317          	auipc	t1,0x0
10001e50:	71c30067          	jr	1820(t1) # 10002568 <__riscv_restore_4>
10001e54:	00354403          	lbu	s0,3(a0)
10001e58:	00254803          	lbu	a6,2(a0)
10001e5c:	89b2                	mv	s3,a2
10001e5e:	0422                	slli	s0,s0,0x8
10001e60:	01046833          	or	a6,s0,a6
10001e64:	0822                	slli	a6,a6,0x8
10001e66:	8021                	srli	s0,s0,0x8
10001e68:	01046433          	or	s0,s0,a6
10001e6c:	3c04340b          	th.extu	s0,s0,15,0
10001e70:	06440613          	addi	a2,s0,100
10001e74:	00054a03          	lbu	s4,0(a0)
10001e78:	00154783          	lbu	a5,1(a0)
10001e7c:	84aa                	mv	s1,a0
10001e7e:	872e                	mv	a4,a1
10001e80:	8936                	mv	s2,a3
10001e82:	00c5e463          	bltu	a1,a2,10001e8a <h_sm2_dec+0x54>
10001e86:	020a0963          	beqz	s4,10001eb8 <h_sm2_dec+0x82>
10001e8a:	ffc70613          	addi	a2,a4,-4
10001e8e:	48f2                	lw	a7,28(sp)
10001e90:	20000813          	li	a6,512
10001e94:	8722                	mv	a4,s0
10001e96:	86ce                	mv	a3,s3
10001e98:	00448593          	addi	a1,s1,4
10001e9c:	8552                	mv	a0,s4
10001e9e:	fffff097          	auipc	ra,0xfffff
10001ea2:	1c4080e7          	jalr	452(ra) # 10001062 <Invoke_SM2_decryptForward>
10001ea6:	c51d                	beqz	a0,10001ed4 <h_sm2_dec+0x9e>
10001ea8:	ffe50713          	addi	a4,a0,-2
10001eac:	57f9                	li	a5,-2
10001eae:	40e7950b          	th.mveqz	a0,a5,a4
10001eb2:	1c05250b          	th.ext	a0,a0,7,0
10001eb6:	bf51                	j	10001e4a <h_sm2_dec+0x14>
10001eb8:	4705                	li	a4,1
10001eba:	0874                	addi	a3,sp,28
10001ebc:	3c06360b          	th.extu	a2,a2,15,0
10001ec0:	c63e                	sw	a5,12(sp)
10001ec2:	00000097          	auipc	ra,0x0
10001ec6:	9e8080e7          	jalr	-1560(ra) # 100018aa <take_password>
10001eca:	fd3d                	bnez	a0,10001e48 <h_sm2_dec+0x12>
10001ecc:	47b2                	lw	a5,12(sp)
10001ece:	06040613          	addi	a2,s0,96
10001ed2:	bf75                	j	10001e8e <h_sm2_dec+0x58>
10001ed4:	00891023          	sh	s0,0(s2)
10001ed8:	4501                	li	a0,0
10001eda:	bf85                	j	10001e4a <h_sm2_dec+0x14>

10001edc <h_sm2_enc>:
10001edc:	fbe58793          	addi	a5,a1,-66
10001ee0:	3c07b78b          	th.extu	a5,a5,15,0
10001ee4:	0fe00713          	li	a4,254
10001ee8:	06f76163          	bltu	a4,a5,10001f4a <h_sm2_enc+0x6e>
10001eec:	00000317          	auipc	t1,0x0
10001ef0:	662302e7          	jalr	t0,1634(t1) # 1000254e <__riscv_save_0>
10001ef4:	00054783          	lbu	a5,0(a0)
10001ef8:	84b6                	mv	s1,a3
10001efa:	882a                	mv	a6,a0
10001efc:	00e7f6b3          	and	a3,a5,a4
10001f00:	08000713          	li	a4,128
10001f04:	5579                	li	a0,-2
10001f06:	02e69963          	bne	a3,a4,10001f38 <h_sm2_enc+0x5c>
10001f0a:	842e                	mv	s0,a1
10001f0c:	86b2                	mv	a3,a2
10001f0e:	8b85                	andi	a5,a5,1
10001f10:	fbf58613          	addi	a2,a1,-65
10001f14:	20000713          	li	a4,512
10001f18:	04180593          	addi	a1,a6,65
10001f1c:	00180513          	addi	a0,a6,1
10001f20:	fffff097          	auipc	ra,0xfffff
10001f24:	f3a080e7          	jalr	-198(ra) # 10000e5a <Invoke_SM2_encrypt>
10001f28:	cd01                	beqz	a0,10001f40 <h_sm2_enc+0x64>
10001f2a:	ffe50713          	addi	a4,a0,-2
10001f2e:	57f9                	li	a5,-2
10001f30:	40e7950b          	th.mveqz	a0,a5,a4
10001f34:	1c05250b          	th.ext	a0,a0,7,0
10001f38:	00000317          	auipc	t1,0x0
10001f3c:	63a30067          	jr	1594(t1) # 10002572 <__riscv_restore_0>
10001f40:	047d                	addi	s0,s0,31
10001f42:	00849023          	sh	s0,0(s1)
10001f46:	4501                	li	a0,0
10001f48:	bfc5                	j	10001f38 <h_sm2_enc+0x5c>
10001f4a:	5579                	li	a0,-2
10001f4c:	8082                	ret

10001f4e <h_key_destroy>:
10001f4e:	00000317          	auipc	t1,0x0
10001f52:	600302e7          	jalr	t0,1536(t1) # 1000254e <__riscv_save_0>
10001f56:	1141                	addi	sp,sp,-16
10001f58:	4705                	li	a4,1
10001f5a:	00069023          	sh	zero,0(a3)
10001f5e:	863a                	mv	a2,a4
10001f60:	0074                	addi	a3,sp,12
10001f62:	842a                	mv	s0,a0
10001f64:	00000097          	auipc	ra,0x0
10001f68:	946080e7          	jalr	-1722(ra) # 100018aa <take_password>
10001f6c:	e505                	bnez	a0,10001f94 <h_key_destroy+0x46>
10001f6e:	45b2                	lw	a1,12(sp)
10001f70:	00044503          	lbu	a0,0(s0)
10001f74:	fffff097          	auipc	ra,0xfffff
10001f78:	df4080e7          	jalr	-524(ra) # 10000d68 <Invoke_DestroyKey>
10001f7c:	ffe50713          	addi	a4,a0,-2
10001f80:	57f9                	li	a5,-2
10001f82:	40e7950b          	th.mveqz	a0,a5,a4
10001f86:	1c05250b          	th.ext	a0,a0,7,0
10001f8a:	0141                	addi	sp,sp,16
10001f8c:	00000317          	auipc	t1,0x0
10001f90:	5e630067          	jr	1510(t1) # 10002572 <__riscv_restore_0>
10001f94:	5579                	li	a0,-2
10001f96:	bfd5                	j	10001f8a <h_key_destroy+0x3c>

10001f98 <h_key_load>:
10001f98:	00000317          	auipc	t1,0x0
10001f9c:	5b6302e7          	jalr	t0,1462(t1) # 1000254e <__riscv_save_0>
10001fa0:	1141                	addi	sp,sp,-16
10001fa2:	4705                	li	a4,1
10001fa4:	00069023          	sh	zero,0(a3)
10001fa8:	863a                	mv	a2,a4
10001faa:	0074                	addi	a3,sp,12
10001fac:	842a                	mv	s0,a0
10001fae:	00000097          	auipc	ra,0x0
10001fb2:	8fc080e7          	jalr	-1796(ra) # 100018aa <take_password>
10001fb6:	e505                	bnez	a0,10001fde <h_key_load+0x46>
10001fb8:	45b2                	lw	a1,12(sp)
10001fba:	00044503          	lbu	a0,0(s0)
10001fbe:	fffff097          	auipc	ra,0xfffff
10001fc2:	d72080e7          	jalr	-654(ra) # 10000d30 <Invoke_Load_sram_otp>
10001fc6:	ffe50713          	addi	a4,a0,-2
10001fca:	57f9                	li	a5,-2
10001fcc:	40e7950b          	th.mveqz	a0,a5,a4
10001fd0:	1c05250b          	th.ext	a0,a0,7,0
10001fd4:	0141                	addi	sp,sp,16
10001fd6:	00000317          	auipc	t1,0x0
10001fda:	59c30067          	jr	1436(t1) # 10002572 <__riscv_restore_0>
10001fde:	5579                	li	a0,-2
10001fe0:	bfd5                	j	10001fd4 <h_key_load+0x3c>

10001fe2 <h_key_store>:
10001fe2:	00000317          	auipc	t1,0x0
10001fe6:	56c302e7          	jalr	t0,1388(t1) # 1000254e <__riscv_save_0>
10001fea:	1141                	addi	sp,sp,-16
10001fec:	4705                	li	a4,1
10001fee:	00069023          	sh	zero,0(a3)
10001ff2:	863a                	mv	a2,a4
10001ff4:	0074                	addi	a3,sp,12
10001ff6:	842a                	mv	s0,a0
10001ff8:	00000097          	auipc	ra,0x0
10001ffc:	8b2080e7          	jalr	-1870(ra) # 100018aa <take_password>
10002000:	e505                	bnez	a0,10002028 <h_key_store+0x46>
10002002:	45b2                	lw	a1,12(sp)
10002004:	00044503          	lbu	a0,0(s0)
10002008:	fffff097          	auipc	ra,0xfffff
1000200c:	cf0080e7          	jalr	-784(ra) # 10000cf8 <Invoke_StoreKey>
10002010:	ffe50713          	addi	a4,a0,-2
10002014:	57f9                	li	a5,-2
10002016:	40e7950b          	th.mveqz	a0,a5,a4
1000201a:	1c05250b          	th.ext	a0,a0,7,0
1000201e:	0141                	addi	sp,sp,16
10002020:	00000317          	auipc	t1,0x0
10002024:	55230067          	jr	1362(t1) # 10002572 <__riscv_restore_0>
10002028:	5579                	li	a0,-2
1000202a:	bfd5                	j	1000201e <h_key_store+0x3c>

1000202c <h_load_pubkey>:
1000202c:	00000317          	auipc	t1,0x0
10002030:	522302e7          	jalr	t0,1314(t1) # 1000254e <__riscv_save_0>
10002034:	00069023          	sh	zero,0(a3)
10002038:	fffff097          	auipc	ra,0xfffff
1000203c:	ff2080e7          	jalr	-14(ra) # 1000102a <Invoke_LoadPublicKeySized>
10002040:	ffe50713          	addi	a4,a0,-2
10002044:	57f9                	li	a5,-2
10002046:	40e7950b          	th.mveqz	a0,a5,a4
1000204a:	1c05250b          	th.ext	a0,a0,7,0
1000204e:	00000317          	auipc	t1,0x0
10002052:	52430067          	jr	1316(t1) # 10002572 <__riscv_restore_0>

10002056 <h_key_import>:
10002056:	00069023          	sh	zero,0(a3)
1000205a:	4709                	li	a4,2
1000205c:	00b76463          	bltu	a4,a1,10002064 <h_key_import+0xe>
10002060:	5579                	li	a0,-2
10002062:	8082                	ret
10002064:	00000317          	auipc	t1,0x0
10002068:	4ea302e7          	jalr	t0,1258(t1) # 1000254e <__riscv_save_0>
1000206c:	00054703          	lbu	a4,0(a0)
10002070:	00254603          	lbu	a2,2(a0)
10002074:	1101                	addi	sp,sp,-32
10002076:	00350793          	addi	a5,a0,3
1000207a:	00154883          	lbu	a7,1(a0)
1000207e:	c43a                	sw	a4,8(sp)
10002080:	cc32                	sw	a2,24(sp)
10002082:	176d                	addi	a4,a4,-5
10002084:	c83e                	sw	a5,16(sp)
10002086:	08000613          	li	a2,128
1000208a:	07000793          	li	a5,112
1000208e:	40e7960b          	th.mveqz	a2,a5,a4
10002092:	ca32                	sw	a2,20(sp)
10002094:	c646                	sw	a7,12(sp)
10002096:	ce02                	sw	zero,28(sp)
10002098:	4705                	li	a4,1
1000209a:	060d                	addi	a2,a2,3
1000209c:	03176563          	bltu	a4,a7,100020c6 <h_key_import+0x70>
100020a0:	0874                	addi	a3,sp,28
100020a2:	00000097          	auipc	ra,0x0
100020a6:	808080e7          	jalr	-2040(ra) # 100018aa <take_password>
100020aa:	e105                	bnez	a0,100020ca <h_key_import+0x74>
100020ac:	0028                	addi	a0,sp,8
100020ae:	fffff097          	auipc	ra,0xfffff
100020b2:	d6c080e7          	jalr	-660(ra) # 10000e1a <Invoke_ImportKey>
100020b6:	ffe50713          	addi	a4,a0,-2
100020ba:	57f9                	li	a5,-2
100020bc:	40e7950b          	th.mveqz	a0,a5,a4
100020c0:	1c05250b          	th.ext	a0,a0,7,0
100020c4:	a021                	j	100020cc <h_key_import+0x76>
100020c6:	fec583e3          	beq	a1,a2,100020ac <h_key_import+0x56>
100020ca:	5579                	li	a0,-2
100020cc:	6105                	addi	sp,sp,32
100020ce:	00000317          	auipc	t1,0x0
100020d2:	4a430067          	jr	1188(t1) # 10002572 <__riscv_restore_0>

100020d6 <h_sm4_export>:
100020d6:	00000317          	auipc	t1,0x0
100020da:	478302e7          	jalr	t0,1144(t1) # 1000254e <__riscv_save_0>
100020de:	1101                	addi	sp,sp,-32
100020e0:	20000713          	li	a4,512
100020e4:	ca3a                	sw	a4,20(sp)
100020e6:	ce02                	sw	zero,28(sp)
100020e8:	c832                	sw	a2,16(sp)
100020ea:	4705                	li	a4,1
100020ec:	00b76963          	bltu	a4,a1,100020fe <h_sm4_export+0x28>
100020f0:	5479                	li	s0,-2
100020f2:	8522                	mv	a0,s0
100020f4:	6105                	addi	sp,sp,32
100020f6:	00000317          	auipc	t1,0x0
100020fa:	47c30067          	jr	1148(t1) # 10002572 <__riscv_restore_0>
100020fe:	00054703          	lbu	a4,0(a0)
10002102:	00154783          	lbu	a5,1(a0)
10002106:	84b6                	mv	s1,a3
10002108:	c63a                	sw	a4,12(sp)
1000210a:	1779                	addi	a4,a4,-2
1000210c:	00173713          	seqz	a4,a4
10002110:	0874                	addi	a3,sp,28
10002112:	4609                	li	a2,2
10002114:	cc3e                	sw	a5,24(sp)
10002116:	fffff097          	auipc	ra,0xfffff
1000211a:	794080e7          	jalr	1940(ra) # 100018aa <take_password>
1000211e:	842a                	mv	s0,a0
10002120:	f961                	bnez	a0,100020f0 <h_sm4_export+0x1a>
10002122:	0068                	addi	a0,sp,12
10002124:	fffff097          	auipc	ra,0xfffff
10002128:	cb8080e7          	jalr	-840(ra) # 10000ddc <Invoke_ExportKey>
1000212c:	c909                	beqz	a0,1000213e <h_sm4_export+0x68>
1000212e:	ffe50713          	addi	a4,a0,-2
10002132:	57f9                	li	a5,-2
10002134:	40e7950b          	th.mveqz	a0,a5,a4
10002138:	1c05240b          	th.ext	s0,a0,7,0
1000213c:	bf5d                	j	100020f2 <h_sm4_export+0x1c>
1000213e:	4732                	lw	a4,12(sp)
10002140:	07000693          	li	a3,112
10002144:	08000793          	li	a5,128
10002148:	ffb70613          	addi	a2,a4,-5
1000214c:	40c6978b          	th.mveqz	a5,a3,a2
10002150:	1779                	addi	a4,a4,-2
10002152:	40e6978b          	th.mveqz	a5,a3,a4
10002156:	00f49023          	sh	a5,0(s1)
1000215a:	bf61                	j	100020f2 <h_sm4_export+0x1c>

1000215c <h_check_password>:
1000215c:	00000317          	auipc	t1,0x0
10002160:	3f2302e7          	jalr	t0,1010(t1) # 1000254e <__riscv_save_0>
10002164:	7179                	addi	sp,sp,-48
10002166:	842a                	mv	s0,a0
10002168:	84ae                	mv	s1,a1
1000216a:	02100613          	li	a2,33
1000216e:	4581                	li	a1,0
10002170:	0068                	addi	a0,sp,12
10002172:	8936                	mv	s2,a3
10002174:	00000097          	auipc	ra,0x0
10002178:	464080e7          	jalr	1124(ra) # 100025d8 <memset>
1000217c:	8522                	mv	a0,s0
1000217e:	00091023          	sh	zero,0(s2)
10002182:	4685                	li	a3,1
10002184:	0070                	addi	a2,sp,12
10002186:	85a6                	mv	a1,s1
10002188:	fffff097          	auipc	ra,0xfffff
1000218c:	5a8080e7          	jalr	1448(ra) # 10001730 <copy_password>
10002190:	5479                	li	s0,-2
10002192:	e115                	bnez	a0,100021b6 <h_check_password+0x5a>
10002194:	0068                	addi	a0,sp,12
10002196:	fffff097          	auipc	ra,0xfffff
1000219a:	afa080e7          	jalr	-1286(ra) # 10000c90 <Invoke_Check_password>
1000219e:	ffe50713          	addi	a4,a0,-2
100021a2:	57f9                	li	a5,-2
100021a4:	40e7950b          	th.mveqz	a0,a5,a4
100021a8:	1c05240b          	th.ext	s0,a0,7,0
100021ac:	0068                	addi	a0,sp,12
100021ae:	fffff097          	auipc	ra,0xfffff
100021b2:	54a080e7          	jalr	1354(ra) # 100016f8 <clear_password>
100021b6:	8522                	mv	a0,s0
100021b8:	6145                	addi	sp,sp,48
100021ba:	00000317          	auipc	t1,0x0
100021be:	3b830067          	jr	952(t1) # 10002572 <__riscv_restore_0>

100021c2 <h_auth>:
100021c2:	00000317          	auipc	t1,0x0
100021c6:	38c302e7          	jalr	t0,908(t1) # 1000254e <__riscv_save_0>
100021ca:	7179                	addi	sp,sp,-48
100021cc:	842a                	mv	s0,a0
100021ce:	84ae                	mv	s1,a1
100021d0:	02100613          	li	a2,33
100021d4:	4581                	li	a1,0
100021d6:	0068                	addi	a0,sp,12
100021d8:	8936                	mv	s2,a3
100021da:	00000097          	auipc	ra,0x0
100021de:	3fe080e7          	jalr	1022(ra) # 100025d8 <memset>
100021e2:	4685                	li	a3,1
100021e4:	00091023          	sh	zero,0(s2)
100021e8:	0070                	addi	a2,sp,12
100021ea:	85a6                	mv	a1,s1
100021ec:	8522                	mv	a0,s0
100021ee:	fffff097          	auipc	ra,0xfffff
100021f2:	542080e7          	jalr	1346(ra) # 10001730 <copy_password>
100021f6:	cd01                	beqz	a0,1000220e <h_auth+0x4c>
100021f8:	0068                	addi	a0,sp,12
100021fa:	fffff097          	auipc	ra,0xfffff
100021fe:	4fe080e7          	jalr	1278(ra) # 100016f8 <clear_password>
10002202:	5579                	li	a0,-2
10002204:	6145                	addi	sp,sp,48
10002206:	00000317          	auipc	t1,0x0
1000220a:	36c30067          	jr	876(t1) # 10002572 <__riscv_restore_0>
1000220e:	0068                	addi	a0,sp,12
10002210:	fffff097          	auipc	ra,0xfffff
10002214:	a80080e7          	jalr	-1408(ra) # 10000c90 <Invoke_Check_password>
10002218:	842a                	mv	s0,a0
1000221a:	0068                	addi	a0,sp,12
1000221c:	fffff097          	auipc	ra,0xfffff
10002220:	4dc080e7          	jalr	1244(ra) # 100016f8 <clear_password>
10002224:	ffe40713          	addi	a4,s0,-2
10002228:	57f9                	li	a5,-2
1000222a:	40e7940b          	th.mveqz	s0,a5,a4
1000222e:	1c04250b          	th.ext	a0,s0,7,0
10002232:	bfc9                	j	10002204 <h_auth+0x42>

10002234 <h_set_password>:
10002234:	00000317          	auipc	t1,0x0
10002238:	31a302e7          	jalr	t0,794(t1) # 1000254e <__riscv_save_0>
1000223c:	7179                	addi	sp,sp,-48
1000223e:	842a                	mv	s0,a0
10002240:	84ae                	mv	s1,a1
10002242:	02100613          	li	a2,33
10002246:	4581                	li	a1,0
10002248:	0068                	addi	a0,sp,12
1000224a:	8936                	mv	s2,a3
1000224c:	00000097          	auipc	ra,0x0
10002250:	38c080e7          	jalr	908(ra) # 100025d8 <memset>
10002254:	8522                	mv	a0,s0
10002256:	00091023          	sh	zero,0(s2)
1000225a:	4685                	li	a3,1
1000225c:	0070                	addi	a2,sp,12
1000225e:	85a6                	mv	a1,s1
10002260:	fffff097          	auipc	ra,0xfffff
10002264:	4d0080e7          	jalr	1232(ra) # 10001730 <copy_password>
10002268:	5479                	li	s0,-2
1000226a:	e115                	bnez	a0,1000228e <h_set_password+0x5a>
1000226c:	0068                	addi	a0,sp,12
1000226e:	fffff097          	auipc	ra,0xfffff
10002272:	9ee080e7          	jalr	-1554(ra) # 10000c5c <Invoke_Set_password>
10002276:	ffe50713          	addi	a4,a0,-2
1000227a:	57f9                	li	a5,-2
1000227c:	40e7950b          	th.mveqz	a0,a5,a4
10002280:	1c05240b          	th.ext	s0,a0,7,0
10002284:	0068                	addi	a0,sp,12
10002286:	fffff097          	auipc	ra,0xfffff
1000228a:	472080e7          	jalr	1138(ra) # 100016f8 <clear_password>
1000228e:	8522                	mv	a0,s0
10002290:	6145                	addi	sp,sp,48
10002292:	00000317          	auipc	t1,0x0
10002296:	2e030067          	jr	736(t1) # 10002572 <__riscv_restore_0>

1000229a <h_logout>:
1000229a:	00069023          	sh	zero,0(a3)
1000229e:	4501                	li	a0,0
100022a0:	8082                	ret

100022a2 <crypto_busy_enter>:
100022a2:	10043737          	lui	a4,0x10043
100022a6:	df072783          	lw	a5,-528(a4) # 10042df0 <s_busy_depth>
100022aa:	00178693          	addi	a3,a5,1
100022ae:	ded72823          	sw	a3,-528(a4)
100022b2:	e799                	bnez	a5,100022c0 <crypto_busy_enter+0x1e>
100022b4:	07000513          	li	a0,112
100022b8:	ffffe317          	auipc	t1,0xffffe
100022bc:	10230067          	jr	258(t1) # 100003ba <io_set_pin>
100022c0:	8082                	ret

100022c2 <crypto_busy_exit>:
100022c2:	10043737          	lui	a4,0x10043
100022c6:	df072783          	lw	a5,-528(a4) # 10042df0 <s_busy_depth>
100022ca:	cb99                	beqz	a5,100022e0 <crypto_busy_exit+0x1e>
100022cc:	17fd                	addi	a5,a5,-1
100022ce:	def72823          	sw	a5,-528(a4)
100022d2:	e799                	bnez	a5,100022e0 <crypto_busy_exit+0x1e>
100022d4:	07000513          	li	a0,112
100022d8:	ffffe317          	auipc	t1,0xffffe
100022dc:	e3030067          	jr	-464(t1) # 10000108 <io_clr_pin>
100022e0:	8082                	ret

100022e2 <cmd_bulk_dispatch>:
100022e2:	00000317          	auipc	t1,0x0
100022e6:	26c302e7          	jalr	t0,620(t1) # 1000254e <__riscv_save_0>
100022ea:	00020737          	lui	a4,0x20
100022ee:	fffff097          	auipc	ra,0xfffff
100022f2:	4a6080e7          	jalr	1190(ra) # 10001794 <sm4_crypt_common>
100022f6:	842a                	mv	s0,a0
100022f8:	10043537          	lui	a0,0x10043
100022fc:	dcc50513          	addi	a0,a0,-564 # 10042dcc <s_req_pwd>
10002300:	fffff097          	auipc	ra,0xfffff
10002304:	3f8080e7          	jalr	1016(ra) # 100016f8 <clear_password>
10002308:	8522                	mv	a0,s0
1000230a:	00000317          	auipc	t1,0x0
1000230e:	26830067          	jr	616(t1) # 10002572 <__riscv_restore_0>

10002312 <cmd_sm3_bulk_dispatch>:
10002312:	000207b7          	lui	a5,0x20
10002316:	02b7ec63          	bltu	a5,a1,1000234e <cmd_sm3_bulk_dispatch+0x3c>
1000231a:	00000317          	auipc	t1,0x0
1000231e:	234302e7          	jalr	t0,564(t1) # 1000254e <__riscv_save_0>
10002322:	8436                	mv	s0,a3
10002324:	fffff097          	auipc	ra,0xfffff
10002328:	be6080e7          	jalr	-1050(ra) # 10000f0a <Invoke_SM3_cal>
1000232c:	cd01                	beqz	a0,10002344 <cmd_sm3_bulk_dispatch+0x32>
1000232e:	ffe50713          	addi	a4,a0,-2
10002332:	57f9                	li	a5,-2
10002334:	40e7950b          	th.mveqz	a0,a5,a4
10002338:	1c05250b          	th.ext	a0,a0,7,0
1000233c:	00000317          	auipc	t1,0x0
10002340:	23630067          	jr	566(t1) # 10002572 <__riscv_restore_0>
10002344:	02000793          	li	a5,32
10002348:	c01c                	sw	a5,0(s0)
1000234a:	4501                	li	a0,0
1000234c:	bfc5                	j	1000233c <cmd_sm3_bulk_dispatch+0x2a>
1000234e:	5579                	li	a0,-2
10002350:	8082                	ret

10002352 <cmd_dispatch>:
10002352:	00000317          	auipc	t1,0x0
10002356:	1fc302e7          	jalr	t0,508(t1) # 1000254e <__riscv_save_0>
1000235a:	10002837          	lui	a6,0x10002
1000235e:	88aa                	mv	a7,a0
10002360:	4781                	li	a5,0
10002362:	852e                	mv	a0,a1
10002364:	3ec80813          	addi	a6,a6,1004 # 100023ec <s_cmd_table>
10002368:	85b2                	mv	a1,a2
1000236a:	8636                	mv	a2,a3
1000236c:	86ba                	mv	a3,a4
1000236e:	4765                	li	a4,25
10002370:	86f84e0b          	th.lrbu	t3,a6,a5,3
10002374:	06f8130b          	th.addsl	t1,a6,a5,3
10002378:	031e1363          	bne	t3,a7,1000239e <cmd_dispatch+0x4c>
1000237c:	00432783          	lw	a5,4(t1)
10002380:	9782                	jalr	a5
10002382:	842a                	mv	s0,a0
10002384:	10043537          	lui	a0,0x10043
10002388:	dcc50513          	addi	a0,a0,-564 # 10042dcc <s_req_pwd>
1000238c:	fffff097          	auipc	ra,0xfffff
10002390:	36c080e7          	jalr	876(ra) # 100016f8 <clear_password>
10002394:	8522                	mv	a0,s0
10002396:	00000317          	auipc	t1,0x0
1000239a:	1dc30067          	jr	476(t1) # 10002572 <__riscv_restore_0>
1000239e:	0785                	addi	a5,a5,1 # 20001 <Reset_Handler-0xffdffff>
100023a0:	fce798e3          	bne	a5,a4,10002370 <cmd_dispatch+0x1e>
100023a4:	4409                	li	s0,2
100023a6:	b7fd                	j	10002394 <cmd_dispatch+0x42>

100023a8 <exp.0>:
100023a8:	1e68 34df 06d2 5e96 b386 4fe9 6e53 4642     h..4...^...OSnBF

100023b8 <key.1>:
100023b8:	2301 6745 ab89 efcd dcfe 98ba 5476 1032     .#Eg........vT2.

100023c8 <exp.2>:
100023c8:	c766 f4f0 ee62 d9ed f2d1 6bd4 10dc e2e4     f...b......k....
100023d8:	6741 87c4 f25c a2f7 7d29 2ba0 4b8f e0a8     Ag..\...)}.+.K..

100023e8 <msg.3>:
100023e8:	6261 0063                                   abc.

100023ec <s_cmd_table>:
100023ec:	0001 0000 170a 1000 0002 0000 21c2 1000     .............!..
100023fc:	0003 0000 229a 1000 0004 0000 1712 1000     ....."..........
1000240c:	0005 0000 2234 1000 0006 0000 215c 1000     ....4"......\!..
1000241c:	0010 0000 1a70 1000 0011 0000 1aa6 1000     ....p...........
1000242c:	0012 0000 1bf4 1000 0013 0000 20d6 1000     ............. ..
1000243c:	0014 0000 2056 1000 0015 0000 202c 1000     ....V ......, ..
1000244c:	0016 0000 1fe2 1000 0017 0000 1f98 1000     ................
1000245c:	0018 0000 1f4e 1000 0020 0000 186e 1000     ....N... ...n...
1000246c:	0021 0000 1a66 1000 0022 0000 1a5c 1000     !...f..."...\...
1000247c:	0023 0000 1edc 1000 0024 0000 1e36 1000     #.......$...6...
1000248c:	0030 0000 1c3a 1000 0031 0000 1de8 1000     0...:...1.......
1000249c:	0050 0000 1cb6 1000 0060 0000 1bac 1000     P.......`.......
100024ac:	007e 0000 1ade 1000                         ~.......

100024b4 <no3_uart_poll_init>:
100024b4:	872a                	mv	a4,a0
100024b6:	c135                	beqz	a0,1000251a <no3_uart_poll_init+0x66>
100024b8:	411c                	lw	a5,0(a0)
100024ba:	400a16b7          	lui	a3,0x400a1
100024be:	4505                	li	a0,1
100024c0:	04d79e63          	bne	a5,a3,1000251c <no3_uart_poll_init+0x68>
100024c4:	400a86b7          	lui	a3,0x400a8
100024c8:	c0068693          	addi	a3,a3,-1024 # 400a7c00 <__global_pointer$+0x2ff6f400>
100024cc:	20000613          	li	a2,512
100024d0:	c290                	sw	a2,0(a3)
100024d2:	ca90                	sw	a2,16(a3)
100024d4:	10000613          	li	a2,256
100024d8:	ca90                	sw	a2,16(a3)
100024da:	c290                	sw	a2,0(a3)
100024dc:	56fd                	li	a3,-1
100024de:	d794                	sw	a3,40(a5)
100024e0:	47d4                	lw	a3,12(a5)
100024e2:	4501                	li	a0,0
100024e4:	0806e693          	ori	a3,a3,128
100024e8:	c7d4                	sw	a3,12(a5)
100024ea:	4354                	lw	a3,4(a4)
100024ec:	c794                	sw	a3,8(a5)
100024ee:	47d4                	lw	a3,12(a5)
100024f0:	f7f6f693          	andi	a3,a3,-129
100024f4:	c7d4                	sw	a3,12(a5)
100024f6:	469d                	li	a3,7
100024f8:	cfd4                	sw	a3,28(a5)
100024fa:	4714                	lw	a3,8(a4)
100024fc:	1456b60b          	th.extu	a2,a3,5,5
10002500:	0626                	slli	a2,a2,0x9
10002502:	8afd                	andi	a3,a3,31
10002504:	8ed1                	or	a3,a3,a2
10002506:	0206e693          	ori	a3,a3,32
1000250a:	c7d4                	sw	a3,12(a5)
1000250c:	5b14                	lw	a3,48(a4)
1000250e:	cf94                	sw	a3,24(a5)
10002510:	02000793          	li	a5,32
10002514:	d71c                	sw	a5,40(a4)
10002516:	d75c                	sw	a5,44(a4)
10002518:	8082                	ret
1000251a:	4505                	li	a0,1
1000251c:	8082                	ret

1000251e <__riscv_save_12>:
1000251e:	7139                	addi	sp,sp,-64
10002520:	4301                	li	t1,0
10002522:	c66e                	sw	s11,12(sp)
10002524:	a019                	j	1000252a <__riscv_save_10+0x4>

10002526 <__riscv_save_10>:
10002526:	7139                	addi	sp,sp,-64
10002528:	5341                	li	t1,-16
1000252a:	c86a                	sw	s10,16(sp)
1000252c:	ca66                	sw	s9,20(sp)
1000252e:	cc62                	sw	s8,24(sp)
10002530:	ce5e                	sw	s7,28(sp)
10002532:	a019                	j	10002538 <__riscv_save_4+0x4>

10002534 <__riscv_save_4>:
10002534:	7139                	addi	sp,sp,-64
10002536:	5301                	li	t1,-32
10002538:	d05a                	sw	s6,32(sp)
1000253a:	d256                	sw	s5,36(sp)
1000253c:	d452                	sw	s4,40(sp)
1000253e:	d64e                	sw	s3,44(sp)
10002540:	d84a                	sw	s2,48(sp)
10002542:	da26                	sw	s1,52(sp)
10002544:	dc22                	sw	s0,56(sp)
10002546:	de06                	sw	ra,60(sp)
10002548:	40610133          	sub	sp,sp,t1
1000254c:	8282                	jr	t0

1000254e <__riscv_save_0>:
1000254e:	1141                	addi	sp,sp,-16
10002550:	c04a                	sw	s2,0(sp)
10002552:	c226                	sw	s1,4(sp)
10002554:	c422                	sw	s0,8(sp)
10002556:	c606                	sw	ra,12(sp)
10002558:	8282                	jr	t0

1000255a <__riscv_restore_12>:
1000255a:	4db2                	lw	s11,12(sp)
1000255c:	0141                	addi	sp,sp,16

1000255e <__riscv_restore_10>:
1000255e:	4d02                	lw	s10,0(sp)
10002560:	4c92                	lw	s9,4(sp)
10002562:	4c22                	lw	s8,8(sp)
10002564:	4bb2                	lw	s7,12(sp)
10002566:	0141                	addi	sp,sp,16

10002568 <__riscv_restore_4>:
10002568:	4b02                	lw	s6,0(sp)
1000256a:	4a92                	lw	s5,4(sp)
1000256c:	4a22                	lw	s4,8(sp)
1000256e:	49b2                	lw	s3,12(sp)
10002570:	0141                	addi	sp,sp,16

10002572 <__riscv_restore_0>:
10002572:	4902                	lw	s2,0(sp)
10002574:	4492                	lw	s1,4(sp)
10002576:	4422                	lw	s0,8(sp)
10002578:	40b2                	lw	ra,12(sp)
1000257a:	0141                	addi	sp,sp,16
1000257c:	8082                	ret

1000257e <memchr>:
1000257e:	0ff5f593          	zext.b	a1,a1
10002582:	962a                	add	a2,a2,a0
10002584:	00c51463          	bne	a0,a2,1000258c <memchr+0xe>
10002588:	4501                	li	a0,0
1000258a:	8082                	ret
1000258c:	00054783          	lbu	a5,0(a0)
10002590:	feb78de3          	beq	a5,a1,1000258a <memchr+0xc>
10002594:	0505                	addi	a0,a0,1
10002596:	b7fd                	j	10002584 <memchr+0x6>

10002598 <memcmp>:
10002598:	4701                	li	a4,0
1000259a:	00e61463          	bne	a2,a4,100025a2 <memcmp+0xa>
1000259e:	4501                	li	a0,0
100025a0:	8082                	ret
100025a2:	00e507b3          	add	a5,a0,a4
100025a6:	0705                	addi	a4,a4,1 # 20001 <Reset_Handler-0xffdffff>
100025a8:	00e586b3          	add	a3,a1,a4
100025ac:	0007c783          	lbu	a5,0(a5)
100025b0:	fff6c683          	lbu	a3,-1(a3)
100025b4:	fed783e3          	beq	a5,a3,1000259a <memcmp+0x2>
100025b8:	40d78533          	sub	a0,a5,a3
100025bc:	8082                	ret
100025be:	0000                	unimp

100025c0 <memcpy>:
100025c0:	832a                	mv	t1,a0
100025c2:	ca09                	beqz	a2,100025d4 <memcpy+0x14>
100025c4:	00058383          	lb	t2,0(a1)
100025c8:	00730023          	sb	t2,0(t1)
100025cc:	167d                	addi	a2,a2,-1
100025ce:	0305                	addi	t1,t1,1
100025d0:	0585                	addi	a1,a1,1
100025d2:	fa6d                	bnez	a2,100025c4 <memcpy+0x4>
100025d4:	8082                	ret
100025d6:	0000                	unimp

100025d8 <memset>:
100025d8:	832a                	mv	t1,a0
100025da:	c611                	beqz	a2,100025e6 <memset+0xe>
100025dc:	00b30023          	sb	a1,0(t1)
100025e0:	167d                	addi	a2,a2,-1
100025e2:	0305                	addi	t1,t1,1
100025e4:	fe65                	bnez	a2,100025dc <memset+0x4>
100025e6:	8082                	ret
100025e8:	0000                	unimp

100025ea <per_func_enable>:
100025ea:	00555793          	srli	a5,a0,0x5
100025ee:	06b7958b          	th.addsl	a1,a5,a1,3
100025f2:	400617b7          	lui	a5,0x40061
100025f6:	04b7958b          	th.addsl	a1,a5,a1,2
100025fa:	0805a703          	lw	a4,128(a1)
100025fe:	4785                	li	a5,1
10002600:	00a79533          	sll	a0,a5,a0
10002604:	8d59                	or	a0,a0,a4
10002606:	08a5a023          	sw	a0,128(a1)
1000260a:	8082                	ret
1000260c:	0000                	unimp
1000260e:	0000                	unimp
