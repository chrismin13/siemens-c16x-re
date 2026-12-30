// fuel_crank_first_tooth @ 0d3cd2  (16 bytes)

/* Event-3 crank-sync hook (0ddf2e): computes crank-start hot-soak factors (0d41ae), cranking
   injection pulsewidth (0d46a4), and cranking EOI angle (0d457a) */

void fuel_crank_first_tooth(void)

{
  fuel_hotsoak_crank_fac();
  fuel_crank_ti_calc();
  fuel_crank_eoi_calc();
  FUN_0001bc();
  return;
}


/* ---- disassembly ----
0d3cd2  calls 0x0d41ae
0d3cd6  calls 0x0d46a4
0d3cda  calls 0x0d457a
0d3cde  trap #0x0001bc
0d3ce0  rets
*/
