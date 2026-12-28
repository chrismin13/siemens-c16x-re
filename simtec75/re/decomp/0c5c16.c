// air_baro_density_1s @ 0c5c16  (274 bytes)

/* 1 s: baro ratio E09A/E09C, density E0B0, baro corrections of VE offset E09E and slope E0A0, IAT x
   coolant density E0A4, VE diagnostic value CA83 */

void air_baro_density_1s(void)

{
  bool bVar1;
  undefined2 uVar2;
  
  if (((((v_air_sens_flags & 4) == 0) && ((v_air_sens_flags & 8) == 0)) ||
      ((DAT_00fda6 & 0x20) != 0)) || ((DAT_00fda6 & 4) != 0)) {
    DAT_00e09a = lib_div_shl16_rnd_sat(c_air_baro_default,0x5e38);
    v_air_baro_ratio_nvm = DAT_00e09a;
  }
  else if (((v_eng_flags & 2) == 0) && ((v_eng_flags & 1) == 0)) {
    DAT_00e09a = lib_div_shl16_rnd_sat(v_air_baro_nvm,0x5e38);
    uVar2 = lib_lerp_u16(v_air_baro_ratio_nvm,DAT_00e09a,(ushort)c_baro_ratio_pt1 << 8);
    v_air_baro_ratio_nvm._1_1_ = (byte)((ushort)uVar2 >> 8);
    if (v_air_baro_ratio_nvm._1_1_ < 0x60) {
      v_air_baro_ratio_nvm = 0x6000;
    }
    else {
      bVar1 = 0x93 < v_air_baro_ratio_nvm._1_1_;
      v_air_baro_ratio_nvm = uVar2;
      if (bVar1) {
        v_air_baro_ratio_nvm = 0x9300;
      }
    }
  }
  lib_axis_set_a_u8(0xb16,0x1c,v_iat);
  v_air_iat_corr_b = lib_split1d_u8(0x3026,0x1d);
  v_air_density = lib_muldiv_u16_rnd_sat(v_air_baro_nvm,0x418,v_iat + 300);
  lib_axis_set_a_u16(0x144e,0x1c,v_air_p_amb);
  v_ve_baro_ofs_fac = lib_split1d_u16(0x1958,0x1e);
  v_ve_baro_slp_fac = lib_split1d_u16(0x2944,0x1e);
  lib_axis_set_a_u8(0xded,0x1c,v_iat);
  lib_axis_set_b_u8(0xdf6,0x1c,v_ect);
  v_air_density_iat_ect = lib_split2d_u16(0xab8,0x1e);
  return;
}


/* ---- disassembly ----
0c5c16  jb 0xfd56.0x2,0x0c5c1e
0c5c1a  jnb 0xfd56.0x3,0x0c5c26
0c5c1e  LAB_0c5c1e: jb 0xfda6.0x5,0x0c5c26
0c5c22  jnb 0xfda6.0x2,0x0c5c3c
0c5c26  LAB_0c5c26: mov r12,0x50a
0c5c2a  mov r13,#0x5e38
0c5c2e  calls 0x0a4504
0c5c32  mov 0xe09c,r4
0c5c36  mov 0xe09a,r4
0c5c3a  jmpr cc_UC,0x0c5c8e
0c5c3c  LAB_0c5c3c: jb 0xfdbe.0x1,0x0c5c8e
0c5c40  jb 0xfdbe.0x0,0x0c5c8e
0c5c44  mov r12,0xd74e
0c5c48  mov r13,#0x5e38
0c5c4c  calls 0x0a4504
0c5c50  mov 0xe09a,r4
0c5c54  mov r12,0xe09c
0c5c58  mov r13,r4
0c5c5a  movbz r14,0x1fd
0c5c5e  shl r14,#0x8
0c5c60  calls 0x0a438a
0c5c64  mov 0xe09c,r4
0c5c68  movb RL1,0xe09d
0c5c6c  cmpb RL1,#0x60
0c5c70  jmpr cc_NC,0x0c5c7c
0c5c72  mov r12,#0x6000
0c5c76  mov 0xe09c,r12
0c5c7a  jmpr cc_UC,0x0c5c8e
0c5c7c  LAB_0c5c7c: movb RL1,0xe09d
0c5c80  cmpb RL1,#0x93
0c5c84  jmpr cc_ULE,0x0c5c8e
0c5c86  mov r12,#0x9300
0c5c8a  mov 0xe09c,r12
0c5c8e  LAB_0c5c8e: mov r12,#0xb16
0c5c92  mov r13,#0x1c
0c5c96  movbz r14,0xcb4f
0c5c9a  calls 0x0a3002
0c5c9e  mov r12,#0x3026
0c5ca2  mov r13,#0x1d
0c5ca6  calls 0x0a3168
0c5caa  movb 0xca83,RL4
0c5cae  mov r12,0xd74e
0c5cb2  mov r13,#0x418
0c5cb6  movbz r14,0xcb4f
0c5cba  add r14,#0x12c
0c5cbe  calls 0x0a461a
0c5cc2  mov 0xe0b0,r4
0c5cc6  mov r12,#0x144e
0c5cca  mov r13,#0x1c
0c5cce  mov r14,0xd706
0c5cd2  calls 0x0a30b6
0c5cd6  mov r12,#0x1958
0c5cda  mov r13,#0x1e
0c5cde  calls 0x0a31a0
0c5ce2  mov 0xe09e,r4
0c5ce6  mov r12,#0x2944
0c5cea  mov r13,#0x1e
0c5cee  calls 0x0a31a0
0c5cf2  mov 0xe0a0,r4
0c5cf6  mov r12,#0xded
0c5cfa  mov r13,#0x1c
0c5cfe  movbz r14,0xcb4f
0c5d02  calls 0x0a3002
0c5d06  mov r12,#0xdf6
0c5d0a  mov r13,#0x1c
0c5d0e  movbz r14,0xcb55
0c5d12  calls 0x0a3058
0c5d16  mov r12,#0xab8
0c5d1a  mov r13,#0x1e
0c5d1e  calls 0x0a3296
0c5d22  mov 0xe0a4,r4
0c5d26  rets
*/
