// lam_o2h_front_start @ 0c4336  (142 bytes)

/* B1S1 FRONT heater start hook, init volt 0xCA7F -> state 0xD6C8=1, queues task 0x27 */

void lam_o2h_front_start(void)

{
  lib_axis_set_a_u8(0xab1,0x1c,v_ect);
  lib_axis_set_b_u8(0xab8,0x1c,v_iat);
  v_o2h_front_init_temp_idx = lib_split2d_u8((short)&m_o2h_front_init_idx,0x1c);
  lib_axis_set_a_u8(0xaaa,0x1c,v_o2h_front_init_temp_idx);
  v_o2h_front_init_volt = lib_split1d_u8((short)&m_o2h_front_init_volt,0x1c);
  v_o2h_front_state = 1;
  DAT_00f66e = 1;
  v_o2h_front_v_eff = v_o2h_front_init_volt;
  (&v_sched_q3)[v_sched_q3_wr] = 0x27;
  v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
  if (v_sched_q3_wr == v_sched_q3_rd) {
    v_sys_flags = v_sys_flags | 0x1000;
    v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
  }
  return;
}


/* ---- disassembly ----
0c4336  mov r12,#0xab1
0c433a  mov r13,#0x1c
0c433e  movbz r14,0xcb55
0c4342  calls 0x0a3002
0c4346  mov r12,#0xab8
0c434a  mov r13,#0x1c
0c434e  movbz r14,0xcb4f
0c4352  calls 0x0a3058
0c4356  mov r12,#0x33c9
0c435a  mov r13,#0x1c
0c435e  calls 0x0a31d8
0c4362  movb 0xca7e,RL4
0c4366  mov r12,#0xaaa
0c436a  mov r13,#0x1c
0c436e  movbz r14,RL4
0c4370  calls 0x0a3002
0c4374  mov r12,#0x38dd
0c4378  mov r13,#0x1c
0c437c  calls 0x0a3168
0c4380  movb 0xca7f,RL4
0c4384  movb 0xd6cc,RL4
0c4388  mov r12,#0x1
0c438a  mov 0xd6c8,r12
0c438e  mov 0xf66e,r12
0c4392  movb RL1,#0x27
0c4396  movbz r13,0xce12
0c439a  movb [r13+#0xce93],RL1
0c439e  movb RL2,0xce12
0c43a2  addb RL2,#0x1
0c43a4  andb RL2,#0x3f
0c43a8  movb 0xce12,RL2
0c43ac  cmpb RL2,0xce11
0c43b0  jmpr cc_NE,0x0c43c2
0c43b2  bset 0xfd96.0xc
0c43b4  movb RL3,0xce11
0c43b8  addb RL3,#0x1
0c43ba  andb RL3,#0x3f
0c43be  movb 0xce11,RL3
0c43c2  LAB_0c43c2: rets
*/
