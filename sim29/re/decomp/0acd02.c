// eng_tmr28_stop_exit @ 0acd02  (6 bytes)

/* Engine stop & run-exit hook: stops 100 ms timer 2 (0xF80A=0) */

void eng_tmr28_stop_exit(void)

{
  DAT_00f80a = 0;
  return;
}


/* ---- disassembly ----
0acd02  mov 0xf80a,0xff1c
0acd06  rets
*/
