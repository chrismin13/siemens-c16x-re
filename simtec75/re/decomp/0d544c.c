// sys_slot_dispatch @ 0d544c  (110 bytes)

/* Runs one of ten slow calculations per call, in turn (counter 0xCBD6): 1 fuel step threshold, 2
   oxygen sensor warm-up flags, 4 exhaust model outside temperature, 5 oxygen sensor thresholds, 6
   empty, 7 loss torque from coolant and thermostat control, 8 knock limit, 9 spark temperature
   corrections; 0 and 3 do nothing. Called by 0d5170 and at start-up by 0d5430 */

void sys_slot_dispatch(void)

{
  switch(DAT_00cbd6) {
  case 0:
  case 3:
    break;
  case 1:
    fuel_tc_thresh_adapt_calc();
    break;
  case 2:
    lam_warm_ready_flags();
    break;
  case 4:
    cat_amb_temp_ofs_calc();
    break;
  case 5:
    lam_o2_thresh_calc();
    break;
  case 6:
    sys_stub_0d0ca4();
    break;
  case 7:
    tq_loss_coolant();
    if ((DAT_00fd76 & 1) != 0) {
      cool_thst_mode_bounds();
      cool_thst_ctrl();
      cool_temp_rat_check();
    }
    break;
  case 8:
    ign_knock_limit_f();
    break;
  case 9:
    ign_temp_corr_base();
    break;
  default:
    DAT_00cbd6 = '\0';
  }
  DAT_00cbd6 = DAT_00cbd6 + 1;
  if (9 < DAT_00cbd6) {
    DAT_00cbd6 = 0;
  }
  return;
}


/* ---- disassembly ----
0d544c  movb RL1,0xcbd6
0d5450  cmpb RL1,#0x9
0d5454  default: jmpr cc_UGT,0x0d54a2
0d5456  movbz r12,RL1
0d5458  shl r12,#0x1
0d545a  add r12,#0xa5bc
0d545e  mov r12,[r12]
0d5460  switchD: jmpi cc_UC,[r12]
0d5462  caseD_1: calls 0x0d4c70
0d5466  jmpr cc_UC,0x0d54a6
0d5468  caseD_2: calls 0x0c29a0
0d546c  jmpr cc_UC,0x0d54a6
0d546e  caseD_4: calls 0x0ced34
0d5472  jmpr cc_UC,0x0d54a6
0d5474  caseD_5: calls 0x0ca6b4
0d5478  jmpr cc_UC,0x0d54a6
0d547a  caseD_6: calls 0x0d0ca4
0d547e  jmpr cc_UC,0x0d54a6
0d5480  caseD_7: calls 0x0d379a
0d5484  jnb 0xfd76.0x0,0x0d54a6
0d5488  calls 0x0a9b12
0d548c  calls 0x0b559c
0d5490  calls 0x0a9d5c
0d5494  jmpr cc_UC,0x0d54a6
0d5496  caseD_8: calls 0x0bae42
0d549a  jmpr cc_UC,0x0d54a6
0d549c  caseD_9: calls 0x0aa0c6
0d54a0  jmpr cc_UC,0x0d54a6
0d54a2  LAB_0d54a2: movb 0xcbd6,0xff1c
0d54a6  caseD_0: subb 0xcbd6,0xff1e
0d54aa  movb RL1,0xcbd6
0d54ae  cmpb RL1,#0xa
0d54b2  jmpr cc_C,0x0d54b8
0d54b4  movb 0xcbd6,0xff1c
0d54b8  LAB_0d54b8: rets
*/
