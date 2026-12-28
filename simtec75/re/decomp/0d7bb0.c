// lam_stop_init @ 0d7bb0  (22 bytes)

/* engine stop init (called from 0d97a8): stops heaters, clears diagnostics, calls
   lam_ctrl_stop_reset (0c2970) */

void lam_stop_init(void)

{
  lam_o2h_front_stop();
  lam_heater_diag_clear();
  lam_ctrl_stop_reset();
  lam_o2h_rear_stop();
  lam_o2_down_diag_clear();
  return;
}


/* ---- disassembly ----
0d7bb0  calls 0x0c43c4
0d7bb4  calls 0x0d8b26
0d7bb8  calls 0x0c2970
0d7bbc  calls 0x0c4022
0d7bc0  calls 0x0d87e2
0d7bc4  rets
*/
