// cat_diag_nvm_clear @ 0ce2b8  (10 bytes)

/* NVM adapt clear hook (0dde54): clears catalyst monitor NVM score 0xCF78 and completion count
   0xCF8C */

void cat_diag_nvm_clear(void)

{
  DAT_00cf78 = 0;
  DAT_00cf8c = 0;
  return;
}


/* ---- disassembly ----
0ce2b8  movb 0xcf78,0xff1c
0ce2bc  movb 0xcf8c,0xff1c
0ce2c0  rets
*/
