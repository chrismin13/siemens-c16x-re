// sys_pair16_write @ 099a4c  (10 bytes)

/* store word R14 at [R12] and check word R14-0x6393 at [R13] */

void sys_pair16_write(ushort param_1,ushort param_2,short param_3)

{
  *(short *)((uint3)(param_1 & 0x3fff) + 0x70000) = param_3;
  *(short *)((uint3)(param_2 & 0x3fff) + 0x70000) = param_3 + -0x6393;
  return;
}


/* ---- disassembly ----
099a4c  mov [r12],r14
099a4e  sub r14,#0x6393
099a52  mov [r13],r14
099a54  rets
*/
