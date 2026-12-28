// ign_init_all @ 0ce878  (22 bytes)

/* called by sys_app_init: calls ign_adv/opt/tq_angle/cyl_angle/trans_retard_init */

void ign_init_all(void)

{
  ign_adv_init();
  ign_opt_init();
  ign_tq_angle_init();
  ign_cyl_angle_init();
  ign_trans_retard_init();
  return;
}


/* ---- disassembly ----
0ce878  calls 0x0b9bd6
0ce87c  calls 0x0ba11a
0ce880  calls 0x0bac8a
0ce884  calls 0x0dbc06
0ce888  calls 0x0bab3a
0ce88c  rets
*/
