// FUN_0b8d96 @ 0b8d96  (130 bytes)

void FUN_0b8d96(void)

{
  undefined1 uVar1;
  char cVar2;
  
  uVar1 = DAT_00e30e;
  FUN_0973ea(0x1576,0x3d,uVar1);
  uVar1 = DAT_00e310;
  FUN_09738c(0x15e5,0x3d,uVar1);
  cVar2 = DAT_00cb7e;
  if (cVar2 == '\0') {
    cVar2 = FUN_097624(0x3cb6,0x3d);
    DAT_00cc75 = cVar2 + -0x80;
    cVar2 = FUN_097624(0x3d36,0x3d);
    DAT_00cc76 = cVar2 + -0x80;
  }
  cVar2 = DAT_00cc94;
  if (cVar2 == '\0') {
    cVar2 = FUN_097624(0x3c76,0x3d);
    DAT_00cd8b = cVar2 + -0x80;
    cVar2 = FUN_097624(0x3cf6,0x3d);
    DAT_00cd8c = cVar2 + -0x80;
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
