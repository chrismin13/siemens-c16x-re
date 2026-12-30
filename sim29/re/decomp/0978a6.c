// lib_map2d_u8_x8y8 @ 0978a6  (292 bytes)

/* 2D map via DPP1 descriptor R12 {data,x,y}: u8 data, u8 x (RL13), u8 y (RL14); bilinear rounded */

short lib_map2d_u8_x8y8(ushort param_1,ushort param_2,undefined2 param_3)

{
  byte *pbVar1;
  byte *pbVar2;
  short sVar3;
  ushort uVar4;
  uint uVar5;
  int iVar6;
  byte *pbVar7;
  byte *pbVar8;
  byte bVar9;
  undefined1 uVar11;
  ushort uVar10;
  ushort uVar12;
  ushort uVar13;
  ushort uVar14;
  ushort uVar15;
  
  uVar15 = *(ushort *)((uint3)(param_1 + 4 & 0x3fff) + 0xf0000);
  uVar13 = *(ushort *)((uint3)(param_1 + 8 & 0x3fff) + 0xf0000);
  uVar14 = *(ushort *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000);
  DPP0 = *(undefined2 *)((uint3)(param_1 + 6 & 0x3fff) + 0xf0000);
  pbVar1 = (byte *)(*(byte *)((uint3)(uVar15 & 0x3fff) + 0xf0000) + uVar15);
  pbVar2 = (byte *)(uVar15 + 1);
  bVar9 = (byte)param_2;
  pbVar8 = pbVar1;
  if ((bVar9 < *pbVar1) && (pbVar8 = pbVar2, bVar9 != *pbVar2 && *pbVar2 <= bVar9)) {
    do {
      pbVar7 = pbVar1;
      pbVar8 = pbVar7 + -1;
      pbVar1 = pbVar8;
    } while (bVar9 < *pbVar8);
    if (bVar9 == *pbVar8) goto LAB_0978f6;
    param_2 = (ushort)(byte)(*(char *)((uint3)((ushort)pbVar7 & 0x3fff) + 0xf0000) - *pbVar8);
    uVar15 = (ushort)(((uint)(byte)(bVar9 - *pbVar8) << 0x10) / (uint)param_2);
  }
  else {
LAB_0978f6:
    uVar15 = 0;
  }
  DPP0 = *(undefined2 *)((uint3)(param_1 + 10 & 0x3fff) + 0xf0000);
  uVar4 = (ushort)*(byte *)((uint3)(uVar13 & 0x3fff) + 0xf0000);
  sVar3 = *(short *)((uint3)(param_1 & 0x3fff) + 0xf0000) + ((short)pbVar8 - (short)pbVar2) * uVar4;
  pbVar2 = (byte *)(uVar4 + uVar13);
  pbVar1 = (byte *)(uVar13 + 1);
  bVar9 = (byte)param_3;
  uVar11 = (undefined1)(param_2 >> 8);
  pbVar8 = pbVar2;
  if ((bVar9 < *pbVar2) && (pbVar8 = pbVar1, bVar9 != *pbVar1 && *pbVar1 <= bVar9)) {
    do {
      pbVar7 = pbVar2;
      pbVar2 = pbVar7 + -1;
    } while (bVar9 < *pbVar2);
    pbVar8 = pbVar2;
    if (bVar9 == *pbVar2) goto LAB_097992;
    uVar5 = ((uint)(byte)(bVar9 - *pbVar2) << 0x10) /
            (uint)(byte)(*(char *)((uint3)((ushort)pbVar7 & 0x3fff) + 0xf0000) - *pbVar2);
    DPP0 = 0x3c;
    pbVar2 = pbVar2 + (sVar3 - (short)pbVar1);
    uVar10 = CONCAT11(uVar11,*(undefined1 *)(ZEXT23(pbVar2) + (uint3)uVar14 * 0x4000));
    uVar12 = (ushort)*(byte *)(ZEXT23(pbVar2 + 1) + (uint3)uVar14 * 0x4000);
    uVar13 = uVar12 - uVar10;
    if (uVar12 < uVar10) {
      uVar13 = -uVar13;
      iVar6 = (uint)uVar13 * (uVar5 & 0xffff);
      uVar12 = (ushort)iVar6;
      uVar10 = (uVar10 - (short)((uint)iVar6 >> 0x10)) - (ushort)CARRY2(uVar12,uVar12);
    }
    else {
      iVar6 = (uint)uVar13 * (uVar5 & 0xffff);
      uVar10 = (ushort)((uint)(iVar6 + CONCAT22(uVar10,(short)iVar6)) >> 0x10);
    }
    if (uVar15 == 0) goto LAB_0979b8;
    uVar12 = CONCAT11((char)(uVar13 >> 8),
                      *(undefined1 *)(ZEXT23(pbVar2 + uVar4) + (uint3)uVar14 * 0x4000));
    uVar14 = (ushort)*(byte *)(ZEXT23(pbVar2 + uVar4 + 1) + (uint3)uVar14 * 0x4000);
    uVar13 = uVar14 - uVar12;
    if (uVar14 < uVar12) {
      iVar6 = (uint)-uVar13 * (uVar5 & 0xffff);
      uVar13 = (ushort)iVar6;
      uVar14 = (uVar12 - (short)((uint)iVar6 >> 0x10)) - (ushort)CARRY2(uVar13,uVar13);
    }
    else {
      iVar6 = (uint)uVar13 * (uVar5 & 0xffff);
      uVar14 = (ushort)((uint)(iVar6 + CONCAT22(uVar12,(short)iVar6)) >> 0x10);
    }
  }
  else {
LAB_097992:
    DPP0 = 0x3c;
    pbVar8 = pbVar8 + (sVar3 - (short)pbVar1);
    if (uVar15 == 0) {
      return CONCAT11(uVar11,*(undefined1 *)(ZEXT23(pbVar8) + (uint3)uVar14 * 0x4000));
    }
    uVar10 = CONCAT11(uVar11,*(undefined1 *)(ZEXT23(pbVar8) + (uint3)uVar14 * 0x4000));
    uVar14 = CONCAT11((char)((ushort)param_3 >> 8),
                      *(undefined1 *)(ZEXT23(pbVar8 + uVar4) + (uint3)uVar14 * 0x4000));
  }
  uVar13 = uVar14 - uVar10;
  if (uVar14 < uVar10) {
    uVar14 = (ushort)((uint)-uVar13 * (uint)uVar15);
    return (uVar10 - (short)((uint)-uVar13 * (uint)uVar15 >> 0x10)) - (ushort)CARRY2(uVar14,uVar14);
  }
LAB_0979b8:
  return (short)((uint)uVar13 * (uint)uVar15 + CONCAT22(uVar10,(short)((uint)uVar13 * (uint)uVar15))
                >> 0x10);
}


