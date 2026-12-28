// FUN_0b6140 @ 0b6140  (68 bytes)

void FUN_0b6140(void)

{
  char cVar1;
  byte bVar2;
  ushort uVar3;
  
  uVar3 = DAT_00fdec;
  DAT_00fdec = uVar3 & 0xfbff;
  DAT_00d7f6 = 0;
  DAT_00d7f7 = 0;
  cVar1 = DAT_00d7e1;
  if (cVar1 == '\x01') {
    DAT_00d7e6 = DAT_001967;
    bVar2 = DAT_00d7f8;
    DAT_00d7f8 = bVar2 | 0x10;
    uVar3 = DAT_00fdec;
    if ((uVar3 & 4) == 0) {
      uVar3 = DAT_00fdec;
      DAT_00fdec = uVar3 | 4;
      FUN_0e82f0(0);
    }
  }
  else {
    DAT_00d7f8 = 0;
  }
  DAT_00d7ee = 10;
  DAT_00d7e9 = 0x3c;
  return;
}


/* ---- disassembly ----
0b6140  bclr 0xfdec.0xa
0b6142  movb 0xd7f6,0xff1c
0b6146  movb 0xd7f7,0xff1c
0b614a  movb RL4,0xd7e1
0b614e  cmpb RL4,#0x1
0b6150  jmpr cc_NE,0x0b6170
0b6152  movb RL5,0x1967
0b6156  movb 0xd7e6,RL5
0b615a  movb RL3,#0x10
0b615e  orb 0xd7f8,RL3
0b6162  jb 0xfdec.0x2,0x0b6174
0b6166  bset 0xfdec.0x2
0b6168  mov r12,#0x0
0b616a  calls 0x0e82f0
0b616e  jmpr cc_UC,0x0b6174
0b6170  LAB_0b6170: movb 0xd7f8,0xff1c
0b6174  LAB_0b6174: movb RL4,#0xa
0b6176  movb 0xd7ee,RL4
0b617a  movb RL5,#0x3c
0b617e  movb 0xd7e9,RL5
0b6182  rets
*/
