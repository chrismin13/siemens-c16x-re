// lib_step2d_u16_x8y8 @ 0a415c  (112 bytes)

/* 2D step lookup: word data, byte x (RL13), byte y (RL14) */

undefined2 lib_step2d_u16_x8y8(ushort param_1,byte param_2,byte param_3)

{
  byte *pbVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  byte *pbVar5;
  ushort uVar6;
  
  uVar6 = *(ushort *)((uint3)(param_1 & 0x3fff) + 0x70000);
  uVar2 = *(ushort *)((uint3)(param_1 + 4 & 0x3fff) + 0x70000);
  uVar3 = *(ushort *)((uint3)(param_1 + 8 & 0x3fff) + 0x70000);
  uVar4 = (ushort)*(byte *)((uint3)(uVar3 & 0x3fff) + 0x70000);
  pbVar5 = (byte *)(*(byte *)((uint3)(uVar2 & 0x3fff) + 0x70000) + uVar2);
  if (param_2 < *pbVar5) {
    pbVar1 = (byte *)(uVar2 + 1);
    if (param_2 != *pbVar1 && *pbVar1 <= param_2) {
      do {
        pbVar5 = pbVar5 + -1;
      } while (param_2 < *pbVar5);
      goto LAB_0a4198;
    }
  }
  else {
LAB_0a4198:
    uVar6 = uVar6 + ((short)pbVar5 - (short)(uVar2 + 1)) * 2 * uVar4;
  }
  pbVar5 = (byte *)(uVar4 + uVar3);
  if (param_3 < *pbVar5) {
    pbVar1 = (byte *)(uVar3 + 1);
    if (param_3 == *pbVar1 || param_3 < *pbVar1) goto LAB_0a41c2;
    do {
      pbVar5 = pbVar5 + -1;
    } while (param_3 < *pbVar5);
  }
  uVar6 = uVar6 + ((short)pbVar5 - (short)(uVar3 + 1)) * 2;
LAB_0a41c2:
  DPP0 = 0x1c;
  return *(undefined2 *)
          ((uint3)uVar6 + (uint3)*(ushort *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) * 0x4000);
}


/* ---- disassembly ----
0a415c  mov r10,[r12]
0a415e  mov r2,[r12+#0x4]
0a4162  mov r3,[r12+#0x8]
0a4166  mov r5,[r12+#0x6]
0a416a  mov r11,[r12+#0xa]
0a416e  mov r12,[r12+#0x2]
0a4172  mov 0xfe00,r11
0a4176  nop
0a4178  movb RL4,[r3]
0a417a  movbz r15,RL4
0a417c  mov 0xfe00,r5
0a4180  mov r4,r13
0a4182  movb RL1,[r2]
0a4184  movbz r1,RL1
0a4186  add r1,r2
0a4188  add r2,#0x1
0a418a  cmpb RL4,[r1]
0a418c  jmpr cc_NC,0x0a4198
0a418e  cmpb RL4,[r2]
0a4190  jmpr cc_ULE,0x0a41a2
0a4192  LAB_0a4192: sub r1,#0x1
0a4194  cmpb RL4,[r1]
0a4196  jmpr cc_C,0x0a4192
0a4198  LAB_0a4198: sub r1,r2
0a419a  shl r1,#0x1
0a419c  mulu r1,r15
0a419e  add r10,0xfe0e
0a41a2  LAB_0a41a2: mov 0xfe00,r11
0a41a6  mov r4,r14
0a41a8  mov r1,r15
0a41aa  add r1,r3
0a41ac  add r3,#0x1
0a41ae  cmpb RL4,[r1]
0a41b0  jmpr cc_NC,0x0a41bc
0a41b2  cmpb RL4,[r3]
0a41b4  jmpr cc_ULE,0x0a41c2
0a41b6  LAB_0a41b6: sub r1,#0x1
0a41b8  cmpb RL4,[r1]
0a41ba  jmpr cc_C,0x0a41b6
0a41bc  LAB_0a41bc: sub r1,r3
0a41be  shl r1,#0x1
0a41c0  add r10,r1
0a41c2  LAB_0a41c2: extp r12, #0x1
0a41c4  mov r4,[r10]
0a41c6  mov 0xfe00,#0x1c
0a41ca  rets
*/
