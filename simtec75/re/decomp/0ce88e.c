// tq_init_all @ 0ce88e  (62 bytes)

/* called by sys_app_init: calls 15 torque/lambda/ESP/TCU/loss init routines */

void tq_init_all(void)

{
  tq_mon_prelimit_reset();
  tq_revlim_init();
  tq_eff_init();
  tq_esp_init_a();
  tq_msr_init_a();
  tq_tcu_init_a();
  lam_ratio_init();
  sens_map_init_sample();
  sens_map_diag_init();
  tq_eff_init_b();
  tq_revlim_target_init();
  tq_coord_init();
  tq_loss_coolant();
  tq_gear_limit_init();
  tq_lam_eff_init();
  return;
}


/* ---- disassembly ----
0ce88e  calls 0x0d0eca
0ce892  calls 0x0c8586
0ce896  calls 0x0d1298
0ce89a  calls 0x0d2918
0ce89e  calls 0x0d37b4
0ce8a2  calls 0x0d3136
0ce8a6  calls 0x0da5b0
0ce8aa  calls 0x0c6616
0ce8ae  calls 0x0c66fc
0ce8b2  calls 0x0d3a00
0ce8b6  calls 0x0c8828
0ce8ba  calls 0x0d0c6c
0ce8be  calls 0x0d379a
0ce8c2  calls 0x0d21b2
0ce8c6  calls 0x0aab0a
0ce8ca  rets
*/
