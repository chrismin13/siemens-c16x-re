// FUN_0d5198 @ 0d5198  (8 bytes)

void FUN_0d5198(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd7a;
  DAT_00fd7a = uVar1 | 0x1000;
  uVar1 = DAT_00fd78;
  DAT_00fd78 = uVar1 & 0xbfff;
  uVar1 = DAT_00fd7a;
  DAT_00fd7a = uVar1 & 0xdfff;
  return;
}


/* ---- disassembly ----
0d5198  bset 0xfd7a.0xc
0d519a  bclr 0xfd78.0xe
0d519c  bclr 0xfd7a.0xd
0d519e  rets
*/
