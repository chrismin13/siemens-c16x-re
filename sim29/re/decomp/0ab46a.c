// FUN_0ab46a @ 0ab46a  (14 bytes)

void FUN_0ab46a(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar1 = DAT_00fd2c;
  uVar3 = DAT_00fdf4;
  uVar2 = DAT_00fd2c;
  DAT_00fd2c = uVar2 & 0xfdff | ((uVar3 & 0x80) >> 7) << 9;
  uVar1 = DAT_00fd2c;
  uVar2 = DAT_00fd2c;
  uVar3 = DAT_00fd2c;
  DAT_00fd2c = uVar3 & 0xfeff | ((uVar2 & 0x200) >> 9) << 8;
  uVar1 = DAT_00fd2c;
  uVar2 = DAT_00fd2c;
  uVar3 = DAT_00fd2c;
  DAT_00fd2c = uVar3 & 0xff7f | ((uVar2 & 0x100) >> 8) << 7;
  return;
}


/* ---- disassembly ----
0ab46a  bmov 0xfd2c.0x9,0xfdf4.0x7
0ab46e  bmov 0xfd2c.0x8,0xfd2c.0x9
0ab472  bmov 0xfd2c.0x7,0xfd2c.0x8
0ab476  rets
*/
