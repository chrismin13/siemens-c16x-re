// sys_task_1d_5ms_etc @ 0d27b4  (34 bytes)

/* Task 0x1D (5 ms ETC & safety Q1): 0ccee4, 09b89e, ETC adapt/TPS diag 0d5212, 09b8d4, ETC PID
   09b0a0, 0ccbb6, 09b8f4, torque/ETC dispatch 0c48e6 */

void sys_task_1d_5ms_etc(void)

{
  thr_safety_pin_ctrl_5ms();
  thr_pid_rate_sel_5ms();
  thr_adapt_sm_5ms();
  thr_limp_flag_5ms();
  thr_pid_ctrl_5ms();
  thr_track_diag_5ms();
  thr_cutoff_flag_5ms();
  lam_5ms_sched_div();
  return;
}


/* ---- disassembly ----
0d27b4  calls 0x0ccee4
0d27b8  calls 0x09b89e
0d27bc  calls 0x0d5212
0d27c0  calls 0x09b8d4
0d27c4  calls 0x09b0a0
0d27c8  calls 0x0ccbb6
0d27cc  calls 0x09b8f4
0d27d0  calls 0x0c48e6
0d27d4  rets
*/
