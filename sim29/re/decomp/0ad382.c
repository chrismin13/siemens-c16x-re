// FUN_0ad382 @ 0ad382  (4 bytes)

void FUN_0ad382(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd32;
  DAT_00fd32 = uVar1 & 0xefff;
  return;
}


/* ---- disassembly ----
0ad382  bclr 0xfd32.0xc
0ad384  rets
*/
