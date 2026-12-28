// sys_queue_task_39 @ 0d5634  (58 bytes)

/* End of 10 ms timer 8 (0xF600, pointer 0x92DFC): queues task 0x39 (warning lamp control 0d54d4) in
   the slow queue 0xCE93 and starts the timer again with 25, so every 250 ms. First started in
   0dcd76 */

void sys_queue_task_39(void)

{
  (&v_sched_q3)[v_sched_q3_wr] = 0x39;
  v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
  if (v_sched_q3_wr == v_sched_q3_rd) {
    v_sys_flags = v_sys_flags | 0x1000;
    v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
  }
  DAT_00f600 = 0x19;
  return;
}


/* ---- disassembly ----
0d5634  movb RL1,#0x39
0d5638  movbz r12,0xce12
0d563c  movb [r12+#0xce93],RL1
0d5640  movb RL2,0xce12
0d5644  addb RL2,#0x1
0d5646  andb RL2,#0x3f
0d564a  movb 0xce12,RL2
0d564e  cmpb RL2,0xce11
0d5652  jmpr cc_NE,0x0d5664
0d5654  bset 0xfd96.0xc
0d5656  movb RL3,0xce11
0d565a  addb RL3,#0x1
0d565c  andb RL3,#0x3f
0d5660  movb 0xce11,RL3
0d5664  LAB_0d5664: mov r12,#0x19
0d5668  mov 0xf600,r12
0d566c  rets
*/
