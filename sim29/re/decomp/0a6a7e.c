// can_nm_kl15_off @ 0a6a7e  (30 bytes)

/* KL15-off hook (0ddc80): clears 0xFD24.6/.3, reloads 0xE0BD=0xF1E3A, flushes alive/plausibility
   diagnostics (0a71a4/0a726e/0a73c2/0a756e) */

void can_nm_kl15_off(void)

{
  ushort uVar1;
  
  uVar1 = v_can_cat_flags_fd24;
  v_can_cat_flags_fd24 = uVar1 & 0xffbf;
  v_can_diag_delay = c_can_diag_delay;
  uVar1 = v_can_cat_flags_fd24;
  v_can_cat_flags_fd24 = uVar1 & 0xfff7;
  can_diag_190_alive();
  can_diag_220_alive();
  can_diag_275_cruise_alive();
  can_diag_275_cruise_plaus();
  return;
}


/* ---- disassembly ----
0a6a7e  bclr 0xfd24.0x6
0a6a80  movb RL4,0x1e3a
0a6a84  movb 0xe0bd,RL4
0a6a88  bclr 0xfd24.0x3
0a6a8a  calls 0x0a71a4
0a6a8e  calls 0x0a726e
0a6a92  calls 0x0a73c2
0a6a96  calls 0x0a756e
0a6a9a  rets
*/
