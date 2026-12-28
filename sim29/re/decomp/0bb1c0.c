// FUN_0bb1c0 @ 0bb1c0  (66 bytes)

void FUN_0bb1c0(void)

{
  char cVar1;
  undefined1 uVar2;
  
  uVar2 = DAT_00e2d4;
  FUN_0973ea(0x1697,0x3d,uVar2);
  cVar1 = DAT_00cb7e;
  if (cVar1 == '\0') {
    uVar2 = FUN_0975ec(0xcde,0x3f);
    DAT_00cc7c = uVar2;
  }
  cVar1 = DAT_00cc94;
  if (cVar1 == '\0') {
    uVar2 = FUN_0975ec(0xcd6,0x3f);
    DAT_00cd92 = uVar2;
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
