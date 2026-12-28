// obd_outdiag_tmr_cb @ 0db2d2  (104 bytes)

/* End of 100 ms timer 13 (pointer 92e78): queues the output checks 0x3B and the warning lamp check
   0x3C and starts the timer again with 2, so both run every 200 ms */

void obd_outdiag_tmr_cb(void)

{
  (&v_sched_q3)[v_sched_q3_wr] = 0x3b;
  v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
  if (v_sched_q3_wr == v_sched_q3_rd) {
    v_sys_flags = v_sys_flags | 0x1000;
    v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
  }
  (&v_sched_q3)[v_sched_q3_wr] = 0x3c;
  v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
  if (v_sched_q3_wr == v_sched_q3_rd) {
    v_sys_flags = v_sys_flags | 0x1000;
    v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
  }
  DAT_00f63e = 2;
  return;
}


/* ---- disassembly ----
0db2d2  movb RL1,#0x3b
0db2d6  movbz r12,0xce12
0db2da  movb [r12+#0xce93],RL1
0db2de  movb RL2,0xce12
0db2e2  addb RL2,#0x1
0db2e4  andb RL2,#0x3f
0db2e8  movb 0xce12,RL2
0db2ec  cmpb RL2,0xce11
0db2f0  jmpr cc_NE,0x0db302
0db2f2  bset 0xfd96.0xc
0db2f4  movb RL3,0xce11
0db2f8  addb RL3,#0x1
0db2fa  andb RL3,#0x3f
0db2fe  movb 0xce11,RL3
0db302  LAB_0db302: movb RL1,#0x3c
0db306  movbz r12,0xce12
0db30a  movb [r12+#0xce93],RL1
0db30e  movb RL2,0xce12
0db312  addb RL2,#0x1
0db314  andb RL2,#0x3f
0db318  movb 0xce12,RL2
0db31c  cmpb RL2,0xce11
0db320  jmpr cc_NE,0x0db332
0db322  bset 0xfd96.0xc
0db324  movb RL3,0xce11
0db328  addb RL3,#0x1
0db32a  andb RL3,#0x3f
0db32e  movb 0xce11,RL3
0db332  LAB_0db332: mov r12,#0x2
0db334  mov 0xf63e,r12
0db338  rets
*/
