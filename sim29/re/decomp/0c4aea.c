// lam_crank_init_group @ 0c4aea  (18 bytes)

/* Crank hook (0ddd88): calls 0c752a, 0c68f6, 0c50fc, 0c6462 */

void lam_crank_init_group(void)

{
  lam_o2_up_crank_init();
  lam_htr1_zero_duty();
  lam_postcat_crank_init();
  lam_o2_dn_crank_init();
  return;
}


/* ---- disassembly ----
0c4aea  calls 0x0c752a
0c4aee  calls 0x0c68f6
0c4af2  calls 0x0c50fc
0c4af6  calls 0x0c6462
0c4afa  rets
*/
