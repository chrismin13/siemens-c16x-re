// FUN_0ab478 @ 0ab478  (6 bytes)

void FUN_0ab478(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar1 = DAT_00fd2c;
  uVar3 = DAT_00fdf4;
  uVar2 = DAT_00fd2c;
  DAT_00fd2c = uVar2 & 0xfbff | ((uVar3 & 0x80) >> 7) << 10;
  return;
}


/* ---- disassembly ----
0ab478  bmov 0xfd2c.0xa,0xfdf4.0x7
0ab47c  rets
*/
