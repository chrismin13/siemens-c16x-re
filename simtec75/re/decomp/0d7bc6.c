// lam_start_init @ 0d7bc6  (34 bytes)

/* crank start init (called from 0d98ba): copies LTFT snapshot (0c2962), resets O2 circuit tests,
   calls lam_ofs_init (0d7890), resets heaters/diags */

void lam_start_init(void)

{
  lam_heater_diag_init();
  lam_ltft_snap_copy();
  lam_o2_down_test_init();
  lam_o2_up_test_init();
  lam_ofs_init();
  lam_o2h_front_reset();
  lam_o2_down_diag_init();
  lam_o2h_rear_reset();
  return;
}


/* ---- disassembly ----
0d7bc6  calls 0x0d8ab6
0d7bca  calls 0x0c2962
0d7bce  calls 0x0d7c6c
0d7bd2  calls 0x0d822e
0d7bd6  calls 0x0d7890
0d7bda  calls 0x0c43fa
0d7bde  calls 0x0d877c
0d7be2  calls 0x0c404c
0d7be6  rets
*/
