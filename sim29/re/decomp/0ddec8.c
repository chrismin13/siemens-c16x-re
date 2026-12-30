// sys_nvm_dtc_clear_hook @ 0ddec8  (22 bytes)

/* NVM/clear hook (via 0cd912/0ddede): calls 5 diagnostic/fault-memory reset routines (0c12a8,
   0bfb22, 0d5128, 09f358, 0cd908) */

void sys_nvm_dtc_clear_hook(void)

{
  knk_adapt_nvm_zero();
  knk_ic_gain_adapt_zero();
  thr_adapt_cold_nvm_init();
  diag_runtime_dtc_clear();
  nvm_restore_cnt_clear();
  return;
}


/* ---- disassembly ----
0ddec8  calls 0x0c12a8
0ddecc  calls 0x0bfb22
0dded0  calls 0x0d5128
0dded4  calls 0x09f358
0dded8  calls 0x0cd908
0ddedc  rets
*/
