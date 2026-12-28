// lam_o2_down_test_init @ 0d7c6c  (106 bytes)

/* Resets the rear O2 sensor resistance test at start: result, sums and flags (0xF520-0xF546)
   cleared, resistance set to 'infinite', and pulse time, settle time and pause loaded from 0x702E2,
   0x702E0 and 0x706FA (0xF544). Called from 0d7bc6 */

void lam_o2_down_test_init(void)

{
  DAT_00f520 = DAT_00f520 & 0xffe0;
  DAT_00cd1b = c_o2_dn_ri_settle_ms;
  DAT_00cd1a = c_o2_dn_ri_pulse_ms;
  DAT_00f544 = c_o2_dn_ri_cooldown;
  DAT_00f522 = 0;
  DAT_00f534 = 0;
  DAT_00f532 = 0;
  DAT_00f528 = 0;
  DAT_00f542 = 0;
  DAT_00f540 = 0;
  DAT_00f53e = 0;
  DAT_00f53c = 0;
  DAT_00f53a = 0;
  DAT_00f538 = 0;
  DAT_00f536 = 0;
  DAT_00f525 = 0;
  DAT_00f524 = 0;
  DAT_00f530 = 0xffff;
  v_o2_rear_res_diag = 0;
  DAT_00f52e = 0xffff;
  DAT_00f52c = 0xffff;
  v_o2_rear_res = 0xffff;
  return;
}


/* ---- disassembly ----
0d7c6c  mov r12,#0xffe0
0d7c70  and 0xf520,r12
0d7c74  movb RL1,0x2e0
0d7c78  movb 0xcd1b,RL1
0d7c7c  movb RL2,0x2e2
0d7c80  movb 0xcd1a,RL2
0d7c84  mov r12,0x6fa
0d7c88  mov 0xf544,r12
0d7c8c  mov 0xf522,0xff1c
0d7c90  mov 0xf534,0xff1c
0d7c94  mov 0xf532,0xff1c
0d7c98  mov 0xf528,0xff1c
0d7c9c  mov 0xf542,0xff1c
0d7ca0  mov 0xf540,0xff1c
0d7ca4  mov 0xf53e,0xff1c
0d7ca8  mov 0xf53c,0xff1c
0d7cac  mov 0xf53a,0xff1c
0d7cb0  mov 0xf538,0xff1c
0d7cb4  mov 0xf536,0xff1c
0d7cb8  movb 0xf525,0xff1c
0d7cbc  movb 0xf524,0xff1c
0d7cc0  mov 0xf530,0xff1e
0d7cc4  mov 0xf546,0xff1c
0d7cc8  mov 0xf52e,0xff1e
0d7ccc  mov 0xf52c,0xff1e
0d7cd0  mov 0xf52a,0xff1e
0d7cd4  rets
*/
