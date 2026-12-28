// sys_wdm_qa_deb_dec @ 0c7380  (10 bytes)

/* decrements byte counter *R12 by 1 down to 0 */

void sys_wdm_qa_deb_dec(ushort param_1)

{
  char cVar1;
  
  cVar1 = *(char *)((uint3)(param_1 & 0x3fff) + 0x70000);
  if (cVar1 != '\0') {
    *(char *)((uint3)(param_1 & 0x3fff) + 0x70000) = cVar1 + -1;
  }
  return;
}


/* ---- disassembly ----
0c7380  movb RL1,[r12]
0c7382  jmpr cc_EQ,0x0c7388
0c7384  subb RL1,#0x1
0c7386  movb [r12],RL1
0c7388  LAB_0c7388: rets
*/
