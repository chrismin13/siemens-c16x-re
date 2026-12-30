// eng_tmr28_start_run @ 0acd08  (6 bytes)

/* Start-to-run hook (0dde06): triggers 100 ms timer 2 callback 0acd2e */

void eng_tmr28_start_run(void)

{
  eng_tmr28_100ms_cb();
  return;
}


/* ---- disassembly ----
0acd08  calls 0x0acd2e
0acd0c  rets
*/
