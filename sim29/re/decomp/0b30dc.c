// ign_task_spark_eff @ 0b30dc  (334 bytes)

/* 10 ms task 0x13 (0d2882) main ignition coordinator: opt/base/VCT/temp maps, retard limits, spark
   efficiencies 0xCB0C..12, tq-to-eff, dwell (homolog S75 0dc484) */

void ign_task_spark_eff(void)

{
  byte bVar1;
  ushort uVar2;
  undefined1 uVar3;
  undefined1 uVar4;
  char cVar5;
  char cVar6;
  undefined2 uVar7;
  char extraout_RH4;
  
  ign_opt_angle();
  ign_base_angle();
  ign_trans_retard_stub();
  ign_vct_corr();
  cVar6 = DAT_00e159;
  if ((((cVar6 == '\0') || (cVar6 == '\x02')) || (cVar6 == '\x04')) ||
     ((cVar6 == '\x06' || (cVar6 == '\b')))) {
    ign_temp_corr_weight();
  }
  ign_adv_sum();
  ign_opt_sum();
  ign_knk_retard_lim();
  ign_retard_lim_calc();
  uVar2 = v_eng_state_flags;
  if (((uVar2 & 0x200) == 0) || (uVar2 = v_ign_flags_a, (uVar2 & 0x2000) == 0)) {
    uVar4 = v_ign_base_sum;
    cVar6 = v_knk_avg_ret;
    uVar3 = lib_add_u8_s8_sat_u8(uVar4,(short)cVar6);
    DAT_00e150 = uVar3;
    uVar4 = v_ign_opt_sum;
    uVar4 = lib_sub_sat_u8(uVar4,uVar3);
    DAT_00e14f = uVar4;
    uVar7 = lib_map1d_u16_x8(0x6d04,uVar4);
    v_ign_eff_base = uVar7;
    uVar4 = v_ign_max_retard;
    uVar7 = lib_map1d_u16_x8(0x6d04,uVar4);
    v_ign_eff_retard_lim = uVar7;
  }
  else {
    v_ign_eff_retard_lim = 0x8000;
    v_ign_eff_base = 0x8000;
  }
  cVar6 = DAT_00e159;
  if (cVar6 == '\0') {
    ign_retard_eff_min();
  }
  ign_tq_to_eff();
  bVar1 = v_rpm_u8;
  if (bVar1 < 0x5f) {
    ign_cyl_angle_final_lo();
  }
  uVar2 = v_eng_state_flags;
  if (((uVar2 & 0x200) == 0) || (uVar2 = v_ign_flags_a, (uVar2 & 0x2000) == 0)) {
    uVar3 = v_ign_opt_sum;
    uVar4 = v_ign_angle_mean;
    uVar4 = lib_sub_sat_u8(uVar3,uVar4);
    DAT_00e14e = uVar4;
    uVar7 = lib_map1d_u16_x8(0x6d04,uVar4);
    v_ign_eff_final = uVar7;
    cVar5 = v_knk_avg_ret;
    cVar6 = DAT_00e151;
    lib_sub_sat_s16((short)cVar5 << 8,(short)cVar6 << 8);
    cVar5 = lib_mul_s8_u8_shr8((short)extraout_RH4,c_ign_knk_filt_k);
    cVar6 = DAT_00e151;
    cVar6 = lib_add_sat_s8((short)cVar6,(short)cVar5);
    DAT_00e151 = cVar6;
    uVar4 = v_ign_base_sum;
    uVar3 = lib_add_u8_s8_sat_u8(uVar4,(short)cVar6);
    DAT_00e152 = uVar3;
    uVar4 = v_ign_opt_sum;
    uVar4 = lib_sub_sat_u8(uVar4,uVar3);
    DAT_00e148 = uVar4;
    uVar7 = lib_map1d_u16_x8(0x6d04,uVar4);
    v_ign_eff_knk_filt = uVar7;
  }
  else {
    v_ign_eff_knk_filt = 0x8000;
    v_ign_eff_final = 0x8000;
  }
  ign_dwell_calc();
  cVar6 = DAT_00e159;
  DAT_00e159 = cVar6 + '\x01';
  bVar1 = DAT_00e159;
  if (9 < bVar1) {
    DAT_00e159 = 0;
  }
  return;
}


