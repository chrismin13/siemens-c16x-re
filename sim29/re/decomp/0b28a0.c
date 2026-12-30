// ign_afterstart_ramp_clr @ 0b28a0  (4 bytes)

/* Clear after-start spark ramp active flag 0xFD38.12 (called by 0ddcb2) */

void ign_afterstart_ramp_clr(void)

{
  ushort uVar1;
  
  uVar1 = v_ign_flags_a;
  v_ign_flags_a = uVar1 & 0xefff;
  return;
}


/* ---- disassembly ----
0b28a0  bclr 0xfd38.0xc
0b28a2  rets
*/
