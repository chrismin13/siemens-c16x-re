// evap_cond_stop_reset @ 0a9246  (36 bytes)

/* Engine-stop hook (0ddcb2): clears EVAP enable/condition flags 0xFD28.3..11, steady-state counter
   0xC986, and delay timers 0xF81A/1C/34 */

void evap_cond_stop_reset(void)

{
  ushort uVar1;
  
  uVar1 = v_fan_evap_flags_fd28;
  v_fan_evap_flags_fd28 = uVar1 & 0xffef;
  uVar1 = v_fan_evap_flags_fd28;
  v_fan_evap_flags_fd28 = uVar1 & 0xfff7;
  DAT_00f81a = 0;
  DAT_00f81c = 0;
  DAT_00f834 = 0;
  uVar1 = v_fan_evap_flags_fd28;
  v_fan_evap_flags_fd28 = uVar1 & 0xfbff;
  uVar1 = v_fan_evap_flags_fd28;
  v_fan_evap_flags_fd28 = uVar1 & 0xfdff;
  uVar1 = v_fan_evap_flags_fd28;
  v_fan_evap_flags_fd28 = uVar1 & 0xfeff;
  uVar1 = v_fan_evap_flags_fd28;
  v_fan_evap_flags_fd28 = uVar1 & 0xffbf;
  uVar1 = v_fan_evap_flags_fd28;
  v_fan_evap_flags_fd28 = uVar1 & 0xfdff;
  uVar1 = v_fan_evap_flags_fd28;
  v_fan_evap_flags_fd28 = uVar1 & 0xffdf;
  DAT_00c986 = 0;
  uVar1 = v_fan_evap_flags_fd28;
  v_fan_evap_flags_fd28 = uVar1 & 0xff7f;
  return;
}


/* ---- disassembly ----
0a9246  bclr 0xfd28.0x4
0a9248  bclr 0xfd28.0x3
0a924a  mov 0xf81a,0xff1c
0a924e  mov 0xf81c,0xff1c
0a9252  mov 0xf834,0xff1c
0a9256  bclr 0xfd28.0xa
0a9258  bclr 0xfd28.0x9
0a925a  bclr 0xfd28.0x8
0a925c  bclr 0xfd28.0x6
0a925e  bclr 0xfd28.0x9
0a9260  bclr 0xfd28.0x5
0a9262  mov 0xc986,0xff1c
0a9266  bclr 0xfd28.0x7
0a9268  rets
*/
