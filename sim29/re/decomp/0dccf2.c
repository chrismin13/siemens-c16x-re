// FUN_0dccf2 @ 0dccf2  (60 bytes)

void FUN_0dccf2(void)

{
  ushort uVar1;
  
  DAT_00e3a7 = DAT_002220;
  DAT_00e3a8 = DAT_002221;
  uVar1 = DAT_00fd8c;
  DAT_00fd8c = uVar1 | 0x800;
  uVar1 = DAT_00fd8c;
  DAT_00fd8c = uVar1 & 0xdfff;
  DAT_00e3af = 0;
  DAT_00e3b0 = 0;
  uVar1 = DAT_00fd8e;
  DAT_00fd8e = uVar1 | 0x40;
  uVar1 = DAT_00fd8e;
  DAT_00fd8e = uVar1 & 0xff7f;
  DAT_00e3b2 = 0;
  DAT_00e3b3 = 0;
  uVar1 = DAT_00fd8e;
  DAT_00fd8e = uVar1 | 0x100;
  uVar1 = DAT_00fd8e;
  DAT_00fd8e = uVar1 & 0xfdff;
  DAT_00e3b5 = 0;
  DAT_00e3b6 = 0;
  uVar1 = DAT_00fd8e;
  DAT_00fd8e = uVar1 & 0xfff7;
  uVar1 = DAT_00fd8e;
  DAT_00fd8e = uVar1 & 0xfffb;
  uVar1 = DAT_00fd8c;
  DAT_00fd8c = uVar1 & 0xbfff;
  return;
}


/* ---- disassembly ----
0dccf2  movb RL4,0x2220
0dccf6  movb 0xe3a7,RL4
0dccfa  movb RL5,0x2221
0dccfe  movb 0xe3a8,RL5
0dcd02  bset 0xfd8c.0xb
0dcd04  bclr 0xfd8c.0xd
0dcd06  movb 0xe3af,0xff1c
0dcd0a  movb 0xe3b0,0xff1c
0dcd0e  bset 0xfd8e.0x6
0dcd10  bclr 0xfd8e.0x7
0dcd12  movb 0xe3b2,0xff1c
0dcd16  movb 0xe3b3,0xff1c
0dcd1a  bset 0xfd8e.0x8
0dcd1c  bclr 0xfd8e.0x9
0dcd1e  movb 0xe3b5,0xff1c
0dcd22  movb 0xe3b6,0xff1c
0dcd26  bclr 0xfd8e.0x3
0dcd28  bclr 0xfd8e.0x2
0dcd2a  bclr 0xfd8c.0xe
0dcd2c  ret
*/
