// lib_map2d_u16_x8y8 @ 097e3e  (296 bytes)

/* 2D map via DPP1 descriptor R12 {data,x,y}: u16 data, u8 x (RL13), u8 y (RL14); bilinear rounded
    */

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
  
  uVar15 = *(ushort *)((uint3)(param_1 + 4 & 0x3fff) + 0xf0000);
  uVar12 = *(ushort *)((uint3)(param_1 + 8 & 0x3fff) + 0xf0000);
  uVar14 = *(ushort *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000);
  DPP0 = *(undefined2 *)((uint3)(param_1 + 6 & 0x3fff) + 0xf0000);
  pbVar2 = (byte *)(*(byte *)((uint3)(uVar15 & 0x3fff) + 0xf0000) + uVar15);
  pbVar3 = (byte *)(uVar15 + 1);
  pbVar11 = pbVar2;
  if ((param_2 < *pbVar2) && (pbVar11 = pbVar3, param_2 != *pbVar3 && *pbVar3 <= param_2)) {
    do {
      pbVar10 = pbVar2;
      pbVar11 = pbVar10 + -1;
      pbVar2 = pbVar11;
    } while (param_2 < *pbVar11);
    if (param_2 == *pbVar11) goto LAB_097e8e;
    uVar15 = (ushort)(((uint)(byte)(param_2 - *pbVar11) << 0x10) /
                     (uint)(byte)(*(char *)((uint3)((ushort)pbVar10 & 0x3fff) + 0xf0000) - *pbVar11)
                     );
  }
  else {
LAB_097e8e:
    uVar15 = 0;
  }
  DPP0 = *(undefined2 *)((uint3)(param_1 + 10 & 0x3fff) + 0xf0000);
  bVar1 = *(byte *)((uint3)(uVar12 & 0x3fff) + 0xf0000);
  sVar9 = (ushort)bVar1 * 2;
  sVar4 = *(short *)((uint3)(param_1 & 0x3fff) + 0xf0000) + ((short)pbVar11 - (short)pbVar3) * sVar9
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
    if (param_3 == *pbVar2) goto LAB_097f2c;
    uVar7 = ((uint)(byte)(param_3 - *pbVar2) << 0x10) /
            (uint)(byte)(*(char *)((uint3)((ushort)pbVar10 & 0x3fff) + 0xf0000) - *pbVar2);
    DPP0 = 0x3c;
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
    if (uVar15 == 0) goto LAB_097f54;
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
LAB_097f2c:
    DPP0 = 0x3c;
    uVar6 = ((short)pbVar11 - (short)pbVar3) * 2 + sVar4;
    if (uVar15 == 0) {
      return *(short *)((uint3)uVar6 + (uint3)uVar14 * 0x4000);
    }
    uVar12 = *(ushort *)((uint3)uVar6 + (uint3)uVar14 * 0x4000);
    uVar14 = *(ushort *)((uint3)(sVar9 + uVar6) + (uint3)uVar14 * 0x4000);
  }
  uVar13 = uVar14 - uVar12;
  if (uVar14 < uVar12) {
    uVar14 = (ushort)((uint)-uVar13 * (uint)uVar15);
    return (uVar12 - (short)((uint)-uVar13 * (uint)uVar15 >> 0x10)) - (ushort)CARRY2(uVar14,uVar14);
  }
LAB_097f54:
  return (short)((uint)uVar13 * (uint)uVar15 + CONCAT22(uVar12,(short)((uint)uVar13 * (uint)uVar15))
                >> 0x10);
}


