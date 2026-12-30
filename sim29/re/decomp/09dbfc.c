// alt_ubatt_flt_mirror @ 09dbfc  (6 bytes)

/* Called by 09e43e: mirrors battery voltage DTC fault flag 0xFD86.3 -> 0xFD1A.1 */

void alt_ubatt_flt_mirror(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar1 = v_alt_ctrl_flags;
  uVar3 = v_sens_pwr_flags;
  uVar2 = v_alt_ctrl_flags;
  v_alt_ctrl_flags = uVar2 & 0xfffd | ((uVar3 & 8) >> 3) << 1;
  return;
}


/* ---- disassembly ----
09dbfc  bmov 0xfd1a.0x1,0xfd86.0x3
09dc00  rets
*/
