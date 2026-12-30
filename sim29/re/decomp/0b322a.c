// ign_knk_retard_lim_init @ 0b322a  (6 bytes)

/* Cold init (0dd90c): set knock-derived max retard ceiling 0xE15A = 0xFF */

void ign_knk_retard_lim_init(void)

{
  v_ign_knk_ret_ceil = 0xff;
  return;
}


/* ---- disassembly ----
0b322a  movb 0xe15a,0xff1e
0b322e  rets
*/
