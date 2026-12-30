// lib_map1d_u16_x8 @ 09808a  (140 bytes)

/* 1D map via DPP1 descriptor R12 {data,x}: u16 data, u8 x (RL13); linear interp rounded */

short lib_map1d_u16_x8(ushort param_1,byte param_2)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  byte *pbVar4;
  ushort uVar5;
  int iVar6;
  byte *pbVar7;
  byte *pbVar8;
  
  uVar1 = *(ushort *)((uint3)(param_1 & 0x3fff) + 0xf0000);
  uVar2 = *(ushort *)((uint3)(param_1 + 4 & 0x3fff) + 0xf0000);
  uVar3 = *(ushort *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000);
  DPP0 = *(undefined2 *)((uint3)(param_1 + 6 & 0x3fff) + 0xf0000);
  pbVar8 = (byte *)(*(byte *)((uint3)(uVar2 & 0x3fff) + 0xf0000) + uVar2);
  pbVar4 = (byte *)(uVar2 + 1);
  if (param_2 < *pbVar8) {
    if (param_2 == *pbVar4 || param_2 < *pbVar4) {
      DPP0 = 0x3c;
      return *(short *)((uint3)uVar1 + (uint3)uVar3 * 0x4000);
    }
    do {
      pbVar7 = pbVar8;
      pbVar8 = pbVar7 + -1;
    } while (param_2 < *pbVar8);
    if (param_2 != *pbVar8) {
      uVar5 = (ushort)(((uint3)(byte)(param_2 - *pbVar8) << 0x10) /
                      (uint3)(byte)(*(char *)((uint3)((ushort)pbVar7 & 0x3fff) + 0xf0000) - *pbVar8)
                      );
      DPP0 = 0x3c;
      uVar1 = ((short)pbVar8 - (short)pbVar4) * 2 + uVar1;
      uVar2 = *(ushort *)((uint3)uVar1 + (uint3)uVar3 * 0x4000);
      uVar1 = *(ushort *)((uint3)(uVar1 + 2) + (uint3)uVar3 * 0x4000);
      uVar3 = uVar1 - uVar2;
      if (uVar1 < uVar2) {
        iVar6 = (uint)-uVar3 * (uint)uVar5;
        uVar1 = (ushort)iVar6;
        return (uVar2 - (short)((uint)iVar6 >> 0x10)) - (ushort)CARRY2(uVar1,uVar1);
      }
      iVar6 = (uint)uVar3 * (uint)uVar5;
      return (short)((uint)(iVar6 + CONCAT22(uVar2,(short)iVar6)) >> 0x10);
    }
  }
  DPP0 = 0x3c;
  return *(short *)((uint3)(((short)pbVar8 - (short)pbVar4) * 2 + uVar1) + (uint3)uVar3 * 0x4000);
}


/* ---- disassembly ----
09808a  mov r10,[r12]
09808c  mov r2,[r12+#0x4]
098090  mov r5,[r12+#0x6]
098094  mov r12,[r12+#0x2]
098098  mov 0xfe00,r5
09809c  mov r4,r13
09809e  movb RL1,[r2]
0980a0  movbz r1,RL1
0980a2  add r1,r2
0980a4  add r2,#0x1
0980a6  cmpb RL4,[r1]
0980a8  jmpr cc_NC,0x098106
0980aa  cmpb RL4,[r2]
0980ac  jmpr cc_ULE,0x0980fc
0980ae  LAB_0980ae: sub r1,#0x1
0980b0  cmpb RL4,[r1]
0980b2  jmpr cc_C,0x0980ae
0980b4  jmpr cc_EQ,0x098106
0980b6  subb RL4,[r1]
0980b8  movbz 0xfe0c,RL4
0980bc  xor 0xfe0e,0xfe0e
0980c0  movb RL4,[r1+#0x1]
0980c4  subb RL4,[r1]
0980c6  movbz r4,RL4
0980c8  divlu r4
0980ca  mov r13,0xfe0e
0980ce  mov 0xfe00,#0x3c
0980d2  sub r1,r2
0980d4  shl r1,#0x1
0980d6  add r1,r10
0980d8  extp r12, #0x2
0980da  mov r4,[r1+]
0980dc  mov r5,[r1]
0980de  sub r5,r4
0980e0  jmpr cc_NC,0x0980f0
0980e2  neg r5
0980e4  mulu r5,r13
0980e6  add 0xfe0e,0xfe0e
0980ea  subc r4,0xfe0c
0980ee  rets
0980f0  LAB_0980f0: mulu r5,r13
0980f2  add 0xfe0e,0xfe0e
0980f6  addc r4,0xfe0c
0980fa  rets
0980fc  LAB_0980fc: extp r12, #0x1
0980fe  mov r4,[r10]
098100  mov 0xfe00,#0x3c
098104  rets
098106  LAB_098106: sub r1,r2
098108  shl r1,#0x1
09810a  add r1,r10
09810c  extp r12, #0x1
09810e  mov r4,[r1]
098110  mov 0xfe00,#0x3c
098114  rets
*/
