// can_nm_powerdown @ 0a6a9c  (32 bytes)

/* Powerdown hook (0d1460): clears 0xFD24.4/.3/.6, closes CAN1 NM (can_nm_sm 0e5ac2 code 0x19),
   reloads 0xE0BD=0xF1E3A */

void can_nm_powerdown(void)

{
  ushort uVar1;
  
  uVar1 = v_can_cat_flags_fd24;
  v_can_cat_flags_fd24 = uVar1 & 0xffef;
  DAT_00f9c8 = 0x19;
  can_nm_sm(0xf9c8);
  v_can_diag_delay = c_can_diag_delay;
  uVar1 = v_can_cat_flags_fd24;
  v_can_cat_flags_fd24 = uVar1 & 0xfff7;
  uVar1 = v_can_cat_flags_fd24;
  v_can_cat_flags_fd24 = uVar1 & 0xffbf;
  return;
}


/* ---- disassembly ----
0a6a9c  bclr 0xfd24.0x4
0a6a9e  movb RL4,#0x19
0a6aa2  movb 0xf9c8,RL4
0a6aa6  mov r12,#0xf9c8
0a6aaa  calls 0x0e5ac2
0a6aae  movb RL4,0x1e3a
0a6ab2  movb 0xe0bd,RL4
0a6ab6  bclr 0xfd24.0x3
0a6ab8  bclr 0xfd24.0x6
0a6aba  rets
*/
