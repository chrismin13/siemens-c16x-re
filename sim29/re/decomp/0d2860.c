// sys_task_12_10ms_tq_cru @ 0d2860  (34 bytes)

/* Task 0x12 (10 ms Q1 torque & cruise): tq loss 0d8cd2, alt load enable 0d7846, tq demand 0d928e,
   load-change damp 0d94aa, 09cb32, 09c884, cruise 0d22ca, 09ff96 */

void sys_task_12_10ms_tq_cru(void)

{
  tq_loss_calc();
  tq_alt_load_enable_10ms();
  tq_demand_target_task();
  tq_loadchange_damping();
  tq_gear_sel_10ms();
  tq_revlim_ctrl_10ms();
  cru_10ms_phase_dispatch();
  obd_inh_tq_task12();
  return;
}


/* ---- disassembly ----
0d2860  calls 0x0d8cd2
0d2864  calls 0x0d7846
0d2868  calls 0x0d928e
0d286c  calls 0x0d94aa
0d2870  calls 0x09cb32
0d2874  calls 0x09c884
0d2878  calls 0x0d22ca
0d287c  calls 0x09ff96
0d2880  rets
*/
