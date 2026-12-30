// misf_boot_init @ 0c9cd0  (30 bytes)

/* Boot init (0dd90c): calls 0cb5a6, 0cb51a, 0cb5d0, 0cb612, zeroes rev counter 0xD164, loads
   0xE478=0xF1CEC */

void misf_boot_init(void)

{
  misf_seg_hist_clear();
  misf_adapt_state_reset();
  misf_roughroad_reset();
  misf_qual_reset();
  v_misf_rev_cnt = 0;
  DAT_00e478 = DAT_0f1cec;
  return;
}


/* ---- disassembly ----
0c9cd0  calls 0x0cb5a6
0c9cd4  calls 0x0cb51a
0c9cd8  calls 0x0cb5d0
0c9cdc  calls 0x0cb612
0c9ce0  mov 0xd164,0xff1c
0c9ce4  mov r4,0x1cec
0c9ce8  mov 0xe478,r4
0c9cec  rets
*/
