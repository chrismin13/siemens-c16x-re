// ign_task_spark_eff @ 0dc484  (802 bytes)

/* 10 ms ignition body: maps, sums, spark efficiencies E766 (base), E768 (max retard), E764 (final),
   E76A, torque angle, final angles */

void ign_task_spark_eff(void)

{
  char cVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  short sVar5;
  undefined2 uVar6;
  undefined2 uVar7;
  
  ign_spark_map_blend();
  ign_base_angle();
  if ((v_eng_flags & 1) == 0) {
    ign_intake_flap_corr_state();
  }
  if ((((v_ign_task_ctr == '\0') || (v_ign_task_ctr == '\x02')) || (v_ign_task_ctr == '\x04')) ||
     ((v_ign_task_ctr == '\x06' || (v_ign_task_ctr == '\b')))) {
    ign_temp_corr_weight();
  }
  ign_adv_sum();
  ign_opt_sum();
  ign_basic_adv();
  if (v_ign_task_ctr == '\0') {
    ign_knock_retard_eff();
  }
  if ((v_tq_ctrl_flags & 2) != 0) {
    if (((v_eng_flags & 2) == 0) || ((DAT_00fd82 & 0x2000) == 0)) {
      DAT_00cc21 = lib_add_u8_s8_sat_u8(v_ign_adv,(short)v_knk_retard_avg_s);
      v_ign_retard_base = lib_sub_sat_u8(v_ign_opt,DAT_00cc21);
      uVar3 = lib_map1d_u16_x8(0xa826,v_ign_retard_base);
      uVar4 = lib_map1d_u16_x8(0xa826,v_ign_retard_lim);
      if (c_ign_eff_weight_segs < v_segs_since_start) {
        sVar5 = lib_map1d_u8_x8(0xa836,v_air_charge_pred._1_1_);
        uVar6 = lib_map1d_u16_x8(0xa82e,v_ign_retard_base);
        v_ign_eff_base = lib_lerp_u16(uVar3,uVar6,sVar5 << 8);
        sVar5 = lib_map1d_u8_x8(0xa836,v_air_charge_pred._1_1_);
        uVar3 = lib_map1d_u16_x8(0xa82e,v_ign_retard_lim);
        v_ign_eff_retlim = lib_lerp_u16(uVar4,uVar3,sVar5 << 8);
      }
      else {
        uVar2 = lib_map1d_u8_x8(0xa836,v_air_charge_pred._1_1_);
        uVar6 = lib_div_shl16_rnd_sat(v_segs_since_start,c_ign_eff_weight_segs);
        uVar6 = lib_mul_u16_u8_shr8(uVar6,uVar2);
        uVar7 = lib_map1d_u16_x8(0xa82e,v_ign_retard_base);
        v_ign_eff_base = lib_lerp_u16(uVar3,uVar7,uVar6);
        uVar2 = lib_map1d_u8_x8(0xa836,v_air_charge_pred._1_1_);
        uVar3 = lib_div_shl16_rnd_sat(v_segs_since_start,c_ign_eff_weight_segs);
        uVar3 = lib_mul_u16_u8_shr8(uVar3,uVar2);
        uVar6 = lib_map1d_u16_x8(0xa82e,v_ign_retard_lim);
        v_ign_eff_retlim = lib_lerp_u16(uVar4,uVar6,uVar3);
      }
    }
    else {
      v_ign_eff_retlim = 0x8000;
      v_ign_eff_base = 0x8000;
    }
  }
  ign_tq_to_eff();
  if (v_rpm32 < 0x5e) {
    ign_cyl_angle_final_lo();
  }
  if ((v_tq_ctrl_flags & 2) != 0) {
    if (((v_eng_flags & 2) == 0) || ((DAT_00fd82 & 0x2000) == 0)) {
      DAT_00cc1f = lib_sub_sat_u8(v_ign_opt,v_ign_angle_avg);
      sVar5 = lib_sub_sat_s16((short)v_knk_retard_avg_s << 8,(short)v_ign_cb7a_filt << 8);
      cVar1 = lib_mul_s8_u8_shr8(sVar5 >> 8,c_ign_knk_filt_k);
      v_ign_cb7a_filt = lib_add_sat_s8((short)v_ign_cb7a_filt,(short)cVar1);
      DAT_00cc23 = lib_add_u8_s8_sat_u8(v_ign_adv,(short)v_ign_cb7a_filt);
      DAT_00cc1c = lib_sub_sat_u8(v_ign_opt,DAT_00cc23);
      uVar3 = lib_map1d_u16_x8(0xa826,DAT_00cc1f);
      uVar4 = lib_map1d_u16_x8(0xa826,DAT_00cc1c);
      if (c_ign_eff_weight_segs < v_segs_since_start) {
        sVar5 = lib_map1d_u8_x8(0xa836,v_air_charge_pred._1_1_);
        uVar6 = lib_map1d_u16_x8(0xa82e,DAT_00cc1f);
        v_ign_eff_final = lib_lerp_u16(uVar3,uVar6,sVar5 << 8);
        sVar5 = lib_map1d_u8_x8(0xa836,v_air_charge_pred._1_1_);
        uVar3 = lib_map1d_u16_x8(0xa82e,DAT_00cc1c);
        v_ign_eff_air = lib_lerp_u16(uVar4,uVar3,sVar5 << 8);
      }
      else {
        uVar2 = lib_map1d_u8_x8(0xa836,v_air_charge_pred._1_1_);
        uVar6 = lib_div_shl16_rnd_sat(v_segs_since_start,c_ign_eff_weight_segs);
        uVar6 = lib_mul_u16_u8_shr8(uVar6,uVar2);
        uVar7 = lib_map1d_u16_x8(0xa82e,DAT_00cc1f);
        v_ign_eff_final = lib_lerp_u16(uVar3,uVar7,uVar6);
        uVar2 = lib_map1d_u8_x8(0xa836,v_air_charge_pred._1_1_);
        uVar3 = lib_div_shl16_rnd_sat(v_segs_since_start,c_ign_eff_weight_segs);
        uVar3 = lib_mul_u16_u8_shr8(uVar3,uVar2);
        uVar6 = lib_map1d_u16_x8(0xa82e,DAT_00cc1c);
        v_ign_eff_air = lib_lerp_u16(uVar4,uVar6,uVar3);
      }
    }
    else {
      v_ign_eff_air = 0x8000;
      v_ign_eff_final = 0x8000;
    }
  }
  v_ign_task_ctr = v_ign_task_ctr + 1;
  if (9 < v_ign_task_ctr) {
    v_ign_task_ctr = 0;
  }
  return;
}


