// FUN_0aa3b6 @ 0aa3b6  (4 bytes)

void FUN_0aa3b6(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd28;
  DAT_00fd28 = uVar1 | 0x1000;
  return;
}


/* ---- disassembly ----
0aa3b6  bset 0xfd28.0xc
0aa3b8  rets
*/
