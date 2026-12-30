// ccp_odt_init_loop @ 0a4ba2  (58 bytes)

/* Initializes R13 CCP ODT structs (16B each at [R12]): byte0=0, byte1=PID++ (R14), 7 element
   ptrs=0x599E dummy */

void ccp_odt_init_loop(ushort param_1,short param_2,char param_3)

{
  while (param_2 != 0) {
    *(char *)((uint3)(param_1 + 1 & 0x3fff) + 0xf0000) = param_3;
    *(undefined1 *)((uint3)(param_1 & 0x3fff) + 0xf0000) = 0;
    *(undefined2 *)((uint3)(param_1 + 0xe & 0x3fff) + 0xf0000) = 0x599e;
    *(undefined2 *)((uint3)(param_1 + 0xc & 0x3fff) + 0xf0000) = 0x599e;
    *(undefined2 *)((uint3)(param_1 + 10 & 0x3fff) + 0xf0000) = 0x599e;
    *(undefined2 *)((uint3)(param_1 + 8 & 0x3fff) + 0xf0000) = 0x599e;
    *(undefined2 *)((uint3)(param_1 + 6 & 0x3fff) + 0xf0000) = 0x599e;
    *(undefined2 *)((uint3)(param_1 + 4 & 0x3fff) + 0xf0000) = 0x599e;
    *(undefined2 *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000) = 0x599e;
    param_1 = param_1 + 0x10;
    param_2 = param_2 + -1;
    param_3 = param_3 + '\x01';
  }
  return;
}


/* ---- disassembly ----
0a4b72  LAB_0a4b72: mov r4,r14
0a4b74  add r14,#0x1
0a4b76  movb [r12+#0x1],RL4
0a4b7a  movb [r12],0xff1c
0a4b7e  mov r4,#0x599e
0a4b82  mov [r12+#0xe],r4
0a4b86  mov [r12+#0xc],r4
0a4b8a  mov [r12+#0xa],r4
0a4b8e  mov [r12+#0x8],r4
0a4b92  mov [r12+#0x6],r4
0a4b96  mov [r12+#0x4],r4
0a4b9a  mov [r12+#0x2],r4
0a4b9e  add r12,#0x10
0a4ba2  mov r4,r13
0a4ba4  sub r13,#0x1
0a4ba6  cmp r4,#0x0
0a4ba8  jmpr cc_NE,0x0a4b72
0a4baa  rets
*/
