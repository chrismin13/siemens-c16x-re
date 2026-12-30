// sys_eng_run_exit_hook @ 0dddec  (26 bytes)

/* mode hook (via 0acd88 cases 2/3): calls 6 subsystem routines on engine mode transition out of
   idle/part-load */

void sys_eng_run_exit_hook(void)

{
  ac_sm_stop_cb_b();
  cat_heat_run_exit_reset();
  eng_time_run_exit();
  eng_tmr28_stop_exit();
  sens_ect_run_to_crank();
  fuel_wallfilm_crank_init();
  return;
}


/* ---- disassembly ----
0dddec  calls 0x09cc36
0dddf0  calls 0x0a773e
0dddf4  calls 0x09febe
0dddf8  calls 0x0acd02
0dddfc  calls 0x0d3736
0dde00  calls 0x0d4bca
0dde04  rets
*/
