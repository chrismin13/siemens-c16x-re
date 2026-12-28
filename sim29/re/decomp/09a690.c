// FUN_09a690 @ 09a690  (14 bytes)

void FUN_09a690(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd92;
  DAT_00fd92 = uVar1 & 0xfdff;
  uVar1 = DAT_00fd92;
  DAT_00fd92 = uVar1 & 0xfeff;
  uVar1 = DAT_00fd9e;
  DAT_00fd9e = uVar1 | 8;
  uVar1 = DAT_00fd9e;
  DAT_00fd9e = uVar1 | 0x10;
  uVar1 = DAT_00fda2;
  DAT_00fda2 = uVar1 | 0x200;
  uVar1 = DAT_00fd92;
  DAT_00fd92 = uVar1 | 0x400;
  return;
}


/* ---- disassembly ----
09a690  bclr 0xfd92.0x9
09a692  bclr 0xfd92.0x8
09a694  bset 0xfd9e.0x3
09a696  bset 0xfd9e.0x4
09a698  bset 0xfda2.0x9
09a69a  bset 0xfd92.0xa
09a69c  rets
*/
