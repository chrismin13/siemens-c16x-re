// evap_lam_timer_cb @ 0a9430  (4 bytes)

/* Timer callback (0xF834): clears EVAP lambda-excursion inhibit bit 0xFD28.10 */

void evap_lam_timer_cb(void)

{
  ushort uVar1;
  
  uVar1 = v_fan_evap_flags_fd28;
  v_fan_evap_flags_fd28 = uVar1 & 0xfbff;
  return;
}


/* ---- disassembly ----
0a9430  bclr 0xfd28.0xa
0a9432  rets
*/
