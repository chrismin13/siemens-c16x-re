// sys_pwr_hook_bad_state @ 0dfd6e  (10 bytes)

/* Safety branch for an impossible state: crank interrupt off, engine-stop inits, state 5. Hook of
   the state machine 097fb8 */

void sys_pwr_hook_bad_state(void)

{
  knk_window_off();
  eng_stop_init();
  return;
}


/* ---- disassembly ----
0dfd6e  calls 0x09b0d8
0dfd72  calls 0x0d97a8
0dfd76  rets
*/
