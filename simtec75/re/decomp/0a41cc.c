// lib_step2d_u16_x16y16 @ 0a41cc  (102 bytes)

/* 2D step lookup: word data, word x (R13), word y (R14) */

undefined2 lib_step2d_u16_x16y16(ushort param_1,ushort param_2,ushort param_3)

{
  ushort *puVar1;
  short sVar2;
  short *psVar3;
  ushort uVar4;
  ushort *puVar5;
  ushort uVar6;
  
  uVar6 = *(ushort *)((uint3)(param_1 & 0x3fff) + 0x70000);
  psVar3 = *(short **)((uint3)(param_1 + 4 & 0x3fff) + 0x70000);
  uVar4 = *(ushort *)((uint3)(param_1 + 8 & 0x3fff) + 0x70000);
  sVar2 = *(short *)((uint3)(uVar4 & 0x3fff) + 0x70000);
  puVar5 = (ushort *)((short)psVar3 + *psVar3 + *psVar3);
  if (param_2 < *puVar5) {
    puVar1 = (ushort *)(psVar3 + 1);
    if (param_2 != *puVar1 && *puVar1 <= param_2) {
      do {
        puVar5 = puVar5 + -1;
      } while (param_2 < *puVar5);
      goto LAB_0a4202;
    }
  }
  else {
LAB_0a4202:
    uVar6 = uVar6 + ((short)puVar5 - (short)(psVar3 + 1)) * sVar2;
  }
  puVar5 = (ushort *)(sVar2 * 2 + uVar4);
  if (param_3 < *puVar5) {
    puVar1 = (ushort *)(uVar4 + 2);
    if (param_3 == *puVar1 || param_3 < *puVar1) goto LAB_0a4228;
    do {
      puVar5 = puVar5 + -1;
    } while (param_3 < *puVar5);
  }
  uVar6 = (short)puVar5 + (uVar6 - (short)(uVar4 + 2));
LAB_0a4228:
  DPP0 = 0x1c;
  return *(undefined2 *)
          ((uint3)uVar6 + (uint3)*(ushort *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) * 0x4000);
}


/* ---- disassembly ----
0a41cc  mov r10,[r12]
0a41ce  mov r2,[r12+#0x4]
0a41d2  mov r3,[r12+#0x8]
0a41d6  mov r5,[r12+#0x6]
0a41da  mov r11,[r12+#0xa]
0a41de  mov r12,[r12+#0x2]
0a41e2  mov 0xfe00,r11
0a41e6  nop
0a41e8  mov r15,[r3]
0a41ea  mov 0xfe00,r5
0a41ee  mov r1,r2
0a41f0  add r1,[r2]
0a41f2  add r1,[r2+]
0a41f4  cmp r13,[r1]
0a41f6  jmpr cc_NC,0x0a4202
0a41f8  cmp r13,[r2]
0a41fa  jmpr cc_ULE,0x0a420a
0a41fc  LAB_0a41fc: sub r1,#0x2
0a41fe  cmp r13,[r1]
0a4200  jmpr cc_C,0x0a41fc
0a4202  LAB_0a4202: sub r1,r2
0a4204  mulu r1,r15
0a4206  add r10,0xfe0e
0a420a  LAB_0a420a: mov 0xfe00,r11
0a420e  mov r1,r15
0a4210  shl r1,#0x1
0a4212  add r1,r3
0a4214  add r3,#0x2
0a4216  cmp r14,[r1]
0a4218  jmpr cc_NC,0x0a4224
0a421a  cmp r14,[r3]
0a421c  jmpr cc_ULE,0x0a4228
0a421e  LAB_0a421e: sub r1,#0x2
0a4220  cmp r14,[r1]
0a4222  jmpr cc_C,0x0a421e
0a4224  LAB_0a4224: sub r1,r3
0a4226  add r10,r1
0a4228  LAB_0a4228: extp r12, #0x1
0a422a  mov r4,[r10]
0a422c  mov 0xfe00,#0x1c
0a4230  rets
*/
