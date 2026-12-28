// lib_step2d_u8_x8y8 @ 0a4084  (108 bytes)

/* 2D step lookup: byte data, byte x (RL13), byte y (RL14) */

undefined1 lib_step2d_u8_x8y8(ushort param_1,byte param_2,byte param_3)

{
  byte *pbVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  byte *pbVar5;
  byte *pbVar6;
  
  pbVar6 = *(byte **)((uint3)(param_1 & 0x3fff) + 0x70000);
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
      goto LAB_0a40c0;
    }
  }
  else {
LAB_0a40c0:
    pbVar6 = pbVar6 + ((short)pbVar5 - (short)(uVar2 + 1)) * uVar4;
  }
  pbVar5 = (byte *)(uVar4 + uVar3);
  if (param_3 < *pbVar5) {
    pbVar1 = (byte *)(uVar3 + 1);
    if (param_3 == *pbVar1 || param_3 < *pbVar1) goto LAB_0a40e6;
    do {
      pbVar5 = pbVar5 + -1;
    } while (param_3 < *pbVar5);
  }
  pbVar6 = pbVar5 + ((short)pbVar6 - (short)(uVar3 + 1));
LAB_0a40e6:
  DPP0 = 0x1c;
  return *(undefined1 *)
          (ZEXT23(pbVar6) + (uint3)*(ushort *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) * 0x4000);
}


/* ---- disassembly ----
0a4084  mov r10,[r12]
0a4086  mov r2,[r12+#0x4]
0a408a  mov r3,[r12+#0x8]
0a408e  mov r5,[r12+#0x6]
0a4092  mov r11,[r12+#0xa]
0a4096  mov r12,[r12+#0x2]
0a409a  mov 0xfe00,r11
0a409e  nop
0a40a0  movb RL4,[r3]
0a40a2  movbz r15,RL4
0a40a4  mov 0xfe00,r5
0a40a8  mov r4,r13
0a40aa  movb RL1,[r2]
0a40ac  movbz r1,RL1
0a40ae  add r1,r2
0a40b0  add r2,#0x1
0a40b2  cmpb RL4,[r1]
0a40b4  jmpr cc_NC,0x0a40c0
0a40b6  cmpb RL4,[r2]
0a40b8  jmpr cc_ULE,0x0a40c8
0a40ba  LAB_0a40ba: sub r1,#0x1
0a40bc  cmpb RL4,[r1]
0a40be  jmpr cc_C,0x0a40ba
0a40c0  LAB_0a40c0: sub r1,r2
0a40c2  mulu r1,r15
0a40c4  caseD_b9: add r10,0xfe0e
0a40c8  LAB_0a40c8: mov 0xfe00,r11
0a40cc  mov r4,r14
0a40ce  caseD_c9: mov r1,r15
0a40d0  add r1,r3
0a40d2  add r3,#0x1
0a40d4  cmpb RL4,[r1]
0a40d6  jmpr cc_NC,0x0a40e2
0a40d8  cmpb RL4,[r3]
0a40da  caseD_e9: jmpr cc_ULE,0x0a40e6
0a40dc  LAB_0a40dc: sub r1,#0x1
0a40de  cmpb RL4,[r1]
0a40e0  jmpr cc_C,0x0a40dc
0a40e2  LAB_0a40e2: sub r1,r3
0a40e4  add r10,r1
0a40e6  LAB_0a40e6: extp r12, #0x1
0a40e8  movb RL4,[r10]
0a40ea  mov 0xfe00,#0x1c
0a40ee  rets
*/
