// lib_map1d_u8_x8 @ 0979ca  (138 bytes)

/* 1D map via DPP1 descriptor R12 {data,x}: u8 data, u8 x (RL13); linear interp rounded */

ushort lib_map1d_u8_x8(ushort param_1,byte param_2)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  byte bVar4;
  byte *pbVar5;
  ushort uVar6;
  int iVar7;
  byte *pbVar8;
  byte *pbVar9;
  ushort uVar10;
  
  uVar1 = *(ushort *)((uint3)(param_1 & 0x3fff) + 0xf0000);
  uVar2 = *(ushort *)((uint3)(param_1 + 4 & 0x3fff) + 0xf0000);
  uVar3 = *(ushort *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000);
  DPP0 = *(undefined2 *)((uint3)(param_1 + 6 & 0x3fff) + 0xf0000);
  pbVar9 = (byte *)(*(byte *)((uint3)(uVar2 & 0x3fff) + 0xf0000) + uVar2);
  pbVar5 = (byte *)(uVar2 + 1);
  if (param_2 < *pbVar9) {
    if (param_2 == *pbVar5 || param_2 < *pbVar5) {
      DPP0 = 0x3c;
      return (ushort)*(byte *)((uint3)uVar1 + (uint3)uVar3 * 0x4000);
    }
    do {
      pbVar8 = pbVar9;
      pbVar9 = pbVar8 + -1;
    } while (param_2 < *pbVar9);
    if (param_2 != *pbVar9) {
      uVar6 = (ushort)(((uint3)(byte)(param_2 - *pbVar9) << 0x10) /
                      (uint3)(byte)(*(char *)((uint3)((ushort)pbVar8 & 0x3fff) + 0xf0000) - *pbVar9)
                      );
      DPP0 = 0x3c;
      bVar4 = *(byte *)(ZEXT23(pbVar9 + (uVar1 - (short)pbVar5)) + (uint3)uVar3 * 0x4000);
      uVar10 = (ushort)bVar4;
      uVar2 = (ushort)*(byte *)(ZEXT23(pbVar9 + (uVar1 - (short)pbVar5) + 1) + (uint3)uVar3 * 0x4000
                               );
      uVar1 = uVar2 - uVar10;
      if (uVar2 < uVar10) {
        iVar7 = (uint)-uVar1 * (uint)uVar6;
        uVar1 = (ushort)iVar7;
        return (uVar10 - (short)((uint)iVar7 >> 0x10)) - (ushort)CARRY2(uVar1,uVar1);
      }
      iVar7 = (uint)uVar1 * (uint)uVar6;
      return (ushort)(iVar7 + (uint)CONCAT12(bVar4,(short)iVar7) >> 0x10);
    }
  }
  DPP0 = 0x3c;
  return (ushort)*(byte *)(ZEXT23(pbVar9 + (uVar1 - (short)pbVar5)) + (uint3)uVar3 * 0x4000);
}


/* ---- disassembly ----
0979ca  mov r10,[r12]
0979cc  mov r2,[r12+#0x4]
0979d0  mov r5,[r12+#0x6]
0979d4  mov r12,[r12+#0x2]
0979d8  mov 0xfe00,r5
0979dc  mov r4,r13
0979de  movb RL1,[r2]
0979e0  movbz r1,RL1
0979e2  add r1,r2
0979e4  add r2,#0x1
0979e6  cmpb RL4,[r1]
0979e8  jmpr cc_NC,0x097a46
0979ea  cmpb RL4,[r2]
0979ec  jmpr cc_ULE,0x097a3c
0979ee  LAB_0979ee: sub r1,#0x1
0979f0  cmpb RL4,[r1]
0979f2  jmpr cc_C,0x0979ee
0979f4  jmpr cc_EQ,0x097a46
0979f6  subb RL4,[r1]
0979f8  movbz 0xfe0c,RL4
0979fc  xor 0xfe0e,0xfe0e
097a00  movb RL4,[r1+#0x1]
097a04  subb RL4,[r1]
097a06  movbz r4,RL4
097a08  divlu r4
097a0a  mov r13,0xfe0e
097a0e  mov 0xfe00,#0x3c
097a12  sub r1,r2
097a14  add r1,r10
097a16  extp r12, #0x2
097a18  movb RL4,[r1+]
097a1a  movb RL5,[r1]
097a1c  movbz r5,RL5
097a1e  sub r5,r4
097a20  jmpr cc_NC,0x097a30
097a22  neg r5
097a24  mulu r5,r13
097a26  add 0xfe0e,0xfe0e
097a2a  subc r4,0xfe0c
097a2e  rets
097a30  LAB_097a30: mulu r5,r13
097a32  add 0xfe0e,0xfe0e
097a36  addc r4,0xfe0c
097a3a  rets
097a3c  LAB_097a3c: extp r12, #0x1
097a3e  movb RL4,[r10]
097a40  mov 0xfe00,#0x3c
097a44  rets
097a46  LAB_097a46: sub r1,r2
097a48  add r1,r10
097a4a  extp r12, #0x1
097a4c  movb RL4,[r1]
097a4e  mov 0xfe00,#0x3c
097a52  rets
*/
