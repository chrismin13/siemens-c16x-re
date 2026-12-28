// lib_map2d_u16_x8y16 @ 0a3c84  (286 bytes)

/* 2D map: word data, byte x axis (RL13), word y axis (R14); bilinear */

ushort lib_map2d_u16_x8y16(ushort param_1,byte param_2,ushort param_3)

{
  ushort uVar1;
  byte *pbVar2;
  byte *pbVar3;
  short sVar4;
  ushort *puVar5;
  ushort *puVar6;
  ushort uVar7;
  ushort uVar8;
  uint uVar9;
  int iVar10;
  short sVar11;
  byte *pbVar12;
  byte *pbVar13;
  ushort *puVar14;
  ushort *puVar15;
  ushort uVar16;
  ushort uVar17;
  ushort uVar18;
  
  uVar18 = *(ushort *)((uint3)(param_1 + 4 & 0x3fff) + 0x70000);
  uVar17 = *(ushort *)((uint3)(param_1 + 8 & 0x3fff) + 0x70000);
  uVar1 = *(ushort *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000);
  pbVar2 = (byte *)(*(byte *)((uint3)(uVar18 & 0x3fff) + 0x70000) + uVar18);
  pbVar3 = (byte *)(uVar18 + 1);
  pbVar13 = pbVar2;
  if ((param_2 < *pbVar2) && (pbVar13 = pbVar3, param_2 != *pbVar3 && *pbVar3 <= param_2)) {
    do {
      pbVar12 = pbVar2;
      pbVar13 = pbVar12 + -1;
      pbVar2 = pbVar13;
    } while (param_2 < *pbVar13);
    if (param_2 == *pbVar13) goto LAB_0a3cd4;
    uVar18 = (ushort)(((uint)(byte)(param_2 - *pbVar13) << 0x10) /
                     (uint)(byte)(*(char *)((uint3)((ushort)pbVar12 & 0x3fff) + 0x70000) - *pbVar13)
                     );
  }
  else {
LAB_0a3cd4:
    uVar18 = 0;
  }
  sVar11 = *(short *)((uint3)(uVar17 & 0x3fff) + 0x70000) * 2;
  sVar4 = *(short *)((uint3)(param_1 & 0x3fff) + 0x70000) +
          ((short)pbVar13 - (short)pbVar3) * sVar11;
  puVar5 = (ushort *)(sVar11 + uVar17);
  puVar6 = (ushort *)(uVar17 + 2);
  puVar15 = puVar5;
  if ((param_3 < *puVar5) && (puVar15 = puVar6, param_3 != *puVar6 && *puVar6 <= param_3)) {
    do {
      puVar14 = puVar5;
      puVar5 = puVar14 + -1;
    } while (param_3 < *puVar5);
    puVar15 = puVar5;
    if (param_3 != *puVar5) {
      uVar9 = ((uint)(param_3 - *puVar5) << 0x10) /
              (uint)(*(short *)((uint3)((ushort)puVar14 & 0x3fff) + 0x70000) - *puVar5);
      uVar7 = (short)puVar5 + (sVar4 - (short)puVar6);
      uVar17 = *(ushort *)((uint3)uVar7 + (uint3)uVar1 * 0x4000);
      uVar16 = *(ushort *)((uint3)(uVar7 + 2) + (uint3)uVar1 * 0x4000);
      uVar8 = uVar16 - uVar17;
      if (uVar16 < uVar17) {
        iVar10 = (uint)-uVar8 * (uVar9 & 0xffff);
        uVar16 = (ushort)iVar10;
        uVar16 = (uVar17 - (short)((uint)iVar10 >> 0x10)) - (ushort)CARRY2(uVar16,uVar16);
      }
      else {
        iVar10 = (uint)uVar8 * (uVar9 & 0xffff);
        uVar16 = (ushort)((uint)(iVar10 + CONCAT22(uVar17,(short)iVar10)) >> 0x10);
      }
      if (uVar18 == 0) {
        DPP0 = 0x1c;
        return uVar16;
      }
      uVar8 = *(ushort *)((uint3)(uVar7 + sVar11) + (uint3)uVar1 * 0x4000);
      uVar17 = *(ushort *)((uint3)(uVar7 + sVar11 + 2) + (uint3)uVar1 * 0x4000);
      uVar1 = uVar17 - uVar8;
      if (uVar17 < uVar8) {
        iVar10 = (uint)-uVar1 * (uVar9 & 0xffff);
        uVar17 = (ushort)iVar10;
        uVar17 = (uVar8 - (short)((uint)iVar10 >> 0x10)) - (ushort)CARRY2(uVar17,uVar17);
      }
      else {
        iVar10 = (uint)uVar1 * (uVar9 & 0xffff);
        uVar17 = (ushort)((uint)(iVar10 + CONCAT22(uVar8,(short)iVar10)) >> 0x10);
      }
      goto LAB_0a3d7e;
    }
  }
  DPP0 = 0x1c;
  uVar17 = (short)puVar15 + (sVar4 - (short)puVar6);
  if (uVar18 == 0) {
    return *(ushort *)((uint3)uVar17 + (uint3)uVar1 * 0x4000);
  }
  uVar16 = *(ushort *)((uint3)uVar17 + (uint3)uVar1 * 0x4000);
  uVar17 = *(ushort *)((uint3)(sVar11 + uVar17) + (uint3)uVar1 * 0x4000);
LAB_0a3d7e:
  DPP0 = 0x1c;
  if (uVar16 <= uVar17) {
    iVar10 = (uint)(uVar17 - uVar16) * (uint)uVar18;
    DPP0 = 0x1c;
    return (ushort)((uint)(iVar10 + CONCAT22(uVar16,(short)iVar10)) >> 0x10);
  }
  iVar10 = (uint)-(uVar17 - uVar16) * (uint)uVar18;
  uVar18 = (ushort)iVar10;
  return (uVar16 - (short)((uint)iVar10 >> 0x10)) - (ushort)CARRY2(uVar18,uVar18);
}


