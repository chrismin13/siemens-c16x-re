// cam_ex_evt_handler @ 0bfc74  (102 bytes)

/* event 5 (CC14 exhaust cam ISR): decode edge (0bf938) and enqueue tasks 0x7D and 0x7F */

void cam_ex_evt_handler(void)

{
  cam_ex_edge_decode();
  (&v_sched_q2)[v_sched_q2_wr] = 0x7d;
  v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
  if (v_sched_q2_wr == v_sched_q2_rd) {
    v_sys_flags = v_sys_flags | 0x800;
    v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
  }
  (&v_sched_q2)[v_sched_q2_wr] = 0x7f;
  v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
  if (v_sched_q2_wr == v_sched_q2_rd) {
    v_sys_flags = v_sys_flags | 0x800;
    v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
  }
  return;
}


/* ---- disassembly ----
0bfc74  calls 0x0bf938
0bfc78  movb RL1,#0x7d
0bfc7c  movbz r12,0xce10
0bfc80  movb [r12+#0xce53],RL1
0bfc84  movb RL2,0xce10
0bfc88  addb RL2,#0x1
0bfc8a  andb RL2,#0x3f
0bfc8e  movb 0xce10,RL2
0bfc92  cmpb RL2,0xce0f
0bfc96  jmpr cc_NE,0x0bfca8
0bfc98  bset 0xfd96.0xb
0bfc9a  movb RL3,0xce0f
0bfc9e  addb RL3,#0x1
0bfca0  andb RL3,#0x3f
0bfca4  movb 0xce0f,RL3
0bfca8  LAB_0bfca8: movb RL1,#0x7f
0bfcac  movbz r12,0xce10
0bfcb0  movb [r12+#0xce53],RL1
0bfcb4  movb RL2,0xce10
0bfcb8  addb RL2,#0x1
0bfcba  andb RL2,#0x3f
0bfcbe  movb 0xce10,RL2
0bfcc2  cmpb RL2,0xce0f
0bfcc6  jmpr cc_NE,0x0bfcd8
0bfcc8  bset 0xfd96.0xb
0bfcca  movb RL3,0xce0f
0bfcce  addb RL3,#0x1
0bfcd0  andb RL3,#0x3f
0bfcd4  movb 0xce0f,RL3
0bfcd8  LAB_0bfcd8: rets
*/
