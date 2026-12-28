// ac_restart_delay_clear @ 0aefbe  (8 bytes)

/* engine stopped (from eng_stop_init): compressor not released and its restart timer 0xF652
   cleared; the next engine start loads the timer again (ac_restart_delay) */

void ac_restart_delay_clear(void)

{
  v_ac_flags = v_ac_flags & 0xefff;
  DAT_00f652 = 0;
  return;
}


/* ---- disassembly ----
0aefbe  bclr 0xfd9a.0xc
0aefc0  mov 0xf652,0xff1c
0aefc4  rets
*/
