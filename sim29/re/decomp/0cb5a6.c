// misf_seg_hist_clear @ 0cb5a6  (42 bytes)

/* Clears 30 degCA segment period, speed, and load history shift registers 0xD108..0xD11A,
   0xD140..0xD142 */

void misf_seg_hist_clear(void)

{
  DAT_00d140 = 0;
  DAT_00d112 = 0;
  DAT_00d142 = 0;
  DAT_00d114 = 0;
  v_misf_seg_per = 0;
  DAT_00d116 = 0;
  DAT_00d118 = 0;
  DAT_00d10a = 0;
  DAT_00d11a = 0;
  v_misf_seg_rpm = 0;
  return;
}


/* ---- disassembly ----
0cb5a6  mov 0xd140,0xff1c
0cb5aa  mov 0xd112,0xff1c
0cb5ae  mov 0xd142,0xff1c
0cb5b2  mov 0xd114,0xff1c
0cb5b6  mov 0xd110,0xff1c
0cb5ba  mov 0xd116,0xff1c
0cb5be  mov 0xd118,0xff1c
0cb5c2  mov 0xd10a,0xff1c
0cb5c6  mov 0xd11a,0xff1c
0cb5ca  mov 0xd108,0xff1c
0cb5ce  rets
*/
