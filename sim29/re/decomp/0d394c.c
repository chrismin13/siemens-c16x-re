// sens_slow_100ms_rr @ 0d394c  (80 bytes)

/* 100 ms (0d2992) 10-slot (1 s effective) slow-sensor round-robin (0xF3FA: 0=ECT 0d373e+0cc53e,
   2=0d8dfa+0a8474, 5=IAT 0d37a6, 6=0dc6a8+0c3176, 7=0a9460) */

void sens_slow_100ms_rr(void)

{
  switch(DAT_00f3fa) {
  case 0:
    sens_ect_adc_read();
    misf_ign_step_thresh_100ms();
    break;
  case 2:
    tq_loss_coolant();
    cool_fan_hot_ect_1s();
    break;
  case 5:
    sens_iat_adc_read();
    break;
  case 6:
    fuel_tc_ect_params();
    lam_cl_ect_enable_check();
    break;
  case 7:
    evap_air_dens_corr_1s();
  }
  DAT_00f3fa = DAT_00f3fa + 1;
  if (9 < DAT_00f3fa) {
    DAT_00f3fa = 0;
  }
  return;
}


/* ---- disassembly ----
0d394c  movb RL4,0xf3fa
0d3950  cmpb RL4,#0x7
0d3952  jmpr cc_UGT,0x0d3988
0d3954  movbz r4,RL4
0d3956  shl r4,#0x1
0d3958  add r4,#0x78d2
0d395c  mov r4,[r4]
0d395e  switchD: jmpi cc_UC,[r4]
0d3960  caseD_2: calls 0x0d8dfa
0d3964  calls 0x0a8474
0d3968  jmpr cc_UC,0x0d3988
0d396a  caseD_5: calls 0x0d37a6
0d396e  jmpr cc_UC,0x0d3988
0d3970  caseD_6: calls 0x0dc6a8
0d3974  calls 0x0c3176
0d3978  jmpr cc_UC,0x0d3988
0d397a  caseD_7: calls 0x0a9460
0d397e  jmpr cc_UC,0x0d3988
0d3980  caseD_0: calls 0x0d373e
0d3984  calls 0x0cc53e
0d3988  caseD_1: subb 0xf3fa,0xff1e
0d398c  movb RL4,0xf3fa
0d3990  cmpb RL4,#0xa
0d3994  jmpr cc_C,0x0d399a
0d3996  movb 0xf3fa,0xff1c
0d399a  LAB_0d399a: rets
*/
