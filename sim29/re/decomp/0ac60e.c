// air_ve_baro_boot_init @ 0ac60e  (6 bytes)

/* Boot init: calls 0ac614 to compute initial barometric VE correction factors */

void air_ve_baro_boot_init(void)

{
  air_ve_baro_corr_calc();
  return;
}


/* ---- disassembly ----
0ac60e  calls 0x0ac614
0ac612  rets
*/
