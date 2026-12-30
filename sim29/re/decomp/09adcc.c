// sys_srst @ 09adcc  (6 bytes)

/* Executes C167 SRST software reset */

void sys_srst(void)

{
  __software_reset();
  return;
}


/* ---- disassembly ----
09adcc  srst
09add0  rets
*/
