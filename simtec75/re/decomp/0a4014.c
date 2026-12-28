// lib_step1d_u8_x16 @ 0a4014  (54 bytes)

/* 1D step lookup: byte data, word axis, x=R13 */

undefined1 lib_step1d_u8_x16(ushort param_1,ushort param_2)

{
  ushort *puVar1;
  short *psVar2;
  ushort *puVar3;
  ushort uVar4;
  
  uVar4 = *(ushort *)((uint3)(param_1 & 0x3fff) + 0x70000);
  psVar2 = *(short **)((uint3)(param_1 + 4 & 0x3fff) + 0x70000);
  puVar3 = (ushort *)((short)psVar2 + *psVar2 + *psVar2);
  if (param_2 < *puVar3) {
    puVar1 = (ushort *)(psVar2 + 1);
    if (param_2 == *puVar1 || param_2 < *puVar1) goto LAB_0a4040;
    do {
      puVar3 = puVar3 + -1;
    } while (param_2 < *puVar3);
  }
  uVar4 = uVar4 + ((ushort)((short)puVar3 - (short)(psVar2 + 1)) >> 1);
LAB_0a4040:
  DPP0 = 0x1c;
  return *(undefined1 *)
          ((uint3)uVar4 + (uint3)*(ushort *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) * 0x4000);
}


/* ---- disassembly ----
0a4014  mov r10,[r12]
0a4016  mov r2,[r12+#0x4]
0a401a  mov r5,[r12+#0x6]
0a401e  mov r12,[r12+#0x2]
0a4022  mov 0xfe00,r5
0a4026  mov r1,r2
0a4028  add r1,[r2]
0a402a  add r1,[r2+]
0a402c  cmp r13,[r1]
0a402e  jmpr cc_NC,0x0a403a
0a4030  cmp r13,[r2]
0a4032  jmpr cc_ULE,0x0a4040
0a4034  LAB_0a4034: sub r1,#0x2
0a4036  cmp r13,[r1]
0a4038  jmpr cc_C,0x0a4034
0a403a  LAB_0a403a: sub r1,r2
0a403c  shr r1,#0x1
0a403e  add r10,r1
0a4040  LAB_0a4040: extp r12, #0x1
0a4042  movb RL4,[r10]
0a4044  mov 0xfe00,#0x1c
0a4048  rets
*/
