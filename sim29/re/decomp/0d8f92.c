// FUN_0d8f92 @ 0d8f92  (96 bytes)

void FUN_0d8f92(void)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  ushort uVar5;
  ushort uVar6;
  ushort uVar7;
  short sVar8;
  
  uVar5 = DAT_00d364;
  uVar6 = DAT_00e4d6;
  uVar7 = DAT_00e4d8;
  uVar1 = uVar5 + uVar6 + uVar7;
  uVar3 = DAT_00c8ba;
  uVar2 = uVar1 + uVar3;
  uVar4 = DAT_00d336;
  sVar8 = FUN_098f22(uVar2 + uVar4,
                     ((short)uVar5 >> 0xf) + ((short)uVar6 >> 0xf) + (ushort)CARRY2(uVar5,uVar6) +
                     ((short)uVar7 >> 0xf) + (ushort)CARRY2(uVar5 + uVar6,uVar7) +
                     ((short)uVar3 >> 0xf) + (ushort)CARRY2(uVar1,uVar3) + ((short)uVar4 >> 0xf) +
                     (ushort)CARRY2(uVar2,uVar4));
  if (-1 < sVar8) {
    sVar8 = 0;
  }
  DAT_00d390 = sVar8;
  return;
}


/* ---- disassembly ----
0d8f92  mov [-r0],r9
0d8f94  mov [-r0],r8
0d8f96  mov [-r0],r7
0d8f98  mov r7,0xd364
0d8f9c  mov r8,r7
0d8f9e  ashr r8,#0xf
0d8fa0  mov r4,0xe4d6
0d8fa4  mov r5,r4
0d8fa6  ashr r5,#0xf
0d8fa8  add r7,r4
0d8faa  addc r8,r5
0d8fac  mov r4,0xe4d8
0d8fb0  mov r5,r4
0d8fb2  ashr r5,#0xf
0d8fb4  add r7,r4
0d8fb6  addc r8,r5
0d8fb8  mov r4,0xc8ba
0d8fbc  mov r5,r4
0d8fbe  ashr r5,#0xf
0d8fc0  add r7,r4
0d8fc2  addc r8,r5
0d8fc4  mov r4,0xd336
0d8fc8  mov r5,r4
0d8fca  ashr r5,#0xf
0d8fcc  add r7,r4
0d8fce  addc r8,r5
0d8fd0  mov r12,r7
0d8fd2  mov r13,r8
0d8fd4  calls 0x098f22
0d8fd8  mov r9,r4
0d8fda  cmp r9,#0x0
0d8fdc  jmpr cc_SGE,0x0d8fe4
0d8fde  jmpr cc_UC,0x0d8fe0
0d8fe0  LAB_0d8fe0: mov r4,r9
0d8fe2  jmpr cc_UC,0x0d8fe6
0d8fe4  LAB_0d8fe4: mov r4,#0x0
0d8fe6  LAB_0d8fe6: mov 0xd390,r4
0d8fea  mov r7,[r0+]
0d8fec  mov r8,[r0+]
0d8fee  mov r9,[r0+]
0d8ff0  rets
*/
