// evap_resume_mode_clr @ 0aa3b0  (6 bytes)

/* Clears EVAP purge resume-mode flag 0xE0EB = 0 */

void evap_resume_mode_clr(void)

{
  DAT_00e0eb = 0;
  return;
}


/* ---- disassembly ----
0aa3b0  movb 0xe0eb,0xff1c
0aa3b4  rets
*/
