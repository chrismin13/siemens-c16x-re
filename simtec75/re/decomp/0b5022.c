// io_gen_lamp_timer_cb @ 0b5022  (50 bytes)

/* 10 ms timer 0x18 (0xF61E) callback: queues task 0x6F */

void io_gen_lamp_timer_cb(void)

{
  (&v_sched_q2)[v_sched_q2_wr] = 0x6f;
  v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
  if (v_sched_q2_wr == v_sched_q2_rd) {
    v_sys_flags = v_sys_flags | 0x800;
    v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
  }
  return;
}


/* ---- disassembly ----
0b5022  movb RL1,#0x6f
0b5026  movbz r12,0xce10
0b502a  movb [r12+#0xce53],RL1
0b502e  movb RL2,0xce10
0b5032  addb RL2,#0x1
0b5034  andb RL2,#0x3f
0b5038  movb 0xce10,RL2
0b503c  cmpb RL2,0xce0f
0b5040  jmpr cc_NE,0x0b5052
0b5042  bset 0xfd96.0xb
0b5044  movb RL3,0xce0f
0b5048  addb RL3,#0x1
0b504a  andb RL3,#0x3f
0b504e  movb 0xce0f,RL3
0b5052  LAB_0b5052: rets
*/
