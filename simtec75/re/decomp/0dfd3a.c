// sys_pwr_hook_crank_cyclic @ 0dfd3a  (6 bytes)

/* State 1, every pass (cranking): crank sensor check. Hook of the state machine 097fb8 */

void sys_pwr_hook_crank_cyclic(void)

{
  crk_sensor_monitor();
  return;
}


/* ---- disassembly ----
0dfd3a  calls 0x0b30ac
0dfd3e  rets
*/
