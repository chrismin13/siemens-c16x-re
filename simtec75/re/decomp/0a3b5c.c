// lib_map2d_u16_x8y8 @ 0a3b5c  (296 bytes)

/* 2D map: word data, byte x axis (RL13), byte y axis (RL14); bilinear */

short lib_map2d_u16_x8y8(ushort param_1,byte param_2,byte param_3)

{
  byte bVar1;
  byte *pbVar2;
  byte *pbVar3;
  short sVar4;
  ushort uVar5;
  ushort uVar6;
  uint uVar7;
  int iVar8;
  short sVar9;
  byte *pbVar10;
  byte *pbVar11;
  ushort uVar12;
  ushort uVar13;
  ushort uVar14;
  ushort uVar15;
  
  uVar15 = *(ushort *)((uint3)(param_1 + 4 & 0x3fff) + 0x70000);
  uVar12 = *(ushort *)((uint3)(param_1 + 8 & 0x3fff) + 0x70000);
  uVar14 = *(ushort *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000);
  pbVar2 = (byte *)(*(byte *)((uint3)(uVar15 & 0x3fff) + 0x70000) + uVar15);
  pbVar3 = (byte *)(uVar15 + 1);
  pbVar11 = pbVar2;
  if ((param_2 < *pbVar2) && (pbVar11 = pbVar3, param_2 != *pbVar3 && *pbVar3 <= param_2)) {
    do {
      pbVar10 = pbVar2;
      pbVar11 = pbVar10 + -1;
      pbVar2 = pbVar11;
    } while (param_2 < *pbVar11);
    if (param_2 == *pbVar11) goto LAB_0a3bac;
    uVar15 = (ushort)(((uint)(byte)(param_2 - *pbVar11) << 0x10) /
                     (uint)(byte)(*(char *)((uint3)((ushort)pbVar10 & 0x3fff) + 0x70000) - *pbVar11)
                     );
  }
  else {
LAB_0a3bac:
    uVar15 = 0;
  }
  bVar1 = *(byte *)((uint3)(uVar12 & 0x3fff) + 0x70000);
  sVar9 = (ushort)bVar1 * 2;
  sVar4 = *(short *)((uint3)(param_1 & 0x3fff) + 0x70000) + ((short)pbVar11 - (short)pbVar3) * sVar9
  ;
  pbVar2 = (byte *)(bVar1 + uVar12);
  pbVar3 = (byte *)(uVar12 + 1);
  pbVar11 = pbVar2;
  if ((param_3 < *pbVar2) && (pbVar11 = pbVar3, param_3 != *pbVar3 && *pbVar3 <= param_3)) {
    do {
      pbVar10 = pbVar2;
      pbVar2 = pbVar10 + -1;
    } while (param_3 < *pbVar2);
    pbVar11 = pbVar2;
    if (param_3 == *pbVar2) goto LAB_0a3c4a;
    uVar7 = ((uint)(byte)(param_3 - *pbVar2) << 0x10) /
            (uint)(byte)(*(char *)((uint3)((ushort)pbVar10 & 0x3fff) + 0x70000) - *pbVar2);
    uVar5 = ((short)pbVar2 - (short)pbVar3) * 2 + sVar4;
    uVar12 = *(ushort *)((uint3)uVar5 + (uint3)uVar14 * 0x4000);
    uVar6 = *(ushort *)((uint3)(uVar5 + 2) + (uint3)uVar14 * 0x4000);
    uVar13 = uVar6 - uVar12;
    if (uVar6 < uVar12) {
      uVar13 = -uVar13;
      iVar8 = (uint)uVar13 * (uVar7 & 0xffff);
      uVar6 = (ushort)iVar8;
      uVar12 = (uVar12 - (short)((uint)iVar8 >> 0x10)) - (ushort)CARRY2(uVar6,uVar6);
    }
    else {
      iVar8 = (uint)uVar13 * (uVar7 & 0xffff);
      uVar12 = (ushort)((uint)(iVar8 + CONCAT22(uVar12,(short)iVar8)) >> 0x10);
    }
    if (uVar15 == 0) goto LAB_0a3c72;
    uVar6 = *(ushort *)((uint3)(uVar5 + sVar9) + (uint3)uVar14 * 0x4000);
    uVar14 = *(ushort *)((uint3)(uVar5 + sVar9 + 2) + (uint3)uVar14 * 0x4000);
    uVar5 = uVar14 - uVar6;
    if (uVar14 < uVar6) {
      iVar8 = (uint)-uVar5 * (uVar7 & 0xffff);
      uVar14 = (ushort)iVar8;
      uVar14 = (uVar6 - (short)((uint)iVar8 >> 0x10)) - (ushort)CARRY2(uVar14,uVar14);
    }
    else {
      iVar8 = (uint)uVar5 * (uVar7 & 0xffff);
      uVar14 = (ushort)((uint)(iVar8 + CONCAT22(uVar6,(short)iVar8)) >> 0x10);
    }
  }
  else {
LAB_0a3c4a:
    DPP0 = 0x1c;
    uVar6 = ((short)pbVar11 - (short)pbVar3) * 2 + sVar4;
    if (uVar15 == 0) {
      return *(short *)((uint3)uVar6 + (uint3)uVar14 * 0x4000);
    }
    uVar12 = *(ushort *)((uint3)uVar6 + (uint3)uVar14 * 0x4000);
    uVar14 = *(ushort *)((uint3)(sVar9 + uVar6) + (uint3)uVar14 * 0x4000);
  }
  DPP0 = 0x1c;
  uVar13 = uVar14 - uVar12;
  if (uVar14 < uVar12) {
    uVar14 = (ushort)((uint)-uVar13 * (uint)uVar15);
    return (uVar12 - (short)((uint)-uVar13 * (uint)uVar15 >> 0x10)) - (ushort)CARRY2(uVar14,uVar14);
  }
LAB_0a3c72:
  DPP0 = 0x1c;
  return (short)((uint)uVar13 * (uint)uVar15 + CONCAT22(uVar12,(short)((uint)uVar13 * (uint)uVar15))
                >> 0x10);
}


