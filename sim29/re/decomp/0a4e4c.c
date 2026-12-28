// FUN_0a4e4c @ 0a4e4c  (6 bytes)

void FUN_0a4e4c(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd22;
  DAT_00fd22 = uVar1 & 0xffef;
  uVar1 = DAT_00fd22;
  DAT_00fd22 = uVar1 & 0xffdf;
  return;
}


/* ---- disassembly ----
0a4e4c  bclr 0xfd22.0x4
0a4e4e  bclr 0xfd22.0x5
0a4e50  rets
*/
