// obd_blink_timer_cb @ 0b6940  (58 bytes)

/* 10 ms timer 0x0D (0xF608): queues task 0x35, re-arms 250 ms */

void obd_blink_timer_cb(void)

{
  (&v_sched_q2)[v_sched_q2_wr] = 0x35;
  v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
  if (v_sched_q2_wr == v_sched_q2_rd) {
    v_sys_flags = v_sys_flags | 0x800;
    v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
  }
  DAT_00f608 = 0x19;
  return;
}


/* ---- disassembly ----
0b6940  movb RL1,#0x35
0b6944  movbz r12,0xce10
0b6948  movb [r12+#0xce53],RL1
0b694c  movb RL2,0xce10
0b6950  addb RL2,#0x1
0b6952  andb RL2,#0x3f
0b6956  movb 0xce10,RL2
0b695a  cmpb RL2,0xce0f
0b695e  jmpr cc_NE,0x0b6970
0b6960  bset 0xfd96.0xb
0b6962  movb RL3,0xce0f
0b6966  addb RL3,#0x1
0b6968  andb RL3,#0x3f
0b696c  movb 0xce0f,RL3
0b6970  LAB_0b6970: mov r12,#0x19
0b6974  mov 0xf608,r12
0b6978  rets
*/
