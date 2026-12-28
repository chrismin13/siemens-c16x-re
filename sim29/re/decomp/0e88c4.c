// FUN_0e88c4 @ 0e88c4  (32 bytes)

void FUN_0e88c4(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd9e;
  DAT_00fd9e = uVar1 & 0xfffb;
  uVar1 = DAT_00fdaa;
  DAT_00fdaa = uVar1 | 0x1000;
  DAT_00f5a5 = 3;
  DAT_00f5a6 = 8;
  DAT_00fb54 = 0;
  DAT_00f5a7 = 4;
  DAT_00fb52 = 0;
  return;
}


/* ---- disassembly ----
0e88c4  bclr 0xfd9e.0x2
0e88c6  bset 0xfdaa.0xc
0e88c8  movb RL4,#0x3
0e88ca  movb 0xf5a5,RL4
0e88ce  movb RL4,#0x8
0e88d0  movb 0xf5a6,RL4
0e88d4  mov 0xfb54,0xff1c
0e88d8  movb RL4,#0x4
0e88da  movb 0xf5a7,RL4
0e88de  mov 0xfb52,0xff1c
0e88e2  rets
*/
