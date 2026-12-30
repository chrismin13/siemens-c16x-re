// sys_boot_init_all @ 0dd90c  (598 bytes)

/* boot hook (via 0ddf18): master power-up initializer calling ~98 subsystem *_init_boot routines
   (incl. mon_init, tq_*, sens_*, sys_vid_*, drv_vss_*, fuel_tc_*) */

void sys_boot_init_all(void)

{
  obd_kl15_init_group();
  obd_dc_end_hook();
  obd_boot_init_group();
  cool_byp_valve_boot_init();
  cool_byp_diag_boot_init();
  sys_selftest_boot_chk();
  sys_main_relay_boot_init();
  io_fpump_boot_init();
  io_fpump_dtc_boot_chk();
  crk_rpm_boot_init();
  crk_diag_boot_init();
  cam_crk_diag_boot_init();
  drv_clutch_sw_boot_a();
  eng_state_boot_init();
  sens_vref_init_boot();
  air_vol_corr_boot_init();
  cool_oil_temp_flag_boot_init();
  sens_ect_iat_boot_init();
  cool_oil_temp_boot_init();
  cool_oil_temp_copy_boot_init();
  io_starter_boot_init();
  thr_adapt_boot_init();
  sys_vid_init_boot();
  drv_vss_init();
  sens_ubatt_init();
  gear_boot_init();
  tq_gear_sel_boot_init();
  drv_clutch_sw_boot_b();
  brk_sw_diag_boot_init();
  air_port_temp_boot_wrap();
  air_baro_boot_init();
  air_model_boot_init_wrap();
  air_ve_baro_boot_init();
  air_dens_boot_init();
  fuel_baro_fac_boot_init();
  cool_fan_boot_init();
  sens_slow_rr_boot_prime();
  can_nm_boot_init();
  imm_init_cold();
  io_starter_relay_boot_init();
  fuel_bank_mask_boot_init();
  cam_flush_tmr_boot_init();
  tq_cyl_cut_eff_init();
  tq_revlim_boot_init();
  fuel_tc_init_boot();
  fuel_wallfilm_boot_init();
  fuel_eoi_boot_init();
  lam_boot_init_group();
  lam_o2_dn_ref_boot_sync();
  lam_bank_boot_flag_set();
  fuel_soak_time_boot_init();
  fuel_soak_fac_boot_init();
  fuel_warmup_boot_init();
  lam_htr2_boot_init();
  fuel_boot_init_d00c();
  cat_temp_boot_init();
  lam_cat_prot_boot_init();
  fuel_cut_ramp_init();
  tq_flag_fd82_8_init();
  ign_exh_retard_init();
  ign_coil_dtc_init();
  ign_dwell_init();
  ign_tq_angle_init();
  ign_cyl_angle_init();
  ign_opt_sum_init();
  ign_adv_sum_init();
  ign_knk_retard_lim_init();
  ign_vct_corr_init();
  knk_ctrl_boot_init();
  knk_window_boot_init();
  idle_ctrl_init_cold();
  tq_coord_defaults_init();
  lam_target_boot_init();
  lam_base_fac_boot_init();
  tq_eff_init();
  tq_coord_lim_init();
  tq_runup_floor_init();
  tq_esp_gearbox_boot_init();
  tq_tcu_ext_init();
  at_tc_tq_boot_init();
  tq_l1_softlim_init_boot();
  tq_gear_limit_init_boot();
  tq_eff_prod_boot_init();
  tq_antijerk_boot_init();
  ac_sm_boot_init();
  ac_relay_diag_boot_init();
  ac_press_diag_boot_init();
  cru_if_boot_init();
  cool_fan_diag_boot_init();
  odo_boot_init();
  cool_thst_pwm_init();
  cool_thst_htr_boot_init();
  ac_press_boot_init();
  sens_psp_boot_init();
  ccp_boot_init();
  can_app_boot_init();
  kwp_boot_init();
  kwp_sec_boot_init();
  io_odrv_evt1_en();
  thr_safety_pin_boot_init();
  thr_pid_boot_init();
  thr_track_diag_boot_init();
  thr_tps_diag_boot_init();
  sens_pedal_diag_boot_init();
  alt_mon_boot_init();
  alt_temp_boot_init();
  idle_target_boot_init();
  alt_com_boot_init();
  alt_pwm1_boot_init();
  fuel_cyl_trim_boot_init();
  cru_target_boot_init();
  cru_sw_boot_init();
  cru_sm_boot_init();
  misf_boot_init();
  misf_prep_boot_init();
  misf_test_boot_init();
  lam_trim_diag_boot_init();
  ign_can_fault_init();
  io_main_rly_boot_init();
  alt_diag_boot_init();
  lam_o2_up_resp_boot_init();
  ign_diag_flags_clr_b();
  lam_postcat_inhibit_boot_init();
  lam_postcat_diag_boot_init();
  lam_o2_down_resp_boot_init();
  air_maf_diag_boot_init();
  air_maf_boot_init();
  inj_diag_init();
  diag_io_ctrl_boot_init();
  air_maf_boot_init();
  evap_sm_boot_init();
  evap_delay_buf_boot_init();
  evap_pwm_boot_init();
  obd_vid_diag_boot();
  fuel_vid_trim_boot_init();
  obd_inh_stub_boot();
  mon_init();
  lam_o2_diag_arb_boot_init();
  lam_o2_dn_diag_boot_init();
  lam_o2_up_diag_boot_init();
  cool_thst_boot_init();
  lam_o2_up_boot_init();
  lam_o2_up_hyst_boot_init();
  lam_steady_flags_boot_clr();
  misf_eval_reset();
  sys_adapt_reset_boot_check();
  cam_sys_init();
  air_adapt_boot_snapshot();
  tq_antistall_loss_init();
  return;
}


