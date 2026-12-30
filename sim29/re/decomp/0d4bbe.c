// fuel_wallfilm_boot_init @ 0d4bbe  (6 bytes)

/* Boot init (0dd90c): wrapper calling fuel_wallfilm_reset_all (0d4d00) */

void fuel_wallfilm_boot_init(void)

{
  fuel_wallfilm_reset_all();
  return;
}


/* ---- disassembly ----
0d4bbe  calla cc_UC,0x0d4d00
0d4bc2  rets
*/
