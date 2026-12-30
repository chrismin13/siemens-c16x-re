// cat_temp_warm_reset @ 0d3390  (10 bytes)

/* Warm-reset NVM init (0dde54): initializes stored catalyst temp 0xC36E = 0xF1FC8 */

void cat_temp_warm_reset(void)

{
  v_cat_temp_at_stop = DAT_0f1fc8;
  return;
}


/* ---- disassembly ----
0d3390  mov r4,0x1fc8
0d3394  mov 0xc36e,r4
0d3398  rets
*/
