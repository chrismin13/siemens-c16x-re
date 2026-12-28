// FUN_0d1410 @ 0d1410  (80 bytes)

ushort FUN_0d1410(void)

{
  ushort uVar1;
  short sVar2;
  undefined2 uVar3;
  ushort uVar4;
  ushort uVar5;
  
  uVar1 = DAT_00ca84;
  if ((uVar1 & 0x80) == 0) {
    uVar1 = DAT_00fd66;
    if ((uVar1 & 0x80) != 0) {
      uVar1 = DAT_00fd9c;
      DAT_00fd9c = uVar1 | 8;
      uVar1 = DAT_00fd9c;
      if ((uVar1 & 4) == 0) {
        uVar1 = DAT_00fdc4;
        DAT_00fdc4 = uVar1 | 0x100;
      }
      uVar1 = DAT_00fd66;
      DAT_00fd66 = uVar1 | 4;
      uVar1 = DAT_00fd66;
      DAT_00fd66 = uVar1 | 2;
    }
  }
  else {
    sVar2 = DAT_00cab6;
    if (sVar2 == 0) {
      uVar1 = DAT_00fd9c;
      DAT_00fd9c = uVar1 & 0xfff7;
      uVar1 = DAT_00fd9c;
      if ((uVar1 & 4) == 0) {
        uVar1 = DAT_00fdc4;
        DAT_00fdc4 = uVar1 & 0xfeff;
      }
      uVar1 = DAT_00fd66;
      DAT_00fd66 = uVar1 & 0xfffb;
      uVar1 = DAT_00fd66;
      DAT_00fd66 = uVar1 & 0xfffd;
    }
    else {
      uVar1 = DAT_00fd9c;
      DAT_00fd9c = uVar1 | 8;
      uVar1 = DAT_00fd9c;
      if ((uVar1 & 4) == 0) {
        uVar1 = DAT_00fdc4;
        DAT_00fdc4 = uVar1 | 0x100;
      }
      uVar1 = DAT_00fd66;
      DAT_00fd66 = uVar1 | 4;
      uVar1 = DAT_00fd66;
      DAT_00fd66 = uVar1 | 2;
    }
  }
  uVar1 = DAT_00ca84;
  uVar3 = PSW;
  uVar4 = PSW;
  uVar5 = PSW;
  PSW = uVar5 & 0xffbf | ((uVar4 & 8) >> 3 ^ 1) << 6;
  uVar3 = DAT_00fd66;
  uVar5 = PSW;
  uVar4 = DAT_00fd66;
  DAT_00fd66 = uVar4 & 0xff7f | ((uVar5 & 0x40) >> 6) << 7;
  return uVar1 >> 7 & 1;
}


/* ---- disassembly ----
0d1410  mov r4,0xca84
0d1414  jnb r4.0x7,0x0d143c
0d1418  mov r5,0xcab6
0d141c  cmp r5,#0x0
0d141e  jmpr cc_EQ,0x0d142e
0d1420  bset 0xfd9c.0x3
0d1422  jb 0xfd9c.0x2,0x0d1428
0d1426  bset 0xfdc4.0x8
0d1428  LAB_0d1428: bset 0xfd66.0x2
0d142a  bset 0xfd66.0x1
0d142c  jmpr cc_UC,0x0d144c
0d142e  LAB_0d142e: bclr 0xfd9c.0x3
0d1430  jb 0xfd9c.0x2,0x0d1436
0d1434  bclr 0xfdc4.0x8
0d1436  LAB_0d1436: bclr 0xfd66.0x2
0d1438  bclr 0xfd66.0x1
0d143a  jmpr cc_UC,0x0d144c
0d143c  LAB_0d143c: jnb 0xfd66.0x7,0x0d144c
0d1440  bset 0xfd9c.0x3
0d1442  jb 0xfd9c.0x2,0x0d1448
0d1446  bset 0xfdc4.0x8
0d1448  LAB_0d1448: bset 0xfd66.0x2
0d144a  bset 0xfd66.0x1
0d144c  LAB_0d144c: mov r4,0xca84
0d1450  shr r4,#0x7
0d1452  and r4,#0x1
0d1454  cmp r4,#0x0
0d1456  bmovn 0xff10.0x6,0xff10.0x3
0d145a  bmov 0xfd66.0x7,0xff10.0x6
0d145e  rets
*/
