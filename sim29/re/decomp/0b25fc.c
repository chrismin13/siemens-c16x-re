// FUN_0b25fc @ 0b25fc  (6 bytes)

void FUN_0b25fc(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd38;
  DAT_00fd38 = uVar1 & 0xff7f;
  uVar1 = DAT_00fd38;
  DAT_00fd38 = uVar1 & 0xfeff;
  return;
}


/* ---- disassembly ----
0b25fc  bclr 0xfd38.0x7
0b25fe  bclr 0xfd38.0x8
0b2600  rets
*/
