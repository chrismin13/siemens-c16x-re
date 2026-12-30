// lam_nvm_clear_group @ 0c4afc  (6 bytes)

/* Cold/NVM reset hook (0dde54): calls lam_postcat_nvm_clear (0c50ea) */

void lam_nvm_clear_group(void)

{
  lam_postcat_nvm_clear();
  return;
}


/* ---- disassembly ----
0c4afc  calls 0x0c50ea
0c4b00  rets
*/
