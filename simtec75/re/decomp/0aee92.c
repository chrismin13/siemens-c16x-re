// ac_cutout_a_timer_cb @ 0aee92  (4 bytes)

/* end of c_ac_cutout_timer_a (timer 0xF64E): clears 0xFD2A.11. CORRECTS ac_timer_cb_fd2a11 in
   05_0aa.tsv (it clears, not sets). dormant here: only used when the climate unit drives the
   compressor over CAN (0xFD74.12); this car's ECU switches the relay itself */

void ac_cutout_a_timer_cb(void)

{
  DAT_00fd2a = DAT_00fd2a & 0xf7ff;
  return;
}


/* ---- disassembly ----
0aee92  bclr 0xfd2a.0xb
0aee94  rets
*/
