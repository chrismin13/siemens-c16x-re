// cam_in_evt_handler @ 0bfc0e  (102 bytes)

/* event 6 (CC13 intake cam ISR): decode edge (0bf876) and enqueue tasks 0x7C and 0x7E */

void cam_in_evt_handler(void)

{
  cam_in_edge_decode();
  (&v_sched_q2)[v_sched_q2_wr] = 0x7c;
  v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
  if (v_sched_q2_wr == v_sched_q2_rd) {
    v_sys_flags = v_sys_flags | 0x800;
    v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
  }
  (&v_sched_q2)[v_sched_q2_wr] = 0x7e;
  v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
  if (v_sched_q2_wr == v_sched_q2_rd) {
    v_sys_flags = v_sys_flags | 0x800;
    v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
  }
  return;
}


/* ---- disassembly ----
0bfc0e  calls 0x0bf876
0bfc12  movb RL1,#0x7c
0bfc16  movbz r12,0xce10
0bfc1a  movb [r12+#0xce53],RL1
0bfc1e  movb RL2,0xce10
0bfc22  addb RL2,#0x1
0bfc24  andb RL2,#0x3f
0bfc28  movb 0xce10,RL2
0bfc2c  cmpb RL2,0xce0f
0bfc30  jmpr cc_NE,0x0bfc42
0bfc32  bset 0xfd96.0xb
0bfc34  movb RL3,0xce0f
0bfc38  addb RL3,#0x1
0bfc3a  andb RL3,#0x3f
0bfc3e  movb 0xce0f,RL3
0bfc42  LAB_0bfc42: movb RL1,#0x7e
0bfc46  movbz r12,0xce10
0bfc4a  movb [r12+#0xce53],RL1
0bfc4e  movb RL2,0xce10
0bfc52  addb RL2,#0x1
0bfc54  andb RL2,#0x3f
0bfc58  movb 0xce10,RL2
0bfc5c  cmpb RL2,0xce0f
0bfc60  jmpr cc_NE,0x0bfc72
0bfc62  bset 0xfd96.0xb
0bfc64  movb RL3,0xce0f
0bfc68  addb RL3,#0x1
0bfc6a  andb RL3,#0x3f
0bfc6e  movb 0xce0f,RL3
0bfc72  LAB_0bfc72: rets
*/
