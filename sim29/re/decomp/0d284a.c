// sys_task_11_10ms_idle_vss @ 0d284a  (22 bytes)

/* Task 0x11 (10 ms Q1 VSS, idle & A/C): VSS/gear 0dbfc6, idle PI 0b7212, idle D-term 0b7b54, runup
   floor 0d8f4e, A/C torque load/res 0d870e */

void sys_task_11_10ms_idle_vss(void)

{
  drv_vss_gear_calc();
  idle_pi_ctrl_10ms();
  idle_d_term_10ms();
  tq_runup_floor_calc();
  ac_torque_load_and_reserve();
  return;
}


/* ---- disassembly ----
0d284a  calls 0x0dbfc6
0d284e  calls 0x0b7212
0d2852  calls 0x0b7b54
0d2856  calls 0x0d8f4e
0d285a  calls 0x0d870e
0d285e  rets
*/
