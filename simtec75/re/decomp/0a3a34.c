// lib_map2d_u8_x16y16 @ 0a3a34  (296 bytes)

/* 2D map: byte data, word x axis (R13), word y axis (R14); bilinear */

ushort lib_map2d_u8_x16y16(ushort param_1,ushort param_2,ushort param_3)

{
  short sVar1;
  short *psVar2;
  ushort uVar3;
  byte bVar4;
  ushort *puVar5;
  short sVar6;
  ushort uVar7;
  uint uVar8;
  int iVar9;
  ushort *puVar10;
  ushort *puVar11;
  ushort *puVar12;
  ushort uVar13;
  ushort uVar14;
  ushort uVar15;
  ushort uVar16;
  
  psVar2 = *(short **)((uint3)(param_1 + 4 & 0x3fff) + 0x70000);
  uVar15 = *(ushort *)((uint3)(param_1 + 8 & 0x3fff) + 0x70000);
  uVar3 = *(ushort *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000);
  puVar12 = (ushort *)(psVar2 + 1);
  puVar5 = (ushort *)((short)psVar2 + *psVar2 + *psVar2);
  puVar10 = puVar5;
  if ((param_2 < *puVar5) && (puVar10 = puVar12, param_2 != *puVar12 && *puVar12 <= param_2)) {
    do {
      puVar11 = puVar5;
      puVar10 = puVar11 + -1;
      puVar5 = puVar10;
    } while (param_2 < *puVar10);
    if (param_2 == *puVar10) goto LAB_0a3a7e;
    uVar16 = (ushort)(((uint)(param_2 - *puVar10) << 0x10) /
                     (uint)(*(short *)((uint3)((ushort)puVar11 & 0x3fff) + 0x70000) - *puVar10));
  }
  else {
LAB_0a3a7e:
    uVar16 = 0;
  }
  sVar1 = *(short *)((uint3)(uVar15 & 0x3fff) + 0x70000);
  sVar6 = *(short *)((uint3)(param_1 & 0x3fff) + 0x70000) +
          ((ushort)((short)puVar10 - (short)puVar12) >> 1) * sVar1;
  puVar5 = (ushort *)(sVar1 * 2 + uVar15);
  puVar10 = (ushort *)(uVar15 + 2);
  puVar12 = puVar5;
  if ((param_3 < *puVar5) && (puVar12 = puVar10, param_3 != *puVar10 && *puVar10 <= param_3)) {
    do {
      puVar11 = puVar5;
      puVar5 = puVar11 + -1;
    } while (param_3 < *puVar5);
    puVar12 = puVar5;
    if (param_3 != *puVar5) {
      uVar8 = ((uint)(param_3 - *puVar5) << 0x10) /
              (uint)(*(short *)((uint3)((ushort)puVar11 & 0x3fff) + 0x70000) - *puVar5);
      uVar15 = ((ushort)((short)puVar5 - (short)puVar10) >> 1) + sVar6;
      bVar4 = *(byte *)((uint3)uVar15 + (uint3)uVar3 * 0x4000);
      uVar13 = (ushort)bVar4;
      uVar7 = (ushort)*(byte *)((uint3)(uVar15 + 1) + (uint3)uVar3 * 0x4000);
      uVar14 = uVar7 - uVar13;
      if (uVar7 < uVar13) {
        uVar14 = -uVar14;
        iVar9 = (uint)uVar14 * (uVar8 & 0xffff);
        uVar7 = (ushort)iVar9;
        uVar13 = (uVar13 - (short)((uint)iVar9 >> 0x10)) - (ushort)CARRY2(uVar7,uVar7);
      }
      else {
        iVar9 = (uint)uVar14 * (uVar8 & 0xffff);
        uVar13 = (ushort)(iVar9 + (uint)CONCAT12(bVar4,(short)iVar9) >> 0x10);
      }
      if (uVar16 == 0) {
        DPP0 = 0x1c;
        return uVar13;
      }
      uVar14 = CONCAT11((char)(uVar14 >> 8),
                        *(undefined1 *)((uint3)(uVar15 + sVar1) + (uint3)uVar3 * 0x4000));
      uVar3 = (ushort)*(byte *)((uint3)(uVar15 + sVar1 + 1) + (uint3)uVar3 * 0x4000);
      uVar15 = uVar3 - uVar14;
      if (uVar3 < uVar14) {
        iVar9 = (uint)-uVar15 * (uVar8 & 0xffff);
        uVar15 = (ushort)iVar9;
        uVar15 = (uVar14 - (short)((uint)iVar9 >> 0x10)) - (ushort)CARRY2(uVar15,uVar15);
      }
      else {
        iVar9 = (uint)uVar15 * (uVar8 & 0xffff);
        uVar15 = (ushort)((uint)(iVar9 + CONCAT22(uVar14,(short)iVar9)) >> 0x10);
      }
      goto LAB_0a3b38;
    }
  }
  DPP0 = 0x1c;
  uVar15 = ((ushort)((short)puVar12 - (short)puVar10) >> 1) + sVar6;
  if (uVar16 == 0) {
    return (ushort)*(byte *)((uint3)uVar15 + (uint3)uVar3 * 0x4000);
  }
  uVar13 = (ushort)*(byte *)((uint3)uVar15 + (uint3)uVar3 * 0x4000);
  uVar15 = (ushort)*(byte *)((uint3)(sVar1 + uVar15) + (uint3)uVar3 * 0x4000);
LAB_0a3b38:
  DPP0 = 0x1c;
  if (uVar13 <= uVar15) {
    iVar9 = (uint)(uVar15 - uVar13) * (uint)uVar16;
    DPP0 = 0x1c;
    return (ushort)((uint)(iVar9 + CONCAT22(uVar13,(short)iVar9)) >> 0x10);
  }
  iVar9 = (uint)-(uVar15 - uVar13) * (uint)uVar16;
  uVar15 = (ushort)iVar9;
  return (uVar13 - (short)((uint)iVar9 >> 0x10)) - (ushort)CARRY2(uVar15,uVar15);
}


