// FUN_0d7834 @ 0d7834  (4 bytes)

void FUN_0d7834(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd7e;
  DAT_00fd7e = uVar1 | 0x2000;
  return;
}


/* ---- disassembly ----
0d7834  bset 0xfd7e.0xd
0d7836  rets
*/
