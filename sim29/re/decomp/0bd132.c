// cam_task_1s @ 0bd132  (18 bytes)

/* Task 0x52 (1s Q3): calls cam_cold_blend_upd (0b8d96), cam_park_target (0bb1c0), 0d4d44,
   cam_diag_temp_limits (0bbfa0; S75 twin 0c0b90) */

void cam_task_1s(void)

{
  cam_cold_warm_blend();
  cam_park_target();
  cam_oil_temp_1s();
  cam_diag_temp_limits();
  return;
}


/* ---- disassembly ----
0bd132  calls 0x0b8d96
0bd136  calls 0x0bb1c0
0bd13a  calls 0x0d4d44
0bd13e  calls 0x0bbfa0
0bd142  rets
*/
