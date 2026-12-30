// sys_task_1c_misf_diag_evt @ 0cbca2  (6 bytes)

/* Task 0x1C (per-rev event bit 7 -> Q1): calls 0b140a (misfire OBD readiness/status update) */

void sys_task_1c_misf_diag_evt(void)

{
  obd_simcond_misf_eval();
  return;
}


/* ---- disassembly ----
0cbca2  calls 0x0b140a
0cbca6  rets
*/
