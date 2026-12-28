// lam_o2h_rear_timer_cb @ 0c4300  (54 bytes)

/* 100 ms soft-timer callback (F62A): re-arm F62A=5 and enqueue task 0x05 */

void lam_o2h_rear_timer_cb(void)

{
  DAT_00f62a = 5;
  (&v_sched_q3)[v_sched_q3_wr] = 5;
  v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
  if (v_sched_q3_wr == v_sched_q3_rd) {
    v_sys_flags = v_sys_flags | 0x1000;
    v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
  }
  return;
}


/* ---- disassembly ----
0c4300  mov r12,#0x5
0c4302  mov 0xf62a,r12
0c4306  movb RL1,#0x5
0c4308  movbz r13,0xce12
0c430c  movb [r13+#0xce93],RL1
0c4310  movb RL2,0xce12
0c4314  addb RL2,#0x1
0c4316  andb RL2,#0x3f
0c431a  movb 0xce12,RL2
0c431e  cmpb RL2,0xce11
0c4322  jmpr cc_NE,0x0c4334
0c4324  bset 0xfd96.0xc
0c4326  movb RL3,0xce11
0c432a  addb RL3,#0x1
0c432c  andb RL3,#0x3f
0c4330  movb 0xce11,RL3
0c4334  LAB_0c4334: rets
*/
