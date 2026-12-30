// misf_adapt_dtc_kl15_clear @ 0cbce2  (12 bytes)

/* KL15 init (0ddb62): resets DTC 0x30 (P0315 flywheel unadapted) via 0ae63c and clears 0xFD56.14 */

void misf_adapt_dtc_kl15_clear(void)

{
  ushort uVar1;
  
  obd_fault_status_clr(0x30);
  uVar1 = v_misf_flags_b;
  v_misf_flags_b = uVar1 & 0xbfff;
  return;
}


/* ---- disassembly ----
0cbce2  mov r12,#0x30
0cbce6  calls 0x0ae63c
0cbcea  bclr 0xfd56.0xe
0cbcec  rets
*/
