// sens_vref_init_boot @ 0dad9a  (16 bytes)

/* boot init (0dd90c): resets VREF diag state (0db242), seeds divider 0xE389=1, runs initial 0dae54
   sample */

void sens_vref_init_boot(void)

{
  sens_vref_state_reset();
  DAT_00e389 = 1;
  sens_vref_diag();
  return;
}


/* ---- disassembly ----
0dad9a  calla cc_UC,0x0db242
0dad9e  movb RL4,#0x1
0dada0  movb 0xe389,RL4
0dada4  calls 0x0dae54
0dada8  rets
*/
