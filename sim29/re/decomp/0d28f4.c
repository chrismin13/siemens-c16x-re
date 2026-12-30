// sys_task_2c_10ms_act_test @ 0d28f4  (30 bytes)

/* Task 0x2C (10 ms Q2 starter & actuator tests): starter relay 0d25b8, 09e576, 09ef48 (if
   0xF2230==0), inj test 0d3d4e, coil test 0b3336 */

void sys_task_2c_10ms_act_test(void)

{
  io_starter_relay_10ms();
  alt_mon_pwm_scale_10ms();
  if (c_baro_sens_en == '\0') {
    air_baro_est_10ms();
  }
  inj_devctl_test_10ms();
  ign_coil_devctl_test();
  return;
}


/* ---- disassembly ----
0d28f4  calls 0x0d25b8
0d28f8  calls 0x09e576
0d28fc  movb RL4,0x2230
0d2900  cmpb RL4,#0x0
0d2902  jmpr cc_NE,0x0d2908
0d2904  calls 0x09ef48
0d2908  LAB_0d2908: calls 0x0d3d4e
0d290c  calls 0x0b3336
0d2910  rets
*/
