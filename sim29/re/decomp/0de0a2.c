// sys_evt09_cam_exhaust @ 0de0a2  (54 bytes)

/* OS event 9 (0x9074E): exhaust cam ISR event; calls 0bcb06, queues Q2 task 0x39 */

void sys_evt09_cam_exhaust(void)

{
  ushort uVar1;
  
  cam_ex_edge_decode();
  *(undefined1 *)((uint3)DAT_00f433 + 0xf456) = 0x39;
  DAT_00f433 = DAT_00f433 + 1 & 0x7f;
  if (DAT_00f433 == v_sched_q2_head) {
    uVar1 = DAT_00fd96;
    DAT_00fd96 = uVar1 | 0x80;
    v_sched_q2_head = v_sched_q2_head + 1 & 0x7f;
  }
  return;
}


/* ---- disassembly ----
0de0a2  calls 0x0bcb06
0de0a6  movb RL4,#0x39
0de0aa  movbz r5,0xf433
0de0ae  movb [r5+#0xf456],RL4
0de0b2  movb RL4,0xf433
0de0b6  addb RL4,#0x1
0de0b8  andb RL4,#0x7f
0de0bc  movb 0xf433,RL4
0de0c0  cmpb RL4,0xf432
0de0c4  jmpr cc_NE,0x0de0d6
0de0c6  bset 0xfd96.0x7
0de0c8  movb RL5,0xf432
0de0cc  addb RL5,#0x1
0de0ce  andb RL5,#0x7f
0de0d2  movb 0xf432,RL5
0de0d6  LAB_0de0d6: rets
*/
