// idle_overshoot_tmr_cb @ 0c7e7e  (58 bytes)

/* 10 ms timer slot 4 callback (0x92DEC): reloads timer 0xF5F8 = cal 0x70331 (10 = 100 ms) and
   queues task 0x1E (0c7e00) into Q2 */

void idle_overshoot_tmr_cb(void)

{
  DAT_00f5f8 = (ushort)c_idle_overshoot_tmr;
  (&v_sched_q2)[v_sched_q2_wr] = 0x1e;
  v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
  if (v_sched_q2_wr == v_sched_q2_rd) {
    v_sys_flags = v_sys_flags | 0x800;
    v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
  }
  return;
}


/* ---- disassembly ----
0c7e7e  movbz r12,0x331
0c7e82  mov 0xf5f8,r12
0c7e86  movb RL1,#0x1e
0c7e8a  movbz r13,0xce10
0c7e8e  movb [r13+#0xce53],RL1
0c7e92  movb RL2,0xce10
0c7e96  addb RL2,#0x1
0c7e98  andb RL2,#0x3f
0c7e9c  movb 0xce10,RL2
0c7ea0  cmpb RL2,0xce0f
0c7ea4  jmpr cc_NE,0x0c7eb6
0c7ea6  bset 0xfd96.0xb
0c7ea8  movb RL3,0xce0f
0c7eac  addb RL3,#0x1
0c7eae  andb RL3,#0x3f
0c7eb2  movb 0xce0f,RL3
0c7eb6  LAB_0c7eb6: rets
*/
