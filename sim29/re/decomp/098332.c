// lib_step1d_u16_x8 @ 098332  (58 bytes)

/* 1D step lookup: u16 data, u8 axis, x=RL13 -> data[largest i with a[i]<=x] */

undefined2 lib_step1d_u16_x8(ushort param_1,byte param_2)

{
  byte *pbVar1;
  ushort uVar2;
  byte *pbVar3;
  ushort uVar4;
  
  uVar4 = *(ushort *)((uint3)(param_1 & 0x3fff) + 0xf0000);
  uVar2 = *(ushort *)((uint3)(param_1 + 4 & 0x3fff) + 0xf0000);
  DPP0 = *(undefined2 *)((uint3)(param_1 + 6 & 0x3fff) + 0xf0000);
  pbVar3 = (byte *)(*(byte *)((uint3)(uVar2 & 0x3fff) + 0xf0000) + uVar2);
  if (param_2 < *pbVar3) {
    pbVar1 = (byte *)(uVar2 + 1);
    if (param_2 == *pbVar1 || param_2 < *pbVar1) goto LAB_098362;
    do {
      pbVar3 = pbVar3 + -1;
    } while (param_2 < *pbVar3);
  }
  uVar4 = uVar4 + ((short)pbVar3 - (short)(uVar2 + 1)) * 2;
LAB_098362:
  DPP0 = 0x3c;
  return *(undefined2 *)
          ((uint3)uVar4 + (uint3)*(ushort *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000) * 0x4000);
}


/* ---- disassembly ----
098332  mov r10,[r12]
098334  mov r2,[r12+#0x4]
098338  mov r5,[r12+#0x6]
09833c  mov r12,[r12+#0x2]
098340  mov 0xfe00,r5
098344  mov r4,r13
098346  movb RL1,[r2]
098348  movbz r1,RL1
09834a  add r1,r2
09834c  add r2,#0x1
09834e  cmpb RL4,[r1]
098350  jmpr cc_NC,0x09835c
098352  cmpb RL4,[r2]
098354  jmpr cc_ULE,0x098362
098356  LAB_098356: sub r1,#0x1
098358  cmpb RL4,[r1]
09835a  jmpr cc_C,0x098356
09835c  LAB_09835c: sub r1,r2
09835e  shl r1,#0x1
098360  add r10,r1
098362  LAB_098362: extp r12, #0x1
098364  mov r4,[r10]
098366  mov 0xfe00,#0x3c
09836a  rets
*/
