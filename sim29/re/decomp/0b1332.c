// obd_dc_start_monitors @ 0b1332  (26 bytes)

/* Called by 0afc38 on driving-cycle start: resets fuel/O2/misfire monitors (0ce8ac, 0cf216, 0cf1d0,
   0ce2c2, 09bf82, 0c9cf4) */

void obd_dc_start_monitors(void)

{
  lam_diag_inhibit_b_clr();
  lam_o2_dn_htr_diag_clr();
  lam_o2_up_htr_diag_clr();
  cat_diag_clear_cb();
  misf_eval_reset();
  misf_rev_cnt_clear();
  return;
}


/* ---- disassembly ----
0b1332  calls 0x0ce8ac
0b1336  calls 0x0cf216
0b133a  calls 0x0cf1d0
0b133e  calls 0x0ce2c2
0b1342  calls 0x09bf82
0b1346  calls 0x0c9cf4
0b134a  rets
*/
