// ign_flap_corr_init @ 0ba15c  (34 bytes)

/* Clears the spark corrections for the intake flaps when the engine stops: fade states 0xD36A and
   0xD36C, corrections 0xC91A and 0xC91B, flap state 0xC91C and the fade flags FD4A.7 to .12. Called
   by eng_stop_init 0d97a8. Renamed from ign_vvt_corr_init: it has nothing to do with the cams */

void ign_flap_corr_init(void)

{
  DAT_00d36c = 0;
  DAT_00d36a = 0;
  v_ign_flap_corr_opt = 0;
  v_ign_flap_corr = 0;
  v_ign_flap_state = 0;
  v_diag_ign_flags = v_diag_ign_flags & 0xe07f;
  return;
}


/* ---- disassembly ----
0ba15c  mov 0xd36c,0xff1c
0ba160  mov 0xd36a,0xff1c
0ba164  movb 0xc91a,0xff1c
0ba168  movb 0xc91b,0xff1c
0ba16c  movb 0xc91c,0xff1c
0ba170  bclr 0xfd4a.0xc
0ba172  bclr 0xfd4a.0xb
0ba174  bclr 0xfd4a.0xa
0ba176  bclr 0xfd4a.0x9
0ba178  bclr 0xfd4a.0x8
0ba17a  bclr 0xfd4a.0x7
0ba17c  rets
*/
