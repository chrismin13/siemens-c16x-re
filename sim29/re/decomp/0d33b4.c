// FUN_0d33b4 @ 0d33b4  (50 bytes)

void FUN_0d33b4(void)

{
  byte bVar1;
  undefined1 uVar2;
  ushort uVar3;
  ushort uVar4;
  undefined2 uVar5;
  
  uVar3 = DAT_00fd30;
  if ((uVar3 & 0x8000) != 0) {
    bVar1 = DAT_00e02f;
    uVar5 = FUN_098d14(bVar1 - 0x40,(ushort)DAT_0019c6 << 4);
    DAT_00d27c = uVar5;
    uVar5 = DAT_00fd74;
    uVar3 = DAT_00fd72;
    uVar4 = DAT_00fd74;
    DAT_00fd74 = uVar4 & 0xfffe | (uVar3 & 0x1000) >> 0xc;
    uVar5 = DAT_00fd74;
    uVar3 = DAT_00fd72;
    uVar4 = DAT_00fd74;
    DAT_00fd74 = uVar4 & 0xfffd | ((uVar3 & 0x2000) >> 0xd) << 1;
    uVar2 = DAT_00e18d;
    DAT_00e30d = uVar2;
  }
  return;
}


/* ---- disassembly ----
0d33b4  mov [-r0],r9
0d33b6  jnb 0xfd30.0xf,0x0d33e2
0d33ba  movbz r9,0xe02f
0d33be  sub r9,#0x40
0d33c2  mov r12,r9
0d33c4  movbz r13,0x19c6
0d33c8  shl r13,#0x4
0d33ca  calls 0x098d14
0d33ce  mov 0xd27c,r4
0d33d2  bmov 0xfd74.0x0,0xfd72.0xc
0d33d6  bmov 0xfd74.0x1,0xfd72.0xd
0d33da  movb RL4,0xe18d
0d33de  movb 0xe30d,RL4
0d33e2  LAB_0d33e2: mov r9,[r0+]
0d33e4  rets
*/
