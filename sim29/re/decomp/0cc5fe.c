// sys_wdm_qa_cnt_dec @ 0cc5fe  (16 bytes)

/* Level-3 WDM Q/A self-test byte debounce decrement helper (-1 down to 0) */

void sys_wdm_qa_cnt_dec(ushort param_1)

{
  char cVar1;
  
  cVar1 = *(char *)((uint3)(param_1 & 0x3fff) + 0xf0000);
  if (cVar1 != '\0') {
    *(char *)((uint3)(param_1 & 0x3fff) + 0xf0000) = cVar1 + -1;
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
