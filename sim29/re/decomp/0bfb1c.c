// knk_window_boot_init @ 0bfb1c  (6 bytes)

/* Boot hook (0dd90c): wrapper calling knk_window_reset (0bfe42) */

void knk_window_boot_init(void)

{
  knk_window_reset();
  return;
}


/* ---- disassembly ----
0bfb1c  calls 0x0bfe42
0bfb20  rets
*/
