// sys_task_42_1s_q3_a @ 0d2aac  (70 bytes)

/* Task 0x42 (1 s Q3 ign/ETC/coil/cam): ign temp corr 0b45ae/0b33ee, ETC post-off timer 0d51fc, tq
   1s 0d949e, coil cal reload 0e6526, cam flush 0bcf42, +11 slow tasks */

void sys_task_42_1s_q3_a(void)

{
  eng_stationary_mon_1s();
  ign_temp_corr_base();
  ign_coolant_ofs();
  obd_inh_stub_1s();
  thr_adapt_postoff_1s();
  tq_flag_fd82_8_1s();
  obd_fault_summary_1s();
  ign_coil_diag_cal_reload();
  diag_runtime_min_1s();
  lam_trim_diag_peak_1s();
  odo_trip_1s();
  fuel_vid_trim_1s();
  air_ve_mode_init_1s();
  obd_cat_evap_inhibit_1s();
  thr_diag_inhibit_1s();
  cam_flush_1s_tick();
  lam_o2_dn_ready_deb_1s();
  return;
}


/* ---- disassembly ----
0d2aac  calls 0x0acc92
0d2ab0  calls 0x0b45ae
0d2ab4  calls 0x0b33ee
0d2ab8  calls 0x09ffca
0d2abc  calls 0x0d51fc
0d2ac0  calls 0x0d949e
0d2ac4  calls 0x0ce566
0d2ac8  calls 0x0e6526
0d2acc  calls 0x09f44a
0d2ad0  calls 0x0ce3c0
0d2ad4  calls 0x0ab6ce
0d2ad8  calls 0x09ae2c
0d2adc  calls 0x0c7d3a
0d2ae0  calls 0x09c0f8
0d2ae4  calls 0x09b902
0d2ae8  calls 0x0bcf42
0d2aec  calls 0x0c6842
0d2af0  rets
*/
