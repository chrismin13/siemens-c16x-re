// tq_cyl_cut_init @ 0d3a12  (16 bytes)

/* Engine stopped (0d9898): share of injections 0xE670 = 0, skip pattern 0xCBB6 = 0, 0xFD74.5 clear,
   then 0d0ce4 so the pattern is taken over at once */

void tq_cyl_cut_init(void)

{
  v_tq_cyl_eff = 0;
  v_cyl_cut_pattern_req = 0;
  DAT_00fd74 = DAT_00fd74 & 0xffdf;
  tq_cyl_cut_apply();
  return;
}


/* ---- disassembly ----
0d3a12  mov 0xe670,0xff1c
0d3a16  movb 0xcbb6,0xff1c
0d3a1a  bclr 0xfd74.0x5
0d3a1c  calls 0x0d0ce4
0d3a20  rets
*/
