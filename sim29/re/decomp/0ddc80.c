// sys_kl15_off_hook @ 0ddc80  (50 bytes)

/* KL15-off hook (via 09a416): calls 12 subsystem shutdown/save routines when ignition switches off
   (0xFDAA.12 == 0) */

void sys_kl15_off_hook(void)

{
  io_fpump_kl15_off();
  air_baro_kl15_off();
  imm_postrun_handler();
  lam_kl15_off_wrap();
  sys_powerdown_kl15_off();
  thr_adapt_kl15_off();
  obd_kl15_off_hook();
  can_app_kl15_off();
  io_main_rly_kl15_off();
  cam_crk_tooth_kl15_off();
  io_starter_relay_kl15_off();
  can_nm_kl15_off();
  return;
}


/* ---- disassembly ----
0ddc80  calls 0x0ac79e
0ddc84  calls 0x09ef1c
0ddc88  calls 0x0b59a2
0ddc8c  calls 0x0c48e0
0ddc90  calls 0x0d1286
0ddc94  calls 0x0d51b4
0ddc98  calls 0x0b0340
0ddc9c  calls 0x0a4eba
0ddca0  calls 0x0a09da
0ddca4  calls 0x0a0cf2
0ddca8  calls 0x0d263e
0ddcac  calls 0x0a6a7e
0ddcb0  rets
*/
