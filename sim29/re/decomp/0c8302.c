// FUN_0c8302 @ 0c8302  (118 bytes)

void FUN_0c8302(void)

{
  byte bVar1;
  undefined1 uVar2;
  byte bVar3;
  ushort uVar4;
  short sVar5;
  undefined2 uVar6;
  
  if (DAT_002230 == '\0') {
    uVar6 = DAT_00c8ea;
    DAT_00d0d8 = uVar6;
  }
  else {
    DAT_00d0d8 = 0;
  }
  uVar6 = DAT_00d0d8;
  DAT_00d08e = uVar6;
  DAT_00d096 = uVar6;
  DAT_00d082 = 0;
  uVar4 = DAT_00fd4e;
  DAT_00fd4e = uVar4 & 0xfff7;
  bVar1 = DAT_00c284;
  bVar3 = DAT_00e30e;
  sVar5 = (bVar1 + 0x7f) - (ushort)bVar3;
  if (sVar5 < 1) {
    DAT_00e256 = 0;
  }
  else if (sVar5 < 0xff) {
    DAT_00e256 = (char)sVar5;
  }
  else {
    DAT_00e256 = 0xff;
  }
  uVar2 = DAT_00e256;
  sVar5 = FUN_09808a(0x74a6,uVar2);
  uVar6 = DAT_00c33a;
  uVar6 = FUN_0984b2(uVar6,sVar5 + -0x8000);
  DAT_00c33a = uVar6;
  return;
}


/* ---- disassembly ----
0c8302  mov [-r0],r9
0c8304  movb RL4,0x2230
0c8308  cmpb RL4,#0x0
0c830a  jmpr cc_EQ,0x0c8312
0c830c  mov 0xd0d8,0xff1c
0c8310  jmpr cc_UC,0x0c831a
0c8312  LAB_0c8312: mov r4,0xc8ea
0c8316  mov 0xd0d8,r4
0c831a  LAB_0c831a: mov r4,0xd0d8
0c831e  mov 0xd08e,r4
0c8322  mov 0xd096,r4
0c8326  mov 0xd082,0xff1c
0c832a  bclr 0xfd4e.0x3
0c832c  movbz r9,0xc284
0c8330  add r9,#0x7f
0c8334  movbz r5,0xe30e
0c8338  sub r9,r5
0c833a  cmp r9,#0x0
0c833c  jmpr cc_SGT,0x0c8344
0c833e  movb 0xe256,0xff1c
0c8342  jmpr cc_UC,0x0c8356
0c8344  LAB_0c8344: cmp r9,#0xff
0c8348  jmpr cc_SLT,0x0c8350
0c834a  movb 0xe256,0xff1e
0c834e  jmpr cc_UC,0x0c8356
0c8350  LAB_0c8350: mov r4,r9
0c8352  movb 0xe256,RL4
0c8356  LAB_0c8356: mov r12,#0x74a6
0c835a  movbz r13,0xe256
0c835e  calls 0x09808a
0c8362  mov r13,r4
0c8364  sub r13,#0x8000
0c8368  mov r12,0xc33a
0c836c  calls 0x0984b2
0c8370  mov 0xc33a,r4
0c8374  mov r9,[r0+]
0c8376  rets
*/
