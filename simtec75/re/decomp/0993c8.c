// can_isotp_stmin_cb @ 0993c8  (50 bytes)

/* 5 ms soft-timer 0 callback (table 0x92DD8): queue task 0x48 (Q3) */

void can_isotp_stmin_cb(void)

{
  (&v_sched_q3)[v_sched_q3_wr] = 0x48;
  v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
  if (v_sched_q3_wr == v_sched_q3_rd) {
    v_sys_flags = v_sys_flags | 0x1000;
    v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
  }
  return;
}


/* ---- disassembly ----
0993c8  movb RL1,#0x48
0993cc  movbz r12,0xce12
0993d0  movb [r12+#0xce93],RL1
0993d4  movb RL2,0xce12
0993d8  addb RL2,#0x1
0993da  andb RL2,#0x3f
0993de  movb 0xce12,RL2
0993e2  cmpb RL2,0xce11
0993e6  jmpr cc_NE,0x0993f8
0993e8  bset 0xfd96.0xc
0993ea  movb RL3,0xce11
0993ee  addb RL3,#0x1
0993f0  andb RL3,#0x3f
0993f4  movb 0xce11,RL3
0993f8  LAB_0993f8: rets
*/
