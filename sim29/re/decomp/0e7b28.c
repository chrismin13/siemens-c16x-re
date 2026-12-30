// sys_wdm_answer_1 @ 0e7b28  (240 bytes)
// decompile failed: Exception while decompiling 0e7b28: process: timeout

/* ---- disassembly ----
0e7b28  mov r4,r12
0e7b2a  mov r1,0xff1c
0e7b2e  jmpr cc_NE,0x0e7c14
0e7b30  jmpr cc_EQ,0x0e7b36
0e7b32  jmpa cc_UC,0x0e7c14
0e7b36  LAB_0e7b36: mov r1,0xff1e
0e7b3a  jmpr cc_EQ,0x0e7c14
0e7b3c  jmpr cc_NE,0x0e7b42
0e7b3e  jmpa cc_UC,0x0e7c14
0e7b42  LAB_0e7b42: mov r1,r12
0e7b44  cmp r1,r12
0e7b46  mov r5,0xff10
0e7b4a  and r5,#0x1f
0e7b4e  addb RL1,RL5
0e7b50  cmp r1,r12
0e7b52  mov r5,0xff10
0e7b56  and r5,#0x1f
0e7b5a  addb RH1,RL5
0e7b5c  mov r2,r12
0e7b5e  or r2,#0x3c5a
0e7b62  jmpr cc_V,0x0e7c14
0e7b64  jmpr cc_C,0x0e7c14
0e7b66  jmpr cc_EQ,0x0e7c14
0e7b68  jb r2.0xf,0x0e7b72
0e7b6c  jmpr cc_N,0x0e7c14
0e7b6e  jmpr cc_NN,0x0e7b78
0e7b70  jmpr cc_UC,0x0e7c14
0e7b72  LAB_0e7b72: jmpr cc_NN,0x0e7c14
0e7b74  jmpr cc_N,0x0e7b78
0e7b76  jmpr cc_UC,0x0e7c14
0e7b78  LAB_0e7b78: cplb RL2
0e7b7a  jmpr cc_C,0x0e7c14
0e7b7c  jmpr cc_V,0x0e7c14
0e7b7e  add r1,r2
0e7b80  mov r13,r1
0e7b82  mov r2,r12
0e7b84  mov r3,r12
0e7b86  jmpr cc_N,0x0e7b8e
0e7b88  ashr r2,#0x3
0e7b8a  jmpr cc_N,0x0e7c14
0e7b8c  jmpr cc_NN,0x0e7b92
0e7b8e  LAB_0e7b8e: ashr r2,r3
0e7b90  jmpr cc_NN,0x0e7c14
0e7b92  LAB_0e7b92: bclr r2.0xe
0e7b94  bclr r2.0xf
0e7b96  jnbs r2.0xf,0x0e7b9c
0e7b9a  jmpr cc_UC,0x0e7c14
0e7b9c  LAB_0e7b9c: jnb r2.0xf,0x0e7c14
0e7ba0  jnbs r2.0xf,0x0e7c14
0e7ba4  bor r2.0xd,r12.0x0
0e7ba8  mov r14,r2
0e7baa  mov r1,r12
0e7bac  mov r3,0xff1e
0e7bb0  movb RL3,RL1
0e7bb2  mov r2,0xff1c
0e7bb6  movb RL2,RH1
0e7bb8  andb RH2,#0x0
0e7bba  addcb RL2,RH2
0e7bbc  jmpr cc_C,0x0e7c14
0e7bbe  addcb RL2,RH3
0e7bc0  addcb RL2,RL3
0e7bc2  mov r3,r12
0e7bc4  and r3,#0xfff
0e7bc8  mov 0xfe0e,r12
0e7bcc  div r3
0e7bce  jmpr cc_NV,0x0e7be4
0e7bd0  mov r1,0xff10
0e7bd4  and r1,#0x1f
0e7bd8  shl r1,#0x5
0e7bda  cmp r3,0xff1c
0e7bde  jmpr cc_NE,0x0e7c14
0e7be0  mov r5,#0x0
0e7be2  jmpr cc_UC,0x0e7bfc
0e7be4  LAB_0e7be4: mov r1,0xff10
0e7be8  and r1,#0x1f
0e7bec  shl r1,#0x5
0e7bee  cmp r3,0xff1c
0e7bf2  jmpr cc_EQ,0x0e7c14
0e7bf4  mov r5,0xfe0e
0e7bf8  add r5,0xfe0c
0e7bfc  LAB_0e7bfc: add r5,r1
0e7bfe  add r5,r2
0e7c00  bclr 0xff10.0x1
0e7c02  subc r5,#0x8000
0e7c06  subc r5,#0x8000
0e7c0a  mov r15,r5
0e7c0c  mov r4,r13
0e7c0e  add r4,r14
0e7c10  add r4,r15
0e7c12  jmpr cc_UC,0x0e7c16
0e7c14  LAB_0e7c14: mov r4,r12
0e7c16  LAB_0e7c16: rets
*/
