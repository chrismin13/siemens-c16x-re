// kwp_reset_mode1_req @ 0a29f6  (12 bytes)

/* Triggers KWP reset/bootloader mode 1 (0xC05F=1) via kwp_bootloader_req (0a266e) */

void kwp_reset_mode1_req(void)

{
  v_kwp_pend_sub = 1;
  kwp_bootloader_req();
  return;
}


/* ---- disassembly ----
0a29f6  movb RL4,#0x1
0a29f8  movb 0xc05f,RL4
0a29fc  calls 0x0a266e
0a2a00  rets
*/
