// FUN_0b79bc @ 0b79bc  (6 bytes)

void FUN_0b79bc(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd3c;
  DAT_00fd3c = uVar1 | 0x800;
  uVar1 = DAT_00fd3c;
  DAT_00fd3c = uVar1 & 0xefff;
  return;
}


/* ---- disassembly ----
0b79bc  bset 0xfd3c.0xb
0b79be  bclr 0xfd3c.0xc
0b79c0  rets
*/
