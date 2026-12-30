// cam_ex_unstick_reset_a @ 0bcfae  (10 bytes)

/* Helper for cam_ex_park_unstick (0bcb84): clears counter 0xE1AE, sets 0xFD44.5, clears 0xFD44.4 */

void cam_ex_unstick_reset_a(void)

{
  ushort uVar1;
  
  DAT_00e1ae = 0;
  uVar1 = v_cam_flags_c;
  v_cam_flags_c = uVar1 | 0x20;
  uVar1 = v_cam_flags_c;
  v_cam_flags_c = uVar1 & 0xffef;
  return;
}


/* ---- disassembly ----
0bcfae  movb 0xe1ae,0xff1c
0bcfb2  bset 0xfd44.0x5
0bcfb4  bclr 0xfd44.0x4
0bcfb6  rets
*/
