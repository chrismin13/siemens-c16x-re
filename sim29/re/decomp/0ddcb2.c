// sys_eng_stop_hook @ 0ddcb2  (214 bytes)

/* engine-stop hook (via 09a416): calls ~55 subsystem stop/reset routines when cranking/running ends
   (incl. tq_cyl_cut_stop_init 0d8e42, fuel_tc_stop_reset 0dc69a) */

void sys_eng_stop_hook(void)

{
  eng_run_flag_clr();
  io_fpump_eng_stop();
  crk_rpm_stall_reset();
  crk_diag_stop_reset();
  cam_crk_diag_eng_stop();
  air_model_stall_init_wrap();
  eng_state_stop_reset();
  eng_tmr28_stop_exit();
  sens_ect_stall_hook();
  air_thr_rate_stall_clr();
  cat_temp_stall_save();
  air_baro_eng_stop();
  tq_cyl_cut_stop_init();
  fuel_tc_stop_reset();
  eng_time_eng_stop();
  fuel_wallfilm_stall_init();
  lam_o2_up_stall_init();
  lam_stall_reset_group();
  thr_adapt_stall_hook();
  fuel_warmup_stall_clr();
  cat_heat_stop_reset();
  fuel_soak_temp_stall_save();
  fuel_afterstart_stall_clr();
  lam_target_stall_init();
  lam_dfco_enrich_stall_clr();
  fuel_hotsoak_stall_flag();
  lam_o2_dn_ref_stall_sync();
  ign_coil_diag_clr();
  ign_afterstart_ramp_clr();
  knk_ctrl_stop_reset();
  knk_window_stop_reset();
  idle_ctrl_init_crank();
  ac_sm_stop_cb_a();
  cool_byp_valve_stop_cb();
  fuel_cons_eng_stop();
  cam_sys_stop();
  cam_flush_tmr_stop_clr();
  cool_fan_soak_reset();
  can_nm_eng_stop();
  imm_crank_recheck_arm();
  misf_prep_stall_reset();
  misf_stall_reset();
  misf_prep_stall_reset();
  misf_cut_mask_clear();
  misf_test_stall_init();
  io_starter_stall_hook();
  evap_timeshare_stop_reset();
  evap_cond_stop_reset();
  evap_sm_stop_reset();
  evap_flow_stop_reset();
  evap_pwm_stop_reset();
  lam_trim_diag_stop_hook();
  amb_temp_eng_stop();
  return;
}


/* ---- disassembly ----
0ddcb2  calls 0x0acc8e
0ddcb6  calls 0x0ac7d4
0ddcba  calls 0x0cd026
0ddcbe  calls 0x0ab07e
0ddcc2  calls 0x0a0ce4
0ddcc6  calls 0x0c7c32
0ddcca  calls 0x0acd0e
0ddcce  calls 0x0acd02
0ddcd2  calls 0x0d3722
0ddcd6  calls 0x0c8c62
0ddcda  calls 0x0d3386
0ddcde  calls 0x09ef26
0ddce2  calls 0x0d8e42
0ddce6  calls 0x0dc69a
0ddcea  calls 0x09fe66
0ddcee  calls 0x0d4bc4
0ddcf2  calls 0x0c75a4
0ddcf6  calls 0x0c4ad8
0ddcfa  calls 0x0d51de
0ddcfe  calls 0x0d49a2
0ddd02  calls 0x0a774a
0ddd06  calls 0x0d15e4
0ddd0a  calls 0x0d3b7a
0ddd0e  calls 0x0c4d2c
0ddd12  calls 0x0c4cf2
0ddd16  calls 0x0d419a
0ddd1a  calls 0x0c4e56
0ddd1e  calls 0x0b4108
0ddd22  calls 0x0b28a0
0ddd26  calls 0x0c12be
0ddd2a  calls 0x0bfb32
0ddd2e  calls 0x0b79b6
0ddd32  calls 0x09cc12
0ddd36  calls 0x09c1d8
0ddd3a  calls 0x0adb58
0ddd3e  calls 0x0bd082
0ddd42  calls 0x0bca0e
0ddd46  calls 0x0a7a74
0ddd4a  calls 0x0a6abc
0ddd4e  calls 0x0b5ace
0ddd52  calls 0x0cbcdc
0ddd56  calls 0x0c9cfa
0ddd5a  calls 0x0cbcdc
0ddd5e  calls 0x09c008
0ddd62  calls 0x0cb8f2
0ddd66  calls 0x0d23f0
0ddd6a  calls 0x0aad7e
0ddd6e  calls 0x0a9246
0ddd72  calls 0x0a9b06
0ddd76  calls 0x0a943c
0ddd7a  calls 0x0aaa12
0ddd7e  calls 0x0ce32e
0ddd82  calls 0x09ee84
0ddd86  rets
*/
