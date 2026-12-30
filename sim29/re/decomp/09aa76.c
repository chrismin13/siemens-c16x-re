// sys_pair16_write @ 09aa76  (12 bytes)

/* Stores offset-protected 16-bit warm-RAM pair: [R12]=R14, [R13]=R14-0x6393 */

void sys_pair16_write(ushort param_1,ushort param_2,short param_3)

{
  *(short *)((uint3)(param_1 & 0x3fff) + 0xf0000) = param_3;
  *(short *)((uint3)(param_2 & 0x3fff) + 0xf0000) = param_3 + -0x6393;
  return;
}


/* ---- disassembly ----
09aa76  mov [r12],r14
09aa78  mov r4,r14
09aa7a  sub r4,#0x6393
09aa7e  mov [r13],r4
09aa80  rets
*/
