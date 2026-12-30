// sys_triple8_write @ 09aab2  (18 bytes)

/* Stores triplicated 8-bit warm-RAM value: [R12]=R15, [R13]=R15+1, [R14]=R15+2 */

void sys_triple8_write(ushort param_1,ushort param_2,ushort param_3,char param_4)

{
  *(char *)((uint3)(param_1 & 0x3fff) + 0xf0000) = param_4;
  *(char *)((uint3)(param_2 & 0x3fff) + 0xf0000) = param_4 + '\x01';
  *(char *)((uint3)(param_3 & 0x3fff) + 0xf0000) = param_4 + '\x02';
  return;
}


/* ---- disassembly ----
09aab2  mov r4,r15
09aab4  movb [r12],RL4
09aab6  mov r4,r15
09aab8  addb RL4,#0x1
09aaba  movb [r13],RL4
09aabc  mov r4,r15
09aabe  addb RL4,#0x2
09aac0  movb [r14],RL4
09aac2  rets
*/
