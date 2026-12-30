// cam_sys_stop @ 0bd082  (98 bytes)

/* Master VVT engine-stop reset for both phasers (0ddcb2; clears 0xE1AF/0xCDAE, calls stop resets;
   S75 twin 0c0ac4) */

void cam_sys_stop(void)

{
  char cVar1;
  
  v_cam_seg_div_cnt = 0;
  v_cam_tick_10ms = 0;
  cam_stop_reset();
  cam_tgt_park();
  cVar1 = v_cam_in_struct;
  if (cVar1 == '\0') {
    v_cam_param_ptr = 0xcc6c;
    v_cam_struct_ptr = 0xcb7e;
    cam_deadtime_meas_stop();
    cam_pos_ctrl_stop_reset();
    cam_adapt_stop_reset();
    cam_struct_stop();
  }
  cVar1 = v_cam_ex_struct;
  if (cVar1 == '\0') {
    v_cam_param_ptr = 0xcd82;
    v_cam_struct_ptr = 0xcc94;
    cam_deadtime_meas_stop();
    cam_pos_ctrl_stop_reset();
    cam_adapt_stop_reset();
    cam_struct_stop();
  }
  return;
}


/* ---- disassembly ----
0bd082  movb 0xe1af,0xff1c
0bd086  mov 0xcdae,0xff1c
0bd08a  calls 0x0b83ca
0bd08e  calls 0x0b8632
0bd092  movb RL4,0xcb7e
0bd096  cmpb RL4,#0x0
0bd098  jmpr cc_NE,0x0bd0ba
0bd09a  mov r4,#0xcc6c
0bd09e  mov 0xcdaa,r4
0bd0a2  mov r5,#0xcb7e
0bd0a6  mov 0xcdac,r5
0bd0aa  calls 0x0bb59e
0bd0ae  calls 0x0ba148
0bd0b2  calls 0x0b8e3c
0bd0b6  calls 0x0b9874
0bd0ba  LAB_0bd0ba: movb RL4,0xcc94
0bd0be  cmpb RL4,#0x0
0bd0c0  jmpr cc_NE,0x0bd0e2
0bd0c2  mov r4,#0xcd82
0bd0c6  mov 0xcdaa,r4
0bd0ca  mov r5,#0xcc94
0bd0ce  mov 0xcdac,r5
0bd0d2  calls 0x0bb59e
0bd0d6  calls 0x0ba148
0bd0da  calls 0x0b8e3c
0bd0de  calls 0x0b9874
0bd0e2  LAB_0bd0e2: rets
*/
