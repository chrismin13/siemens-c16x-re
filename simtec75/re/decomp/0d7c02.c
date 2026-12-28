// lam_o2_down_test_init_b @ 0d7c02  (106 bytes)

/* boot init for rear O2 circuit test state 0xF520..0xF546; 0xCD1A/B=cal 0x702E2/0, 0xF544=cal
   0x706FA (verified) */

void lam_o2_down_test_init_b(void)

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
0d7c02  mov r12,#0xffe0
0d7c06  and 0xf520,r12
0d7c0a  movb RL1,0x2e0
0d7c0e  movb 0xcd1b,RL1
0d7c12  movb RL2,0x2e2
0d7c16  movb 0xcd1a,RL2
0d7c1a  mov r12,0x6fa
0d7c1e  mov 0xf544,r12
0d7c22  mov 0xf522,0xff1c
0d7c26  mov 0xf534,0xff1c
0d7c2a  mov 0xf532,0xff1c
0d7c2e  mov 0xf528,0xff1c
0d7c32  mov 0xf542,0xff1c
0d7c36  mov 0xf540,0xff1c
0d7c3a  mov 0xf53e,0xff1c
0d7c3e  mov 0xf53c,0xff1c
0d7c42  mov 0xf53a,0xff1c
0d7c46  mov 0xf538,0xff1c
0d7c4a  mov 0xf536,0xff1c
0d7c4e  movb 0xf525,0xff1c
0d7c52  movb 0xf524,0xff1c
0d7c56  mov 0xf530,0xff1e
0d7c5a  mov 0xf546,0xff1c
0d7c5e  mov 0xf52e,0xff1e
0d7c62  mov 0xf52c,0xff1e
0d7c66  mov 0xf52a,0xff1e
0d7c6a  rets
*/
