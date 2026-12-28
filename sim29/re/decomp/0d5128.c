// FUN_0d5128 @ 0d5128  (60 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0d5128(void)

{
  ushort uVar1;
  
  DAT_00e788 = _DAT_002130;
  DAT_00e78a = _DAT_002132;
  DAT_00e784 = _DAT_00211c;
  DAT_00e786 = _DAT_00211e;
  DAT_00e780 = _DAT_00211c;
  DAT_00e782 = _DAT_00211e;
  FUN_0d5f4a();
  uVar1 = DAT_00fd7a;
  if ((uVar1 & 0x1000) == 0) {
    uVar1 = DAT_00fd78;
    DAT_00fd78 = uVar1 | 0x4000;
  }
  return;
}


/* ---- disassembly ----
0d5128  mov r4,0x2130
0d512c  mov 0xe788,r4
0d5130  mov r5,0x2132
0d5134  mov 0xe78a,r5
0d5138  mov r2,0x211c
0d513c  mov 0xe784,r2
0d5140  mov r3,0x211e
0d5144  mov 0xe786,r3
0d5148  mov r1,0x211c
0d514c  mov 0xe780,r1
0d5150  mov r2,0x211e
0d5154  mov 0xe782,r2
0d5158  calls 0x0d5f4a
0d515c  jb 0xfd7a.0xc,0x0d5162
0d5160  bset 0xfd78.0xe
0d5162  LAB_0d5162: rets
*/
