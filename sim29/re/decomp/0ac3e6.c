// cool_thst_diag_kl15 @ 0ac3e6  (4 bytes)

/* KL15 init: clears thermostat diag inhibit flag 0xFD2E.7 */

void cool_thst_diag_kl15(void)

{
  ushort uVar1;
  
  uVar1 = v_thst_fpump_flags;
  v_thst_fpump_flags = uVar1 & 0xff7f;
  return;
}


/* ---- disassembly ----
0ac3e6  bclr 0xfd2e.0x7
0ac3e8  rets
*/
