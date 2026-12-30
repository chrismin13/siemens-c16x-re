// lib_map1d_u16_x16 @ 097dbc  (130 bytes)

/* 1D map via DPP1 descriptor R12 {data,x}: u16 data, u16 x (R13); linear interp rounded */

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
  
  uVar1 = *(ushort *)((uint3)(param_1 & 0x3fff) + 0xf0000);
  psVar3 = *(short **)((uint3)(param_1 + 4 & 0x3fff) + 0xf0000);
  uVar4 = *(ushort *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000);
  DPP0 = *(undefined2 *)((uint3)(param_1 + 6 & 0x3fff) + 0xf0000);
  puVar9 = (ushort *)(psVar3 + 1);
  puVar8 = (ushort *)((short)psVar3 + *psVar3 + *psVar3);
  if (param_2 < *puVar8) {
    if (param_2 == *puVar9 || param_2 < *puVar9) {
      DPP0 = 0x3c;
      return *(short *)((uint3)uVar1 + (uint3)uVar4 * 0x4000);
    }
    do {
      puVar7 = puVar8;
      puVar8 = puVar7 + -1;
    } while (param_2 < *puVar8);
    if (param_2 != *puVar8) {
      uVar5 = ((uint)(param_2 - *puVar8) << 0x10) /
              (uint)(*(short *)((uint3)((ushort)puVar7 & 0x3fff) + 0xf0000) - *puVar8);
      DPP0 = 0x3c;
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
  DPP0 = 0x3c;
  return *(short *)((uint3)((short)puVar8 + (uVar1 - (short)puVar9)) + (uint3)uVar4 * 0x4000);
}


/* ---- disassembly ----
097dbc  mov r10,[r12]
097dbe  mov r2,[r12+#0x4]
097dc2  mov r5,[r12+#0x6]
097dc6  mov r12,[r12+#0x2]
097dca  mov 0xfe00,r5
097dce  mov r1,r2
097dd0  add r1,[r2]
097dd2  add r1,[r2+]
097dd4  cmp r13,[r1]
097dd6  jmpr cc_NC,0x097e30
097dd8  cmp r13,[r2]
097dda  jmpr cc_ULE,0x097e26
097ddc  LAB_097ddc: sub r1,#0x2
097dde  cmp r13,[r1]
097de0  jmpr cc_C,0x097ddc
097de2  jmpr cc_EQ,0x097e30
097de4  sub r13,[r1]
097de6  mov 0xfe0c,r13
097dea  xor 0xfe0e,0xfe0e
097dee  mov r4,[r1+#0x2]
097df2  sub r4,[r1]
097df4  divlu r4
097df6  mov r13,0xfe0e
097dfa  mov 0xfe00,#0x3c
097dfe  sub r1,r2
097e00  add r1,r10
097e02  extp r12, #0x2
097e04  mov r4,[r1+]
097e06  mov r5,[r1]
097e08  sub r5,r4
097e0a  jmpr cc_NC,0x097e1a
097e0c  neg r5
097e0e  mulu r5,r13
097e10  add 0xfe0e,0xfe0e
097e14  subc r4,0xfe0c
097e18  rets
097e1a  LAB_097e1a: mulu r5,r13
097e1c  add 0xfe0e,0xfe0e
097e20  addc r4,0xfe0c
097e24  rets
097e26  LAB_097e26: extp r12, #0x1
097e28  mov r4,[r10]
097e2a  mov 0xfe00,#0x3c
097e2e  rets
097e30  LAB_097e30: sub r1,r2
097e32  add r1,r10
097e34  extp r12, #0x1
097e36  mov r4,[r1]
097e38  mov 0xfe00,#0x3c
097e3c  rets
*/
