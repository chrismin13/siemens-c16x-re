// ac_cutout_b_timer_cb @ 0aee96  (4 bytes)

/* end of c_ac_cutout_timer_b (timer 0xF650): clears 0xFD2A.12. CORRECTS ac_timer_cb_fd2a12 in
   05_0aa.tsv (it clears, not sets). dormant here: only used when the climate unit drives the
   compressor over CAN (0xFD74.12); this car's ECU switches the relay itself */

void ac_cutout_b_timer_cb(void)

{
  DAT_00fd2a = DAT_00fd2a & 0xefff;
  return;
}


/* ---- disassembly ----
0aee96  bclr 0xfd2a.0xc
0aee98  rets
*/
