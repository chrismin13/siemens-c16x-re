// cat_heat_crank_reset @ 0a7744  (6 bytes)

/* Crank-start hook (0ddd88): invokes cat_heat_state_reset 0a7968 */

void cat_heat_crank_reset(void)

{
  cat_heat_state_reset();
  return;
}


/* ---- disassembly ----
0a7744  calla cc_UC,0x0a7968
0a7748  rets
*/
