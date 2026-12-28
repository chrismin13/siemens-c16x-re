// lib_map2d_u16_x16y8 @ 0a3da2  (290 bytes)

/* 2D map: word data, word x axis (R13), byte y axis (RL14); bilinear (pedal maps) */

ushort lib_map2d_u16_x16y8(ushort param_1,ushort param_2,byte param_3)

{
  short *psVar1;
  ushort uVar2;
  byte bVar3;
  ushort *puVar4;
  short sVar5;
  byte *pbVar6;
  byte *pbVar7;
  ushort uVar8;
  ushort uVar9;
  uint uVar10;
  int iVar11;
  short sVar12;
  ushort *puVar13;
  ushort *puVar14;
  byte *pbVar15;
  byte *pbVar16;
  ushort *puVar17;
  ushort uVar18;
  ushort uVar19;
  ushort uVar20;
  
  psVar1 = *(short **)((uint3)(param_1 + 4 & 0x3fff) + 0x70000);
  uVar19 = *(ushort *)((uint3)(param_1 + 8 & 0x3fff) + 0x70000);
  uVar2 = *(ushort *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000);
  puVar17 = (ushort *)(psVar1 + 1);
  puVar4 = (ushort *)((short)psVar1 + *psVar1 + *psVar1);
  puVar14 = puVar4;
  if ((param_2 < *puVar4) && (puVar14 = puVar17, param_2 != *puVar17 && *puVar17 <= param_2)) {
    do {
      puVar13 = puVar4;
      puVar14 = puVar13 + -1;
      puVar4 = puVar14;
    } while (param_2 < *puVar14);
    if (param_2 == *puVar14) goto LAB_0a3dec;
    uVar20 = (ushort)(((uint)(param_2 - *puVar14) << 0x10) /
                     (uint)(*(short *)((uint3)((ushort)puVar13 & 0x3fff) + 0x70000) - *puVar14));
  }
  else {
LAB_0a3dec:
    uVar20 = 0;
  }
  bVar3 = *(byte *)((uint3)(uVar19 & 0x3fff) + 0x70000);
  sVar5 = *(short *)((uint3)(param_1 & 0x3fff) + 0x70000) +
          ((short)puVar14 - (short)puVar17) * (ushort)bVar3;
  sVar12 = (ushort)bVar3 * 2;
  pbVar6 = (byte *)(bVar3 + uVar19);
  pbVar7 = (byte *)(uVar19 + 1);
  pbVar16 = pbVar6;
  if ((param_3 < *pbVar6) && (pbVar16 = pbVar7, param_3 != *pbVar7 && *pbVar7 <= param_3)) {
    do {
      pbVar15 = pbVar6;
      pbVar6 = pbVar15 + -1;
    } while (param_3 < *pbVar6);
    pbVar16 = pbVar6;
    if (param_3 != *pbVar6) {
      uVar10 = ((uint)(byte)(param_3 - *pbVar6) << 0x10) /
               (uint)(byte)(*(char *)((uint3)((ushort)pbVar15 & 0x3fff) + 0x70000) - *pbVar6);
      uVar8 = ((short)pbVar6 - (short)pbVar7) * 2 + sVar5;
      uVar19 = *(ushort *)((uint3)uVar8 + (uint3)uVar2 * 0x4000);
      uVar18 = *(ushort *)((uint3)(uVar8 + 2) + (uint3)uVar2 * 0x4000);
      uVar9 = uVar18 - uVar19;
      if (uVar18 < uVar19) {
        iVar11 = (uint)-uVar9 * (uVar10 & 0xffff);
        uVar18 = (ushort)iVar11;
        uVar18 = (uVar19 - (short)((uint)iVar11 >> 0x10)) - (ushort)CARRY2(uVar18,uVar18);
      }
      else {
        iVar11 = (uint)uVar9 * (uVar10 & 0xffff);
        uVar18 = (ushort)((uint)(iVar11 + CONCAT22(uVar19,(short)iVar11)) >> 0x10);
      }
      if (uVar20 == 0) {
        DPP0 = 0x1c;
        return uVar18;
      }
      uVar8 = uVar8 + sVar12;
      uVar9 = *(ushort *)((uint3)uVar8 + (uint3)uVar2 * 0x4000);
      uVar19 = *(ushort *)((uint3)(uVar8 + 2) + (uint3)uVar2 * 0x4000);
      uVar2 = uVar19 - uVar9;
      if (uVar19 < uVar9) {
        iVar11 = (uint)-uVar2 * (uVar10 & 0xffff);
        uVar19 = (ushort)iVar11;
        uVar19 = (uVar9 - (short)((uint)iVar11 >> 0x10)) - (ushort)CARRY2(uVar19,uVar19);
      }
      else {
        iVar11 = (uint)uVar2 * (uVar10 & 0xffff);
        uVar19 = (ushort)((uint)(iVar11 + CONCAT22(uVar9,(short)iVar11)) >> 0x10);
      }
      goto LAB_0a3ea0;
    }
  }
  DPP0 = 0x1c;
  uVar19 = ((short)pbVar16 - (short)pbVar7) * 2 + sVar5;
  if (uVar20 == 0) {
    return *(ushort *)((uint3)uVar19 + (uint3)uVar2 * 0x4000);
  }
  uVar18 = *(ushort *)((uint3)uVar19 + (uint3)uVar2 * 0x4000);
  uVar19 = *(ushort *)((uint3)(sVar12 + uVar19) + (uint3)uVar2 * 0x4000);
LAB_0a3ea0:
  DPP0 = 0x1c;
  if (uVar18 <= uVar19) {
    iVar11 = (uint)(uVar19 - uVar18) * (uint)uVar20;
    DPP0 = 0x1c;
    return (ushort)((uint)(iVar11 + CONCAT22(uVar18,(short)iVar11)) >> 0x10);
  }
  iVar11 = (uint)-(uVar19 - uVar18) * (uint)uVar20;
  uVar19 = (ushort)iVar11;
  return (uVar18 - (short)((uint)iVar11 >> 0x10)) - (ushort)CARRY2(uVar19,uVar19);
}


