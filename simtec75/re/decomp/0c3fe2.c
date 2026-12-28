// lam_o2h_rear_start @ 0c3fe2  (64 bytes)

/* eng_state_machine start hook: set rear O2 heater (B1S2) state F56E=1 and queue task 0x05 */

void lam_o2h_rear_start(void)

{
  DAT_00f62a = 5;
  (&v_sched_q3)[v_sched_q3_wr] = 5;
  v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
  if (v_sched_q3_wr == v_sched_q3_rd) {
    v_sys_flags = v_sys_flags | 0x1000;
    v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
  }
  v_o2h_rear_state = 1;
  v_o2h_rear_heat_tmr = 0;
  return;
}


/* ---- disassembly ----
0c3fe2  mov r12,#0x5
0c3fe4  mov 0xf62a,r12
0c3fe8  movb RL1,#0x5
0c3fea  movbz r13,0xce12
0c3fee  movb [r13+#0xce93],RL1
0c3ff2  movb RL2,0xce12
0c3ff6  addb RL2,#0x1
0c3ff8  andb RL2,#0x3f
0c3ffc  movb 0xce12,RL2
0c4000  cmpb RL2,0xce11
0c4004  jmpr cc_NE,0x0c4016
0c4006  bset 0xfd96.0xc
0c4008  movb RL3,0xce11
0c400c  addb RL3,#0x1
0c400e  andb RL3,#0x3f
0c4012  movb 0xce11,RL3
0c4016  LAB_0c4016: mov r12,#0x1
0c4018  mov 0xf56e,r12
0c401c  movb 0xf571,0xff1c
0c4020  rets
*/
