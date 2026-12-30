// sys_task_31_10ms_obd_res @ 0d2980  (18 bytes)

/* Task 0x31 (10 ms Q2 OBD & idle aux reserve): 0a9b52, 0a949e, 0aaac6, tq_idle_aux_reserve 0d8a7a
    */

void sys_task_31_10ms_obd_res(void)

{
  evap_sm_10ms();
  evap_flow_duty_10ms();
  evap_pwm_drv_10ms();
  tq_idle_aux_reserve();
  return;
}


/* ---- disassembly ----
0d2980  calls 0x0a9b52
0d2984  calls 0x0a949e
0d2988  calls 0x0aaac6
0d298c  calls 0x0d8a7a
0d2990  rets
*/
