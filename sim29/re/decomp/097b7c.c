// lib_map2d_u16_x8y16 @ 097b7c  (286 bytes)

/* 2D map via DPP1 descriptor R12 {data,x,y}: u16 data, u8 x (RL13), u16 y (R14); bilinear rounded
    */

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
  
  uVar18 = *(ushort *)((uint3)(param_1 + 4 & 0x3fff) + 0xf0000);
  uVar17 = *(ushort *)((uint3)(param_1 + 8 & 0x3fff) + 0xf0000);
  uVar1 = *(ushort *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000);
  DPP0 = *(undefined2 *)((uint3)(param_1 + 6 & 0x3fff) + 0xf0000);
  pbVar2 = (byte *)(*(byte *)((uint3)(uVar18 & 0x3fff) + 0xf0000) + uVar18);
  pbVar3 = (byte *)(uVar18 + 1);
  pbVar13 = pbVar2;
  if ((param_2 < *pbVar2) && (pbVar13 = pbVar3, param_2 != *pbVar3 && *pbVar3 <= param_2)) {
    do {
      pbVar12 = pbVar2;
      pbVar13 = pbVar12 + -1;
      pbVar2 = pbVar13;
    } while (param_2 < *pbVar13);
    if (param_2 == *pbVar13) goto LAB_097bcc;
    uVar18 = (ushort)(((uint)(byte)(param_2 - *pbVar13) << 0x10) /
                     (uint)(byte)(*(char *)((uint3)((ushort)pbVar12 & 0x3fff) + 0xf0000) - *pbVar13)
                     );
  }
  else {
LAB_097bcc:
    uVar18 = 0;
  }
  DPP0 = *(undefined2 *)((uint3)(param_1 + 10 & 0x3fff) + 0xf0000);
  sVar11 = *(short *)((uint3)(uVar17 & 0x3fff) + 0xf0000) * 2;
  sVar4 = *(short *)((uint3)(param_1 & 0x3fff) + 0xf0000) +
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
              (uint)(*(short *)((uint3)((ushort)puVar14 & 0x3fff) + 0xf0000) - *puVar5);
      DPP0 = 0x3c;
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
      goto LAB_097c76;
    }
  }
  DPP0 = 0x3c;
  uVar17 = (short)puVar15 + (sVar4 - (short)puVar6);
  if (uVar18 == 0) {
    return *(ushort *)((uint3)uVar17 + (uint3)uVar1 * 0x4000);
  }
  uVar16 = *(ushort *)((uint3)uVar17 + (uint3)uVar1 * 0x4000);
  uVar17 = *(ushort *)((uint3)(sVar11 + uVar17) + (uint3)uVar1 * 0x4000);
LAB_097c76:
  if (uVar16 <= uVar17) {
    iVar10 = (uint)(uVar17 - uVar16) * (uint)uVar18;
    return (ushort)((uint)(iVar10 + CONCAT22(uVar16,(short)iVar10)) >> 0x10);
  }
  iVar10 = (uint)-(uVar17 - uVar16) * (uint)uVar18;
  uVar18 = (ushort)iVar10;
  return (uVar16 - (short)((uint)iVar10 >> 0x10)) - (ushort)CARRY2(uVar18,uVar18);
}


