// ign_cc3e_clear @ 0dcc2c  (10 bytes)

/* Sets the two spark corrections 0xCC3E and 0xCC3F to 0. Nothing else writes them, so these terms
   of the main and optimum angle (0b9bee, 0ba132) are always 0 */

void ign_cc3e_clear(void)

{
  DAT_00cc3e = 0;
  DAT_00cc3f = 0;
  return;
}


/* ---- disassembly ----
0dcc2c  movb 0xcc3e,0xff1c
0dcc30  movb 0xcc3f,0xff1c
0dcc34  rets
*/
