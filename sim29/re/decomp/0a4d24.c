// ac_press_detect_kl15_init @ 0a4d24  (14 bytes)

/* KL15-on init (0ddb62): clears ACPS autodetect flags 0xFD22.4/.5 and sample counters 0xE09B/0xE09C
    */

void ac_press_detect_kl15_init(void)

{
  ushort uVar1;
  
  uVar1 = v_mon_flags_fd22;
  v_mon_flags_fd22 = uVar1 & 0xffef;
  uVar1 = v_mon_flags_fd22;
  v_mon_flags_fd22 = uVar1 & 0xffdf;
  v_acps_det_total = 0;
  v_acps_det_hits = 0;
  return;
}


/* ---- disassembly ----
0a4d24  bclr 0xfd22.0x4
0a4d26  bclr 0xfd22.0x5
0a4d28  movb 0xe09b,0xff1c
0a4d2c  movb 0xe09c,0xff1c
0a4d30  rets
*/
