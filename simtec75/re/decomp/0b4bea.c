// cru_speed_filter_init @ 0b4bea  (38 bytes)

/* computes Tustin low-pass coeffs 0xD1AE = round(65536/(n+1)) and 0xD1B0 = round(65536*(n-1)/(n+1))
   with n = cal 0x70433 (60) */

void cru_speed_filter_init(void)

{
  v_cru_speed_filt_b = lib_div_shl16_rnd_sat(1,c_cru_speed_filt + 1);
  v_cru_speed_filt_a = lib_div_shl16_rnd_sat(c_cru_speed_filt - 1,c_cru_speed_filt + 1);
  return;
}


/* ---- disassembly ----
0b4bea  mov r12,#0x1
0b4bec  movbz r13,0x433
0b4bf0  add r13,#0x1
0b4bf2  calls 0x0a4504
0b4bf6  mov 0xd1ae,r4
0b4bfa  movbz r12,0x433
0b4bfe  sub r12,#0x1
0b4c00  movbz r13,0x433
0b4c04  add r13,#0x1
0b4c06  calls 0x0a4504
0b4c0a  mov 0xd1b0,r4
0b4c0e  rets
*/
