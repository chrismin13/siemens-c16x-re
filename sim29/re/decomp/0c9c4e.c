// fuel_base_mass_calc @ 0c9c4e  (30 bytes)

/* Segment (0d3ca2): computes stoichiometric base fuel mass 0xD102 = (v_air_charge 0xD046 *
   cal[0xF1BE4] >> 16) >> 3 */

void fuel_base_mass_calc(void)

{
  undefined2 uVar1;
  ushort uVar2;
  
  uVar2 = v_eng_state_flags;
  if ((uVar2 & 0x100) == 0) {
    uVar1 = v_air_charge;
    uVar2 = lib_mul_u16_shr16(uVar1,c_fuel_stoich_fac);
    v_fuel_mass_base = uVar2 >> 3;
    return;
  }
  v_fuel_mass_base = 0;
  return;
}


/* ---- disassembly ----
0c9c4e  jnb 0xfd30.0x8,0x0c9c58
0c9c52  mov 0xd102,0xff1c
0c9c56  rets
0c9c58  LAB_0c9c58: mov r12,0xd046
0c9c5c  mov r13,0x1be4
0c9c60  calls 0x098c20
0c9c64  shr r4,#0x3
0c9c66  mov 0xd102,r4
0c9c6a  rets
*/
