// tq_task_86_actuators @ 0ce7d2  (30 bytes)

/* task 0x86 (10 ms Q2): tq_antijerk_enable/antijerk, idle_pd_ctrl, tq_to_air_and_spark,
   tq_cyl_cut_request, thr_setpoint_task, ign_tq_req_grad */

void tq_task_86_actuators(void)

{
  tq_antijerk_enable();
  tq_antijerk();
  idle_pd_ctrl();
  tq_to_air_and_spark();
  tq_cyl_cut_request();
  thr_setpoint_task();
  ign_tq_req_grad();
  return;
}


/* ---- disassembly ----
0ce7d2  calls 0x0d2758
0ce7d6  calls 0x0d23ee
0ce7da  calls 0x0bb648
0ce7de  calls 0x0d0d0a
0ce7e2  calls 0x0d3a22
0ce7e6  calls 0x0d06a0
0ce7ea  calls 0x0bac5c
0ce7ee  rets
*/
