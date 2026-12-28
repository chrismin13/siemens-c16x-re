// FUN_0d350e @ 0d350e  (4 bytes)

void FUN_0d350e(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd74;
  DAT_00fd74 = uVar1 | 0x20;
  return;
}


/* ---- disassembly ----
0d350e  bset 0xfd74.0x5
0d3510  rets
*/
