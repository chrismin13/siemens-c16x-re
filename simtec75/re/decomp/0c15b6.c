// cam_fullload_mode_chk @ 0c15b6  (42 bytes)

/* set FD50.12 full-load VVT flag (pedal > 95.3% map 91D02) and mode C969 (map 91D0A, all 0) */

void cam_fullload_mode_chk(void)

{
  byte bVar1;
  
  bVar1 = lib_step1d_u8_x16(0x9d02,v_rpm);
  if (bVar1 < v_pedal_pos) {
    v_cam_flags = v_cam_flags | 0x1000;
  }
  else {
    v_cam_flags = v_cam_flags & 0xefff;
  }
  v_cam_mode_sel = lib_step1d_u8_x8(0x9d0a,v_cam_mode_sel_c955);
  return;
}


/* ---- disassembly ----
0c15b6  mov r12,#0x9d02
0c15ba  mov r13,0xe15a
0c15be  calls 0x0a4014
0c15c2  cmpb RL4,0xcb35
0c15c6  jmpr cc_NC,0x0c15cc
0c15c8  bset 0xfd50.0xc
0c15ca  jmpr cc_UC,0x0c15ce
0c15cc  LAB_0c15cc: bclr 0xfd50.0xc
0c15ce  LAB_0c15ce: mov r12,#0x9d0a
0c15d2  movbz r13,0xc955
0c15d6  calls 0x0a3fdc
0c15da  movb 0xc969,RL4
0c15de  rets
*/
