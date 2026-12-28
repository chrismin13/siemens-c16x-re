// FUN_0b0bfe @ 0b0bfe  (4 bytes)

void FUN_0b0bfe(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd36;
  DAT_00fd36 = uVar1 & 0xf7ff;
  return;
}


/* ---- disassembly ----
0b0bfe  bclr 0xfd36.0xb
0b0c00  rets
*/
