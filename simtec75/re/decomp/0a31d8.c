// lib_split2d_u8 @ 0a31d8  (190 bytes)

/* 2D byte data [idxA*0xCC47+idxB], interp along B (frac 0xE782) in rows A and A+1 then along A
   (0xE780); u8 */

ushort lib_split2d_u8(short param_1,ushort param_2)

{
  byte bVar1;
  int iVar2;
  ushort uVar3;
  ushort uVar4;
  ushort uVar5;
  ushort uVar6;
  ushort uVar7;
  
  uVar5 = (ushort)v_lib_axis_b_cnt;
  uVar4 = param_1 + v_lib_axis_a_idx * uVar5 + (ushort)v_lib_axis_b_idx;
  if (v_lib_axis_b_frac == 0) {
    if (v_lib_axis_a_frac == 0) {
      return (ushort)*(byte *)((uint3)uVar4 + (uint3)param_2 * 0x4000);
    }
    uVar7 = (ushort)*(byte *)((uint3)uVar4 + (uint3)param_2 * 0x4000);
    uVar5 = (ushort)*(byte *)((uint3)(uVar5 + uVar4) + (uint3)param_2 * 0x4000);
    uVar4 = uVar5 - uVar7;
    if (uVar5 < uVar7) {
      uVar5 = (ushort)((uint)-uVar4 * (uint)v_lib_axis_a_frac);
      return (uVar7 - (short)((uint)-uVar4 * (uint)v_lib_axis_a_frac >> 0x10)) -
             (ushort)CARRY2(uVar5,uVar5);
    }
  }
  else {
    bVar1 = *(byte *)((uint3)uVar4 + (uint3)param_2 * 0x4000);
    uVar6 = (ushort)bVar1;
    uVar3 = (ushort)*(byte *)((uint3)(uVar4 + 1) + (uint3)param_2 * 0x4000);
    uVar7 = uVar3 - uVar6;
    if (uVar3 < uVar6) {
      iVar2 = (uint)-uVar7 * (uint)v_lib_axis_b_frac;
      uVar7 = (ushort)iVar2;
      uVar7 = (uVar6 - (short)((uint)iVar2 >> 0x10)) - (ushort)CARRY2(uVar7,uVar7);
    }
    else {
      iVar2 = (uint)uVar7 * (uint)v_lib_axis_b_frac;
      uVar7 = (ushort)(iVar2 + (uint)CONCAT12(bVar1,(short)iVar2) >> 0x10);
    }
    if (v_lib_axis_a_frac == 0) {
      return uVar7;
    }
    bVar1 = *(byte *)((uint3)(uVar4 + uVar5) + (uint3)param_2 * 0x4000);
    uVar3 = (ushort)bVar1;
    uVar5 = (ushort)*(byte *)((uint3)(uVar4 + uVar5 + 1) + (uint3)param_2 * 0x4000);
    uVar4 = uVar5 - uVar3;
    if (uVar5 < uVar3) {
      iVar2 = (uint)-uVar4 * (uint)v_lib_axis_b_frac;
      uVar4 = (ushort)iVar2;
      uVar5 = (uVar3 - (short)((uint)iVar2 >> 0x10)) - (ushort)CARRY2(uVar4,uVar4);
      uVar4 = uVar5 - uVar7;
      if (uVar5 < uVar7) {
        uVar5 = (ushort)((uint)-uVar4 * (uint)v_lib_axis_a_frac);
        return (uVar7 - (short)((uint)-uVar4 * (uint)v_lib_axis_a_frac >> 0x10)) -
               (ushort)CARRY2(uVar5,uVar5);
      }
    }
    else {
      iVar2 = (uint)uVar4 * (uint)v_lib_axis_b_frac;
      uVar5 = (ushort)(iVar2 + (uint)CONCAT12(bVar1,(short)iVar2) >> 0x10);
      uVar4 = uVar5 - uVar7;
      if (uVar5 < uVar7) {
        uVar5 = (ushort)((uint)-uVar4 * (uint)v_lib_axis_a_frac);
        return (uVar7 - (short)((uint)-uVar4 * (uint)v_lib_axis_a_frac >> 0x10)) -
               (ushort)CARRY2(uVar5,uVar5);
      }
    }
  }
  return (ushort)((uint)uVar4 * (uint)v_lib_axis_a_frac +
                  CONCAT22(uVar7,(short)((uint)uVar4 * (uint)v_lib_axis_a_frac)) >> 0x10);
}


/* ---- disassembly ----
0a31d8  movbz r3,0xcc45
0a31dc  movbz r2,0xcc46
0a31e0  movbz r5,0xcc47
0a31e4  xorb RH4,RH4
0a31e6  mulu r3,r5
0a31e8  add r12,0xfe0e
0a31ec  add r12,r2
0a31ee  mov r15,0xe782
0a31f2  jmpr cc_EQ,0x0a3270
0a31f4  extp r13, #0x3
0a31f6  movb RL4,[r12]
0a31f8  movb RL2,[r12+#0x1]
0a31fc  sub r2,r4
0a31fe  jmpr cc_NC,0x0a320e
0a3200  neg r2
0a3202  mulu r2,r15
0a3204  add 0xfe0e,0xfe0e
0a3208  subc r4,0xfe0c
0a320c  jmpr cc_UC,0x0a3218
0a320e  LAB_0a320e: mulu r2,r15
0a3210  add 0xfe0e,0xfe0e
0a3214  addc r4,0xfe0c
0a3218  LAB_0a3218: mov r10,0xe780
0a321c  jmpr cc_EQ,0x0a326e
0a321e  add r12,r5
0a3220  extp r13, #0x2
0a3222  movb RL3,[r12+]
0a3224  movb RL5,[r12]
0a3226  sub r5,r3
0a3228  jmpr cc_NC,0x0a3248
0a322a  neg r5
0a322c  mulu r5,r15
0a322e  add 0xfe0e,0xfe0e
0a3232  subc r3,0xfe0c
0a3236  sub r3,r4
0a3238  jmpr cc_NC,0x0a3264
0a323a  neg r3
0a323c  mulu r3,r10
0a323e  add 0xfe0e,0xfe0e
0a3242  subc r4,0xfe0c
0a3246  rets
0a3248  LAB_0a3248: mulu r5,r15
0a324a  add 0xfe0e,0xfe0e
0a324e  addc r3,0xfe0c
0a3252  sub r3,r4
0a3254  jmpr cc_NC,0x0a3264
0a3256  neg r3
0a3258  mulu r3,r10
0a325a  add 0xfe0e,0xfe0e
0a325e  subc r4,0xfe0c
0a3262  rets
0a3264  LAB_0a3264: mulu r3,r10
0a3266  add 0xfe0e,0xfe0e
0a326a  addc r4,0xfe0c
0a326e  LAB_0a326e: rets
0a3270  LAB_0a3270: mov r10,0xe780
0a3274  jmpr cc_EQ,0x0a3290
0a3276  add r5,r12
0a3278  extp r13, #0x2
0a327a  movb RL4,[r12]
0a327c  movb RL3,[r5]
0a327e  sub r3,r4
0a3280  jmpr cc_NC,0x0a3264
0a3282  neg r3
0a3284  mulu r3,r10
0a3286  add 0xfe0e,0xfe0e
0a328a  subc r4,0xfe0c
0a328e  rets
0a3290  LAB_0a3290: extp r13, #0x1
0a3292  movb RL4,[r12]
0a3294  rets
*/
