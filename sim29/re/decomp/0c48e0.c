// lam_kl15_off_wrap @ 0c48e0  (6 bytes)

/* KL15-off hook (0ddc80) jumping to lam_nvm_save (0c4c70) */

void lam_kl15_off_wrap(void)

{
  lam_nvm_save();
  return;
}


/* ---- disassembly ----
0c48e0  calls 0x0c4c70
0c48e4  rets
*/
