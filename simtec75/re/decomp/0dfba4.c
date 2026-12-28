// sys_pwr_hook_synced @ 0dfba4  (10 bytes)

/* Engine position known, state 0 or 1 to 2: enters the start state (0d98ba), checks the crank
   sensor. Hook of the state machine 097fb8 */

void sys_pwr_hook_synced(void)

{
  eng_crank_init();
  crk_sensor_monitor();
  return;
}


/* ---- disassembly ----
0dfba4  calls 0x0d98ba
0dfba8  calls 0x0b30ac
0dfbac  rets
*/
