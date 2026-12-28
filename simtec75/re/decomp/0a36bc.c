// lib_map2d_u8_x8y8 @ 0a36bc  (296 bytes)

/* 2D map via descriptor R12 {data,x,y}: byte data, byte x axis (R13), byte y axis (R14); rows=x;
   bilinear rounded */

ushort lib_map2d_u8_x8y8(ushort param_1,byte param_2,byte param_3)

{
  byte bVar1;
  byte *pbVar2;
  byte *pbVar3;
  short sVar4;
  ushort uVar5;
  uint uVar6;
  int iVar7;
  byte *pbVar8;
  byte *pbVar9;
  ushort uVar10;
  ushort uVar11;
  ushort uVar12;
  ushort uVar13;
  ushort uVar14;
  
  uVar14 = *(ushort *)((uint3)(param_1 + 4 & 0x3fff) + 0x70000);
  uVar12 = *(ushort *)((uint3)(param_1 + 8 & 0x3fff) + 0x70000);
  uVar13 = *(ushort *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000);
  pbVar2 = (byte *)(*(byte *)((uint3)(uVar14 & 0x3fff) + 0x70000) + uVar14);
  pbVar3 = (byte *)(uVar14 + 1);
  pbVar9 = pbVar2;
  if ((param_2 < *pbVar2) && (pbVar9 = pbVar3, param_2 != *pbVar3 && *pbVar3 <= param_2)) {
    do {
      pbVar8 = pbVar2;
      pbVar9 = pbVar8 + -1;
      pbVar2 = pbVar9;
    } while (param_2 < *pbVar9);
    if (param_2 == *pbVar9) goto LAB_0a370e;
    uVar14 = (ushort)(((uint)(byte)(param_2 - *pbVar9) << 0x10) /
                     (uint)(byte)(*(char *)((uint3)((ushort)pbVar8 & 0x3fff) + 0x70000) - *pbVar9));
  }
  else {
LAB_0a370e:
    uVar14 = 0;
  }
  uVar5 = (ushort)*(byte *)((uint3)(uVar12 & 0x3fff) + 0x70000);
  sVar4 = *(short *)((uint3)(param_1 & 0x3fff) + 0x70000) + ((short)pbVar9 - (short)pbVar3) * uVar5;
  pbVar3 = (byte *)(uVar5 + uVar12);
  pbVar2 = (byte *)(uVar12 + 1);
  pbVar9 = pbVar3;
  if ((param_3 < *pbVar3) && (pbVar9 = pbVar2, param_3 != *pbVar2 && *pbVar2 <= param_3)) {
    do {
      pbVar8 = pbVar3;
      pbVar3 = pbVar8 + -1;
    } while (param_3 < *pbVar3);
    pbVar9 = pbVar3;
    if (param_3 == *pbVar3) goto LAB_0a37ac;
    uVar6 = ((uint)(byte)(param_3 - *pbVar3) << 0x10) /
            (uint)(byte)(*(char *)((uint3)((ushort)pbVar8 & 0x3fff) + 0x70000) - *pbVar3);
    pbVar3 = pbVar3 + (sVar4 - (short)pbVar2);
    bVar1 = *(byte *)(ZEXT23(pbVar3) + (uint3)uVar13 * 0x4000);
    uVar10 = (ushort)bVar1;
    uVar11 = (ushort)*(byte *)(ZEXT23(pbVar3 + 1) + (uint3)uVar13 * 0x4000);
    uVar12 = uVar11 - uVar10;
    if (uVar11 < uVar10) {
      uVar12 = -uVar12;
      iVar7 = (uint)uVar12 * (uVar6 & 0xffff);
      uVar11 = (ushort)iVar7;
      uVar10 = (uVar10 - (short)((uint)iVar7 >> 0x10)) - (ushort)CARRY2(uVar11,uVar11);
    }
    else {
      iVar7 = (uint)uVar12 * (uVar6 & 0xffff);
      uVar10 = (ushort)(iVar7 + (uint)CONCAT12(bVar1,(short)iVar7) >> 0x10);
    }
    if (uVar14 == 0) goto LAB_0a37d2;
    uVar11 = CONCAT11((char)(uVar12 >> 8),
                      *(undefined1 *)(ZEXT23(pbVar3 + uVar5) + (uint3)uVar13 * 0x4000));
    uVar13 = (ushort)*(byte *)(ZEXT23(pbVar3 + uVar5 + 1) + (uint3)uVar13 * 0x4000);
    uVar12 = uVar13 - uVar11;
    if (uVar13 < uVar11) {
      iVar7 = (uint)-uVar12 * (uVar6 & 0xffff);
      uVar12 = (ushort)iVar7;
      uVar13 = (uVar11 - (short)((uint)iVar7 >> 0x10)) - (ushort)CARRY2(uVar12,uVar12);
    }
    else {
      iVar7 = (uint)uVar12 * (uVar6 & 0xffff);
      uVar13 = (ushort)((uint)(iVar7 + CONCAT22(uVar11,(short)iVar7)) >> 0x10);
    }
  }
  else {
LAB_0a37ac:
    DPP0 = 0x1c;
    pbVar9 = pbVar9 + (sVar4 - (short)pbVar2);
    if (uVar14 == 0) {
      return (ushort)*(byte *)(ZEXT23(pbVar9) + (uint3)uVar13 * 0x4000);
    }
    uVar10 = (ushort)*(byte *)(ZEXT23(pbVar9) + (uint3)uVar13 * 0x4000);
    uVar13 = (ushort)*(byte *)(ZEXT23(pbVar9 + uVar5) + (uint3)uVar13 * 0x4000);
  }
  DPP0 = 0x1c;
  uVar12 = uVar13 - uVar10;
  if (uVar13 < uVar10) {
    uVar13 = (ushort)((uint)-uVar12 * (uint)uVar14);
    return (uVar10 - (short)((uint)-uVar12 * (uint)uVar14 >> 0x10)) - (ushort)CARRY2(uVar13,uVar13);
  }
LAB_0a37d2:
  DPP0 = 0x1c;
  return (ushort)((uint)uVar12 * (uint)uVar14 +
                  CONCAT22(uVar10,(short)((uint)uVar12 * (uint)uVar14)) >> 0x10);
}


