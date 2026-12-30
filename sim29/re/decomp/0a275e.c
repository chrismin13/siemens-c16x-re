// kwp_selftest_tmr3_cb @ 0a275e  (50 bytes)

/* 1 s soft-timer 3 callback (0xF832): pushes task 0x4C (0a2790, KWP self-test 1 s poller) onto Q3
    */

void kwp_selftest_tmr3_cb(void)

{
  ushort uVar1;
  
  *(undefined1 *)((uint3)DAT_00f435 + 0xf4d6) = 0x4c;
  DAT_00f435 = DAT_00f435 + 1 & 0x1f;
  if (DAT_00f435 == v_sched_q3_head) {
    uVar1 = DAT_00fd96;
    DAT_00fd96 = uVar1 | 0x100;
    v_sched_q3_head = v_sched_q3_head + 1 & 0x1f;
  }
  return;
}


/* ---- disassembly ----
0a275e  movb RL4,#0x4c
0a2762  movbz r5,0xf435
0a2766  movb [r5+#0xf4d6],RL4
0a276a  movb RL4,0xf435
0a276e  addb RL4,#0x1
0a2770  andb RL4,#0x1f
0a2774  movb 0xf435,RL4
0a2778  cmpb RL4,0xf434
0a277c  jmpr cc_NE,0x0a278e
0a277e  bset 0xfd96.0x8
0a2780  movb RL5,0xf434
0a2784  addb RL5,#0x1
0a2786  andb RL5,#0x1f
0a278a  movb 0xf434,RL5
0a278e  LAB_0a278e: rets
*/
