// lam_o2h_front_timer_cb @ 0c46b0  (56 bytes)

/* 1 s soft-timer callback (F66E): re-arm F66E=1 and enqueue task 0x27 */

void lam_o2h_front_timer_cb(void)

{
  DAT_00f66e = 1;
  (&v_sched_q3)[v_sched_q3_wr] = 0x27;
  v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
  if (v_sched_q3_wr == v_sched_q3_rd) {
    v_sys_flags = v_sys_flags | 0x1000;
    v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
  }
  return;
}


/* ---- disassembly ----
0c46b0  mov r12,#0x1
0c46b2  mov 0xf66e,r12
0c46b6  movb RL1,#0x27
0c46ba  movbz r13,0xce12
0c46be  movb [r13+#0xce93],RL1
0c46c2  movb RL2,0xce12
0c46c6  addb RL2,#0x1
0c46c8  andb RL2,#0x3f
0c46cc  movb 0xce12,RL2
0c46d0  cmpb RL2,0xce11
0c46d4  jmpr cc_NE,0x0c46e6
0c46d6  bset 0xfd96.0xc
0c46d8  movb RL3,0xce11
0c46dc  addb RL3,#0x1
0c46de  andb RL3,#0x3f
0c46e2  movb 0xce11,RL3
0c46e6  LAB_0c46e6: rets
*/
