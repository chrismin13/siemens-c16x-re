// ccp_cal_page_to_flash @ 0a79f8  (10 bytes)

/* Helper switching calibration overlay back to Flash reference page via ccp_cal_page_select(0,
   0x0F) */

void ccp_cal_page_to_flash(void)

{
  ccp_cal_page_select(0,0xf);
  return;
}


/* ---- disassembly ----
0a79f8  mov r12,#0x0
0a79fa  mov r13,#0xf
0a79fc  calls 0x0a79a0
0a7a00  rets
*/
