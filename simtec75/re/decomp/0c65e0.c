// air_ve_apply_corr @ 0c65e0  (54 bytes)

/* applies baro/temp/residual corrections to base VE offset 0xE0AA and slope 0xE0AC -> final
   cylinder offset 0xE094 and slope 0xE096 */

void air_ve_apply_corr(void)

{
  undefined2 uVar1;
  
  uVar1 = lib_mul_u16_shr15_sat(v_air_ve_offset_base,v_ve_baro_ofs_fac);
  v_air_ve_offset = lib_sub_u16_s16_sat_u16(uVar1,v_ve_resid_ofs);
  uVar1 = lib_mul_u16_shr15_sat(v_air_ve_slope_base,v_air_temp_corr_f);
  v_air_ve_slope = lib_mul_u16_shr15_sat(uVar1,v_ve_baro_slp_fac);
  return;
}


/* ---- disassembly ----
0c65e0  mov r12,0xe0aa
0c65e4  mov r13,0xe09e
0c65e8  calls 0x0a4b7c
0c65ec  mov r12,r4
0c65ee  mov r13,0xe0b2
0c65f2  calls 0x0a4eda
0c65f6  mov 0xe094,r4
0c65fa  mov r12,0xe0ac
0c65fe  mov r13,0xe0a2
0c6602  calls 0x0a4b7c
0c6606  mov r12,r4
0c6608  mov r13,0xe0a0
0c660c  calls 0x0a4b7c
0c6610  mov 0xe096,r4
0c6614  ret
*/
