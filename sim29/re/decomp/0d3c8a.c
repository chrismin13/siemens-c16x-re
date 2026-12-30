// fuel_task_100ms_coord @ 0d3c8a  (14 bytes)

/* 100 ms (task 0x26 0d2992) fuel slow coordinator: calls 0aff82, per-cyl injector trim 0d480c,
   hot-soak vapor/restart detector 0d4228 */

void fuel_task_100ms_coord(void)

{
  fuel_baro_aux_100ms();
  fuel_cyl_trim_100ms();
  fuel_hotsoak_detect_100ms();
  return;
}


/* ---- disassembly ----
0d3c8a  calls 0x0aff82
0d3c8e  calls 0x0d480c
0d3c92  calls 0x0d4228
0d3c96  rets
*/
