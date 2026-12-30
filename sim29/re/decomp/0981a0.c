// lib_map2d_u8_x16y16 @ 0981a0  (296 bytes)

/* 2D map via DPP1 descriptor R12 {data,x,y}: u8 data, u16 x (R13), u16 y (R14); bilinear rounded */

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
  
  psVar2 = *(short **)((uint3)(param_1 + 4 & 0x3fff) + 0xf0000);
  uVar15 = *(ushort *)((uint3)(param_1 + 8 & 0x3fff) + 0xf0000);
  uVar3 = *(ushort *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000);
  DPP0 = *(undefined2 *)((uint3)(param_1 + 6 & 0x3fff) + 0xf0000);
  puVar12 = (ushort *)(psVar2 + 1);
  puVar5 = (ushort *)((short)psVar2 + *psVar2 + *psVar2);
  puVar10 = puVar5;
  if ((param_2 < *puVar5) && (puVar10 = puVar12, param_2 != *puVar12 && *puVar12 <= param_2)) {
    do {
      puVar11 = puVar5;
      puVar10 = puVar11 + -1;
      puVar5 = puVar10;
    } while (param_2 < *puVar10);
    if (param_2 == *puVar10) goto LAB_0981ea;
    uVar16 = (ushort)(((uint)(param_2 - *puVar10) << 0x10) /
                     (uint)(*(short *)((uint3)((ushort)puVar11 & 0x3fff) + 0xf0000) - *puVar10));
  }
  else {
LAB_0981ea:
    uVar16 = 0;
  }
  DPP0 = *(undefined2 *)((uint3)(param_1 + 10 & 0x3fff) + 0xf0000);
  sVar1 = *(short *)((uint3)(uVar15 & 0x3fff) + 0xf0000);
  sVar6 = *(short *)((uint3)(param_1 & 0x3fff) + 0xf0000) +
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
              (uint)(*(short *)((uint3)((ushort)puVar11 & 0x3fff) + 0xf0000) - *puVar5);
      DPP0 = 0x3c;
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
      goto LAB_0982a4;
    }
  }
  DPP0 = 0x3c;
  uVar15 = ((ushort)((short)puVar12 - (short)puVar10) >> 1) + sVar6;
  if (uVar16 == 0) {
    return (ushort)*(byte *)((uint3)uVar15 + (uint3)uVar3 * 0x4000);
  }
  uVar13 = (ushort)*(byte *)((uint3)uVar15 + (uint3)uVar3 * 0x4000);
  uVar15 = (ushort)*(byte *)((uint3)(sVar1 + uVar15) + (uint3)uVar3 * 0x4000);
LAB_0982a4:
  if (uVar13 <= uVar15) {
    iVar9 = (uint)(uVar15 - uVar13) * (uint)uVar16;
    return (ushort)((uint)(iVar9 + CONCAT22(uVar13,(short)iVar9)) >> 0x10);
  }
  iVar9 = (uint)-(uVar15 - uVar13) * (uint)uVar16;
  uVar15 = (ushort)iVar9;
  return (uVar13 - (short)((uint)iVar9 >> 0x10)) - (ushort)CARRY2(uVar15,uVar15);
}


