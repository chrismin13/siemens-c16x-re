// sys_kl15_on_init_all @ 0ddb62  (286 bytes)

/* KL15-on hook (via 09a416): calls ~56 subsystem *_init_kl15 routines on ignition key-on (incl.
   mon_init, tq_gear_limit, tq_l1_softlim_reset, sens_vref, sys_vid, lam_o2_diag) */

void sys_kl15_on_init_all(void)

{
  obd_dc_end_hook();
  obd_kl15_init_group();
  obd_fuel_sys_kl15_clr();
  cool_byp_diag_kl15_init();
  sys_powerdown_kl15_on();
  io_fpump_kl15_on();
  io_fpump_diag_kl15();
  can_nm_kl15_on();
  can_app_kl15_on();
  lam_o2_diag_init_kl15();
  misf_kl15_init();
  misf_adapt_dtc_kl15_clear();
  misf_dtc_kl15_clear();
  lam_trim_diag_kl15_init();
  imm_init_keyon();
  sens_pedal_diag_kl15_init();
  sens_pedal_kickdn_kl15_init();
  sens_pedal_brk_kl15_init();
  sens_pedal_kl15_init();
  sens_vref_init_kl15();
  thr_safety_pin_kl15_init();
  thr_pid_kl15_init();
  thr_track_diag_kl15_init();
  thr_cutoff_flag_kl15();
  thr_tps_diag_wakeup_init();
  thr_adapt_wakeup_init();
  air_thr_sp_kl15_clr();
  mon_init();
  sens_ect_wakeup_init();
  alt_temp_kl15_init();
  alt_com_kl15_init();
  alt_lamp_kl15_init();
  tq_gear_limit_init_kl15();
  crk_diag_kl15_init();
  cam_crk_diag_kl15_init();
  io_starter_relay_wakeup_init();
  io_starter_wakeup_init();
  odo_kl15_init();
  lam_diag_inhibit_a_kl15_clr();
  lam_o2_down_resp_kl15_init();
  lam_o2_up_resp_inhibit_kl15_clr();
  lam_o2_up_resp_kl15_init();
  ign_diag_flags_clr_a();
  lam_postcat_diag_kl15_init();
  lam_o2_dn_ref_kl15_sync();
  lam_kl15_on_flag_clr();
  lam_o2_down_inhibit_kl15_clr();
  ign_can_fault_kl15_clr();
  cru_tq_if_wakeup_init();
  obd_inh_ubatt_kl15_clr();
  obd_inh_tq_kl15_clr();
  crk_diag_inhibit_kl15_init();
  obd_inh_cam_kl15_clr();
  air_maf_diag_kl15_init();
  cam_diag_stop_inhibit();
  cam_flush_cnt_clr();
  drv_gear_fault_kl15_init();
  cool_thst_diag_kl15();
  drv_clutch_sw_kl15_init();
  io_main_rly_kl15_init();
  sys_vid_init_kl15();
  fuel_vid_trim_kl15_init();
  tq_l1_softlim_reset_kl15();
  obd_vid_diag_kl15();
  obd_ubatt_low_kl15_init();
  alt_mon_kl15_init();
  cool_fan_diag_kl15_init();
  ac_press_detect_kl15_init();
  ac_equip_probe_kl15_clr();
  ac_relay_diag_kl15_init();
  diag_io_ctrl_kl15_init();
  return;
}


/* ---- disassembly ----
0ddb62  calls 0x0b0392
0ddb66  calls 0x0b0332
0ddb6a  calls 0x0b134e
0ddb6e  calls 0x09c4d6
0ddb72  calls 0x0d12b4
0ddb76  calls 0x0ac768
0ddb7a  calls 0x0aca82
0ddb7e  calls 0x0a6a30
0ddb82  calls 0x0a4e7c
0ddb86  calls 0x0dbf0e
0ddb8a  calls 0x0c9cee
0ddb8e  calls 0x0cbce2
0ddb92  calls 0x0cbc7e
0ddb96  calls 0x0ce394
0ddb9a  calls 0x0b5908
0ddb9e  calls 0x0d0448
0ddba2  calls 0x0d03ce
0ddba6  calls 0x0d1174
0ddbaa  calls 0x0d0000
0ddbae  calls 0x0dadf2
0ddbb2  calls 0x0cced2
0ddbb6  calls 0x09b888
0ddbba  calls 0x0cccde
0ddbbe  calls 0x09b8ce
0ddbc2  calls 0x0d63cc
0ddbc6  calls 0x0d51a0
0ddbca  calls 0x0c895a
0ddbce  calls 0x09494a
0ddbd2  calls 0x0d35f4
0ddbd6  calls 0x09e91a
0ddbda  calls 0x09e64a
0ddbde  calls 0x09e228
0ddbe2  calls 0x0d8b38
0ddbe6  calls 0x0ab098
0ddbea  calls 0x0a0d32
0ddbee  calls 0x0d2626
0ddbf2  calls 0x0d23e6
0ddbf6  calls 0x0ab548
0ddbfa  calls 0x0ce878
0ddbfe  calls 0x0ce912
0ddc02  calls 0x0cf464
0ddc06  calls 0x0cf528
0ddc0a  calls 0x0b25f6
0ddc0e  calls 0x0ce622
0ddc12  calls 0x0c4e6a
0ddc16  calls 0x0c547e
0ddc1a  calls 0x0cef4e
0ddc1e  calls 0x0aff7e
0ddc22  calls 0x0d2302
0ddc26  calls 0x09ff52
0ddc2a  calls 0x09ffa2
0ddc2e  calls 0x0ab460
0ddc32  calls 0x09ff32
0ddc36  calls 0x0c9778
0ddc3a  calls 0x0bbbfa
0ddc3e  calls 0x0bca14
0ddc42  calls 0x0cd718
0ddc46  calls 0x0ac3e6
0ddc4a  calls 0x09c2ca
0ddc4e  calls 0x0a09c4
0ddc52  calls 0x0db28a
0ddc56  calls 0x09ae22
0ddc5a  calls 0x0da842
0ddc5e  calls 0x0db58a
0ddc62  calls 0x09c070
0ddc66  calls 0x09dc2a
0ddc6a  calls 0x0a86a0
0ddc6e  calls 0x0a4d24
0ddc72  calls 0x09d6a4
0ddc76  calls 0x09d448
0ddc7a  calls 0x0adb04
0ddc7e  rets
*/
