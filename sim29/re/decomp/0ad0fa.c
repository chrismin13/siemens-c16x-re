// FUN_0ad0fa @ 0ad0fa  (4 bytes)

void FUN_0ad0fa(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd32;
  DAT_00fd32 = uVar1 & 0xffbf;
  return;
}


/* ---- disassembly ----
0ad0fa  bclr 0xfd32.0x6
0ad0fc  rets
*/
