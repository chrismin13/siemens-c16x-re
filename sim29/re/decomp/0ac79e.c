// io_fpump_kl15_off @ 0ac79e  (54 bytes)

/* KL15 off hook: sets 0xFD2E.12, clears 0xFD2E.13, queues Q1 task 0x44 (0ac876) to turn off fuel
   pump */

void io_fpump_kl15_off(void)

{
  ushort uVar1;
  
  uVar1 = v_thst_fpump_flags;
  v_thst_fpump_flags = uVar1 | 0x1000;
  uVar1 = v_thst_fpump_flags;
  v_thst_fpump_flags = uVar1 & 0xdfff;
  *(undefined1 *)((uint3)DAT_00f431 + 0xf436) = 0x44;
  DAT_00f431 = DAT_00f431 + 1 & 0x1f;
  if (DAT_00f431 == v_sched_q1_head) {
    uVar1 = DAT_00fd96;
    DAT_00fd96 = uVar1 | 0x40;
    v_sched_q1_head = v_sched_q1_head + 1 & 0x1f;
  }
  return;
}


/* ---- disassembly ----
0ac79e  bset 0xfd2e.0xc
0ac7a0  bclr 0xfd2e.0xd
0ac7a2  movb RL4,#0x44
0ac7a6  movbz r5,0xf431
0ac7aa  movb [r5+#0xf436],RL4
0ac7ae  movb RL4,0xf431
0ac7b2  addb RL4,#0x1
0ac7b4  andb RL4,#0x1f
0ac7b8  movb 0xf431,RL4
0ac7bc  cmpb RL4,0xf430
0ac7c0  jmpr cc_NE,0x0ac7d2
0ac7c2  bset 0xfd96.0x6
0ac7c4  movb RL5,0xf430
0ac7c8  addb RL5,#0x1
0ac7ca  andb RL5,#0x1f
0ac7ce  movb 0xf430,RL5
0ac7d2  LAB_0ac7d2: rets
*/
