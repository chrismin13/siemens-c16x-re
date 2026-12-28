// lam_diag_clear_done @ 0c350c  (4 bytes)

/* DTC-clear hook (from 0dfd7c): clear FD52.11 (downstream O2 FC test done latch) */

void lam_diag_clear_done(void)

{
  v_lam_oil_flags = v_lam_oil_flags & 0xf7ff;
  return;
}


/* ---- disassembly ----
0c350c  bclr 0xfd52.0xb
0c350e  rets
*/
