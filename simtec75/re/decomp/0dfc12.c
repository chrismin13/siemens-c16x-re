// sys_pwr_hook_run_kl15off @ 0dfc12  (18 bytes)

/* Ignition switched off with the engine running, state 2 to 3: injection cut (0bb0dc), FUEL PUMP
   OFF, throttle limp timer. Hook of the state machine 097fb8 */

void sys_pwr_hook_run_kl15off(void)

{
  fuel_cut_pattern();
  lam_ofs_filter();
  fuel_pump_off();
  thr_limp_timer_start();
  return;
}


/* ---- disassembly ----
0dfc12  calls 0x0bb0dc
0dfc16  calls 0x0d787a
0dfc1a  calls 0x0d4ecc
0dfc1e  calls 0x0ad0e8
0dfc22  rets
*/
