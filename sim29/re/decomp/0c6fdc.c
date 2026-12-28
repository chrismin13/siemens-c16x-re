// FUN_0c6fdc @ 0c6fdc  (8 bytes)

void FUN_0c6fdc(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd4c;
  DAT_00fd4c = uVar1 & 0xffdf;
  DAT_00cf5a = 0;
  return;
}


/* ---- disassembly ----
0c6fdc  bclr 0xfd4c.0x5
0c6fde  mov 0xcf5a,0xff1c
0c6fe2  rets
*/
