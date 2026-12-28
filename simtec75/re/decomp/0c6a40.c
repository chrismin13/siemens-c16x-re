// misf_engstop_init @ 0c6a40  (22 bytes)

/* engine-stop init (0d97a8): clears cut-recovery state 0xCA92..CA95 (0xCA94=1) and 0xFD58.14 */

void misf_engstop_init(void)

{
  v_misf_recov_cnt = 0;
  v_misf_recov_state = 1;
  v_misf_cyl_cut_mask = 0;
  v_misf_cut_cyl_cnt = 0;
  v_misf_map_flags = v_misf_map_flags & 0xbfff;
  return;
}


/* ---- disassembly ----
0c6a40  movb 0xca92,0xff1c
0c6a44  movb RL1,#0x1
0c6a46  movb 0xca94,RL1
0c6a4a  movb 0xca93,0xff1c
0c6a4e  movb 0xca95,0xff1c
0c6a52  bclr 0xfd58.0xe
0c6a54  rets
*/
