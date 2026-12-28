// FUN_09ffae @ 09ffae  (6 bytes)

void FUN_09ffae(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar1 = DAT_00fd26;
  uVar3 = DAT_00fd86;
  uVar2 = DAT_00fd26;
  DAT_00fd26 = uVar2 & 0x7fff | ((uVar3 & 8) >> 3) << 0xf;
  return;
}


/* ---- disassembly ----
09ffae  bmov 0xfd26.0xf,0xfd86.0x3
09ffb2  rets
*/
