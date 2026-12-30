// lam_o2_dn_stall_clr @ 0c6456  (12 bytes)

/* Stall init (0c4ad8): clears 0xFDB0.0, 0xCEDE=0, stops 100 ms timer 8 (0xF816=0) */

void lam_o2_dn_stall_clr(void)

{
  ushort uVar1;
  
  uVar1 = v_lam_o2_flags;
  v_lam_o2_flags = uVar1 & 0xfffe;
  DAT_00cede = 0;
  DAT_00f816 = 0;
  return;
}


/* ---- disassembly ----
0c6456  bclr 0xfdb0.0x0
0c6458  mov 0xcede,0xff1c
0c645c  mov 0xf816,0xff1c
0c6460  rets
*/
