// obd_task_100ms_group @ 0b03d2  (10 bytes)

/* 100 ms ctrl task (0x27): calls MIL state machine (0b0c10) & incremental readiness scan
   (obd_readiness_step_wrap 0b220a) */

void obd_task_100ms_group(void)

{
  obd_mil_sm_eval();
  obd_readiness_step_wrap();
  return;
}


/* ---- disassembly ----
0b03d2  calls 0x0b0c10
0b03d6  calls 0x0b220a
0b03da  rets
*/
