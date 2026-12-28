// FUN_0960ce @ 0960ce  (204 bytes)

void FUN_0960ce(void)

{
  char cVar1;
  byte bVar2;
  char cVar3;
  ushort uVar4;
  byte bVar5;
  byte bVar6;
  byte bVar7;
  
  cVar1 = DAT_00e3c4;
  DAT_00e3c4 = cVar1 + '\a';
  bVar5 = DAT_00e305;
  bVar7 = DAT_00e305;
  bVar2 = DAT_00e307;
  if (bVar7 != (byte)~bVar2) {
    uVar4 = DAT_00fd9a;
    DAT_00fd9a = uVar4 | 0x80;
    uVar4 = DAT_00fdf0;
    DAT_00fdf0 = uVar4 & 0xbfff;
  }
  cVar1 = DAT_00e306;
  bVar7 = DAT_00e306;
  bVar2 = DAT_00e308;
  if (bVar7 != (byte)~bVar2) {
    uVar4 = DAT_00fd9a;
    DAT_00fd9a = uVar4 | 0x80;
    uVar4 = DAT_00fdf0;
    DAT_00fdf0 = uVar4 & 0xbfff;
  }
  uVar4 = DAT_00fd58;
  if ((uVar4 & 0x8000) == 0) {
    bVar5 = DAT_00e30e;
    bVar7 = 0;
  }
  else {
    bVar7 = DAT_00e30e;
    bVar2 = DAT_00e7c4;
    bVar6 = bVar7;
    if ((DAT_003f4d < bVar2) && (bVar6 = bVar2, DAT_003f4e <= bVar7)) {
      bVar6 = bVar7;
    }
    if (cVar1 == '\0') {
      bVar5 = FUN_098a88(bVar6,bVar5,DAT_003f4c);
      bVar7 = DAT_003f49;
    }
    else {
      bVar7 = cVar1 - 1;
    }
  }
  DAT_00e306 = bVar7;
  DAT_00e308 = ~bVar7;
  bVar2 = DAT_00e306;
  if (bVar7 != bVar2) {
    uVar4 = DAT_00fd9a;
    DAT_00fd9a = uVar4 | 0x80;
    uVar4 = DAT_00fdf0;
    DAT_00fdf0 = uVar4 & 0xbfff;
  }
  DAT_00e305 = bVar5;
  DAT_00e307 = ~bVar5;
  bVar7 = DAT_00e305;
  if (bVar5 != bVar7) {
    uVar4 = DAT_00fd9a;
    DAT_00fd9a = uVar4 | 0x80;
    uVar4 = DAT_00fdf0;
    DAT_00fdf0 = uVar4 & 0xbfff;
  }
  cVar1 = DAT_00e3c4;
  cVar3 = DAT_00e3c4;
  DAT_00e3c4 = cVar3 + cVar1;
  return;
}


/* ---- disassembly ----
0960ce  mov [-r0],r9
0960d0  mov [-r0],r8
0960d2  mov [-r0],r7
0960d4  mov [-r0],r6
0960d6  movb RL4,#0x7
0960d8  addb 0xe3c4,RL4
0960dc  movb RL4,0xe305
0960e0  mov r9,r4
0960e2  movb RL4,0xe305
0960e6  movb RL5,0xe307
0960ea  cplb RL5
0960ec  cmpb RL4,RL5
0960ee  jmpr cc_EQ,0x0960f4
0960f0  bset 0xfd9a.0x7
0960f2  bclr 0xfdf0.0xe
0960f4  LAB_0960f4: movb RL4,0xe306
0960f8  mov r8,r4
0960fa  movb RL4,0xe306
0960fe  movb RL5,0xe308
096102  cplb RL5
096104  cmpb RL4,RL5
096106  jmpr cc_EQ,0x09610c
096108  bset 0xfd9a.0x7
09610a  bclr 0xfdf0.0xe
09610c  LAB_09610c: jnb 0xfd58.0xf,0x09614c
096110  movb RL7,0xe30e
096114  movb RL6,0xe7c4
096118  cmpb RL6,0x3f4d
09611c  jmpr cc_ULE,0x096126
09611e  cmpb RL7,0x3f4e
096122  jmpr cc_NC,0x096126
096124  movb RL7,RL6
096126  LAB_096126: mov r4,r8
096128  cmpb RL4,#0x0
09612a  jmpr cc_NE,0x096144
09612c  movbz r12,RL7
09612e  mov r4,r9
096130  movbz r13,RL4
096132  movbz r14,0x3f4c
096136  calls 0x098a88
09613a  mov r9,r4
09613c  movb RL4,0x3f49
096140  mov r8,r4
096142  jmpr cc_UC,0x096154
096144  LAB_096144: mov r4,r8
096146  subb RL4,#0x1
096148  mov r8,r4
09614a  jmpr cc_UC,0x096154
09614c  LAB_09614c: movb RL4,0xe30e
096150  mov r9,r4
096152  mov r8,#0x0
096154  LAB_096154: mov r4,r8
096156  movb 0xe306,RL4
09615a  mov r4,r8
09615c  cplb RL4
09615e  movb 0xe308,RL4
096162  mov r5,r8
096164  cmpb RL5,0xe306
096168  jmpr cc_EQ,0x09616e
09616a  bset 0xfd9a.0x7
09616c  bclr 0xfdf0.0xe
09616e  LAB_09616e: mov r4,r9
096170  movb 0xe305,RL4
096174  mov r4,r9
096176  cplb RL4
096178  movb 0xe307,RL4
09617c  mov r5,r9
09617e  cmpb RL5,0xe305
096182  jmpr cc_EQ,0x096188
096184  bset 0xfd9a.0x7
096186  bclr 0xfdf0.0xe
096188  LAB_096188: movb RL4,0xe3c4
09618c  addb 0xe3c4,RL4
096190  mov r6,[r0+]
096192  mov r7,[r0+]
096194  mov r8,[r0+]
096196  mov r9,[r0+]
096198  rets
*/
