// evap_phase_clear @ 0ac2b6  (6 bytes)

/* clear evap phase state */

void evap_phase_clear(void)

{
  v_evap_phase = 0;
  return;
}


/* ---- disassembly ----
0ac2b6  mov 0xd05e,0xff1c
0ac2ba  rets
*/
