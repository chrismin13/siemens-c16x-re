// tq_task_82_losses @ 0ce772  (30 bytes)

/* task 0x82 (10 ms Q2): 0c8590, ac_torque_load, tq_alt_load, tq_loss_calc, tq_antistall_floor,
   fuel_inj_angle_task, cool_warmup_aux */

void tq_task_82_losses(void)

{
  tq_revlim_ctrl();
  ac_torque_load();
  tq_alt_load();
  tq_loss_calc();
  tq_antistall_floor();
  fuel_inj_angle_task();
  misf_warmup_blend();
  return;
}


/* ---- disassembly ----
0ce772  calls 0x0c8590
0ce776  calls 0x0d227c
0ce77a  calls 0x0d28a8
0ce77e  calls 0x0d35fe
0ce782  calls 0x0d0a98
0ce786  calls 0x0d5f28
0ce78a  calls 0x0b5dbc
0ce78e  rets
*/
