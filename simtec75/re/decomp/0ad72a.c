// diag_dpid_tx_timer_cb @ 0ad72a  (50 bytes)

/* Called when 10 ms timer 21 (0xF61A, pointer 0x92E30) runs out: puts task 0x4B (send the next data
   frame, diag_dpid_tx) into queue 3 */

void diag_dpid_tx_timer_cb(void)

{
  (&v_sched_q3)[v_sched_q3_wr] = 0x4b;
  v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
  if (v_sched_q3_wr == v_sched_q3_rd) {
    v_sys_flags = v_sys_flags | 0x1000;
    v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
  }
  return;
}


/* ---- disassembly ----
0ad72a  movb RL1,#0x4b
0ad72e  movbz r12,0xce12
0ad732  movb [r12+#0xce93],RL1
0ad736  movb RL2,0xce12
0ad73a  addb RL2,#0x1
0ad73c  andb RL2,#0x3f
0ad740  movb 0xce12,RL2
0ad744  cmpb RL2,0xce11
0ad748  jmpr cc_NE,0x0ad75a
0ad74a  bset 0xfd96.0xc
0ad74c  movb RL3,0xce11
0ad750  addb RL3,#0x1
0ad752  andb RL3,#0x3f
0ad756  movb 0xce11,RL3
0ad75a  LAB_0ad75a: rets
*/
