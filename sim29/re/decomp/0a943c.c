// evap_flow_stop_reset @ 0a943c  (26 bytes)

/* Engine-stop hook (0ddcb2): zeroes EVAP duty 0xE0E5 and purge flow/mass states 0xC98C..0xC994 */

void evap_flow_stop_reset(void)

{
  v_evap_duty_req = 0;
  DAT_00c994 = 0;
  v_evap_flow_raw = 0;
  DAT_00c990 = 0;
  DAT_00c98c = 0;
  v_evap_flow_delayed = 0;
  return;
}


/* ---- disassembly ----
0a943c  movb 0xe0e5,0xff1c
0a9440  mov 0xc994,0xff1c
0a9444  mov 0xc992,0xff1c
0a9448  mov 0xc990,0xff1c
0a944c  mov 0xc98c,0xff1c
0a9450  mov 0xc98e,0xff1c
0a9454  rets
*/
