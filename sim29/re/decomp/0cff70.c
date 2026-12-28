// FUN_0cff70 @ 0cff70  (144 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0cff70(void)

{
  ushort uVar1;
  short sVar2;
  short sVar3;
  byte bVar4;
  undefined2 uVar5;
  
  uVar1 = DAT_00fd60;
  if ((uVar1 & 1) == 0) {
    uVar1 = DAT_00fd60;
    DAT_00fd60 = uVar1 | 1;
    uVar1 = DAT_00d4f8;
    DAT_00e48c = uVar1 & 0x3ff;
    bVar4 = FUN_098116(0x76e2,uVar1 & 0x3ff);
    DAT_00e2d6 = bVar4;
    sVar3 = DAT_00fd5e;
    uVar1 = DAT_00fd5e;
    if (((uVar1 & 0x8000) != 0) || (sVar2 = DAT_00e48e, sVar2 != 0)) {
      sVar2 = DAT_00e48e;
      if (sVar2 == 0) {
        DAT_00e48e = _DAT_001ed4;
      }
      else {
        uVar5 = FUN_09909e(sVar2,1);
        DAT_00e48e = uVar5;
      }
    }
    if (DAT_001d5a < bVar4) {
      uVar1 = DAT_00fd5e;
      DAT_00fd5e = uVar1 | 0x8000;
      DAT_00e2d5 = 0xff;
      if (-1 < sVar3) {
        DAT_00e48e = _DAT_001ed4;
      }
    }
    uVar1 = DAT_00fd5e;
    if (((uVar1 & 0x8000) != 0) && ((ushort)bVar4 + (ushort)DAT_001d5b <= (ushort)DAT_001d5a)) {
      uVar1 = DAT_00fd5e;
      DAT_00fd5e = uVar1 & 0x7fff;
      DAT_00e2d5 = 0;
    }
  }
  else {
    uVar1 = DAT_00fd60;
    DAT_00fd60 = uVar1 & 0xfffe;
  }
  return;
}


/* ---- disassembly ----
0cff70  mov [-r0],r9
0cff72  mov [-r0],r6
0cff74  jb 0xfd60.0x0,0x0cfff8
0cff78  bset 0xfd60.0x0
0cff7a  mov r4,0xd4f8
0cff7e  and r4,#0x3ff
0cff82  mov 0xe48c,r4
0cff86  mov r12,#0x76e2
0cff8a  mov r13,r4
0cff8c  calls 0x098116
0cff90  movb RL6,RL4
0cff92  movb 0xe2d6,RL6
0cff96  bmov r9.0x0,0xfd5e.0xf
0cff9a  jb 0xfd5e.0xf,0x0cffa6
0cff9e  mov r4,0xe48e
0cffa2  cmp r4,#0x0
0cffa4  jmpr cc_EQ,0x0cffc4
0cffa6  LAB_0cffa6: mov r4,0xe48e
0cffaa  cmp r4,#0x0
0cffac  jmpr cc_EQ,0x0cffbc
0cffae  mov r12,r4
0cffb0  mov r13,#0x1
0cffb2  calls 0x09909e
0cffb6  mov 0xe48e,r4
0cffba  jmpr cc_UC,0x0cffc4
0cffbc  LAB_0cffbc: mov r4,0x1ed4
0cffc0  mov 0xe48e,r4
0cffc4  LAB_0cffc4: cmpb RL6,0x1d5a
0cffc8  jmpr cc_ULE,0x0cffdc
0cffca  bset 0xfd5e.0xf
0cffcc  movb 0xe2d5,0xff1e
0cffd0  jb r9.0x0,0x0cffdc
0cffd4  mov r4,0x1ed4
0cffd8  mov 0xe48e,r4
0cffdc  LAB_0cffdc: jnb 0xfd5e.0xf,0x0cfffa
0cffe0  movbz r4,0x1d5b
0cffe4  movbz r5,RL6
0cffe6  add r5,r4
0cffe8  movbz r4,0x1d5a
0cffec  cmp r5,r4
0cffee  jmpr cc_UGT,0x0cfffa
0cfff0  bclr 0xfd5e.0xf
0cfff2  movb 0xe2d5,0xff1c
0cfff6  jmpr cc_UC,0x0cfffa
0cfff8  LAB_0cfff8: bclr 0xfd60.0x0
0cfffa  LAB_0cfffa: mov r6,[r0+]
0cfffc  mov r9,[r0+]
0cfffe  rets
*/
