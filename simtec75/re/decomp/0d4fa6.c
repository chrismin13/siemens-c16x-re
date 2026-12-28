// sys_clear_fd88_0_3 @ 0d4fa6  (10 bytes)

/* Clears 0xFD88 bits 0 to 3, which allows all four ignition coils again. Called when the ignition
   was switched off (0dfa86, 0dfb4c, 0dfc24) */

void sys_clear_fd88_0_3(void)

{
  DAT_00fd88 = DAT_00fd88 & 0xfff0;
  return;
}


/* ---- disassembly ----
0d4fa6  bclr 0xfd88.0x0
0d4fa8  bclr 0xfd88.0x1
0d4faa  bclr 0xfd88.0x2
0d4fac  bclr 0xfd88.0x3
0d4fae  rets
*/
