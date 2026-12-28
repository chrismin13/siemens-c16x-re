// sys_set_fdc2_4 @ 0d4fa2  (4 bytes)

/* Runs when the 10 ms timer 0xF616 ends: sets 0xFDC2.4 = battery voltage has been normal for 2 s
   (0x702EA) */

void sys_set_fdc2_4(void)

{
  v_eng_flags2 = v_eng_flags2 | 0x10;
  return;
}


/* ---- disassembly ----
0d4fa2  bset 0xfdc2.0x4
0d4fa4  rets
*/
