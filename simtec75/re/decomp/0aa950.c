// cam_tgt_default @ 0aa950  (30 bytes)

/* sets alt-runner targets 0xD538 = 70104 (216) when 0xD40C==0 and 0xD66C = 70103 (171) when
   0xD540==0 */

void cam_tgt_default(void)

{
  if (v_cam_in_struct == '\0') {
    v_cam_in_tgt_alt = c_cam_in_park;
  }
  if (v_cam_ex_struct == '\0') {
    v_cam_ex_tgt_alt = c_cam_ex_park;
  }
  return;
}


/* ---- disassembly ----
0aa950  movb RL1,0xd40c
0aa954  jmpr cc_NE,0x0aa95e
0aa956  movb RL2,0x104
0aa95a  movb 0xd538,RL2
0aa95e  LAB_0aa95e: movb RL1,0xd540
0aa962  jmpr cc_NE,0x0aa96c
0aa964  movb RL2,0x103
0aa968  movb 0xd66c,RL2
0aa96c  LAB_0aa96c: rets
*/
