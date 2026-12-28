// FUN_09d744 @ 09d744  (4 bytes)

void FUN_09d744(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd18;
  DAT_00fd18 = uVar1 & 0xffef;
  return;
}


/* ---- disassembly ----
09d744  bclr 0xfd18.0x4
09d746  rets
*/
