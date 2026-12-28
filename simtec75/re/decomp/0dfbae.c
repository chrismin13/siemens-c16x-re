// sys_pwr_hook_crank_lost @ 0dfbae  (42 bytes)

/* Engine stopped turning while cranking, state 1 to 0 (or 5): engine-stop inits (0d97a8), FUEL PUMP
   OFF, crank interrupt restarted, immobiliser retry. Hook of the state machine 097fb8 */

void sys_pwr_hook_crank_lost(void)

{
  knk_window_off();
  knk_window_on();
  eng_stop_init();
  BUSCON0 = BUSCON0 & 0x2041 | 0x45ff;
  crk_fault_heal_timer_start();
  crk_sensor_monitor();
  cam_sync_check_trigger();
  fuel_pump_off();
  imm_stall_hook();
  return;
}


/* ---- disassembly ----
0dfbae  calls 0x09b0d8
0dfbb2  calls 0x09b0a0
0dfbb6  calls 0x0d97a8
0dfbba  bfldh 0xff0c,#0xdf,#0x45
0dfbbe  bfldl 0xff0c,#0xbe,#0xff
0dfbc2  calls 0x0b3008
0dfbc6  calls 0x0b30ac
0dfbca  calls 0x0b2fb4
0dfbce  calls 0x0d4ecc
0dfbd2  calls 0x0b1242
0dfbd6  rets
*/
