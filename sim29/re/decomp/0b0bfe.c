// obd_mil_kl15_clr @ 0b0bfe  (4 bytes)

/* KL15 init (called by 0b0332): clears MIL blink/latch bit 0xFD36.11 */

void obd_mil_kl15_clr(void)

{
  ushort uVar1;
  
  uVar1 = v_obd_dc_mil_flags;
  v_obd_dc_mil_flags = uVar1 & 0xf7ff;
  return;
}


/* ---- disassembly ----
0b0bfe  bclr 0xfd36.0xb
0b0c00  rets
*/
