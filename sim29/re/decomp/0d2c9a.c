// FUN_0d2c9a @ 0d2c9a  (6 bytes)

void FUN_0d2c9a(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  
  uVar2 = DAT_00fd72;
  uVar1 = DAT_00fd18;
  uVar3 = DAT_00fd72;
  DAT_00fd72 = uVar3 & 0xfbff | ((uVar1 & 0x4000) >> 0xe) << 10;
  return;
}


/* ---- disassembly ----
0d2c9a  bmov 0xfd72.0xa,0xfd18.0xe
0d2c9e  rets
*/