/* ---- disassembly ----
0a3c84  mov r10,[r12]
0a3c86  mov r2,[r12+#0x4]
0a3c8a  mov r3,[r12+#0x8]
0a3c8e  mov r5,[r12+#0x6]
0a3c92  mov r11,[r12+#0xa]
0a3c96  mov r12,[r12+#0x2]
0a3c9a  mov 0xfe00,r5
0a3c9e  mov r4,r13
0a3ca0  movb RL1,[r2]
0a3ca2  movbz r1,RL1
0a3ca4  add r1,r2
0a3ca6  add r2,#0x1
0a3ca8  cmpb RL4,[r1]
0a3caa  jmpr cc_NC,0x0a3cd4
0a3cac  cmpb RL4,[r2]
0a3cae  jmpr cc_ULE,0x0a3cd2
0a3cb0  LAB_0a3cb0: sub r1,#0x1
0a3cb2  cmpb RL4,[r1]
0a3cb4  jmpr cc_C,0x0a3cb0
0a3cb6  jmpr cc_EQ,0x0a3cd4
0a3cb8  subb RL4,[r1]
0a3cba  movbz 0xfe0c,RL4
0a3cbe  mov 0xfe0e,#0x0
0a3cc2  movb RL4,[r1+#0x1]
0a3cc6  subb RL4,[r1]
0a3cc8  movbz r4,RL4
0a3cca  divlu r4
0a3ccc  mov r13,0xfe0e
0a3cd0  jmpr cc_UC,0x0a3cd6
0a3cd2  LAB_0a3cd2: mov r1,r2
0a3cd4  LAB_0a3cd4: xor r13,r13
0a3cd6  LAB_0a3cd6: mov 0xfe00,r11
0a3cda  sub r1,r2
0a3cdc  mov r15,[r3]
0a3cde  add r15,r15
0a3ce0  mulu r1,r15
0a3ce2  add r10,0xfe0e
0a3ce6  mov r1,r15
0a3ce8  add r1,r3
0a3cea  add r3,#0x2
0a3cec  cmp r14,[r1]
0a3cee  jmpr cc_NC,0x0a3d6a
0a3cf0  cmp r14,[r3]
0a3cf2  jmpr cc_ULE,0x0a3d68
0a3cf4  LAB_0a3cf4: sub r1,#0x2
0a3cf6  cmp r14,[r1]
0a3cf8  jmpr cc_C,0x0a3cf4
0a3cfa  jmpr cc_EQ,0x0a3d6a
0a3cfc  sub r14,[r1]
0a3cfe  mov 0xfe0c,r14
0a3d02  mov 0xfe0e,#0x0
0a3d06  mov r5,[r1+#0x2]
0a3d0a  sub r5,[r1]
0a3d0c  divlu r5
0a3d0e  mov r14,0xfe0e
0a3d12  mov 0xfe00,#0x1c
0a3d16  sub r1,r3
0a3d18  add r1,r10
0a3d1a  extp r12, #0x3
0a3d1c  mov r4,[r1]
0a3d1e  mov r5,[r1+#0x2]
0a3d22  sub r5,r4
0a3d24  jmpr cc_NC,0x0a3d34
0a3d26  neg r5
0a3d28  mulu r5,r14
0a3d2a  add 0xfe0e,0xfe0e
0a3d2e  subc r4,0xfe0c
0a3d32  jmpr cc_UC,0x0a3d3e
0a3d34  LAB_0a3d34: mulu r5,r14
0a3d36  add 0xfe0e,0xfe0e
0a3d3a  addc r4,0xfe0c
0a3d3e  LAB_0a3d3e: or r13,r13
0a3d40  jmpr cc_EQ,0x0a3d9a
0a3d42  add r1,r15
0a3d44  extp r12, #0x2
0a3d46  mov r5,[r1+]
0a3d48  mov r2,[r1]
0a3d4a  sub r2,r5
0a3d4c  jmpr cc_NC,0x0a3d5c
0a3d4e  neg r2
0a3d50  mulu r2,r14
0a3d52  add 0xfe0e,0xfe0e
0a3d56  subc r5,0xfe0c
0a3d5a  jmpr cc_UC,0x0a3d7e
0a3d5c  LAB_0a3d5c: mulu r2,r14
0a3d5e  add 0xfe0e,0xfe0e
0a3d62  addc r5,0xfe0c
0a3d66  jmpr cc_UC,0x0a3d7e
0a3d68  LAB_0a3d68: mov r1,r3
0a3d6a  LAB_0a3d6a: mov 0xfe00,#0x1c
0a3d6e  sub r1,r3
0a3d70  add r1,r10
0a3d72  or r13,r13
0a3d74  jmpr cc_EQ,0x0a3d9c
0a3d76  add r15,r1
0a3d78  extp r12, #0x2
0a3d7a  mov r4,[r1]
0a3d7c  mov r5,[r15]
0a3d7e  LAB_0a3d7e: sub r5,r4
0a3d80  jmpr cc_NC,0x0a3d90
0a3d82  neg r5
0a3d84  mulu r5,r13
0a3d86  add 0xfe0e,0xfe0e
0a3d8a  subc r4,0xfe0c
0a3d8e  rets
0a3d90  LAB_0a3d90: mulu r5,r13
0a3d92  add 0xfe0e,0xfe0e
0a3d96  addc r4,0xfe0c
0a3d9a  LAB_0a3d9a: rets
0a3d9c  LAB_0a3d9c: extp r12, #0x1
0a3d9e  mov r4,[r1]
0a3da0  rets
*/
