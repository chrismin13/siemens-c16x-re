// idle_ctrl_init_cold @ 0b71d6  (6 bytes)

/* Cold init (0dd90c) wrapper calling idle_ctrl_flags_init (0b79bc) */

void idle_ctrl_init_cold(void)

{
  idle_ctrl_flags_init();
  return;
}


/* ---- disassembly ----
0b71d6  calls 0x0b79bc
0b71da  rets
*/
