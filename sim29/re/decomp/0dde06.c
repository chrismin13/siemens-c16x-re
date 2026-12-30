// sys_start_to_run_hook @ 0dde06  (78 bytes)

/* mode hook (via 0acd88 case 1): calls 19 subsystem routines when cranking completes and engine
   enters idle/part-load (0xFD30.15 set) */

void sys_start_to_run_hook(void)

{
  eng_run_flag_set();
  ign_afterstart_ramp_init();
  fuel_warmup_run_start();
  fuel_crank_prime_clr();
  eng_time_start_to_run();
  lam_htr1_run_init();
  lam_htr2_run_init();
  lam_o2_up_run_init();
  eng_tmr28_start_run();
  sens_ect_run_start();
  obd_start_to_run_hook();
  cat_soak_cooldown_calc();
  cool_fan_afterrun_reset();
  cam_sys_start();
  fuel_afterstart_init();
  cat_temp_run_start();
  lam_cat_prot_run_init();
  tq_cold_drag_win_start();
  sys_powerdown_eng_started();
  return;
}


/* ---- disassembly ----
0dde06  calls 0x0acc8a
0dde0a  calls 0x0b2886
0dde0e  calls 0x0d49b0
0dde12  calls 0x0d46a0
0dde16  calls 0x09fec6
0dde1a  calls 0x0c6882
0dde1e  calls 0x0c6f46
0dde22  calls 0x0c75be
0dde26  calls 0x0acd08
0dde2a  calls 0x0d372e
0dde2e  calls 0x0b038c
0dde32  calls 0x0d32c2
0dde36  calls 0x0a7a68
0dde3a  calls 0x0bd074
0dde3e  calls 0x0d3b84
0dde42  calls 0x0d2cac
0dde46  calls 0x0c454c
0dde4a  calls 0x09c5fe
0dde4e  calls 0x0d12d4
0dde52  rets
*/
