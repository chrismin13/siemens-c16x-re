// kwp_reset_mode2_req @ 0a2a02  (12 bytes)

/* Triggers KWP reset/bootloader mode 2 (0xC05F=2) via kwp_bootloader_req (0a266e) */

void kwp_reset_mode2_req(void)

{
  v_kwp_pend_sub = 2;
  kwp_bootloader_req();
  return;
}


/* ---- disassembly ----
0a2a02  movb RL4,#0x2
0a2a04  movb 0xc05f,RL4
0a2a08  calls 0x0a266e
0a2a0c  rets
*/
