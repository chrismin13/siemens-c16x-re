// lam_ltft_snap_copy @ 0c2962  (14 bytes)

/* copy idle additive LTFT 0xF47A -> 0xF49C/0xF49E on start init (called from 0d7bc6) */

void lam_ltft_snap_copy(void)

{
  v_lam_ltft_add_cold = v_lam_ltft_add;
  v_lam_ltft_mul_cold = v_lam_ltft_add;
  return;
}


/* ---- disassembly ----
0c2962  mov r12,0xf47a
0c2966  mov 0xf49c,r12
0c296a  mov 0xf49e,r12
0c296e  rets
*/
