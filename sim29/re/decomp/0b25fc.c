// ign_diag_flags_clr_b @ 0b25fc  (6 bytes)

/* Clear ignition/knock diagnostic flags 0xFD38.7 and 0xFD38.8 (cold init 0dd90c) */

void ign_diag_flags_clr_b(void)

{
  ushort uVar1;
  
  uVar1 = v_ign_flags_a;
  v_ign_flags_a = uVar1 & 0xff7f;
  uVar1 = v_ign_flags_a;
  v_ign_flags_a = uVar1 & 0xfeff;
  return;
}


/* ---- disassembly ----
0b25fc  bclr 0xfd38.0x7
0b25fe  bclr 0xfd38.0x8
0b2600  rets
*/
