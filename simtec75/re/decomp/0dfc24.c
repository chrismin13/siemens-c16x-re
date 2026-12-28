// sys_pwr_hook_rundown_end @ 0dfc24  (92 bytes)

/* Engine has stopped after switching off, state 3 to 4: after-run time set as in 0dfb4c, coils
   allowed again, engine-stop inits. Hook of the state machine 097fb8 */

void sys_pwr_hook_rundown_end(void)

{
  knk_window_off();
  sys_clear_fd88_0_3();
  fuel_cut_pattern();
  eng_stop_init();
  crk_fault_heal_timer_start();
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
  imm_stop_kl15off_hook();
  air_maf_crk_heal();
  return;
}


/* ---- disassembly ----
0dfc24  calls 0x09b0d8
0dfc28  calls 0x0d4fa6
0dfc2c  calls 0x0bb0dc
0dfc30  calls 0x0d97a8
0dfc34  calls 0x0b3008
0dfc38  extp 0x0, #0x1
0dfc3c  movb RL1,0x3d00
0dfc40  cmpb RL1,#0xff
0dfc44  jmpr cc_EQ,0x0dfc64
0dfc46  jnb 0xfd16.0x1,0x0dfc52
0dfc4a  mov r12,#0xa
0dfc4c  mov 0xf628,r12
0dfc50  jmpr cc_UC,0x0dfc6e
0dfc52  LAB_0dfc52: mov r12,0xe6da
0dfc56  mov r13,#0xa
0dfc58  calls 0x0a4bfa
0dfc5c  mov 0xf628,r4
0dfc60  bset 0xfd7e.0xd
0dfc62  jmpr cc_UC,0x0dfc6e
0dfc64  LAB_0dfc64: mov r12,#0xa
0dfc66  mov 0xf628,r12
0dfc6a  calls 0x0b1452
0dfc6e  LAB_0dfc6e: bfldh 0xff0c,#0xdf,#0x45
0dfc72  bfldl 0xff0c,#0xbe,#0xff
0dfc76  calls 0x0b11f8
0dfc7a  calls 0x0bffd4
0dfc7e  rets
*/
