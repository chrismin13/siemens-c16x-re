// FUN_09ffa8 @ 09ffa8  (6 bytes)

void FUN_09ffa8(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar1 = DAT_00fd26;
  uVar3 = DAT_00fd86;
  uVar2 = DAT_00fd26;
  DAT_00fd26 = uVar2 & 0xbfff | ((uVar3 & 8) >> 3) << 0xe;
  return;
}


/* ---- disassembly ----
09ffa8  bmov 0xfd26.0xe,0xfd86.0x3
09ffac  rets
*/
