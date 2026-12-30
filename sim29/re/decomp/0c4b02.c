// lam_boot_init_group @ 0c4b02  (18 bytes)

/* Boot hook (0dd90c): calls 0c4c2c, 0c644e, 0c3108, 0c68f6 */

void lam_boot_init_group(void)

{
  lam_nvm_restore();
  lam_o2_dn_boot_clr();
  lam_pi_ctrl_reset();
  lam_htr1_zero_duty();
  return;
}


/* ---- disassembly ----
0c4b02  calls 0x0c4c2c
0c4b06  calls 0x0c644e
0c4b0a  calls 0x0c3108
0c4b0e  calls 0x0c68f6
0c4b12  rets
*/
