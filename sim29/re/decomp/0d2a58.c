// sys_task_33_1s_thermal @ 0d2a58  (46 bytes)

/* Task 0x33 (1 s Q2 thermal models & starter): 0ce79a, cat/EGT temp 0d2cee, fuel 1s 0d3c98, oil
   temp 0d4dde, starter 1s 0d243c, +6 slow monitors */

void sys_task_33_1s_thermal(void)

{
  lam_postcat_inhibit_1s();
  cat_temp_model_1s();
  fuel_task_1s_coord();
  amb_temp_filt_1s();
  cool_thst_ctrl_1s();
  cool_thst_target_1s();
  lam_htr1_ctrl_1s();
  gear_trans_type_1s();
  drv_clutch_sw_diag_1s();
  cool_oil_temp_model_1s();
  io_starter_maxtime_1s();
  return;
}


/* ---- disassembly ----
0d2a58  calls 0x0ce79a
0d2a5c  calls 0x0d2cee
0d2a60  calls 0x0d3c98
0d2a64  calls 0x09ed64
0d2a68  calls 0x0ab932
0d2a6c  calls 0x0ac1be
0d2a70  calls 0x0c6918
0d2a74  calls 0x0a037a
0d2a78  calls 0x09c2ce
0d2a7c  calls 0x0d4dde
0d2a80  calls 0x0d243c
0d2a84  rets
*/
