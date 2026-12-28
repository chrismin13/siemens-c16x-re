// obd_immo_tmr_cb @ 0db586  (56 bytes)

/* End of 100 ms timer 12 (pointer 92e74): queues the immobiliser fault check 0x54 and starts the
   timer again with 2, so it runs every 200 ms */

void obd_immo_tmr_cb(void)

{
  (&v_sched_q3)[v_sched_q3_wr] = 0x54;
  v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
  if (v_sched_q3_wr == v_sched_q3_rd) {
    v_sys_flags = v_sys_flags | 0x1000;
    v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
  }
  DAT_00f63c = 2;
  return;
}


/* ---- disassembly ----
0db586  movb RL1,#0x54
0db58a  movbz r12,0xce12
0db58e  movb [r12+#0xce93],RL1
0db592  movb RL2,0xce12
0db596  addb RL2,#0x1
0db598  andb RL2,#0x3f
0db59c  movb 0xce12,RL2
0db5a0  cmpb RL2,0xce11
0db5a4  jmpr cc_NE,0x0db5b6
0db5a6  bset 0xfd96.0xc
0db5a8  movb RL3,0xce11
0db5ac  addb RL3,#0x1
0db5ae  andb RL3,#0x3f
0db5b2  movb 0xce11,RL3
0db5b6  LAB_0db5b6: mov r12,#0x2
0db5b8  mov 0xf63c,r12
0db5bc  rets
*/
