// air_pi_filter_10ms @ 0c4df8  (96 bytes)

/* PT1 of the two PI integrals for the inverse model (D70C->D70E k=70123/256, D6FA->D6FC
   k=70126/256). With FDA6.2 set a positive integral is frozen at the last D71E */

void air_pi_filter_10ms(void)

{
  v_air_baro_pi_i_f = lib_lerp_s16(v_air_baro_pi_i_f,v_air_baro_pi_i,(ushort)c_air_pi_pt1_a << 8);
  if ((DAT_00fda6 & 4) == 0) {
    DAT_00d71e = v_air_pi_i;
    v_air_pi_i_f = lib_lerp_s16(v_air_pi_i_f,v_air_pi_i,(ushort)c_p0068_filt._1_1_ << 8);
    return;
  }
  if (v_air_pi_i < 1) {
    v_air_pi_i_f = 0;
    return;
  }
  v_air_pi_i_f = lib_lerp_s16(v_air_pi_i_f,DAT_00d71e,(ushort)c_p0068_filt._1_1_ << 8);
  return;
}


/* ---- disassembly ----
0c4df8  mov r12,0xd70e
0c4dfc  mov r13,0xd70c
0c4e00  movbz r14,0x123
0c4e04  shl r14,#0x8
0c4e06  calls 0x0a4352
0c4e0a  mov 0xd70e,r4
0c4e0e  jnb 0xfda6.0x2,0x0c4e38
0c4e12  mov r12,0xd6fa
0c4e16  cmp r12,#0x0
0c4e18  jmpr cc_SLE,0x0c4e32
0c4e1a  mov r12,0xd6fc
0c4e1e  mov r13,0xd71e
0c4e22  movbz r14,0x126
0c4e26  shl r14,#0x8
0c4e28  calls 0x0a4352
0c4e2c  mov 0xd6fc,r4
0c4e30  rets
0c4e32  LAB_0c4e32: mov 0xd6fc,0xff1c
0c4e36  rets
0c4e38  LAB_0c4e38: mov r12,0xd6fa
0c4e3c  mov 0xd71e,r12
0c4e40  mov r12,0xd6fc
0c4e44  mov r13,0xd6fa
0c4e48  movbz r14,0x126
0c4e4c  shl r14,#0x8
0c4e4e  calls 0x0a4352
0c4e52  mov 0xd6fc,r4
0c4e56  rets
*/
