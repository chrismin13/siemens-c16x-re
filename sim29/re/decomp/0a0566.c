// FUN_0a0566 @ 0a0566  (40 bytes)

void FUN_0a0566(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd1e;
  DAT_00fd1e = uVar1 | 0x200;
  uVar1 = DAT_00fd9c;
  DAT_00fd9c = uVar1 | 0x800;
  uVar1 = DAT_00fd9c;
  if ((uVar1 & 0x400) == 0) {
    uVar1 = P7;
    P7 = uVar1 | 0x80;
  }
  uVar1 = CC14IC;
  CC14IC = uVar1 & 0xff7f;
  uVar1 = CC14IC;
  CC14IC = uVar1 | 0x40;
  DAT_00c930 = 2;
  DAT_00c932 = 1;
  DAT_00e068 = 0x40;
  uVar1 = DAT_00fd1e;
  DAT_00fd1e = uVar1 | 0x400;
  uVar1 = DAT_00fd1e;
  DAT_00fd1e = uVar1 | 0x1000;
  return;
}


/* ---- disassembly ----
0a0566  bset 0xfd1e.0x9
0a0568  bset 0xfd9c.0xb
0a056a  jb 0xfd9c.0xa,0x0a0570
0a056e  bset 0xffd0.0x7
0a0570  LAB_0a0570: bclr 0xff94.0x7
0a0572  bset 0xff94.0x6
0a0574  mov r4,#0x2
0a0576  mov 0xc930,r4
0a057a  mov r5,#0x1
0a057c  mov 0xc932,r5
0a0580  movb RL4,#0x40
0a0584  movb 0xe068,RL4
0a0588  bset 0xfd1e.0xa
0a058a  bset 0xfd1e.0xc
0a058c  rets
*/
