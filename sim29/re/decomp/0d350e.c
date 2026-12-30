// sens_ect_cold_reset_flag @ 0d350e  (4 bytes)

/* Cold-reset hook (0ddee4): sets cold-boot ECT reseed flag 0xFD74.5 */

void sens_ect_cold_reset_flag(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd74;
  DAT_00fd74 = uVar1 | 0x20;
  return;
}


/* ---- disassembly ----
0d350e  bset 0xfd74.0x5
0d3510  rets
*/