/* ---- disassembly ----
097b7c  mov r10,[r12]
097b7e  mov r2,[r12+#0x4]
097b82  mov r3,[r12+#0x8]
097b86  mov r5,[r12+#0x6]
097b8a  mov r11,[r12+#0xa]
097b8e  mov r12,[r12+#0x2]
097b92  mov 0xfe00,r5
097b96  mov r4,r13
097b98  movb RL1,[r2]
097b9a  movbz r1,RL1
097b9c  add r1,r2
097b9e  add r2,#0x1
097ba0  cmpb RL4,[r1]
097ba2  jmpr cc_NC,0x097bcc
097ba4  cmpb RL4,[r2]
097ba6  jmpr cc_ULE,0x097bca
097ba8  LAB_097ba8: sub r1,#0x1
097baa  cmpb RL4,[r1]
097bac  jmpr cc_C,0x097ba8
097bae  jmpr cc_EQ,0x097bcc
097bb0  subb RL4,[r1]
097bb2  movbz 0xfe0c,RL4
097bb6  mov 0xfe0e,#0x0
097bba  movb RL4,[r1+#0x1]
097bbe  subb RL4,[r1]
097bc0  movbz r4,RL4
097bc2  divlu r4
097bc4  mov r13,0xfe0e
097bc8  jmpr cc_UC,0x097bce
097bca  LAB_097bca: mov r1,r2
097bcc  LAB_097bcc: xor r13,r13
097bce  LAB_097bce: mov 0xfe00,r11
097bd2  sub r1,r2
097bd4  mov r15,[r3]
097bd6  add r15,r15
097bd8  mulu r1,r15
097bda  add r10,0xfe0e
097bde  mov r1,r15
097be0  add r1,r3
097be2  add r3,#0x2
097be4  cmp r14,[r1]
097be6  jmpr cc_NC,0x097c62
097be8  cmp r14,[r3]
097bea  jmpr cc_ULE,0x097c60
097bec  LAB_097bec: sub r1,#0x2
097bee  cmp r14,[r1]
097bf0  jmpr cc_C,0x097bec
097bf2  jmpr cc_EQ,0x097c62
097bf4  sub r14,[r1]
097bf6  mov 0xfe0c,r14
097bfa  mov 0xfe0e,#0x0
097bfe  mov r5,[r1+#0x2]
097c02  sub r5,[r1]
097c04  divlu r5
097c06  mov r14,0xfe0e
097c0a  mov 0xfe00,#0x3c
097c0e  sub r1,r3
097c10  add r1,r10
097c12  extp r12, #0x3
097c14  mov r4,[r1]
097c16  mov r5,[r1+#0x2]
097c1a  sub r5,r4
097c1c  jmpr cc_NC,0x097c2c
097c1e  neg r5
097c20  mulu r5,r14
097c22  add 0xfe0e,0xfe0e
097c26  subc r4,0xfe0c
097c2a  jmpr cc_UC,0x097c36
097c2c  LAB_097c2c: mulu r5,r14
097c2e  add 0xfe0e,0xfe0e
097c32  addc r4,0xfe0c
097c36  LAB_097c36: or r13,r13
097c38  jmpr cc_EQ,0x097c92
097c3a  add r1,r15
097c3c  extp r12, #0x2
097c3e  mov r5,[r1+]
097c40  mov r2,[r1]
097c42  sub r2,r5
097c44  jmpr cc_NC,0x097c54
097c46  neg r2
097c48  mulu r2,r14
097c4a  add 0xfe0e,0xfe0e
097c4e  subc r5,0xfe0c
097c52  jmpr cc_UC,0x097c76
097c54  LAB_097c54: mulu r2,r14
097c56  add 0xfe0e,0xfe0e
097c5a  addc r5,0xfe0c
097c5e  jmpr cc_UC,0x097c76
097c60  LAB_097c60: mov r1,r3
097c62  LAB_097c62: mov 0xfe00,#0x3c
097c66  sub r1,r3
097c68  add r1,r10
097c6a  or r13,r13
097c6c  jmpr cc_EQ,0x097c94
097c6e  add r15,r1
097c70  extp r12, #0x2
097c72  mov r4,[r1]
097c74  mov r5,[r15]
097c76  LAB_097c76: sub r5,r4
097c78  jmpr cc_NC,0x097c88
097c7a  neg r5
097c7c  mulu r5,r13
097c7e  add 0xfe0e,0xfe0e
097c82  subc r4,0xfe0c
097c86  rets
097c88  LAB_097c88: mulu r5,r13
097c8a  add 0xfe0e,0xfe0e
097c8e  addc r4,0xfe0c
097c92  LAB_097c92: rets
097c94  LAB_097c94: extp r12, #0x1
097c96  mov r4,[r1]
097c98  rets
*/