/* ---- disassembly ----
0b30dc  calls 0x0b3526
0b30e0  calls 0x0b32be
0b30e4  calls 0x0aff98
0b30e8  calls 0x0b39fc
0b30ec  movb RL4,0xe159
0b30f0  cmpb RL4,#0x0
0b30f2  jmpr cc_EQ,0x0b3106
0b30f4  cmpb RL4,#0x2
0b30f6  jmpr cc_EQ,0x0b3106
0b30f8  cmpb RL4,#0x4
0b30fa  jmpr cc_EQ,0x0b3106
0b30fc  cmpb RL4,#0x6
0b30fe  jmpr cc_EQ,0x0b3106
0b3100  cmpb RL4,#0x8
0b3104  jmpr cc_NE,0x0b310a
0b3106  LAB_0b3106: calls 0x0b45f8
0b310a  LAB_0b310a: calls 0x0b404a
0b310e  calls 0x0b457e
0b3112  calls 0x0b3230
0b3116  calls 0x0b3404
0b311a  jnb 0xfd30.0x9,0x0b3130
0b311e  jnb 0xfd38.0xd,0x0b3130
0b3122  mov r4,#0x8000
0b3126  mov 0xcb10,r4
0b312a  mov 0xcb0e,r4
0b312e  jmpr cc_UC,0x0b316c
0b3130  LAB_0b3130: movbz r12,0xe171
0b3134  movbs r13,0xe1fe
0b3138  calls 0x098516
0b313c  movb 0xe150,RL4
0b3140  movbz r12,0xe174
0b3144  movbz r13,RL4
0b3146  calls 0x099064
0b314a  movb 0xe14f,RL4
0b314e  mov r12,#0x6d04
0b3152  movbz r13,RL4
0b3154  calls 0x09808a
0b3158  mov 0xcb0e,r4
0b315c  mov r12,#0x6d04
0b3160  movbz r13,0xe15d
0b3164  calls 0x09808a
0b3168  mov 0xcb10,r4
0b316c  LAB_0b316c: movb RL4,0xe159
0b3170  cmpb RL4,#0x0
0b3172  jmpr cc_NE,0x0b3178
0b3174  calls 0x0b39b2
0b3178  LAB_0b3178: calls 0x0b35a4
0b317c  movb RL4,0xe2c0
0b3180  cmpb RL4,#0x5e
0b3184  jmpr cc_UGT,0x0b318a
0b3186  calls 0x0b2d82
0b318a  LAB_0b318a: jnb 0xfd30.0x9,0x0b31a0
0b318e  jnb 0xfd38.0xd,0x0b31a0
0b3192  mov r4,#0x8000
0b3196  mov 0xcb12,r4
0b319a  mov 0xcb0c,r4
0b319e  jmpr cc_UC,0x0b3212
0b31a0  LAB_0b31a0: movbz r12,0xe174
0b31a4  movbz r13,0xe147
0b31a8  calls 0x099064
0b31ac  movb 0xe14e,RL4
0b31b0  mov r12,#0x6d04
0b31b4  movbz r13,RL4
0b31b6  calls 0x09808a
0b31ba  mov 0xcb0c,r4
0b31be  movbs r12,0xe1fe
0b31c2  shl r12,#0x8
0b31c4  movbs r13,0xe151
0b31c8  shl r13,#0x8
0b31ca  calls 0x09904a
0b31ce  ashr r4,#0x8
0b31d0  movbs r12,RL4
0b31d2  movbz r13,0x18d0
0b31d6  calls 0x098b2c
0b31da  movbs r13,RL4
0b31dc  movbs r12,0xe151
0b31e0  calls 0x0984c2
0b31e4  movb 0xe151,RL4
0b31e8  movbz r12,0xe171
0b31ec  movbs r13,RL4
0b31ee  calls 0x098516
0b31f2  movb 0xe152,RL4
0b31f6  movbz r12,0xe174
0b31fa  movbz r13,RL4
0b31fc  calls 0x099064
0b3200  movb 0xe148,RL4
0b3204  mov r12,#0x6d04
0b3208  movbz r13,RL4
0b320a  calls 0x09808a
0b320e  mov 0xcb12,r4
0b3212  LAB_0b3212: calls 0x0b3802
0b3216  subb 0xe159,0xff1e
0b321a  movb RL4,0xe159
0b321e  cmpb RL4,#0xa
0b3222  jmpr cc_C,0x0b3228
0b3224  movb 0xe159,0xff1c
0b3228  LAB_0b3228: rets
*/