/* ---- disassembly ----
0981a0  mov r10,[r12]
0981a2  mov r2,[r12+#0x4]
0981a6  mov r3,[r12+#0x8]
0981aa  mov r5,[r12+#0x6]
0981ae  mov r11,[r12+#0xa]
0981b2  mov r12,[r12+#0x2]
0981b6  mov 0xfe00,r5
0981ba  mov r1,r2
0981bc  add r1,[r2]
0981be  add r1,[r2+]
0981c0  cmp r13,[r1]
0981c2  jmpr cc_NC,0x0981ea
0981c4  cmp r13,[r2]
0981c6  jmpr cc_ULE,0x0981e8
0981c8  LAB_0981c8: sub r1,#0x2
0981ca  cmp r13,[r1]
0981cc  jmpr cc_C,0x0981c8
0981ce  jmpr cc_EQ,0x0981ea
0981d0  sub r13,[r1]
0981d2  mov 0xfe0c,r13
0981d6  mov 0xfe0e,#0x0
0981da  mov r4,[r1+#0x2]
0981de  sub r4,[r1]
0981e0  divlu r4
0981e2  mov r13,0xfe0e
0981e6  jmpr cc_UC,0x0981ec
0981e8  LAB_0981e8: mov r1,r2
0981ea  LAB_0981ea: xor r13,r13
0981ec  LAB_0981ec: mov 0xfe00,r11
0981f0  sub r1,r2
0981f2  shr r1,#0x1
0981f4  mov r15,[r3]
0981f6  mulu r1,r15
0981f8  add r10,0xfe0e
0981fc  mov r1,r15
0981fe  add r1,r1
098200  add r1,r3
098202  add r3,#0x2
098204  cmp r14,[r1]
098206  jmpr cc_NC,0x09828a
098208  cmp r14,[r3]
09820a  jmpr cc_ULE,0x098288
09820c  LAB_09820c: sub r1,#0x2
09820e  cmp r14,[r1]
098210  jmpr cc_C,0x09820c
098212  jmpr cc_EQ,0x09828a
098214  sub r14,[r1]
098216  mov 0xfe0c,r14
09821a  mov 0xfe0e,#0x0
09821e  mov r5,[r1+#0x2]
098222  sub r5,[r1]
098224  divlu r5
098226  mov r14,0xfe0e
09822a  mov 0xfe00,#0x3c
09822e  sub r1,r3
098230  shr r1,#0x1
098232  add r1,r10
098234  extp r12, #0x3
098236  movb RL4,[r1]
098238  movb RL5,[r1+#0x1]
09823c  movbz r4,RL4
09823e  movbz r5,RL5
098240  sub r5,r4
098242  jmpr cc_NC,0x098252
098244  neg r5
098246  mulu r5,r14
098248  add 0xfe0e,0xfe0e
09824c  subc r4,0xfe0c
098250  jmpr cc_UC,0x09825c
098252  LAB_098252: mulu r5,r14
098254  add 0xfe0e,0xfe0e
098258  addc r4,0xfe0c
09825c  LAB_09825c: or r13,r13
09825e  jmpr cc_EQ,0x0982c0
098260  add r1,r15
098262  extp r12, #0x3
098264  movb RL5,[r1+]
098266  movb RL2,[r1]
098268  movbz r2,RL2
09826a  sub r2,r5
09826c  jmpr cc_NC,0x09827c
09826e  neg r2
098270  mulu r2,r14
098272  add 0xfe0e,0xfe0e
098276  subc r5,0xfe0c
09827a  jmpr cc_UC,0x0982a4
09827c  LAB_09827c: mulu r2,r14
09827e  add 0xfe0e,0xfe0e
098282  addc r5,0xfe0c
098286  jmpr cc_UC,0x0982a4
098288  LAB_098288: mov r1,r3
09828a  LAB_09828a: mov 0xfe00,#0x3c
09828e  sub r1,r3
098290  shr r1,#0x1
098292  add r1,r10
098294  or r13,r13
098296  jmpr cc_EQ,0x0982c2
098298  add r15,r1
09829a  extp r12, #0x2
09829c  movb RL4,[r1]
09829e  movb RL5,[r15]
0982a0  movbz r4,RL4
0982a2  movbz r5,RL5
0982a4  LAB_0982a4: sub r5,r4
0982a6  jmpr cc_NC,0x0982b6
0982a8  neg r5
0982aa  mulu r5,r13
0982ac  add 0xfe0e,0xfe0e
0982b0  subc r4,0xfe0c
0982b4  rets
0982b6  LAB_0982b6: mulu r5,r13
0982b8  add 0xfe0e,0xfe0e
0982bc  addc r4,0xfe0c
0982c0  LAB_0982c0: rets
0982c2  LAB_0982c2: extp r12, #0x1
0982c4  movb RL4,[r1]
0982c6  rets
*/
