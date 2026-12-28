// sens_temp_startup_swtmr @ 0cf6d4  (4 bytes)

/* 100 ms soft-timer 8 callback: sets v_app_flags.9 (enables cold open-circuit check for IAT/ECT) */

void sens_temp_startup_swtmr(void)

{
  v_app_flags = v_app_flags | 0x200;
  return;
}


/* ---- disassembly ----
0cf6d4  bset 0xfdc6.0x9
0cf6d6  rets
*/
