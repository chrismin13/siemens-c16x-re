// lam_task_b @ 0d7b62  (78 bytes)

/* task 0x26 (10 ms): lam_o2_up_signal (0d8b66), O2/trim diagnostics (every 10th pass), circuit
   tests, lam_o2_up_switch_count (0d8e72), lam_mon_steady_check, lam_trim_mon, lam_cat_mon_sm,
   lam_cl_ctrl_step (0c2a00), lam_ltft_adapt (0c2b8a); 0xCBF6 = 9..0 divider */

void lam_task_b(void)

{
  lam_o2_up_signal();
  if (v_lam_div10 == '\0') {
    lam_o2_up_range_diag();
    lam_o2_up_fc_diag();
    lam_fuel_trim_diag();
  }
  lam_o2_up_circuit_test();
  lam_o2_down_circuit_test();
  if ((v_lam_cl_flags & 1) != 0) {
    lam_o2_up_switch_count();
  }
  lam_mon_steady_check();
  lam_trim_mon();
  lam_cat_mon_sm();
  lam_cl_ctrl_step();
  lam_ltft_adapt();
  if (v_lam_div10 == '\0') {
    v_lam_div10 = 9;
    return;
  }
  v_lam_div10 = v_lam_div10 + -1;
  return;
}


/* ---- disassembly ----
0d7b62  calls 0x0d8b66
0d7b66  movb RL1,0xcbf6
0d7b6a  jmpr cc_NE,0x0d7b78
0d7b6c  calls 0x0c3510
0d7b70  calls 0x0c35e6
0d7b74  calls 0x0c36f8
0d7b78  LAB_0d7b78: calls 0x0d8298
0d7b7c  calls 0x0d7cd6
0d7b80  jnb 0xfdb6.0x0,0x0d7b88
0d7b84  calls 0x0d8e72
0d7b88  LAB_0d7b88: calls 0x0c9966
0d7b8c  calls 0x0c9eb0
0d7b90  calls 0x0c9af0
0d7b94  calls 0x0c2a00
0d7b98  calls 0x0c2b8a
0d7b9c  movb RL1,0xcbf6
0d7ba0  jmpr cc_NE,0x0d7baa
0d7ba2  movb RL2,#0x9
0d7ba4  movb 0xcbf6,RL2
0d7ba8  rets
0d7baa  LAB_0d7baa: addb 0xcbf6,0xff1e
0d7bae  rets
*/
