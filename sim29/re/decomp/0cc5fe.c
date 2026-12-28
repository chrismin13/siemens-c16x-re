// FUN_0cc5fe @ 0cc5fe  (16 bytes)

void FUN_0cc5fe(ushort param_1)

{
  if (*(char *)(uint3)param_1 != '\0') {
    *(char *)(uint3)param_1 = *(char *)(uint3)param_1 + -1;
  }
  return;
}


/* ---- disassembly ----
0cc5fe  mov [-r0],r6
0cc600  movb RL6,[r12]
0cc602  cmpb RL6,#0x0
0cc604  jmpr cc_EQ,0x0cc60a
0cc606  subb RL6,#0x1
0cc608  movb [r12],RL6
0cc60a  LAB_0cc60a: mov r6,[r0+]
0cc60c  rets
*/
