// ac_cutout_timer_start @ 0aeea0  (14 bytes)

/* end of c_ac_wot_low_off_time (timer 0xF656): ends the full-throttle-below-512-rpm cut-out
   (0xFD9A.7) and blocks new full-throttle and pull-away cut-outs for c_ac_wot_low_holdoff. dormant
   with stock values: the cut needs full-load enrichment (0xFDC2.10) below 512 rpm, and that
   enrichment is itself only allowed from 512 rpm up (c_fuel_fl_rpm_min 0x70289 = 16) */

void ac_cutout_timer_start(void)

{
  v_ac_flags = v_ac_flags & 0xff7f;
  DAT_00fd2a = DAT_00fd2a | 0x100;
  DAT_00f658 = (ushort)c_ac_wot_low_holdoff;
  return;
}


/* ---- disassembly ----
0aeea0  bclr 0xfd9a.0x7
0aeea2  bset 0xfd2a.0x8
0aeea4  movbz r12,0x313
0aeea8  mov 0xf658,r12
0aeeac  rets
*/
