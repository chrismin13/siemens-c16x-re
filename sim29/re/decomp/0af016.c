// FUN_0af016 @ 0af016  (70 bytes)

undefined2 FUN_0af016(short param_1,char param_2)

{
  undefined2 uVar1;
  
  if (0x21 < (byte)(param_2 - 1U)) {
    return 0;
  }
                    /* WARNING: Could not emulate address calculation at 0x0af04c */
                    /* WARNING: Treating indirect jump as call */
  uVar1 = (*(code *)((uint3)*(ushort *)((ushort)(byte)(param_2 - 1U) * 2 + 0x62a6 & 0x3fff) |
                    0xa0000))(*(undefined2 *)(uint3)(param_1 + 4),
                              *(undefined2 *)
                               (uint3)*(ushort *)
                                       (uint3)(*(short *)(uint3)(param_1 + 2) * 10 + 0x631c));
  return uVar1;
}


/* ---- disassembly ----
0af016  mov [-r0],r9
0af018  mov [-r0],r6
0af01a  sub r0,#0x4
0af01c  mov r15,[r12+#0x2]
0af020  mov r6,r15
0af022  shl r6,#0x2
0af024  add r6,r15
0af026  shl r6,#0x1
0af028  mov r9,[r6+#0x631c]
0af02c  mov r4,r12
0af02e  add r4,#0x4
0af030  mov [r0],[r4]
0af032  mov r5,[r9]
0af034  mov [r0+#0x2],r5
0af038  mov r4,r13
0af03a  subb RL4,#0x1
0af03c  cmpb RL4,#0x21
0af040  jmpa cc_UGT,0x0af226
0af044  movbz r4,RL4
0af046  shl r4,#0x1
0af048  add r4,#0x62a6
0af04c  mov r4,[r4]
0af04e  jmpi cc_UC,[r4]
0af226  LAB_0af226: mov r14,#0x0
0af228  mov r4,r14
0af22a  add r0,#0x4
0af22c  mov r6,[r0+]
0af22e  mov r9,[r0+]
0af230  rets
*/
