// FUN_0e6fb0 @ 0e6fb0  (6 bytes)

void FUN_0e6fb0(void)

{
  ushort uVar1;
  
  uVar1 = P3;
  P3 = uVar1 | 0x8000;
  uVar1 = DAT_00fd94;
  DAT_00fd94 = uVar1 & 0xfffe;
  return;
}


/* ---- disassembly ----
0e6fb0  bset 0xffc4.0xf
0e6fb2  bclr 0xfd94.0x0
0e6fb4  rets
*/
