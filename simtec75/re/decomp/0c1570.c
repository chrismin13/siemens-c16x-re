// cam_tgt_park_reset @ 0c1570  (70 bytes)

/* set intake/exhaust target pipelines (D508..D510, D63C..D644) to park angles cal 0x70104/0x70103
    */

void cam_tgt_park_reset(void)

{
  if (v_cam_in_struct == '\0') {
    DAT_00d510 = c_cam_in_park;
    v_cam_in_tgt_raw = c_cam_in_park;
    v_cam_in_tgt = c_cam_in_park;
    v_cam_in_tgt_slew = (ushort)c_cam_in_park << 8;
    v_cam_in_tgt_pt1 = v_cam_in_tgt_slew;
  }
  if (v_cam_ex_struct == '\0') {
    DAT_00d644 = c_cam_ex_park;
    v_cam_ex_tgt_raw = c_cam_ex_park;
    v_cam_ex_tgt = c_cam_ex_park;
    v_cam_ex_tgt_slew = (ushort)c_cam_ex_park << 8;
    v_cam_ex_tgt_pt1 = v_cam_ex_tgt_slew;
  }
  return;
}


/* ---- disassembly ----
0c1570  movb RL1,0xd40c
0c1574  jmpr cc_NE,0x0c1592
0c1576  movb RL2,0x104
0c157a  movb 0xd510,RL2
0c157e  movb 0xd509,RL2
0c1582  movb 0xd508,RL2
0c1586  movbz r12,RL2
0c1588  shl r12,#0x8
0c158a  mov 0xd50a,r12
0c158e  mov 0xd50c,r12
0c1592  LAB_0c1592: movb RL1,0xd540
0c1596  jmpr cc_NE,0x0c15b4
0c1598  movb RL2,0x103
0c159c  movb 0xd644,RL2
0c15a0  movb 0xd63d,RL2
0c15a4  movb 0xd63c,RL2
0c15a8  movbz r12,RL2
0c15aa  shl r12,#0x8
0c15ac  mov 0xd63e,r12
0c15b0  mov 0xd640,r12
0c15b4  LAB_0c15b4: rets
*/
