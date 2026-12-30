// lib_map2d_u8_x16y8 @ 097f66  (292 bytes)

/* 2D map via DPP1 descriptor R12 {data,x,y}: u8 data, u16 x (R13), u8 y (RL14); bilinear rounded */

ushort lib_map2d_u8_x16y8(ushort param_1,ushort param_2,undefined2 param_3)

{
  short *psVar1;
  ushort uVar2;
  ushort *puVar3;
  short sVar4;
  byte *pbVar5;
  byte *pbVar6;
  uint uVar7;
  int iVar8;
  ushort *puVar9;
  ushort *puVar10;
  byte *pbVar11;
  byte *pbVar12;
  ushort *puVar13;
  ushort uVar14;
  byte bVar15;
  ushort uVar16;
  ushort uVar17;
  ushort uVar18;
  ushort uVar19;
  
  psVar1 = *(short **)((uint3)(param_1 + 4 & 0x3fff) + 0xf0000);
  uVar14 = *(ushort *)((uint3)(param_1 + 8 & 0x3fff) + 0xf0000);
  uVar2 = *(ushort *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000);
  DPP0 = *(undefined2 *)((uint3)(param_1 + 6 & 0x3fff) + 0xf0000);
  puVar13 = (ushort *)(psVar1 + 1);
  puVar3 = (ushort *)((short)psVar1 + *psVar1 + *psVar1);
  puVar10 = puVar3;
  if ((param_2 < *puVar3) && (puVar10 = puVar13, param_2 != *puVar13 && *puVar13 <= param_2)) {
    do {
      puVar9 = puVar3;
      puVar10 = puVar9 + -1;
      puVar3 = puVar10;
    } while (param_2 < *puVar10);
    if (param_2 == *puVar10) goto LAB_097fb0;
    uVar19 = (ushort)(((uint)(param_2 - *puVar10) << 0x10) /
                     (uint)(*(short *)((uint3)((ushort)puVar9 & 0x3fff) + 0xf0000) - *puVar10));
  }
  else {
LAB_097fb0:
    uVar19 = 0;
  }
  DPP0 = *(undefined2 *)((uint3)(param_1 + 10 & 0x3fff) + 0xf0000);
  uVar18 = (ushort)*(byte *)((uint3)(uVar14 & 0x3fff) + 0xf0000);
  sVar4 = *(short *)((uint3)(param_1 & 0x3fff) + 0xf0000) +
          ((ushort)((short)puVar10 - (short)puVar13) >> 1) * uVar18;
  pbVar5 = (byte *)(uVar18 + uVar14);
  pbVar6 = (byte *)(uVar14 + 1);
  bVar15 = (byte)param_3;
  pbVar12 = pbVar5;
  if ((bVar15 < *pbVar5) && (pbVar12 = pbVar6, bVar15 != *pbVar6 && *pbVar6 <= bVar15)) {
    do {
      pbVar11 = pbVar5;
      pbVar5 = pbVar11 + -1;
    } while (bVar15 < *pbVar5);
    pbVar12 = pbVar5;
    if (bVar15 != *pbVar5) {
      uVar7 = ((uint)(byte)(bVar15 - *pbVar5) << 0x10) /
              (uint)(byte)(*(char *)((uint3)((ushort)pbVar11 & 0x3fff) + 0xf0000) - *pbVar5);
      DPP0 = 0x3c;
      pbVar5 = pbVar5 + (sVar4 - (short)pbVar6);
      bVar15 = *(byte *)(ZEXT23(pbVar5) + (uint3)uVar2 * 0x4000);
      uVar16 = (ushort)*(byte *)(ZEXT23(pbVar5 + 1) + (uint3)uVar2 * 0x4000);
      uVar14 = (ushort)bVar15;
      uVar17 = uVar16 - uVar14;
      if (uVar16 < uVar14) {
        uVar17 = -uVar17;
        iVar8 = (uint)uVar17 * (uVar7 & 0xffff);
        uVar16 = (ushort)iVar8;
        uVar14 = (uVar14 - (short)((uint)iVar8 >> 0x10)) - (ushort)CARRY2(uVar16,uVar16);
      }
      else {
        iVar8 = (uint)uVar17 * (uVar7 & 0xffff);
        uVar14 = (ushort)(iVar8 + (uint)CONCAT12(bVar15,(short)iVar8) >> 0x10);
      }
      if (uVar19 == 0) {
        return uVar14;
      }
      uVar17 = CONCAT11((char)(uVar17 >> 8),
                        *(undefined1 *)(ZEXT23(pbVar5 + uVar18) + (uint3)uVar2 * 0x4000));
      uVar18 = (ushort)*(byte *)(ZEXT23(pbVar5 + uVar18 + 1) + (uint3)uVar2 * 0x4000);
      uVar2 = uVar18 - uVar17;
      if (uVar18 < uVar17) {
        iVar8 = (uint)-uVar2 * (uVar7 & 0xffff);
        uVar2 = (ushort)iVar8;
        uVar18 = (uVar17 - (short)((uint)iVar8 >> 0x10)) - (ushort)CARRY2(uVar2,uVar2);
      }
      else {
        iVar8 = (uint)uVar2 * (uVar7 & 0xffff);
        uVar18 = (ushort)((uint)(iVar8 + CONCAT22(uVar17,(short)iVar8)) >> 0x10);
      }
      goto LAB_098066;
    }
  }
  DPP0 = 0x3c;
  pbVar12 = pbVar12 + (sVar4 - (short)pbVar6);
  if (uVar19 == 0) {
    return (ushort)*(byte *)(ZEXT23(pbVar12) + (uint3)uVar2 * 0x4000);
  }
  uVar18 = CONCAT11((char)((ushort)param_3 >> 8),
                    *(undefined1 *)(ZEXT23(pbVar12 + uVar18) + (uint3)uVar2 * 0x4000));
  uVar14 = (ushort)*(byte *)(ZEXT23(pbVar12) + (uint3)uVar2 * 0x4000);
LAB_098066:
  if (uVar14 <= uVar18) {
    iVar8 = (uint)(uVar18 - uVar14) * (uint)uVar19;
    return (ushort)((uint)(iVar8 + CONCAT22(uVar14,(short)iVar8)) >> 0x10);
  }
  iVar8 = (uint)-(uVar18 - uVar14) * (uint)uVar19;
  uVar2 = (ushort)iVar8;
  return (uVar14 - (short)((uint)iVar8 >> 0x10)) - (ushort)CARRY2(uVar2,uVar2);
}


