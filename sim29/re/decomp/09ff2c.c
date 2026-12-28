// FUN_09ff2c @ 09ff2c  (6 bytes)

void FUN_09ff2c(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  
  uVar2 = DAT_00fd20;
  uVar1 = DAT_00fd18;
  uVar3 = DAT_00fd20;
  DAT_00fd20 = uVar3 & 0xffbf | ((uVar1 & 0x4000) >> 0xe) << 6;
  return;
}


/* ---- disassembly ----
09ff2c  bmov 0xfd20.0x6,0xfd18.0xe
09ff30  rets
*/