/* ---- disassembly ----
0a3a34  mov r10,[r12]
0a3a36  mov r2,[r12+#0x4]
0a3a3a  mov r3,[r12+#0x8]
0a3a3e  mov r5,[r12+#0x6]
0a3a42  mov r11,[r12+#0xa]
0a3a46  mov r12,[r12+#0x2]
0a3a4a  mov 0xfe00,r5
0a3a4e  mov r1,r2
0a3a50  add r1,[r2]
0a3a52  add r1,[r2+]
0a3a54  cmp r13,[r1]
0a3a56  jmpr cc_NC,0x0a3a7e
0a3a58  cmp r13,[r2]
0a3a5a  jmpr cc_ULE,0x0a3a7c
0a3a5c  LAB_0a3a5c: sub r1,#0x2
0a3a5e  cmp r13,[r1]
0a3a60  jmpr cc_C,0x0a3a5c
0a3a62  jmpr cc_EQ,0x0a3a7e
0a3a64  sub r13,[r1]
0a3a66  mov 0xfe0c,r13
0a3a6a  mov 0xfe0e,#0x0
0a3a6e  mov r4,[r1+#0x2]
0a3a72  sub r4,[r1]
0a3a74  divlu r4
0a3a76  mov r13,0xfe0e
0a3a7a  jmpr cc_UC,0x0a3a80
0a3a7c  LAB_0a3a7c: mov r1,r2
0a3a7e  LAB_0a3a7e: xor r13,r13
0a3a80  LAB_0a3a80: mov 0xfe00,r11
0a3a84  sub r1,r2
0a3a86  shr r1,#0x1
0a3a88  mov r15,[r3]
0a3a8a  mulu r1,r15
0a3a8c  add r10,0xfe0e
0a3a90  mov r1,r15
0a3a92  add r1,r1
0a3a94  add r1,r3
0a3a96  add r3,#0x2
0a3a98  cmp r14,[r1]
0a3a9a  jmpr cc_NC,0x0a3b1e
0a3a9c  cmp r14,[r3]
0a3a9e  jmpr cc_ULE,0x0a3b1c
0a3aa0  LAB_0a3aa0: sub r1,#0x2
0a3aa2  cmp r14,[r1]
0a3aa4  jmpr cc_C,0x0a3aa0
0a3aa6  jmpr cc_EQ,0x0a3b1e
0a3aa8  sub r14,[r1]
0a3aaa  mov 0xfe0c,r14
0a3aae  mov 0xfe0e,#0x0
0a3ab2  mov r5,[r1+#0x2]
0a3ab6  sub r5,[r1]
0a3ab8  divlu r5
0a3aba  mov r14,0xfe0e
0a3abe  mov 0xfe00,#0x1c
0a3ac2  sub r1,r3
0a3ac4  shr r1,#0x1
0a3ac6  add r1,r10
0a3ac8  extp r12, #0x3
0a3aca  movb RL4,[r1]
0a3acc  movb RL5,[r1+#0x1]
0a3ad0  movbz r4,RL4
0a3ad2  movbz r5,RL5
0a3ad4  sub r5,r4
0a3ad6  jmpr cc_NC,0x0a3ae6
0a3ad8  neg r5
0a3ada  mulu r5,r14
0a3adc  add 0xfe0e,0xfe0e
0a3ae0  subc r4,0xfe0c
0a3ae4  jmpr cc_UC,0x0a3af0
0a3ae6  LAB_0a3ae6: mulu r5,r14
0a3ae8  add 0xfe0e,0xfe0e
0a3aec  addc r4,0xfe0c
0a3af0  LAB_0a3af0: or r13,r13
0a3af2  jmpr cc_EQ,0x0a3b54
0a3af4  add r1,r15
0a3af6  extp r12, #0x3
0a3af8  movb RL5,[r1+]
0a3afa  movb RL2,[r1]
0a3afc  movbz r2,RL2
0a3afe  sub r2,r5
0a3b00  jmpr cc_NC,0x0a3b10
0a3b02  neg r2
0a3b04  mulu r2,r14
0a3b06  add 0xfe0e,0xfe0e
0a3b0a  subc r5,0xfe0c
0a3b0e  jmpr cc_UC,0x0a3b38
0a3b10  LAB_0a3b10: mulu r2,r14
0a3b12  add 0xfe0e,0xfe0e
0a3b16  addc r5,0xfe0c
0a3b1a  jmpr cc_UC,0x0a3b38
0a3b1c  LAB_0a3b1c: mov r1,r3
0a3b1e  LAB_0a3b1e: mov 0xfe00,#0x1c
0a3b22  sub r1,r3
0a3b24  shr r1,#0x1
0a3b26  add r1,r10
0a3b28  or r13,r13
0a3b2a  jmpr cc_EQ,0x0a3b56
0a3b2c  add r15,r1
0a3b2e  extp r12, #0x2
0a3b30  movb RL4,[r1]
0a3b32  movb RL5,[r15]
0a3b34  movbz r4,RL4
0a3b36  movbz r5,RL5
0a3b38  LAB_0a3b38: sub r5,r4
0a3b3a  jmpr cc_NC,0x0a3b4a
0a3b3c  neg r5
0a3b3e  mulu r5,r13
0a3b40  add 0xfe0e,0xfe0e
0a3b44  subc r4,0xfe0c
0a3b48  rets
0a3b4a  LAB_0a3b4a: mulu r5,r13
0a3b4c  add 0xfe0e,0xfe0e
0a3b50  addc r4,0xfe0c
0a3b54  LAB_0a3b54: rets
0a3b56  LAB_0a3b56: extp r12, #0x1
0a3b58  movb RL4,[r1]
0a3b5a  rets
*/
