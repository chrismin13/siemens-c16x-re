// cam_task_1s @ 0c0b90  (18 bytes)

/* task 0x7A (1 s): update cold/warm blend (0c1cdc), park target, start count, diag temp limits */

void cam_task_1s(void)

{
  cam_cold_blend_upd();
  cam_park_target();
  cam_sol_temp_task();
  cam_diag_temp_limits();
  return;
}


/* ---- disassembly ----
0c0b90  calls 0x0c1cdc
0c0b94  calls 0x0be5d2
0c0b98  calls 0x0ab450
0c0b9c  calls 0x0bf636
0c0ba0  rets
*/
