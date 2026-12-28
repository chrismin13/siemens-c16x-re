// sys_queue_task_08 @ 0d53a2  (54 bytes)

/* End of 10 ms timer 2 (0xF5F4, pointer 0x92DE4): starts it again with 1 and queues task 8, the
   fuel pump-on counter 0d53d8, so that runs every 10 ms. First started by 0d5380 when the pump
   switches */

void sys_queue_task_08(void)

{
  DAT_00f5f4 = 1;
  (&v_sched_q1)[v_sched_q1_wr] = 8;
  v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
  if (v_sched_q1_wr == v_sched_q1_rd) {
    v_sys_flags = v_sys_flags | 0x400;
    v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
  }
  return;
}


/* ---- disassembly ----
0d53a2  mov r12,#0x1
0d53a4  mov 0xf5f4,r12
0d53a8  movb RL1,#0x8
0d53aa  movbz r13,0xce0e
0d53ae  movb [r13+#0xce13],RL1
0d53b2  movb RL2,0xce0e
0d53b6  addb RL2,#0x1
0d53b8  andb RL2,#0x3f
0d53bc  movb 0xce0e,RL2
0d53c0  cmpb RL2,0xce0d
0d53c4  jmpr cc_NE,0x0d53d6
0d53c6  bset 0xfd96.0xa
0d53c8  movb RL3,0xce0d
0d53cc  addb RL3,#0x1
0d53ce  andb RL3,#0x3f
0d53d2  movb 0xce0d,RL3
0d53d6  LAB_0d53d6: rets
*/
