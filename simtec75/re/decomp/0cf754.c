// sens_ect_diag_reset @ 0cf754  (26 bytes)

/* called by eng_stop_init: clears ECT/ECT2 jump counters 0xCB62/0xCB64 and resets 0xFD68
   plausibility bits */

void sens_ect_diag_reset(void)

{
  DAT_00cb62 = 0;
  v_temp_flags = v_temp_flags & 0xdffd | 0x745;
  DAT_00cb64 = 0;
  return;
}


/* ---- disassembly ----
0cf754  bset 0xfd68.0x0
0cf756  bset 0xfd68.0x2
0cf758  bset 0xfd68.0x6
0cf75a  bclr 0xfd68.0x1
0cf75c  movb 0xcb62,0xff1c
0cf760  bset 0xfd68.0xa
0cf762  bset 0xfd68.0x9
0cf764  bset 0xfd68.0x8
0cf766  bclr 0xfd68.0xd
0cf768  movb 0xcb64,0xff1c
0cf76c  rets
*/
