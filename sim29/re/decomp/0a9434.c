// FUN_0a9434 @ 0a9434  (4 bytes)

void FUN_0a9434(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd28;
  DAT_00fd28 = uVar1 & 0xfdff;
  return;
}


/* ---- disassembly ----
0a9434  bclr 0xfd28.0x9
0a9436  rets
*/
