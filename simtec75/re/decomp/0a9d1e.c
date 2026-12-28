// cool_temp_rat_init @ 0a9d1e  (14 bytes)

/* at the first crank movement: clears the result (0xC1B2, 0xC1B3) and the done/aborted bits
   0xFD20.8/.9 of the thermostat stuck-open check cool_temp_rat_check */

void cool_temp_rat_init(void)

{
  v_mon_faults_a = v_mon_faults_a & 0xfcff;
  v_temp_rat_result = 0;
  v_thst_stuck_open = 0;
  return;
}


/* ---- disassembly ----
0a9d1e  bclr 0xfd20.0x9
0a9d20  bclr 0xfd20.0x8
0a9d22  movb 0xc1b3,0xff1c
0a9d26  movb 0xc1b2,0xff1c
0a9d2a  rets
*/
