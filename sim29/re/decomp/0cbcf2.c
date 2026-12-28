// FUN_0cbcf2 @ 0cbcf2  (14 bytes)

void FUN_0cbcf2(void)

{
  ushort uVar1;
  
  DAT_00c354 = 0;
  DAT_00e798 = 1;
  uVar1 = DAT_00fdf6;
  DAT_00fdf6 = uVar1 | 0x2000;
  return;
}


/* ---- disassembly ----
0cbcf2  mov 0xc354,0xff1c
0cbcf6  movb RL4,#0x1
0cbcf8  movb 0xe798,RL4
0cbcfc  bset 0xfdf6.0xd
0cbcfe  rets
*/
