// tq_eff_init @ 0d1298  (10 bytes)

/* Start value 1.0 (0x8000) for the torque factor 0xE56E. Called once from tq_init_all (0ce896) */

void tq_eff_init(void)

{
  v_tq_eff_prod = 0x8000;
  return;
}


/* ---- disassembly ----
0d1298  mov r12,#0x8000
0d129c  mov 0xe56e,r12
0d12a0  rets
*/
