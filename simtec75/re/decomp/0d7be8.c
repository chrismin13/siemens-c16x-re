// lam_boot_init @ 0d7be8  (26 bytes)

/* boot init (called from 0dcd76): resets O2 circuit tests, calls lam_ctrl_stop_reset (0c2970),
   resets heaters/diags */

void lam_boot_init(void)

{
  lam_o2_up_test_init_b();
  lam_o2_down_test_init_b();
  lam_ctrl_stop_reset();
  lam_o2h_front_reset();
  lam_o2h_rear_reset();
  lam_o2_down_diag_clr2();
  return;
}


/* ---- disassembly ----
0d7be8  calls 0x0d81c4
0d7bec  calls 0x0d7c02
0d7bf0  calls 0x0c2970
0d7bf4  calls 0x0c43fa
0d7bf8  calls 0x0c404c
0d7bfc  calls 0x0d8772
0d7c00  rets
*/
