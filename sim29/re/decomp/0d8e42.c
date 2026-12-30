// tq_cyl_cut_stop_init @ 0d8e42  (10 bytes)

/* engine-stop hook (0ddcb2): clears v_tq_cyl_cut_act_eff (0xD386) and v_tq_cyl_cut_cnt (0xE34F) */

void tq_cyl_cut_stop_init(void)

{
  v_tq_cyl_cut_act_eff = 0;
  v_tq_cyl_cut_cnt = 0;
  return;
}


/* ---- disassembly ----
0d8e42  mov 0xd386,0xff1c
0d8e46  movb 0xe34f,0xff1c
0d8e4a  rets
*/
