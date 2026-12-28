// sys_pwr_hook_stall @ 0dfbd8  (58 bytes)

/* Engine stalled, state 2 to 0 (or 5): engine-stop inits, FUEL PUMP OFF, Level-2 monitor started
   afresh (mon_init, clears its latched faults), throttle limp latch cleared. Hook of the state
   machine 097fb8 */

void sys_pwr_hook_stall(void)

{
  knk_window_off();
  knk_window_on();
  lam_ofs_filter();
  crk_fault_heal_timer_start();
  crk_sensor_monitor();
  cam_sync_check_trigger();
  eng_stop_init();
  BUSCON0 = BUSCON0 & 0x2041 | 0x45ff;
  fuel_pump_off();
  imm_stall_hook();
  mon_init();
  sys_egas_reset_latch_clr();
  air_maf_crk_heal();
  return;
}


/* ---- disassembly ----
0dfbd8  calls 0x09b0d8
0dfbdc  calls 0x09b0a0
0dfbe0  calls 0x0d787a
0dfbe4  calls 0x0b3008
0dfbe8  calls 0x0b30ac
0dfbec  calls 0x0b2fb4
0dfbf0  calls 0x0d97a8
0dfbf4  bfldh 0xff0c,#0xdf,#0x45
0dfbf8  bfldl 0xff0c,#0xbe,#0xff
0dfbfc  calls 0x0d4ecc
0dfc00  calls 0x0b1242
0dfc04  calls 0x0a63fe
0dfc08  calls 0x0ce2d6
0dfc0c  calls 0x0bffd4
0dfc10  rets
*/
