// FUN_0ac194 @ 0ac194  (42 bytes)

void FUN_0ac194(void)

{
  undefined1 uVar1;
  ushort uVar2;
  char cVar3;
  
  DAT_00e10d = 0;
  DAT_00e10e = 0;
  uVar2 = DAT_00fd2e;
  DAT_00fd2e = uVar2 & 0xfffb;
  uVar2 = DAT_00fd2e;
  DAT_00fd2e = uVar2 | 8;
  uVar2 = DAT_00fd2e;
  DAT_00fd2e = uVar2 & 0xffdf;
  uVar2 = DAT_00fd2e;
  DAT_00fd2e = uVar2 & 0xffef;
  DAT_00e110 = 0;
  uVar2 = DAT_00fd2e;
  DAT_00fd2e = uVar2 & 0xffbf;
  uVar1 = DAT_00e02f;
  cVar3 = FUN_098c96(uVar1,0xc0);
  DAT_00e10f = cVar3 + '\x02';
  return;
}


/* ---- disassembly ----
0ac194  movb 0xe10d,0xff1c
0ac198  movb 0xe10e,0xff1c
0ac19c  bclr 0xfd2e.0x2
0ac19e  bset 0xfd2e.0x3
0ac1a0  bclr 0xfd2e.0x5
0ac1a2  bclr 0xfd2e.0x4
0ac1a4  movb 0xe110,0xff1c
0ac1a8  bclr 0xfd2e.0x6
0ac1aa  movbz r12,0xe02f
0ac1ae  mov r13,#0xc0
0ac1b2  calls 0x098c96
0ac1b6  addb RL4,#0x2
0ac1b8  movb 0xe10f,RL4
0ac1bc  rets
*/