/* ---- disassembly ----
0978a6  mov r10,[r12]
0978a8  mov r2,[r12+#0x4]
0978ac  mov r3,[r12+#0x8]
0978b0  mov r5,[r12+#0x6]
0978b4  mov r11,[r12+#0xa]
0978b8  mov r12,[r12+#0x2]
0978bc  mov 0xfe00,r5
0978c0  mov r4,r13
0978c2  movb RL1,[r2]
0978c4  movbz r1,RL1
0978c6  add r1,r2
0978c8  add r2,#0x1
0978ca  cmpb RL4,[r1]
0978cc  jmpr cc_NC,0x0978f6
0978ce  cmpb RL4,[r2]
0978d0  jmpr cc_ULE,0x0978f4
0978d2  LAB_0978d2: sub r1,#0x1
0978d4  cmpb RL4,[r1]
0978d6  jmpr cc_C,0x0978d2
0978d8  jmpr cc_EQ,0x0978f6
0978da  subb RL4,[r1]
0978dc  movbz 0xfe0c,RL4
0978e0  mov 0xfe0e,#0x0
0978e4  movb RL4,[r1+#0x1]
0978e8  subb RL4,[r1]
0978ea  movbz r4,RL4
0978ec  divlu r4
0978ee  mov r13,0xfe0e
0978f2  jmpr cc_UC,0x0978f8
0978f4  LAB_0978f4: mov r1,r2
0978f6  LAB_0978f6: xor r13,r13
0978f8  LAB_0978f8: mov 0xfe00,r11
0978fc  sub r1,r2
0978fe  movb RL5,[r3]
097900  movbz r15,RL5
097902  mulu r1,r15
097904  add r10,0xfe0e
097908  mov r5,r14
09790a  mov r1,r15
09790c  add r1,r3
09790e  add r3,#0x1
097910  cmpb RL5,[r1]
097912  jmpr cc_NC,0x097992
097914  cmpb RL5,[r3]
097916  jmpr cc_ULE,0x097990
097918  LAB_097918: sub r1,#0x1
09791a  cmpb RL5,[r1]
09791c  jmpr cc_C,0x097918
09791e  jmpr cc_EQ,0x097992
097920  subb RL5,[r1]
097922  movbz 0xfe0c,RL5
097926  mov 0xfe0e,#0x0
09792a  movb RL5,[r1+#0x1]
09792e  subb RL5,[r1]
097930  movbz r5,RL5
097932  divlu r5
097934  mov r14,0xfe0e
097938  mov 0xfe00,#0x3c
09793c  sub r1,r3
09793e  add r1,r10
097940  extp r12, #0x3
097942  movb RL4,[r1]
097944  movb RL5,[r1+#0x1]
097948  sub r5,r4
09794a  jmpr cc_NC,0x09795a
09794c  neg r5
09794e  mulu r5,r14
097950  add 0xfe0e,0xfe0e
097954  subc r4,0xfe0c
097958  jmpr cc_UC,0x097964
09795a  LAB_09795a: mulu r5,r14
09795c  add 0xfe0e,0xfe0e
097960  addc r4,0xfe0c
097964  LAB_097964: or r13,r13
097966  jmpr cc_EQ,0x0979b8
097968  add r1,r15
09796a  extp r12, #0x2
09796c  movb RL5,[r1+]
09796e  movb RL2,[r1]
097970  movbz r2,RL2
097972  sub r2,r5
097974  jmpr cc_NC,0x097984
097976  neg r2
097978  mulu r2,r14
09797a  add 0xfe0e,0xfe0e
09797e  subc r5,0xfe0c
097982  jmpr cc_UC,0x0979a6
097984  LAB_097984: mulu r2,r14
097986  add 0xfe0e,0xfe0e
09798a  addc r5,0xfe0c
09798e  jmpr cc_UC,0x0979a6
097990  LAB_097990: mov r1,r3
097992  LAB_097992: mov 0xfe00,#0x3c
097996  sub r1,r3
097998  add r1,r10
09799a  or r13,r13
09799c  jmpr cc_EQ,0x0979c4
09799e  add r15,r1
0979a0  extp r12, #0x2
0979a2  movb RL4,[r1]
0979a4  movb RL5,[r15]
0979a6  LAB_0979a6: sub r5,r4
0979a8  jmpr cc_NC,0x0979b8
0979aa  neg r5
0979ac  mulu r5,r13
0979ae  add 0xfe0e,0xfe0e
0979b2  subc r4,0xfe0c
0979b6  rets
0979b8  LAB_0979b8: mulu r5,r13
0979ba  add 0xfe0e,0xfe0e
0979be  addc r4,0xfe0c
0979c2  rets
0979c4  LAB_0979c4: extp r12, #0x1
0979c6  movb RL4,[r1]
0979c8  rets
*/
