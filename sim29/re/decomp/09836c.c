// lib_step1d_u8_x8 @ 09836c  (56 bytes)

/* 1D step lookup: u8 data, u8 axis, x=RL13 -> data[largest i with a[i]<=x] */

undefined1 lib_step1d_u8_x8(ushort param_1,byte param_2)

{
  byte *pbVar1;
  ushort uVar2;
  byte *pbVar3;
  byte *pbVar4;
  
  pbVar4 = *(byte **)((uint3)(param_1 & 0x3fff) + 0xf0000);
  uVar2 = *(ushort *)((uint3)(param_1 + 4 & 0x3fff) + 0xf0000);
  DPP0 = *(undefined2 *)((uint3)(param_1 + 6 & 0x3fff) + 0xf0000);
  pbVar3 = (byte *)(*(byte *)((uint3)(uVar2 & 0x3fff) + 0xf0000) + uVar2);
  if (param_2 < *pbVar3) {
    pbVar1 = (byte *)(uVar2 + 1);
    if (param_2 == *pbVar1 || param_2 < *pbVar1) goto LAB_09839a;
    do {
      pbVar3 = pbVar3 + -1;
    } while (param_2 < *pbVar3);
  }
  pbVar4 = pbVar3 + ((short)pbVar4 - (short)(uVar2 + 1));
LAB_09839a:
  DPP0 = 0x3c;
  return *(undefined1 *)
          (ZEXT23(pbVar4) + (uint3)*(ushort *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000) * 0x4000);
}


/* ---- disassembly ----
09836c  mov r10,[r12]
09836e  mov r2,[r12+#0x4]
098372  mov r5,[r12+#0x6]
098376  mov r12,[r12+#0x2]
09837a  mov 0xfe00,r5
09837e  mov r4,r13
098380  movb RL1,[r2]
098382  movbz r1,RL1
098384  add r1,r2
098386  add r2,#0x1
098388  cmpb RL4,[r1]
09838a  jmpr cc_NC,0x098396
09838c  cmpb RL4,[r2]
09838e  jmpr cc_ULE,0x09839a
098390  LAB_098390: sub r1,#0x1
098392  cmpb RL4,[r1]
098394  jmpr cc_C,0x098390
098396  LAB_098396: sub r1,r2
098398  add r10,r1
09839a  LAB_09839a: extp r12, #0x1
09839c  movb RL4,[r10]
09839e  mov 0xfe00,#0x3c
0983a2  rets
*/
