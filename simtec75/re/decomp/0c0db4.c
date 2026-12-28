// cam_ex_ctrl_task @ 0c0db4  (94 bytes)

/* task 0x7D (exhaust cam event): jitter, vel, mode, pos ctrl, adapt, switch/learn, PWM, overlap */

void cam_ex_ctrl_task(void)

{
  if (v_cam_ex_struct == '\0') {
    v_cam_param_ptr = 0xd638;
    v_cam_struct_ptr = 0xd540;
    cam_edge_jitter_det();
    cam_vel_calc();
    cam_ctrl_mode(0x9bbc);
    cam_pos_ctrl(0x9bfc);
    cam_adapt(0x9b7c);
    cam_drift_meas(0x8980);
    cam_hold_adapt_learn();
    cam_pwm_output(0x9c98);
    cam_overlap_calc();
    if (c_cam_adapt_rec_en != '\0') {
      cam_adapt_record_update(0x8998);
    }
  }
  return;
}


/* ---- disassembly ----
0c0db4  movb RL1,0xd540
0c0db8  jmpr cc_NE,0x0c0e10
0c0dba  mov r12,#0xd638
0c0dbe  mov 0xd674,r12
0c0dc2  mov r13,#0xd540
0c0dc6  mov 0xd676,r13
0c0dca  calls 0x0bfa34
0c0dce  calls 0x0bf702
0c0dd2  mov r12,#0x9bbc
0c0dd6  calls 0x0bcb90
0c0dda  mov r12,#0x9bfc
0c0dde  calls 0x0bd52a
0c0de2  mov r12,#0x9b7c
0c0de6  calls 0x0bc4b0
0c0dea  mov r12,#0x8980
0c0dee  calls 0x0aa464
0c0df2  calls 0x0aa368
0c0df6  mov r12,#0x9c98
0c0dfa  calls 0x0c02a2
0c0dfe  calls 0x0bfa04
0c0e02  movb RL1,0x480
0c0e06  jmpr cc_EQ,0x0c0e10
0c0e08  mov r12,#0x8998
0c0e0c  calls 0x0aa7be
0c0e10  LAB_0c0e10: rets
*/
