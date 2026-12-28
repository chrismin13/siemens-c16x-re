// FUN_097078 @ 097078  (90 bytes)

void FUN_097078(void)

{
  short sVar1;
  char cVar2;
  byte bVar3;
  ushort uVar4;
  
  DAT_00d46a = 0;
  DAT_00d46c = 0xffff;
  sVar1 = DAT_00d46a;
  if (sVar1 != 0) {
    uVar4 = DAT_00fd9a;
    DAT_00fd9a = uVar4 | 0x80;
    uVar4 = DAT_00fdf0;
    DAT_00fdf0 = uVar4 & 0xbfff;
  }
  DAT_00e37b = 0;
  DAT_00e380 = 0xff;
  cVar2 = DAT_00e37b;
  if (cVar2 != '\0') {
    uVar4 = DAT_00fd9a;
    DAT_00fd9a = uVar4 | 0x80;
    uVar4 = DAT_00fdf0;
    DAT_00fdf0 = uVar4 & 0xbfff;
  }
  DAT_00e37c = DAT_003f4a;
  DAT_00e37f = ~DAT_003f4a;
  bVar3 = DAT_00e37c;
  if (bVar3 != DAT_003f4a) {
    uVar4 = DAT_00fd9a;
    DAT_00fd9a = uVar4 | 0x80;
    uVar4 = DAT_00fdf0;
    DAT_00fdf0 = uVar4 & 0xbfff;
  }
  DAT_00e37d = 0;
  DAT_00e381 = 0xff;
  cVar2 = DAT_00e37d;
  if (cVar2 != '\0') {
    uVar4 = DAT_00fd9a;
    DAT_00fd9a = uVar4 | 0x80;
    uVar4 = DAT_00fdf0;
    DAT_00fdf0 = uVar4 & 0xbfff;
  }
  return;
}


/* ---- disassembly ----
097078  mov 0xd46a,0xff1c
09707c  mov 0xd46c,0xff1e
097080  mov r4,0xd46a
097084  cmp r4,#0x0
097086  jmpr cc_EQ,0x09708c
097088  bset 0xfd9a.0x7
09708a  bclr 0xfdf0.0xe
09708c  LAB_09708c: movb 0xe37b,0xff1c
097090  movb 0xe380,0xff1e
097094  movb RL4,0xe37b
097098  cmpb RL4,#0x0
09709a  jmpr cc_EQ,0x0970a0
09709c  bset 0xfd9a.0x7
09709e  bclr 0xfdf0.0xe
0970a0  LAB_0970a0: movb RL4,0x3f4a
0970a4  movb 0xe37c,RL4
0970a8  cplb RL4
0970aa  movb 0xe37f,RL4
0970ae  movb RL5,0xe37c
0970b2  cmpb RL5,0x3f4a
0970b6  jmpr cc_EQ,0x0970bc
0970b8  bset 0xfd9a.0x7
0970ba  bclr 0xfdf0.0xe
0970bc  LAB_0970bc: movb 0xe37d,0xff1c
0970c0  movb 0xe381,0xff1e
0970c4  movb RL4,0xe37d
0970c8  cmpb RL4,#0x0
0970ca  jmpr cc_EQ,0x0970d0
0970cc  bset 0xfd9a.0x7
0970ce  bclr 0xfdf0.0xe
0970d0  LAB_0970d0: rets
*/
