// io_fpump_kl15_on @ 0ac768  (54 bytes)

/* KL15 on hook: sets 0xFD2E.13 (KL15 on), clears 0xFD2E.12, queues Q1 task 0x44 (0ac876) for 1.0 s
   prime */

void io_fpump_kl15_on(void)

{
  ushort uVar1;
  
  uVar1 = v_thst_fpump_flags;
  v_thst_fpump_flags = uVar1 & 0xefff;
  uVar1 = v_thst_fpump_flags;
  v_thst_fpump_flags = uVar1 | 0x2000;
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
0ac768  bclr 0xfd2e.0xc
0ac76a  bset 0xfd2e.0xd
0ac76c  movb RL4,#0x44
0ac770  movbz r5,0xf431
0ac774  movb [r5+#0xf436],RL4
0ac778  movb RL4,0xf431
0ac77c  addb RL4,#0x1
0ac77e  andb RL4,#0x1f
0ac782  movb 0xf431,RL4
0ac786  cmpb RL4,0xf430
0ac78a  jmpr cc_NE,0x0ac79c
0ac78c  bset 0xfd96.0x6
0ac78e  movb RL5,0xf430
0ac792  addb RL5,#0x1
0ac794  andb RL5,#0x1f
0ac798  movb 0xf430,RL5
0ac79c  LAB_0ac79c: rets
*/
