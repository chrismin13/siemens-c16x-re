// FUN_0d2710 @ 0d2710  (4 bytes)

void FUN_0d2710(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd72;
  DAT_00fd72 = uVar1 & 0xff7f;
  return;
}


/* ---- disassembly ----
0d2710  bclr 0xfd72.0x7
0d2712  rets
*/
