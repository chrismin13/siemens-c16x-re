// ac_cut_inhibit_timer_cb @ 0aeeae  (4 bytes)

/* end of c_ac_wot_low_holdoff (timer 0xF658): full-throttle and pull-away cut-outs are allowed
   again (clears 0xFD2A.8). CORRECTS ac_timer_cb_fd2a_b in 05_0aa.tsv (it clears, not sets) */

void ac_cut_inhibit_timer_cb(void)

{
  DAT_00fd2a = DAT_00fd2a & 0xfeff;
  return;
}


/* ---- disassembly ----
0aeeae  bclr 0xfd2a.0x8
0aeeb0  rets
*/
