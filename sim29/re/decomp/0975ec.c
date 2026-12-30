// lib_split1d_u8 @ 0975ec  (56 bytes)

/* 1D byte data at (R12 off, R13 page) at idx 0xF411 interpolated with frac 0xF718, rounded; u8 */

ushort lib_split1d_u8(short param_1,ushort param_2)

{
  byte bVar1;
  ushort uVar2;
  int iVar3;
  ushort uVar4;
  ushort uVar5;
  ushort uVar6;
  
  uVar2 = param_1 + (ushort)v_lib_axis_a_idx;
  uVar4 = v_lib_axis_a_frac;
  if (uVar4 == 0) {
    return (ushort)*(byte *)((uint3)uVar2 + (uint3)param_2 * 0x4000);
  }
  bVar1 = *(byte *)((uint3)uVar2 + (uint3)param_2 * 0x4000);
  uVar6 = (ushort)bVar1;
  uVar5 = (ushort)*(byte *)((uint3)(uVar2 + 1) + (uint3)param_2 * 0x4000);
  uVar2 = uVar5 - uVar6;
  if (uVar6 <= uVar5) {
    iVar3 = (uint)uVar2 * (uint)uVar4;
    return (ushort)(iVar3 + (uint)CONCAT12(bVar1,(short)iVar3) >> 0x10);
  }
  iVar3 = (uint)-uVar2 * (uint)uVar4;
  uVar2 = (ushort)iVar3;
  return (uVar6 - (short)((uint)iVar3 >> 0x10)) - (ushort)CARRY2(uVar2,uVar2);
}


/* ---- disassembly ----
0975ec  movbz r2,0xf411
0975f0  xorb RH4,RH4
0975f2  add r12,r2
0975f4  mov r10,0xf718
0975f8  jmpr cc_EQ,0x09761e
0975fa  extp r13, #0x2
0975fc  movb RL4,[r12+]
0975fe  movb RL2,[r12]
097600  sub r2,r4
097602  jmpr cc_NC,0x097612
097604  neg r2
097606  mulu r2,r10
097608  add 0xfe0e,0xfe0e
09760c  subc r4,0xfe0c
097610  rets
097612  LAB_097612: mulu r2,r10
097614  add 0xfe0e,0xfe0e
097618  addc r4,0xfe0c
09761c  rets
09761e  LAB_09761e: extp r13, #0x1
097620  movb RL4,[r12]
097622  rets
*/
