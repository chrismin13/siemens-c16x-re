// drv_clutch_sw_kl15_init @ 09c2ca  (4 bytes)

/* KL15-on init (0ddb62): clears clutch-switch edge-seen flag 0xFD12.13 */

void drv_clutch_sw_kl15_init(void)

{
  ushort uVar1;
  
  uVar1 = v_obd_byp_clutch_flags;
  v_obd_byp_clutch_flags = uVar1 & 0xdfff;
  return;
}


/* ---- disassembly ----
09c2ca  bclr 0xfd12.0xd
09c2cc  rets
*/
