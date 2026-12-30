// ccp_copy_ranges @ 0a4bac  (54 bytes)

/* Copies bytes from 6B-entry {off14, page, len} table [R13] via EXTP until len==0 into [R12++],
   returning total bytes copied */

short ccp_copy_ranges(ushort param_1,ushort param_2)

{
  ushort uVar1;
  uint3 uVar2;
  ushort uVar3;
  short sVar4;
  short sVar5;
  
  sVar5 = 0;
  while (*(short *)((uint3)(param_2 + 4 & 0x3fff) + 0xf0000) != 0) {
    uVar3 = *(ushort *)((uint3)(param_2 & 0x3fff) + 0xf0000);
    uVar1 = *(ushort *)((uint3)(param_2 + 2 & 0x3fff) + 0xf0000);
    for (sVar4 = *(short *)((uint3)(param_2 + 4 & 0x3fff) + 0xf0000); sVar4 != 0; sVar4 = sVar4 + -1
        ) {
      uVar2 = (uint3)uVar3;
      uVar3 = uVar3 + 1;
      *(undefined1 *)((uint3)(param_1 & 0x3fff) + 0xf0000) =
           *(undefined1 *)(uVar2 + (uint3)uVar1 * 0x4000);
      param_1 = param_1 + 1;
      sVar5 = sVar5 + 1;
    }
    param_2 = param_2 + 6;
  }
  return sVar5;
}


/* ---- disassembly ----
0a4bac  mov [-r0],r9
0a4bae  mov [-r0],r8
0a4bb0  mov r15,#0x0
0a4bb2  jmpr cc_UC,0x0a4bd2
0a4bb4  LAB_0a4bb4: mov r8,[r13]
0a4bb6  mov r9,[r13+#0x2]
0a4bba  mov r14,[r13+#0x4]
0a4bbe  jmpr cc_UC,0x0a4bcc
0a4bc0  LAB_0a4bc0: extp r9, #0x1
0a4bc2  movb RL4,[r8+]
0a4bc4  movb [r12],RL4
0a4bc6  add r12,#0x1
0a4bc8  add r15,#0x1
0a4bca  sub r14,#0x1
0a4bcc  LAB_0a4bcc: cmp r14,#0x0
0a4bce  jmpr cc_NE,0x0a4bc0
0a4bd0  add r13,#0x6
0a4bd2  LAB_0a4bd2: mov r4,[r13+#0x4]
0a4bd6  cmp r4,#0x0
0a4bd8  jmpr cc_NE,0x0a4bb4
0a4bda  mov r4,r15
0a4bdc  mov r8,[r0+]
0a4bde  mov r9,[r0+]
0a4be0  rets
*/
