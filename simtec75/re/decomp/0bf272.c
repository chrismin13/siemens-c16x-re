// cam_park_dwell_reset @ 0bf272  (26 bytes)

/* engine-stop reset of intake/exhaust park-dwell flags and timers (D4F2/D626/D4FA/D62E) */

void cam_park_dwell_reset(void)

{
  DAT_00d4f2 = 0;
  DAT_00d626 = 0;
  DAT_00d4f3 = 0;
  DAT_00d627 = 0;
  DAT_00d4fa = 0;
  DAT_00d62e = 0;
  return;
}


/* ---- disassembly ----
0bf272  movb 0xd4f2,0xff1c
0bf276  movb 0xd626,0xff1c
0bf27a  movb 0xd4f3,0xff1c
0bf27e  movb 0xd627,0xff1c
0bf282  mov 0xd4fa,0xff1c
0bf286  mov 0xd62e,0xff1c
0bf28a  rets
*/
