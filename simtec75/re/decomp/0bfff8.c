// sys_call_far_r4r5 @ 0bfff8  (6 bytes)

/* indirect far call trampoline (push R5; push R4; RETS) */

void sys_call_far_r4r5(void)

{
  return;
}


/* ---- disassembly ----
0bfff8  push r5
0bfffa  push r4
0bfffc  rets
*/
