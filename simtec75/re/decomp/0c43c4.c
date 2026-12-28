// lam_o2h_front_stop @ 0c43c4  (54 bytes)

/* B1S1 FRONT heater stop hook, clears 0xD6C8..0xD6CE and PWM 0xF72A */

void lam_o2h_front_stop(void)

{
  DAT_00f66e = 0;
  v_o2h_front_state = 0;
  v_o2h_front_state_tmr = 0;
  v_o2h_front_cap_tmr = 0;
  v_o2h_front_hi_tmr = 0;
  v_o2h_front_v_eff = 0;
  v_o2h_front_duty = 0;
  v_o2h_front_pwm_out = 0;
  return;
}


/* ---- disassembly ----
0c43c4  mov 0xf66e,0xff1c
0c43c8  mov 0xd6c8,0xff1c
0c43cc  movb 0xd6cb,0xff1c
0c43d0  movb 0xd6ce,0xff1c
0c43d4  movb 0xd6cd,0xff1c
0c43d8  movb 0xd6cc,0xff1c
0c43dc  movb 0xd6ca,0xff1c
0c43e0  mov r12,#0x493e
0c43e4  movbz r14,0xd6ca
0c43e8  shl r14,#0x8
0c43ea  mulu r12,r14
0c43ec  mov r12,0xfe0c
0c43f0  mov r13,0xff1c
0c43f4  mov 0xf72a,r12
0c43f8  rets
*/
