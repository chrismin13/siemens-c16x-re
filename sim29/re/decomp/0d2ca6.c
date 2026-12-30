// cat_temp_nvm_init @ 0d2ca6  (6 bytes)

/* Warm-reset NVM init (0dde54): resets restart counter 0xC286 = 0 */

void cat_temp_nvm_init(void)

{
  DAT_00c286 = 0;
  return;
}


/* ---- disassembly ----
0d2ca6  movb 0xc286,0xff1c
0d2caa  rets
*/
