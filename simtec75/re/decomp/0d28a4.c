// tq_antijerk_release @ 0d28a4  (4 bytes)

/* Callback of soft timer 0xF626 (table 0x92E48, called by the 100 ms part of sys_scheduler 0975de):
   the hold time cal 0x702D6 (5 = 0.5 s) is over, sets 0xFD70.15. The next pass of 0d2758 then
   switches the anti-jerk off and clears the flag (0d2806-0d2814) */

void tq_antijerk_release(void)

{
  v_tq_flags = v_tq_flags | 0x8000;
  return;
}


/* ---- disassembly ----
0d28a4  bset 0xfd70.0xf
0d28a6  rets
*/
