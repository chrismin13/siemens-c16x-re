// sys_task_13_10ms_ign_diag @ 0d2882  (18 bytes)

/* Task 0x13 (10 ms Q1 ign & coil diag): 0aff9a, crank spark 0b2d08, spark eff 0b30dc, coil diag
   eval 0e63e0 */

void sys_task_13_10ms_ign_diag(void)

{
  ign_start_adv();
  ign_cyl_angle_crank();
  ign_task_spark_eff();
  ign_coil_diag_eval();
  return;
}


/* ---- disassembly ----
0d2882  calls 0x0aff9a
0d2886  calls 0x0b2d08
0d288a  calls 0x0b30dc
0d288e  calls 0x0e63e0
0d2892  rets
*/
