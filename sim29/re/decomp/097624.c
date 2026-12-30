// lib_split2d_u8 @ 097624  (190 bytes)

/* 2D byte data [idxA*0xF413+idxB] at (R12 off, R13 page), bilinear with fracs 0xF71A then 0xF718,
   rounded; u8 */

ushort lib_split2d_u8(short param_1,ushort param_2)

{
  byte bVar1;
  int iVar2;
  ushort uVar3;
  ushort uVar4;
  ushort uVar5;
  ushort uVar6;
  ushort uVar7;
  ushort uVar8;
  
  uVar7 = (ushort)v_lib_axis_b_cnt;
  uVar6 = param_1 + v_lib_axis_a_idx * uVar7 + (ushort)v_lib_axis_b_idx;
  uVar3 = v_lib_axis_b_frac;
  if (uVar3 == 0) {
    uVar4 = v_lib_axis_a_frac;
    if (uVar4 == 0) {
      return (ushort)*(byte *)((uint3)uVar6 + (uint3)param_2 * 0x4000);
    }
    uVar8 = (ushort)*(byte *)((uint3)uVar6 + (uint3)param_2 * 0x4000);
    uVar7 = (ushort)*(byte *)((uint3)(uVar7 + uVar6) + (uint3)param_2 * 0x4000);
    uVar6 = uVar7 - uVar8;
    if (uVar7 < uVar8) {
      uVar7 = (ushort)((uint)-uVar6 * (uint)uVar4);
      return (uVar8 - (short)((uint)-uVar6 * (uint)uVar4 >> 0x10)) - (ushort)CARRY2(uVar7,uVar7);
    }
  }
  else {
    bVar1 = *(byte *)((uint3)uVar6 + (uint3)param_2 * 0x4000);
    uVar5 = (ushort)bVar1;
    uVar4 = (ushort)*(byte *)((uint3)(uVar6 + 1) + (uint3)param_2 * 0x4000);
    uVar8 = uVar4 - uVar5;
    if (uVar4 < uVar5) {
      iVar2 = (uint)-uVar8 * (uint)uVar3;
      uVar8 = (ushort)iVar2;
      uVar8 = (uVar5 - (short)((uint)iVar2 >> 0x10)) - (ushort)CARRY2(uVar8,uVar8);
    }
    else {
      iVar2 = (uint)uVar8 * (uint)uVar3;
      uVar8 = (ushort)(iVar2 + (uint)CONCAT12(bVar1,(short)iVar2) >> 0x10);
    }
    uVar4 = v_lib_axis_a_frac;
    if (uVar4 == 0) {
      return uVar8;
    }
    bVar1 = *(byte *)((uint3)(uVar6 + uVar7) + (uint3)param_2 * 0x4000);
    uVar5 = (ushort)bVar1;
    uVar7 = (ushort)*(byte *)((uint3)(uVar6 + uVar7 + 1) + (uint3)param_2 * 0x4000);
    uVar6 = uVar7 - uVar5;
    if (uVar7 < uVar5) {
      iVar2 = (uint)-uVar6 * (uint)uVar3;
      uVar6 = (ushort)iVar2;
      uVar7 = (uVar5 - (short)((uint)iVar2 >> 0x10)) - (ushort)CARRY2(uVar6,uVar6);
      uVar6 = uVar7 - uVar8;
      if (uVar7 < uVar8) {
        uVar7 = (ushort)((uint)-uVar6 * (uint)uVar4);
        return (uVar8 - (short)((uint)-uVar6 * (uint)uVar4 >> 0x10)) - (ushort)CARRY2(uVar7,uVar7);
      }
    }
    else {
      iVar2 = (uint)uVar6 * (uint)uVar3;
      uVar7 = (ushort)(iVar2 + (uint)CONCAT12(bVar1,(short)iVar2) >> 0x10);
      uVar6 = uVar7 - uVar8;
      if (uVar7 < uVar8) {
        uVar7 = (ushort)((uint)-uVar6 * (uint)uVar4);
        return (uVar8 - (short)((uint)-uVar6 * (uint)uVar4 >> 0x10)) - (ushort)CARRY2(uVar7,uVar7);
      }
    }
  }
  return (ushort)((uint)uVar6 * (uint)uVar4 + CONCAT22(uVar8,(short)((uint)uVar6 * (uint)uVar4)) >>
                 0x10);
}


/* ---- disassembly ----
097624  movbz r3,0xf411
097628  movbz r2,0xf412
09762c  movbz r5,0xf413
097630  xorb RH4,RH4
097632  mulu r3,r5
097634  add r12,0xfe0e
097638  add r12,r2
09763a  mov r15,0xf71a
09763e  jmpr cc_EQ,0x0976bc
097640  extp r13, #0x3
097642  movb RL4,[r12]
097644  movb RL2,[r12+#0x1]
097648  sub r2,r4
09764a  jmpr cc_NC,0x09765a
09764c  neg r2
09764e  mulu r2,r15
097650  add 0xfe0e,0xfe0e
097654  subc r4,0xfe0c
097658  jmpr cc_UC,0x097664
09765a  LAB_09765a: mulu r2,r15
09765c  add 0xfe0e,0xfe0e
097660  addc r4,0xfe0c
097664  LAB_097664: mov r10,0xf718
097668  jmpr cc_EQ,0x0976ba
09766a  add r12,r5
09766c  extp r13, #0x2
09766e  movb RL3,[r12+]
097670  movb RL5,[r12]
097672  sub r5,r3
097674  jmpr cc_NC,0x097694
097676  neg r5
097678  mulu r5,r15
09767a  add 0xfe0e,0xfe0e
09767e  subc r3,0xfe0c
097682  sub r3,r4
097684  jmpr cc_NC,0x0976b0
097686  neg r3
097688  mulu r3,r10
09768a  add 0xfe0e,0xfe0e
09768e  subc r4,0xfe0c
097692  rets
097694  LAB_097694: mulu r5,r15
097696  add 0xfe0e,0xfe0e
09769a  addc r3,0xfe0c
09769e  sub r3,r4
0976a0  jmpr cc_NC,0x0976b0
0976a2  neg r3
0976a4  mulu r3,r10
0976a6  add 0xfe0e,0xfe0e
0976aa  subc r4,0xfe0c
0976ae  rets
0976b0  LAB_0976b0: mulu r3,r10
0976b2  add 0xfe0e,0xfe0e
0976b6  addc r4,0xfe0c
0976ba  LAB_0976ba: rets
0976bc  LAB_0976bc: mov r10,0xf718
0976c0  jmpr cc_EQ,0x0976dc
0976c2  add r5,r12
0976c4  extp r13, #0x2
0976c6  movb RL4,[r12]
0976c8  movb RL3,[r5]
0976ca  sub r3,r4
0976cc  jmpr cc_NC,0x0976b0
0976ce  neg r3
0976d0  mulu r3,r10
0976d2  add 0xfe0e,0xfe0e
0976d6  subc r4,0xfe0c
0976da  rets
0976dc  LAB_0976dc: extp r13, #0x1
0976de  movb RL4,[r12]
0976e0  rets
*/