/* ---- disassembly ----
0a3da2  mov r10,[r12]
0a3da4  mov r2,[r12+#0x4]
0a3da8  mov r3,[r12+#0x8]
0a3dac  mov r5,[r12+#0x6]
0a3db0  mov r11,[r12+#0xa]
0a3db4  mov r12,[r12+#0x2]
0a3db8  mov 0xfe00,r5
0a3dbc  mov r1,r2
0a3dbe  add r1,[r2]
0a3dc0  add r1,[r2+]
0a3dc2  cmp r13,[r1]
0a3dc4  jmpr cc_NC,0x0a3dec
0a3dc6  cmp r13,[r2]
0a3dc8  jmpr cc_ULE,0x0a3dea
0a3dca  LAB_0a3dca: sub r1,#0x2
0a3dcc  cmp r13,[r1]
0a3dce  jmpr cc_C,0x0a3dca
0a3dd0  jmpr cc_EQ,0x0a3dec
0a3dd2  sub r13,[r1]
0a3dd4  mov 0xfe0c,r13
0a3dd8  mov 0xfe0e,#0x0
0a3ddc  mov r4,[r1+#0x2]
0a3de0  sub r4,[r1]
0a3de2  divlu r4
0a3de4  mov r13,0xfe0e
0a3de8  jmpr cc_UC,0x0a3dee
0a3dea  LAB_0a3dea: mov r1,r2
0a3dec  LAB_0a3dec: xor r13,r13
0a3dee  LAB_0a3dee: mov 0xfe00,r11
0a3df2  sub r1,r2
0a3df4  movb RL5,[r3]
0a3df6  movbz r15,RL5
0a3df8  mulu r1,r15
0a3dfa  add r10,0xfe0e
0a3dfe  add r15,r15
0a3e00  movbz r1,RL5
0a3e02  add r1,r3
0a3e04  add r3,#0x1
0a3e06  mov r5,r14
0a3e08  cmpb RL5,[r1]
0a3e0a  jmpr cc_NC,0x0a3e8a
0a3e0c  cmpb RL5,[r3]
0a3e0e  jmpr cc_ULE,0x0a3e88
0a3e10  LAB_0a3e10: sub r1,#0x1
0a3e12  cmpb RL5,[r1]
0a3e14  jmpr cc_C,0x0a3e10
0a3e16  jmpr cc_EQ,0x0a3e8a
0a3e18  subb RL5,[r1]
0a3e1a  movbz 0xfe0c,RL5
0a3e1e  mov 0xfe0e,#0x0
0a3e22  movb RL5,[r1+#0x1]
0a3e26  subb RL5,[r1]
0a3e28  movbz r5,RL5
0a3e2a  divlu r5
0a3e2c  mov r14,0xfe0e
0a3e30  mov 0xfe00,#0x1c
0a3e34  sub r1,r3
0a3e36  add r1,r1
0a3e38  add r1,r10
0a3e3a  extp r12, #0x3
0a3e3c  mov r4,[r1]
0a3e3e  mov r5,[r1+#0x2]
0a3e42  sub r5,r4
0a3e44  jmpr cc_NC,0x0a3e54
0a3e46  neg r5
0a3e48  mulu r5,r14
0a3e4a  add 0xfe0e,0xfe0e
0a3e4e  subc r4,0xfe0c
0a3e52  jmpr cc_UC,0x0a3e5e
0a3e54  LAB_0a3e54: mulu r5,r14
0a3e56  add 0xfe0e,0xfe0e
0a3e5a  addc r4,0xfe0c
0a3e5e  LAB_0a3e5e: or r13,r13
0a3e60  jmpr cc_EQ,0x0a3ebc
0a3e62  add r1,r15
0a3e64  extp r12, #0x2
0a3e66  mov r5,[r1+]
0a3e68  mov r2,[r1]
0a3e6a  sub r2,r5
0a3e6c  jmpr cc_NC,0x0a3e7c
0a3e6e  neg r2
0a3e70  mulu r2,r14
0a3e72  add 0xfe0e,0xfe0e
0a3e76  subc r5,0xfe0c
0a3e7a  jmpr cc_UC,0x0a3ea0
0a3e7c  LAB_0a3e7c: mulu r2,r14
0a3e7e  add 0xfe0e,0xfe0e
0a3e82  addc r5,0xfe0c
0a3e86  jmpr cc_UC,0x0a3ea0
0a3e88  LAB_0a3e88: mov r1,r3
0a3e8a  LAB_0a3e8a: mov 0xfe00,#0x1c
0a3e8e  sub r1,r3
0a3e90  add r1,r1
0a3e92  add r1,r10
0a3e94  or r13,r13
0a3e96  jmpr cc_EQ,0x0a3ebe
0a3e98  add r15,r1
0a3e9a  extp r12, #0x2
0a3e9c  mov r4,[r1]
0a3e9e  mov r5,[r15]
0a3ea0  LAB_0a3ea0: sub r5,r4
0a3ea2  jmpr cc_NC,0x0a3eb2
0a3ea4  neg r5
0a3ea6  mulu r5,r13
0a3ea8  add 0xfe0e,0xfe0e
0a3eac  subc r4,0xfe0c
0a3eb0  rets
0a3eb2  LAB_0a3eb2: mulu r5,r13
0a3eb4  add 0xfe0e,0xfe0e
0a3eb8  addc r4,0xfe0c
0a3ebc  LAB_0a3ebc: rets
0a3ebe  LAB_0a3ebe: extp r12, #0x1
0a3ec0  mov r4,[r1]
0a3ec2  rets
*/
