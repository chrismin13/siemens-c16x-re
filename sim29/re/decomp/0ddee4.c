// sys_nvm_freeze_clear_hook @ 0ddee4  (46 bytes)

/* NVM/clear hook (via 0cd912): calls 11 NVRAM/freeze clear routines (incl. sens_vref_nvram_clear
   0dadaa, mon_freeze_nvram_clear 094af0) */

void sys_nvm_freeze_clear_hook(void)

{
  imm_sec_flags_init();
  mon_limp_rpm_cap_init();
  sens_pedal_latch_nvm_clear();
  sens_vref_nvram_clear();
  thr_tps_nvm_cold_reset();
  ac_pulse_flag_clear();
  sens_ect_cold_reset_flag();
  odo_freeze_clear();
  alt_lamp_freeze_clr();
  mon_freeze_nvram_clear();
  sys_adapt_reset_flag_clear();
  return;
}


/* ---- disassembly ----
0ddee4  calls 0x0b523e
0ddee8  calls 0x0cd7d4
0ddeec  calls 0x0d0478
0ddef0  calls 0x0dadaa
0ddef4  calls 0x0d63ae
0ddef8  calls 0x09cbbc
0ddefc  calls 0x0d350e
0ddf00  calls 0x0ab57c
0ddf04  calls 0x09e218
0ddf08  calls 0x094af0
0ddf0c  calls 0x09aff4
0ddf10  rets
*/
