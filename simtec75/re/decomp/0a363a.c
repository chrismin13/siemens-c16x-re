// lib_map1d_u16_x16 @ 0a363a  (130 bytes)

/* 1D map: word data, word axis, x=R13; interp rounded; u16 */

short lib_map1d_u16_x16(ushort param_1,ushort param_2)

{
  ushort uVar1;
  ushort uVar2;
  short *psVar3;
  ushort uVar4;
  uint uVar5;
  int iVar6;
  ushort *puVar7;
  ushort *puVar8;
  ushort *puVar9;
  
  uVar1 = *(ushort *)((uint3)(param_1 & 0x3fff) + 0x70000);
  psVar3 = *(short **)((uint3)(param_1 + 4 & 0x3fff) + 0x70000);
  uVar4 = *(ushort *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000);
  puVar9 = (ushort *)(psVar3 + 1);
  puVar8 = (ushort *)((short)psVar3 + *psVar3 + *psVar3);
  if (param_2 < *puVar8) {
    if (param_2 == *puVar9 || param_2 < *puVar9) {
      DPP0 = 0x1c;
      return *(short *)((uint3)uVar1 + (uint3)uVar4 * 0x4000);
    }
    do {
      puVar7 = puVar8;
      puVar8 = puVar7 + -1;
    } while (param_2 < *puVar8);
    if (param_2 != *puVar8) {
      uVar5 = ((uint)(param_2 - *puVar8) << 0x10) /
              (uint)(*(short *)((uint3)((ushort)puVar7 & 0x3fff) + 0x70000) - *puVar8);
      DPP0 = 0x1c;
      uVar1 = (short)puVar8 + (uVar1 - (short)puVar9);
      uVar2 = *(ushort *)((uint3)uVar1 + (uint3)uVar4 * 0x4000);
      uVar1 = *(ushort *)((uint3)(uVar1 + 2) + (uint3)uVar4 * 0x4000);
      uVar4 = uVar1 - uVar2;
      if (uVar1 < uVar2) {
        iVar6 = (uint)-uVar4 * (uVar5 & 0xffff);
        uVar1 = (ushort)iVar6;
        return (uVar2 - (short)((uint)iVar6 >> 0x10)) - (ushort)CARRY2(uVar1,uVar1);
      }
      iVar6 = (uint)uVar4 * (uVar5 & 0xffff);
      return (short)((uint)(iVar6 + CONCAT22(uVar2,(short)iVar6)) >> 0x10);
    }
  }
  DPP0 = 0x1c;
  return *(short *)((uint3)((short)puVar8 + (uVar1 - (short)puVar9)) + (uint3)uVar4 * 0x4000);
}


/* ---- disassembly ----
0a363a  mov r10,[r12]
0a363c  mov r2,[r12+#0x4]
0a3640  mov r5,[r12+#0x6]
0a3644  mov r12,[r12+#0x2]
0a3648  mov 0xfe00,r5
0a364c  mov r1,r2
0a364e  add r1,[r2]
0a3650  add r1,[r2+]
0a3652  cmp r13,[r1]
0a3654  jmpr cc_NC,0x0a36ae
0a3656  cmp r13,[r2]
0a3658  jmpr cc_ULE,0x0a36a4
0a365a  LAB_0a365a: sub r1,#0x2
0a365c  cmp r13,[r1]
0a365e  jmpr cc_C,0x0a365a
0a3660  jmpr cc_EQ,0x0a36ae
0a3662  sub r13,[r1]
0a3664  mov 0xfe0c,r13
0a3668  xor 0xfe0e,0xfe0e
0a366c  mov r4,[r1+#0x2]
0a3670  sub r4,[r1]
0a3672  divlu r4
0a3674  mov r13,0xfe0e
0a3678  mov 0xfe00,#0x1c
0a367c  sub r1,r2
0a367e  add r1,r10
0a3680  extp r12, #0x2
0a3682  mov r4,[r1+]
0a3684  mov r5,[r1]
0a3686  sub r5,r4
0a3688  jmpr cc_NC,0x0a3698
0a368a  neg r5
0a368c  mulu r5,r13
0a368e  add 0xfe0e,0xfe0e
0a3692  subc r4,0xfe0c
0a3696  rets
0a3698  LAB_0a3698: mulu r5,r13
0a369a  add 0xfe0e,0xfe0e
0a369e  addc r4,0xfe0c
0a36a2  rets
0a36a4  LAB_0a36a4: extp r12, #0x1
0a36a6  mov r4,[r10]
0a36a8  mov 0xfe00,#0x1c
0a36ac  rets
0a36ae  LAB_0a36ae: sub r1,r2
0a36b0  add r1,r10
0a36b2  extp r12, #0x1
0a36b4  mov r4,[r1]
0a36b6  mov 0xfe00,#0x1c
0a36ba  rets
*/
