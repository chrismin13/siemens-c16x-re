// sens_oil_lvl_tmr_cb @ 0c3fb4  (4 bytes)

/* soft-timer callback (F660): clear FD52.15 oil-level initial-inhibit bit */

void sens_oil_lvl_tmr_cb(void)

{
  v_lam_oil_flags = v_lam_oil_flags & 0x7fff;
  return;
}


/* ---- disassembly ----
0c3fb4  bclr 0xfd52.0xf
0c3fb6  rets
*/
