// eng_tmr28_crank_clr @ 0acd28  (6 bytes)

/* Crank start hook: stops 100 ms timer 2 (0xF80A=0) */

void eng_tmr28_crank_clr(void)

{
  DAT_00f80a = 0;
  return;
}


/* ---- disassembly ----
0acd28  mov 0xf80a,0xff1c
0acd2c  rets
*/
