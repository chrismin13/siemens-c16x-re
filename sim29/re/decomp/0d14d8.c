// fuel_soak_fac_boot_init @ 0d14d8  (10 bytes)

/* Boot init (0dd90c): sets soak fuel enrichment factor 0xE2EF = 0x80 (1.0x) */

void fuel_soak_fac_boot_init(void)

{
  v_fuel_soak_fac = 0x80;
  return;
}


/* ---- disassembly ----
0d14d8  movb RL4,#0x80
0d14dc  movb 0xe2ef,RL4
0d14e0  rets
*/
