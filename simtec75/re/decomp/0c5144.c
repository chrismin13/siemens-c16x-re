// air_baro_adapt @ 0c5144  (694 bytes)

/* learns NVM ambient D74E: low ratio from throttle area vs flow (after 180 passes, step +7/-2,
   deadband 181), high ratio from the baro PI integral, or lambda trim E74C with no air sensor;
   clamp 7050E..7050C */

void air_baro_adapt(void)

{
  bool bVar1;
  short sVar2;
  short sVar3;
  undefined2 uVar4;
  ushort uVar5;
  undefined2 uVar6;
  ushort uVar7;
  
  sVar2 = DAT_00d73c;
  if ((((v_eng_flags & 1) != 0) || ((v_eng_flags & 2) != 0)) || ((v_pwr_flags & 0x800) == 0)) {
    DAT_00d724 = 0;
    return;
  }
  if ((v_air_flags & 0x8000) != 0) {
    v_air_p_amb = c_air_baro_default;
    DAT_00d724 = 0;
    v_air_baro_nvm = c_air_baro_default;
    return;
  }
  if (v_air_pratio < c_baro_adapt_pratio) {
    DAT_00d73e = 0;
    if ((v_air_flags & 0x4000) == 0) {
      if (((v_air_sens_flags & 4) != 0) || ((v_air_sens_flags & 8) != 0)) {
        sVar3 = v_air_thr_area_meas;
        if (c_baro_adapt_area_en != '\0') {
          uVar6 = lib_mul_s16_u16_shr15_sat(v_air_adapt_mul_nvm,v_air_thr_area_meas);
          uVar6 = lib_add_u16_s16_sat_u16(v_air_thr_area_meas,uVar6);
          sVar3 = lib_add_u16_s16_sat_u16(uVar6,v_air_adapt_add_nvm);
        }
        uVar7 = sVar2 + 1;
        if ((((v_drv_misc_flags & 0x100) == 0) || (bVar1 = uVar7 != 1, uVar7 = sVar2 + 2, bVar1)) &&
           (uVar7 != 1)) {
          DAT_00d72e = lib_lerp_u16(DAT_00d72e,v_air_flow_ref,
                                    (ushort)(byte)c_baro_adapt_flow_pt1 << 8);
          DAT_00d71a = lib_lerp_u16(DAT_00d71a,sVar3,(ushort)c_baro_adapt_area_pt1 << 8);
        }
        else {
          DAT_00d72e = v_air_flow_ref;
          DAT_00d71a = sVar3;
        }
        if ((((v_eng_flags & 0x20) == 0) || (c_baro_adapt_overrun_pr_max <= v_air_pratio)) ||
           ((v_rpm32 <= c_baro_adapt_rpm_min ||
            ((uVar5 = lib_abs_s16(v_air_p_man_dp), c_baro_adapt_dp_max <= uVar5 ||
             (v_thr_angle <= c_baro_adapt_thr_min)))))) {
          uVar7 = 0;
        }
        if (uVar7 < c_baro_adapt_samples_lo) {
          DAT_00d726 = 0;
          DAT_00d724 = 0;
          DAT_00d73c = uVar7;
        }
        else {
          DAT_00d73c = 0;
          uVar6 = lib_mul_u16_shr16(v_air_iat_density << 1,v_air_psi_b);
          uVar6 = lib_mul_u16_shr16(uVar6,DAT_00d71a << 1);
          uVar6 = lib_div_u32_u16_rnd_sat(DAT_00d72e << 8,DAT_00d72e >> 8,uVar6);
          uVar4 = lib_muldiv_u16_rnd_sat(v_air_psi_m,v_air_p_man,v_air_psi_b);
          uVar7 = lib_add_sat_u16(uVar6,uVar4);
          DAT_00d726 = uVar7;
          DAT_00d728 = uVar7;
          uVar5 = lib_add_sat_u16(v_air_baro_nvm,c_baro_adapt_deadband);
          if (uVar5 < uVar7) {
            DAT_00d724 = c_baro_adapt_step_up;
          }
          else {
            uVar5 = lib_sub_sat_u16(v_air_baro_nvm,c_baro_adapt_deadband);
            if (uVar7 < uVar5) {
              DAT_00d724 = c_baro_adapt_step_dn;
            }
          }
        }
        goto LAB_0c53aa;
      }
      DAT_00d726 = 0;
    }
    DAT_00d724 = 0;
    DAT_00d73c = 0;
    goto LAB_0c53aa;
  }
  DAT_00d73c = 0;
  if (((v_air_sens_flags & 8) == 0) && ((v_air_sens_flags & 4) == 0)) {
    DAT_00d73e = 0;
    if ((((((v_air_flags & 0x4000) == 0) && (c_baro_adapt_trim_ect_min < v_ect)) &&
         ((v_mon_faults_c & 0x20) != 0)) &&
        (((v_mon_faults_c & 0x10) != 0 && ((v_lam_obj & 1) != 0)))) && ((v_mon_flags_1 & 0x10) == 0)
       ) {
      if (v_lam_stft_filt_copy < c_air_baro_trim_lo) {
        DAT_00d724 = c_baro_adapt_trim_step_lo;
        goto LAB_0c53aa;
      }
      if (c_air_baro_trim_hi < v_lam_stft_filt_copy) {
        DAT_00d724 = c_baro_adapt_trim_step_hi;
        goto LAB_0c53aa;
      }
    }
LAB_0c5228:
    DAT_00d724 = 0;
  }
  else {
    if (((c_baro_adapt_hi_rpm_min < v_rpm32) &&
        ((v_rpm32 < c_baro_adapt_hi_rpm_max && ((DAT_00fda6 & 4) == 0)))) &&
       ((v_air_flags & 0x4000) == 0)) {
      if ((v_drv_misc_flags & 0x100) == 0) {
        DAT_00d73e = DAT_00d73e + 1;
      }
      else {
        DAT_00d73e = lib_add_sat_u16(DAT_00d73e,2);
      }
      if (DAT_00d73e < c_baro_adapt_samples_hi) goto LAB_0c5228;
      DAT_00d724 = lib_mul_s16_u8_shr8(v_air_baro_pi_i_f,c_baro_adapt_pi_share);
    }
    else {
      DAT_00d724 = 0;
    }
    DAT_00d73e = 0;
  }
LAB_0c53aa:
  v_air_p_amb = v_air_baro_nvm;
  uVar6 = lib_add_u16_s16_sat_u16(v_air_baro_nvm,DAT_00d724);
  v_air_baro_nvm = lib_clamp_u16(uVar6,c_air_baro_min,c_air_baro_max);
  if (DAT_00d724 != 0) {
    v_air_baro_pi_i = lib_sub_sat_s16(v_air_baro_pi_i,DAT_00d724);
  }
  return;
}


