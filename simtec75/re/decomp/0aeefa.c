// ac_flag_fd2c6_clear @ 0aeefa  (4 bytes)

/* end of the 4 s brake-vacuum cut-out (timer 0xF65C): clears 0xFD2C.6, the compressor may run again
   if nothing else blocks it */

void ac_flag_fd2c6_clear(void)

{
  DAT_00fd2c = DAT_00fd2c & 0xffbf;
  return;
}


/* ---- disassembly ----
0aeefa  bclr 0xfd2c.0x6
0aeefc  rets
*/
