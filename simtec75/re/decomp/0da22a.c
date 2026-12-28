// eng_fc_delay_cb @ 0da22a  (4 bytes)

/* 10 ms soft timer 18 (0xF614) callback: FD80.1 = overrun fuel-cut delay elapsed */

void eng_fc_delay_cb(void)

{
  v_eng_fc_flags = v_eng_fc_flags | 2;
  return;
}


/* ---- disassembly ----
0da22a  bset 0xfd80.0x1
0da22c  rets
*/
