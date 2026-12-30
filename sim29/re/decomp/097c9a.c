// lib_map2d_u16_x16y8 @ 097c9a  (290 bytes)

/* 2D map via DPP1 descriptor R12 {data,x,y}: u16 data, u16 x (R13), u8 y (RL14); bilinear rounded
   (pedal maps) */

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
  
  psVar1 = *(short **)((uint3)(param_1 + 4 & 0x3fff) + 0xf0000);
  uVar19 = *(ushort *)((uint3)(param_1 + 8 & 0x3fff) + 0xf0000);
  uVar2 = *(ushort *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000);
  DPP0 = *(undefined2 *)((uint3)(param_1 + 6 & 0x3fff) + 0xf0000);
  puVar17 = (ushort *)(psVar1 + 1);
  puVar4 = (ushort *)((short)psVar1 + *psVar1 + *psVar1);
  puVar14 = puVar4;
  if ((param_2 < *puVar4) && (puVar14 = puVar17, param_2 != *puVar17 && *puVar17 <= param_2)) {
    do {
      puVar13 = puVar4;
      puVar14 = puVar13 + -1;
      puVar4 = puVar14;
    } while (param_2 < *puVar14);
    if (param_2 == *puVar14) goto LAB_097ce4;
    uVar20 = (ushort)(((uint)(param_2 - *puVar14) << 0x10) /
                     (uint)(*(short *)((uint3)((ushort)puVar13 & 0x3fff) + 0xf0000) - *puVar14));
  }
  else {
LAB_097ce4:
    uVar20 = 0;
  }
  DPP0 = *(undefined2 *)((uint3)(param_1 + 10 & 0x3fff) + 0xf0000);
  bVar3 = *(byte *)((uint3)(uVar19 & 0x3fff) + 0xf0000);
  sVar5 = *(short *)((uint3)(param_1 & 0x3fff) + 0xf0000) +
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
               (uint)(byte)(*(char *)((uint3)((ushort)pbVar15 & 0x3fff) + 0xf0000) - *pbVar6);
      DPP0 = 0x3c;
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
      goto LAB_097d98;
    }
  }
  DPP0 = 0x3c;
  uVar19 = ((short)pbVar16 - (short)pbVar7) * 2 + sVar5;
  if (uVar20 == 0) {
    return *(ushort *)((uint3)uVar19 + (uint3)uVar2 * 0x4000);
  }
  uVar18 = *(ushort *)((uint3)uVar19 + (uint3)uVar2 * 0x4000);
  uVar19 = *(ushort *)((uint3)(sVar12 + uVar19) + (uint3)uVar2 * 0x4000);
LAB_097d98:
  if (uVar18 <= uVar19) {
    iVar11 = (uint)(uVar19 - uVar18) * (uint)uVar20;
    return (ushort)((uint)(iVar11 + CONCAT22(uVar18,(short)iVar11)) >> 0x10);
  }
  iVar11 = (uint)-(uVar19 - uVar18) * (uint)uVar20;
  uVar19 = (ushort)iVar11;
  return (uVar18 - (short)((uint)iVar11 >> 0x10)) - (ushort)CARRY2(uVar19,uVar19);
}


