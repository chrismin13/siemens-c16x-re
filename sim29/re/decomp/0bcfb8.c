// cam_ex_unstick_reset_b @ 0bcfb8  (26 bytes)

/* Helper for cam_ex_park_unstick (0bcb84): clears 0xFD42.12/.13 and 0xFD44.6, sets 0xFD44.5, snaps
   0xCCA8->0xF3F0 and 0xCDAE->0xCB7C */

void cam_ex_unstick_reset_b(void)

{
  undefined2 uVar1;
  ushort uVar2;
  
  uVar2 = v_cam_flags_b;
  v_cam_flags_b = uVar2 & 0xefff;
  uVar2 = v_cam_flags_c;
  v_cam_flags_c = uVar2 & 0xffbf;
  uVar2 = v_cam_flags_c;
  v_cam_flags_c = uVar2 | 0x20;
  DAT_00f3f0 = v_cam_ex_angle_act;
  uVar1 = v_cam_tick_10ms;
  DAT_00cb7c = uVar1;
  uVar2 = v_cam_flags_b;
  v_cam_flags_b = uVar2 & 0xdfff;
  return;
}


/* ---- disassembly ----
0bcfb8  bclr 0xfd42.0xc
0bcfba  bclr 0xfd44.0x6
0bcfbc  bset 0xfd44.0x5
0bcfbe  movb RL4,0xcca8
0bcfc2  movb 0xf3f0,RL4
0bcfc6  mov r4,0xcdae
0bcfca  mov 0xcb7c,r4
0bcfce  bclr 0xfd42.0xd
0bcfd0  rets
*/
