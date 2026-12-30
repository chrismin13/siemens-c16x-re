// cam_flush_1s_tick @ 0bcf42  (22 bytes)

/* 1s Q3 (task 0x42 0d2aac): saturating 1s increment of 0xCB78 when flush active flag 0xFD44.2 is
   set */

void cam_flush_1s_tick(void)

{
  short sVar1;
  ushort uVar2;
  
  uVar2 = v_cam_flags_c;
  if (((uVar2 & 4) != 0) && (sVar1 = v_cam_flush_1s_cnt, sVar1 != -1)) {
    v_cam_flush_1s_cnt = sVar1 + 1;
  }
  return;
}


/* ---- disassembly ----
0bcf42  jnb 0xfd44.0x2,0x0bcf56
0bcf46  mov r4,0xcb78
0bcf4a  cmp r4,#0xffff
0bcf4e  jmpr cc_NC,0x0bcf56
0bcf50  add r4,#0x1
0bcf52  mov 0xcb78,r4
0bcf56  LAB_0bcf56: rets
*/
