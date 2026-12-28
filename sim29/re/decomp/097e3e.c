// FUN_097e3e @ 097e3e  (296 bytes)

short FUN_097e3e(ushort param_1,byte param_2,byte param_3)

{
  byte *pbVar1;
  byte *pbVar2;
  short sVar3;
  ushort uVar4;
  ushort uVar5;
  uint uVar6;
  int iVar7;
  short sVar8;
  byte *pbVar9;
  byte *pbVar10;
  ushort uVar11;
  ushort uVar12;
  ushort uVar13;
  ushort uVar14;
  
  uVar14 = *(ushort *)(uint3)(param_1 + 4);
  uVar11 = *(ushort *)(uint3)(param_1 + 8);
  uVar13 = *(ushort *)(uint3)(param_1 + 2);
  DPP0 = *(undefined2 *)(uint3)(param_1 + 6);
  pbVar1 = (byte *)(*(byte *)(uint3)uVar14 + uVar14);
  pbVar2 = (byte *)(uVar14 + 1);
  pbVar10 = pbVar1;
  if ((param_2 < *pbVar1) && (pbVar10 = pbVar2, param_2 != *pbVar2 && *pbVar2 <= param_2)) {
    do {
      pbVar9 = pbVar1;
      pbVar10 = pbVar9 + -1;
      pbVar1 = pbVar10;
    } while (param_2 < *pbVar10);
    if (param_2 == *pbVar10) goto LAB_097e8e;
    uVar14 = (ushort)(((uint)(byte)(param_2 - *pbVar10) << 0x10) /
                     (uint)(byte)(*(char *)ZEXT23(pbVar9) - *pbVar10));
  }
  else {
LAB_097e8e:
    uVar14 = 0;
  }
  DPP0 = *(undefined2 *)(uint3)(param_1 + 10);
  sVar8 = (ushort)*(byte *)(uint3)uVar11 * 2;
  sVar3 = *(short *)(uint3)param_1 + ((short)pbVar10 - (short)pbVar2) * sVar8;
  pbVar1 = (byte *)(*(byte *)(uint3)uVar11 + uVar11);
  pbVar2 = (byte *)(uVar11 + 1);
  pbVar10 = pbVar1;
  if ((param_3 < *pbVar1) && (pbVar10 = pbVar2, param_3 != *pbVar2 && *pbVar2 <= param_3)) {
    do {
      pbVar9 = pbVar1;
      pbVar1 = pbVar9 + -1;
    } while (param_3 < *pbVar1);
    pbVar10 = pbVar1;
    if (param_3 == *pbVar1) goto LAB_097f2c;
    uVar6 = ((uint)(byte)(param_3 - *pbVar1) << 0x10) /
            (uint)(byte)(*(char *)ZEXT23(pbVar9) - *pbVar1);
    DPP0 = 0x3c;
    uVar4 = ((short)pbVar1 - (short)pbVar2) * 2 + sVar3;
    uVar11 = *(ushort *)((uint3)uVar4 + (uint3)uVar13 * 0x4000);
    uVar5 = *(ushort *)((uint3)(uVar4 + 2) + (uint3)uVar13 * 0x4000);
    uVar12 = uVar5 - uVar11;
    if (uVar5 < uVar11) {
      uVar12 = -uVar12;
      iVar7 = (uint)uVar12 * (uVar6 & 0xffff);
      uVar5 = (ushort)iVar7;
      uVar11 = (uVar11 - (short)((uint)iVar7 >> 0x10)) - (ushort)CARRY2(uVar5,uVar5);
    }
    else {
      iVar7 = (uint)uVar12 * (uVar6 & 0xffff);
      uVar11 = (ushort)((uint)(iVar7 + CONCAT22(uVar11,(short)iVar7)) >> 0x10);
    }
    if (uVar14 == 0) goto LAB_097f54;
    uVar5 = *(ushort *)((uint3)(uVar4 + sVar8) + (uint3)uVar13 * 0x4000);
    uVar13 = *(ushort *)((uint3)(uVar4 + sVar8 + 2) + (uint3)uVar13 * 0x4000);
    uVar4 = uVar13 - uVar5;
    if (uVar13 < uVar5) {
      iVar7 = (uint)-uVar4 * (uVar6 & 0xffff);
      uVar13 = (ushort)iVar7;
      uVar13 = (uVar5 - (short)((uint)iVar7 >> 0x10)) - (ushort)CARRY2(uVar13,uVar13);
    }
    else {
      iVar7 = (uint)uVar4 * (uVar6 & 0xffff);
      uVar13 = (ushort)((uint)(iVar7 + CONCAT22(uVar5,(short)iVar7)) >> 0x10);
    }
  }
  else {
LAB_097f2c:
    DPP0 = 0x3c;
    uVar5 = ((short)pbVar10 - (short)pbVar2) * 2 + sVar3;
    if (uVar14 == 0) {
      return *(short *)((uint3)uVar5 + (uint3)uVar13 * 0x4000);
    }
    uVar11 = *(ushort *)((uint3)uVar5 + (uint3)uVar13 * 0x4000);
    uVar13 = *(ushort *)((uint3)(sVar8 + uVar5) + (uint3)uVar13 * 0x4000);
  }
  uVar12 = uVar13 - uVar11;
  if (uVar13 < uVar11) {
    uVar13 = (ushort)((uint)-uVar12 * (uint)uVar14);
    return (uVar11 - (short)((uint)-uVar12 * (uint)uVar14 >> 0x10)) - (ushort)CARRY2(uVar13,uVar13);
  }
LAB_097f54:
  return (short)((uint)uVar12 * (uint)uVar14 + CONCAT22(uVar11,(short)((uint)uVar12 * (uint)uVar14))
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
