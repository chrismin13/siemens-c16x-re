// sys_nvm_adapt_clear_hook @ 0dde54  (114 bytes)

/* NVM/clear hook (via 0cd912): calls 28 adaptation/counter reset routines (incl.
   tq_l1_softlim_cnt_clear 0da82a) on cold boot or clear */

void sys_nvm_adapt_clear_hook(void)

{
  sys_selftest_cnt_clr();
  ac_equip_flag_clear();
  air_adapt_nvm_clear();
  air_maf_nvm_clear();
  eng_time_nvm_clear();
  gear_nvm_clear();
  misf_flywheel_nvm_clear();
  misf_adapt_nvm_clear();
  misf_flywheel_nvm_clear();
  misf_adapt_nvm_stub();
  lam_trim_diag_nvm_clr();
  thr_adapt_warm_nvm_init();
  idle_adapt_clr_a();
  obd_nvm_full_reset();
  diag_hist_nvm_clear();
  cat_temp_nvm_init();
  lam_nvm_clear_group();
  lam_adapt_nvm_clear();
  cool_fan_exercise_nvm_clr();
  cam_nvm_adapt_clear();
  cam_crk_tooth_nvm_clear();
  alt_temp_nvm_clear();
  tq_l1_softlim_cnt_clear();
  fuel_soak_temp_nvm_init();
  cat_diag_nvm_clear();
  cat_temp_warm_reset();
  air_baro_nvm_clear();
  diag_proc_fault_nvm_clr();
  return;
}


/* ---- disassembly ----
0dde54  calls 0x0ac3f0
0dde58  calls 0x09d696
0dde5c  calls 0x0c82e0
0dde60  calls 0x0c8f98
0dde64  calls 0x09fed2
0dde68  calls 0x0a0008
0dde6c  calls 0x0cbcf2
0dde70  calls 0x0c9d10
0dde74  calls 0x0cbcf2
0dde78  calls 0x0cbca0
0dde7c  calls 0x0ce3ba
0dde80  calls 0x0d5164
0dde84  calls 0x0b6fb4
0dde88  calls 0x0b0304
0dde8c  calls 0x09f34a
0dde90  calls 0x0d2ca6
0dde94  calls 0x0c4afc
0dde98  calls 0x0c3d8c
0dde9c  calls 0x0a7a84
0ddea0  calls 0x0bd0e4
0ddea4  calls 0x0a0c88
0ddea8  calls 0x09e96a
0ddeac  calls 0x0da82a
0ddeb0  calls 0x0d15d2
0ddeb4  calls 0x0ce2b8
0ddeb8  calls 0x0d3390
0ddebc  calls 0x09eeec
0ddec0  calls 0x09f37a
0ddec4  rets
*/
