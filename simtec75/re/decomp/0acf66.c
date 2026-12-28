// thr_tps_task @ 0acf66  (46 bytes)

/* 0xD0C6 = TPS1 raw (ADC ch5 0xF9C0), 0xD0C8 = TPS2 raw (ch6 0xF9BE); adaptation learn when
   0xFD6A.7; scale/select/setpoint (DPID 14, OBD 11) */

void thr_tps_task(void)

{
  v_tps1_raw = DAT_00f9c0 & 0x3ff;
  v_tps2_raw = DAT_00f9be & 0x3ff;
  if ((v_tps_start_flags & 0x80) != 0) {
    thr_adapt_learn();
  }
  thr_tps_scale();
  thr_tps_select();
  thr_setpoint_select();
  return;
}


/* ---- disassembly ----
0acf66  mov r12,0xf9c0
0acf6a  and r12,#0x3ff
0acf6e  mov 0xd0c6,r12
0acf72  mov r13,0xf9be
0acf76  and r13,#0x3ff
0acf7a  mov 0xd0c8,r13
0acf7e  jnb 0xfd6a.0x7,0x0acf86
0acf82  calls 0x0d00d6
0acf86  LAB_0acf86: calls 0x0ad0fc
0acf8a  calls 0x0ad152
0acf8e  calls 0x0ad1b2
0acf92  rets
*/
