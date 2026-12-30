// lib_map1d_u8_x16 @ 098116  (138 bytes)

/* 1D map via DPP1 descriptor R12 {data,x}: u8 data, u16 x (R13); linear interp rounded */

ushort lib_map1d_u8_x16(ushort param_1,ushort param_2)

{
  ushort uVar1;
  short *psVar2;
  ushort uVar3;
  byte bVar4;
  ushort uVar5;
  uint uVar6;
  int iVar7;
  ushort *puVar8;
  ushort *puVar9;
  ushort *puVar10;
  
  uVar1 = *(ushort *)((uint3)(param_1 & 0x3fff) + 0xf0000);
  psVar2 = *(short **)((uint3)(param_1 + 4 & 0x3fff) + 0xf0000);
  uVar3 = *(ushort *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000);
  DPP0 = *(undefined2 *)((uint3)(param_1 + 6 & 0x3fff) + 0xf0000);
  puVar10 = (ushort *)(psVar2 + 1);
  puVar9 = (ushort *)((short)psVar2 + *psVar2 + *psVar2);
  if (param_2 < *puVar9) {
    if (param_2 == *puVar10 || param_2 < *puVar10) {
      DPP0 = 0x3c;
      return (ushort)*(byte *)((uint3)uVar1 + (uint3)uVar3 * 0x4000);
    }
    do {
      puVar8 = puVar9;
      puVar9 = puVar8 + -1;
    } while (param_2 < *puVar9);
    if (param_2 != *puVar9) {
      uVar6 = ((uint)(param_2 - *puVar9) << 0x10) /
              (uint)(*(short *)((uint3)((ushort)puVar8 & 0x3fff) + 0xf0000) - *puVar9);
      DPP0 = 0x3c;
      uVar1 = ((ushort)((short)puVar9 - (short)puVar10) >> 1) + uVar1;
      bVar4 = *(byte *)((uint3)uVar1 + (uint3)uVar3 * 0x4000);
      uVar5 = (ushort)bVar4;
      uVar3 = (ushort)*(byte *)((uint3)(uVar1 + 1) + (uint3)uVar3 * 0x4000);
      uVar1 = uVar3 - uVar5;
      if (uVar3 < uVar5) {
        iVar7 = (uint)-uVar1 * (uVar6 & 0xffff);
        uVar1 = (ushort)iVar7;
        return (uVar5 - (short)((uint)iVar7 >> 0x10)) - (ushort)CARRY2(uVar1,uVar1);
      }
      iVar7 = (uint)uVar1 * (uVar6 & 0xffff);
      return (ushort)(iVar7 + (uint)CONCAT12(bVar4,(short)iVar7) >> 0x10);
    }
  }
  DPP0 = 0x3c;
  return (ushort)*(byte *)((uint3)(((ushort)((short)puVar9 - (short)puVar10) >> 1) + uVar1) +
                          (uint3)uVar3 * 0x4000);
}


/* ---- disassembly ----
098116  mov r10,[r12]
098118  mov r2,[r12+#0x4]
09811c  mov r5,[r12+#0x6]
098120  mov r12,[r12+#0x2]
098124  mov 0xfe00,r5
098128  mov r1,r2
09812a  add r1,[r2]
09812c  add r1,[r2+]
09812e  cmp r13,[r1]
098130  jmpr cc_NC,0x098190
098132  cmp r13,[r2]
098134  jmpr cc_ULE,0x098186
098136  LAB_098136: sub r1,#0x2
098138  cmp r13,[r1]
09813a  jmpr cc_C,0x098136
09813c  jmpr cc_EQ,0x098190
09813e  sub r13,[r1]
098140  mov 0xfe0c,r13
098144  xor 0xfe0e,0xfe0e
098148  mov r4,[r1+#0x2]
09814c  sub r4,[r1]
09814e  divlu r4
098150  mov r13,0xfe0e
098154  mov 0xfe00,#0x3c
098158  sub r1,r2
09815a  shr r1,#0x1
09815c  add r1,r10
09815e  extp r12, #0x2
098160  movb RL4,[r1+]
098162  movb RL5,[r1]
098164  movbz r4,RL4
098166  movbz r5,RL5
098168  sub r5,r4
09816a  jmpr cc_NC,0x09817a
09816c  neg r5
09816e  mulu r5,r13
098170  add 0xfe0e,0xfe0e
098174  subc r4,0xfe0c
098178  rets
09817a  LAB_09817a: mulu r5,r13
09817c  add 0xfe0e,0xfe0e
098180  addc r4,0xfe0c
098184  rets
098186  LAB_098186: extp r12, #0x1
098188  movb RL4,[r10]
09818a  mov 0xfe00,#0x3c
09818e  rets
098190  LAB_098190: sub r1,r2
098192  shr r1,#0x1
098194  add r1,r10
098196  extp r12, #0x1
098198  movb RL4,[r1]
09819a  mov 0xfe00,#0x3c
09819e  rets
*/
