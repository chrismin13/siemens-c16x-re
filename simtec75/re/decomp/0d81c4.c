// lam_o2_up_test_init_b @ 0d81c4  (106 bytes)

/* boot init for front O2 circuit test state 0xF548..0xF56C; 0xCD1E/F=cal 0x702E3/1, 0xF56A=cal
   0x706FC (verified) */

void lam_o2_up_test_init_b(void)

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
0d81c4  mov r12,#0xffe0
0d81c8  and 0xf548,r12
0d81cc  movb RL1,0x2e1
0d81d0  movb 0xcd1f,RL1
0d81d4  movb RL2,0x2e3
0d81d8  movb 0xcd1e,RL2
0d81dc  mov r12,0x6fc
0d81e0  mov 0xf56a,r12
0d81e4  mov 0xf54a,0xff1c
0d81e8  mov 0xf55a,0xff1c
0d81ec  mov 0xf558,0xff1c
0d81f0  mov 0xf54e,0xff1c
0d81f4  mov 0xf568,0xff1c
0d81f8  mov 0xf566,0xff1c
0d81fc  mov 0xf564,0xff1c
0d8200  mov 0xf562,0xff1c
0d8204  mov 0xf560,0xff1c
0d8208  mov 0xf55e,0xff1c
0d820c  mov 0xf55c,0xff1c
0d8210  movb 0xf54d,0xff1c
0d8214  movb 0xf54c,0xff1c
0d8218  mov 0xf556,0xff1e
0d821c  mov 0xf56c,0xff1c
0d8220  mov 0xf554,0xff1e
0d8224  mov 0xf552,0xff1e
0d8228  mov 0xf550,0xff1e
0d822c  rets
*/
