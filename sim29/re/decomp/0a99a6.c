// evap_biquad_init_vapor @ 0a99a6  (26 bytes)

/* Resets EVAP vapor biquad delay line (0xC998/9A/EA/EC/EE) to current purge flow 0xC992 */

void evap_biquad_init_vapor(void)

{
  undefined2 uVar1;
  
  uVar1 = v_evap_flow_raw;
  v_evap_vap_biquad = uVar1;
  DAT_00c9ea = uVar1;
  DAT_00c99a = uVar1;
  DAT_00c9ee = uVar1;
  DAT_00c9ec = uVar1;
  return;
}


/* ---- disassembly ----
0a99a6  mov r4,0xc992
0a99aa  mov 0xc998,r4
0a99ae  mov 0xc9ea,r4
0a99b2  mov 0xc99a,r4
0a99b6  mov 0xc9ee,r4
0a99ba  mov 0xc9ec,r4
0a99be  rets
*/
