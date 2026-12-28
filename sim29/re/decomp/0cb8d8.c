// FUN_0cb8d8 @ 0cb8d8  (26 bytes)

void FUN_0cb8d8(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd54;
  DAT_00fd54 = uVar1 & 0xefff;
  DAT_00f3f2 = 0;
  uVar1 = DAT_00fd54;
  DAT_00fd54 = uVar1 & 0xf7ff;
  DAT_00f6cc = 0;
  DAT_00f6ce = 0;
  DAT_00f6ca = 0;
  DAT_00f6d0 = 0;
  return;
}


/* ---- disassembly ----
0cb8d8  bclr 0xfd54.0xc
0cb8da  movb 0xf3f2,0xff1c
0cb8de  bclr 0xfd54.0xb
0cb8e0  mov 0xf6cc,0xff1c
0cb8e4  mov 0xf6ce,0xff1c
0cb8e8  mov 0xf6ca,0xff1c
0cb8ec  mov 0xf6d0,0xff1c
0cb8f0  rets
*/
