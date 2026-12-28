// crk_fault_heal_timer_cb @ 0b3018  (50 bytes)

/* timer 0x17 callback: queues task 0x38 (crk_fault_heal_check) */

void crk_fault_heal_timer_cb(void)

{
  (&v_sched_q3)[v_sched_q3_wr] = 0x38;
  v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
  if (v_sched_q3_wr == v_sched_q3_rd) {
    v_sys_flags = v_sys_flags | 0x1000;
    v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
  }
  return;
}


/* ---- disassembly ----
0b3018  movb RL1,#0x38
0b301c  movbz r12,0xce12
0b3020  movb [r12+#0xce93],RL1
0b3024  movb RL2,0xce12
0b3028  addb RL2,#0x1
0b302a  andb RL2,#0x3f
0b302e  movb 0xce12,RL2
0b3032  cmpb RL2,0xce11
0b3036  jmpr cc_NE,0x0b3048
0b3038  bset 0xfd96.0xc
0b303a  movb RL3,0xce11
0b303e  caseD_fb: addb RL3,#0x1
0b3040  andb RL3,#0x3f
0b3044  movb 0xce11,RL3
0b3048  LAB_0b3048: rets
*/
