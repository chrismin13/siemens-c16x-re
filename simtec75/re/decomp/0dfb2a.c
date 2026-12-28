// sys_pwr_hook_resync0 @ 0dfb2a  (14 bytes)

/* Crank signal lost before the engine turned properly, state 0 again: restarts the crank interrupt
   and the cam check. Hook of the state machine 097fb8 */

void sys_pwr_hook_resync0(void)

{
  knk_window_off();
  knk_window_on();
  cam_sync_check_trigger();
  return;
}


/* ---- disassembly ----
0dfb2a  calls 0x09b0d8
0dfb2e  calls 0x09b0a0
0dfb32  calls 0x0b2fb4
0dfb36  rets
*/
