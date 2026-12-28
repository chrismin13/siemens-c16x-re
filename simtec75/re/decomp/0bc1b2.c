// cam_init @ 0bc1b2  (54 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* clears 0xD3EA/0xD3EC and sets bank disable flags 0xD40C/0xD540 from c_cam_disable (70102: 1=in
   off, 2=ex off, else both active) */

void cam_init(void)

{
  v_cam_ctrl_state = 0;
  _v_cam_ctrl_reason = 0;
  if (c_cam_in_mon_edge_b._1_1_ == '\x01') {
    v_cam_in_struct = 1;
  }
  else {
    if (c_cam_in_mon_edge_b._1_1_ == '\x02') {
      v_cam_in_struct = 0;
      v_cam_ex_struct = 1;
      return;
    }
    v_cam_in_struct = 0;
  }
  v_cam_ex_struct = 0;
  return;
}


/* ---- disassembly ----
0bc1b2  mov 0xd3ea,0xff1c
0bc1b6  mov 0xd3ec,0xff1c
0bc1ba  movb RL1,0x102
0bc1be  cmpb RL1,#0x1
0bc1c0  jmpr cc_NE,0x0bc1ca
0bc1c2  movb RL2,#0x1
0bc1c4  movb 0xd40c,RL2
0bc1c8  jmpr cc_UC,0x0bc1e2
0bc1ca  LAB_0bc1ca: movb RL1,0x102
0bc1ce  cmpb RL1,#0x2
0bc1d0  jmpr cc_NE,0x0bc1de
0bc1d2  movb 0xd40c,0xff1c
0bc1d6  movb RL2,#0x1
0bc1d8  movb 0xd540,RL2
0bc1dc  rets
0bc1de  LAB_0bc1de: movb 0xd40c,0xff1c
0bc1e2  LAB_0bc1e2: movb 0xd540,0xff1c
0bc1e6  rets
*/
