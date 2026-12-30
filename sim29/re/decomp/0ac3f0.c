// sys_selftest_cnt_clr @ 0ac3f0  (18 bytes)

/* NVM adapt clear hook: clears background self-test checksum & queue-overflow counters 0xC2BE..C2C4
    */

void sys_selftest_cnt_clr(void)

{
  DAT_00c2be = 0;
  DAT_00c2c0 = 0;
  DAT_00c2c2 = 0;
  DAT_00c2c4 = 0;
  return;
}


/* ---- disassembly ----
0ac3f0  mov 0xc2be,0xff1c
0ac3f4  mov 0xc2c0,0xff1c
0ac3f8  mov 0xc2c2,0xff1c
0ac3fc  mov 0xc2c4,0xff1c
0ac400  rets
*/
