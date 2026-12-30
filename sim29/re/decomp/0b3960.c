// ign_exh_retard_init @ 0b3960  (10 bytes)

/* Cold init (0dd90c): init exhaust-temp retard limit 0xE16C = 0xE16D = 0xFF */

void ign_exh_retard_init(void)

{
  DAT_00e16c = 0xff;
  v_ign_exh_ret_lim = 0xff;
  return;
}


/* ---- disassembly ----
0b3960  movb 0xe16c,0xff1e
0b3964  movb 0xe16d,0xff1e
0b3968  rets
*/
