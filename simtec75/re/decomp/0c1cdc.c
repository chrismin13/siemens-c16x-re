// cam_cold_blend_upd @ 0c1cdc  (126 bytes)

/* 1 s update of cold/warm VVT blend weights (D50E/D50F, D642/D643) vs coolant CB55 x start_cool
   CB57 */

void cam_cold_blend_upd(void)

{
  char cVar1;
  
  lib_axis_set_a_u8(0x16c,0x1d,v_ect);
  lib_axis_set_b_u8(0x175,0x1d,v_ect_start);
  if (v_cam_in_struct == '\0') {
    cVar1 = lib_split2d_u8(0x1baa,0x1d);
    v_cam_in_blend_idle = cVar1 + -0x80;
    cVar1 = lib_split2d_u8(0x1c2a,0x1d);
    v_cam_in_blend_pl = cVar1 + -0x80;
  }
  if (v_cam_ex_struct == '\0') {
    cVar1 = lib_split2d_u8(0x1b6a,0x1d);
    v_cam_ex_blend_idle = cVar1 + -0x80;
    cVar1 = lib_split2d_u8(0x1bea,0x1d);
    v_cam_ex_blend_pl = cVar1 + -0x80;
  }
  return;
}


/* ---- disassembly ----
0c1cdc  mov r12,#0x16c
0c1ce0  mov r13,#0x1d
0c1ce4  movbz r14,0xcb55
0c1ce8  calls 0x0a3002
0c1cec  mov r12,#0x175
0c1cf0  mov r13,#0x1d
0c1cf4  movbz r14,0xcb57
0c1cf8  calls 0x0a3058
0c1cfc  movb RL1,0xd40c
0c1d00  jmpr cc_NE,0x0c1d2a
0c1d02  mov r12,#0x1baa
0c1d06  mov r13,#0x1d
0c1d0a  calls 0x0a31d8
0c1d0e  subb RL4,#0x80
0c1d12  movb 0xd50e,RL4
0c1d16  mov r12,#0x1c2a
0c1d1a  mov r13,#0x1d
0c1d1e  calls 0x0a31d8
0c1d22  subb RL4,#0x80
0c1d26  movb 0xd50f,RL4
0c1d2a  LAB_0c1d2a: movb RL1,0xd540
0c1d2e  jmpr cc_NE,0x0c1d58
0c1d30  mov r12,#0x1b6a
0c1d34  mov r13,#0x1d
0c1d38  calls 0x0a31d8
0c1d3c  subb RL4,#0x80
0c1d40  movb 0xd642,RL4
0c1d44  mov r12,#0x1bea
0c1d48  mov r13,#0x1d
0c1d4c  calls 0x0a31d8
0c1d50  subb RL4,#0x80
0c1d54  movb 0xd643,RL4
0c1d58  LAB_0c1d58: rets
*/
