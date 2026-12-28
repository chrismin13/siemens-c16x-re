// sys_set_fd88_0_3 @ 0d4fb0  (10 bytes)

/* Sets 0xFD88 bits 0 to 3 (blocks all four coils); nothing calls it [dead code] */

void sys_set_fd88_0_3(void)

{
  DAT_00fd88 = DAT_00fd88 | 0xf;
  return;
}


/* ---- disassembly ----
0d4fb0  bset 0xfd88.0x0
0d4fb2  bset 0xfd88.0x1
0d4fb4  bset 0xfd88.0x2
0d4fb6  bset 0xfd88.0x3
0d4fb8  rets
*/
