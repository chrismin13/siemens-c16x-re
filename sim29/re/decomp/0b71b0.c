// idle_adapt_clr_b @ 0b71b0  (38 bytes)

/* Clear all 9 NVM-backed idle-speed adaptation words 0xC2CC..0xC2DC (called by 09b054) */

void idle_adapt_clr_b(void)

{
  v_idle_adapt_load = 0;
  v_idle_adapt_base = 0;
  DAT_00c2d0 = 0;
  DAT_00c2d6 = 0;
  DAT_00c2d8 = 0;
  v_idle_adapt_acc = 0;
  DAT_00c2d4 = 0;
  DAT_00c2da = 0;
  DAT_00c2dc = 0;
  return;
}


/* ---- disassembly ----
0b71b0  mov 0xc2ce,0xff1c
0b71b4  mov 0xc2cc,0xff1c
0b71b8  mov 0xc2d0,0xff1c
0b71bc  mov 0xc2d6,0xff1c
0b71c0  mov 0xc2d8,0xff1c
0b71c4  mov 0xc2d2,0xff1c
0b71c8  mov 0xc2d4,0xff1c
0b71cc  mov 0xc2da,0xff1c
0b71d0  mov 0xc2dc,0xff1c
0b71d4  rets
*/
