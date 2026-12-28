// sys_pwr_hook_5to0 @ 0dfb38  (14 bytes)

/* State 5 to 0 (ignition on, no special mode any more): restarts the crank interrupt, clears the
   crank and cam sensor faults. Hook of the state machine 097fb8 */

void sys_pwr_hook_5to0(void)

{
  knk_window_off();
  knk_window_on();
  crk_sensor_faults_heal();
  return;
}


/* ---- disassembly ----
0dfb38  calls 0x09b0d8
0dfb3c  calls 0x09b0a0
0dfb40  calls 0x0b2f8a
0dfb44  rets
*/
