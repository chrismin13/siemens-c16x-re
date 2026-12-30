// cool_fan_diag_kl15_init @ 0a86a0  (4 bytes)

/* KL15-on init (0ddb62): clears fan diagnostic latch 0xFD28.2 */

void cool_fan_diag_kl15_init(void)

{
  ushort uVar1;
  
  uVar1 = v_fan_evap_flags_fd28;
  v_fan_evap_flags_fd28 = uVar1 & 0xfffb;
  return;
}


/* ---- disassembly ----
0a86a0  bclr 0xfd28.0x2
0a86a2  rets
*/
