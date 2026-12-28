// lib_map2d_u16_x16y16 @ 0a3ec4  (280 bytes)

/* 2D map: word data, word x axis (R13), word y axis (R14); bilinear */

ushort lib_map2d_u16_x16y16(ushort param_1,ushort param_2,ushort param_3)

{
  short sVar1;
  short *psVar2;
  ushort uVar3;
  ushort *puVar4;
  short sVar5;
  ushort uVar6;
  ushort uVar7;
  uint uVar8;
  int iVar9;
  ushort *puVar10;
  ushort *puVar11;
  ushort *puVar12;
  ushort uVar13;
  ushort uVar14;
  ushort uVar15;
  
  psVar2 = *(short **)((uint3)(param_1 + 4 & 0x3fff) + 0x70000);
  uVar14 = *(ushort *)((uint3)(param_1 + 8 & 0x3fff) + 0x70000);
  uVar3 = *(ushort *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000);
  puVar12 = (ushort *)(psVar2 + 1);
  puVar4 = (ushort *)((short)psVar2 + *psVar2 + *psVar2);
  puVar10 = puVar4;
  if ((param_2 < *puVar4) && (puVar10 = puVar12, param_2 != *puVar12 && *puVar12 <= param_2)) {
    do {
      puVar11 = puVar4;
      puVar10 = puVar11 + -1;
      puVar4 = puVar10;
    } while (param_2 < *puVar10);
    if (param_2 == *puVar10) goto LAB_0a3f0e;
    uVar15 = (ushort)(((uint)(param_2 - *puVar10) << 0x10) /
                     (uint)(*(short *)((uint3)((ushort)puVar11 & 0x3fff) + 0x70000) - *puVar10));
  }
  else {
LAB_0a3f0e:
    uVar15 = 0;
  }
  sVar1 = *(short *)((uint3)(uVar14 & 0x3fff) + 0x70000);
  sVar5 = *(short *)((uint3)(param_1 & 0x3fff) + 0x70000) +
          ((short)puVar10 - (short)puVar12) * sVar1;
  sVar1 = sVar1 * 2;
  puVar4 = (ushort *)(sVar1 + uVar14);
  puVar10 = (ushort *)(uVar14 + 2);
  puVar12 = puVar4;
  if ((param_3 < *puVar4) && (puVar12 = puVar10, param_3 != *puVar10 && *puVar10 <= param_3)) {
    do {
      puVar11 = puVar4;
      puVar4 = puVar11 + -1;
    } while (param_3 < *puVar4);
    puVar12 = puVar4;
    if (param_3 != *puVar4) {
      uVar8 = ((uint)(param_3 - *puVar4) << 0x10) /
              (uint)(*(short *)((uint3)((ushort)puVar11 & 0x3fff) + 0x70000) - *puVar4);
      uVar6 = (short)puVar4 + (sVar5 - (short)puVar10);
      uVar14 = *(ushort *)((uint3)uVar6 + (uint3)uVar3 * 0x4000);
      uVar13 = *(ushort *)((uint3)(uVar6 + 2) + (uint3)uVar3 * 0x4000);
      uVar7 = uVar13 - uVar14;
      if (uVar13 < uVar14) {
        iVar9 = (uint)-uVar7 * (uVar8 & 0xffff);
        uVar13 = (ushort)iVar9;
        uVar13 = (uVar14 - (short)((uint)iVar9 >> 0x10)) - (ushort)CARRY2(uVar13,uVar13);
      }
      else {
        iVar9 = (uint)uVar7 * (uVar8 & 0xffff);
        uVar13 = (ushort)((uint)(iVar9 + CONCAT22(uVar14,(short)iVar9)) >> 0x10);
      }
      if (uVar15 == 0) {
        DPP0 = 0x1c;
        return uVar13;
      }
      uVar7 = *(ushort *)((uint3)(uVar6 + sVar1) + (uint3)uVar3 * 0x4000);
      uVar14 = *(ushort *)((uint3)(uVar6 + sVar1 + 2) + (uint3)uVar3 * 0x4000);
      uVar3 = uVar14 - uVar7;
      if (uVar14 < uVar7) {
        iVar9 = (uint)-uVar3 * (uVar8 & 0xffff);
        uVar14 = (ushort)iVar9;
        uVar14 = (uVar7 - (short)((uint)iVar9 >> 0x10)) - (ushort)CARRY2(uVar14,uVar14);
      }
      else {
        iVar9 = (uint)uVar3 * (uVar8 & 0xffff);
        uVar14 = (ushort)((uint)(iVar9 + CONCAT22(uVar7,(short)iVar9)) >> 0x10);
      }
      goto LAB_0a3fb8;
    }
  }
  DPP0 = 0x1c;
  uVar14 = (short)puVar12 + (sVar5 - (short)puVar10);
  if (uVar15 == 0) {
    return *(ushort *)((uint3)uVar14 + (uint3)uVar3 * 0x4000);
  }
  uVar13 = *(ushort *)((uint3)uVar14 + (uint3)uVar3 * 0x4000);
  uVar14 = *(ushort *)((uint3)(sVar1 + uVar14) + (uint3)uVar3 * 0x4000);
LAB_0a3fb8:
  DPP0 = 0x1c;
  if (uVar13 <= uVar14) {
    iVar9 = (uint)(uVar14 - uVar13) * (uint)uVar15;
    DPP0 = 0x1c;
    return (ushort)((uint)(iVar9 + CONCAT22(uVar13,(short)iVar9)) >> 0x10);
  }
  iVar9 = (uint)-(uVar14 - uVar13) * (uint)uVar15;
  uVar14 = (ushort)iVar9;
  return (uVar13 - (short)((uint)iVar9 >> 0x10)) - (ushort)CARRY2(uVar14,uVar14);
}


