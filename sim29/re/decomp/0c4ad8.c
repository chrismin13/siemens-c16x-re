// lam_stall_reset_group @ 0c4ad8  (18 bytes)

/* Stall/stop hook (0ddcb2): calls 0c3108, 0c75a4, 0c68c4, 0c6456 */

void lam_stall_reset_group(void)

{
  lam_pi_ctrl_reset();
  lam_o2_up_stall_init();
  lam_htr1_stall_off();
  lam_o2_dn_stall_clr();
  return;
}


/* ---- disassembly ----
0c4ad8  calls 0x0c3108
0c4adc  calls 0x0c75a4
0c4ae0  calls 0x0c68c4
0c4ae4  calls 0x0c6456
0c4ae8  rets
*/
