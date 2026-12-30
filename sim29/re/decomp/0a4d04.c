// ccp_far_write_u32 @ 0a4d04  (10 bytes)

/* Writes 32-bit value (R14, R15) to far segment address R13:R12 using EXTS */

void ccp_far_write_u32(ushort param_1,ushort param_2,undefined2 param_3,undefined2 param_4)

{
  *(undefined2 *)((uint3)param_1 + (uint3)param_2 * 0x10000) = param_3;
  *(undefined2 *)((uint3)(param_1 + 2) + (uint3)param_2 * 0x10000) = param_4;
  return;
}


/* ---- disassembly ----
0a4d04  exts r13, #0x3
0a4d06  mov [r12],r14
0a4d08  add r12,#0x2
0a4d0a  mov [r12],r15
0a4d0c  rets
*/
