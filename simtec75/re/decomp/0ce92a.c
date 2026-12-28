// cat_temp_model_task @ 0ce92a  (1034 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* task 0x47 (100 ms Q3): exhaust (0xE456/E458) and catalyst (0xE45E/E45A/E45C) temperature models
   (1/16 C/bit from map ranges) plus front/rear O2 dew-point energy integrator releasing
   FD66.11/.12; PT1 gains 70540..7054a */

void cat_temp_model_task(void)

{
  int iVar1;
  byte bVar2;
  ushort uVar3;
  short sVar4;
  short sVar5;
  ushort uVar6;
  undefined2 uVar7;
  undefined2 uVar8;
  undefined4 uVar9;
  
  uVar9 = CONCAT22(DAT_00e460,v_cat_dew_energy_lo);
  if ((v_ped_start_cat_flags & 0x4000) == 0) {
    if (((v_eng_flags2 & 0x2000) != 0) && ((v_eng_flags & 1) == 0)) {
      v_ped_start_cat_flags = v_ped_start_cat_flags | 0x4000;
    }
  }
  else {
    if (((v_ped_start_cat_flags & 0x800) == 0) || ((v_ped_start_cat_flags & 0x1000) == 0)) {
      if ((v_eng_flags & 0x20) == 0) {
        uVar3 = lib_map2d_u8_x16y16(0xa07e,v_ign_eff_final,v_air_flow_ref);
        iVar1 = (uint)((uVar3 & 0xff) << 5) * (uint)v_air_flow_ref;
        uVar9 = lib_div_u32((short)iVar1,(short)((uint)iVar1 >> 0x10));
        uVar9 = lib_sub_sat_u32((short)uVar9,(short)((uint)uVar9 >> 0x10));
        uVar9 = lib_add_sat_u32(v_cat_dew_energy_lo,v_cat_dew_energy_hi,(short)uVar9,
                                (short)((uint)uVar9 >> 0x10));
        v_cat_dew_energy_hi = (ushort)((uint)uVar9 >> 0x10);
      }
      DAT_00e460 = (undefined2)((uint)uVar9 >> 0x10);
      v_cat_dew_energy_lo = (ushort)uVar9;
      bVar2 = lib_step1d_u8_x8(0xa096,v_cat_coldstart_cnt);
      if ((v_ped_start_cat_flags & 0x800) == 0) {
        uVar3 = lib_map2d_u16_x8y8(0xa08a,v_ect_start,v_iat);
        iVar1 = (uint)uVar3 * (uint)((ushort)bVar2 * (ushort)v_cat_dew_fac_front) * 8;
        uVar6 = (ushort)iVar1;
        uVar3 = (ushort)((uint)iVar1 >> 0x10);
        if (uVar3 - v_cat_dew_energy_hi == (ushort)(uVar6 < v_cat_dew_energy_lo) &&
            uVar6 == v_cat_dew_energy_lo ||
            (uVar3 < v_cat_dew_energy_hi ||
            uVar3 == v_cat_dew_energy_hi && uVar6 < v_cat_dew_energy_lo)) {
          v_ped_start_cat_flags = v_ped_start_cat_flags | 0x800;
        }
      }
      if ((v_ped_start_cat_flags & 0x1000) == 0) {
        uVar3 = lib_map2d_u16_x8y8(0xa0ea,v_ect_start,v_iat);
        iVar1 = (uint)uVar3 * (uint)((ushort)bVar2 * (ushort)v_cat_dew_fac_rear) * 8;
        uVar6 = (ushort)iVar1;
        uVar3 = (ushort)((uint)iVar1 >> 0x10);
        if (uVar3 - v_cat_dew_energy_hi == (ushort)(uVar6 < v_cat_dew_energy_lo) &&
            uVar6 == v_cat_dew_energy_lo ||
            (uVar3 < v_cat_dew_energy_hi ||
            uVar3 == v_cat_dew_energy_hi && uVar6 < v_cat_dew_energy_lo)) {
          v_ped_start_cat_flags = v_ped_start_cat_flags | 0x1000;
        }
      }
      if (((v_ped_start_cat_flags & 0x800) != 0) && ((v_ped_start_cat_flags & 0x1000) != 0)) {
        v_cat_coldstart_cnt = 0;
      }
    }
    if (((v_eng_flags & 1) == 0) && ((v_eng_flags2 & 0x2000) != 0)) {
      uVar8 = lib_sub_u16_sat_s16(0x8000,v_ign_eff_final);
      uVar3 = lib_mul_q15_sat(uVar8,v_tq_act_base);
      if (uVar3 < 0x8000) {
        v_exh_ign_loss_power = lib_mul_u16_shr8_sat(uVar3,(ushort)v_rpm32 << 2);
        if (0xfd02 < v_exh_ign_loss_power) {
          v_exh_ign_loss_power = 0xfd03;
        }
      }
      else {
        v_exh_ign_loss_power = 0;
      }
      sVar4 = lib_map2d_u16_x8y8(0xa09e,v_rpm32,v_air_charge_pred._1_1_);
      sVar5 = lib_map1d_u16_x16(0xa0aa,v_exh_ign_loss_power);
      uVar3 = sVar4 + sVar5;
      if (0x7ff0 < uVar3) {
        uVar3 = 0x7ff0;
      }
      uVar6 = lib_map1d_u8_x8(0xa0ca,v_vehicle_speed);
      uVar8 = lib_mul_u16_shr8_sat(uVar3,(uVar6 & 0xff) << 2);
      uVar7 = lib_map1d_u16_x16(0xa0b2,v_lam_w);
      uVar8 = lib_mul_u16_shrn_sat(uVar8,uVar7,0xe);
      bVar2 = lib_step1d_u8_x8(0xa0ba,v_cyl_cut_pattern);
      sVar4 = lib_mul_u16_u8_shr8(uVar8,(short)((0xc0 - (ushort)bVar2) * 0x155) >> 8);
      sVar5 = lib_map1d_u16_x16(0xa0c2,v_air_flow_ref);
      uVar3 = (ushort)v_ect + sVar5;
      if (uVar3 < 0x40) {
        uVar3 = 0x40;
      }
      sVar5 = lib_mul_u16_shr8_sat(uVar3 - 0x40,(ushort)bVar2 << 4);
      _v_exh_temp_target = lib_add_u16_s16_sat_u16(sVar4 + sVar5,v_cat_amb_temp_ofs);
      if (0x7fef < _v_exh_temp_target) {
        _v_exh_temp_target = 0x7ff0;
      }
    }
    else if (v_amb_temp < 0x41) {
      _v_exh_temp_target = 0;
    }
    else {
      _v_exh_temp_target = (v_amb_temp - 0x40) * 0xc;
    }
    if (((v_ped_start_cat_flags & 0x2000) == 0) ||
       (((((v_ped_start_cat_flags & 0x8000) != 0 && ((v_eng_flags & 1) == 0)) &&
         ((v_eng_flags2 & 0x2000) != 0)) && (v_exh_temp < c_cat_init_temp)))) {
      v_exh_temp = c_cat_init_temp;
    }
    uVar8 = c_cat_exh_k_off;
    if (((v_eng_flags & 1) == 0) && ((v_eng_flags2 & 0x2000) != 0)) {
      if (_v_exh_temp_target < v_exh_temp) {
        uVar8 = c_cat_exh_k_idle;
        if (((v_eng_flags & 0x10) == 0) && (uVar8 = c_cat_exh_k_fc, (v_eng_flags & 0x20) == 0)) {
          uVar8 = lib_step2d_u16_x16y16(0xa0de,v_lam_w,v_air_flow_ref);
        }
      }
      else {
        uVar8 = lib_step2d_u16_x16y16(0xa0d2,v_lam_w,v_air_flow_ref);
      }
    }
    v_exh_temp = lib_lerp_u16(v_exh_temp,_v_exh_temp_target,uVar8);
    if (((v_eng_flags & 1) == 0) && ((v_eng_flags2 & 0x2000) != 0)) {
      DAT_00e466 = lib_map2d_u16_x16y16(0xa0f6,v_lam_w,v_air_flow_ref);
      v_cat_temp_target = v_exh_temp + DAT_00e466;
      if (0x7fef < v_cat_temp_target) {
        v_cat_temp_target = 0x7ff0;
      }
    }
    else if (v_amb_temp < 0x41) {
      v_cat_temp_target = 0;
    }
    else {
      v_cat_temp_target = (v_amb_temp - 0x40) * 0xc;
    }
    if ((v_ped_start_cat_flags & 0x2000) == 0) {
      v_cat_temp = c_cat_init_temp;
      v_ped_start_cat_flags = v_ped_start_cat_flags | 0x2000;
    }
    else if ((((v_ped_start_cat_flags & 0x8000) != 0) && ((v_eng_flags & 1) == 0)) &&
            ((v_eng_flags2 & 0x2000) != 0)) {
      if (v_cat_temp < c_cat_init_temp) {
        v_cat_temp = c_cat_init_temp;
      }
      v_ped_start_cat_flags = v_ped_start_cat_flags & 0x7fff;
    }
    uVar8 = c_cat_k_off;
    if (((v_eng_flags & 1) == 0) && ((v_eng_flags2 & 0x2000) != 0)) {
      if (v_cat_temp_target < v_cat_temp) {
        uVar8 = c_cat_k_idle;
        if (((v_eng_flags & 0x10) == 0) && (uVar8 = c_cat_k_fc, (v_eng_flags & 0x20) == 0)) {
          uVar8 = lib_step2d_u16_x16y16(0xa10e,v_lam_w,v_air_flow_ref);
        }
      }
      else {
        uVar8 = lib_step2d_u16_x16y16(0xa102,v_lam_w,v_air_flow_ref);
      }
    }
    v_cat_temp = lib_lerp_u16(v_cat_temp,v_cat_temp_target,uVar8);
    if (v_cat_temp < 0x3de1) {
      v_cat_temp_scaled = v_cat_temp * 4 + 0x842;
    }
    else {
      v_cat_temp_scaled = -1;
    }
  }
  return;
}


