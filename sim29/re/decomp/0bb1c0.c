// cam_park_target @ 0bb1c0  (66 bytes)

/* 1s lookup of park-position offset vs oil temp (0xFCCDE in -> 0xCC7C, 0xFCCD6 ex -> 0xCD92; S75
   twin 0be5d2) */

void cam_park_target(void)

{
  char cVar1;
  undefined1 uVar2;
  
  uVar2 = DAT_00e2d4;
  lib_axis_set_a_u8(0x1697,0x3d,uVar2);
  cVar1 = v_cam_in_struct;
  if (cVar1 == '\0') {
    uVar2 = lib_split1d_u8(0xcde,0x3f);
    v_cam_in_park_ofs = uVar2;
  }
  cVar1 = v_cam_ex_struct;
  if (cVar1 == '\0') {
    uVar2 = lib_split1d_u8(0xcd6,0x3f);
    v_cam_ex_park_ofs = uVar2;
  }
  return;
}


/* ---- disassembly ----
0bb1c0  mov r12,#0x1697
0bb1c4  mov r13,#0x3d
0bb1c8  movbz r14,0xe2d4
0bb1cc  calls 0x0973ea
0bb1d0  movb RL4,0xcb7e
0bb1d4  cmpb RL4,#0x0
0bb1d6  jmpr cc_NE,0x0bb1e8
0bb1d8  mov r12,#0xcde
0bb1dc  mov r13,#0x3f
0bb1e0  calls 0x0975ec
0bb1e4  movb 0xcc7c,RL4
0bb1e8  LAB_0bb1e8: movb RL4,0xcc94
0bb1ec  cmpb RL4,#0x0
0bb1ee  jmpr cc_NE,0x0bb200
0bb1f0  mov r12,#0xcd6
0bb1f4  mov r13,#0x3f
0bb1f8  calls 0x0975ec
0bb1fc  movb 0xcd92,RL4
0bb200  LAB_0bb200: rets
*/