/* ---- disassembly ----
0dd90c  calls 0x0b0332
0dd910  calls 0x0b0392
0dd914  calls 0x0b031c
0dd918  calls 0x09c1cc
0dd91c  calls 0x09c4c0
0dd920  calls 0x0ac402
0dd924  calls 0x0d1270
0dd928  calls 0x0ac70e
0dd92c  calls 0x0aca6c
0dd930  calls 0x0ccfec
0dd934  calls 0x0aafce
0dd938  calls 0x0a0c9a
0dd93c  calls 0x09c2aa
0dd940  calls 0x0accd6
0dd944  calls 0x0dad9a
0dd948  calls 0x0c8c3e
0dd94c  calls 0x0cff48
0dd950  calls 0x0d3512
0dd954  calls 0x0d4d80
0dd958  calls 0x0cff4e
0dd95c  calls 0x0d23b0
0dd960  calls 0x0d5076
0dd964  calls 0x0db280
0dd968  calls 0x0dbf20
0dd96c  calls 0x0dabd0
0dd970  calls 0x0a0000
0dd974  calls 0x09cb1a
0dd978  calls 0x09c2b4
0dd97c  calls 0x0a0396
0dd980  calls 0x0c988a
0dd984  calls 0x09eef6
0dd988  calls 0x0c7c38
0dd98c  calls 0x0ac60e
0dd990  calls 0x0ac6c0
0dd994  calls 0x0d3b56
0dd998  calls 0x0a7a8e
0dd99c  calls 0x0d3938
0dd9a0  calls 0x0a6a04
0dd9a4  calls 0x0b5854
0dd9a8  calls 0x0d258a
0dd9ac  calls 0x0d4740
0dd9b0  calls 0x0bca04
0dd9b4  calls 0x0d8e30
0dd9b8  calls 0x09c87a
0dd9bc  calls 0x0dc67e
0dd9c0  calls 0x0d4bbe
0dd9c4  calls 0x0d4342
0dd9c8  calls 0x0c4b02
0dd9cc  calls 0x0c4e60
0dd9d0  calls 0x0c572e
0dd9d4  calls 0x0d15cc
0dd9d8  calls 0x0d14d8
0dd9dc  calls 0x0d4998
0dd9e0  calls 0x0c6fdc
0dd9e4  calls 0x0affec
0dd9e8  calls 0x0d339a
0dd9ec  calls 0x0c4542
0dd9f0  calls 0x0b68a4
0dd9f4  calls 0x0d9492
0dd9f8  calls 0x0b3960
0dd9fc  calls 0x0b407a
0dda00  calls 0x0b367a
0dda04  calls 0x0b359e
0dda08  calls 0x0b2810
0dda0c  calls 0x0b4574
0dda10  calls 0x0b4040
0dda14  calls 0x0b322a
0dda18  calls 0x0b39f4
0dda1c  calls 0x0c12b8
0dda20  calls 0x0bfb1c
0dda24  calls 0x0b71d6
0dda28  calls 0x0d9374
0dda2c  calls 0x0c4d18
0dda30  calls 0x0c4ce0
0dda34  calls 0x0d93aa
0dda38  calls 0x0da1fc
0dda3c  calls 0x0d8f48
0dda40  calls 0x0d7912
0dda44  calls 0x0da99e
0dda48  calls 0x0d82e4
0dda4c  calls 0x0da830
0dda50  calls 0x0d8b22
0dda54  calls 0x09cb4a
0dda58  calls 0x0d7838
0dda5c  calls 0x09cc08
0dda60  calls 0x09d432
0dda64  calls 0x0a4d0e
0dda68  calls 0x0d23aa
0dda6c  calls 0x0a8676
0dda70  calls 0x0ab590
0dda74  calls 0x0ac194
0dda78  calls 0x0ab916
0dda7c  calls 0x09d69a
0dda80  calls 0x0cff62
0dda84  calls 0x0a381a
0dda88  calls 0x0a4e52
0dda8c  calls 0x0a2a0e
0dda90  calls 0x0a116c
0dda94  calls 0x0ab7b4
0dda98  calls 0x0ccec8
0dda9c  calls 0x09b08e
0ddaa0  calls 0x0ccbaa
0ddaa4  calls 0x0d636e
0ddaa8  calls 0x0d0442
0ddaac  calls 0x09dc08
0ddab0  calls 0x09e92a
0ddab4  calls 0x0cd1fe
0ddab8  calls 0x09e606
0ddabc  calls 0x09d896
0ddac0  calls 0x0d47f2
0ddac4  calls 0x0d160e
0ddac8  calls 0x0d2120
0ddacc  calls 0x0d1bf2
0ddad0  calls 0x0c9cd0
0ddad4  calls 0x0cbca8
0ddad8  calls 0x0cb8d8
0ddadc  calls 0x0ce36e
0ddae0  calls 0x0b272c
0ddae4  calls 0x0a0936
0ddae8  calls 0x09e1e6
0ddaec  calls 0x0cf520
0ddaf0  calls 0x0b25fc
0ddaf4  calls 0x0ce796
0ddaf8  calls 0x0ce642
0ddafc  calls 0x0ce8d4
0ddb00  calls 0x0c91a0
0ddb04  calls 0x0c8f9e
0ddb08  calls 0x0b7dcc
0ddb0c  calls 0x0adaac
0ddb10  calls 0x0c8f9e
0ddb14  calls 0x0a9af8
0ddb18  calls 0x0a9456
0ddb1c  calls 0x0aa962
0ddb20  calls 0x0db584
0ddb24  calls 0x09adec
0ddb28  calls 0x09ffc8
0ddb2c  calls 0x09494a
0ddb30  calls 0x0c6354
0ddb34  calls 0x0c62ee
0ddb38  calls 0x0c5cfa
0ddb3c  calls 0x0a0566
0ddb40  calls 0x0c759e
0ddb44  calls 0x0c7b40
0ddb48  calls 0x0c5478
0ddb4c  calls 0x09bf82
0ddb50  calls 0x09afea
0ddb54  calls 0x0bcfd2
0ddb58  calls 0x0c83de
0ddb5c  calls 0x0d9114
0ddb60  rets
*/
