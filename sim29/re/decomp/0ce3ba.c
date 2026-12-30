// lam_trim_diag_nvm_clr @ 0ce3ba  (6 bytes)

/* NVM adapt clear hook (0dde54): clears oil-dilution inhibit counter 0xC283=0 */

void lam_trim_diag_nvm_clr(void)

{
  DAT_00c283 = 0;
  return;
}


/* ---- disassembly ----
0ce3ba  movb 0xc283,0xff1c
0ce3be  rets
*/
