// lib_split1d_u16 @ 0a31a0  (56 bytes)

/* 1D word data at idx 0xCC45 interpolated with frac 0xE780, rounded; returns u16 */

short lib_split1d_u16(short param_1,ushort param_2)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  int iVar4;
  
  uVar2 = param_1 + (ushort)v_lib_axis_a_idx * 2;
  if (v_lib_axis_a_frac == 0) {
    return *(short *)((uint3)uVar2 + (uint3)param_2 * 0x4000);
  }
  uVar1 = *(ushort *)((uint3)uVar2 + (uint3)param_2 * 0x4000);
  uVar2 = *(ushort *)((uint3)(uVar2 + 2) + (uint3)param_2 * 0x4000);
  uVar3 = uVar2 - uVar1;
  if (uVar1 <= uVar2) {
    iVar4 = (uint)uVar3 * (uint)v_lib_axis_a_frac;
    return (short)((uint)(iVar4 + CONCAT22(uVar1,(short)iVar4)) >> 0x10);
  }
  iVar4 = (uint)-uVar3 * (uint)v_lib_axis_a_frac;
  uVar2 = (ushort)iVar4;
  return (uVar1 - (short)((uint)iVar4 >> 0x10)) - (ushort)CARRY2(uVar2,uVar2);
}


/* ---- disassembly ----
0a31a0  movbz r2,0xcc45
0a31a4  shl r2,#0x1
0a31a6  add r12,r2
0a31a8  mov r10,0xe780
0a31ac  jmpr cc_EQ,0x0a31d2
0a31ae  extp r13, #0x2
0a31b0  mov r4,[r12+]
0a31b2  mov r2,[r12]
0a31b4  sub r2,r4
0a31b6  jmpr cc_NC,0x0a31c6
0a31b8  neg r2
0a31ba  mulu r2,r10
0a31bc  add 0xfe0e,0xfe0e
0a31c0  subc r4,0xfe0c
0a31c4  rets
0a31c6  LAB_0a31c6: mulu r2,r10
0a31c8  add 0xfe0e,0xfe0e
0a31cc  addc r4,0xfe0c
0a31d0  rets
0a31d2  LAB_0a31d2: extp r13, #0x1
0a31d4  mov r4,[r12]
0a31d6  rets
*/