/* ---- disassembly ----
0a36bc  mov r10,[r12]
0a36be  mov r2,[r12+#0x4]
0a36c2  mov r3,[r12+#0x8]
0a36c6  mov r5,[r12+#0x6]
0a36ca  mov r11,[r12+#0xa]
0a36ce  mov r12,[r12+#0x2]
0a36d2  mov 0xfe00,r5
0a36d6  mov r4,r13
0a36d8  movbz r4,RL4
0a36da  movb RL1,[r2]
0a36dc  movbz r1,RL1
0a36de  add r1,r2
0a36e0  add r2,#0x1
0a36e2  cmpb RL4,[r1]
0a36e4  jmpr cc_NC,0x0a370e
0a36e6  cmpb RL4,[r2]
0a36e8  jmpr cc_ULE,0x0a370c
0a36ea  LAB_0a36ea: sub r1,#0x1
0a36ec  cmpb RL4,[r1]
0a36ee  jmpr cc_C,0x0a36ea
0a36f0  jmpr cc_EQ,0x0a370e
0a36f2  subb RL4,[r1]
0a36f4  movbz 0xfe0c,RL4
0a36f8  mov 0xfe0e,#0x0
0a36fc  movb RL4,[r1+#0x1]
0a3700  subb RL4,[r1]
0a3702  movbz r4,RL4
0a3704  divlu r4
0a3706  mov r13,0xfe0e
0a370a  jmpr cc_UC,0x0a3710
0a370c  LAB_0a370c: mov r1,r2
0a370e  LAB_0a370e: xor r13,r13
0a3710  LAB_0a3710: mov 0xfe00,r11
0a3714  sub r1,r2
0a3716  movb RL5,[r3]
0a3718  movbz r15,RL5
0a371a  mulu r1,r15
0a371c  add r10,0xfe0e
0a3720  mov r5,r14
0a3722  movbz r5,RL5
0a3724  mov r1,r15
0a3726  add r1,r3
0a3728  add r3,#0x1
0a372a  cmpb RL5,[r1]
0a372c  jmpr cc_NC,0x0a37ac
0a372e  cmpb RL5,[r3]
0a3730  jmpr cc_ULE,0x0a37aa
0a3732  LAB_0a3732: sub r1,#0x1
0a3734  cmpb RL5,[r1]
0a3736  jmpr cc_C,0x0a3732
0a3738  jmpr cc_EQ,0x0a37ac
0a373a  subb RL5,[r1]
0a373c  movbz 0xfe0c,RL5
0a3740  mov 0xfe0e,#0x0
0a3744  movb RL5,[r1+#0x1]
0a3748  subb RL5,[r1]
0a374a  movbz r5,RL5
0a374c  divlu r5
0a374e  mov r14,0xfe0e
0a3752  mov 0xfe00,#0x1c
0a3756  sub r1,r3
0a3758  add r1,r10
0a375a  extp r12, #0x3
0a375c  movb RL4,[r1]
0a375e  movb RL5,[r1+#0x1]
0a3762  sub r5,r4
0a3764  jmpr cc_NC,0x0a3774
0a3766  neg r5
0a3768  mulu r5,r14
0a376a  add 0xfe0e,0xfe0e
0a376e  subc r4,0xfe0c
0a3772  jmpr cc_UC,0x0a377e
0a3774  LAB_0a3774: mulu r5,r14
0a3776  add 0xfe0e,0xfe0e
0a377a  addc r4,0xfe0c
0a377e  LAB_0a377e: or r13,r13
0a3780  jmpr cc_EQ,0x0a37d2
0a3782  add r1,r15
0a3784  extp r12, #0x2
0a3786  movb RL5,[r1+]
0a3788  movb RL2,[r1]
0a378a  movbz r2,RL2
0a378c  sub r2,r5
0a378e  jmpr cc_NC,0x0a379e
0a3790  neg r2
0a3792  mulu r2,r14
0a3794  add 0xfe0e,0xfe0e
0a3798  subc r5,0xfe0c
0a379c  jmpr cc_UC,0x0a37c0
0a379e  LAB_0a379e: mulu r2,r14
0a37a0  add 0xfe0e,0xfe0e
0a37a4  addc r5,0xfe0c
0a37a8  jmpr cc_UC,0x0a37c0
0a37aa  LAB_0a37aa: mov r1,r3
0a37ac  LAB_0a37ac: mov 0xfe00,#0x1c
0a37b0  sub r1,r3
0a37b2  add r1,r10
0a37b4  or r13,r13
0a37b6  jmpr cc_EQ,0x0a37de
0a37b8  add r15,r1
0a37ba  extp r12, #0x2
0a37bc  movb RL4,[r1]
0a37be  movb RL5,[r15]
0a37c0  LAB_0a37c0: sub r5,r4
0a37c2  jmpr cc_NC,0x0a37d2
0a37c4  neg r5
0a37c6  mulu r5,r13
0a37c8  add 0xfe0e,0xfe0e
0a37cc  subc r4,0xfe0c
0a37d0  rets
0a37d2  LAB_0a37d2: mulu r5,r13
0a37d4  add 0xfe0e,0xfe0e
0a37d8  addc r4,0xfe0c
0a37dc  rets
0a37de  LAB_0a37de: extp r12, #0x1
0a37e0  movb RL4,[r1]
0a37e2  rets
*/
