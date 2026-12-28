// cam_task_100ms @ 0c0bdc  (94 bytes)

/* task 0x78 (100 ms): merge faults, clear scratch, flush enable, park diag, PWM scale tables */

void cam_task_100ms(void)

{
  cam_fault_flags_merge();
  cam_100ms_stub();
  cam_force_drive_clr();
  cam_flush_enable();
  if (v_cam_in_struct == '\0') {
    v_cam_param_ptr = 0xd504;
    v_cam_struct_ptr = 0xd40c;
    cam_park_pos_diag(0x9c4a);
    cam_pwm_tables_upd(0x9c8e);
  }
  if (v_cam_ex_struct == '\0') {
    v_cam_param_ptr = 0xd638;
    v_cam_struct_ptr = 0xd540;
    cam_park_pos_diag(0x9c58);
    cam_pwm_tables_upd(0x9c98);
  }
  return;
}


/* ---- disassembly ----
0c0bdc  calls 0x0be89a
0c0be0  calls 0x0be6ec
0c0be4  calls 0x0bf624
0c0be8  calls 0x0bfbde
0c0bec  movb RL1,0xd40c
0c0bf0  jmpr cc_NE,0x0c0c12
0c0bf2  mov r12,#0xd504
0c0bf6  mov 0xd674,r12
0c0bfa  mov r13,#0xd40c
0c0bfe  mov 0xd676,r13
0c0c02  mov r12,#0x9c4a
0c0c06  calls 0x0be9fa
0c0c0a  mov r12,#0x9c8e
0c0c0e  calls 0x0c0924
0c0c12  LAB_0c0c12: movb RL1,0xd540
0c0c16  jmpr cc_NE,0x0c0c38
0c0c18  mov r12,#0xd638
0c0c1c  mov 0xd674,r12
0c0c20  mov r13,#0xd540
0c0c24  mov 0xd676,r13
0c0c28  mov r12,#0x9c58
0c0c2c  calls 0x0be9fa
0c0c30  mov r12,#0x9c98
0c0c34  calls 0x0c0924
0c0c38  LAB_0c0c38: rets
*/
