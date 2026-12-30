// lib_split2d_u16 @ 0974f2  (194 bytes)

/* 2D word data [idxA*0xF413+idxB] at (R12 off, R13 page), bilinear with fracs 0xF71A then 0xF718,
   rounded; u16 */

ushort lib_split2d_u16(short param_1,ushort param_2)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  short sVar4;
  int iVar5;
  ushort uVar6;
  ushort uVar7;
  ushort uVar8;
  
  sVar4 = (ushort)v_lib_axis_b_cnt * 2;
  uVar6 = param_1 + ((ushort)v_lib_axis_b_idx + (ushort)v_lib_axis_a_idx * (ushort)v_lib_axis_b_cnt)
                    * 2;
  uVar1 = v_lib_axis_b_frac;
  if (uVar1 == 0) {
    uVar8 = v_lib_axis_a_frac;
    if (uVar8 == 0) {
      return *(ushort *)((uint3)uVar6 + (uint3)param_2 * 0x4000);
    }
    uVar7 = *(ushort *)((uint3)uVar6 + (uint3)param_2 * 0x4000);
    uVar1 = *(ushort *)((uint3)(sVar4 + uVar6) + (uint3)param_2 * 0x4000);
    uVar6 = uVar1 - uVar7;
    if (uVar1 < uVar7) {
      uVar1 = (ushort)((uint)-uVar6 * (uint)uVar8);
      return (uVar7 - (short)((uint)-uVar6 * (uint)uVar8 >> 0x10)) - (ushort)CARRY2(uVar1,uVar1);
    }
  }
  else {
    uVar7 = *(ushort *)((uint3)uVar6 + (uint3)param_2 * 0x4000);
    uVar8 = *(ushort *)((uint3)(uVar6 + 2) + (uint3)param_2 * 0x4000);
    uVar2 = uVar8 - uVar7;
    if (uVar8 < uVar7) {
      iVar5 = (uint)-uVar2 * (uint)uVar1;
      uVar8 = (ushort)iVar5;
      uVar7 = (uVar7 - (short)((uint)iVar5 >> 0x10)) - (ushort)CARRY2(uVar8,uVar8);
    }
    else {
      iVar5 = (uint)uVar2 * (uint)uVar1;
      uVar7 = (ushort)((uint)(iVar5 + CONCAT22(uVar7,(short)iVar5)) >> 0x10);
    }
    uVar8 = v_lib_axis_a_frac;
    if (uVar8 == 0) {
      return uVar7;
    }
    uVar6 = uVar6 + sVar4;
    uVar2 = *(ushort *)((uint3)uVar6 + (uint3)param_2 * 0x4000);
    uVar6 = *(ushort *)((uint3)(uVar6 + 2) + (uint3)param_2 * 0x4000);
    uVar3 = uVar6 - uVar2;
    if (uVar6 < uVar2) {
      iVar5 = (uint)-uVar3 * (uint)uVar1;
      uVar6 = (ushort)iVar5;
      uVar1 = (uVar2 - (short)((uint)iVar5 >> 0x10)) - (ushort)CARRY2(uVar6,uVar6);
      uVar6 = uVar1 - uVar7;
      if (uVar1 < uVar7) {
        uVar1 = (ushort)((uint)-uVar6 * (uint)uVar8);
        return (uVar7 - (short)((uint)-uVar6 * (uint)uVar8 >> 0x10)) - (ushort)CARRY2(uVar1,uVar1);
      }
    }
    else {
      iVar5 = (uint)uVar3 * (uint)uVar1;
      uVar1 = (ushort)((uint)(iVar5 + CONCAT22(uVar2,(short)iVar5)) >> 0x10);
      uVar6 = uVar1 - uVar7;
      if (uVar1 < uVar7) {
        uVar1 = (ushort)((uint)-uVar6 * (uint)uVar8);
        return (uVar7 - (short)((uint)-uVar6 * (uint)uVar8 >> 0x10)) - (ushort)CARRY2(uVar1,uVar1);
      }
    }
  }
  return (ushort)((uint)uVar6 * (uint)uVar8 + CONCAT22(uVar7,(short)((uint)uVar6 * (uint)uVar8)) >>
                 0x10);
}


/* ---- disassembly ----
0974f2  movbz r3,0xf411
0974f6  movbz r2,0xf412
0974fa  movbz r5,0xf413
0974fe  mulu r3,r5
097500  shl r5,#0x1
097502  add r2,0xfe0e
097506  shl r2,#0x1
097508  add r12,r2
09750a  mov r15,0xf71a
09750e  jmpr cc_EQ,0x09758e
097510  extp r13, #0x3
097512  mov r4,[r12]
097514  mov r2,[r12+#0x2]
097518  sub r2,r4
09751a  jmpr cc_NC,0x09752a
09751c  neg r2
09751e  mulu r2,r15
097520  add 0xfe0e,0xfe0e
097524  subc r4,0xfe0c
097528  jmpr cc_UC,0x097534
09752a  LAB_09752a: mulu r2,r15
09752c  add 0xfe0e,0xfe0e
097530  addc r4,0xfe0c
097534  LAB_097534: mov r10,0xf718
097538  jmpr cc_EQ,0x09758c
09753a  add r12,r5
09753c  extp r13, #0x3
09753e  mov r3,[r12]
097540  mov r5,[r12+#0x2]
097544  sub r5,r3
097546  jmpr cc_NC,0x097566
097548  neg r5
09754a  mulu r5,r15
09754c  add 0xfe0e,0xfe0e
097550  subc r3,0xfe0c
097554  sub r3,r4
097556  jmpr cc_NC,0x097582
097558  neg r3
09755a  mulu r3,r10
09755c  add 0xfe0e,0xfe0e
097560  subc r4,0xfe0c
097564  rets
097566  LAB_097566: mulu r5,r15
097568  add 0xfe0e,0xfe0e
09756c  addc r3,0xfe0c
097570  sub r3,r4
097572  jmpr cc_NC,0x097582
097574  neg r3
097576  mulu r3,r10
097578  add 0xfe0e,0xfe0e
09757c  subc r4,0xfe0c
097580  rets
097582  LAB_097582: mulu r3,r10
097584  add 0xfe0e,0xfe0e
097588  addc r4,0xfe0c
09758c  LAB_09758c: rets
09758e  LAB_09758e: mov r10,0xf718
097592  jmpr cc_EQ,0x0975ae
097594  add r5,r12
097596  extp r13, #0x2
097598  mov r4,[r12]
09759a  mov r3,[r5]
09759c  sub r3,r4
09759e  jmpr cc_NC,0x097582
0975a0  neg r3
0975a2  mulu r3,r10
0975a4  add 0xfe0e,0xfe0e
0975a8  subc r4,0xfe0c
0975ac  rets
0975ae  LAB_0975ae: extp r13, #0x1
0975b0  mov r4,[r12]
0975b2  rets
*/
