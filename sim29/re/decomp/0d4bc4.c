// fuel_wallfilm_stall_init @ 0d4bc4  (6 bytes)

/* Engine-stall hook (0ddcb2): wrapper calling fuel_wallfilm_reset_all (0d4d00) */

void fuel_wallfilm_stall_init(void)

{
  fuel_wallfilm_reset_all();
  return;
}


/* ---- disassembly ----
0d4bc4  calla cc_UC,0x0d4d00
0d4bc8  rets
*/
