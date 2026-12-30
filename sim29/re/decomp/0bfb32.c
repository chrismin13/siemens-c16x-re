// knk_window_stop_reset @ 0bfb32  (6 bytes)

/* Engine-stop hook (0ddcb2): wrapper calling knk_window_reset (0bfe42) */

void knk_window_stop_reset(void)

{
  knk_window_reset();
  return;
}


/* ---- disassembly ----
0bfb32  calls 0x0bfe42
0bfb36  rets
*/
