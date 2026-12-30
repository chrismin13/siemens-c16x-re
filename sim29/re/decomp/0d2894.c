// sys_task_14_10ms_tq_coord @ 0d2894  (22 bytes)

/* Task 0x14 (10 ms Q1 torque coord & anti-jerk): gear lim 0d8b4e, TCU ext 0da9be, tq coord 0da20e,
   actual tq 0d93b4, active anti-jerk 0d7168 */

void sys_task_14_10ms_tq_coord(void)

{
  tq_gear_limit_calc();
  tq_tcu_ext_intervention();
  tq_coordinator();
  tq_actual_model();
  tq_antijerk_ctrl_10ms();
  return;
}


/* ---- disassembly ----
0d2894  calls 0x0d8b4e
0d2898  calls 0x0da9be
0d289c  calls 0x0da20e
0d28a0  calls 0x0d93b4
0d28a4  calls 0x0d7168
0d28a8  rets
*/
