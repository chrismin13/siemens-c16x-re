// FUN_0d2ca0 @ 0d2ca0  (6 bytes)

void FUN_0d2ca0(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  
  uVar2 = DAT_00fd72;
  uVar1 = DAT_00fd18;
  uVar3 = DAT_00fd72;
  DAT_00fd72 = uVar3 & 0xf7ff | ((uVar1 & 0x4000) >> 0xe) << 0xb;
  return;
}


/* ---- disassembly ----
0d2ca0  bmov 0xfd72.0xb,0xfd18.0xe
0d2ca4  rets
*/
