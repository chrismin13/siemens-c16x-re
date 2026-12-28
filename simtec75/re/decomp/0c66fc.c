// sens_map_diag_init @ 0c66fc  (50 bytes)

/* MAP diagnostic init: heal P0105, delay 70321, engine-off timer 70322 */

void sens_map_diag_init(void)

{
  v_map_diag_delay = c_map_diag_delay;
  v_map_adc_prev = v_map_adc;
  obd_fault_heal(5);
  v_flt_present_bits = v_flt_present_bits & 0xffdf | ((v_flt_status_tmp & 2) >> 1) << 5;
  if ((v_sys_flags2 & 2) == 0) {
    v_misf_map_flags = v_misf_map_flags | 1;
    v_map_engoff_cnt = c_map_engoff_delay;
    return;
  }
  v_misf_map_flags = v_misf_map_flags & 0xfffe;
  v_map_engoff_cnt = 0;
  return;
}


/* ---- disassembly ----
0c66fc  movb RL1,0x321
0c6700  movb 0xca8e,RL1
0c6704  mov r12,0xe0dc
0c6708  mov 0xd776,r12
0c670c  mov r12,#0x5
0c670e  calls 0x0b7548
0c6712  bmov 0xfd9e.0x5,0xfd9c.0x1
0c6716  jnb 0xfd98.0x1,0x0c6722
0c671a  bclr 0xfd58.0x0
0c671c  movb 0xca8f,0xff1c
0c6720  rets
0c6722  LAB_0c6722: bset 0xfd58.0x0
0c6724  movb RL1,0x322
0c6728  movb 0xca8f,RL1
0c672c  rets
*/
