// cam_task_10ms @ 0bd144  (66 bytes)

/* Task 0x3A (10ms Q2): increments 0xCDAE tick, calls cam_pwm_idle_hold (0bc636) for both banks and
   cam_ex_park_unstick (0bcb84) for exhaust (S75 twin 0c0ba2) */

void cam_task_10ms(void)

{
  char cVar1;
  short sVar2;
  
  sVar2 = v_cam_tick_10ms;
  v_cam_tick_10ms = sVar2 + 1;
  cVar1 = v_cam_in_struct;
  if (cVar1 == '\0') {
    v_cam_param_ptr = 0xcc6c;
    v_cam_struct_ptr = 0xcb7e;
    cam_pwm_idle_hold();
  }
  cVar1 = v_cam_ex_struct;
  if (cVar1 == '\0') {
    v_cam_param_ptr = 0xcd82;
    v_cam_struct_ptr = 0xcc94;
    cam_ex_park_unstick();
    cam_pwm_idle_hold();
  }
  return;
}


/* ---- disassembly ----
0bd144  sub 0xcdae,0xff1e
0bd148  movb RL4,0xcb7e
0bd14c  cmpb RL4,#0x0
0bd14e  jmpr cc_NE,0x0bd164
0bd150  mov r4,#0xcc6c
0bd154  mov 0xcdaa,r4
0bd158  mov r5,#0xcb7e
0bd15c  mov 0xcdac,r5
0bd160  calls 0x0bc636
0bd164  LAB_0bd164: movb RL4,0xcc94
0bd168  cmpb RL4,#0x0
0bd16a  jmpr cc_NE,0x0bd184
0bd16c  mov r4,#0xcd82
0bd170  mov 0xcdaa,r4
0bd174  mov r5,#0xcc94
0bd178  mov 0xcdac,r5
0bd17c  calls 0x0bcb84
0bd180  calls 0x0bc636
0bd184  LAB_0bd184: rets
*/
