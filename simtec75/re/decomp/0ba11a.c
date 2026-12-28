// ign_opt_init @ 0ba11a  (10 bytes)

/* Sets the optimum spark angle 0xC919 to 0x3F = 0° (top dead centre) at start-up, until
   ign_opt_sum 0ba124 works it out. Called by ign_init_all 0ce878 */

void ign_opt_init(void)

{
  v_ign_opt = 0x3f;
  return;
}


/* ---- disassembly ----
0ba11a  movb RL1,#0x3f
0ba11e  movb 0xc919,RL1
0ba122  rets
*/
