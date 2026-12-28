// tq_lam_eff_init @ 0aab0a  (26 bytes)

/* Start values of the mixture (lambda) torque factors: 0xCFD6, 0xCFD8 and 0xCFDA = 0x8000 (1.0) and
   the best-torque lambda word 0xCFDC = 0x400 (lambda 1.0). Not ignition, as the old text said: the
   same words are later filled from the lambda curve 0x78A98 (0aab70-0aabd0). Called once from
   tq_init_all (0ce8c6) */

void tq_lam_eff_init(void)

{
  DAT_00cfda = 0x8000;
  v_tq_lam_eff = 0x8000;
  v_tq_lam_eff_base = 0x8000;
  v_tq_lam_opt = 0x400;
  return;
}


/* ---- disassembly ----
0aab0a  mov r12,#0x8000
0aab0e  mov 0xcfda,r12
0aab12  mov 0xcfd8,r12
0aab16  mov 0xcfd6,r12
0aab1a  mov r13,#0x400
0aab1e  mov 0xcfdc,r13
0aab22  rets
*/
