// ccp_write_long @ 0a9ae8  (10 bytes)

/* write 2 words to far address (DNLOAD of 4 aligned bytes) */

void ccp_write_long(ushort param_1,ushort param_2,undefined2 param_3,undefined2 param_4)

{
  *(undefined2 *)((uint3)param_1 + (uint3)param_2 * 0x10000) = param_3;
  *(undefined2 *)((uint3)(param_1 + 2) + (uint3)param_2 * 0x10000) = param_4;
  return;
}


/* ---- disassembly ----
0a9ae8  exts r13, #0x3
0a9aea  mov [r12],r14
0a9aec  add r12,#0x2
0a9aee  mov [r12],r15
0a9af0  rets
*/
