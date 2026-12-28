// FUN_09aac4 @ 09aac4  (14 bytes)

void FUN_09aac4(ushort param_1,ushort param_2,char param_3)

{
  *(char *)(uint3)param_1 = param_3;
  *(char *)(uint3)param_2 = param_3 + 'm';
  return;
}


/* ---- disassembly ----
09aac4  mov r4,r14
09aac6  movb [r12],RL4
09aac8  mov r4,r14
09aaca  subb RL4,#0x93
09aace  movb [r13],RL4
09aad0  rets
*/
