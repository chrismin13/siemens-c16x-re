// FUN_0a9438 @ 0a9438  (4 bytes)

void FUN_0a9438(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd28;
  DAT_00fd28 = uVar1 & 0xffbf;
  return;
}


/* ---- disassembly ----
0a9438  bclr 0xfd28.0x6
0a943a  rets
*/
