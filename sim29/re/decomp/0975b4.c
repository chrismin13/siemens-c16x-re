// lib_split1d_u16 @ 0975b4  (56 bytes)

/* 1D word data at (R12 off, R13 page) at idx 0xF411 interpolated with frac 0xF718, rounded; u16 */

short lib_split1d_u16(short param_1,ushort param_2)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  int iVar4;
  ushort uVar5;
  
  uVar2 = param_1 + (ushort)v_lib_axis_a_idx * 2;
  uVar5 = v_lib_axis_a_frac;
  if (uVar5 == 0) {
    return *(short *)((uint3)uVar2 + (uint3)param_2 * 0x4000);
  }
  uVar1 = *(ushort *)((uint3)uVar2 + (uint3)param_2 * 0x4000);
  uVar2 = *(ushort *)((uint3)(uVar2 + 2) + (uint3)param_2 * 0x4000);
  uVar3 = uVar2 - uVar1;
  if (uVar1 <= uVar2) {
    iVar4 = (uint)uVar3 * (uint)uVar5;
    return (short)((uint)(iVar4 + CONCAT22(uVar1,(short)iVar4)) >> 0x10);
  }
  iVar4 = (uint)-uVar3 * (uint)uVar5;
  uVar2 = (ushort)iVar4;
  return (uVar1 - (short)((uint)iVar4 >> 0x10)) - (ushort)CARRY2(uVar2,uVar2);
}


/* ---- disassembly ----
0975b4  movbz r2,0xf411
0975b8  shl r2,#0x1
0975ba  add r12,r2
0975bc  mov r10,0xf718
0975c0  jmpr cc_EQ,0x0975e6
0975c2  extp r13, #0x2
0975c4  mov r4,[r12+]
0975c6  mov r2,[r12]
0975c8  sub r2,r4
0975ca  jmpr cc_NC,0x0975da
0975cc  neg r2
0975ce  mulu r2,r10
0975d0  add 0xfe0e,0xfe0e
0975d4  subc r4,0xfe0c
0975d8  rets
0975da  LAB_0975da: mulu r2,r10
0975dc  add 0xfe0e,0xfe0e
0975e0  addc r4,0xfe0c
0975e4  rets
0975e6  LAB_0975e6: extp r13, #0x1
0975e8  mov r4,[r12]
0975ea  rets
*/
