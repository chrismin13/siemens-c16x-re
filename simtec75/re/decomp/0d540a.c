// sys_call_0c7b78 @ 0d540a  (6 bytes)

/* 5 ms (task 0x42): calls the throttle motor current fault check 0c7b78 */

void sys_call_0c7b78(void)

{
  thr_diag_hbridge_5ms();
  return;
}


/* ---- disassembly ----
0d540a  calls 0x0c7b78
0d540e  rets
*/
