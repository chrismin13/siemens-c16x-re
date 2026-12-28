// ac_lowspd_min_time_cb @ 0aee8e  (4 bytes)

/* end of c_ac_lowspd_wot_time (timer 0xF64C): the low-speed full-throttle cut-out may now end
   (clears 0xFD2A.9). CORRECTS ac_timer_cb_fd2a8 in 05_0aa.tsv: wrong bit, and it clears */

void ac_lowspd_min_time_cb(void)

{
  DAT_00fd2a = DAT_00fd2a & 0xfdff;
  return;
}


/* ---- disassembly ----
0aee8e  bclr 0xfd2a.0x9
0aee90  rets
*/
