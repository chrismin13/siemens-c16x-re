// cam_force_drive_clr @ 0bf624  (18 bytes)

/* CORRECTS cam_diag_100ms_clr. Every 100 ms: switches the forced valve drive of both cams off
   (bytes 0xD4F7, 0xD62B = 0) and sets its value to 0 (0xD4F8, 0xD62C). The valve output 0c02a2 and
   0c070e would use that value instead of the control; no other code sets it, so this override is
   not used in this program */

void cam_force_drive_clr(void)

{
  DAT_00d4f7 = 0;
  DAT_00d4f8 = 0;
  DAT_00d62b = 0;
  DAT_00d62c = 0;
  return;
}


/* ---- disassembly ----
0bf624  movb 0xd4f7,0xff1c
0bf628  mov 0xd4f8,0xff1c
0bf62c  movb 0xd62b,0xff1c
0bf630  mov 0xd62c,0xff1c
0bf634  rets
*/
