// cam_sys_stop @ 0c0ac4  (130 bytes)

/* engine-stop master reset for intake and exhaust cam phasers */

void cam_sys_stop(void)

{
  v_cam_seg_cnt = 0;
  v_cam_tick_10ms = 0;
  cam_stop_reset();
  cam_tgt_park_reset();
  cam_tgt_default_b();
  if (v_cam_in_struct == '\0') {
    v_cam_param_ptr = 0xd504;
    v_cam_struct_ptr = 0xd40c;
    cam_adapt_rec_clr_b();
    cam_capture_init();
    cam_adapt_reset_b();
    cam_struct_stop();
    cam_dither_stop_reset();
    cam_diag_stop_reset();
    cam_vel_state_reset(c_cam_in_park);
  }
  if (v_cam_ex_struct == '\0') {
    v_cam_param_ptr = 0xd638;
    v_cam_struct_ptr = 0xd540;
    cam_adapt_rec_clr_b();
    cam_capture_init();
    cam_adapt_reset_b();
    cam_struct_stop();
    cam_dither_stop_reset();
    cam_diag_stop_reset();
    cam_vel_state_reset(c_cam_ex_park);
  }
  return;
}


/* ---- disassembly ----
0c0ac4  movb 0xc968,0xff1c
0c0ac8  mov 0xd67a,0xff1c
0c0acc  calls 0x0bc226
0c0ad0  calls 0x0c1570
0c0ad4  calls 0x0aa96e
0c0ad8  movb RL1,0xd40c
0c0adc  jmpr cc_NE,0x0c0b0e
0c0ade  mov r12,#0xd504
0c0ae2  mov 0xd674,r12
0c0ae6  mov r13,#0xd40c
0c0aea  mov 0xd676,r13
0c0aee  calls 0x0aa738
0c0af2  calls 0x0bd45a
0c0af6  calls 0x0bc48a
0c0afa  calls 0x0bcb2a
0c0afe  calls 0x0c0292
0c0b02  calls 0x0be9e4
0c0b06  movbz r12,0x104
0c0b0a  calls 0x0bf6e0
0c0b0e  LAB_0c0b0e: movb RL1,0xd540
0c0b12  jmpr cc_NE,0x0c0b44
0c0b14  mov r12,#0xd638
0c0b18  mov 0xd674,r12
0c0b1c  mov r13,#0xd540
0c0b20  mov 0xd676,r13
0c0b24  calls 0x0aa738
0c0b28  calls 0x0bd45a
0c0b2c  calls 0x0bc48a
0c0b30  calls 0x0bcb2a
0c0b34  calls 0x0c0292
0c0b38  calls 0x0be9e4
0c0b3c  movbz r12,0x103
0c0b40  calls 0x0bf6e0
0c0b44  LAB_0c0b44: rets
*/