/* ---- disassembly ----
0ce92a  mov [-r0],r9
0ce92c  mov [-r0],r8
0ce92e  mov [-r0],r6
0ce930  jb 0xfd66.0xe,0x0ce938
0ce934  jmpa cc_UC,0x0ced22
0ce938  LAB_0ce938: jnb 0xfd66.0xb,0x0ce944
0ce93c  jnb 0xfd66.0xc,0x0ce944
0ce940  jmpa cc_UC,0x0cea44
0ce944  LAB_0ce944: jb 0xfdbe.0x5,0x0ce9a6
0ce948  mov r12,#0xa07e
0ce94c  mov r13,0xe764
0ce950  mov r14,0xd6e4
0ce954  calls 0x0a3a34
0ce958  movbz r9,RL4
0ce95a  shl r9,#0x5
0ce95c  mov r8,r9
0ce95e  mov r6,0xd6e4
0ce962  mulu r8,r6
0ce964  mov r9,0xfe0c
0ce968  mov r8,0xfe0e
0ce96c  mov r12,r8
0ce96e  mov r13,r9
0ce970  mov r4,r8
0ce972  mov r5,r9
0ce974  mov r10,#0xa
0ce976  mov r11,#0x0
0ce978  calls 0x0dfe7e
0ce97c  mov r14,r4
0ce97e  mov r15,r5
0ce980  calls 0x0a4ec8
0ce984  mov r14,r4
0ce986  mov r15,r5
0ce988  mov r12,0xe462
0ce98c  mov r13,0xe464
0ce990  calls 0x0a4308
0ce994  mov 0xe462,r4
0ce998  mov 0xe464,r5
0ce99c  mov r4,r5
0ce99e  mov r5,0xff1c
0ce9a2  mov 0xe460,r4
0ce9a6  LAB_0ce9a6: mov r12,#0xa096
0ce9aa  movbz r13,0xcb4a
0ce9ae  calls 0x0a3fdc
0ce9b2  movb RL6,RL4
0ce9b4  jb 0xfd66.0xb,0x0ce9f6
0ce9b8  mov r12,#0xa08a
0ce9bc  movbz r13,0xcb57
0ce9c0  movbz r14,0xcb4f
0ce9c4  calls 0x0a3b5c
0ce9c8  mov r8,r4
0ce9ca  movbz r12,RL6
0ce9cc  movbz r13,0xcb4b
0ce9d0  mulu r12,r13
0ce9d2  mov r12,0xfe0e
0ce9d6  mulu r8,r12
0ce9d8  mov r9,0xfe0c
0ce9dc  mov r8,0xfe0e
0ce9e0  mov r12,r8
0ce9e2  shl r8,#0x3
0ce9e4  shl r9,#0x3
0ce9e6  shr r12,#0xd
0ce9e8  or r9,r12
0ce9ea  sub r8,0xe462
0ce9ee  subc r9,0xe464
0ce9f2  jmpr cc_UGT,0x0ce9f6
0ce9f4  bset 0xfd66.0xb
0ce9f6  LAB_0ce9f6: jb 0xfd66.0xc,0x0cea38
0ce9fa  mov r12,#0xa0ea
0ce9fe  movbz r13,0xcb57
0cea02  movbz r14,0xcb4f
0cea06  calls 0x0a3b5c
0cea0a  mov r8,r4
0cea0c  movbz r6,RL6
0cea0e  movbz r12,0xcb4c
0cea12  mulu r6,r12
0cea14  mov r6,0xfe0e
0cea18  mulu r8,r6
0cea1a  mov r9,0xfe0c
0cea1e  mov r8,0xfe0e
0cea22  mov r6,r8
0cea24  shl r8,#0x3
0cea26  shl r9,#0x3
0cea28  shr r6,#0xd
0cea2a  or r9,r6
0cea2c  sub r8,0xe462
0cea30  subc r9,0xe464
0cea34  jmpr cc_UGT,0x0cea38
0cea36  bset 0xfd66.0xc
0cea38  LAB_0cea38: jnb 0xfd66.0xb,0x0cea44
0cea3c  jnb 0xfd66.0xc,0x0cea44
0cea40  movb 0xcb4a,0xff1c
0cea44  LAB_0cea44: jb 0xfdbe.0x0,0x0cea4c
0cea48  jb 0xfdc2.0xd,0x0cea76
0cea4c  LAB_0cea4c: movb RL6,0xcb44
0cea50  cmpb RL6,#0x40
0cea54  jmpr cc_UGT,0x0cea5e
0cea56  mov 0xe456,0xff1c
0cea5a  jmpa cc_UC,0x0ceb8e
0cea5e  LAB_0cea5e: movbz r8,0xcb44
0cea62  sub r8,#0x40
0cea66  mov r9,r8
0cea68  shl r9,#0x2
0cea6a  sub r9,r8
0cea6c  shl r9,#0x2
0cea6e  mov 0xe456,r9
0cea72  jmpa cc_UC,0x0ceb8e
0cea76  LAB_0cea76: mov r12,#0x8000
0cea7a  mov r13,0xe764
0cea7e  calls 0x0a4e66
0cea82  mov r12,r4
0cea84  mov r13,0xe55c
0cea88  calls 0x0a48fa
0cea8c  mov r9,r4
0cea8e  cmp r9,#0x8000
0cea92  jmpr cc_NC,0x0ceab8
0cea94  mov r12,r9
0cea96  movbz r13,0xcada
0cea9a  shl r13,#0x2
0cea9c  calls 0x0a4b02
0ceaa0  mov r9,r4
0ceaa2  cmp r9,#0xfd03
0ceaa6  jmpr cc_NC,0x0ceaae
0ceaa8  mov 0xe468,r9
0ceaac  jmpr cc_UC,0x0ceabc
0ceaae  LAB_0ceaae: mov r8,#0xfd03
0ceab2  mov 0xe468,r8
0ceab6  jmpr cc_UC,0x0ceabc
0ceab8  LAB_0ceab8: mov 0xe468,0xff1c
0ceabc  LAB_0ceabc: mov r12,#0xa09e
0ceac0  movbz r13,0xcada
0ceac4  movbz r14,0xd6df
0ceac8  calls 0x0a3b5c
0ceacc  mov r9,r4
0ceace  mov r12,#0xa0aa
0cead2  mov r13,0xe468
0cead6  calls 0x0a363a
0ceada  add r9,r4
0ceadc  cmp r9,#0x7ff0
0ceae0  jmpr cc_ULE,0x0ceae6
0ceae2  mov r9,#0x7ff0
0ceae6  LAB_0ceae6: mov r12,#0xa0ca
0ceaea  movbz r13,0xcbc6
0ceaee  calls 0x0a349a
0ceaf2  movbz r13,RL4
0ceaf4  shl r13,#0x2
0ceaf6  mov r12,r9
0ceaf8  calls 0x0a4b02
0ceafc  mov r9,r4
0ceafe  mov r12,#0xa0b2
0ceb02  mov r13,0xe74e
0ceb06  calls 0x0a363a
0ceb0a  mov r13,r4
0ceb0c  mov r12,r9
0ceb0e  mov r14,#0xe
0ceb10  calls 0x0a4b52
0ceb14  mov r9,r4
0ceb16  mov r12,#0xa0ba
0ceb1a  movbz r13,0xc92f
0ceb1e  calls 0x0a3fdc
0ceb22  movb RL6,RL4
0ceb24  mov r12,r9
0ceb26  movbz r8,RL6
0ceb28  mov r13,#0xc0
0ceb2c  sub r13,r8
0ceb2e  mov r8,#0x155
0ceb32  mul r13,r8
0ceb34  mov r13,0xfe0e
0ceb38  ashr r13,#0x8
0ceb3a  calls 0x0a4b1a
0ceb3e  mov r9,r4
0ceb40  mov r12,#0xa0c2
0ceb44  mov r13,0xd6e4
0ceb48  calls 0x0a363a
0ceb4c  movbz r8,0xcb55
0ceb50  add r8,r4
0ceb52  cmp r8,#0x40
0ceb56  jmpr cc_NC,0x0ceb5c
0ceb58  mov r8,#0x40
0ceb5c  LAB_0ceb5c: mov r12,r8
0ceb5e  sub r12,#0x40
0ceb62  movbz r13,RL6
0ceb64  shl r13,#0x4
0ceb66  calls 0x0a4b02
0ceb6a  mov r8,r4
0ceb6c  mov r12,r9
0ceb6e  add r12,r8
0ceb70  mov r13,0xe46a
0ceb74  calls 0x0a42f4
0ceb78  mov r9,r4
0ceb7a  cmp r9,#0x7ff0
0ceb7e  jmpr cc_NC,0x0ceb86
0ceb80  mov 0xe456,r9
0ceb84  jmpr cc_UC,0x0ceb8e
0ceb86  LAB_0ceb86: mov r8,#0x7ff0
0ceb8a  mov 0xe456,r8
0ceb8e  LAB_0ceb8e: jnb 0xfd66.0xd,0x0ceba8
0ceb92  jnb 0xfd66.0xf,0x0cebb0
0ceb96  jb 0xfdbe.0x0,0x0cebb0
0ceb9a  jnb 0xfdc2.0xd,0x0cebb0
0ceb9e  mov r8,0xe458
0ceba2  cmp r8,0x7a4
0ceba6  jmpr cc_NC,0x0cebb0
0ceba8  LAB_0ceba8: mov r8,0x7a4
0cebac  mov 0xe458,r8
0cebb0  LAB_0cebb0: jb 0xfdbe.0x0,0x0cebb8
0cebb4  jb 0xfdc2.0xd,0x0cebbe
0cebb8  LAB_0cebb8: mov r8,0x540
0cebbc  jmpr cc_UC,0x0cec02
0cebbe  LAB_0cebbe: mov r8,0xe456
0cebc2  cmp r8,0xe458
0cebc6  jmpr cc_C,0x0cebdc
0cebc8  mov r12,#0xa0d2
0cebcc  mov r13,0xe74e
0cebd0  mov r14,0xd6e4
0cebd4  calls 0x0a41cc
0cebd8  mov r8,r4
0cebda  jmpr cc_UC,0x0cec02
0cebdc  LAB_0cebdc: jnb 0xfdbe.0x4,0x0cebe6
0cebe0  mov r8,0x542
0cebe4  jmpr cc_UC,0x0cec02
0cebe6  LAB_0cebe6: jnb 0xfdbe.0x5,0x0cebf0
0cebea  mov r8,0x544
0cebee  jmpr cc_UC,0x0cec02
0cebf0  LAB_0cebf0: mov r12,#0xa0de
0cebf4  mov r13,0xe74e
0cebf8  mov r14,0xd6e4
0cebfc  calls 0x0a41cc
0cec00  mov r8,r4
0cec02  LAB_0cec02: mov r12,0xe458
0cec06  mov r13,0xe456
0cec0a  mov r14,r8
0cec0c  calls 0x0a438a
0cec10  mov 0xe458,r4
0cec14  jb 0xfdbe.0x0,0x0cec1c
0cec18  jb 0xfdc2.0xd,0x0cec42
0cec1c  LAB_0cec1c: movb RL6,0xcb44
0cec20  cmpb RL6,#0x40
0cec24  jmpr cc_UGT,0x0cec2c
0cec26  mov 0xe45e,0xff1c
0cec2a  jmpr cc_UC,0x0cec72
0cec2c  LAB_0cec2c: movbz r8,0xcb44
0cec30  sub r8,#0x40
0cec34  mov r9,r8
0cec36  shl r9,#0x2
0cec38  sub r9,r8
0cec3a  shl r9,#0x2
0cec3c  mov 0xe45e,r9
0cec40  jmpr cc_UC,0x0cec72
0cec42  LAB_0cec42: mov r12,#0xa0f6
0cec46  mov r13,0xe74e
0cec4a  mov r14,0xd6e4
0cec4e  calls 0x0a3ec4
0cec52  mov 0xe466,r4
0cec56  mov r9,0xe458
0cec5a  add r9,0xe466
0cec5e  cmp r9,#0x7ff0
0cec62  jmpr cc_NC,0x0cec6a
0cec64  mov 0xe45e,r9
0cec68  jmpr cc_UC,0x0cec72
0cec6a  LAB_0cec6a: mov r8,#0x7ff0
0cec6e  mov 0xe45e,r8
0cec72  LAB_0cec72: jb 0xfd66.0xd,0x0cec82
0cec76  mov r8,0x7a4
0cec7a  mov 0xe45a,r8
0cec7e  bset 0xfd66.0xd
0cec80  jmpr cc_UC,0x0ceca2
0cec82  LAB_0cec82: jnb 0xfd66.0xf,0x0ceca2
0cec86  jb 0xfdbe.0x0,0x0ceca2
0cec8a  jnb 0xfdc2.0xd,0x0ceca2
0cec8e  mov r8,0xe45a
0cec92  cmp r8,0x7a4
0cec96  jmpr cc_NC,0x0ceca0
0cec98  mov r9,0x7a4
0cec9c  mov 0xe45a,r9
0ceca0  LAB_0ceca0: bclr 0xfd66.0xf
0ceca2  LAB_0ceca2: jb 0xfdbe.0x0,0x0cecaa
0ceca6  jb 0xfdc2.0xd,0x0cecb0
0cecaa  LAB_0cecaa: mov r8,0x546
0cecae  jmpr cc_UC,0x0cecf4
0cecb0  LAB_0cecb0: mov r8,0xe45e
0cecb4  cmp r8,0xe45a
0cecb8  jmpr cc_C,0x0cecce
0cecba  mov r12,#0xa102
0cecbe  mov r13,0xe74e
0cecc2  mov r14,0xd6e4
0cecc6  calls 0x0a41cc
0cecca  mov r8,r4
0ceccc  jmpr cc_UC,0x0cecf4
0cecce  LAB_0cecce: jnb 0xfdbe.0x4,0x0cecd8
0cecd2  mov r8,0x548
0cecd6  jmpr cc_UC,0x0cecf4
0cecd8  LAB_0cecd8: jnb 0xfdbe.0x5,0x0cece2
0cecdc  mov r8,0x54a
0cece0  jmpr cc_UC,0x0cecf4
0cece2  LAB_0cece2: mov r12,#0xa10e
0cece6  mov r13,0xe74e
0cecea  mov r14,0xd6e4
0cecee  calls 0x0a41cc
0cecf2  mov r8,r4
0cecf4  LAB_0cecf4: mov r12,0xe45a
0cecf8  mov r13,0xe45e
0cecfc  mov r14,r8
0cecfe  calls 0x0a438a
0ced02  mov 0xe45a,r4
0ced06  cmp r4,#0x3de0
0ced0a  jmpr cc_ULE,0x0ced12
0ced0c  mov 0xe45c,0xff1e
0ced10  jmpr cc_UC,0x0ced2c
0ced12  LAB_0ced12: mov r8,0xe45a
0ced16  shl r8,#0x2
0ced18  add r8,#0x842
0ced1c  mov 0xe45c,r8
0ced20  jmpr cc_UC,0x0ced2c
0ced22  LAB_0ced22: jnb 0xfdc2.0xd,0x0ced2c
0ced26  jb 0xfdbe.0x0,0x0ced2c
0ced2a  bset 0xfd66.0xe
0ced2c  LAB_0ced2c: mov r6,[r0+]
0ced2e  mov r8,[r0+]
0ced30  mov r9,[r0+]
0ced32  rets
*/
