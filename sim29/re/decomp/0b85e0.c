// FUN_0b85e0 @ 0b85e0  (4 bytes)

void FUN_0b85e0(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd40;
  DAT_00fd40 = uVar1 | 1;
  return;
}


/* ---- disassembly ----
0b85e0  bset 0xfd40.0x0
0b85e2  rets
*/
