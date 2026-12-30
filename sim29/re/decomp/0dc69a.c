// fuel_tc_stop_reset @ 0dc69a  (14 bytes)

/* engine-stop hook (0ddcb2): resets transient fuel state 0xE3A4=0 and calls 0dccaa & 0dccf2 */

void fuel_tc_stop_reset(void)

{
  v_fuel_tc_state = 0;
  fuel_tc_state_zero();
  fuel_tc_timers_reset();
  return;
}


/* ---- disassembly ----
0dc69a  movb 0xe3a4,0xff1c
0dc69e  calla cc_UC,0x0dccaa
0dc6a2  calla cc_UC,0x0dccf2
0dc6a6  rets
*/
