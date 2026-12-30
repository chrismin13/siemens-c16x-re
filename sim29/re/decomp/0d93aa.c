// tq_eff_init @ 0d93aa  (10 bytes)

/* boot init (0dd90c): sets combined efficiency v_tq_eff_comb (0xD3CE) = 0x8000 (1.0) (S75 0d1298)
    */

void tq_eff_init(void)

{
  v_tq_eff_comb = 0x8000;
  return;
}


/* ---- disassembly ----
0d93aa  mov r4,#0x8000
0d93ae  mov 0xd3ce,r4
0d93b2  rets
*/
