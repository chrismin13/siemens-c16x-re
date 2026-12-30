// evap_vapor_save_a @ 0aa646  (58 bytes)

/* Snapshots learned EVAP vapor concentration 0xC9F0->0xCA1E, 0xCA20->0xCA22, purge frac
   0xC9F4->0xCA02, clamps 0xC9F4<=0xC9FC, clears 0xFD28.15 */

void evap_vapor_save_a(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar1 = v_evap_vapor_conc;
  v_evap_vapor_saved = uVar1;
  uVar1 = DAT_00ca20;
  DAT_00ca22 = uVar1;
  uVar1 = v_evap_air_frac;
  DAT_00ca02 = uVar1;
  uVar1 = DAT_00ca04;
  DAT_00ca06 = uVar1;
  uVar2 = v_fan_evap_flags_fd28;
  v_fan_evap_flags_fd28 = uVar2 & 0x7fff;
  uVar3 = v_evap_max_air_frac;
  uVar2 = v_evap_air_frac;
  if (uVar3 < uVar2) {
    uVar1 = v_evap_max_air_frac;
    v_evap_air_frac = uVar1;
  }
  return;
}


/* ---- disassembly ----
0aa646  mov r4,0xc9f0
0aa64a  mov 0xca1e,r4
0aa64e  mov r5,0xca20
0aa652  mov 0xca22,r5
0aa656  mov r2,0xc9f4
0aa65a  mov 0xca02,r2
0aa65e  mov r3,0xca04
0aa662  mov 0xca06,r3
0aa666  bclr 0xfd28.0xf
0aa668  mov r1,0xc9fc
0aa66c  cmp r1,0xc9f4
0aa670  jmpr cc_NC,0x0aa67e
0aa672  jmpr cc_UC,0x0aa674
0aa674  LAB_0aa674: mov r4,0xc9fc
0aa678  mov 0xc9f4,r4
0aa67c  jmpr cc_UC,0x0aa67e
0aa67e  LAB_0aa67e: rets
*/
