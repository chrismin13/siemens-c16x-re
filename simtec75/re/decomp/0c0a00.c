// cam_sys_init @ 0c0a00  (182 bytes)

/* master cam phaser subsystem power-on init (structs, diag, targets, PWM, capture) */

void cam_sys_init(void)

{
  cam_init();
  cam_sol_temp_init();
  cam_diag_init();
  cam_flush_init();
  cam_tgt_rate_init();
  cam_tgt_sys_init();
  cam_tgt_default();
  if (v_cam_in_struct == '\0') {
    v_cam_param_ptr = 0xd504;
    v_cam_struct_ptr = 0xd40c;
    cam_adapt_rec_clr();
    cam_struct_select();
    cam_adapt_reset_a();
    cam_drift_pos_init(0x897c);
    cam_pwm_init(0x9c8e);
    cam_hold_adapt_ptr();
    cam_struct_init_a(0x9bb4);
    cam_diag_ptrs_init();
    cam_vel_pos_seed(c_cam_in_park);
  }
  if (v_cam_ex_struct == '\0') {
    v_cam_param_ptr = 0xd638;
    v_cam_struct_ptr = 0xd540;
    cam_adapt_rec_clr();
    cam_struct_select();
    cam_adapt_reset_a();
    cam_drift_pos_init(0x8980);
    cam_pwm_init(0x9c98);
    cam_hold_adapt_ptr();
    cam_struct_init_a(0x9bbc);
    cam_diag_ptrs_init();
    cam_vel_pos_seed(c_cam_ex_park);
  }
  ign_cc3e_clear();
  return;
}


/* ---- disassembly ----
0c0a00  calls 0x0bc1b2
0c0a04  calls 0x0ab43a
0c0a08  calls 0x0bf1fc
0c0a0c  calls 0x0be610
0c0a10  calls 0x0c0e12
0c0a14  calls 0x0c1566
0c0a18  calls 0x0aa950
0c0a1c  movb RL1,0xd40c
0c0a20  jmpr cc_NE,0x0c0a66
0c0a22  mov r12,#0xd504
0c0a26  mov 0xd674,r12
0c0a2a  mov r13,#0xd40c
0c0a2e  mov 0xd676,r13
0c0a32  calls 0x0aa728
0c0a36  calls 0x0bd414
0c0a3a  calls 0x0bc472
0c0a3e  mov r12,#0x897c
0c0a42  calls 0x0aa456
0c0a46  mov r12,#0x9c8e
0c0a4a  calls 0x0c0000
0c0a4e  calls 0x0aa346
0c0a52  mov r12,#0x9bb4
0c0a56  calls 0x0bca82
0c0a5a  calls 0x0be954
0c0a5e  movbz r12,0x104
0c0a62  calls 0x0bf6c8
0c0a66  LAB_0c0a66: movb RL1,0xd540
0c0a6a  jmpr cc_NE,0x0c0ab0
0c0a6c  mov r12,#0xd638
0c0a70  mov 0xd674,r12
0c0a74  mov r13,#0xd540
0c0a78  mov 0xd676,r13
0c0a7c  calls 0x0aa728
0c0a80  calls 0x0bd414
0c0a84  calls 0x0bc472
0c0a88  mov r12,#0x8980
0c0a8c  calls 0x0aa456
0c0a90  mov r12,#0x9c98
0c0a94  calls 0x0c0000
0c0a98  calls 0x0aa346
0c0a9c  mov r12,#0x9bbc
0c0aa0  calls 0x0bca82
0c0aa4  calls 0x0be954
0c0aa8  movbz r12,0x103
0c0aac  calls 0x0bf6c8
0c0ab0  LAB_0c0ab0: calls 0x0dcc2c
0c0ab4  rets
*/
