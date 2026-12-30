// misf_prep_stall_reset @ 0cbcdc  (6 bytes)

/* Stall hook (0ddcb2): wrapper calling misf_prep_state_reset (0cc58e) */

void misf_prep_stall_reset(void)

{
  misf_prep_state_reset();
  return;
}


/* ---- disassembly ----
0cbcdc  calla cc_UC,0x0cc58e
0cbce0  rets
*/
