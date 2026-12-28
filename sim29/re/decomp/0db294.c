// FUN_0db294 @ 0db294  (66 bytes)

void FUN_0db294(void)

{
  short *psVar1;
  byte bVar2;
  short sVar3;
  ushort uVar4;
  
  DAT_00e392 = DAT_000065;
  if ((DAT_000065 == '*') && (DAT_00223c == '\0')) {
    uVar4 = DAT_00fd88;
    DAT_00fd88 = uVar4 | 4;
    uVar4 = 0x50;
    sVar3 = 0;
    bVar2 = 0;
    do {
      psVar1 = (short *)(uint3)uVar4;
      uVar4 = uVar4 + 2;
      sVar3 = sVar3 + *psVar1;
      bVar2 = bVar2 + 2;
    } while (bVar2 < 0x80);
    if (sVar3 == 0) {
      uVar4 = DAT_00fd88;
      DAT_00fd88 = uVar4 | 8;
    }
    else {
      uVar4 = DAT_00fd88;
      DAT_00fd88 = uVar4 & 0xfff7;
    }
  }
  else {
    uVar4 = DAT_00fd88;
    DAT_00fd88 = uVar4 & 0xfffb;
    uVar4 = DAT_00fd88;
    DAT_00fd88 = uVar4 & 0xfff7;
  }
  return;
}


/* ---- disassembly ----
0db294  mov [-r0],r6
0db296  movb RL4,0x65
0db29a  movb 0xe392,RL4
0db29e  cmpb RL4,#0x2a
0db2a2  jmpr cc_NE,0x0db2ce
0db2a4  movb RL5,0x223c
0db2a8  cmpb RL5,#0x0
0db2aa  jmpr cc_NE,0x0db2ce
0db2ac  bset 0xfd88.0x2
0db2ae  mov r13,#0x50
0db2b2  mov r12,#0x0
0db2b4  movb RL6,#0x0
0db2b6  LAB_0db2b6: mov r4,[r13+]
0db2b8  add r12,r4
0db2ba  addb RL6,#0x2
0db2bc  cmpb RL6,#0x80
0db2c0  jmpr cc_C,0x0db2b6
0db2c2  cmp r12,#0x0
0db2c4  jmpr cc_EQ,0x0db2ca
0db2c6  bclr 0xfd88.0x3
0db2c8  jmpr cc_UC,0x0db2d2
0db2ca  LAB_0db2ca: bset 0xfd88.0x3
0db2cc  jmpr cc_UC,0x0db2d2
0db2ce  LAB_0db2ce: bclr 0xfd88.0x2
0db2d0  bclr 0xfd88.0x3
0db2d2  LAB_0db2d2: mov r6,[r0+]
0db2d4  rets
*/
