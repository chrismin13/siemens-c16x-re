// ign_coil_diag_accum_reset @ 0e6514  (18 bytes)

/* Resets 2-coil diagnostic slope/offset accumulators: 0xC384=0, 0xC386=0xFFFF, 0xC388=0,
   0xC38A=0xFFFF */

void ign_coil_diag_accum_reset(void)

{
  DAT_00c384 = 0;
  DAT_00c386 = 0xffff;
  DAT_00c388 = 0;
  DAT_00c38a = 0xffff;
  return;
}


/* ---- disassembly ----
0e6514  mov 0xc384,0xff1c
0e6518  mov 0xc386,0xff1e
0e651c  mov 0xc388,0xff1c
0e6520  mov 0xc38a,0xff1e
0e6524  rets
*/
