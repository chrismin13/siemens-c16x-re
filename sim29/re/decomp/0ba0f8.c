// FUN_0ba0f8 @ 0ba0f8  (4 bytes)

void FUN_0ba0f8(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd40;
  DAT_00fd40 = uVar1 | 8;
  return;
}


/* ---- disassembly ----
0ba0f8  bset 0xfd40.0x3
0ba0fa  rets
*/
