// lam_o2h_rear_stop @ 0c4022  (42 bytes)

/* engine-stop hook (0d7bb0): turn off rear O2 heater (B1S2) state F56E=0 and PWM F72C=0 */

void lam_o2h_rear_stop(void)

{
  DAT_00f62a = 0;
  v_o2h_rear_state = 0;
  v_o2h_rear_heat_tmr = 0;
  v_o2h_rear_duty = 0;
  v_o2h_rear_pwm_out = 0;
  return;
}


/* ---- disassembly ----
0c4022  mov 0xf62a,0xff1c
0c4026  mov 0xf56e,0xff1c
0c402a  movb 0xf571,0xff1c
0c402e  movb 0xf570,0xff1c
0c4032  mov r12,#0x493e
0c4036  movbz r14,0xf570
0c403a  shl r14,#0x8
0c403c  mulu r12,r14
0c403e  mov r12,0xfe0c
0c4042  mov r13,0xff1c
0c4046  mov 0xf72c,r12
0c404a  rets
*/
