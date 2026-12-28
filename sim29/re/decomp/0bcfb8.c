// FUN_0bcfb8 @ 0bcfb8  (26 bytes)

void FUN_0bcfb8(void)

{
  undefined2 uVar1;
  ushort uVar2;
  
  uVar2 = DAT_00fd42;
  DAT_00fd42 = uVar2 & 0xefff;
  uVar2 = DAT_00fd44;
  DAT_00fd44 = uVar2 & 0xffbf;
  uVar2 = DAT_00fd44;
  DAT_00fd44 = uVar2 | 0x20;
  DAT_00f3f0 = DAT_00cca8;
  uVar1 = DAT_00cdae;
  DAT_00cb7c = uVar1;
  uVar2 = DAT_00fd42;
  DAT_00fd42 = uVar2 & 0xdfff;
  return;
}


/* ---- disassembly ----
0bcfb8  bclr 0xfd42.0xc
0bcfba  bclr 0xfd44.0x6
0bcfbc  bset 0xfd44.0x5
0bcfbe  movb RL4,0xcca8
0bcfc2  movb 0xf3f0,RL4
0bcfc6  mov r4,0xcdae
0bcfca  mov 0xcb7c,r4
0bcfce  bclr 0xfd42.0xd
0bcfd0  rets
*/
