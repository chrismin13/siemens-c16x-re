// cam_in_ctrl_task @ 0bd2e0  (94 bytes)

/* Task 0x38 (intake cam event): mode, disp, pos_ctrl, adapt, drift, hold_learn, PWM, overlap,
   deadtime (0xCB7E/0xCC6C; S75 match 0c0d56) */

void cam_in_ctrl_task(void)

{
  char cVar1;
  
  cVar1 = v_cam_in_struct;
  if (cVar1 == '\0') {
    v_cam_param_ptr = 0xcc6c;
    v_cam_struct_ptr = 0xcb7e;
    cam_ctrl_mode(0x6eee);
    cam_park_disp_calc();
    cam_pos_ctrl(0x6f00);
    cam_adapt(0x6e9e);
    cam_drift_meas(0x6ece);
    cam_hold_adapt_learn();
    cam_pwm_output(0x6f7c);
    cam_overlap_calc();
    if (c_cam_dt_meas_en != '\0') {
      cam_deadtime_meas(0x6f48);
    }
  }
  return;
}


/* ---- disassembly ----
0bd2e0  movb RL4,0xcb7e
0bd2e4  cmpb RL4,#0x0
0bd2e6  jmpr cc_NE,0x0bd33c
0bd2e8  mov r4,#0xcc6c
0bd2ec  mov 0xcdaa,r4
0bd2f0  mov r5,#0xcb7e
0bd2f4  mov 0xcdac,r5
0bd2f8  mov r12,#0x6eee
0bd2fc  calls 0x0b98e2
0bd300  calls 0x0bcf58
0bd304  mov r12,#0x6f00
0bd308  calls 0x0ba1f6
0bd30c  mov r12,#0x6e9e
0bd310  calls 0x0b8e5e
0bd314  mov r12,#0x6ece
0bd318  calls 0x0b94c4
0bd31c  calls 0x0b937a
0bd320  mov r12,#0x6f7c
0bd324  calls 0x0bc2b2
0bd328  calls 0x0bcd42
0bd32c  movb RL4,0x2253
0bd330  cmpb RL4,#0x0
0bd332  jmpr cc_EQ,0x0bd33c
0bd334  mov r12,#0x6f48
0bd338  calls 0x0bb5f0
0bd33c  LAB_0bd33c: rets
*/
