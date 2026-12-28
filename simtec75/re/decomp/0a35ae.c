// lib_map1d_u16_x8 @ 0a35ae  (140 bytes)

/* 1D map: word data, byte axis, x=RL13; interp rounded; u16 */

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
  
  uVar1 = *(ushort *)((uint3)(param_1 & 0x3fff) + 0x70000);
  uVar2 = *(ushort *)((uint3)(param_1 + 4 & 0x3fff) + 0x70000);
  uVar3 = *(ushort *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000);
  pbVar8 = (byte *)(*(byte *)((uint3)(uVar2 & 0x3fff) + 0x70000) + uVar2);
  pbVar4 = (byte *)(uVar2 + 1);
  if (param_2 < *pbVar8) {
    if (param_2 == *pbVar4 || param_2 < *pbVar4) {
      DPP0 = 0x1c;
      return *(short *)((uint3)uVar1 + (uint3)uVar3 * 0x4000);
    }
    do {
      pbVar7 = pbVar8;
      pbVar8 = pbVar7 + -1;
    } while (param_2 < *pbVar8);
    if (param_2 != *pbVar8) {
      uVar5 = (ushort)(((uint3)(byte)(param_2 - *pbVar8) << 0x10) /
                      (uint3)(byte)(*(char *)((uint3)((ushort)pbVar7 & 0x3fff) + 0x70000) - *pbVar8)
                      );
      DPP0 = 0x1c;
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
  DPP0 = 0x1c;
  return *(short *)((uint3)(((short)pbVar8 - (short)pbVar4) * 2 + uVar1) + (uint3)uVar3 * 0x4000);
}


/* ---- disassembly ----
0a35ae  mov r10,[r12]
0a35b0  mov r2,[r12+#0x4]
0a35b4  mov r5,[r12+#0x6]
0a35b8  mov r12,[r12+#0x2]
0a35bc  mov 0xfe00,r5
0a35c0  mov r4,r13
0a35c2  movb RL1,[r2]
0a35c4  movbz r1,RL1
0a35c6  add r1,r2
0a35c8  add r2,#0x1
0a35ca  cmpb RL4,[r1]
0a35cc  jmpr cc_NC,0x0a362a
0a35ce  cmpb RL4,[r2]
0a35d0  jmpr cc_ULE,0x0a3620
0a35d2  LAB_0a35d2: sub r1,#0x1
0a35d4  cmpb RL4,[r1]
0a35d6  jmpr cc_C,0x0a35d2
0a35d8  jmpr cc_EQ,0x0a362a
0a35da  subb RL4,[r1]
0a35dc  movbz 0xfe0c,RL4
0a35e0  xor 0xfe0e,0xfe0e
0a35e4  movb RL4,[r1+#0x1]
0a35e8  subb RL4,[r1]
0a35ea  movbz r4,RL4
0a35ec  divlu r4
0a35ee  mov r13,0xfe0e
0a35f2  mov 0xfe00,#0x1c
0a35f6  sub r1,r2
0a35f8  shl r1,#0x1
0a35fa  add r1,r10
0a35fc  extp r12, #0x2
0a35fe  mov r4,[r1+]
0a3600  mov r5,[r1]
0a3602  sub r5,r4
0a3604  jmpr cc_NC,0x0a3614
0a3606  neg r5
0a3608  mulu r5,r13
0a360a  add 0xfe0e,0xfe0e
0a360e  subc r4,0xfe0c
0a3612  rets
0a3614  LAB_0a3614: mulu r5,r13
0a3616  add 0xfe0e,0xfe0e
0a361a  addc r4,0xfe0c
0a361e  rets
0a3620  LAB_0a3620: extp r12, #0x1
0a3622  mov r4,[r10]
0a3624  mov 0xfe00,#0x1c
0a3628  rets
0a362a  LAB_0a362a: sub r1,r2
0a362c  shl r1,#0x1
0a362e  add r1,r10
0a3630  extp r12, #0x1
0a3632  mov r4,[r1]
0a3634  mov 0xfe00,#0x1c
0a3638  rets
*/
