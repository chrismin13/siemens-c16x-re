// cam_unstick_stop_reset @ 0c150a  (26 bytes)

/* engine-stop reset of park-unstick cycle counters D530/D664 and target offset state */

void cam_unstick_stop_reset(void)

{
  if (v_cam_in_struct == '\0') {
    DAT_00d530 = 0;
  }
  if (v_cam_ex_struct == '\0') {
    DAT_00d664 = 0;
  }
  cam_tgt_offset_reset();
  return;
}


/* ---- disassembly ----
0c150a  movb RL1,0xd40c
0c150e  jmpr cc_NE,0x0c1514
0c1510  movb 0xd530,0xff1c
0c1514  LAB_0c1514: movb RL1,0xd540
0c1518  jmpr cc_NE,0x0c151e
0c151a  movb 0xd664,0xff1c
0c151e  LAB_0c151e: calls 0x0c1524
0c1522  rets
*/
