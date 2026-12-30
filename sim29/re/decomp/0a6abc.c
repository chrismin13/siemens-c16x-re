// can_nm_eng_stop @ 0a6abc  (12 bytes)

/* Engine-stop hook (0ddcb2): clears CAN fault-diag enable 0xFD24.3 and reloads delay 0xE0BD=0xF1E3A
    */

void can_nm_eng_stop(void)

{
  ushort uVar1;
  
  uVar1 = v_can_cat_flags_fd24;
  v_can_cat_flags_fd24 = uVar1 & 0xfff7;
  v_can_diag_delay = c_can_diag_delay;
  return;
}


/* ---- disassembly ----
0a6abc  bclr 0xfd24.0x3
0a6abe  movb RL4,0x1e3a
0a6ac2  movb 0xe0bd,RL4
0a6ac6  rets
*/
