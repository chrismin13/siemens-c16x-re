// idle_adapt_clr_a @ 0b6fb4  (38 bytes)

/* Clear all 9 NVM-backed idle-speed adaptation words 0xC2CC..0xC2DC (called by 0dde54) */

void idle_adapt_clr_a(void)

{
  v_idle_adapt_base = 0;
  v_idle_adapt_acc = 0;
  DAT_00c2d4 = 0;
  v_idle_adapt_load = 0;
  DAT_00c2d6 = 0;
  DAT_00c2d8 = 0;
  DAT_00c2da = 0;
  DAT_00c2dc = 0;
  DAT_00c2d0 = 0;
  return;
}


/* ---- disassembly ----
0b6fb4  mov 0xc2cc,0xff1c
0b6fb8  mov 0xc2d2,0xff1c
0b6fbc  mov 0xc2d4,0xff1c
0b6fc0  mov 0xc2ce,0xff1c
0b6fc4  mov 0xc2d6,0xff1c
0b6fc8  mov 0xc2d8,0xff1c
0b6fcc  mov 0xc2da,0xff1c
0b6fd0  mov 0xc2dc,0xff1c
0b6fd4  mov 0xc2d0,0xff1c
0b6fd8  rets
*/
