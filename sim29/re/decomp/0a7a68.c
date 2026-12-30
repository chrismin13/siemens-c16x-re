// cool_fan_afterrun_reset @ 0a7a68  (12 bytes)

/* Start-to-run hook (0dde06): clears after-run fan timer 0xC97E, demand 0xE0D0, and active bit
   0xFD26.9 */

void cool_fan_afterrun_reset(void)

{
  ushort uVar1;
  
  v_fan_afterrun_tmr = 0;
  v_fan_dem_afterrun = 0;
  uVar1 = v_fan_flags_fd26;
  v_fan_flags_fd26 = uVar1 & 0xfdff;
  return;
}


/* ---- disassembly ----
0a7a68  mov 0xc97e,0xff1c
0a7a6c  movb 0xe0d0,0xff1c
0a7a70  bclr 0xfd26.0x9
0a7a72  rets
*/