/* ---- disassembly ----
097f66  mov r10,[r12]
097f68  mov r2,[r12+#0x4]
097f6c  mov r3,[r12+#0x8]
097f70  mov r5,[r12+#0x6]
097f74  mov r11,[r12+#0xa]
097f78  mov r12,[r12+#0x2]
097f7c  mov 0xfe00,r5
097f80  mov r1,r2
097f82  add r1,[r2]
097f84  add r1,[r2+]
097f86  cmp r13,[r1]
097f88  jmpr cc_NC,0x097fb0
097f8a  cmp r13,[r2]
097f8c  jmpr cc_ULE,0x097fae
097f8e  LAB_097f8e: sub r1,#0x2
097f90  cmp r13,[r1]
097f92  jmpr cc_C,0x097f8e
097f94  jmpr cc_EQ,0x097fb0
097f96  sub r13,[r1]
097f98  mov 0xfe0c,r13
097f9c  mov 0xfe0e,#0x0
097fa0  mov r4,[r1+#0x2]
097fa4  sub r4,[r1]
097fa6  divlu r4
097fa8  mov r13,0xfe0e
097fac  jmpr cc_UC,0x097fb2
097fae  LAB_097fae: mov r1,r2
097fb0  LAB_097fb0: xor r13,r13
097fb2  LAB_097fb2: mov 0xfe00,r11
097fb6  sub r1,r2
097fb8  shr r1,#0x1
097fba  movb RL5,[r3]
097fbc  movbz r15,RL5
097fbe  mulu r1,r15
097fc0  add r10,0xfe0e
097fc4  mov r5,r14
097fc6  mov r1,r15
097fc8  add r1,r3
097fca  add r3,#0x1
097fcc  cmpb RL5,[r1]
097fce  jmpr cc_NC,0x098050
097fd0  cmpb RL5,[r3]
097fd2  jmpr cc_ULE,0x09804e
097fd4  LAB_097fd4: sub r1,#0x1
097fd6  cmpb RL5,[r1]
097fd8  jmpr cc_C,0x097fd4
097fda  jmpr cc_EQ,0x098050
097fdc  subb RL5,[r1]
097fde  movbz 0xfe0c,RL5
097fe2  mov 0xfe0e,#0x0
097fe6  movb RL5,[r1+#0x1]
097fea  subb RL5,[r1]
097fec  movbz r5,RL5
097fee  divlu r5
097ff0  mov r14,0xfe0e
097ff4  mov 0xfe00,#0x3c
097ff8  sub r1,r3
097ffa  add r1,r10
097ffc  extp r12, #0x3
097ffe  movb RL4,[r1]
098000  movb RL5,[r1+#0x1]
098004  movbz r4,RL4
098006  sub r5,r4
098008  jmpr cc_NC,0x098018
09800a  neg r5
09800c  mulu r5,r14
09800e  add 0xfe0e,0xfe0e
098012  subc r4,0xfe0c
098016  jmpr cc_UC,0x098022
098018  LAB_098018: mulu r5,r14
09801a  add 0xfe0e,0xfe0e
09801e  addc r4,0xfe0c
098022  LAB_098022: or r13,r13
098024  jmpr cc_EQ,0x098082
098026  add r1,r15
098028  extp r12, #0x2
09802a  movb RL5,[r1+]
09802c  movb RL2,[r1]
09802e  movbz r2,RL2
098030  sub r2,r5
098032  jmpr cc_NC,0x098042
098034  neg r2
098036  mulu r2,r14
098038  add 0xfe0e,0xfe0e
09803c  subc r5,0xfe0c
098040  jmpr cc_UC,0x098066
098042  LAB_098042: mulu r2,r14
098044  add 0xfe0e,0xfe0e
098048  addc r5,0xfe0c
09804c  jmpr cc_UC,0x098066
09804e  LAB_09804e: mov r1,r3
098050  LAB_098050: mov 0xfe00,#0x3c
098054  sub r1,r3
098056  add r1,r10
098058  or r13,r13
09805a  jmpr cc_EQ,0x098084
09805c  add r15,r1
09805e  extp r12, #0x2
098060  movb RL4,[r1]
098062  movb RL5,[r15]
098064  movbz r4,RL4
098066  LAB_098066: sub r5,r4
098068  jmpr cc_NC,0x098078
09806a  neg r5
09806c  mulu r5,r13
09806e  add 0xfe0e,0xfe0e
098072  subc r4,0xfe0c
098076  rets
098078  LAB_098078: mulu r5,r13
09807a  add 0xfe0e,0xfe0e
09807e  addc r4,0xfe0c
098082  LAB_098082: rets
098084  LAB_098084: extp r12, #0x1
098086  movb RL4,[r1]
098088  rets
*/
