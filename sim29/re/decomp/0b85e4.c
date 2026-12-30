// cam_tgt_init @ 0b85e4  (78 bytes)

/* Cold init (0bcfd2): call cam_cold_warm_blend (0b8d96) and seed intake targets 0xCC70..78 =
   0xF1864 (213) and exhaust targets 0xCD86..8E = 0xF1863 (216) */

void cam_tgt_init(void)

{
  char cVar1;
  
  cam_cold_warm_blend();
  cVar1 = v_cam_in_struct;
  if (cVar1 == '\0') {
    DAT_00cc78 = c_cam_in_park;
    DAT_00cc74 = c_cam_in_park;
    DAT_00cc71 = c_cam_in_park;
    DAT_00cc72 = c_cam_in_park;
    v_cam_in_tgt_raw = c_cam_in_park;
    v_cam_in_tgt = c_cam_in_park;
  }
  cVar1 = v_cam_ex_struct;
  if (cVar1 == '\0') {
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
0b85e4  calls 0x0b8d96
0b85e8  movb RL4,0xcb7e
0b85ec  cmpb RL4,#0x0
0b85ee  jmpr cc_NE,0x0b860c
0b85f0  movb RL5,0x1864
0b85f4  movb 0xcc78,RL5
0b85f8  movb 0xcc74,RL5
0b85fc  movb 0xcc71,RL5
0b8600  movb 0xcc72,RL5
0b8604  movb 0xcc73,RL5
0b8608  movb 0xcc70,RL5
0b860c  LAB_0b860c: movb RL4,0xcc94
0b8610  cmpb RL4,#0x0
0b8612  jmpr cc_NE,0x0b8630
0b8614  movb RL5,0x1863
0b8618  movb 0xcd8e,RL5
0b861c  movb 0xcd8a,RL5
0b8620  movb 0xcd87,RL5
0b8624  movb 0xcd88,RL5
0b8628  movb 0xcd89,RL5
0b862c  movb 0xcd86,RL5
0b8630  LAB_0b8630: rets
*/
