// FUN_096094 @ 096094  (6 bytes)

void FUN_096094(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd9a;
  DAT_00fd9a = uVar1 & 0xff7f;
  uVar1 = DAT_00fdf0;
  DAT_00fdf0 = uVar1 | 0x4000;
  return;
}


/* ---- disassembly ----
096094  bclr 0xfd9a.0x7
096096  bset 0xfdf0.0xe
096098  rets
*/