/* ---- disassembly ----
097e3e  mov r10,[r12]
097e40  mov r2,[r12+#0x4]
097e44  mov r3,[r12+#0x8]
097e48  mov r5,[r12+#0x6]
097e4c  mov r11,[r12+#0xa]
097e50  mov r12,[r12+#0x2]
097e54  mov 0xfe00,r5
097e58  mov r4,r13
097e5a  movb RL1,[r2]
097e5c  movbz r1,RL1
097e5e  add r1,r2
097e60  add r2,#0x1
097e62  cmpb RL4,[r1]
097e64  jmpr cc_NC,0x097e8e
097e66  cmpb RL4,[r2]
097e68  jmpr cc_ULE,0x097e8c
097e6a  LAB_097e6a: sub r1,#0x1
097e6c  cmpb RL4,[r1]
097e6e  jmpr cc_C,0x097e6a
097e70  jmpr cc_EQ,0x097e8e
097e72  subb RL4,[r1]
097e74  movbz 0xfe0c,RL4
097e78  mov 0xfe0e,#0x0
097e7c  movb RL4,[r1+#0x1]
097e80  subb RL4,[r1]
097e82  movbz r4,RL4
097e84  divlu r4
097e86  mov r13,0xfe0e
097e8a  jmpr cc_UC,0x097e90
097e8c  LAB_097e8c: mov r1,r2
097e8e  LAB_097e8e: xor r13,r13
097e90  LAB_097e90: mov 0xfe00,r11
097e94  sub r1,r2
097e96  movb RL5,[r3]
097e98  movbz r15,RL5
097e9a  add r15,r15
097e9c  mulu r1,r15
097e9e  add r10,0xfe0e
097ea2  movbz r1,RL5
097ea4  add r1,r3
097ea6  add r3,#0x1
097ea8  mov r5,r14
097eaa  cmpb RL5,[r1]
097eac  jmpr cc_NC,0x097f2c
097eae  cmpb RL5,[r3]
097eb0  jmpr cc_ULE,0x097f2a
097eb2  LAB_097eb2: sub r1,#0x1
097eb4  cmpb RL5,[r1]
097eb6  jmpr cc_C,0x097eb2
097eb8  jmpr cc_EQ,0x097f2c
097eba  subb RL5,[r1]
097ebc  movbz 0xfe0c,RL5
097ec0  mov 0xfe0e,#0x0
097ec4  movb RL5,[r1+#0x1]
097ec8  subb RL5,[r1]
097eca  movbz r5,RL5
097ecc  divlu r5
097ece  mov r14,0xfe0e
097ed2  mov 0xfe00,#0x3c
097ed6  sub r1,r3
097ed8  add r1,r1
097eda  add r1,r10
097edc  extp r12, #0x3
097ede  mov r4,[r1]
097ee0  mov r5,[r1+#0x2]
097ee4  sub r5,r4
097ee6  jmpr cc_NC,0x097ef6
097ee8  neg r5
097eea  mulu r5,r14
097eec  add 0xfe0e,0xfe0e
097ef0  subc r4,0xfe0c
097ef4  jmpr cc_UC,0x097f00
097ef6  LAB_097ef6: mulu r5,r14
097ef8  add 0xfe0e,0xfe0e
097efc  addc r4,0xfe0c
097f00  LAB_097f00: or r13,r13
097f02  jmpr cc_EQ,0x097f54
097f04  add r1,r15
097f06  extp r12, #0x2
097f08  mov r5,[r1+]
097f0a  mov r2,[r1]
097f0c  sub r2,r5
097f0e  jmpr cc_NC,0x097f1e
097f10  neg r2
097f12  mulu r2,r14
097f14  add 0xfe0e,0xfe0e
097f18  subc r5,0xfe0c
097f1c  jmpr cc_UC,0x097f42
097f1e  LAB_097f1e: mulu r2,r14
097f20  add 0xfe0e,0xfe0e
097f24  addc r5,0xfe0c
097f28  jmpr cc_UC,0x097f42
097f2a  LAB_097f2a: mov r1,r3
097f2c  LAB_097f2c: mov 0xfe00,#0x3c
097f30  sub r1,r3
097f32  add r1,r1
097f34  add r1,r10
097f36  or r13,r13
097f38  jmpr cc_EQ,0x097f60
097f3a  add r15,r1
097f3c  extp r12, #0x2
097f3e  mov r4,[r1]
097f40  mov r5,[r15]
097f42  LAB_097f42: sub r5,r4
097f44  jmpr cc_NC,0x097f54
097f46  neg r5
097f48  mulu r5,r13
097f4a  add 0xfe0e,0xfe0e
097f4e  subc r4,0xfe0c
097f52  rets
097f54  LAB_097f54: mulu r5,r13
097f56  add 0xfe0e,0xfe0e
097f5a  addc r4,0xfe0c
097f5e  rets
097f60  LAB_097f60: extp r12, #0x1
097f62  mov r4,[r1]
097f64  rets
*/
