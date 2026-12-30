// idle_ctrl_init_crank @ 0b79b6  (6 bytes)

/* Crank/stall init (0ddcb2) wrapper calling idle_ctrl_flags_init (0b79bc) */

void idle_ctrl_init_crank(void)

{
  idle_ctrl_flags_init();
  return;
}


/* ---- disassembly ----
0b79b6  calls 0x0b79bc
0b79ba  rets
*/
