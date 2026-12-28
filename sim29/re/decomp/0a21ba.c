// FUN_0a21ba @ 0a21ba  (4 bytes)

void FUN_0a21ba(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd06;
  DAT_00fd06 = uVar1 & 0x7fff;
  return;
}


/* ---- disassembly ----
0a21ba  bclr 0xfd06.0xf
0a21bc  rets
*/
