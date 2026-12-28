// lib_step2d_u8_x8y16 @ 0a40f0  (108 bytes)

/* 2D step lookup: byte data, byte x (RL13), word y (R14) */

undefined1 lib_step2d_u8_x8y16(ushort param_1,byte param_2,ushort param_3)

{
  ushort *puVar1;
  byte *pbVar2;
  short sVar3;
  ushort uVar4;
  ushort uVar5;
  byte *pbVar6;
  ushort *puVar7;
  ushort uVar8;
  
  uVar8 = *(ushort *)((uint3)(param_1 & 0x3fff) + 0x70000);
  uVar4 = *(ushort *)((uint3)(param_1 + 4 & 0x3fff) + 0x70000);
  uVar5 = *(ushort *)((uint3)(param_1 + 8 & 0x3fff) + 0x70000);
  sVar3 = *(short *)((uint3)(uVar5 & 0x3fff) + 0x70000);
  pbVar6 = (byte *)(*(byte *)((uint3)(uVar4 & 0x3fff) + 0x70000) + uVar4);
  if (param_2 < *pbVar6) {
    pbVar2 = (byte *)(uVar4 + 1);
    if (param_2 != *pbVar2 && *pbVar2 <= param_2) {
      do {
        pbVar6 = pbVar6 + -1;
      } while (param_2 < *pbVar6);
      goto LAB_0a412a;
    }
  }
  else {
LAB_0a412a:
    uVar8 = uVar8 + ((short)pbVar6 - (short)(uVar4 + 1)) * sVar3;
  }
  puVar7 = (ushort *)(sVar3 * 2 + uVar5);
  if (param_3 < *puVar7) {
    puVar1 = (ushort *)(uVar5 + 2);
    if (param_3 == *puVar1 || param_3 < *puVar1) goto LAB_0a4152;
    do {
      puVar7 = puVar7 + -1;
    } while (param_3 < *puVar7);
  }
  uVar8 = uVar8 + ((ushort)((short)puVar7 - (short)(uVar5 + 2)) >> 1);
LAB_0a4152:
  DPP0 = 0x1c;
  return *(undefined1 *)
          ((uint3)uVar8 + (uint3)*(ushort *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) * 0x4000);
}


/* ---- disassembly ----
0a40f0  mov r10,[r12]
0a40f2  mov r2,[r12+#0x4]
0a40f6  mov r3,[r12+#0x8]
0a40fa  mov r5,[r12+#0x6]
0a40fe  mov r11,[r12+#0xa]
0a4102  caseD_a9: mov r12,[r12+#0x2]
0a4106  mov 0xfe00,r11
0a410a  nop
0a410c  mov r15,[r3]
0a410e  mov 0xfe00,r5
0a4112  mov r4,r13
0a4114  movb RL1,[r2]
0a4116  caseD_f3: movbz r1,RL1
0a4118  add r1,r2
0a411a  add r2,#0x1
0a411c  caseD_f9: cmpb RL4,[r1]
0a411e  jmpr cc_NC,0x0a412a
0a4120  cmpb RL4,[r2]
0a4122  jmpr cc_ULE,0x0a4132
0a4124  LAB_0a4124: sub r1,#0x1
0a4126  cmpb RL4,[r1]
0a4128  jmpr cc_C,0x0a4124
0a412a  LAB_0a412a: sub r1,r2
0a412c  mulu r1,r15
0a412e  add r10,0xfe0e
0a4132  LAB_0a4132: mov 0xfe00,r11
0a4136  mov r1,r15
0a4138  shl r1,#0x1
0a413a  add r1,r3
0a413c  add r3,#0x2
0a413e  cmp r14,[r1]
0a4140  jmpr cc_NC,0x0a414c
0a4142  cmp r14,[r3]
0a4144  jmpr cc_ULE,0x0a4152
0a4146  LAB_0a4146: sub r1,#0x2
0a4148  cmp r14,[r1]
0a414a  jmpr cc_C,0x0a4146
0a414c  LAB_0a414c: sub r1,r3
0a414e  shr r1,#0x1
0a4150  add r10,r1
0a4152  LAB_0a4152: extp r12, #0x1
0a4154  movb RL4,[r10]
0a4156  mov 0xfe00,#0x1c
0a415a  rets
*/
