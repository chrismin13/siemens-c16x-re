// sys_word_sum32 @ 0e827e  (44 bytes)

/* Accumulates R14 16-bit words from far address (R12 offset, R13 seg) into 32-bit running sum at
   [R15] (used by sys_l2_romtest_step 0e8080) */

void sys_word_sum32(ushort param_1,ushort param_2,short param_3,ushort param_4)

{
  bool bVar1;
  ushort uVar2;
  ushort uVar3;
  short sVar4;
  
  uVar3 = *(ushort *)((uint3)(param_4 & 0x3fff) + 0xf0000);
  sVar4 = *(short *)((uint3)(param_4 + 2 & 0x3fff) + 0xf0000);
  for (; param_3 != 0; param_3 = param_3 + -1) {
    uVar2 = *(ushort *)((uint3)param_1 + (uint3)param_2 * 0x10000);
    bVar1 = CARRY2(uVar3,uVar2);
    uVar3 = uVar3 + uVar2;
    sVar4 = sVar4 + (ushort)bVar1;
    bVar1 = 0xfffd < param_1;
    param_1 = param_1 + 2;
    param_2 = param_2 + bVar1;
  }
  *(short *)((uint3)(param_4 + 2 & 0x3fff) + 0xf0000) = sVar4;
  *(ushort *)((uint3)(param_4 & 0x3fff) + 0xf0000) = uVar3;
  return;
}


/* ---- disassembly ----
0e827e  mov [-r0],r9
0e8280  mov [-r0],r8
0e8282  mov r8,[r15]
0e8284  mov r9,[r15+#0x2]
0e8288  jmpr cc_UC,0x0e829a
0e828a  LAB_0e828a: exts r13, #0x1
0e828c  mov r4,[r12]
0e828e  mov r5,#0x0
0e8290  add r8,r4
0e8292  addc r9,r5
0e8294  add r12,#0x2
0e8296  addc r13,#0x0
0e8298  sub r14,#0x1
0e829a  LAB_0e829a: cmp r14,#0x0
0e829c  jmpr cc_NE,0x0e828a
0e829e  mov [r15+#0x2],r9
0e82a2  mov [r15],r8
0e82a4  mov r8,[r0+]
0e82a6  mov r9,[r0+]
0e82a8  rets
*/
