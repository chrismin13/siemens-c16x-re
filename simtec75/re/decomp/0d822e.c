// lam_o2_up_test_init @ 0d822e  (106 bytes)

/* Resets the front O2 sensor resistance test at start: result, sums and flags (0xF548-0xF56C)
   cleared, resistance set to 'infinite', and pulse time, settle time and pause loaded from 0x702E3,
   0x702E1 and 0x706FC (0xF56A, not 0xF56C as noted before). Called from 0d7bc6 */

void lam_o2_up_test_init(void)

{
  DAT_00f548 = DAT_00f548 & 0xffe0;
  DAT_00cd1f = c_o2_up_ri_settle_ms;
  DAT_00cd1e = c_o2_up_ri_pulse_ms;
  DAT_00f56a = c_o2_up_ri_cooldown;
  DAT_00f54a = 0;
  DAT_00f55a = 0;
  DAT_00f558 = 0;
  DAT_00f54e = 0;
  DAT_00f568 = 0;
  DAT_00f566 = 0;
  DAT_00f564 = 0;
  DAT_00f562 = 0;
  DAT_00f560 = 0;
  DAT_00f55e = 0;
  DAT_00f55c = 0;
  DAT_00f54d = 0;
  DAT_00f54c = 0;
  DAT_00f556 = 0xffff;
  v_o2_front_res_diag = 0;
  DAT_00f554 = 0xffff;
  DAT_00f552 = 0xffff;
  DAT_00f550 = 0xffff;
  return;
}


/* ---- disassembly ----
0d822e  mov r12,#0xffe0
0d8232  and 0xf548,r12
0d8236  movb RL1,0x2e1
0d823a  movb 0xcd1f,RL1
0d823e  movb RL2,0x2e3
0d8242  movb 0xcd1e,RL2
0d8246  mov r12,0x6fc
0d824a  mov 0xf56a,r12
0d824e  mov 0xf54a,0xff1c
0d8252  mov 0xf55a,0xff1c
0d8256  mov 0xf558,0xff1c
0d825a  mov 0xf54e,0xff1c
0d825e  mov 0xf568,0xff1c
0d8262  mov 0xf566,0xff1c
0d8266  mov 0xf564,0xff1c
0d826a  mov 0xf562,0xff1c
0d826e  mov 0xf560,0xff1c
0d8272  mov 0xf55e,0xff1c
0d8276  mov 0xf55c,0xff1c
0d827a  movb 0xf54d,0xff1c
0d827e  movb 0xf54c,0xff1c
0d8282  mov 0xf556,0xff1e
0d8286  mov 0xf56c,0xff1c
0d828a  mov 0xf554,0xff1e
0d828e  mov 0xf552,0xff1e
0d8292  mov 0xf550,0xff1e
0d8296  rets
*/
