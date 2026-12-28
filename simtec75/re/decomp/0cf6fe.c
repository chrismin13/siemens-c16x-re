// sens_ect_plaus_tmr_clr @ 0cf6fe  (14 bytes)

/* 100 ms soft-timer 17 callback / called by sens_ect_task: clears ECT plausibility timers
   0xF646/0xF648 and flags 0xFD68.0..1 */

void sens_ect_plaus_tmr_clr(void)

{
  v_temp_flags = v_temp_flags & 0xfffc;
  DAT_00f648 = 0;
  DAT_00f646 = 0;
  return;
}


/* ---- disassembly ----
0cf6fe  bclr 0xfd68.0x0
0cf700  bclr 0xfd68.0x1
0cf702  mov 0xf648,0xff1c
0cf706  mov 0xf646,0xff1c
0cf70a  rets
*/
