// thr_limp_timer_end @ 0ad0f8  (4 bytes)

/* timer F640 over (table 92E7C): clears FD28.14, the throttle run-down after key-off ends and the
   motor is switched off */

void thr_limp_timer_end(void)

{
  v_mon_faults_c = v_mon_faults_c & 0xbfff;
  return;
}


/* ---- disassembly ----
0ad0f8  bclr 0xfd28.0xe
0ad0fa  rets
*/
