// idle_vbatt_tmr_cb @ 0c850c  (56 bytes)

/* 1 s timer slot 1 callback (0x92ED4, started by 0d5062): reloads 0xF66C = 1 s and queues task 0x1D
   (0c8544) into Q3 */

void idle_vbatt_tmr_cb(void)

{
  DAT_00f66c = 1;
  (&v_sched_q3)[v_sched_q3_wr] = 0x1d;
  v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
  if (v_sched_q3_wr == v_sched_q3_rd) {
    v_sys_flags = v_sys_flags | 0x1000;
    v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
  }
  return;
}


/* ---- disassembly ----
0c850c  mov r12,#0x1
0c850e  mov 0xf66c,r12
0c8512  movb RL1,#0x1d
0c8516  movbz r13,0xce12
0c851a  movb [r13+#0xce93],RL1
0c851e  movb RL2,0xce12
0c8522  addb RL2,#0x1
0c8524  andb RL2,#0x3f
0c8528  movb 0xce12,RL2
0c852c  cmpb RL2,0xce11
0c8530  jmpr cc_NE,0x0c8542
0c8532  bset 0xfd96.0xc
0c8534  movb RL3,0xce11
0c8538  addb RL3,#0x1
0c853a  andb RL3,#0x3f
0c853e  movb 0xce11,RL3
0c8542  LAB_0c8542: rets
*/
