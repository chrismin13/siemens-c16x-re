// ccp_odt_clear @ 0a9982  (66 bytes)

/* clear R13 ODTs at R12 (16 bytes each: PID byte = R14++, 7 entry words = 0x85FE (dummy address))
   for GET_DAQ_SIZE */

void ccp_odt_clear(ushort param_1,short param_2,char param_3)

{
  for (; param_2 != 0; param_2 = param_2 + -1) {
    *(char *)((uint3)(param_1 + 1 & 0x3fff) + 0x70000) = param_3;
    *(undefined1 *)((uint3)(param_1 & 0x3fff) + 0x70000) = 0;
    *(undefined2 *)((uint3)(param_1 + 0xe & 0x3fff) + 0x70000) = 0x85fe;
    *(undefined2 *)((uint3)(param_1 + 0xc & 0x3fff) + 0x70000) = 0x85fe;
    *(undefined2 *)((uint3)(param_1 + 10 & 0x3fff) + 0x70000) = 0x85fe;
    *(undefined2 *)((uint3)(param_1 + 8 & 0x3fff) + 0x70000) = 0x85fe;
    *(undefined2 *)((uint3)(param_1 + 6 & 0x3fff) + 0x70000) = 0x85fe;
    *(undefined2 *)((uint3)(param_1 + 4 & 0x3fff) + 0x70000) = 0x85fe;
    *(undefined2 *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) = 0x85fe;
    param_1 = param_1 + 0x10;
    param_3 = param_3 + '\x01';
  }
  return;
}


/* ---- disassembly ----
0a9982  mov r15,r13
0a9984  sub r13,#0x1
0a9986  cmp r15,#0x0
0a9988  jmpr cc_EQ,0x0a99c2
0a998a  LAB_0a998a: mov r1,r14
0a998c  add r14,#0x1
0a998e  movb [r12+#0x1],RL1
0a9992  movb [r12],0xff1c
0a9996  mov r15,#0x85fe
0a999a  mov [r12+#0xe],r15
0a999e  mov [r12+#0xc],r15
0a99a2  mov [r12+#0xa],r15
0a99a6  mov [r12+#0x8],r15
0a99aa  mov [r12+#0x6],r15
0a99ae  mov [r12+#0x4],r15
0a99b2  mov [r12+#0x2],r15
0a99b6  add r12,#0x10
0a99ba  mov r15,r13
0a99bc  sub r13,#0x1
0a99be  cmp r15,#0x0
0a99c0  jmpr cc_NE,0x0a998a
0a99c2  LAB_0a99c2: rets
*/
