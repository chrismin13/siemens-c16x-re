// cam_tgt_default_b @ 0aa96e  (30 bytes)

/* duplicate of 0aa950 called from cam_sys_stop (0c0ac4): sets 0xD538/0xD66C to park */

void cam_tgt_default_b(void)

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
0aa96e  movb RL1,0xd40c
0aa972  jmpr cc_NE,0x0aa97c
0aa974  movb RL2,0x104
0aa978  movb 0xd538,RL2
0aa97c  LAB_0aa97c: movb RL1,0xd540
0aa980  jmpr cc_NE,0x0aa98a
0aa982  movb RL2,0x103
0aa986  movb 0xd66c,RL2
0aa98a  LAB_0aa98a: rets
*/
