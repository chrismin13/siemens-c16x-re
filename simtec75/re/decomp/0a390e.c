// lib_map2d_u8_x16y8 @ 0a390e  (294 bytes)

/* 2D map: byte data, word x axis (R13), byte y axis (RL14); bilinear */

ushort lib_map2d_u8_x16y8(ushort param_1,ushort param_2,byte param_3)

{
  short *psVar1;
  ushort uVar2;
  byte bVar3;
  ushort *puVar4;
  short sVar5;
  byte *pbVar6;
  byte *pbVar7;
  uint uVar8;
  int iVar9;
  ushort *puVar10;
  ushort *puVar11;
  byte *pbVar12;
  byte *pbVar13;
  ushort *puVar14;
  ushort uVar15;
  ushort uVar16;
  ushort uVar17;
  ushort uVar18;
  ushort uVar19;
  
  psVar1 = *(short **)((uint3)(param_1 + 4 & 0x3fff) + 0x70000);
  uVar15 = *(ushort *)((uint3)(param_1 + 8 & 0x3fff) + 0x70000);
  uVar2 = *(ushort *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000);
  puVar14 = (ushort *)(psVar1 + 1);
  puVar4 = (ushort *)((short)psVar1 + *psVar1 + *psVar1);
  puVar11 = puVar4;
  if ((param_2 < *puVar4) && (puVar11 = puVar14, param_2 != *puVar14 && *puVar14 <= param_2)) {
    do {
      puVar10 = puVar4;
      puVar11 = puVar10 + -1;
      puVar4 = puVar11;
    } while (param_2 < *puVar11);
    if (param_2 == *puVar11) goto LAB_0a3958;
    uVar19 = (ushort)(((uint)(param_2 - *puVar11) << 0x10) /
                     (uint)(*(short *)((uint3)((ushort)puVar10 & 0x3fff) + 0x70000) - *puVar11));
  }
  else {
LAB_0a3958:
    uVar19 = 0;
  }
  uVar18 = (ushort)*(byte *)((uint3)(uVar15 & 0x3fff) + 0x70000);
  sVar5 = *(short *)((uint3)(param_1 & 0x3fff) + 0x70000) +
          ((ushort)((short)puVar11 - (short)puVar14) >> 1) * uVar18;
  pbVar6 = (byte *)(uVar18 + uVar15);
  pbVar7 = (byte *)(uVar15 + 1);
  pbVar13 = pbVar6;
  if ((param_3 < *pbVar6) && (pbVar13 = pbVar7, param_3 != *pbVar7 && *pbVar7 <= param_3)) {
    do {
      pbVar12 = pbVar6;
      pbVar6 = pbVar12 + -1;
    } while (param_3 < *pbVar6);
    pbVar13 = pbVar6;
    if (param_3 != *pbVar6) {
      uVar8 = ((uint)(byte)(param_3 - *pbVar6) << 0x10) /
              (uint)(byte)(*(char *)((uint3)((ushort)pbVar12 & 0x3fff) + 0x70000) - *pbVar6);
      pbVar6 = pbVar6 + (sVar5 - (short)pbVar7);
      bVar3 = *(byte *)(ZEXT23(pbVar6) + (uint3)uVar2 * 0x4000);
      uVar16 = (ushort)*(byte *)(ZEXT23(pbVar6 + 1) + (uint3)uVar2 * 0x4000);
      uVar15 = (ushort)bVar3;
      uVar17 = uVar16 - uVar15;
      if (uVar16 < uVar15) {
        uVar17 = -uVar17;
        iVar9 = (uint)uVar17 * (uVar8 & 0xffff);
        uVar16 = (ushort)iVar9;
        uVar15 = (uVar15 - (short)((uint)iVar9 >> 0x10)) - (ushort)CARRY2(uVar16,uVar16);
      }
      else {
        iVar9 = (uint)uVar17 * (uVar8 & 0xffff);
        uVar15 = (ushort)(iVar9 + (uint)CONCAT12(bVar3,(short)iVar9) >> 0x10);
      }
      if (uVar19 == 0) {
        DPP0 = 0x1c;
        return uVar15;
      }
      uVar17 = CONCAT11((char)(uVar17 >> 8),
                        *(undefined1 *)(ZEXT23(pbVar6 + uVar18) + (uint3)uVar2 * 0x4000));
      uVar18 = (ushort)*(byte *)(ZEXT23(pbVar6 + uVar18 + 1) + (uint3)uVar2 * 0x4000);
      uVar2 = uVar18 - uVar17;
      if (uVar18 < uVar17) {
        iVar9 = (uint)-uVar2 * (uVar8 & 0xffff);
        uVar2 = (ushort)iVar9;
        uVar18 = (uVar17 - (short)((uint)iVar9 >> 0x10)) - (ushort)CARRY2(uVar2,uVar2);
      }
      else {
        iVar9 = (uint)uVar2 * (uVar8 & 0xffff);
        uVar18 = (ushort)((uint)(iVar9 + CONCAT22(uVar17,(short)iVar9)) >> 0x10);
      }
      goto LAB_0a3a10;
    }
  }
  DPP0 = 0x1c;
  pbVar13 = pbVar13 + (sVar5 - (short)pbVar7);
  if (uVar19 == 0) {
    return (ushort)*(byte *)(ZEXT23(pbVar13) + (uint3)uVar2 * 0x4000);
  }
  uVar18 = (ushort)*(byte *)(ZEXT23(pbVar13 + uVar18) + (uint3)uVar2 * 0x4000);
  uVar15 = (ushort)*(byte *)(ZEXT23(pbVar13) + (uint3)uVar2 * 0x4000);
LAB_0a3a10:
  DPP0 = 0x1c;
  if (uVar15 <= uVar18) {
    iVar9 = (uint)(uVar18 - uVar15) * (uint)uVar19;
    DPP0 = 0x1c;
    return (ushort)((uint)(iVar9 + CONCAT22(uVar15,(short)iVar9)) >> 0x10);
  }
  iVar9 = (uint)-(uVar18 - uVar15) * (uint)uVar19;
  uVar2 = (ushort)iVar9;
  return (uVar15 - (short)((uint)iVar9 >> 0x10)) - (ushort)CARRY2(uVar2,uVar2);
}


