// evap_hold_flag_set @ 0aa3b6  (4 bytes)

/* Sets EVAP purge hold/freeze request bit 0xFD28.12 */

void evap_hold_flag_set(void)

{
  ushort uVar1;
  
  uVar1 = v_fan_evap_flags_fd28;
  v_fan_evap_flags_fd28 = uVar1 | 0x1000;
  return;
}


/* ---- disassembly ----
0aa3b6  bset 0xfd28.0xc
0aa3b8  rets
*/
