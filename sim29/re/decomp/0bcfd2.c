// cam_sys_init @ 0bcfd2  (162 bytes)

/* Master VVT power-on init (calls 17 subsystem & per-bank init routines for intake 0xCB7E and
   exhaust 0xCC94; S75 match 0c0a00) */

void cam_sys_init(void)

{
  char cVar1;
  
  cam_bank_en_init();
  cam_oil_temp_init();
  cam_diag_init();
  cam_flush_init();
  cam_tgt_ofs_init();
  cam_tgt_init();
  cVar1 = v_cam_in_struct;
  if (cVar1 == '\0') {
    v_cam_param_ptr = 0xcc6c;
    v_cam_struct_ptr = 0xcb7e;
    cam_deadtime_meas_init();
    cam_pos_ctrl_init();
    cam_adapt_init();
    cam_drift_pos_init(0x6ece);
    cam_pwm_init(0x6f7c);
    cam_hold_adapt_ptr_init();
    cam_struct_init(0x6eee);
    cam_diag_ptrs_init();
  }
  cVar1 = v_cam_ex_struct;
  if (cVar1 == '\0') {
    v_cam_param_ptr = 0xcd82;
    v_cam_struct_ptr = 0xcc94;
    cam_deadtime_meas_init();
    cam_pos_ctrl_init();
    cam_adapt_init();
    cam_drift_pos_init(0x6ed2);
    cam_pwm_init(0x6f8e);
    cam_hold_adapt_ptr_init();
    cam_struct_init(0x6ef2);
    cam_diag_ptrs_init();
  }
  return;
}


/* ---- disassembly ----
0bcfd2  calls 0x0b8348
0bcfd6  calls 0x0d4d2e
0bcfda  calls 0x0bbbea
0bcfde  calls 0x0bb202
0bcfe2  calls 0x0bd3be
0bcfe6  calls 0x0b85e4
0bcfea  movb RL4,0xcb7e
0bcfee  cmpb RL4,#0x0
0bcff0  jmpr cc_NE,0x0bd02e
0bcff2  mov r4,#0xcc6c
0bcff6  mov 0xcdaa,r4
0bcffa  mov r5,#0xcb7e
0bcffe  mov 0xcdac,r5
0bd002  calls 0x0bb58e
0bd006  calls 0x0ba0fc
0bd00a  calls 0x0b8e24
0bd00e  mov r12,#0x6ece
0bd012  calls 0x0b94b6
0bd016  mov r12,#0x6f7c
0bd01a  calls 0x0bbfd2
0bd01e  calls 0x0b9358
0bd022  mov r12,#0x6eee
0bd026  calls 0x0b97d0
0bd02a  calls 0x0bb784
0bd02e  LAB_0bd02e: movb RL4,0xcc94
0bd032  cmpb RL4,#0x0
0bd034  jmpr cc_NE,0x0bd072
0bd036  mov r4,#0xcd82
0bd03a  mov 0xcdaa,r4
0bd03e  mov r5,#0xcc94
0bd042  mov 0xcdac,r5
0bd046  calls 0x0bb58e
0bd04a  calls 0x0ba0fc
0bd04e  calls 0x0b8e24
0bd052  mov r12,#0x6ed2
0bd056  calls 0x0b94b6
0bd05a  mov r12,#0x6f8e
0bd05e  calls 0x0bbfd2
0bd062  calls 0x0b9358
0bd066  mov r12,#0x6ef2
0bd06a  calls 0x0b97d0
0bd06e  calls 0x0bb784
0bd072  LAB_0bd072: rets
*/
