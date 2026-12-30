// evap_timeshare_stop_reset @ 0aad7e  (26 bytes)

/* Engine-stop hook (0ddcb2): resets EVAP/lambda-adapt time-sharing SM state 0xE0F0=0, timers
   0xCA2E..34=0, clears 0xFD2A.14/.15 */

void evap_timeshare_stop_reset(void)

{
  ushort uVar1;
  
  v_evap_ts_state = 0;
  DAT_00ca34 = 0;
  v_evap_ts_pause_tmr = 0;
  DAT_00ca30 = 0;
  v_evap_ts_tmr_a = 0;
  uVar1 = v_evap_flags_fd2a;
  v_evap_flags_fd2a = uVar1 & 0xbfff;
  uVar1 = v_evap_flags_fd2a;
  v_evap_flags_fd2a = uVar1 & 0x7fff;
  return;
}


/* ---- disassembly ----
0aad7e  movb 0xe0f0,0xff1c
0aad82  mov 0xca34,0xff1c
0aad86  mov 0xca32,0xff1c
0aad8a  mov 0xca30,0xff1c
0aad8e  mov 0xca2e,0xff1c
0aad92  bclr 0xfd2a.0xe
0aad94  bclr 0xfd2a.0xf
0aad96  rets
*/
