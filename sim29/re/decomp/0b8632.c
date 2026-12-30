// cam_tgt_park @ 0b8632  (90 bytes)

/* Force both Ti-VCT banks to park positions (intake 0xCC70..78 = 213, exhaust 0xCD86..8E = 216) and
   clear ramp-change timers 0xF7EE/F0 (0b86b6/0bd082) */

void cam_tgt_park(void)

{
  char cVar1;
  
  cVar1 = v_cam_in_struct;
  if (cVar1 == '\0') {
    DAT_00f7ee = 0;
    v_cam_in_ramp_active = 0;
    DAT_00cc78 = c_cam_in_park;
    DAT_00cc74 = c_cam_in_park;
    DAT_00cc71 = c_cam_in_park;
    DAT_00cc72 = c_cam_in_park;
    v_cam_in_tgt_raw = c_cam_in_park;
    v_cam_in_tgt = c_cam_in_park;
  }
  cVar1 = v_cam_ex_struct;
  if (cVar1 == '\0') {
    DAT_00f7f0 = 0;
    v_cam_ex_ramp_active = 0;
    DAT_00cd8e = c_cam_ex_park;
    DAT_00cd8a = c_cam_ex_park;
    DAT_00cd87 = c_cam_ex_park;
    DAT_00cd88 = c_cam_ex_park;
    v_cam_ex_tgt_raw = c_cam_ex_park;
    v_cam_ex_tgt = c_cam_ex_park;
  }
  return;
}


/* ---- disassembly ----
0b8632  movb RL4,0xcb7e
0b8636  cmpb RL4,#0x0
0b8638  jmpr cc_NE,0x0b865e
0b863a  mov 0xf7ee,0xff1c
0b863e  movb 0xcc77,0xff1c
0b8642  movb RL5,0x1864
0b8646  movb 0xcc78,RL5
0b864a  movb 0xcc74,RL5
0b864e  movb 0xcc71,RL5
0b8652  movb 0xcc72,RL5
0b8656  movb 0xcc73,RL5
0b865a  movb 0xcc70,RL5
0b865e  LAB_0b865e: movb RL4,0xcc94
0b8662  cmpb RL4,#0x0
0b8664  jmpr cc_NE,0x0b868a
0b8666  mov 0xf7f0,0xff1c
0b866a  movb 0xcd8d,0xff1c
0b866e  movb RL5,0x1863
0b8672  movb 0xcd8e,RL5
0b8676  movb 0xcd8a,RL5
0b867a  movb 0xcd87,RL5
0b867e  movb 0xcd88,RL5
0b8682  movb 0xcd89,RL5
0b8686  movb 0xcd86,RL5
0b868a  LAB_0b868a: rets
*/
