// sys_task_26_100ms_sens @ 0d2992  (66 bytes)

/* Task 0x26 (100 ms Q2 sensors/ECT/IAT/fuel): Ubatt diag 0dacec, 09feda, fuel 100ms 0d3c8a, ECT
   model 0d37de, ECT diag 0d2b24/0d2be0, IAT diag 0d4a14, slow-sensor RR 0d394c, +8 OBD/air calls */

void sys_task_26_100ms_sens(void)

{
  obd_ubatt_diag();
  eng_time_run_100ms();
  fuel_task_100ms_coord();
  sens_ect_model_100ms();
  sens_ect_circuit_diag();
  sens_ect_plaus_diag();
  sens_iat_circuit_diag();
  sens_slow_100ms_rr();
  cat_heat_sm_100ms();
  lam_diag_inhibit_100ms();
  cool_thst_diag_100ms();
  cool_thst_ctrl_100ms();
  air_density_adapt_100ms();
  sys_qovf_cnt_100ms();
  lam_o2_diag_arb_100ms();
  fuel_vid_trim_100ms();
  return;
}


/* ---- disassembly ----
0d2992  calls 0x0dacec
0d2996  calls 0x09feda
0d299a  calls 0x0d3c8a
0d299e  calls 0x0d37de
0d29a2  calls 0x0d2b24
0d29a6  calls 0x0d2be0
0d29aa  calls 0x0d4a14
0d29ae  calls 0x0d394c
0d29b2  calls 0x0a7750
0d29b6  calls 0x0c4b14
0d29ba  calls 0x0a07d2
0d29be  calls 0x0a058e
0d29c2  calls 0x0c7d44
0d29c6  calls 0x0ac5ba
0d29ca  calls 0x0c638c
0d29ce  calls 0x09ae8e
0d29d2  rets
*/
