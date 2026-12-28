// catstart_lean_timer_cb @ 0d688a  (4 bytes)

/* 100 ms timer 6 (0xF630) expired: clear 0xFDC4.12, ends the lean cold-start fuel offset */

void catstart_lean_timer_cb(void)

{
  v_start_gear_flags = v_start_gear_flags & 0xefff;
  return;
}


/* ---- disassembly ----
0d688a  bclr 0xfdc4.0xc
0d688c  rets
*/