/* ---- disassembly ----
0a3b5c  mov r10,[r12]
0a3b5e  mov r2,[r12+#0x4]
0a3b62  mov r3,[r12+#0x8]
0a3b66  mov r5,[r12+#0x6]
0a3b6a  mov r11,[r12+#0xa]
0a3b6e  mov r12,[r12+#0x2]
0a3b72  mov 0xfe00,r5
0a3b76  mov r4,r13
0a3b78  movb RL1,[r2]
0a3b7a  movbz r1,RL1
0a3b7c  add r1,r2
0a3b7e  add r2,#0x1
0a3b80  cmpb RL4,[r1]
0a3b82  jmpr cc_NC,0x0a3bac
0a3b84  cmpb RL4,[r2]
0a3b86  jmpr cc_ULE,0x0a3baa
0a3b88  LAB_0a3b88: sub r1,#0x1
0a3b8a  cmpb RL4,[r1]
0a3b8c  jmpr cc_C,0x0a3b88
0a3b8e  jmpr cc_EQ,0x0a3bac
0a3b90  subb RL4,[r1]
0a3b92  movbz 0xfe0c,RL4
0a3b96  mov 0xfe0e,#0x0
0a3b9a  movb RL4,[r1+#0x1]
0a3b9e  subb RL4,[r1]
0a3ba0  movbz r4,RL4
0a3ba2  divlu r4
0a3ba4  mov r13,0xfe0e
0a3ba8  jmpr cc_UC,0x0a3bae
0a3baa  LAB_0a3baa: mov r1,r2
0a3bac  LAB_0a3bac: xor r13,r13
0a3bae  LAB_0a3bae: mov 0xfe00,r11
0a3bb2  sub r1,r2
0a3bb4  movb RL5,[r3]
0a3bb6  movbz r15,RL5
0a3bb8  add r15,r15
0a3bba  mulu r1,r15
0a3bbc  add r10,0xfe0e
0a3bc0  movbz r1,RL5
0a3bc2  add r1,r3
0a3bc4  add r3,#0x1
0a3bc6  mov r5,r14
0a3bc8  cmpb RL5,[r1]
0a3bca  jmpr cc_NC,0x0a3c4a
0a3bcc  cmpb RL5,[r3]
0a3bce  jmpr cc_ULE,0x0a3c48
0a3bd0  LAB_0a3bd0: sub r1,#0x1
0a3bd2  cmpb RL5,[r1]
0a3bd4  jmpr cc_C,0x0a3bd0
0a3bd6  jmpr cc_EQ,0x0a3c4a
0a3bd8  subb RL5,[r1]
0a3bda  movbz 0xfe0c,RL5
0a3bde  mov 0xfe0e,#0x0
0a3be2  movb RL5,[r1+#0x1]
0a3be6  subb RL5,[r1]
0a3be8  movbz r5,RL5
0a3bea  divlu r5
0a3bec  mov r14,0xfe0e
0a3bf0  mov 0xfe00,#0x1c
0a3bf4  sub r1,r3
0a3bf6  add r1,r1
0a3bf8  add r1,r10
0a3bfa  extp r12, #0x3
0a3bfc  mov r4,[r1]
0a3bfe  mov r5,[r1+#0x2]
0a3c02  sub r5,r4
0a3c04  jmpr cc_NC,0x0a3c14
0a3c06  neg r5
0a3c08  mulu r5,r14
0a3c0a  add 0xfe0e,0xfe0e
0a3c0e  subc r4,0xfe0c
0a3c12  jmpr cc_UC,0x0a3c1e
0a3c14  LAB_0a3c14: mulu r5,r14
0a3c16  add 0xfe0e,0xfe0e
0a3c1a  addc r4,0xfe0c
0a3c1e  LAB_0a3c1e: or r13,r13
0a3c20  jmpr cc_EQ,0x0a3c72
0a3c22  add r1,r15
0a3c24  extp r12, #0x2
0a3c26  mov r5,[r1+]
0a3c28  mov r2,[r1]
0a3c2a  sub r2,r5
0a3c2c  jmpr cc_NC,0x0a3c3c
0a3c2e  neg r2
0a3c30  mulu r2,r14
0a3c32  add 0xfe0e,0xfe0e
0a3c36  subc r5,0xfe0c
0a3c3a  jmpr cc_UC,0x0a3c60
0a3c3c  LAB_0a3c3c: mulu r2,r14
0a3c3e  add 0xfe0e,0xfe0e
0a3c42  addc r5,0xfe0c
0a3c46  jmpr cc_UC,0x0a3c60
0a3c48  LAB_0a3c48: mov r1,r3
0a3c4a  LAB_0a3c4a: mov 0xfe00,#0x1c
0a3c4e  sub r1,r3
0a3c50  add r1,r1
0a3c52  add r1,r10
0a3c54  or r13,r13
0a3c56  jmpr cc_EQ,0x0a3c7e
0a3c58  add r15,r1
0a3c5a  extp r12, #0x2
0a3c5c  mov r4,[r1]
0a3c5e  mov r5,[r15]
0a3c60  LAB_0a3c60: sub r5,r4
0a3c62  jmpr cc_NC,0x0a3c72
0a3c64  neg r5
0a3c66  mulu r5,r13
0a3c68  add 0xfe0e,0xfe0e
0a3c6c  subc r4,0xfe0c
0a3c70  rets
0a3c72  LAB_0a3c72: mulu r5,r13
0a3c74  add 0xfe0e,0xfe0e
0a3c78  addc r4,0xfe0c
0a3c7c  rets
0a3c7e  LAB_0a3c7e: extp r12, #0x1
0a3c80  mov r4,[r1]
0a3c82  rets
*/
