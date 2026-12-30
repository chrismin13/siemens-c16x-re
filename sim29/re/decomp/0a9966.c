// evap_biquad_init_both @ 0a9966  (64 bytes)

/* Initializes both EVAP biquad filter delay lines (air 0xC9E2..E8/96 and vapor 0xC99A/EA..EE/98) to
   current 0xC9E0 and 0xC992=0xC9F4*0xD04A>>8 */

void evap_biquad_init_both(void)

{
  undefined2 uVar1;
  undefined2 uVar2;
  
  uVar1 = v_evap_air_frac;
  uVar2 = v_air_cyl_flow;
  uVar2 = lib_mul_u16_shrn_sat(uVar1,uVar2,8);
  v_evap_flow_raw = uVar2;
  uVar1 = DAT_00c9e0;
  v_evap_air_biquad = uVar1;
  DAT_00c9e4 = uVar1;
  DAT_00c9e2 = uVar1;
  DAT_00c9e8 = uVar1;
  DAT_00c9e6 = uVar1;
  v_evap_vap_biquad = uVar2;
  DAT_00c9ea = uVar2;
  DAT_00c99a = uVar2;
  DAT_00c9ee = uVar2;
  DAT_00c9ec = uVar2;
  return;
}


/* ---- disassembly ----
0a9966  mov r12,0xc9f4
0a996a  mov r13,0xd04a
0a996e  mov r14,#0x8
0a9970  calls 0x098cda
0a9974  mov 0xc992,r4
0a9978  mov r5,0xc9e0
0a997c  mov 0xc996,r5
0a9980  mov 0xc9e4,r5
0a9984  mov 0xc9e2,r5
0a9988  mov 0xc9e8,r5
0a998c  mov 0xc9e6,r5
0a9990  mov 0xc998,r4
0a9994  mov 0xc9ea,r4
0a9998  mov 0xc99a,r4
0a999c  mov 0xc9ee,r4
0a99a0  mov 0xc9ec,r4
0a99a4  rets
*/
