// drv_brake_plaus_reset @ 0af0ae  (100 bytes)

/* Starts the check of the two brake switches afresh: a switch marked bad (0xFD2C.9, .10) moves to
   the re-check flags 0xFD2C.12, .11, the timers 0xD102, 0xD104, 0xD10A, 0xD10C are reloaded (cal
   0x70702, 0x70708 = 500, 0x70704, 0x7070A = 200, in 10 ms), and the switch-pair check goes back to
   state 0 (0xC755). Runs when cranking begins (0d996c) and when fault 8 or 9 is cleared, through
   the fault table 0x90E90 + 8 x fault id (0x90ED2, 0x90EDA; called in 0b75fe) */

void drv_brake_plaus_reset(void)

{
  if ((DAT_00fd2c & 0x200) != 0) {
    DAT_00fd2c = DAT_00fd2c & 0xfdff | 0x1000;
  }
  if ((DAT_00fd2c & 0x400) != 0) {
    DAT_00fd2c = DAT_00fd2c & 0xfbff | 0x800;
  }
  DAT_00d102 = c_brake_recheck_tmr_light;
  DAT_00d104 = c_brake_recheck_tmr_test;
  if (v_brake_pair_state == '\x05') {
    DAT_00c74f = 0;
  }
  else if (v_brake_pair_state == '\x06') {
    DAT_00c753 = 0;
  }
  else if (v_brake_pair_state == '\a') {
    DAT_00c750 = 0;
  }
  else {
    if (v_brake_pair_state != '\b') {
      DAT_00d10a = c_brake_decel_tmr_light;
      DAT_00d10c = c_brake_decel_tmr_test;
      return;
    }
    DAT_00c754 = 0;
  }
  v_brake_pair_state = 0;
  DAT_00d10a = c_brake_decel_tmr_light;
  DAT_00d10c = c_brake_decel_tmr_test;
  return;
}


/* ---- disassembly ----
0af0ae  jnb 0xfd2c.0x9,0x0af0b6
0af0b2  bset 0xfd2c.0xc
0af0b4  bclr 0xfd2c.0x9
0af0b6  LAB_0af0b6: jnb 0xfd2c.0xa,0x0af0be
0af0ba  bset 0xfd2c.0xb
0af0bc  bclr 0xfd2c.0xa
0af0be  LAB_0af0be: mov r12,0x702
0af0c2  mov 0xd102,r12
0af0c6  mov r13,0x708
0af0ca  mov 0xd104,r13
0af0ce  movb RL1,0xc755
0af0d2  cmpb RL1,#0x5
0af0d4  jmpr cc_EQ,0x0af0f8
0af0d6  cmpb RL1,#0x6
0af0d8  jmpr cc_EQ,0x0af0e6
0af0da  cmpb RL1,#0x7
0af0dc  jmpr cc_EQ,0x0af0ec
0af0de  cmpb RL1,#0x8
0af0e2  jmpr cc_EQ,0x0af0f2
0af0e4  jmpr cc_UC,0x0af100
0af0e6  LAB_0af0e6: movb 0xc753,0xff1c
0af0ea  jmpr cc_UC,0x0af0fc
0af0ec  LAB_0af0ec: movb 0xc750,0xff1c
0af0f0  jmpr cc_UC,0x0af0fc
0af0f2  LAB_0af0f2: movb 0xc754,0xff1c
0af0f6  jmpr cc_UC,0x0af0fc
0af0f8  LAB_0af0f8: movb 0xc74f,0xff1c
0af0fc  LAB_0af0fc: movb 0xc755,0xff1c
0af100  LAB_0af100: mov r12,0x704
0af104  mov 0xd10a,r12
0af108  mov r13,0x70a
0af10c  mov 0xd10c,r13
0af110  rets
*/
