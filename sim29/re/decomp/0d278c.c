// sys_task_19_misf_subseg @ 0d278c  (18 bytes)

/* Task 0x19 (30 degCA misfire sub-segment Q1): 0cbd00, 0c9d98, 0cd5d0, inj pulsewidth latch 0d4692
    */

void sys_task_19_misf_subseg(void)

{
  misf_subseg_scale_and_dtc30();
  misf_30deg_subseg_task();
  idle_rpm_err_subseg();
  fuel_ti_subseg_latch();
  return;
}


/* ---- disassembly ----
0d278c  calls 0x0cbd00
0d2790  calls 0x0c9d98
0d2794  calls 0x0cd5d0
0d2798  calls 0x0d4692
0d279c  rets
*/
