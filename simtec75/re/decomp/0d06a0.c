// thr_setpoint_task @ 0d06a0  (64 bytes)

/* Builds the throttle target every 10 ms (from 0ce7e6): calls 0c4df8 and 0c577a (air demand to
   throttle angle 0xD75A), 0ab492 (cranking angle), 0d0776 (ramp after start), takes the result as
   0xE4B8 (or the test value cal 0x707F6, only with cal 0x704C9 = 1 and program byte 0x9004C = 0xA8;
   stock 0 and 0xFF, so never), calls 0d06e0 (limits) and hands the result over as 0xE4B2 (0d06da)
    */

void thr_setpoint_task(void)

{
  air_pi_filter_10ms();
  air_charge_to_throttle();
  thr_start_setpoint_calc();
  thr_setpoint_start_ramp();
  if ((c_thr_test_en == '\0') || (DAT_09004c != -0x58)) {
    v_thr_setpoint_raw = v_thr_setpoint_start;
  }
  else {
    v_thr_setpoint_raw = c_thr_test_value;
  }
  thr_setpoint_limit();
  v_thr_setpoint_run = v_thr_setpoint_lim;
  return;
}


/* ---- disassembly ----
0d06a0  calls 0x0c4df8
0d06a4  calls 0x0c577a
0d06a8  calls 0x0ab492
0d06ac  calls 0x0d0776
0d06b0  movb RL1,0x4c9
0d06b4  jmpr cc_EQ,0x0d06ca
0d06b6  movb RL2,0x804c
0d06ba  cmpb RL2,#0xa8
0d06be  jmpr cc_NE,0x0d06ca
0d06c0  mov r12,0x7f6
0d06c4  mov 0xe4b8,r12
0d06c8  jmpr cc_UC,0x0d06d2
0d06ca  LAB_0d06ca: mov r12,0xe4ba
0d06ce  mov 0xe4b8,r12
0d06d2  LAB_0d06d2: calls 0x0d06e0
0d06d6  mov r12,0xe4b6
0d06da  mov 0xe4b2,r12
0d06de  rets
*/
