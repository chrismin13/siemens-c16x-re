// FUN_0d8ff2 @ 0d8ff2  (182 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0d8ff2(void)

{
  byte bVar1;
  undefined1 uVar2;
  short sVar3;
  undefined2 uVar4;
  undefined2 uVar5;
  undefined2 uVar6;
  
  uVar4 = DAT_00d396;
  bVar1 = DAT_00e2c0;
  sVar3 = FUN_098580(uVar4,(ushort)bVar1 << 8,(ushort)DAT_001a43 << 8);
  DAT_00d396 = sVar3;
  DAT_00e359 = (char)(sVar3 + 0x80U >> 8);
  FUN_0973ea(0x58c,0x3d,sVar3 + 0x80U >> 8);
  uVar2 = DAT_00e2d7;
  FUN_09738c(0x14ce,0x3d,uVar2);
  uVar4 = FUN_0974f2(0x1270,0x3e);
  uVar2 = DAT_00e2c0;
  FUN_0973ea(0x511,0x3d,uVar2);
  bVar1 = DAT_00e39e;
  if (bVar1 < DAT_002216) {
    uVar5 = DAT_00d394;
    uVar5 = FUN_09909e(uVar5,_DAT_0019de);
    DAT_00d394 = uVar5;
  }
  else {
    bVar1 = DAT_00e39e;
    if (DAT_002214 < bVar1) {
      uVar5 = DAT_00d394;
      uVar5 = FUN_09854e(uVar5,_DAT_0019e2);
      DAT_00d394 = uVar5;
    }
  }
  uVar6 = FUN_0974f2(0x1030,0x3e);
  uVar5 = DAT_00d394;
  uVar4 = FUN_098580(uVar6,uVar4,uVar5);
  DAT_00d392 = uVar4;
  return;
}


/* ---- disassembly ----
0d8ff2  mov [-r0],r9
0d8ff4  mov r12,0xd396
0d8ff8  movbz r13,0xe2c0
0d8ffc  shl r13,#0x8
0d8ffe  movbz r14,0x1a43
0d9002  shl r14,#0x8
0d9004  calls 0x098580
0d9008  mov 0xd396,r4
0d900c  add r4,#0x80
0d9010  shr r4,#0x8
0d9012  movb 0xe359,RL4
0d9016  mov r12,#0x58c
0d901a  mov r13,#0x3d
0d901e  movbz r14,RL4
0d9020  calls 0x0973ea
0d9024  mov r12,#0x14ce
0d9028  mov r13,#0x3d
0d902c  movbz r14,0xe2d7
0d9030  calls 0x09738c
0d9034  mov r12,#0x1270
0d9038  mov r13,#0x3e
0d903c  calls 0x0974f2
0d9040  mov r9,r4
0d9042  mov r12,#0x511
0d9046  mov r13,#0x3d
0d904a  movbz r14,0xe2c0
0d904e  calls 0x0973ea
0d9052  movb RL4,0xe39e
0d9056  cmpb RL4,0x2216
0d905a  jmpr cc_NC,0x0d906e
0d905c  mov r12,0xd394
0d9060  mov r13,0x19de
0d9064  calls 0x09909e
0d9068  mov 0xd394,r4
0d906c  jmpr cc_UC,0x0d9088
0d906e  LAB_0d906e: movb RL4,0xe39e
0d9072  cmpb RL4,0x2214
0d9076  jmpr cc_ULE,0x0d9088
0d9078  mov r12,0xd394
0d907c  mov r13,0x19e2
0d9080  calls 0x09854e
0d9084  mov 0xd394,r4
0d9088  LAB_0d9088: mov r12,#0x1030
0d908c  mov r13,#0x3e
0d9090  calls 0x0974f2
0d9094  mov r12,r4
0d9096  mov r13,r9
0d9098  mov r14,0xd394
0d909c  calls 0x098580
0d90a0  mov 0xd392,r4
0d90a4  mov r9,[r0+]
0d90a6  rets
*/
