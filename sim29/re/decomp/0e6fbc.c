// FUN_0e6fbc @ 0e6fbc  (6 bytes)

void FUN_0e6fbc(void)

{
  ushort uVar1;
  
  uVar1 = P3;
  P3 = uVar1 & 0x7fff;
  uVar1 = DAT_00fd94;
  DAT_00fd94 = uVar1 | 1;
  return;
}


/* ---- disassembly ----
0e6fbc  bclr 0xffc4.0xf
0e6fbe  bset 0xfd94.0x0
0e6fc0  rets
*/
