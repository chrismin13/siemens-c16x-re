// diag_task_10ms @ 0ad684  (154 bytes)

/* task 0x72 (10 ms): queues task 0x74 (0d90fc) and 0x75 (DPID builder 0b8d00), and 0x4B
   (diag_dpid_tx) when the ring is idle */

void diag_task_10ms(void)

{
  (&v_sched_q2)[v_sched_q2_wr] = 0x74;
  v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
  if (v_sched_q2_wr == v_sched_q2_rd) {
    v_sys_flags = v_sys_flags | 0x800;
    v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
  }
  (&v_sched_q2)[v_sched_q2_wr] = 0x75;
  v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
  if (v_sched_q2_wr == v_sched_q2_rd) {
    v_sys_flags = v_sys_flags | 0x800;
    v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
  }
  if (DAT_00d0d0 == '\x04') {
    (&v_sched_q2)[v_sched_q2_wr] = 0x4b;
    v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
    if (v_sched_q2_wr == v_sched_q2_rd) {
      v_sys_flags = v_sys_flags | 0x800;
      v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
    }
  }
  return;
}


/* ---- disassembly ----
0ad684  movb RL1,#0x74
0ad688  movbz r12,0xce10
0ad68c  movb [r12+#0xce53],RL1
0ad690  movb RL2,0xce10
0ad694  addb RL2,#0x1
0ad696  andb RL2,#0x3f
0ad69a  movb 0xce10,RL2
0ad69e  cmpb RL2,0xce0f
0ad6a2  jmpr cc_NE,0x0ad6b4
0ad6a4  bset 0xfd96.0xb
0ad6a6  movb RL3,0xce0f
0ad6aa  addb RL3,#0x1
0ad6ac  andb RL3,#0x3f
0ad6b0  movb 0xce0f,RL3
0ad6b4  LAB_0ad6b4: movb RL1,#0x75
0ad6b8  movbz r12,0xce10
0ad6bc  movb [r12+#0xce53],RL1
0ad6c0  movb RL2,0xce10
0ad6c4  addb RL2,#0x1
0ad6c6  andb RL2,#0x3f
0ad6ca  movb 0xce10,RL2
0ad6ce  cmpb RL2,0xce0f
0ad6d2  jmpr cc_NE,0x0ad6e4
0ad6d4  bset 0xfd96.0xb
0ad6d6  movb RL3,0xce0f
0ad6da  addb RL3,#0x1
0ad6dc  andb RL3,#0x3f
0ad6e0  movb 0xce0f,RL3
0ad6e4  LAB_0ad6e4: movb RL1,0xd0d0
0ad6e8  cmpb RL1,#0x4
0ad6ea  jmpr cc_NE,0x0ad71c
0ad6ec  movb RL2,#0x4b
0ad6f0  movbz r12,0xce10
0ad6f4  movb [r12+#0xce53],RL2
0ad6f8  movb RL1,0xce10
0ad6fc  addb RL1,#0x1
0ad6fe  andb RL1,#0x3f
0ad702  movb 0xce10,RL1
0ad706  cmpb RL1,0xce0f
0ad70a  jmpr cc_NE,0x0ad71c
0ad70c  bset 0xfd96.0xb
0ad70e  movb RL3,0xce0f
0ad712  addb RL3,#0x1
0ad714  andb RL3,#0x3f
0ad718  movb 0xce0f,RL3
0ad71c  LAB_0ad71c: rets
*/
