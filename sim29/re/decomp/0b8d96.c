// cam_cold_warm_blend @ 0b8d96  (130 bytes)

/* 1 s / init (0b85e4/0bd132): 4x 8x8 ECT x oil/start-ECT cold/warm blend maps (0xF7CB6/D36 ->
   intake 0xCC75/76, 0xF7C76/CF6 -> exhaust 0xCD8B/8C) (homolog S75 0c1cdc) */

void cam_cold_warm_blend(void)

{
  undefined1 uVar1;
  char cVar2;
  
  uVar1 = v_ect;
  lib_axis_set_a_u8(0x1576,0x3d,uVar1);
  uVar1 = v_ect_at_start;
  lib_axis_set_b_u8(0x15e5,0x3d,uVar1);
  cVar2 = v_cam_in_struct;
  if (cVar2 == '\0') {
    cVar2 = lib_split2d_u8(0x3cb6,0x3d);
    v_cam_in_blend_idle = cVar2 + -0x80;
    cVar2 = lib_split2d_u8(0x3d36,0x3d);
    v_cam_in_blend_pl = cVar2 + -0x80;
  }
  cVar2 = v_cam_ex_struct;
  if (cVar2 == '\0') {
    cVar2 = lib_split2d_u8(0x3c76,0x3d);
    v_cam_ex_blend_idle = cVar2 + -0x80;
    cVar2 = lib_split2d_u8(0x3cf6,0x3d);
    v_cam_ex_blend_pl = cVar2 + -0x80;
  }
  return;
}


/* ---- disassembly ----
0b8d96  mov r12,#0x1576
0b8d9a  mov r13,#0x3d
0b8d9e  movbz r14,0xe30e
0b8da2  calls 0x0973ea
0b8da6  mov r12,#0x15e5
0b8daa  mov r13,#0x3d
0b8dae  movbz r14,0xe310
0b8db2  calls 0x09738c
0b8db6  movb RL4,0xcb7e
0b8dba  cmpb RL4,#0x0
0b8dbc  jmpr cc_NE,0x0b8de6
0b8dbe  mov r12,#0x3cb6
0b8dc2  mov r13,#0x3d
0b8dc6  calls 0x097624
0b8dca  subb RL4,#0x80
0b8dce  movb 0xcc75,RL4
0b8dd2  mov r12,#0x3d36
0b8dd6  mov r13,#0x3d
0b8dda  calls 0x097624
0b8dde  subb RL4,#0x80
0b8de2  movb 0xcc76,RL4
0b8de6  LAB_0b8de6: movb RL4,0xcc94
0b8dea  cmpb RL4,#0x0
0b8dec  jmpr cc_NE,0x0b8e16
0b8dee  mov r12,#0x3c76
0b8df2  mov r13,#0x3d
0b8df6  calls 0x097624
0b8dfa  subb RL4,#0x80
0b8dfe  movb 0xcd8b,RL4
0b8e02  mov r12,#0x3cf6
0b8e06  mov r13,#0x3d
0b8e0a  calls 0x097624
0b8e0e  subb RL4,#0x80
0b8e12  movb 0xcd8c,RL4
0b8e16  LAB_0b8e16: rets
*/
