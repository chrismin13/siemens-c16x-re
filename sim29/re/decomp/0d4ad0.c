// FUN_0d4ad0 @ 0d4ad0  (6 bytes)

void FUN_0d4ad0(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  
  uVar2 = DAT_00fd78;
  uVar1 = DAT_00fd18;
  uVar3 = DAT_00fd78;
  DAT_00fd78 = uVar3 & 0xfffb | ((uVar1 & 0x4000) >> 0xe) << 2;
  return;
}


/* ---- disassembly ----
0d4ad0  bmov 0xfd78.0x2,0xfd18.0xe
0d4ad4  rets
*/
