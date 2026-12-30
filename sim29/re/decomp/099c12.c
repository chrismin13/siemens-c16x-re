// nvm_vid_overlay_restore @ 099c12  (14 bytes)

/* Restores calibration-RAM overlay registers atomically: ADDRSEL2=0xF04, DPP2=0x3F */

void nvm_vid_overlay_restore(void)

{
  __atomic(3);
  ADDRSEL2 = 0xf04;
  DPP2 = 0x3f;
  return;
}


/* ---- disassembly ----
099c12  atomic #0x3
099c14  mov 0xfe1a,#0xf04
099c18  mov 0xfe04,#0x3f
099c1c  nop
099c1e  rets
*/
