// cool_fan_timer_cb @ 0b65d4  (4 bytes)

/* callback of 100 ms timer 0xF624: clears 0xFD46.0, which would hold fan stage changes. dormant:
   nothing sets that bit or loads that timer. The hold that is really used is 0xFD44.15 (timer
   0xF67A, c_fan_step_time) */

void cool_fan_timer_cb(void)

{
  DAT_00fd46 = DAT_00fd46 & 0xfffe;
  return;
}


/* ---- disassembly ----
0b65d4  bclr 0xfd46.0x0
0b65d6  rets
*/
