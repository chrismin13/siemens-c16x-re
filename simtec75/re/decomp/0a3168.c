// lib_split1d_u8 @ 0a3168  (56 bytes)

/* 1D byte data (R12 off, R13 page, no header) at idx 0xCC45 interpolated with frac 0xE780, rounded;
   returns u8 */

ushort lib_split1d_u8(short param_1,ushort param_2)

{
  byte bVar1;
  ushort uVar2;
  int iVar3;
  ushort uVar4;
  ushort uVar5;
  
  uVar2 = param_1 + (ushort)v_lib_axis_a_idx;
  if (v_lib_axis_a_frac == 0) {
    return (ushort)*(byte *)((uint3)uVar2 + (uint3)param_2 * 0x4000);
  }
  bVar1 = *(byte *)((uint3)uVar2 + (uint3)param_2 * 0x4000);
  uVar5 = (ushort)bVar1;
  uVar4 = (ushort)*(byte *)((uint3)(uVar2 + 1) + (uint3)param_2 * 0x4000);
  uVar2 = uVar4 - uVar5;
  if (uVar5 <= uVar4) {
    iVar3 = (uint)uVar2 * (uint)v_lib_axis_a_frac;
    return (ushort)(iVar3 + (uint)CONCAT12(bVar1,(short)iVar3) >> 0x10);
  }
  iVar3 = (uint)-uVar2 * (uint)v_lib_axis_a_frac;
  uVar2 = (ushort)iVar3;
  return (uVar5 - (short)((uint)iVar3 >> 0x10)) - (ushort)CARRY2(uVar2,uVar2);
}


/* ---- disassembly ----
0a3168  movbz r2,0xcc45
0a316c  xorb RH4,RH4
0a316e  add r12,r2
0a3170  mov r10,0xe780
0a3174  jmpr cc_EQ,0x0a319a
0a3176  extp r13, #0x2
0a3178  movb RL4,[r12+]
0a317a  movb RL2,[r12]
0a317c  sub r2,r4
0a317e  jmpr cc_NC,0x0a318e
0a3180  neg r2
0a3182  mulu r2,r10
0a3184  add 0xfe0e,0xfe0e
0a3188  subc r4,0xfe0c
0a318c  rets
0a318e  LAB_0a318e: mulu r2,r10
0a3190  add 0xfe0e,0xfe0e
0a3194  addc r4,0xfe0c
0a3198  rets
0a319a  LAB_0a319a: extp r13, #0x1
0a319c  movb RL4,[r12]
0a319e  rets
*/
