// evap_sm_stop_reset @ 0a9b06  (58 bytes)

/* Engine-stop hook (0ddcb2): resets EVAP purge SM states 0xE0E9/EA/EB, purge fractions/vapor vars
   0xC9F0..CA1A, flags 0xFD28.12..15, 0xCA28=0xFFFF, 0xCA1E=0xF18A0 */

void evap_sm_stop_reset(void)

{
  ushort uVar1;
  
  v_evap_sm_state = 0;
  v_evap_sm_sub = 0;
  DAT_00e0eb = 0;
  DAT_00c9f2 = 0;
  v_evap_vapor_raw = 0;
  v_evap_vapor_conc = 0;
  DAT_00ca0c = 0;
  DAT_00c9fa = 0;
  v_evap_air_frac = 0;
  uVar1 = v_fan_evap_flags_fd28;
  v_fan_evap_flags_fd28 = uVar1 & 0xbfff;
  uVar1 = v_fan_evap_flags_fd28;
  v_fan_evap_flags_fd28 = uVar1 & 0xdfff;
  uVar1 = v_fan_evap_flags_fd28;
  v_fan_evap_flags_fd28 = uVar1 & 0x7fff;
  uVar1 = v_fan_evap_flags_fd28;
  v_fan_evap_flags_fd28 = uVar1 & 0xefff;
  v_evap_off_tmr = 0xffff;
  v_evap_vapor_saved = c_evap_vap_init;
  return;
}


/* ---- disassembly ----
0a9b06  movb 0xe0e9,0xff1c
0a9b0a  movb 0xe0ea,0xff1c
0a9b0e  movb 0xe0eb,0xff1c
0a9b12  mov 0xc9f2,0xff1c
0a9b16  mov 0xca1a,0xff1c
0a9b1a  mov 0xc9f0,0xff1c
0a9b1e  mov 0xca0c,0xff1c
0a9b22  mov 0xc9fa,0xff1c
0a9b26  mov 0xc9f4,0xff1c
0a9b2a  bclr 0xfd28.0xe
0a9b2c  bclr 0xfd28.0xd
0a9b2e  bclr 0xfd28.0xf
0a9b30  bclr 0xfd28.0xc
0a9b32  mov 0xca28,0xff1e
0a9b36  mov r4,0x18a0
0a9b3a  mov 0xca1e,r4
0a9b3e  rets
*/