/* ---- disassembly ----
0c5144  mov [-r0],r9
0c5146  mov [-r0],r8
0c5148  jb 0xfdbe.0x0,0x0c5154
0c514c  jb 0xfdbe.0x1,0x0c5154
0c5150  jb 0xfd8a.0xb,0x0c515c
0c5154  LAB_0c5154: mov 0xd724,0xff1c
0c5158  jmpa cc_UC,0x0c53f4
0c515c  LAB_0c515c: jnb 0xfd54.0xf,0x0c5164
0c5160  jmpa cc_UC,0x0c53e4
0c5164  LAB_0c5164: mov r8,0xd6fe
0c5168  cmp r8,0x6a2
0c516c  jmpa cc_C,0x0c5230
0c5170  mov 0xd73c,0xff1c
0c5174  jb 0xfd56.0x3,0x0c517c
0c5178  jnb 0xfd56.0x2,0x0c51d6
0c517c  LAB_0c517c: movb RL1,0xcada
0c5180  cmpb RL1,0x250
0c5184  jmpr cc_ULE,0x0c51ca
0c5186  cmpb RL1,0x24f
0c518a  jmpr cc_NC,0x0c51ca
0c518c  jb 0xfda6.0x2,0x0c51ca
0c5190  jb 0xfd54.0xe,0x0c51ca
0c5194  jb 0xfd3a.0x8,0x0c519e
0c5198  sub 0xd73e,0xff1e
0c519c  jmpr cc_UC,0x0c51ac
0c519e  LAB_0c519e: mov r12,0xd73e
0c51a2  mov r13,#0x2
0c51a4  calls 0x0a42e6
0c51a8  mov 0xd73e,r4
0c51ac  LAB_0c51ac: mov r8,0xd73e
0c51b0  cmp r8,0x6d0
0c51b4  jmpa cc_C,0x0c5228
0c51b8  mov r12,0xd70e
0c51bc  movbz r13,0xe3
0c51c0  calls 0x0a4970
0c51c4  mov 0xd724,r4
0c51c8  jmpr cc_UC,0x0c51ce
0c51ca  LAB_0c51ca: mov 0xd724,0xff1c
0c51ce  LAB_0c51ce: mov 0xd73e,0xff1c
0c51d2  jmpa cc_UC,0x0c53aa
0c51d6  LAB_0c51d6: mov 0xd73e,0xff1c
0c51da  jb 0xfd54.0xe,0x0c5228
0c51de  movb RL1,0xcb55
0c51e2  cmpb RL1,0x39a
0c51e6  jmpr cc_ULE,0x0c5228
0c51e8  jnb 0xfd28.0x5,0x0c5228
0c51ec  jnb 0xfd28.0x4,0x0c5228
0c51f0  mov r8,0xf460
0c51f4  jnb r8.0x0,0x0c5228
0c51f8  jb 0xfd62.0x4,0x0c5228
0c51fc  mov r9,0xe74c
0c5200  cmp r9,0x964
0c5204  jmpr cc_SGE,0x0c5212
0c5206  mov r12,0x8c6
0c520a  mov 0xd724,r12
0c520e  jmpa cc_UC,0x0c53aa
0c5212  LAB_0c5212: mov r8,0xe74c
0c5216  cmp r8,0x962
0c521a  jmpr cc_SLE,0x0c5228
0c521c  mov r9,0x8c8
0c5220  mov 0xd724,r9
0c5224  jmpa cc_UC,0x0c53aa
0c5228  LAB_0c5228: mov 0xd724,0xff1c
0c522c  jmpa cc_UC,0x0c53aa
0c5230  LAB_0c5230: mov 0xd73e,0xff1c
0c5234  jnb 0xfd54.0xe,0x0c523c
0c5238  jmpa cc_UC,0x0c53a2
0c523c  LAB_0c523c: jb 0xfd56.0x2,0x0c5248
0c5240  jb 0xfd56.0x3,0x0c5248
0c5244  jmpa cc_UC,0x0c5398
0c5248  LAB_0c5248: mov r8,0xd73c
0c524c  movb RL1,0x462
0c5250  jmpr cc_EQ,0x0c5276
0c5252  mov r12,0xd754
0c5256  mov r13,0xe092
0c525a  calls 0x0a4a5a
0c525e  mov r13,r4
0c5260  mov r12,0xe092
0c5264  calls 0x0a42f4
0c5268  mov r12,r4
0c526a  mov r13,0xd752
0c526e  calls 0x0a42f4
0c5272  mov r9,r4
0c5274  jmpr cc_UC,0x0c527a
0c5276  LAB_0c5276: mov r9,0xe092
0c527a  LAB_0c527a: add r8,#0x1
0c527c  jnb 0xfd3a.0x8,0x0c5284
0c5280  cmpi1 r8,#0x1
0c5282  jmpr cc_EQ,0x0c5288
0c5284  LAB_0c5284: cmp r8,#0x1
0c5286  jmpr cc_NE,0x0c5296
0c5288  LAB_0c5288: mov r12,0xd6e4
0c528c  mov 0xd72e,r12
0c5290  mov 0xd71a,r9
0c5294  jmpr cc_UC,0x0c52c0
0c5296  LAB_0c5296: mov r12,0xd72e
0c529a  mov r13,0xd6e4
0c529e  movbz r14,0x12d
0c52a2  shl r14,#0x8
0c52a4  calls 0x0a438a
0c52a8  mov 0xd72e,r4
0c52ac  mov r12,0xd71a
0c52b0  mov r13,r9
0c52b2  movbz r14,0x124
0c52b6  shl r14,#0x8
0c52b8  calls 0x0a438a
0c52bc  mov 0xd71a,r4
0c52c0  LAB_0c52c0: jnb 0xfdbe.0x5,0x0c52f0
0c52c4  mov r9,0xd6fe
0c52c8  cmp r9,0x6a4
0c52cc  jmpr cc_NC,0x0c52f0
0c52ce  movb RL1,0xcada
0c52d2  cmpb RL1,0x286
0c52d6  jmpr cc_ULE,0x0c52f0
0c52d8  mov r12,0xd704
0c52dc  calls 0x0a4d24
0c52e0  cmp r4,0x646
0c52e4  jmpr cc_NC,0x0c52f0
0c52e6  mov r9,0xd0bc
0c52ea  cmp r9,0x7ec
0c52ee  jmpr cc_UGT,0x0c52f2
0c52f0  LAB_0c52f0: mov r8,#0x0
0c52f2  LAB_0c52f2: mov 0xd73c,r8
0c52f6  cmp r8,0x6d2
0c52fa  jmpa cc_C,0x0c538e
0c52fe  mov 0xd73c,0xff1c
0c5302  mov r12,0xd6f4
0c5306  shl r12,#0x1
0c5308  mov r13,0xd730
0c530c  calls 0x0a4b74
0c5310  mov r12,r4
0c5312  mov r13,0xd71a
0c5316  shl r13,#0x1
0c5318  calls 0x0a4b74
0c531c  mov r14,r4
0c531e  mov r12,0xd72e
0c5322  mov r13,#0x0
0c5324  mov r9,r12
0c5326  shl r12,#0x8
0c5328  shl r13,#0x8
0c532a  shr r9,#0x8
0c532c  or r13,r9
0c532e  calls 0x0a4528
0c5332  mov r8,r4
0c5334  mov r12,0xd732
0c5338  mov r13,0xd702
0c533c  mov r14,0xd730
0c5340  calls 0x0a461a
0c5344  mov r13,r4
0c5346  mov r12,r8
0c5348  calls 0x0a42e6
0c534c  mov r8,r4
0c534e  mov 0xd726,r8
0c5352  mov r9,0xd726
0c5356  mov 0xd728,r9
0c535a  mov r12,0xd74e
0c535e  mov r13,0x500
0c5362  calls 0x0a42e6
0c5366  cmp r4,r8
0c5368  jmpr cc_NC,0x0c5374
0c536a  mov r8,0x8c4
0c536e  mov 0xd724,r8
0c5372  jmpr cc_UC,0x0c53aa
0c5374  LAB_0c5374: mov r12,0xd74e
0c5378  mov r13,0x500
0c537c  calls 0x0a4eb2
0c5380  cmp r4,r8
0c5382  jmpr cc_ULE,0x0c53aa
0c5384  mov r8,0x8c2
0c5388  mov 0xd724,r8
0c538c  jmpr cc_UC,0x0c53aa
0c538e  LAB_0c538e: mov 0xd726,0xff1c
0c5392  mov 0xd724,0xff1c
0c5396  jmpr cc_UC,0x0c53aa
0c5398  LAB_0c5398: mov 0xd726,0xff1c
0c539c  mov 0xd724,0xff1c
0c53a0  jmpr cc_UC,0x0c53a6
0c53a2  LAB_0c53a2: mov 0xd724,0xff1c
0c53a6  LAB_0c53a6: mov 0xd73c,0xff1c
0c53aa  LAB_0c53aa: mov r8,0xd74e
0c53ae  mov 0xd706,r8
0c53b2  mov r12,r8
0c53b4  mov r13,0xd724
0c53b8  calls 0x0a42f4
0c53bc  mov r12,r4
0c53be  mov r13,0x50e
0c53c2  mov r14,0x50c
0c53c6  calls 0x0a478a
0c53ca  mov 0xd74e,r4
0c53ce  mov r8,0xd724
0c53d2  jmpr cc_EQ,0x0c53f4
0c53d4  mov r12,0xd70c
0c53d8  mov r13,r8
0c53da  calls 0x0a4e2a
0c53de  mov 0xd70c,r4
0c53e2  jmpr cc_UC,0x0c53f4
0c53e4  LAB_0c53e4: mov 0xd724,0xff1c
0c53e8  mov r8,0x50a
0c53ec  mov 0xd74e,r8
0c53f0  mov 0xd706,r8
0c53f4  LAB_0c53f4: mov r8,[r0+]
0c53f6  mov r9,[r0+]
0c53f8  ret
*/
