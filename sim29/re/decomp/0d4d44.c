// cam_oil_temp_1s @ 0d4d44  (60 bytes)

/* 1 s VVT Q3 task (0bd132): updates 0xE326 (map 9394a), classifies into 16-bin axis 0xF5678 ->
   0xE327, sets 0xFD78.3 on bin change */

void cam_oil_temp_1s(void)

{
  undefined1 uVar1;
  char cVar2;
  ushort uVar3;
  undefined1 uVar4;
  
  uVar4 = DAT_00e2d4;
  uVar1 = v_ect;
  uVar4 = lib_map2d_u8_x8y8(0x794a,uVar4,uVar1);
  v_cam_oil_temp = uVar4;
  uVar3 = DAT_00fd78;
  if ((uVar3 & 8) != 0) {
    uVar3 = DAT_00fd78;
    DAT_00fd78 = uVar3 & 0xfff7;
  }
  uVar4 = v_cam_oil_temp;
  lib_axis_set_a_u8(0x1678,0x3d,uVar4);
  cVar2 = DAT_00e327;
  if (v_lib_axis_a_idx != cVar2) {
    uVar3 = DAT_00fd78;
    DAT_00fd78 = uVar3 | 8;
    DAT_00e327 = v_lib_axis_a_idx;
  }
  return;
}


/* ---- disassembly ----
0d4d44  mov r12,#0x794a
0d4d48  movbz r13,0xe2d4
0d4d4c  movbz r14,0xe30e
0d4d50  calls 0x0978a6
0d4d54  movb 0xe326,RL4
0d4d58  jnb 0xfd78.0x3,0x0d4d5e
0d4d5c  bclr 0xfd78.0x3
0d4d5e  LAB_0d4d5e: mov r12,#0x1678
0d4d62  mov r13,#0x3d
0d4d66  movbz r14,0xe326
0d4d6a  calls 0x0973ea
0d4d6e  movb RL4,0xf411
0d4d72  cmpb RL4,0xe327
0d4d76  jmpr cc_EQ,0x0d4d7e
0d4d78  bset 0xfd78.0x3
0d4d7a  movb 0xe327,RL4
0d4d7e  LAB_0d4d7e: rets
*/
