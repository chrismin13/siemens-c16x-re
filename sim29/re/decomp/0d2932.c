// sys_task_2f_10ms_cam_misc @ 0d2932  (14 bytes)

/* Task 0x2F (10 ms Q2 cam flush & misc): 0ab5ce, 0ce3d8, cam_flush_enable_mgr 0bcd7e */

void sys_task_2f_10ms_cam_misc(void)

{
  odo_dist_10ms();
  lam_trim_diag_20ms();
  cam_flush_enable_mgr();
  return;
}


/* ---- disassembly ----
0d2932  calls 0x0ab5ce
0d2936  calls 0x0ce3d8
0d293a  calls 0x0bcd7e
0d293e  rets
*/
