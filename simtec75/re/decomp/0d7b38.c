// lam_task_a @ 0d7b38  (42 bytes)

/* task 0x25 (10 ms): lam_o2_down_signal (0d882a), lam_ctrl_enable (0da456), rear-O2 diagnostics
   (every 10th pass), cat_fc_o2_purge_enrich (0c39ac), lam_adapt_steady_detect &
   lam_adapt_mult_learn (every 10th pass) */

void lam_task_a(void)

{
  lam_o2_down_signal();
  lam_ctrl_enable();
  if (v_lam_div10 == '\0') {
    lam_o2_dn_range_diag();
    lam_o2_dn_fc_diag();
  }
  cat_fc_o2_purge_enrich();
  if (v_lam_div10 == '\0') {
    lam_adapt_steady_detect();
    lam_adapt_mult_learn();
  }
  return;
}


/* ---- disassembly ----
0d7b38  calls 0x0d882a
0d7b3c  calls 0x0da456
0d7b40  movb RL1,0xcbf6
0d7b44  jmpr cc_NE,0x0d7b4e
0d7b46  calls 0x0c378c
0d7b4a  calls 0x0c386a
0d7b4e  LAB_0d7b4e: calls 0x0c39ac
0d7b52  movb RL1,0xcbf6
0d7b56  jmpr cc_NE,0x0d7b60
0d7b58  calls 0x0d76f2
0d7b5c  calls 0x0d761a
0d7b60  LAB_0d7b60: rets
*/