/* ---- disassembly ----
0a3ec4  mov r10,[r12]
0a3ec6  mov r2,[r12+#0x4]
0a3eca  mov r3,[r12+#0x8]
0a3ece  mov r5,[r12+#0x6]
0a3ed2  mov r11,[r12+#0xa]
0a3ed6  mov r12,[r12+#0x2]
0a3eda  mov 0xfe00,r5
0a3ede  mov r1,r2
0a3ee0  add r1,[r2]
0a3ee2  add r1,[r2+]
0a3ee4  cmp r13,[r1]
0a3ee6  jmpr cc_NC,0x0a3f0e
0a3ee8  cmp r13,[r2]
0a3eea  jmpr cc_ULE,0x0a3f0c
0a3eec  LAB_0a3eec: sub r1,#0x2
0a3eee  cmp r13,[r1]
0a3ef0  jmpr cc_C,0x0a3eec
0a3ef2  jmpr cc_EQ,0x0a3f0e
0a3ef4  sub r13,[r1]
0a3ef6  mov 0xfe0c,r13
0a3efa  mov 0xfe0e,#0x0
0a3efe  mov r4,[r1+#0x2]
0a3f02  sub r4,[r1]
0a3f04  divlu r4
0a3f06  mov r13,0xfe0e
0a3f0a  jmpr cc_UC,0x0a3f10
0a3f0c  LAB_0a3f0c: mov r1,r2
0a3f0e  LAB_0a3f0e: xor r13,r13
0a3f10  LAB_0a3f10: mov 0xfe00,r11
0a3f14  sub r1,r2
0a3f16  mov r15,[r3]
0a3f18  mulu r1,r15
0a3f1a  add r10,0xfe0e
0a3f1e  add r15,r15
0a3f20  mov r1,r15
0a3f22  add r1,r3
0a3f24  add r3,#0x2
0a3f26  cmp r14,[r1]
0a3f28  jmpr cc_NC,0x0a3fa4
0a3f2a  cmp r14,[r3]
0a3f2c  jmpr cc_ULE,0x0a3fa2
0a3f2e  LAB_0a3f2e: sub r1,#0x2
0a3f30  cmp r14,[r1]
0a3f32  jmpr cc_C,0x0a3f2e
0a3f34  jmpr cc_EQ,0x0a3fa4
0a3f36  sub r14,[r1]
0a3f38  mov 0xfe0c,r14
0a3f3c  mov 0xfe0e,#0x0
0a3f40  mov r5,[r1+#0x2]
0a3f44  sub r5,[r1]
0a3f46  divlu r5
0a3f48  mov r14,0xfe0e
0a3f4c  mov 0xfe00,#0x1c
0a3f50  sub r1,r3
0a3f52  add r1,r10
0a3f54  extp r12, #0x3
0a3f56  mov r4,[r1]
0a3f58  mov r5,[r1+#0x2]
0a3f5c  sub r5,r4
0a3f5e  jmpr cc_NC,0x0a3f6e
0a3f60  neg r5
0a3f62  mulu r5,r14
0a3f64  add 0xfe0e,0xfe0e
0a3f68  subc r4,0xfe0c
0a3f6c  jmpr cc_UC,0x0a3f78
0a3f6e  LAB_0a3f6e: mulu r5,r14
0a3f70  add 0xfe0e,0xfe0e
0a3f74  addc r4,0xfe0c
0a3f78  LAB_0a3f78: or r13,r13
0a3f7a  jmpr cc_EQ,0x0a3fd4
0a3f7c  add r1,r15
0a3f7e  extp r12, #0x2
0a3f80  mov r5,[r1+]
0a3f82  mov r2,[r1]
0a3f84  sub r2,r5
0a3f86  jmpr cc_NC,0x0a3f96
0a3f88  neg r2
0a3f8a  mulu r2,r14
0a3f8c  add 0xfe0e,0xfe0e
0a3f90  subc r5,0xfe0c
0a3f94  jmpr cc_UC,0x0a3fb8
0a3f96  LAB_0a3f96: mulu r2,r14
0a3f98  add 0xfe0e,0xfe0e
0a3f9c  addc r5,0xfe0c
0a3fa0  jmpr cc_UC,0x0a3fb8
0a3fa2  LAB_0a3fa2: mov r1,r3
0a3fa4  LAB_0a3fa4: mov 0xfe00,#0x1c
0a3fa8  sub r1,r3
0a3faa  add r1,r10
0a3fac  or r13,r13
0a3fae  jmpr cc_EQ,0x0a3fd6
0a3fb0  add r15,r1
0a3fb2  extp r12, #0x2
0a3fb4  mov r4,[r1]
0a3fb6  mov r5,[r15]
0a3fb8  LAB_0a3fb8: sub r5,r4
0a3fba  jmpr cc_NC,0x0a3fca
0a3fbc  neg r5
0a3fbe  mulu r5,r13
0a3fc0  add 0xfe0e,0xfe0e
0a3fc4  subc r4,0xfe0c
0a3fc8  rets
0a3fca  LAB_0a3fca: mulu r5,r13
0a3fcc  add 0xfe0e,0xfe0e
0a3fd0  addc r4,0xfe0c
0a3fd4  LAB_0a3fd4: rets
0a3fd6  LAB_0a3fd6: extp r12, #0x1
0a3fd8  mov r4,[r1]
0a3fda  rets
*/
