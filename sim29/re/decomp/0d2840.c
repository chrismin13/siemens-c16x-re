// sys_task_10_10ms_air @ 0d2840  (10 bytes)

/* Task 0x10 (10 ms Q1 air/pedal): 0c8960, 0cccea */

void sys_task_10_10ms_air(void)

{
  air_charge_to_throttle();
  thr_setpoint_select_10ms();
  return;
}


/* ---- disassembly ----
0d2840  calls 0x0c8960
0d2844  calls 0x0cccea
0d2848  rets
*/
