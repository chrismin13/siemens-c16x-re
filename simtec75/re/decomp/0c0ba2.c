// cam_task_10ms @ 0c0ba2  (58 bytes)

/* task 0x77 (10 ms): increment 10 ms cam tick D67A and run cam_pwm_idle_hold for both phasers */

void cam_task_10ms(void)

{
  v_cam_tick_10ms = v_cam_tick_10ms + 1;
  if (v_cam_in_struct == '\0') {
    v_cam_param_ptr = 0xd504;
    v_cam_struct_ptr = 0xd40c;
    cam_pwm_idle_hold();
  }
  if (v_cam_ex_struct == '\0') {
    v_cam_param_ptr = 0xd638;
    v_cam_struct_ptr = 0xd540;
    cam_pwm_idle_hold();
  }
  return;
}


/* ---- disassembly ----
0c0ba2  sub 0xd67a,0xff1e
0c0ba6  movb RL1,0xd40c
0c0baa  jmpr cc_NE,0x0c0bc0
0c0bac  mov r12,#0xd504
0c0bb0  mov 0xd674,r12
0c0bb4  mov r13,#0xd40c
0c0bb8  mov 0xd676,r13
0c0bbc  calls 0x0c070e
0c0bc0  LAB_0c0bc0: movb RL1,0xd540
0c0bc4  jmpr cc_NE,0x0c0bda
0c0bc6  mov r12,#0xd638
0c0bca  mov 0xd674,r12
0c0bce  mov r13,#0xd540
0c0bd2  mov 0xd676,r13
0c0bd6  calls 0x0c070e
0c0bda  LAB_0c0bda: rets
*/
