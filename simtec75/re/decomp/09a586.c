// sys_wdm_answer_1 @ 09a586  (240 bytes)
// decompile failed: Exception while decompiling 09a586: process: timeout

/* ---- disassembly ----
09a586  mov r4,r12
09a588  mov r1,0xff1c
09a58c  jmpr cc_NE,0x09a672
09a58e  jmpr cc_EQ,0x09a594
09a590  jmpa cc_UC,0x09a672
09a594  LAB_09a594: mov r1,0xff1e
09a598  jmpr cc_EQ,0x09a672
09a59a  jmpr cc_NE,0x09a5a0
09a59c  jmpa cc_UC,0x09a672
09a5a0  LAB_09a5a0: mov r1,r12
09a5a2  cmp r1,r12
09a5a4  mov r5,0xff10
09a5a8  and r5,#0x1f
09a5ac  addb RL1,RL5
09a5ae  cmp r1,r12
09a5b0  mov r5,0xff10
09a5b4  and r5,#0x1f
09a5b8  addb RH1,RL5
09a5ba  mov r2,r12
09a5bc  or r2,#0x3c5a
09a5c0  jmpr cc_V,0x09a672
09a5c2  jmpr cc_C,0x09a672
09a5c4  jmpr cc_EQ,0x09a672
09a5c6  jb r2.0xf,0x09a5d0
09a5ca  jmpr cc_N,0x09a672
09a5cc  jmpr cc_NN,0x09a5d6
09a5ce  jmpr cc_UC,0x09a672
09a5d0  LAB_09a5d0: jmpr cc_NN,0x09a672
09a5d2  jmpr cc_N,0x09a5d6
09a5d4  jmpr cc_UC,0x09a672
09a5d6  LAB_09a5d6: cplb RL2
09a5d8  jmpr cc_C,0x09a672
09a5da  jmpr cc_V,0x09a672
09a5dc  add r1,r2
09a5de  mov r13,r1
09a5e0  mov r2,r12
09a5e2  mov r3,r12
09a5e4  jmpr cc_N,0x09a5ec
09a5e6  ashr r2,#0x3
09a5e8  jmpr cc_N,0x09a672
09a5ea  jmpr cc_NN,0x09a5f0
09a5ec  LAB_09a5ec: ashr r2,r3
09a5ee  jmpr cc_NN,0x09a672
09a5f0  LAB_09a5f0: bclr r2.0xe
09a5f2  bclr r2.0xf
09a5f4  jnbs r2.0xf,0x09a5fa
09a5f8  jmpr cc_UC,0x09a672
09a5fa  LAB_09a5fa: jnb r2.0xf,0x09a672
09a5fe  jnbs r2.0xf,0x09a672
09a602  bor r2.0xd,r12.0x0
09a606  mov r14,r2
09a608  mov r1,r12
09a60a  mov r3,0xff1e
09a60e  movb RL3,RL1
09a610  mov r2,0xff1c
09a614  movb RL2,RH1
09a616  andb RH2,#0x0
09a618  addcb RL2,RH2
09a61a  jmpr cc_C,0x09a672
09a61c  addcb RL2,RH3
09a61e  addcb RL2,RL3
09a620  mov r3,r12
09a622  and r3,#0xfff
09a626  mov 0xfe0e,r12
09a62a  div r3
09a62c  jmpr cc_NV,0x09a642
09a62e  mov r1,0xff10
09a632  and r1,#0x1f
09a636  shl r1,#0x5
09a638  cmp r3,0xff1c
09a63c  jmpr cc_NE,0x09a672
09a63e  mov r5,#0x0
09a640  jmpr cc_UC,0x09a65a
09a642  LAB_09a642: mov r1,0xff10
09a646  and r1,#0x1f
09a64a  shl r1,#0x5
09a64c  cmp r3,0xff1c
09a650  jmpr cc_EQ,0x09a672
09a652  mov r5,0xfe0e
09a656  add r5,0xfe0c
09a65a  LAB_09a65a: add r5,r1
09a65c  add r5,r2
09a65e  bclr 0xff10.0x1
09a660  subc r5,#0x8000
09a664  subc r5,#0x8000
09a668  mov r15,r5
09a66a  mov r4,r13
09a66c  add r4,r14
09a66e  add r4,r15
09a670  jmpr cc_UC,0x09a674
09a672  LAB_09a672: mov r4,r12
09a674  LAB_09a674: rets
*/
