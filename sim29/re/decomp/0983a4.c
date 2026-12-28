// FUN_0983a4 @ 0983a4  (108 bytes)

undefined1 FUN_0983a4(ushort param_1,byte param_2,byte param_3)

{
  byte *pbVar1;
  ushort uVar2;
  ushort uVar3;
  byte *pbVar4;
  byte *pbVar5;
  
  pbVar5 = *(byte **)(uint3)param_1;
  uVar2 = *(ushort *)(uint3)(param_1 + 4);
  uVar3 = *(ushort *)(uint3)(param_1 + 8);
  DPP0 = *(undefined2 *)(uint3)(param_1 + 10);
  DPP0 = *(undefined2 *)(uint3)(param_1 + 6);
  pbVar4 = (byte *)(*(byte *)(uint3)uVar2 + uVar2);
  if (param_2 < *pbVar4) {
    pbVar1 = (byte *)(uVar2 + 1);
    if (param_2 != *pbVar1 && *pbVar1 <= param_2) {
      do {
        pbVar4 = pbVar4 + -1;
      } while (param_2 < *pbVar4);
      goto LAB_0983e0;
    }
  }
  else {
LAB_0983e0:
    pbVar5 = pbVar5 + ((short)pbVar4 - (short)(uVar2 + 1)) * (ushort)*(byte *)(uint3)uVar3;
  }
  DPP0 = *(undefined2 *)(uint3)(param_1 + 10);
  pbVar4 = (byte *)(*(byte *)(uint3)uVar3 + uVar3);
  if (param_3 < *pbVar4) {
    pbVar1 = (byte *)(uVar3 + 1);
    if (param_3 == *pbVar1 || param_3 < *pbVar1) goto LAB_098406;
    do {
      pbVar4 = pbVar4 + -1;
    } while (param_3 < *pbVar4);
  }
  pbVar5 = pbVar4 + ((short)pbVar5 - (short)(uVar3 + 1));
LAB_098406:
  DPP0 = 0x3c;
  return *(undefined1 *)(ZEXT23(pbVar5) + (uint3)*(ushort *)(uint3)(param_1 + 2) * 0x4000);
}


/* ---- disassembly ----
0983a4  mov r10,[r12]
0983a6  mov r2,[r12+#0x4]
0983aa  mov r3,[r12+#0x8]
0983ae  mov r5,[r12+#0x6]
0983b2  mov r11,[r12+#0xa]
0983b6  mov r12,[r12+#0x2]
0983ba  mov 0xfe00,r11
0983be  nop
0983c0  movb RL4,[r3]
0983c2  movbz r15,RL4
0983c4  mov 0xfe00,r5
0983c8  mov r4,r13
0983ca  movb RL1,[r2]
0983cc  movbz r1,RL1
0983ce  add r1,r2
0983d0  add r2,#0x1
0983d2  cmpb RL4,[r1]
0983d4  jmpr cc_NC,0x0983e0
0983d6  cmpb RL4,[r2]
0983d8  jmpr cc_ULE,0x0983e8
0983da  LAB_0983da: sub r1,#0x1
0983dc  cmpb RL4,[r1]
0983de  jmpr cc_C,0x0983da
0983e0  LAB_0983e0: sub r1,r2
0983e2  mulu r1,r15
0983e4  add r10,0xfe0e
0983e8  LAB_0983e8: mov 0xfe00,r11
0983ec  mov r4,r14
0983ee  mov r1,r15
0983f0  add r1,r3
0983f2  add r3,#0x1
0983f4  cmpb RL4,[r1]
0983f6  jmpr cc_NC,0x098402
0983f8  cmpb RL4,[r3]
0983fa  jmpr cc_ULE,0x098406
0983fc  LAB_0983fc: sub r1,#0x1
0983fe  cmpb RL4,[r1]
098400  jmpr cc_C,0x0983fc
098402  LAB_098402: sub r1,r3
098404  add r10,r1
098406  LAB_098406: extp r12, #0x1
098408  movb RL4,[r10]
09840a  mov 0xfe00,#0x3c
09840e  rets
*/
