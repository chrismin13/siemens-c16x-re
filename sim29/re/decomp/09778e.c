// lib_map2d_u16_x16y16 @ 09778e  (280 bytes)

/* 2D map via DPP1 descriptor R12 {data,x,y}: u16 data, u16 x (R13), u16 y (R14); bilinear rounded
    */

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
  
  psVar2 = *(short **)((uint3)(param_1 + 4 & 0x3fff) + 0xf0000);
  uVar14 = *(ushort *)((uint3)(param_1 + 8 & 0x3fff) + 0xf0000);
  uVar3 = *(ushort *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000);
  DPP0 = *(undefined2 *)((uint3)(param_1 + 6 & 0x3fff) + 0xf0000);
  puVar12 = (ushort *)(psVar2 + 1);
  puVar4 = (ushort *)((short)psVar2 + *psVar2 + *psVar2);
  puVar10 = puVar4;
  if ((param_2 < *puVar4) && (puVar10 = puVar12, param_2 != *puVar12 && *puVar12 <= param_2)) {
    do {
      puVar11 = puVar4;
      puVar10 = puVar11 + -1;
      puVar4 = puVar10;
    } while (param_2 < *puVar10);
    if (param_2 == *puVar10) goto LAB_0977d8;
    uVar15 = (ushort)(((uint)(param_2 - *puVar10) << 0x10) /
                     (uint)(*(short *)((uint3)((ushort)puVar11 & 0x3fff) + 0xf0000) - *puVar10));
  }
  else {
LAB_0977d8:
    uVar15 = 0;
  }
  DPP0 = *(undefined2 *)((uint3)(param_1 + 10 & 0x3fff) + 0xf0000);
  sVar1 = *(short *)((uint3)(uVar14 & 0x3fff) + 0xf0000);
  sVar5 = *(short *)((uint3)(param_1 & 0x3fff) + 0xf0000) +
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
              (uint)(*(short *)((uint3)((ushort)puVar11 & 0x3fff) + 0xf0000) - *puVar4);
      DPP0 = 0x3c;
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
      goto LAB_097882;
    }
  }
  DPP0 = 0x3c;
  uVar14 = (short)puVar12 + (sVar5 - (short)puVar10);
  if (uVar15 == 0) {
    return *(ushort *)((uint3)uVar14 + (uint3)uVar3 * 0x4000);
  }
  uVar13 = *(ushort *)((uint3)uVar14 + (uint3)uVar3 * 0x4000);
  uVar14 = *(ushort *)((uint3)(sVar1 + uVar14) + (uint3)uVar3 * 0x4000);
LAB_097882:
  if (uVar13 <= uVar14) {
    iVar9 = (uint)(uVar14 - uVar13) * (uint)uVar15;
    return (ushort)((uint)(iVar9 + CONCAT22(uVar13,(short)iVar9)) >> 0x10);
  }
  iVar9 = (uint)-(uVar14 - uVar13) * (uint)uVar15;
  uVar14 = (ushort)iVar9;
  return (uVar13 - (short)((uint)iVar9 >> 0x10)) - (ushort)CARRY2(uVar14,uVar14);
}


/* ---- disassembly ----
09778e  mov r10,[r12]
097790  mov r2,[r12+#0x4]
097794  mov r3,[r12+#0x8]
097798  mov r5,[r12+#0x6]
09779c  mov r11,[r12+#0xa]
0977a0  mov r12,[r12+#0x2]
0977a4  mov 0xfe00,r5
0977a8  mov r1,r2
0977aa  add r1,[r2]
0977ac  add r1,[r2+]
0977ae  cmp r13,[r1]
0977b0  jmpr cc_NC,0x0977d8
0977b2  cmp r13,[r2]
0977b4  jmpr cc_ULE,0x0977d6
0977b6  LAB_0977b6: sub r1,#0x2
0977b8  cmp r13,[r1]
0977ba  jmpr cc_C,0x0977b6
0977bc  jmpr cc_EQ,0x0977d8
0977be  sub r13,[r1]
0977c0  mov 0xfe0c,r13
0977c4  mov 0xfe0e,#0x0
0977c8  mov r4,[r1+#0x2]
0977cc  sub r4,[r1]
0977ce  divlu r4
0977d0  mov r13,0xfe0e
0977d4  jmpr cc_UC,0x0977da
0977d6  LAB_0977d6: mov r1,r2
0977d8  LAB_0977d8: xor r13,r13
0977da  LAB_0977da: mov 0xfe00,r11
0977de  sub r1,r2
0977e0  mov r15,[r3]
0977e2  mulu r1,r15
0977e4  add r10,0xfe0e
0977e8  add r15,r15
0977ea  mov r1,r15
0977ec  add r1,r3
0977ee  add r3,#0x2
0977f0  cmp r14,[r1]
0977f2  jmpr cc_NC,0x09786e
0977f4  cmp r14,[r3]
0977f6  jmpr cc_ULE,0x09786c
0977f8  LAB_0977f8: sub r1,#0x2
0977fa  cmp r14,[r1]
0977fc  jmpr cc_C,0x0977f8
0977fe  jmpr cc_EQ,0x09786e
097800  sub r14,[r1]
097802  mov 0xfe0c,r14
097806  mov 0xfe0e,#0x0
09780a  mov r5,[r1+#0x2]
09780e  sub r5,[r1]
097810  divlu r5
097812  mov r14,0xfe0e
097816  mov 0xfe00,#0x3c
09781a  sub r1,r3
09781c  add r1,r10
09781e  extp r12, #0x3
097820  mov r4,[r1]
097822  mov r5,[r1+#0x2]
097826  sub r5,r4
097828  jmpr cc_NC,0x097838
09782a  neg r5
09782c  mulu r5,r14
09782e  add 0xfe0e,0xfe0e
097832  subc r4,0xfe0c
097836  jmpr cc_UC,0x097842
097838  LAB_097838: mulu r5,r14
09783a  add 0xfe0e,0xfe0e
09783e  addc r4,0xfe0c
097842  LAB_097842: or r13,r13
097844  jmpr cc_EQ,0x09789e
097846  add r1,r15
097848  extp r12, #0x2
09784a  mov r5,[r1+]
09784c  mov r2,[r1]
09784e  sub r2,r5
097850  jmpr cc_NC,0x097860
097852  neg r2
097854  mulu r2,r14
097856  add 0xfe0e,0xfe0e
09785a  subc r5,0xfe0c
09785e  jmpr cc_UC,0x097882
097860  LAB_097860: mulu r2,r14
097862  add 0xfe0e,0xfe0e
097866  addc r5,0xfe0c
09786a  jmpr cc_UC,0x097882
09786c  LAB_09786c: mov r1,r3
09786e  LAB_09786e: mov 0xfe00,#0x3c
097872  sub r1,r3
097874  add r1,r10
097876  or r13,r13
097878  jmpr cc_EQ,0x0978a0
09787a  add r15,r1
09787c  extp r12, #0x2
09787e  mov r4,[r1]
097880  mov r5,[r15]
097882  LAB_097882: sub r5,r4
097884  jmpr cc_NC,0x097894
097886  neg r5
097888  mulu r5,r13
09788a  add 0xfe0e,0xfe0e
09788e  subc r4,0xfe0c
097892  rets
097894  LAB_097894: mulu r5,r13
097896  add 0xfe0e,0xfe0e
09789a  addc r4,0xfe0c
09789e  LAB_09789e: rets
0978a0  LAB_0978a0: extp r12, #0x1
0978a2  mov r4,[r1]
0978a4  rets
*/
