// FUN_0c7d44 @ 0c7d44  (86 bytes)

void FUN_0c7d44(void)

{
  byte bVar1;
  undefined1 uVar2;
  ushort uVar3;
  ushort uVar4;
  undefined2 uVar5;
  
  uVar3 = DAT_00fd4c;
  if ((uVar3 & 0x8000) != 0) {
    uVar2 = DAT_00e26b;
    FUN_0973ea(0xc74,0x3d,uVar2);
    uVar5 = FUN_0975b4(0x311a,0x3e);
    DAT_00d04e = uVar5;
    uVar2 = DAT_00e2c0;
    uVar5 = FUN_09808a(0x7466,uVar2);
    bVar1 = DAT_00e26a;
    uVar5 = FUN_098e68(uVar5,bVar1 + 300,9);
    DAT_00d070 = uVar5;
    FUN_0c9890();
    FUN_0ac6c6();
  }
  FUN_0c8638();
  uVar3 = DAT_00fd4c;
  uVar4 = DAT_00fd4c;
  DAT_00fd4c = uVar4 & 0x7fff | (uVar3 >> 0xf ^ 1) << 0xf;
  return;
}


/* ---- disassembly ----
0c7d44  jnb 0xfd4c.0xf,0x0c7d90
0c7d48  mov r12,#0xc74
0c7d4c  mov r13,#0x3d
0c7d50  movbz r14,0xe26b
0c7d54  calls 0x0973ea
0c7d58  mov r12,#0x311a
0c7d5c  mov r13,#0x3e
0c7d60  calls 0x0975b4
0c7d64  mov 0xd04e,r4
0c7d68  mov r12,#0x7466
0c7d6c  movbz r13,0xe2c0
0c7d70  calls 0x09808a
0c7d74  mov r12,r4
0c7d76  movbz r13,0xe26a
0c7d7a  add r13,#0x12c
0c7d7e  mov r14,#0x9
0c7d80  calls 0x098e68
0c7d84  mov 0xd070,r4
0c7d88  calls 0x0c9890
0c7d8c  calls 0x0ac6c6
0c7d90  LAB_0c7d90: calls 0x0c8638
0c7d94  bxor 0xfd4c.0xf,0xfd1e.0x0
0c7d98  rets
*/
