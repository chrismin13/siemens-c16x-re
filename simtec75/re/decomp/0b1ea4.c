// sys_queue_task55 @ 0b1ea4  (50 bytes)

/* push task 0x55 on prio-2 queue 0xCE93 (overflow -> FD96.12) */

void sys_queue_task55(void)

{
  (&v_sched_q3)[v_sched_q3_wr] = 0x55;
  v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
  if (v_sched_q3_wr == v_sched_q3_rd) {
    v_sys_flags = v_sys_flags | 0x1000;
    v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
  }
  return;
}


/* ---- disassembly ----
0b1ea4  movb RL1,#0x55
0b1ea8  movbz r12,0xce12
0b1eac  movb [r12+#0xce93],RL1
0b1eb0  movb RL2,0xce12
0b1eb4  addb RL2,#0x1
0b1eb6  andb RL2,#0x3f
0b1eba  movb 0xce12,RL2
0b1ebe  cmpb RL2,0xce11
0b1ec2  jmpr cc_NE,0x0b1ed4
0b1ec4  bset 0xfd96.0xc
0b1ec6  movb RL3,0xce11
0b1eca  addb RL3,#0x1
0b1ecc  andb RL3,#0x3f
0b1ed0  movb 0xce11,RL3
0b1ed4  LAB_0b1ed4: rets
*/
