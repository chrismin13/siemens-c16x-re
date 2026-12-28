// FUN_0d23aa @ 0d23aa  (4 bytes)

void FUN_0d23aa(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd70;
  DAT_00fd70 = uVar1 | 0x80;
  return;
}


/* ---- disassembly ----
0d23aa  bset 0xfd70.0x7
0d23ac  rets
*/
