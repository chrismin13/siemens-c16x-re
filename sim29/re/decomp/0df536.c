// sys_call_far_r4r5 @ 0df536  (6 bytes)

/* indirect far-call trampoline: push r5; push r4; rets (jumps to seg R5 : off R4) */

void sys_call_far_r4r5(void)

{
  return;
}


/* ---- disassembly ----
0df536  push r5
0df538  push r4
0df53a  rets
*/
