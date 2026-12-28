// lib_map1d_u8_x8 @ 0a349a  (138 bytes)

/* 1D map via descriptor R12 {data,x}: byte data, byte axis, x=RL13; linear interp rounded; u8 in
   RL4 */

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
  
  uVar1 = *(ushort *)((uint3)(param_1 & 0x3fff) + 0x70000);
  uVar2 = *(ushort *)((uint3)(param_1 + 4 & 0x3fff) + 0x70000);
  uVar3 = *(ushort *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000);
  pbVar9 = (byte *)(*(byte *)((uint3)(uVar2 & 0x3fff) + 0x70000) + uVar2);
  pbVar5 = (byte *)(uVar2 + 1);
  if (param_2 < *pbVar9) {
    if (param_2 == *pbVar5 || param_2 < *pbVar5) {
      DPP0 = 0x1c;
      return (ushort)*(byte *)((uint3)uVar1 + (uint3)uVar3 * 0x4000);
    }
    do {
      pbVar8 = pbVar9;
      pbVar9 = pbVar8 + -1;
    } while (param_2 < *pbVar9);
    if (param_2 != *pbVar9) {
      uVar6 = (ushort)(((uint3)(byte)(param_2 - *pbVar9) << 0x10) /
                      (uint3)(byte)(*(char *)((uint3)((ushort)pbVar8 & 0x3fff) + 0x70000) - *pbVar9)
                      );
      DPP0 = 0x1c;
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
  DPP0 = 0x1c;
  return (ushort)*(byte *)(ZEXT23(pbVar9 + (uVar1 - (short)pbVar5)) + (uint3)uVar3 * 0x4000);
}


/* ---- disassembly ----
0a349a  mov r10,[r12]
0a349c  mov r2,[r12+#0x4]
0a34a0  mov r5,[r12+#0x6]
0a34a4  mov r12,[r12+#0x2]
0a34a8  mov 0xfe00,r5
0a34ac  mov r4,r13
0a34ae  movb RL1,[r2]
0a34b0  movbz r1,RL1
0a34b2  add r1,r2
0a34b4  add r2,#0x1
0a34b6  cmpb RL4,[r1]
0a34b8  jmpr cc_NC,0x0a3516
0a34ba  cmpb RL4,[r2]
0a34bc  jmpr cc_ULE,0x0a350c
0a34be  LAB_0a34be: sub r1,#0x1
0a34c0  cmpb RL4,[r1]
0a34c2  jmpr cc_C,0x0a34be
0a34c4  jmpr cc_EQ,0x0a3516
0a34c6  subb RL4,[r1]
0a34c8  movbz 0xfe0c,RL4
0a34cc  xor 0xfe0e,0xfe0e
0a34d0  movb RL4,[r1+#0x1]
0a34d4  subb RL4,[r1]
0a34d6  movbz r4,RL4
0a34d8  divlu r4
0a34da  mov r13,0xfe0e
0a34de  mov 0xfe00,#0x1c
0a34e2  sub r1,r2
0a34e4  add r1,r10
0a34e6  extp r12, #0x2
0a34e8  movb RL4,[r1+]
0a34ea  movb RL5,[r1]
0a34ec  movbz r5,RL5
0a34ee  sub r5,r4
0a34f0  jmpr cc_NC,0x0a3500
0a34f2  neg r5
0a34f4  mulu r5,r13
0a34f6  add 0xfe0e,0xfe0e
0a34fa  subc r4,0xfe0c
0a34fe  rets
0a3500  LAB_0a3500: mulu r5,r13
0a3502  add 0xfe0e,0xfe0e
0a3506  addc r4,0xfe0c
0a350a  rets
0a350c  LAB_0a350c: extp r12, #0x1
0a350e  movb RL4,[r10]
0a3510  mov 0xfe00,#0x1c
0a3514  rets
0a3516  LAB_0a3516: sub r1,r2
0a3518  add r1,r10
0a351a  extp r12, #0x1
0a351c  movb RL4,[r1]
0a351e  mov 0xfe00,#0x1c
0a3522  rets
*/
