// fuel_start_adapt_reset_init @ 0aacc8  (10 bytes)

/* reset + init of the cold-start adaptation */

void fuel_start_adapt_reset_init(void)

{
  fuel_start_adapt_reset();
  fuel_start_adapt_init();
  return;
}


/* ---- disassembly ----
0aacc8  calla cc_UC,0x0ab392
0aaccc  calla cc_UC,0x0ab3f8
0aacd0  rets
*/
