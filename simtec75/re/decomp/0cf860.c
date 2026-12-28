// fuel_start_adapt_stop @ 0cf860  (14 bytes)

/* clears start-adapt segment counter and period */

void fuel_start_adapt_stop(void)

{
  v_temp_flags = v_temp_flags & 0x7fff;
  v_tps_start_flags = v_tps_start_flags & 0xfffe;
  v_start_adapt_segs = 0;
  v_start_adapt_period = 0xffff;
  return;
}


/* ---- disassembly ----
0cf860  bclr 0xfd68.0xf
0cf862  bclr 0xfd6a.0x0
0cf864  mov 0xe484,0xff1c
0cf868  mov 0xe486,0xff1e
0cf86c  rets
*/
