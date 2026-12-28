// air_path_adapt_1s @ 0c4cf2  (262 bytes)

/* 1 s: IAT density D6F4; moves the filtered area-PI integral into NVM additive D752 (544-1216 rpm,
   ratio < 0.43) or multiplier D754 (3008-4992 rpm, ratio 0.48-0.55) */

void air_path_adapt_1s(void)

{
  short sVar1;
  undefined2 uVar2;
  undefined2 uVar3;
  short sVar4;
  
  lib_axis_set_a_u8(0xb16,0x1c,v_iat);
  v_air_iat_density = lib_split1d_u16((short)&m_air_iat_density,0x1c);
  v_air_flags = v_air_flags & 0xfe7f;
  if ((v_air_sens_flags & 2) == 0) {
    if (((v_air_sens_flags & 1) == 0) && ((DAT_00fda6 & 4) == 0)) {
      if ((c_air_adapt_add_rpm_min < v_rpm32) &&
         ((v_rpm32 < c_air_adapt_add_rpm_max && (v_air_pratio < c_air_adapt_add_pr_max)))) {
        v_air_flags = v_air_flags | 0x80;
        uVar2 = lib_mul_s16_u8_shr8(v_air_pi_i_f,c_air_adapt_step);
        uVar3 = lib_mul_s16_u16_shr15_sat(uVar2,v_air_thr_area_meas);
        uVar3 = lib_add_sat_s16(uVar3,v_air_adapt_add_nvm);
        sVar1 = lib_clamp_s16(uVar3,c_air_adapt_add_min,c_air_adapt_add_max);
        sVar4 = v_air_adapt_mul_nvm;
        if (sVar1 == v_air_adapt_add_nvm) {
          return;
        }
      }
      else {
        if (v_rpm32 <= c_air_adapt_mul_rpm_min) {
          return;
        }
        if (c_air_adapt_mul_rpm_max <= v_rpm32) {
          return;
        }
        if (v_air_pratio <= c_air_adapt_mul_pr_min) {
          return;
        }
        if (c_air_adapt_mul_pr_max <= v_air_pratio) {
          return;
        }
        v_air_flags = v_air_flags | 0x100;
        uVar2 = lib_mul_s16_u8_shr8(v_air_pi_i_f,c_air_adapt_step);
        uVar3 = lib_add_sat_s16(uVar2,v_air_adapt_mul_nvm);
        sVar4 = lib_clamp_s16(uVar3,c_air_adapt_mul_min,c_air_adapt_mul_max);
        sVar1 = v_air_adapt_add_nvm;
        if (sVar4 == v_air_adapt_mul_nvm) {
          return;
        }
      }
      v_air_adapt_mul_nvm = sVar4;
      v_air_adapt_add_nvm = sVar1;
      v_air_pi_i = lib_sub_sat_s16(v_air_pi_i,uVar2);
    }
  }
  else {
    DAT_00d750 = 0;
    v_air_adapt_add_nvm = 0;
    v_air_adapt_mul_nvm = 0;
  }
  return;
}


/* ---- disassembly ----
0c4cf2  mov [-r0],r9
0c4cf4  mov [-r0],r8
0c4cf6  mov r12,#0xb16
0c4cfa  mov r13,#0x1c
0c4cfe  movbz r14,0xcb4f
0c4d02  calls 0x0a3002
0c4d06  mov r12,#0x1b98
0c4d0a  mov r13,#0x1c
0c4d0e  calls 0x0a31a0
0c4d12  mov 0xd6f4,r4
0c4d16  bclr 0xfd54.0x7
0c4d18  bclr 0xfd54.0x8
0c4d1a  jb 0xfd56.0x1,0x0c4de6
0c4d1e  jb 0xfd56.0x0,0x0c4df2
0c4d22  jb 0xfda6.0x2,0x0c4df2
0c4d26  movb RL1,0xcada
0c4d2a  cmpb RL1,0x252
0c4d2e  jmpr cc_ULE,0x0c4d82
0c4d30  cmpb RL1,0x251
0c4d34  jmpr cc_NC,0x0c4d82
0c4d36  mov r8,0xd6fe
0c4d3a  cmp r8,0x6aa
0c4d3e  jmpr cc_NC,0x0c4d82
0c4d40  bset 0xfd54.0x7
0c4d42  mov r12,0xd6fc
0c4d46  movbz r13,0xe4
0c4d4a  calls 0x0a4970
0c4d4e  mov r8,r4
0c4d50  mov r12,r8
0c4d52  mov r13,0xe092
0c4d56  calls 0x0a4a5a
0c4d5a  mov r12,r4
0c4d5c  mov r13,0xd752
0c4d60  calls 0x0a4270
0c4d64  mov r12,r4
0c4d66  mov r13,0x8d0
0c4d6a  mov r14,0x8ce
0c4d6e  calls 0x0a4756
0c4d72  mov r9,r4
0c4d74  cmp r9,0xd752
0c4d78  jmpa cc_EQ,0x0c4df2
0c4d7c  mov 0xd752,r9
0c4d80  jmpr cc_UC,0x0c4dd6
0c4d82  LAB_0c4d82: movb RL1,0xcada
0c4d86  cmpb RL1,0x254
0c4d8a  jmpr cc_ULE,0x0c4df2
0c4d8c  cmpb RL1,0x253
0c4d90  jmpr cc_NC,0x0c4df2
0c4d92  mov r8,0xd6fe
0c4d96  cmp r8,0x6ae
0c4d9a  jmpr cc_ULE,0x0c4df2
0c4d9c  cmp r8,0x6ac
0c4da0  jmpr cc_NC,0x0c4df2
0c4da2  bset 0xfd54.0x8
0c4da4  mov r12,0xd6fc
0c4da8  movbz r13,0xe4
0c4dac  calls 0x0a4970
0c4db0  mov r8,r4
0c4db2  mov r12,r8
0c4db4  mov r13,0xd754
0c4db8  calls 0x0a4270
0c4dbc  mov r12,r4
0c4dbe  mov r13,0x8d4
0c4dc2  mov r14,0x8d2
0c4dc6  calls 0x0a4756
0c4dca  mov r9,r4
0c4dcc  cmp r9,0xd754
0c4dd0  jmpr cc_EQ,0x0c4df2
0c4dd2  mov 0xd754,r9
0c4dd6  LAB_0c4dd6: mov r12,0xd6fa
0c4dda  mov r13,r8
0c4ddc  calls 0x0a4e2a
0c4de0  mov 0xd6fa,r4
0c4de4  jmpr cc_UC,0x0c4df2
0c4de6  LAB_0c4de6: mov 0xd750,0xff1c
0c4dea  mov 0xd752,0xff1c
0c4dee  mov 0xd754,0xff1c
0c4df2  LAB_0c4df2: mov r8,[r0+]
0c4df4  mov r9,[r0+]
0c4df6  rets
*/
