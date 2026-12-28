// cam_in_ctrl_task @ 0c0d56  (94 bytes)

/* task 0x7C (intake cam event): jitter, vel, mode, pos ctrl, adapt, switch/learn, PWM, overlap */

void cam_in_ctrl_task(void)

{
  if (v_cam_in_struct == '\0') {
    v_cam_param_ptr = 0xd504;
    v_cam_struct_ptr = 0xd40c;
    cam_edge_jitter_det();
    cam_vel_calc();
    cam_ctrl_mode(0x9bb4);
    cam_pos_ctrl(0x9bce);
    cam_adapt(0x9b74);
    cam_drift_meas(0x897c);
    cam_hold_adapt_learn();
    cam_pwm_output(0x9c8e);
    cam_overlap_calc();
    if (c_cam_adapt_rec_en != '\0') {
      cam_adapt_record_update(0x8994);
    }
  }
  return;
}


/* ---- disassembly ----
0c0d56  movb RL1,0xd40c
0c0d5a  jmpr cc_NE,0x0c0db2
0c0d5c  mov r12,#0xd504
0c0d60  mov 0xd674,r12
0c0d64  mov r13,#0xd40c
0c0d68  mov 0xd676,r13
0c0d6c  calls 0x0bfa34
0c0d70  calls 0x0bf702
0c0d74  mov r12,#0x9bb4
0c0d78  calls 0x0bcb90
0c0d7c  mov r12,#0x9bce
0c0d80  calls 0x0bd52a
0c0d84  mov r12,#0x9b74
0c0d88  calls 0x0bc4b0
0c0d8c  mov r12,#0x897c
0c0d90  calls 0x0aa464
0c0d94  calls 0x0aa368
0c0d98  mov r12,#0x9c8e
0c0d9c  calls 0x0c02a2
0c0da0  calls 0x0bfa04
0c0da4  movb RL1,0x480
0c0da8  jmpr cc_EQ,0x0c0db2
0c0daa  mov r12,#0x8994
0c0dae  calls 0x0aa7be
0c0db2  LAB_0c0db2: rets
*/
