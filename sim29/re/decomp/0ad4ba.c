// FUN_0ad4ba @ 0ad4ba  (4 bytes)

void FUN_0ad4ba(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd34;
  DAT_00fd34 = uVar1 & 0xfffe;
  return;
}


/* ---- disassembly ----
0ad4ba  bclr 0xfd34.0x0
0ad4bc  rets
*/
