// sys_pwr_hook_kl15_off @ 0dfe06  (64 bytes)

/* Ignition key switched off: injectors blocked, CAN stopped, and the values to be kept are latched
   (oxygen sensor, misfire, fuel level). Hook of the state machine 097fb8 */

void sys_pwr_hook_kl15_off(void)

{
  fuel_cyl_disable_mask();
  DAT_00fd82 = DAT_00fd82 | 0x4000;
  obd_o2_release_init();
  sys_egas_reset_latch_clr();
  if ((v_sys_mode & 1) == 0) {
    can_nm_stop();
    can_rx_state_clear();
  }
  nvm_prog_counter_dec();
  if ((v_obd_dc_flags & 1) != 0) {
    lam_trim_inhibit_dec();
  }
  lam_mon_counters_save();
  lam_mon_peak_save();
  misf_peak_update();
  misf_pwrdown_counts_save();
  fuel_start_adapt_kl15_off();
  return;
}


/* ---- disassembly ----
0dfe06  calls 0x0baece
0dfe0a  bset 0xfd82.0xe
0dfe0c  calls 0x0b4ce0
0dfe10  calls 0x0ce2d6
0dfe14  movb RL1,0xce0c
0dfe18  jb r1.0x0,0x0dfe24
0dfe1c  calls 0x0b22a8
0dfe20  calls 0x0aff5e
0dfe24  LAB_0dfe24: calls 0x0b8346
0dfe28  jnb 0xfd60.0x0,0x0dfe30
0dfe2c  calls 0x0ca096
0dfe30  LAB_0dfe30: calls 0x0ca6fa
0dfe34  calls 0x0c9e9c
0dfe38  calls 0x0c71b2
0dfe3c  calls 0x0cacae
0dfe40  calls 0x0cf86e
0dfe44  rets
*/
