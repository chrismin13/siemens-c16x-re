// FUN_0a9430 @ 0a9430  (4 bytes)

void FUN_0a9430(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd28;
  DAT_00fd28 = uVar1 & 0xfbff;
  return;
}


/* ---- disassembly ----
0a9430  bclr 0xfd28.0xa
0a9432  rets
*/
