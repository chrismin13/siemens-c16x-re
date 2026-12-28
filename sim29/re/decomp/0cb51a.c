// FUN_0cb51a @ 0cb51a  (140 bytes)

void FUN_0cb51a(void)

{
  undefined2 uVar1;
  short sVar2;
  short sVar3;
  ushort uVar4;
  byte bVar5;
  
  DAT_00e274 = 0;
  DAT_00d10c = 0;
  DAT_00d124 = 0;
  DAT_00d122 = 0;
  DAT_00d10e = 0;
  DAT_00e272 = 0;
  DAT_00d11c = 0;
  DAT_00d11e = 0;
  DAT_00d126 = 0;
  uVar4 = DAT_00fd52;
  DAT_00fd52 = uVar4 | 0x40;
  uVar4 = DAT_00fd54;
  DAT_00fd54 = uVar4 | 0x40;
  uVar4 = DAT_00fd52;
  DAT_00fd52 = uVar4 & 0xfbff;
  uVar4 = DAT_00fd52;
  DAT_00fd52 = uVar4 & 0xf7ff;
  DAT_00e274 = 1;
  DAT_00e275 = 0;
  uVar4 = DAT_00fd52;
  DAT_00fd52 = uVar4 & 0xff7f;
  bVar5 = 0;
  do {
    sVar2 = (ushort)bVar5 * 2;
    *(undefined2 *)(uint3)(ushort)((short)&DAT_00d138 + sVar2) = 0;
    *(undefined2 *)(uint3)(ushort)((short)&DAT_00d13c + sVar2) = 0;
    uVar1 = *(undefined2 *)(uint3)(ushort)((short)&DAT_00c344 + sVar2);
    sVar3 = (ushort)bVar5 * 4;
    *(undefined2 *)(uint3)(ushort)((short)&DAT_00d128 + sVar3) = 0;
    *(undefined2 *)(uint3)(ushort)((short)&DAT_00d12a + sVar3) = uVar1;
    uVar1 = *(undefined2 *)(uint3)(ushort)((short)&DAT_00c348 + sVar2);
    *(undefined2 *)(uint3)(ushort)((short)&DAT_00d130 + sVar3) = 0;
    *(undefined2 *)(uint3)(ushort)((short)&DAT_00d132 + sVar3) = uVar1;
    bVar5 = bVar5 + 1;
  } while (bVar5 < 2);
  DAT_00e275 = 1;
  return;
}


/* ---- disassembly ----
0cb51a  mov [-r0],r6
0cb51c  movb 0xe274,0xff1c
0cb520  mov 0xd10c,0xff1c
0cb524  mov 0xd124,0xff1c
0cb528  mov 0xd122,0xff1c
0cb52c  mov 0xd10e,0xff1c
0cb530  movb 0xe272,0xff1c
0cb534  mov 0xd11c,0xff1c
0cb538  mov 0xd11e,0xff1c
0cb53c  mov 0xd126,0xff1c
0cb540  bset 0xfd52.0x6
0cb542  bset 0xfd54.0x6
0cb544  bclr 0xfd52.0xa
0cb546  bclr 0xfd52.0xb
0cb548  movb RL4,#0x1
0cb54a  movb 0xe274,RL4
0cb54e  movb 0xe275,0xff1c
0cb552  bclr 0xfd52.0x7
0cb554  movb RL6,#0x0
0cb556  LAB_0cb556: mov r4,#0x0
0cb558  movbz r13,RL6
0cb55a  shl r13,#0x1
0cb55c  mov [r13+#0xd138],r4
0cb560  mov [r13+#0xd13c],r4
0cb564  mov r4,[r13+#0xc344]
0cb568  mov r5,r4
0cb56a  ashr r5,#0xf
0cb56c  mov r5,r4
0cb56e  mov r4,0xff1c
0cb572  movbz r12,RL6
0cb574  shl r12,#0x2
0cb576  mov [r12+#0xd128],r4
0cb57a  mov [r12+#0xd12a],r5
0cb57e  mov r4,[r13+#0xc348]
0cb582  mov r5,r4
0cb584  ashr r5,#0xf
0cb586  mov r5,r4
0cb588  mov r4,0xff1c
0cb58c  mov [r12+#0xd130],r4
0cb590  mov [r12+#0xd132],r5
0cb594  addb RL6,#0x1
0cb596  movbz r4,RL6
0cb598  cmp r4,#0x1
0cb59a  jmpr cc_SLE,0x0cb556
0cb59c  movb RL4,#0x1
0cb59e  movb 0xe275,RL4
0cb5a2  mov r6,[r0+]
0cb5a4  rets
*/
