// lam_dfco_enrich_stall_clr @ 0c4cf2  (6 bytes)

/* Stall hook (0ddcb2): zeroes DFCO recovery lambda offset 0xD020 */

void lam_dfco_enrich_stall_clr(void)

{
  v_lam_dfco_enrich = 0;
  return;
}


/* ---- disassembly ----
0c4cf2  mov 0xd020,0xff1c
0c4cf6  rets
*/
