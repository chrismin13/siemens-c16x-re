// evap_vapor_save_b @ 0aa680  (48 bytes)

/* Snapshots 0xC9F0->0xCA1E and 0xC9F4->0xCA02, clamps 0xC9F4<=0xC9FC, clears 0xFD28.12/.13 and
   timer 0xF836 */

void evap_vapor_save_b(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar1 = v_evap_vapor_conc;
  v_evap_vapor_saved = uVar1;
  uVar1 = v_evap_air_frac;
  DAT_00ca02 = uVar1;
  uVar2 = v_evap_air_frac;
  uVar3 = v_evap_max_air_frac;
  if (uVar3 <= uVar2) {
    uVar1 = v_evap_max_air_frac;
    v_evap_air_frac = uVar1;
  }
  uVar2 = v_fan_evap_flags_fd28;
  v_fan_evap_flags_fd28 = uVar2 & 0xdfff;
  uVar2 = v_fan_evap_flags_fd28;
  v_fan_evap_flags_fd28 = uVar2 & 0xefff;
  DAT_00f836 = 0;
  return;
}


/* ---- disassembly ----
0aa680  mov r4,0xc9f0
0aa684  mov 0xca1e,r4
0aa688  mov r5,0xc9f4
0aa68c  mov 0xca02,r5
0aa690  mov r2,0xc9f4
0aa694  cmp r2,0xc9fc
0aa698  jmpr cc_NC,0x0aa69e
0aa69a  jmpr cc_UC,0x0aa69c
0aa69c  LAB_0aa69c: jmpr cc_UC,0x0aa6a6
0aa69e  LAB_0aa69e: mov r4,0xc9fc
0aa6a2  mov 0xc9f4,r4
0aa6a6  LAB_0aa6a6: bclr 0xfd28.0xd
0aa6a8  bclr 0xfd28.0xc
0aa6aa  mov 0xf836,0xff1c
0aa6ae  rets
*/
