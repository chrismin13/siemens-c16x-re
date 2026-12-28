// lam_o2h_front_reset @ 0c43fa  (34 bytes)

/* zero front O2 heater (B1S1) target voltage D6CC, duty D6CA and PWM F72A */

void lam_o2h_front_reset(void)

{
  v_o2h_front_v_eff = 0;
  v_o2h_front_duty = 0;
  v_o2h_front_pwm_out = 0;
  return;
}


/* ---- disassembly ----
0c43fa  movb 0xd6cc,0xff1c
0c43fe  movb 0xd6ca,0xff1c
0c4402  mov r12,#0x493e
0c4406  movbz r14,0xd6ca
0c440a  shl r14,#0x8
0c440c  mulu r12,r14
0c440e  mov r12,0xfe0c
0c4412  mov r13,0xff1c
0c4416  mov 0xf72a,r12
0c441a  rets
*/
