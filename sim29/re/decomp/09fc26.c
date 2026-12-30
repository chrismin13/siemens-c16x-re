// diag_hist_slots_reset_idx @ 09fc26  (14 bytes)

/* Helper (09f286): resets history slot SM 0xC2AE=0 and clears slot valid flags 0xFDF2.15 &
   0xFDF4.0..2 after crossing initial distance threshold */

void diag_hist_slots_reset_idx(void)

{
  ushort uVar1;
  
  v_nvm_hist_sm_state = 0;
  uVar1 = v_diag_hist_flags;
  v_diag_hist_flags = uVar1 & 0x7fff;
  uVar1 = v_sys_cfg_flags;
  v_sys_cfg_flags = uVar1 & 0xfffe;
  uVar1 = v_sys_cfg_flags;
  v_sys_cfg_flags = uVar1 & 0xfffd;
  uVar1 = v_sys_cfg_flags;
  v_sys_cfg_flags = uVar1 & 0xfffb;
  return;
}


/* ---- disassembly ----
09fc26  mov 0xc2ae,0xff1c
09fc2a  bclr 0xfdf2.0xf
09fc2c  bclr 0xfdf4.0x0
09fc2e  bclr 0xfdf4.0x1
09fc30  bclr 0xfdf4.0x2
09fc32  rets
*/
