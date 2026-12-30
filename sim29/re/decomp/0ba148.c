// cam_pos_ctrl_stop_reset @ 0ba148  (174 bytes)

/* Engine-stop reset of position-controller states, re-arms CC10 (intake) / CC11 (exhaust) capture &
   clears 0xFD40.7/.8 */

void cam_pos_ctrl_stop_reset(void)

{
  short sVar1;
  ushort uVar2;
  
  sVar1 = v_cam_struct_ptr;
  *(undefined1 *)((uint3)(sVar1 + 0x66U & 0x3fff) + 0xf0000) = 0;
  *(undefined2 *)((uint3)(sVar1 + 0x38U & 0x3fff) + 0xf0000) = 0;
  *(undefined2 *)((uint3)(sVar1 + 0x36U & 0x3fff) + 0xf0000) = 0;
  *(undefined2 *)((uint3)(sVar1 + 0x50U & 0x3fff) + 0xf0000) = 0;
  *(undefined2 *)((uint3)(sVar1 + 0x58U & 0x3fff) + 0xf0000) = 0;
  *(undefined2 *)((uint3)(sVar1 + 0x54U & 0x3fff) + 0xf0000) = 0;
  *(undefined2 *)((uint3)(sVar1 + 0x4eU & 0x3fff) + 0xf0000) = 0;
  *(undefined2 *)((uint3)(sVar1 + 0x46U & 0x3fff) + 0xf0000) = 0;
  *(undefined2 *)((uint3)(sVar1 + 0x4cU & 0x3fff) + 0xf0000) = 0;
  *(undefined2 *)((uint3)(sVar1 + 0x5aU & 0x3fff) + 0xf0000) = 0;
  *(undefined2 *)((uint3)(sVar1 + 0x2aU & 0x3fff) + 0xf0000) = 0;
  *(undefined2 *)((uint3)(sVar1 + 0x2cU & 0x3fff) + 0xf0000) = 0;
  *(undefined2 *)((uint3)(sVar1 + 0x44U & 0x3fff) + 0xf0000) = 0;
  *(undefined2 *)((uint3)(sVar1 + 0x2eU & 0x3fff) + 0xf0000) = 0;
  *(undefined2 *)((uint3)(sVar1 + 0x30U & 0x3fff) + 0xf0000) = 0;
  *(undefined2 *)((uint3)(sVar1 + 0x26U & 0x3fff) + 0xf0000) = 0;
  *(undefined2 *)((uint3)(sVar1 + 0x28U & 0x3fff) + 0xf0000) = 0;
  *(undefined2 *)((uint3)(sVar1 + 0x40U & 0x3fff) + 0xf0000) = 0;
  *(undefined2 *)((uint3)(sVar1 + 0x3aU & 0x3fff) + 0xf0000) = 0;
  *(undefined2 *)((uint3)(sVar1 + 0x3cU & 0x3fff) + 0xf0000) = 0;
  if (sVar1 == -0x3482) {
    uVar2 = CCM2;
    CCM2 = uVar2 & 0xf0ff;
    uVar2 = CC10IC;
    CC10IC = uVar2 | 0xff;
    DAT_00f5aa = 0;
    DAT_00f5ac = 1;
    uVar2 = CC10IC;
    CC10IC = uVar2 & 0xff36 | 0xff;
    DAT_00cbb2 = 1;
  }
  if (sVar1 == -0x336c) {
    uVar2 = CCM2;
    CCM2 = uVar2 & 0xfff;
    uVar2 = CC11IC;
    CC11IC = uVar2 | 0xff;
    DAT_00f5af = 0;
    DAT_00f5b1 = 1;
    uVar2 = CC11IC;
    CC11IC = uVar2 & 0xff37 | 0xff;
    DAT_00ccc8 = 2;
  }
  uVar2 = v_cam_flags_a;
  v_cam_flags_a = uVar2 & 0xff7f;
  *(undefined1 *)((uint3)(sVar1 + 0x9fU & 0x3fff) + 0xf0000) = 0;
  *(undefined1 *)((uint3)(sVar1 + 0x9eU & 0x3fff) + 0xf0000) = 0;
  uVar2 = v_cam_flags_a;
  v_cam_flags_a = uVar2 & 0xfeff;
  return;
}


/* ---- disassembly ----
0ba148  mov r12,0xcdac
0ba14c  movb RL4,#0x0
0ba14e  movb [r12+#0x66],RL4
0ba152  mov r4,#0x0
0ba154  mov [r12+#0x38],r4
0ba158  mov [r12+#0x36],r4
0ba15c  mov [r12+#0x50],r4
0ba160  mov [r12+#0x58],r4
0ba164  mov [r12+#0x54],r4
0ba168  mov [r12+#0x4e],r4
0ba16c  mov [r12+#0x46],r4
0ba170  mov [r12+#0x4c],r4
0ba174  mov [r12+#0x5a],r4
0ba178  mov r5,#0x0
0ba17a  mov [r12+#0x2a],r4
0ba17e  mov [r12+#0x2c],r5
0ba182  mov [r12+#0x44],r4
0ba186  mov [r12+#0x2e],r4
0ba18a  mov [r12+#0x30],r5
0ba18e  mov [r12+#0x26],r4
0ba192  mov [r12+#0x28],r5
0ba196  mov [r12+#0x40],r4
0ba19a  mov [r12+#0x3a],r4
0ba19e  mov [r12+#0x3c],r4
0ba1a2  cmp r12,#0xcb7e
0ba1a6  jmpr cc_NE,0x0ba1c4
0ba1a8  bfldh 0xff56,#0xf,#0x0
0ba1ac  bfldl 0xff8c,#0x0,#0xff
0ba1b0  movb 0xf5aa,0xff1c
0ba1b4  movb RL4,#0x1
0ba1b6  movb 0xf5ac,RL4
0ba1ba  bfldl 0xff8c,#0xc9,#0xff
0ba1be  mov r4,#0x1
0ba1c0  mov 0xcbb2,r4
0ba1c4  LAB_0ba1c4: cmp r12,#0xcc94
0ba1c8  jmpr cc_NE,0x0ba1e6
0ba1ca  bfldh 0xff56,#0xf0,#0x0
0ba1ce  bfldl 0xff8e,#0x0,#0xff
0ba1d2  movb 0xf5af,0xff1c
0ba1d6  movb RL4,#0x1
0ba1d8  movb 0xf5b1,RL4
0ba1dc  bfldl 0xff8e,#0xc8,#0xff
0ba1e0  mov r4,#0x2
0ba1e2  mov 0xccc8,r4
0ba1e6  LAB_0ba1e6: bclr 0xfd40.0x7
0ba1e8  movb RL4,#0x0
0ba1ea  movb [r12+#0x9f],RL4
0ba1ee  movb [r12+#0x9e],RL4
0ba1f2  bclr 0xfd40.0x8
0ba1f4  rets
*/
