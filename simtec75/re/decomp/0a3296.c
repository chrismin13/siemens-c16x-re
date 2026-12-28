// lib_split2d_u16 @ 0a3296  (194 bytes)

/* 2D word data [idxA*0xCC47+idxB], bilinear with fracs 0xE782 then 0xE780, rounded; u16 */

ushort lib_split2d_u16(short param_1,ushort param_2)

{
  ushort uVar1;
  ushort uVar2;
  short sVar3;
  int iVar4;
  ushort uVar5;
  ushort uVar6;
  
  sVar3 = (ushort)v_lib_axis_b_cnt * 2;
  uVar5 = param_1 + ((ushort)v_lib_axis_b_idx + (ushort)v_lib_axis_a_idx * (ushort)v_lib_axis_b_cnt)
                    * 2;
  if (v_lib_axis_b_frac == 0) {
    if (v_lib_axis_a_frac == 0) {
      return *(ushort *)((uint3)uVar5 + (uint3)param_2 * 0x4000);
    }
    uVar6 = *(ushort *)((uint3)uVar5 + (uint3)param_2 * 0x4000);
    uVar1 = *(ushort *)((uint3)(sVar3 + uVar5) + (uint3)param_2 * 0x4000);
    uVar5 = uVar1 - uVar6;
    if (uVar1 < uVar6) {
      uVar1 = (ushort)((uint)-uVar5 * (uint)v_lib_axis_a_frac);
      return (uVar6 - (short)((uint)-uVar5 * (uint)v_lib_axis_a_frac >> 0x10)) -
             (ushort)CARRY2(uVar1,uVar1);
    }
  }
  else {
    uVar6 = *(ushort *)((uint3)uVar5 + (uint3)param_2 * 0x4000);
    uVar1 = *(ushort *)((uint3)(uVar5 + 2) + (uint3)param_2 * 0x4000);
    uVar2 = uVar1 - uVar6;
    if (uVar1 < uVar6) {
      iVar4 = (uint)-uVar2 * (uint)v_lib_axis_b_frac;
      uVar1 = (ushort)iVar4;
      uVar6 = (uVar6 - (short)((uint)iVar4 >> 0x10)) - (ushort)CARRY2(uVar1,uVar1);
    }
    else {
      iVar4 = (uint)uVar2 * (uint)v_lib_axis_b_frac;
      uVar6 = (ushort)((uint)(iVar4 + CONCAT22(uVar6,(short)iVar4)) >> 0x10);
    }
    if (v_lib_axis_a_frac == 0) {
      return uVar6;
    }
    uVar5 = uVar5 + sVar3;
    uVar1 = *(ushort *)((uint3)uVar5 + (uint3)param_2 * 0x4000);
    uVar5 = *(ushort *)((uint3)(uVar5 + 2) + (uint3)param_2 * 0x4000);
    uVar2 = uVar5 - uVar1;
    if (uVar5 < uVar1) {
      iVar4 = (uint)-uVar2 * (uint)v_lib_axis_b_frac;
      uVar5 = (ushort)iVar4;
      uVar1 = (uVar1 - (short)((uint)iVar4 >> 0x10)) - (ushort)CARRY2(uVar5,uVar5);
      uVar5 = uVar1 - uVar6;
      if (uVar1 < uVar6) {
        uVar1 = (ushort)((uint)-uVar5 * (uint)v_lib_axis_a_frac);
        return (uVar6 - (short)((uint)-uVar5 * (uint)v_lib_axis_a_frac >> 0x10)) -
               (ushort)CARRY2(uVar1,uVar1);
      }
    }
    else {
      iVar4 = (uint)uVar2 * (uint)v_lib_axis_b_frac;
      uVar1 = (ushort)((uint)(iVar4 + CONCAT22(uVar1,(short)iVar4)) >> 0x10);
      uVar5 = uVar1 - uVar6;
      if (uVar1 < uVar6) {
        uVar1 = (ushort)((uint)-uVar5 * (uint)v_lib_axis_a_frac);
        return (uVar6 - (short)((uint)-uVar5 * (uint)v_lib_axis_a_frac >> 0x10)) -
               (ushort)CARRY2(uVar1,uVar1);
      }
    }
  }
  return (ushort)((uint)uVar5 * (uint)v_lib_axis_a_frac +
                  CONCAT22(uVar6,(short)((uint)uVar5 * (uint)v_lib_axis_a_frac)) >> 0x10);
}


/* ---- disassembly ----
0a3296  movbz r3,0xcc45
0a329a  movbz r2,0xcc46
0a329e  movbz r5,0xcc47
0a32a2  mulu r3,r5
0a32a4  shl r5,#0x1
0a32a6  add r2,0xfe0e
0a32aa  shl r2,#0x1
0a32ac  add r12,r2
0a32ae  mov r15,0xe782
0a32b2  jmpr cc_EQ,0x0a3332
0a32b4  extp r13, #0x3
0a32b6  mov r4,[r12]
0a32b8  mov r2,[r12+#0x2]
0a32bc  sub r2,r4
0a32be  jmpr cc_NC,0x0a32ce
0a32c0  neg r2
0a32c2  mulu r2,r15
0a32c4  add 0xfe0e,0xfe0e
0a32c8  subc r4,0xfe0c
0a32cc  jmpr cc_UC,0x0a32d8
0a32ce  LAB_0a32ce: mulu r2,r15
0a32d0  add 0xfe0e,0xfe0e
0a32d4  addc r4,0xfe0c
0a32d8  LAB_0a32d8: mov r10,0xe780
0a32dc  jmpr cc_EQ,0x0a3330
0a32de  add r12,r5
0a32e0  extp r13, #0x3
0a32e2  mov r3,[r12]
0a32e4  mov r5,[r12+#0x2]
0a32e8  sub r5,r3
0a32ea  jmpr cc_NC,0x0a330a
0a32ec  neg r5
0a32ee  mulu r5,r15
0a32f0  add 0xfe0e,0xfe0e
0a32f4  subc r3,0xfe0c
0a32f8  sub r3,r4
0a32fa  jmpr cc_NC,0x0a3326
0a32fc  neg r3
0a32fe  mulu r3,r10
0a3300  add 0xfe0e,0xfe0e
0a3304  subc r4,0xfe0c
0a3308  rets
0a330a  LAB_0a330a: mulu r5,r15
0a330c  add 0xfe0e,0xfe0e
0a3310  addc r3,0xfe0c
0a3314  sub r3,r4
0a3316  jmpr cc_NC,0x0a3326
0a3318  neg r3
0a331a  mulu r3,r10
0a331c  add 0xfe0e,0xfe0e
0a3320  subc r4,0xfe0c
0a3324  rets
0a3326  LAB_0a3326: mulu r3,r10
0a3328  add 0xfe0e,0xfe0e
0a332c  addc r4,0xfe0c
0a3330  LAB_0a3330: rets
0a3332  LAB_0a3332: mov r10,0xe780
0a3336  jmpr cc_EQ,0x0a3352
0a3338  add r5,r12
0a333a  extp r13, #0x2
0a333c  mov r4,[r12]
0a333e  mov r3,[r5]
0a3340  sub r3,r4
0a3342  jmpr cc_NC,0x0a3326
0a3344  neg r3
0a3346  mulu r3,r10
0a3348  add 0xfe0e,0xfe0e
0a334c  subc r4,0xfe0c
0a3350  rets
0a3352  LAB_0a3352: extp r13, #0x1
0a3354  mov r4,[r12]
0a3356  rets
*/
