// ign_adv_init @ 0b9bd6  (10 bytes)

/* Sets the main spark angle 0xC906 to 0x3F = 0° (top dead centre) at start-up, until ign_adv_sum
   0b9be0 works it out. Called by ign_init_all 0ce878 */

void ign_adv_init(void)

{
  v_ign_adv = 0x3f;
  return;
}


/* ---- disassembly ----
0b9bd6  movb RL1,#0x3f
0b9bda  movb 0xc906,RL1
0b9bde  rets
*/
