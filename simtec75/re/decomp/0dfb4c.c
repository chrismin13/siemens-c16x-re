// sys_pwr_hook_crank_kl15off @ 0dfb4c  (88 bytes)

/* Ignition switched off while cranking, state 1 to 4: FUEL PUMP OFF, coils allowed again, after-run
   time set (0xE6DA s, 1 s when 0xFD16.1 or no Car Pass data). Hook of the state machine 097fb8 */

void sys_pwr_hook_crank_kl15off(void)

{
  knk_window_off();
  sys_clear_fd88_0_3();
  crk_fault_heal_timer_start();
  fuel_cut_pattern();
  if (DAT_003d00 == -1) {
    v_afterrun_tmr = 10;
    imm_state_clear();
  }
  else if ((DAT_00fd16 & 2) == 0) {
    v_afterrun_tmr = lib_mul_sat_u16(v_afterrun_s,10);
    v_eng_flags3 = v_eng_flags3 | 0x2000;
  }
  else {
    v_afterrun_tmr = 10;
  }
  BUSCON0 = BUSCON0 & 0x2041 | 0x45ff;
  fuel_pump_off();
  imm_stop_kl15off_hook();
  return;
}


/* ---- disassembly ----
0dfb4c  calls 0x09b0d8
0dfb50  calls 0x0d4fa6
0dfb54  calls 0x0b3008
0dfb58  calls 0x0bb0dc
0dfb5c  extp 0x0, #0x1
0dfb60  movb RL1,0x3d00
0dfb64  cmpb RL1,#0xff
0dfb68  jmpr cc_EQ,0x0dfb88
0dfb6a  jnb 0xfd16.0x1,0x0dfb76
0dfb6e  mov r12,#0xa
0dfb70  mov 0xf628,r12
0dfb74  jmpr cc_UC,0x0dfb92
0dfb76  LAB_0dfb76: mov r12,0xe6da
0dfb7a  mov r13,#0xa
0dfb7c  calls 0x0a4bfa
0dfb80  mov 0xf628,r4
0dfb84  bset 0xfd7e.0xd
0dfb86  jmpr cc_UC,0x0dfb92
0dfb88  LAB_0dfb88: mov r12,#0xa
0dfb8a  mov 0xf628,r12
0dfb8e  calls 0x0b1452
0dfb92  LAB_0dfb92: bfldh 0xff0c,#0xdf,#0x45
0dfb96  bfldl 0xff0c,#0xbe,#0xff
0dfb9a  calls 0x0d4ecc
0dfb9e  calls 0x0b11f8
0dfba2  rets
*/
