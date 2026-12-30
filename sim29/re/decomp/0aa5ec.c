// evap_vapor_adapt_init @ 0aa5ec  (90 bytes)

/* Initializes EVAP vapor concentration estimator (0xC9F0=0xCA1A=0xCA1E, 0xCA0A=0xC9F8 baseline
   lambda PI, 0xCA12=0xC9F0, clears accumulators) */

void evap_vapor_adapt_init(void)

{
  undefined2 uVar1;
  ushort uVar2;
  
  uVar1 = v_evap_vapor_saved;
  v_evap_vapor_conc = uVar1;
  v_evap_vapor_raw = uVar1;
  DAT_00ca20 = 0;
  DAT_00ca04 = 0;
  uVar1 = DAT_00c9f8;
  DAT_00ca0a = uVar1;
  uVar1 = v_evap_vapor_conc;
  DAT_00ca12 = uVar1;
  DAT_00ca14 = 0;
  DAT_00ca16 = 0;
  DAT_00ca18 = 0;
  DAT_00ca26 = 0;
  DAT_00ca24 = 0;
  uVar2 = v_evap_flags_fd2a;
  v_evap_flags_fd2a = uVar2 & 0xfff7;
  DAT_00ca2a = DAT_0f1e38;
  uVar2 = v_evap_flags_fd2a;
  v_evap_flags_fd2a = uVar2 & 0xffdf;
  uVar2 = v_evap_flags_fd2a;
  v_evap_flags_fd2a = uVar2 & 0xfffd;
  uVar2 = v_evap_flags_fd2a;
  v_evap_flags_fd2a = uVar2 & 0xffef;
  uVar2 = v_fan_evap_flags_fd28;
  v_fan_evap_flags_fd28 = uVar2 | 0x8000;
  v_evap_air_frac = DAT_0f1dce;
  evap_biquad_init_both();
  return;
}


/* ---- disassembly ----
0aa5ec  mov r4,0xca1e
0aa5f0  mov 0xc9f0,r4
0aa5f4  mov 0xca1a,r4
0aa5f8  mov 0xca20,0xff1c
0aa5fc  mov 0xca04,0xff1c
0aa600  mov r5,0xc9f8
0aa604  mov 0xca0a,r5
0aa608  mov r4,0xc9f0
0aa60c  mov r5,#0x0
0aa60e  mov 0xca12,r4
0aa612  mov 0xca14,r5
0aa616  mov 0xca16,0xff1c
0aa61a  mov 0xca18,0xff1c
0aa61e  mov 0xca26,0xff1c
0aa622  mov 0xca24,0xff1c
0aa626  bclr 0xfd2a.0x3
0aa628  mov r2,0x1e38
0aa62c  mov 0xca2a,r2
0aa630  bclr 0xfd2a.0x5
0aa632  bclr 0xfd2a.0x1
0aa634  bclr 0xfd2a.0x4
0aa636  bset 0xfd28.0xf
0aa638  mov r3,0x1dce
0aa63c  mov 0xc9f4,r3
0aa640  calls 0x0a9966
0aa644  rets
*/
