// sys_task_0f_10ms_mon_gear @ 0d2822  (30 bytes)

/* Task 0x0F (10 ms Q1 L2 monitor & gear): 0cff70, gear/ratio 0a000c, launch reserve 0d8aba, 0cd2e0,
   L2 monitor 094998, 0cf46e, 0cf564 */

void sys_task_0f_10ms_mon_gear(void)

{
  sens_psp_20ms();
  gear_ratio_calc_10ms();
  tq_launch_reserve();
  idle_target_calc_10ms();
  mon_task();
  lam_o2_up_resp_inhibit_10ms();
  lam_o2_up_resp_10ms();
  return;
}


/* ---- disassembly ----
0d2822  calls 0x0cff70
0d2826  calls 0x0a000c
0d282a  calls 0x0d8aba
0d282e  calls 0x0cd2e0
0d2832  calls 0x094998
0d2836  calls 0x0cf46e
0d283a  calls 0x0cf564
0d283e  rets
*/
