// evap_cl_timer_cb @ 0a9434  (4 bytes)

/* Timer callback (0xF81C): clears EVAP closed-loop wait inhibit bit 0xFD28.9 */

void evap_cl_timer_cb(void)

{
  ushort uVar1;
  
  uVar1 = v_fan_evap_flags_fd28;
  v_fan_evap_flags_fd28 = uVar1 & 0xfdff;
  return;
}


/* ---- disassembly ----
0a9434  bclr 0xfd28.0x9
0a9436  rets
*/
