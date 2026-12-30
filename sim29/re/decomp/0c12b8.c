// knk_ctrl_boot_init @ 0c12b8  (6 bytes)

/* Boot hook (0dd90c): wrapper calling knk_ctrl_init (0c1c7c) */

void knk_ctrl_boot_init(void)

{
  knk_ctrl_init();
  return;
}


/* ---- disassembly ----
0c12b8  calla cc_UC,0x0c1c7c
0c12bc  rets
*/
