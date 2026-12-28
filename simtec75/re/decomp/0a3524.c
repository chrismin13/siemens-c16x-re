// lib_map1d_u8_x16 @ 0a3524  (138 bytes)

/* 1D map: byte data, word axis, x=R13 (u16); interp rounded; u8 in RL4 */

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
  
  uVar1 = *(ushort *)((uint3)(param_1 & 0x3fff) + 0x70000);
  psVar2 = *(short **)((uint3)(param_1 + 4 & 0x3fff) + 0x70000);
  uVar3 = *(ushort *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000);
  puVar10 = (ushort *)(psVar2 + 1);
  puVar9 = (ushort *)((short)psVar2 + *psVar2 + *psVar2);
  if (param_2 < *puVar9) {
    if (param_2 == *puVar10 || param_2 < *puVar10) {
      DPP0 = 0x1c;
      return (ushort)*(byte *)((uint3)uVar1 + (uint3)uVar3 * 0x4000);
    }
    do {
      puVar8 = puVar9;
      puVar9 = puVar8 + -1;
    } while (param_2 < *puVar9);
    if (param_2 != *puVar9) {
      uVar6 = ((uint)(param_2 - *puVar9) << 0x10) /
              (uint)(*(short *)((uint3)((ushort)puVar8 & 0x3fff) + 0x70000) - *puVar9);
      DPP0 = 0x1c;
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
  DPP0 = 0x1c;
  return (ushort)*(byte *)((uint3)(((ushort)((short)puVar9 - (short)puVar10) >> 1) + uVar1) +
                          (uint3)uVar3 * 0x4000);
}


/* ---- disassembly ----
0a3524  mov r10,[r12]
0a3526  mov r2,[r12+#0x4]
0a352a  mov r5,[r12+#0x6]
0a352e  mov r12,[r12+#0x2]
0a3532  mov 0xfe00,r5
0a3536  mov r1,r2
0a3538  add r1,[r2]
0a353a  add r1,[r2+]
0a353c  cmp r13,[r1]
0a353e  jmpr cc_NC,0x0a359e
0a3540  cmp r13,[r2]
0a3542  jmpr cc_ULE,0x0a3594
0a3544  LAB_0a3544: sub r1,#0x2
0a3546  cmp r13,[r1]
0a3548  jmpr cc_C,0x0a3544
0a354a  jmpr cc_EQ,0x0a359e
0a354c  sub r13,[r1]
0a354e  mov 0xfe0c,r13
0a3552  xor 0xfe0e,0xfe0e
0a3556  mov r4,[r1+#0x2]
0a355a  sub r4,[r1]
0a355c  divlu r4
0a355e  mov r13,0xfe0e
0a3562  mov 0xfe00,#0x1c
0a3566  sub r1,r2
0a3568  shr r1,#0x1
0a356a  add r1,r10
0a356c  extp r12, #0x2
0a356e  movb RL4,[r1+]
0a3570  movb RL5,[r1]
0a3572  movbz r4,RL4
0a3574  movbz r5,RL5
0a3576  sub r5,r4
0a3578  jmpr cc_NC,0x0a3588
0a357a  neg r5
0a357c  mulu r5,r13
0a357e  add 0xfe0e,0xfe0e
0a3582  subc r4,0xfe0c
0a3586  rets
0a3588  LAB_0a3588: mulu r5,r13
0a358a  add 0xfe0e,0xfe0e
0a358e  addc r4,0xfe0c
0a3592  rets
0a3594  LAB_0a3594: extp r12, #0x1
0a3596  movb RL4,[r10]
0a3598  mov 0xfe00,#0x1c
0a359c  rets
0a359e  LAB_0a359e: sub r1,r2
0a35a0  shr r1,#0x1
0a35a2  add r1,r10
0a35a4  extp r12, #0x1
0a35a6  movb RL4,[r1]
0a35a8  mov 0xfe00,#0x1c
0a35ac  rets
*/
