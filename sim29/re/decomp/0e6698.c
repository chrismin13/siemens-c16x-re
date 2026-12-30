// inj_prime_enable @ 0e6698  (8 bytes)

/* Enables prime injection for all 4 cylinders: sets v_inj_prime_mask (0xE7DC) = 0x0F (S75 095ffe)
    */

void inj_prime_enable(void)

{
  v_inj_prime_mask = 0xf;
  return;
}


/* ---- disassembly ----
0e6698  movb RL4,#0xf
0e669a  movb 0xe7dc,RL4
0e669e  rets
*/
