// FUN_09c5fa @ 09c5fa  (4 bytes)

void FUN_09c5fa(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd14;
  DAT_00fd14 = uVar1 & 0xffef;
  return;
}


/* ---- disassembly ----
09c5fa  bclr 0xfd14.0x4
09c5fc  rets
*/
