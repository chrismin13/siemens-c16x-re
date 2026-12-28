// can_isotp_timeout_cb @ 0994a2  (50 bytes)

/* 10 ms soft-timer 11 callback: queue task 0x4A (Q3) */

void can_isotp_timeout_cb(void)

{
  (&v_sched_q3)[v_sched_q3_wr] = 0x4a;
  v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
  if (v_sched_q3_wr == v_sched_q3_rd) {
    v_sys_flags = v_sys_flags | 0x1000;
    v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
  }
  return;
}


/* ---- disassembly ----
0994a2  movb RL1,#0x4a
0994a6  movbz r12,0xce12
0994aa  movb [r12+#0xce93],RL1
0994ae  movb RL2,0xce12
0994b2  addb RL2,#0x1
0994b4  andb RL2,#0x3f
0994b8  movb 0xce12,RL2
0994bc  cmpb RL2,0xce11
0994c0  jmpr cc_NE,0x0994d2
0994c2  bset 0xfd96.0xc
0994c4  movb RL3,0xce11
0994c8  addb RL3,#0x1
0994ca  andb RL3,#0x3f
0994ce  movb 0xce11,RL3
0994d2  LAB_0994d2: rets
*/
