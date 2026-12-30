// fuel_cut_ramp_init @ 0b68a4  (8 bytes)

/* Cold init (0dd90c): initialize staged fuel-cut phase index 0xE17E = 1 */

void fuel_cut_ramp_init(void)

{
  DAT_00e17e = 1;
  return;
}


/* ---- disassembly ----
0b68a4  movb RL4,#0x1
0b68a6  movb 0xe17e,RL4
0b68aa  rets
*/
