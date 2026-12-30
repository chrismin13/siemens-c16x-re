// cam_task_100ms @ 0bd186  (94 bytes)

/* Task 0x3B (100ms Q2): fault merge, solenoid stage diag, actuator override snap, park diag & PWM
   tables update (S75 twin 0c0bdc) */

void cam_task_100ms(void)

{
  char cVar1;
  
  cam_fault_flags_merge();
  cam_sol_stage_diag();
  cam_diag_override_snap();
  cVar1 = v_cam_in_struct;
  if (cVar1 == '\0') {
    v_cam_struct_ptr = 0xcb7e;
    cam_park_pos_diag(0x6f5c);
    v_cam_param_ptr = 0xcc6c;
    cam_pwm_tables_upd(0x6f7c);
  }
  cVar1 = v_cam_ex_struct;
  if (cVar1 == '\0') {
    v_cam_struct_ptr = 0xcc94;
    cam_park_pos_diag(0x6f66);
    v_cam_param_ptr = 0xcd82;
    cam_pwm_tables_upd(0x6f8e);
  }
  return;
}


/* ---- disassembly ----
0bd186  calls 0x0bb51c
0bd18a  calls 0x0bb2fa
0bd18e  calls 0x0bbf72
0bd192  movb RL4,0xcb7e
0bd196  cmpb RL4,#0x0
0bd198  jmpr cc_NE,0x0bd1ba
0bd19a  mov r4,#0xcb7e
0bd19e  mov 0xcdac,r4
0bd1a2  mov r12,#0x6f5c
0bd1a6  calls 0x0bb7b4
0bd1aa  mov r4,#0xcc6c
0bd1ae  mov 0xcdaa,r4
0bd1b2  mov r12,#0x6f7c
0bd1b6  calls 0x0bc928
0bd1ba  LAB_0bd1ba: movb RL4,0xcc94
0bd1be  cmpb RL4,#0x0
0bd1c0  jmpr cc_NE,0x0bd1e2
0bd1c2  mov r4,#0xcc94
0bd1c6  mov 0xcdac,r4
0bd1ca  mov r12,#0x6f66
0bd1ce  calls 0x0bb7b4
0bd1d2  mov r4,#0xcd82
0bd1d6  mov 0xcdaa,r4
0bd1da  mov r12,#0x6f8e
0bd1de  calls 0x0bc928
0bd1e2  LAB_0bd1e2: rets
*/