/* ---- disassembly ----
0a390e  mov r10,[r12]
0a3910  mov r2,[r12+#0x4]
0a3914  mov r3,[r12+#0x8]
0a3918  mov r5,[r12+#0x6]
0a391c  mov r11,[r12+#0xa]
0a3920  mov r12,[r12+#0x2]
0a3924  mov 0xfe00,r5
0a3928  mov r1,r2
0a392a  add r1,[r2]
0a392c  add r1,[r2+]
0a392e  cmp r13,[r1]
0a3930  jmpr cc_NC,0x0a3958
0a3932  cmp r13,[r2]
0a3934  jmpr cc_ULE,0x0a3956
0a3936  LAB_0a3936: sub r1,#0x2
0a3938  cmp r13,[r1]
0a393a  jmpr cc_C,0x0a3936
0a393c  jmpr cc_EQ,0x0a3958
0a393e  sub r13,[r1]
0a3940  mov 0xfe0c,r13
0a3944  mov 0xfe0e,#0x0
0a3948  mov r4,[r1+#0x2]
0a394c  sub r4,[r1]
0a394e  divlu r4
0a3950  mov r13,0xfe0e
0a3954  jmpr cc_UC,0x0a395a
0a3956  LAB_0a3956: mov r1,r2
0a3958  LAB_0a3958: xor r13,r13
0a395a  LAB_0a395a: mov 0xfe00,r11
0a395e  sub r1,r2
0a3960  shr r1,#0x1
0a3962  movb RL5,[r3]
0a3964  movbz r15,RL5
0a3966  mulu r1,r15
0a3968  add r10,0xfe0e
0a396c  mov r5,r14
0a396e  movbz r5,RL5
0a3970  mov r1,r15
0a3972  add r1,r3
0a3974  add r3,#0x1
0a3976  cmpb RL5,[r1]
0a3978  jmpr cc_NC,0x0a39fa
0a397a  cmpb RL5,[r3]
0a397c  jmpr cc_ULE,0x0a39f8
0a397e  LAB_0a397e: sub r1,#0x1
0a3980  cmpb RL5,[r1]
0a3982  jmpr cc_C,0x0a397e
0a3984  jmpr cc_EQ,0x0a39fa
0a3986  subb RL5,[r1]
0a3988  movbz 0xfe0c,RL5
0a398c  mov 0xfe0e,#0x0
0a3990  movb RL5,[r1+#0x1]
0a3994  subb RL5,[r1]
0a3996  movbz r5,RL5
0a3998  divlu r5
0a399a  mov r14,0xfe0e
0a399e  mov 0xfe00,#0x1c
0a39a2  sub r1,r3
0a39a4  add r1,r10
0a39a6  extp r12, #0x3
0a39a8  movb RL4,[r1]
0a39aa  movb RL5,[r1+#0x1]
0a39ae  movbz r4,RL4
0a39b0  sub r5,r4
0a39b2  jmpr cc_NC,0x0a39c2
0a39b4  neg r5
0a39b6  mulu r5,r14
0a39b8  add 0xfe0e,0xfe0e
0a39bc  subc r4,0xfe0c
0a39c0  jmpr cc_UC,0x0a39cc
0a39c2  LAB_0a39c2: mulu r5,r14
0a39c4  add 0xfe0e,0xfe0e
0a39c8  addc r4,0xfe0c
0a39cc  LAB_0a39cc: or r13,r13
0a39ce  jmpr cc_EQ,0x0a3a2c
0a39d0  add r1,r15
0a39d2  extp r12, #0x2
0a39d4  movb RL5,[r1+]
0a39d6  movb RL2,[r1]
0a39d8  movbz r2,RL2
0a39da  sub r2,r5
0a39dc  jmpr cc_NC,0x0a39ec
0a39de  neg r2
0a39e0  mulu r2,r14
0a39e2  add 0xfe0e,0xfe0e
0a39e6  subc r5,0xfe0c
0a39ea  jmpr cc_UC,0x0a3a10
0a39ec  LAB_0a39ec: mulu r2,r14
0a39ee  add 0xfe0e,0xfe0e
0a39f2  addc r5,0xfe0c
0a39f6  jmpr cc_UC,0x0a3a10
0a39f8  LAB_0a39f8: mov r1,r3
0a39fa  LAB_0a39fa: mov 0xfe00,#0x1c
0a39fe  sub r1,r3
0a3a00  add r1,r10
0a3a02  or r13,r13
0a3a04  jmpr cc_EQ,0x0a3a2e
0a3a06  add r15,r1
0a3a08  extp r12, #0x2
0a3a0a  movb RL4,[r1]
0a3a0c  movb RL5,[r15]
0a3a0e  movbz r4,RL4
0a3a10  LAB_0a3a10: sub r5,r4
0a3a12  jmpr cc_NC,0x0a3a22
0a3a14  neg r5
0a3a16  mulu r5,r13
0a3a18  add 0xfe0e,0xfe0e
0a3a1c  subc r4,0xfe0c
0a3a20  rets
0a3a22  LAB_0a3a22: mulu r5,r13
0a3a24  add 0xfe0e,0xfe0e
0a3a28  addc r4,0xfe0c
0a3a2c  LAB_0a3a2c: rets
0a3a2e  LAB_0a3a2e: extp r12, #0x1
0a3a30  movb RL4,[r1]
0a3a32  rets
*/
