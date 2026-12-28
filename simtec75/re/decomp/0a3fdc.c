// lib_step1d_u8_x8 @ 0a3fdc  (56 bytes)

/* 1D step lookup: byte data, byte axis, x=RL13 -> data[largest i with a[i]<=x] (i=0 below a[0]) */

undefined1 lib_step1d_u8_x8(ushort param_1,byte param_2)

{
  byte *pbVar1;
  ushort uVar2;
  byte *pbVar3;
  byte *pbVar4;
  
  pbVar4 = *(byte **)((uint3)(param_1 & 0x3fff) + 0x70000);
  uVar2 = *(ushort *)((uint3)(param_1 + 4 & 0x3fff) + 0x70000);
  pbVar3 = (byte *)(*(byte *)((uint3)(uVar2 & 0x3fff) + 0x70000) + uVar2);
  if (param_2 < *pbVar3) {
    pbVar1 = (byte *)(uVar2 + 1);
    if (param_2 == *pbVar1 || param_2 < *pbVar1) goto LAB_0a400a;
    do {
      pbVar3 = pbVar3 + -1;
    } while (param_2 < *pbVar3);
  }
  pbVar4 = pbVar3 + ((short)pbVar4 - (short)(uVar2 + 1));
LAB_0a400a:
  DPP0 = 0x1c;
  return *(undefined1 *)
          (ZEXT23(pbVar4) + (uint3)*(ushort *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) * 0x4000);
}


/* ---- disassembly ----
0a3fdc  mov r10,[r12]
0a3fde  mov r2,[r12+#0x4]
0a3fe2  mov r5,[r12+#0x6]
0a3fe6  mov r12,[r12+#0x2]
0a3fea  mov 0xfe00,r5
0a3fee  mov r4,r13
0a3ff0  movb RL1,[r2]
0a3ff2  movbz r1,RL1
0a3ff4  add r1,r2
0a3ff6  add r2,#0x1
0a3ff8  cmpb RL4,[r1]
0a3ffa  jmpr cc_NC,0x0a4006
0a3ffc  cmpb RL4,[r2]
0a3ffe  jmpr cc_ULE,0x0a400a
0a4000  LAB_0a4000: sub r1,#0x1
0a4002  cmpb RL4,[r1]
0a4004  jmpr cc_C,0x0a4000
0a4006  LAB_0a4006: sub r1,r2
0a4008  add r10,r1
0a400a  LAB_0a400a: extp r12, #0x1
0a400c  movb RL4,[r10]
0a400e  mov 0xfe00,#0x1c
0a4012  rets
*/
