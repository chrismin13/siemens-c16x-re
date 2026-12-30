// cam_ex_ctrl_task @ 0bd33e  (94 bytes)

/* Task 0x39 (exhaust cam event): mode, disp, pos_ctrl, adapt, drift, hold_learn, PWM, overlap,
   deadtime (0xCC94/0xCD82; S75 match 0c0db4) */

void cam_ex_ctrl_task(void)

{
  char cVar1;
  
  cVar1 = v_cam_ex_struct;
  if (cVar1 == '\0') {
    v_cam_param_ptr = 0xcd82;
    v_cam_struct_ptr = 0xcc94;
    cam_ctrl_mode(0x6ef2);
    cam_park_disp_calc();
    cam_pos_ctrl(0x6f24);
    cam_adapt(0x6ea6);
    cam_drift_meas(0x6ed2);
    cam_hold_adapt_learn();
    cam_pwm_output(0x6f8e);
    cam_overlap_calc();
    if (c_cam_dt_meas_en != '\0') {
      cam_deadtime_meas(0x6f4c);
    }
  }
  return;
}


/* ---- disassembly ----
0bd33e  movb RL4,0xcc94
0bd342  cmpb RL4,#0x0
0bd344  jmpr cc_NE,0x0bd39a
0bd346  mov r4,#0xcd82
0bd34a  mov 0xcdaa,r4
0bd34e  mov r5,#0xcc94
0bd352  mov 0xcdac,r5
0bd356  mov r12,#0x6ef2
0bd35a  calls 0x0b98e2
0bd35e  calls 0x0bcf58
0bd362  mov r12,#0x6f24
0bd366  calls 0x0ba1f6
0bd36a  mov r12,#0x6ea6
0bd36e  calls 0x0b8e5e
0bd372  mov r12,#0x6ed2
0bd376  calls 0x0b94c4
0bd37a  calls 0x0b937a
0bd37e  mov r12,#0x6f8e
0bd382  calls 0x0bc2b2
0bd386  calls 0x0bcd42
0bd38a  movb RL4,0x2253
0bd38e  cmpb RL4,#0x0
0bd390  jmpr cc_EQ,0x0bd39a
0bd392  mov r12,#0x6f4c
0bd396  calls 0x0bb5f0
0bd39a  LAB_0bd39a: rets
*/
