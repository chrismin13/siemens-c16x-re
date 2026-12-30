// fuel_warmup_boot_init @ 0d4998  (10 bytes)

/* Boot init (0dd90c): sets warmup fuel enrichment factor 0xD2C8 = 0x4000 (1.0x) */

void fuel_warmup_boot_init(void)

{
  v_fuel_warmup_fac = 0x4000;
  return;
}


/* ---- disassembly ----
0d4998  mov r4,#0x4000
0d499c  mov 0xd2c8,r4
0d49a0  rets
*/
