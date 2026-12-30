// evap_dfco_timer_cb @ 0a9438  (4 bytes)

/* Timer callback (0xF81A): clears EVAP post-DFCO inhibit bit 0xFD28.6 */

void evap_dfco_timer_cb(void)

{
  ushort uVar1;
  
  uVar1 = v_fan_evap_flags_fd28;
  v_fan_evap_flags_fd28 = uVar1 & 0xffbf;
  return;
}


/* ---- disassembly ----
0a9438  bclr 0xfd28.0x6
0a943a  rets
*/
