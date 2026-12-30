// air_dens_boot_init @ 0ac6c0  (6 bytes)

/* Boot init: calls 0ac6c6 to initialize charge-temperature air density factor */

void air_dens_boot_init(void)

{
  air_dens_temp_corr();
  return;
}


/* ---- disassembly ----
0ac6c0  calls 0x0ac6c6
0ac6c4  rets
*/
