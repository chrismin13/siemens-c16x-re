// sys_call_acf66_acb62 @ 0d5376  (10 bytes)

/* 1 ms: reads the throttle sensors and target (0acf66), then moves the throttle (0acb62). Task 0x90
    */

void sys_call_acf66_acb62(void)

{
  thr_tps_task();
  thr_pos_controller();
  return;
}


/* ---- disassembly ----
0d5376  calls 0x0acf66
0d537a  calls 0x0acb62
0d537e  rets
*/
