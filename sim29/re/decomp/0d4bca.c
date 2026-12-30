// fuel_wallfilm_crank_init @ 0d4bca  (6 bytes)

/* Run-to-crank hook (0dddec): wrapper calling fuel_wallfilm_reset_all (0d4d00) */

void fuel_wallfilm_crank_init(void)

{
  fuel_wallfilm_reset_all();
  return;
}


/* ---- disassembly ----
0d4bca  calla cc_UC,0x0d4d00
0d4bce  rets
*/
