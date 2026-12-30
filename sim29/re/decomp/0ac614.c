// air_ve_baro_corr_calc @ 0ac614  (34 bytes)

/* Looks up ambient pressure (0xD0D8) 1D maps 91f9e -> 0xCA66 (VE offset baro factor) & 91fa6 ->
   0xCA68 (VE slope baro factor) */

void air_ve_baro_corr_calc(void)

{
  undefined2 uVar1;
  
  uVar1 = v_air_p_ambient;
  uVar1 = lib_map1d_u16_x16(0x5f9e,uVar1);
  v_air_ve_baro_ofs = uVar1;
  uVar1 = v_air_p_ambient;
  uVar1 = lib_map1d_u16_x16(0x5fa6,uVar1);
  v_air_ve_baro_slope = uVar1;
  return;
}


/* ---- disassembly ----
0ac614  mov r12,#0x5f9e
0ac618  mov r13,0xd0d8
0ac61c  calls 0x097dbc
0ac620  mov 0xca66,r4
0ac624  mov r12,#0x5fa6
0ac628  mov r13,0xd0d8
0ac62c  calls 0x097dbc
0ac630  mov 0xca68,r4
0ac634  rets
*/
