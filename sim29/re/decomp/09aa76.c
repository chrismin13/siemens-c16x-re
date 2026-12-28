// FUN_09aa76 @ 09aa76  (12 bytes)

void FUN_09aa76(ushort param_1,ushort param_2,short param_3)

{
  *(short *)(uint3)param_1 = param_3;
  *(short *)(uint3)param_2 = param_3 + -0x6393;
  return;
}


/* ---- disassembly ----
09aa76  mov [r12],r14
09aa78  mov r4,r14
09aa7a  sub r4,#0x6393
09aa7e  mov [r13],r4
09aa80  rets
*/
