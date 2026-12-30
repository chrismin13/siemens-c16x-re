// ign_diag_flags_clr_a @ 0b25f6  (6 bytes)

/* Clear ignition/knock diagnostic flags 0xFD38.7 and 0xFD38.8 (key-on init 0ddb62) */

void ign_diag_flags_clr_a(void)

{
  ushort uVar1;
  
  uVar1 = v_ign_flags_a;
  v_ign_flags_a = uVar1 & 0xff7f;
  uVar1 = v_ign_flags_a;
  v_ign_flags_a = uVar1 & 0xfeff;
  return;
}


/* ---- disassembly ----
0b25f6  bclr 0xfd38.0x7
0b25f8  bclr 0xfd38.0x8
0b25fa  rets
*/
