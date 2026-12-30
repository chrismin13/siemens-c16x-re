// cat_heat_run_exit_reset @ 0a773e  (6 bytes)

/* Engine run-exit hook (0dddec): invokes cat_heat_state_reset 0a7968 */

void cat_heat_run_exit_reset(void)

{
  cat_heat_state_reset();
  return;
}


/* ---- disassembly ----
0a773e  calla cc_UC,0x0a7968
0a7742  rets
*/
