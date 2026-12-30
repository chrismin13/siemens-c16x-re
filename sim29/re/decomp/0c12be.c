// knk_ctrl_stop_reset @ 0c12be  (6 bytes)

/* Engine-stop hook (0ddcb2): wrapper calling knk_ctrl_init (0c1c7c) */

void knk_ctrl_stop_reset(void)

{
  knk_ctrl_init();
  return;
}


/* ---- disassembly ----
0c12be  calla cc_UC,0x0c1c7c
0c12c2  rets
*/
