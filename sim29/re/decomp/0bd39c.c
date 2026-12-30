// cam_tgt_park_seed @ 0bd39c  (34 bytes)

/* Seeds default target park angles 0xCC6E = 0xF1864 (in) and 0xCD84 = 0xF1863 (ex) before
   offset/schedule step */

void cam_tgt_park_seed(void)

{
  char cVar1;
  
  cVar1 = v_cam_in_struct;
  if (cVar1 == '\0') {
    DAT_00cc6e = c_cam_in_park;
  }
  cVar1 = v_cam_ex_struct;
  if (cVar1 == '\0') {
    DAT_00cd84 = c_cam_ex_park;
  }
  return;
}


/* ---- disassembly ----
0bd39c  movb RL4,0xcb7e
0bd3a0  cmpb RL4,#0x0
0bd3a2  jmpr cc_NE,0x0bd3ac
0bd3a4  movb RL5,0x1864
0bd3a8  movb 0xcc6e,RL5
0bd3ac  LAB_0bd3ac: movb RL4,0xcc94
0bd3b0  cmpb RL4,#0x0
0bd3b2  jmpr cc_NE,0x0bd3bc
0bd3b4  movb RL5,0x1863
0bd3b8  movb 0xcd84,RL5
0bd3bc  LAB_0bd3bc: rets
*/
