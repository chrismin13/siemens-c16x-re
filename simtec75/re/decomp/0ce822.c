// tq_task_8a_limits_100ms @ 0ce822  (22 bytes)

/* task 0x8A (100 ms Q3): cat_heat_torque_reserve, tq_gear_limit, eng_fc_fault_force,
   lam_enrich_hold, idle_reserve_adapt */

void tq_task_8a_limits_100ms(void)

{
  cat_heat_torque_reserve();
  tq_gear_limit();
  eng_fc_fault_force();
  lam_enrich_hold();
  idle_reserve_adapt();
  return;
}


/* ---- disassembly ----
0ce822  calls 0x0d2ae2
0ce826  calls 0x0d21bc
0ce82a  calls 0x0da22e
0ce82e  calls 0x0da5be
0ce832  calls 0x0bc156
0ce836  rets
*/
