// FUN_0cff48 @ 0cff48  (6 bytes)

void FUN_0cff48(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd5e;
  DAT_00fd5e = uVar1 | 0x4000;
  uVar1 = DAT_00fd5e;
  DAT_00fd5e = uVar1 & 0xdfff;
  return;
}


/* ---- disassembly ----
0cff48  bset 0xfd5e.0xe
0cff4a  bclr 0xfd5e.0xd
0cff4c  rets
*/
