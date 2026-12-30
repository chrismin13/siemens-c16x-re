// sys_crank_start_hook @ 0ddd88  (94 bytes)

/* crank-start hook (via 09a416): calls 23 subsystem start routines on first crank sync (incl.
   tq_loss_start_temp 0d8cac, tq_start_ect_init 0d9398) */

void sys_crank_start_hook(void)

{
  kwp_crank_exit_sess2();
  eng_tmr28_crank_clr();
  eng_time_crank_start();
  sens_ect_crank_start();
  io_starter_crank_start();
  cat_heat_crank_reset();
  lam_crank_init_group();
  lam_o2_up_crank_init();
  ac_pulse_crank_init();
  imm_shutdown_handler();
  idle_ctrl_preseed();
  tq_loss_start_temp();
  tq_start_ect_init();
  misf_crank_start_flag_set();
  lam_adapt_crank_init();
  lam_o2_diag_arb_crank_init();
  lam_o2_up_diag_crank_init();
  lam_o2_dn_diag_crank_init();
  lam_trim_diag_crank_hook();
  lam_htr2_crank_off();
  lam_o2_up_hyst_crank_init();
  cat_temp_crank_start();
  fuel_crank_prime_set();
  return;
}


/* ---- disassembly ----
0ddd88  calls 0x0a2cc6
0ddd8c  calls 0x0acd28
0ddd90  calls 0x09feba
0ddd94  calls 0x0d3680
0ddd98  calls 0x0d23f6
0ddd9c  calls 0x0a7744
0ddda0  calls 0x0c4aea
0ddda4  calls 0x0c752a
0ddda8  calls 0x09cc5a
0dddac  calls 0x0b5ab0
0dddb0  calls 0x0b71dc
0dddb4  calls 0x0d8cac
0dddb8  calls 0x0d9398
0dddbc  calls 0x0cbcee
0dddc0  calls 0x0c3d9e
0dddc4  calls 0x0c6370
0dddc8  calls 0x0c5c98
0dddcc  calls 0x0c6288
0dddd0  calls 0x0ce30e
0dddd4  calls 0x0c6fa8
0dddd8  calls 0x0c7b5a
0ddddc  calls 0x0d2cba
0ddde0  calls 0x0d469c
0ddde4  rets
*/
