// FUN_0bcfae @ 0bcfae  (10 bytes)

void FUN_0bcfae(void)

{
  ushort uVar1;
  
  DAT_00e1ae = 0;
  uVar1 = DAT_00fd44;
  DAT_00fd44 = uVar1 | 0x20;
  uVar1 = DAT_00fd44;
  DAT_00fd44 = uVar1 & 0xffef;
  return;
}


/* ---- disassembly ----
0bcfae  movb 0xe1ae,0xff1c
0bcfb2  bset 0xfd44.0x5
0bcfb4  bclr 0xfd44.0x4
0bcfb6  rets
*/
