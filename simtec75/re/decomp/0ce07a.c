// sens_pedal_diag_swtmr @ 0ce07a  (58 bytes)

/* 10 ms soft-timer 9 callback: reloads 0xF602 (cal 0x7033A=1) and queues task 0x40
   (sens_pedal_diag) on Q2 */

void sens_pedal_diag_swtmr(void)

{
  DAT_00f602 = (ushort)c_ped_diag_period;
  (&v_sched_q2)[v_sched_q2_wr] = 0x40;
  v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
  if (v_sched_q2_wr == v_sched_q2_rd) {
    v_sys_flags = v_sys_flags | 0x800;
    v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
  }
  return;
}


/* ---- disassembly ----
0ce07a  movbz r12,0x33a
0ce07e  mov 0xf602,r12
0ce082  movb RL1,#0x40
0ce086  movbz r13,0xce10
0ce08a  movb [r13+#0xce53],RL1
0ce08e  movb RL2,0xce10
0ce092  addb RL2,#0x1
0ce094  andb RL2,#0x3f
0ce098  movb 0xce10,RL2
0ce09c  cmpb RL2,0xce0f
0ce0a0  jmpr cc_NE,0x0ce0b2
0ce0a2  bset 0xfd96.0xb
0ce0a4  movb RL3,0xce0f
0ce0a8  addb RL3,#0x1
0ce0aa  andb RL3,#0x3f
0ce0ae  movb 0xce0f,RL3
0ce0b2  LAB_0ce0b2: rets
*/
