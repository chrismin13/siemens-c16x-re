// sys_task_51_100ms_q3_diag @ 0d2a86  (38 bytes)

/* Task 0x51 (100 ms Q3 low-prio diag): 09e238, 09dc44, 09e97c, 0a78ae, 0cd4d4, 0adc24, ign CAN
   fault diag 0b2754, 0c7b22, 09c1dc */

void sys_task_51_100ms_q3_diag(void)

{
  alt_diag_100ms();
  alt_idle_boost_100ms();
  alt_batt_temp_volt_100ms();
  cat_heat_factor_100ms();
  idle_target_maps_100ms();
  fuel_cons_100ms_out();
  ign_can_fault_diag_100ms();
  lam_o2_up_exh_delay_100ms();
  cool_byp_valve_100ms();
  return;
}


/* ---- disassembly ----
0d2a86  calls 0x09e238
0d2a8a  calls 0x09dc44
0d2a8e  calls 0x09e97c
0d2a92  calls 0x0a78ae
0d2a96  calls 0x0cd4d4
0d2a9a  calls 0x0adc24
0d2a9e  calls 0x0b2754
0d2aa2  calls 0x0c7b22
0d2aa6  calls 0x09c1dc
0d2aaa  rets
*/
