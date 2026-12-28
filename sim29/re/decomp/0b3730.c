// FUN_0b3730 @ 0b3730  (210 bytes)

void FUN_0b3730(void)

{
  undefined1 uVar1;
  byte bVar2;
  byte bVar3;
  undefined1 uVar4;
  undefined2 uVar5;
  undefined2 uVar6;
  short sVar7;
  
  uVar4 = DAT_00e30e;
  bVar2 = FUN_098cda(uVar4,0x180,9);
  uVar4 = DAT_00e311;
  bVar3 = FUN_098cda(uVar4,0x180,9);
  uVar5 = FUN_098ab8((short)&P7 + (ushort)bVar3,DAT_0022e3);
  uVar6 = FUN_098ab8((short)&P7 + (ushort)bVar2,DAT_0022e2);
  uVar5 = FUN_0984b2(uVar6,uVar5);
  bVar2 = DAT_00e2d4;
  uVar6 = FUN_098ab8((short)&UNK_00ffd8 + (ushort)bVar2,DAT_0022e4);
  uVar5 = FUN_0984b2(uVar5,uVar6);
  uVar4 = DAT_00e39e;
  uVar6 = FUN_098e08(uVar4,DAT_0022e5);
  sVar7 = FUN_09910c(uVar5,uVar6);
  sVar7 = sVar7 + 0x28;
  if (sVar7 < 0x100) {
    if (sVar7 < 0) {
      bVar2 = 0;
    }
    else {
      bVar2 = (byte)sVar7;
    }
  }
  else {
    bVar2 = 0xff;
  }
  if (bVar2 < 0xc9) {
    DAT_00e169 = bVar2;
  }
  else {
    DAT_00e169 = 200;
  }
  uVar1 = DAT_00e3bf;
  uVar4 = DAT_00e169;
  uVar4 = FUN_0978a6(0x6d70,uVar1,uVar4);
  DAT_00e168 = uVar4;
  return;
}


/* ---- disassembly ----
0b3730  mov [-r0],r9
0b3732  mov [-r0],r7
0b3734  mov [-r0],r6
0b3736  movbz r12,0xe30e
0b373a  mov r13,#0x180
0b373e  mov r14,#0x9
0b3740  calls 0x098cda
0b3744  movb RL7,RL4
0b3746  movbz r12,0xe311
0b374a  mov r13,#0x180
0b374e  mov r14,#0x9
0b3750  calls 0x098cda
0b3754  movb RL6,RL4
0b3756  movbz r12,RL6
0b3758  sub r12,#0x30
0b375c  movbz r13,0x22e3
0b3760  calls 0x098ab8
0b3764  mov [-r0],r4
0b3766  movbz r12,RL7
0b3768  sub r12,#0x30
0b376c  movbz r13,0x22e2
0b3770  calls 0x098ab8
0b3774  mov r12,r4
0b3776  mov r13,[r0+]
0b3778  calls 0x0984b2
0b377c  mov r9,r4
0b377e  movbz r12,0xe2d4
0b3782  sub r12,#0x28
0b3786  movbz r13,0x22e4
0b378a  calls 0x098ab8
0b378e  mov r13,r4
0b3790  mov r12,r9
0b3792  calls 0x0984b2
0b3796  mov r9,r4
0b3798  movbz r12,0xe39e
0b379c  movbz r13,0x22e5
0b37a0  calls 0x098e08
0b37a4  mov r13,r4
0b37a6  mov r12,r9
0b37a8  calls 0x09910c
0b37ac  mov r9,r4
0b37ae  mov r1,#0x28
0b37b2  add r1,r9
0b37b4  cmp r1,#0xff
0b37b8  jmpr cc_SLE,0x0b37c2
0b37ba  jmpr cc_UC,0x0b37bc
0b37bc  LAB_0b37bc: mov r4,#0xff
0b37c0  jmpr cc_UC,0x0b37ce
0b37c2  LAB_0b37c2: cmp r1,#0x0
0b37c4  jmpr cc_SGE,0x0b37cc
0b37c6  jmpr cc_UC,0x0b37c8
0b37c8  LAB_0b37c8: mov r4,#0x0
0b37ca  jmpr cc_UC,0x0b37ce
0b37cc  LAB_0b37cc: mov r4,r1
0b37ce  LAB_0b37ce: movb RL7,RL4
0b37d0  movbz r4,RL7
0b37d2  cmp r4,#0xc8
0b37d6  jmpr cc_SLE,0x0b37e2
0b37d8  movb RL4,#0xc8
0b37dc  movb 0xe169,RL4
0b37e0  jmpr cc_UC,0x0b37e6
0b37e2  LAB_0b37e2: movb 0xe169,RL7
0b37e6  LAB_0b37e6: mov r12,#0x6d70
0b37ea  movbz r13,0xe3bf
0b37ee  movbz r14,0xe169
0b37f2  calls 0x0978a6
0b37f6  movb 0xe168,RL4
0b37fa  mov r6,[r0+]
0b37fc  mov r7,[r0+]
0b37fe  mov r9,[r0+]
0b3800  rets
*/
