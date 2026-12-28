// FUN_09dbfc @ 09dbfc  (6 bytes)

void FUN_09dbfc(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar1 = DAT_00fd1a;
  uVar3 = DAT_00fd86;
  uVar2 = DAT_00fd1a;
  DAT_00fd1a = uVar2 & 0xfffd | ((uVar3 & 8) >> 3) << 1;
  return;
}


/* ---- disassembly ----
09dbfc  bmov 0xfd1a.0x1,0xfd86.0x3
09dc00  rets
*/
