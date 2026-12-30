// cat_heat_stop_reset @ 0a774a  (6 bytes)

/* Engine-stop hook (0ddcb2): invokes cat_heat_state_reset 0a7968 */

void cat_heat_stop_reset(void)

{
  cat_heat_state_reset();
  return;
}


/* ---- disassembly ----
0a774a  calla cc_UC,0x0a7968
0a774e  rets
*/
