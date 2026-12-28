// evap_ctrl_enable @ 0ac2fe  (76 bytes)

/* enable purge 0xFD26.7 after run_time > 0xD06A and ECT >= 0x70379 (147 = 62.25 C) */

void evap_ctrl_enable(void)

{
  if ((((v_eng_flags2 & 0x100) == 0) &&
      (!(bool)((byte)v_eng_flags & 1 | (byte)((v_eng_flags & 2) >> 1)))) &&
     (DAT_00d06a < v_run_time_100ms)) {
    if (v_ect < c_evap_ect_min) {
      v_evap_flags = v_evap_flags & 0xfe7f;
      v_evap_phase = 0;
      v_evap_state = 0;
      v_mon_faults_c = v_mon_faults_c | 2;
      return;
    }
    if ((v_mon_faults_c & 2) != 0) {
      v_evap_phase = 2;
      v_evap_state = 1;
      v_mon_faults_c = v_mon_faults_c & 0xfffd;
      v_evap_flags = v_evap_flags & 0x3fff;
    }
    v_evap_flags = v_evap_flags | 0x80;
    return;
  }
  v_evap_flags = v_evap_flags & 0xff7f;
  return;
}


/* ---- disassembly ----
0ac2fe  jb 0xfdc2.0x8,0x0ac312
0ac302  bcmp 0xfdbe.0x0,0xfdbe.0x1
0ac306  jmpr cc_V,0x0ac312
0ac308  mov r12,0xe742
0ac30c  cmp r12,0xd06a
0ac310  jmpr cc_UGT,0x0ac316
0ac312  LAB_0ac312: bclr 0xfd26.0x7
0ac314  rets
0ac316  LAB_0ac316: movb RL1,0xcb55
0ac31a  cmpb RL1,0x379
0ac31e  jmpr cc_NC,0x0ac330
0ac320  bclr 0xfd26.0x7
0ac322  bclr 0xfd26.0x8
0ac324  mov 0xd05e,0xff1c
0ac328  mov 0xd01e,0xff1c
0ac32c  bset 0xfd28.0x1
0ac32e  rets
0ac330  LAB_0ac330: jnb 0xfd28.0x1,0x0ac346
0ac334  mov r12,#0x2
0ac336  mov 0xd05e,r12
0ac33a  mov r13,#0x1
0ac33c  mov 0xd01e,r13
0ac340  bclr 0xfd28.0x1
0ac342  bclr 0xfd26.0xe
0ac344  bclr 0xfd26.0xf
0ac346  LAB_0ac346: bset 0xfd26.0x7
0ac348  rets
*/
