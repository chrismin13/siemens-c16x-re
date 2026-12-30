// sys_task_43_1s_q3_b @ 0d2af2  (50 bytes)

/* Task 0x43 (1 s Q3 exh/immo/fuel): ign exh lim 0b396a, cat ambient prep 0d33b4, immo 1s 0b649c,
   fuel 1s 0dc746, +6 slow monitors */

void sys_task_43_1s_q3_b(void)

{
  char cVar1;
  
  ign_exh_temp_retard_lim();
  obd_task_1s_group();
  obd_first_fail_clr_1s();
  cool_oil_temp_copy_1s();
  lam_postcat_diag_1s();
  lam_o2_up_thresh_calc_1s();
  cat_ambient_prep_1s();
  cVar1 = DAT_00d7f8;
  if (cVar1 != '\0') {
    imm_task_1s_timers();
  }
  ac_amb_temp_filt_1s();
  fuel_tc_timers_1s();
  return;
}


/* ---- disassembly ----
0d2af2  calls 0x0b396a
0d2af6  calls 0x0b039e
0d2afa  calls 0x0b1354
0d2afe  calls 0x0cff58
0d2b02  calls 0x0ce662
0d2b06  calls 0x0cf764
0d2b0a  calls 0x0d33b4
0d2b0e  movb RL4,0xd7f8
0d2b12  cmpb RL4,#0x0
0d2b14  jmpr cc_EQ,0x0d2b1a
0d2b16  calls 0x0b649c
0d2b1a  LAB_0d2b1a: calls 0x09d7d0
0d2b1e  calls 0x0dc746
0d2b22  rets
*/
