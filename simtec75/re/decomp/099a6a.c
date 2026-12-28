// sys_pair8_write @ 099a6a  (12 bytes)

/* store byte at [R12] and check byte (+0x6D) at [R13] */

void sys_pair8_write(ushort param_1,ushort param_2,char param_3)

{
  *(char *)((uint3)(param_1 & 0x3fff) + 0x70000) = param_3;
  *(char *)((uint3)(param_2 & 0x3fff) + 0x70000) = param_3 + 'm';
  return;
}


/* ---- disassembly ----
099a6a  mov r1,r14
099a6c  movb [r12],RL1
099a6e  subb RL1,#0x93
099a72  movb [r13],RL1
099a74  rets
*/
