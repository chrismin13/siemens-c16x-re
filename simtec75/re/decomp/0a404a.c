// lib_step1d_u16_x8 @ 0a404a  (58 bytes)

/* 1D step lookup: word data, byte axis, x=RL13 */

undefined2 lib_step1d_u16_x8(ushort param_1,byte param_2)

{
  byte *pbVar1;
  ushort uVar2;
  byte *pbVar3;
  ushort uVar4;
  
  uVar4 = *(ushort *)((uint3)(param_1 & 0x3fff) + 0x70000);
  uVar2 = *(ushort *)((uint3)(param_1 + 4 & 0x3fff) + 0x70000);
  pbVar3 = (byte *)(*(byte *)((uint3)(uVar2 & 0x3fff) + 0x70000) + uVar2);
  if (param_2 < *pbVar3) {
    pbVar1 = (byte *)(uVar2 + 1);
    if (param_2 == *pbVar1 || param_2 < *pbVar1) goto LAB_0a407a;
    do {
      pbVar3 = pbVar3 + -1;
    } while (param_2 < *pbVar3);
  }
  uVar4 = uVar4 + ((short)pbVar3 - (short)(uVar2 + 1)) * 2;
LAB_0a407a:
  DPP0 = 0x1c;
  return *(undefined2 *)
          ((uint3)uVar4 + (uint3)*(ushort *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) * 0x4000);
}


/* ---- disassembly ----
0a404a  mov r10,[r12]
0a404c  mov r2,[r12+#0x4]
0a4050  mov r5,[r12+#0x6]
0a4054  mov r12,[r12+#0x2]
0a4058  mov 0xfe00,r5
0a405c  mov r4,r13
0a405e  movb RL1,[r2]
0a4060  movbz r1,RL1
0a4062  add r1,r2
0a4064  add r2,#0x1
0a4066  cmpb RL4,[r1]
0a4068  jmpr cc_NC,0x0a4074
0a406a  cmpb RL4,[r2]
0a406c  jmpr cc_ULE,0x0a407a
0a406e  LAB_0a406e: sub r1,#0x1
0a4070  cmpb RL4,[r1]
0a4072  jmpr cc_C,0x0a406e
0a4074  LAB_0a4074: sub r1,r2
0a4076  shl r1,#0x1
0a4078  add r10,r1
0a407a  LAB_0a407a: extp r12, #0x1
0a407c  mov r4,[r10]
0a407e  mov 0xfe00,#0x1c
0a4082  rets
*/
