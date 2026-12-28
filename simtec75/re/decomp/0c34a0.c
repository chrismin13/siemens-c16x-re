// lam_fc_clear_flag @ 0c34a0  (8 bytes)

/* [unused] in effect: clears FD52.5 unless FD60.0 is set, when the engine starts to run (0d997c,
   0da082). FD52.5 is never set and never read anywhere, so it does nothing */

void lam_fc_clear_flag(void)

{
  if ((v_obd_dc_flags & 1) == 0) {
    v_lam_oil_flags = v_lam_oil_flags & 0xffdf;
  }
  return;
}


/* ---- disassembly ----
0c34a0  jb 0xfd60.0x0,0x0c34a6
0c34a4  bclr 0xfd52.0x5
0c34a6  LAB_0c34a6: rets
*/
