// fuel_boot_init_d00c @ 0affec  (10 bytes)

/* Boot init: initializes 0xD00C = 0x0400 (1.0 unity factor) */

void fuel_boot_init_d00c(void)

{
  DAT_00d00c = 0x400;
  return;
}


/* ---- disassembly ----
0affec  mov r4,#0x400
0afff0  mov 0xd00c,r4
0afff4  rets
*/
