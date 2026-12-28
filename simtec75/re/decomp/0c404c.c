// lam_o2h_rear_reset @ 0c404c  (46 bytes)

/* reset rear O2 heater (B1S2) PI integrator F574=0x8000, duty F570=0, PWM F72C=0 */

void lam_o2h_rear_reset(void)

{
  v_o2h_rear_pi_gain = 0x8000;
  v_o2h_rear_heat_tmr = 0;
  v_o2h_rear_sat_tmr = 0;
  v_o2h_rear_duty = 0;
  v_o2h_rear_pwm_out = 0;
  return;
}


/* ---- disassembly ----
0c404c  mov r12,#0x8000
0c4050  mov 0xf574,r12
0c4054  movb 0xf571,0xff1c
0c4058  movb 0xf572,0xff1c
0c405c  movb 0xf570,0xff1c
0c4060  mov r13,#0x493e
0c4064  movbz r15,0xf570
0c4068  shl r15,#0x8
0c406a  mulu r13,r15
0c406c  mov r13,0xfe0c
0c4070  mov r14,0xff1c
0c4074  mov 0xf72c,r13
0c4078  rets
*/
