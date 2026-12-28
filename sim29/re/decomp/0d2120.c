// FUN_0d2120 @ 0d2120  (4 bytes)

void FUN_0d2120(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd6e;
  DAT_00fd6e = uVar1 | 0x800;
  return;
}


/* ---- disassembly ----
0d2120  bset 0xfd6e.0xb
0d2122  rets
*/