/* ---- disassembly ----
097c9a  mov r10,[r12]
097c9c  mov r2,[r12+#0x4]
097ca0  mov r3,[r12+#0x8]
097ca4  mov r5,[r12+#0x6]
097ca8  mov r11,[r12+#0xa]
097cac  mov r12,[r12+#0x2]
097cb0  mov 0xfe00,r5
097cb4  mov r1,r2
097cb6  add r1,[r2]
097cb8  add r1,[r2+]
097cba  cmp r13,[r1]
097cbc  jmpr cc_NC,0x097ce4
097cbe  cmp r13,[r2]
097cc0  jmpr cc_ULE,0x097ce2
097cc2  LAB_097cc2: sub r1,#0x2
097cc4  cmp r13,[r1]
097cc6  jmpr cc_C,0x097cc2
097cc8  jmpr cc_EQ,0x097ce4
097cca  sub r13,[r1]
097ccc  mov 0xfe0c,r13
097cd0  mov 0xfe0e,#0x0
097cd4  mov r4,[r1+#0x2]
097cd8  sub r4,[r1]
097cda  divlu r4
097cdc  mov r13,0xfe0e
097ce0  jmpr cc_UC,0x097ce6
097ce2  LAB_097ce2: mov r1,r2
097ce4  LAB_097ce4: xor r13,r13
097ce6  LAB_097ce6: mov 0xfe00,r11
097cea  sub r1,r2
097cec  movb RL5,[r3]
097cee  movbz r15,RL5
097cf0  mulu r1,r15
097cf2  add r10,0xfe0e
097cf6  add r15,r15
097cf8  movbz r1,RL5
097cfa  add r1,r3
097cfc  add r3,#0x1
097cfe  mov r5,r14
097d00  cmpb RL5,[r1]
097d02  jmpr cc_NC,0x097d82
097d04  cmpb RL5,[r3]
097d06  jmpr cc_ULE,0x097d80
097d08  LAB_097d08: sub r1,#0x1
097d0a  cmpb RL5,[r1]
097d0c  jmpr cc_C,0x097d08
097d0e  jmpr cc_EQ,0x097d82
097d10  subb RL5,[r1]
097d12  movbz 0xfe0c,RL5
097d16  mov 0xfe0e,#0x0
097d1a  movb RL5,[r1+#0x1]
097d1e  subb RL5,[r1]
097d20  movbz r5,RL5
097d22  divlu r5
097d24  mov r14,0xfe0e
097d28  mov 0xfe00,#0x3c
097d2c  sub r1,r3
097d2e  add r1,r1
097d30  add r1,r10
097d32  extp r12, #0x3
097d34  mov r4,[r1]
097d36  mov r5,[r1+#0x2]
097d3a  sub r5,r4
097d3c  jmpr cc_NC,0x097d4c
097d3e  neg r5
097d40  mulu r5,r14
097d42  add 0xfe0e,0xfe0e
097d46  subc r4,0xfe0c
097d4a  jmpr cc_UC,0x097d56
097d4c  LAB_097d4c: mulu r5,r14
097d4e  add 0xfe0e,0xfe0e
097d52  addc r4,0xfe0c
097d56  LAB_097d56: or r13,r13
097d58  jmpr cc_EQ,0x097db4
097d5a  add r1,r15
097d5c  extp r12, #0x2
097d5e  mov r5,[r1+]
097d60  mov r2,[r1]
097d62  sub r2,r5
097d64  jmpr cc_NC,0x097d74
097d66  neg r2
097d68  mulu r2,r14
097d6a  add 0xfe0e,0xfe0e
097d6e  subc r5,0xfe0c
097d72  jmpr cc_UC,0x097d98
097d74  LAB_097d74: mulu r2,r14
097d76  add 0xfe0e,0xfe0e
097d7a  addc r5,0xfe0c
097d7e  jmpr cc_UC,0x097d98
097d80  LAB_097d80: mov r1,r3
097d82  LAB_097d82: mov 0xfe00,#0x3c
097d86  sub r1,r3
097d88  add r1,r1
097d8a  add r1,r10
097d8c  or r13,r13
097d8e  jmpr cc_EQ,0x097db6
097d90  add r15,r1
097d92  extp r12, #0x2
097d94  mov r4,[r1]
097d96  mov r5,[r15]
097d98  LAB_097d98: sub r5,r4
097d9a  jmpr cc_NC,0x097daa
097d9c  neg r5
097d9e  mulu r5,r13
097da0  add 0xfe0e,0xfe0e
097da4  subc r4,0xfe0c
097da8  rets
097daa  LAB_097daa: mulu r5,r13
097dac  add 0xfe0e,0xfe0e
097db0  addc r4,0xfe0c
097db4  LAB_097db4: rets
097db6  LAB_097db6: extp r12, #0x1
097db8  mov r4,[r1]
097dba  rets
*/
