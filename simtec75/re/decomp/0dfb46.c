// sys_pwr_hook_0to5 @ 0dfb46  (6 bytes)

/* State 0 to 5 (a special mode in 0xCE0C is active): switches the crank interrupt off. Hook of the
   state machine 097fb8 */

void sys_pwr_hook_0to5(void)

{
  knk_window_off();
  return;
}


/* ---- disassembly ----
0dfb46  calls 0x09b0d8
0dfb4a  rets
*/
