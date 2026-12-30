// sys_adapt_reset_all @ 09b054  (58 bytes)

/* Master adaptation & diagnostic accumulator reset dispatcher: calls 14 subsystem reset routines
   including VVT, knock, coil diag, A/C equip, ETC, torque (S75 tq_init_all 0.9812) */

void sys_adapt_reset_all(void)

{
  air_adapt_diag_clear();
  knk_ic_gain_adapt_clear();
  knk_adapt_nvm_clear();
  thr_adapt_diag_reset();
  misf_adapt_diag_clear();
  misf_flywheel_cnt_diag_clr();
  idle_adapt_clr_b();
  lam_nvm_diag_clear();
  ign_coil_diag_accum_reset();
  cam_park_nvm_reset();
  cam_hold_adapt_zero_all();
  ac_equip_adapt_reset();
  ac_relay_probe_reset();
  ac_press_autodetect_reset();
  return;
}


/* ---- disassembly ----
09b054  calls 0x0c8844
09b058  calls 0x0bfb38
09b05c  calls 0x0c12c4
09b060  calls 0x0d5e50
09b064  calls 0x0c9d54
09b068  calls 0x0cc588
09b06c  calls 0x0b71b0
09b070  calls 0x0c4cb6
09b074  calls 0x0e6514
09b078  calls 0x0b97b6
09b07c  calls 0x0b9498
09b080  calls 0x09d748
09b084  calls 0x09d690
09b088  calls 0x0a4e4c
09b08c  rets
*/