/* ---- disassembly ----
0dc484  mov [-r0],r9
0dc486  mov [-r0],r8
0dc488  calls 0x0dc7f0
0dc48c  calls 0x0ba6f6
0dc490  jb 0xfdbe.0x0,0x0dc498
0dc494  calls 0x0ba17e
0dc498  LAB_0dc498: movb RL1,0xcc32
0dc49c  jmpr cc_EQ,0x0dc4b0
0dc49e  cmpb RL1,#0x2
0dc4a0  jmpr cc_EQ,0x0dc4b0
0dc4a2  cmpb RL1,#0x4
0dc4a4  jmpr cc_EQ,0x0dc4b0
0dc4a6  cmpb RL1,#0x6
0dc4a8  jmpr cc_EQ,0x0dc4b0
0dc4aa  cmpb RL1,#0x8
0dc4ae  jmpr cc_NE,0x0dc4b4
0dc4b0  LAB_0dc4b0: calls 0x0aa110
0dc4b4  LAB_0dc4b4: calls 0x0b9be0
0dc4b8  calls 0x0ba124
0dc4bc  calls 0x0aa22e
0dc4c0  movb RL1,0xcc32
0dc4c4  jmpr cc_NE,0x0dc4ca
0dc4c6  calls 0x0bae8a
0dc4ca  LAB_0dc4ca: jb 0xfd6c.0x1,0x0dc4d2
0dc4ce  jmpa cc_UC,0x0dc606
0dc4d2  LAB_0dc4d2: jnb 0xfdbe.0x1,0x0dc4de
0dc4d6  jnb 0xfd82.0xd,0x0dc4de
0dc4da  jmpa cc_UC,0x0dc5fa
0dc4de  LAB_0dc4de: movbz r12,0xc906
0dc4e2  movbs r13,0xcb7a
0dc4e6  calls 0x0a42b0
0dc4ea  movb 0xcc21,RL4
0dc4ee  movbz r12,0xc919
0dc4f2  movbz r13,RL4
0dc4f4  calls 0x0a4e94
0dc4f8  movb 0xcc20,RL4
0dc4fc  mov r12,#0xa826
0dc500  movbz r13,RL4
0dc502  calls 0x0a35ae
0dc506  mov r9,r4
0dc508  mov r12,#0xa826
0dc50c  movbz r13,0xc1b8
0dc510  calls 0x0a35ae
0dc514  mov r8,r4
0dc516  mov r12,0xe73a
0dc51a  cmp r12,0x562
0dc51e  jmpa cc_UGT,0x0dc5a2
0dc522  mov r12,#0xa836
0dc526  movbz r13,0xd6df
0dc52a  calls 0x0a349a
0dc52e  movbz r12,RL4
0dc530  mov [-r0],r12
0dc532  mov r12,0xe73a
0dc536  mov r13,0x562
0dc53a  calls 0x0a4504
0dc53e  mov r12,r4
0dc540  mov r13,[r0+]
0dc542  calls 0x0a4b1a
0dc546  mov [-r0],r4
0dc548  mov r12,#0xa82e
0dc54c  movbz r13,0xcc20
0dc550  calls 0x0a35ae
0dc554  mov r13,r4
0dc556  mov r12,r9
0dc558  mov r14,[r0+]
0dc55a  calls 0x0a438a
0dc55e  mov 0xe766,r4
0dc562  mov r12,#0xa836
0dc566  movbz r13,0xd6df
0dc56a  calls 0x0a349a
0dc56e  movbz r9,RL4
0dc570  mov r12,0xe73a
0dc574  mov r13,0x562
0dc578  calls 0x0a4504
0dc57c  mov r12,r4
0dc57e  mov r13,r9
0dc580  calls 0x0a4b1a
0dc584  mov r9,r4
0dc586  mov r12,#0xa82e
0dc58a  movbz r13,0xc1b8
0dc58e  calls 0x0a35ae
0dc592  mov r13,r4
0dc594  mov r12,r8
0dc596  mov r14,r9
0dc598  calls 0x0a438a
0dc59c  mov 0xe768,r4
0dc5a0  jmpr cc_UC,0x0dc606
0dc5a2  LAB_0dc5a2: mov r12,#0xa836
0dc5a6  movbz r13,0xd6df
0dc5aa  calls 0x0a349a
0dc5ae  movbz r12,RL4
0dc5b0  shl r12,#0x8
0dc5b2  mov [-r0],r12
0dc5b4  mov r12,#0xa82e
0dc5b8  movbz r13,0xcc20
0dc5bc  calls 0x0a35ae
0dc5c0  mov r13,r4
0dc5c2  mov r12,r9
0dc5c4  mov r14,[r0+]
0dc5c6  calls 0x0a438a
0dc5ca  mov 0xe766,r4
0dc5ce  mov r12,#0xa836
0dc5d2  movbz r13,0xd6df
0dc5d6  calls 0x0a349a
0dc5da  movbz r9,RL4
0dc5dc  shl r9,#0x8
0dc5de  mov r12,#0xa82e
0dc5e2  movbz r13,0xc1b8
0dc5e6  calls 0x0a35ae
0dc5ea  mov r13,r4
0dc5ec  mov r12,r8
0dc5ee  mov r14,r9
0dc5f0  calls 0x0a438a
0dc5f4  mov 0xe768,r4
0dc5f8  jmpr cc_UC,0x0dc606
0dc5fa  LAB_0dc5fa: mov r8,#0x8000
0dc5fe  mov 0xe768,r8
0dc602  mov 0xe766,r8
0dc606  LAB_0dc606: calls 0x0bac98
0dc60a  movb RL1,0xcada
0dc60e  cmpb RL1,#0x5e
0dc612  jmpr cc_NC,0x0dc618
0dc614  calls 0x0dc0f0
0dc618  LAB_0dc618: jb 0xfd6c.0x1,0x0dc620
0dc61c  jmpa cc_UC,0x0dc78e
0dc620  LAB_0dc620: jnb 0xfdbe.0x1,0x0dc62c
0dc624  jnb 0xfd82.0xd,0x0dc62c
0dc628  jmpa cc_UC,0x0dc782
0dc62c  LAB_0dc62c: movbz r12,0xc919
0dc630  movbz r13,0xcc1b
0dc634  calls 0x0a4e94
0dc638  movb 0xcc1f,RL4
0dc63c  movbs r12,0xcb7a
0dc640  shl r12,#0x8
0dc642  movbs r13,0xcc22
0dc646  shl r13,#0x8
0dc648  calls 0x0a4e2a
0dc64c  mov r12,r4
0dc64e  ashr r12,#0x8
0dc650  movbz r13,0x12c
0dc654  calls 0x0a4884
0dc658  movbs r13,RL4
0dc65a  movbs r12,0xcc22
0dc65e  calls 0x0a4232
0dc662  movb 0xcc22,RL4
0dc666  movbz r12,0xc906
0dc66a  movbs r13,RL4
0dc66c  calls 0x0a42b0
0dc670  movb 0xcc23,RL4
0dc674  movbz r12,0xc919
0dc678  movbz r13,RL4
0dc67a  calls 0x0a4e94
0dc67e  movb 0xcc1c,RL4
0dc682  mov r12,#0xa826
0dc686  movbz r13,0xcc1f
0dc68a  calls 0x0a35ae
0dc68e  mov r9,r4
0dc690  mov r12,#0xa826
0dc694  movbz r13,0xcc1c
0dc698  calls 0x0a35ae
0dc69c  mov r8,r4
0dc69e  mov r12,0xe73a
0dc6a2  cmp r12,0x562
0dc6a6  jmpa cc_UGT,0x0dc72a
0dc6aa  mov r12,#0xa836
0dc6ae  movbz r13,0xd6df
0dc6b2  calls 0x0a349a
0dc6b6  movbz r12,RL4
0dc6b8  mov [-r0],r12
0dc6ba  mov r12,0xe73a
0dc6be  mov r13,0x562
0dc6c2  calls 0x0a4504
0dc6c6  mov r12,r4
0dc6c8  mov r13,[r0+]
0dc6ca  calls 0x0a4b1a
0dc6ce  mov [-r0],r4
0dc6d0  mov r12,#0xa82e
0dc6d4  movbz r13,0xcc1f
0dc6d8  calls 0x0a35ae
0dc6dc  mov r13,r4
0dc6de  mov r12,r9
0dc6e0  mov r14,[r0+]
0dc6e2  calls 0x0a438a
0dc6e6  mov 0xe764,r4
0dc6ea  mov r12,#0xa836
0dc6ee  movbz r13,0xd6df
0dc6f2  calls 0x0a349a
0dc6f6  movbz r9,RL4
0dc6f8  mov r12,0xe73a
0dc6fc  mov r13,0x562
0dc700  calls 0x0a4504
0dc704  mov r12,r4
0dc706  mov r13,r9
0dc708  calls 0x0a4b1a
0dc70c  mov r9,r4
0dc70e  mov r12,#0xa82e
0dc712  movbz r13,0xcc1c
0dc716  calls 0x0a35ae
0dc71a  mov r13,r4
0dc71c  mov r12,r8
0dc71e  mov r14,r9
0dc720  calls 0x0a438a
0dc724  mov 0xe76a,r4
0dc728  jmpr cc_UC,0x0dc78e
0dc72a  LAB_0dc72a: mov r12,#0xa836
0dc72e  movbz r13,0xd6df
0dc732  calls 0x0a349a
0dc736  movbz r12,RL4
0dc738  shl r12,#0x8
0dc73a  mov [-r0],r12
0dc73c  mov r12,#0xa82e
0dc740  movbz r13,0xcc1f
0dc744  calls 0x0a35ae
0dc748  mov r13,r4
0dc74a  mov r12,r9
0dc74c  mov r14,[r0+]
0dc74e  calls 0x0a438a
0dc752  mov 0xe764,r4
0dc756  mov r12,#0xa836
0dc75a  movbz r13,0xd6df
0dc75e  calls 0x0a349a
0dc762  movbz r9,RL4
0dc764  shl r9,#0x8
0dc766  mov r12,#0xa82e
0dc76a  movbz r13,0xcc1c
0dc76e  calls 0x0a35ae
0dc772  mov r13,r4
0dc774  mov r12,r8
0dc776  mov r14,r9
0dc778  calls 0x0a438a
0dc77c  mov 0xe76a,r4
0dc780  jmpr cc_UC,0x0dc78e
0dc782  LAB_0dc782: mov r8,#0x8000
0dc786  mov 0xe76a,r8
0dc78a  mov 0xe764,r8
0dc78e  LAB_0dc78e: subb 0xcc32,0xff1e
0dc792  movb RL1,0xcc32
0dc796  cmpb RL1,#0xa
0dc79a  jmpr cc_C,0x0dc7a0
0dc79c  movb 0xcc32,0xff1c
0dc7a0  LAB_0dc7a0: mov r8,[r0+]
0dc7a2  mov r9,[r0+]
0dc7a4  rets
*/
