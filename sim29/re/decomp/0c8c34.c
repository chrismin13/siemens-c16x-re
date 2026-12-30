// air_thr_rate_reset @ 0c8c34  (10 bytes)

/* Segment start hook (0ddde6): zeroes throttle rate 0xD0CA = 0xD0D2 = 0 */

void air_thr_rate_reset(void)

{
  v_air_thr_rate = 0;
  DAT_00d0d2 = 0;
  return;
}


/* ---- disassembly ----
0c8c34  mov 0xd0ca,0xff1c
0c8c38  mov 0xd0d2,0xff1c
0c8c3c  rets
*/
