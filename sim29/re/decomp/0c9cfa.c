// misf_stall_reset @ 0c9cfa  (22 bytes)

/* Stall hook (0ddcb2): resets misfire pipelines (0cb5a6, 0cb51a, 0cb5d0, 0cb612) and clears
   0xE273=0 */

void misf_stall_reset(void)

{
  misf_seg_hist_clear();
  misf_adapt_state_reset();
  misf_roughroad_reset();
  misf_qual_reset();
  v_misf_det_level = 0;
  return;
}


/* ---- disassembly ----
0c9cfa  calls 0x0cb5a6
0c9cfe  calls 0x0cb51a
0c9d02  calls 0x0cb5d0
0c9d06  calls 0x0cb612
0c9d0a  movb 0xe273,0xff1c
0c9d0e  rets
*/
