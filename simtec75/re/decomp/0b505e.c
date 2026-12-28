// drv_engaged_detect @ 0b505e  (778 bytes)

/* 10 ms (gear task 0x2B, after v_gear update so new FD40.13 takes effect on next pass). FD40.13
   engaged + FD40.14 decoupled. Clutch switch clears engaged only in idle state with rpm < idle
   target + 100; in overrun 31 qualifying passes (C7F2 >= 30) of rpm gradient > -19 set it with no
   clutch or gear check; drive needs 15 passes (C7F2 >= 14); gear change clears it (rpm >= 4512 or
   0xE592 <= 4480). Note 32 s.3 */

void drv_engaged_detect(void)

{
  char cVar1;
  undefined2 uVar2;
  ushort uVar3;
  ushort uVar4;
  short sVar5;
  undefined2 uVar6;
  
  if ((v_eng_flags & 1) != 0) {
    v_engage_cnt = 0;
    v_drv_flags = v_drv_flags & 0xdfff;
    return;
  }
  if (v_trans_mode != '\0') {
    if (((v_start_gear_flags & 0x40) != 0) && (c_engaged_min_kmh <= v_vehicle_speed)) {
      v_drv_flags = v_drv_flags | 0x2000;
      return;
    }
    v_drv_flags = v_drv_flags & 0xdfff;
    return;
  }
  if (c_engaged_alt_logic != '\0') {
    if ((((v_drv_flags2 & 8) == 0) && ((v_start_gear_flags & 0x20) != 0)) ||
       ((v_gear_copy_a == '\0' && (v_vehicle_speed < c_engaged_min_kmh)))) goto LAB_0b50d4;
    if ((v_start_gear_flags & 0x20) != 0) goto LAB_0b50e4;
    if (c_engaged_alt_charge_en != '\0') {
      if (v_gear_copy_a == '\0') {
LAB_0b50d4:
        v_drv_flags = v_drv_flags & 0xdfff;
        goto LAB_0b50e4;
      }
      if (v_rpm32 <= c_engaged_alt_rpm32_max) {
        uVar2 = lib_map2d_u16_x8y8(0x8d76,v_rpm32,v_ect);
        if (((v_tq_flags & 0x100) == 0) ||
           (uVar6 = c_engaged_alt_load_sub, (v_start_gear_flags & 0x40) != 0)) {
          uVar6 = 0;
        }
        uVar3 = lib_sub_sat_u16(uVar2,uVar6);
        if (v_air_charge_pred <= uVar3) goto LAB_0b50d4;
      }
    }
    if (c_engaged_alt_grad < v_rpm_grad) {
      v_drv_flags = v_drv_flags | 0x2000;
    }
LAB_0b50e4:
    v_drv_flags2 = v_drv_flags2 & 0xfff7 | ((v_start_gear_flags & 0x20) >> 5) << 3;
    return;
  }
  if (((v_start_gear_flags & 0x20) == 0) || (c_decouple_use_switch == '\0')) {
    v_clutch_press_cnt = 0;
  }
  else if (v_clutch_press_cnt < c_clutch_press_max) {
    v_clutch_press_cnt = v_clutch_press_cnt + 1;
  }
  if ((v_pedal_pos == 0) &&
     (((((v_eng_flags & 0x10) != 0 || ((v_eng_flags & 0x20) != 0)) &&
       (c_decouple_vmin < v_vehicle_speed)) && (c_decouple_coolant_min < v_ect)))) {
    if (((c_decouple_use_switch == '\0') || (c_clutch_press_max <= v_clutch_press_cnt)) ||
       ((v_flt_present_bits & 0x400) != 0)) {
      if (v_decouple_rpm_latch == 0) {
        v_decouple_rpm_latch = v_rpm;
      }
      uVar2 = lib_map1d_u16_x16(0x8d56,v_veh_accel + -0x8000);
      uVar3 = lib_add_sat_u16(v_decouple_rpm_latch,uVar2);
      if (((v_rpm <= uVar3) ||
          (cVar1 = lib_map1d_u8_x16(0x8d5e,v_veh_accel + -0x8000),
          v_rpm_grad <= (char)(cVar1 + -0x80))) || (c_decouple_pedal_rate2 <= v_pedal_rate_f))
      goto LAB_0b51e6;
    }
    else {
      sVar5 = lib_sub_sat_s16(v_tq_act_eff,v_tq_target);
      if ((((sVar5 <= c_decouple_tq_gap) || (v_clutch_press_cnt <= c_decouple_press_min)) ||
          (c_clutch_press_max <= v_clutch_press_cnt)) ||
         ((cVar1 = lib_map1d_u8_x8(0x8d96,v_rpm32), v_rpm_grad <= (char)(cVar1 + -0x80) ||
          (c_decouple_pedal_rate <= v_pedal_rate_f)))) {
LAB_0b51e6:
        v_drv_flags = v_drv_flags & 0xbfff;
        goto LAB_0b51f0;
      }
    }
    v_drv_flags = v_drv_flags | 0x4000;
  }
  else {
    v_drv_flags = v_drv_flags & 0xbfff;
    v_decouple_rpm_latch = 0;
  }
LAB_0b51f0:
  if (v_vehicle_speed < c_engaged_min_kmh) {
LAB_0b5330:
    v_drv_flags = v_drv_flags & 0xdfff;
    v_aj_osc_prev = v_aj_osc;
    v_engaged_gear_prev = v_gear_copy_a;
    v_engage_cnt = 0;
    return;
  }
  if (((v_eng_flags & 4) != 0) && (c_engaged_idle_band < v_idle_err_raw)) {
    v_engage_cnt = 0;
    v_engaged_gear_prev = v_gear_copy_a;
    v_aj_osc_prev = v_aj_osc;
    v_drv_flags = v_drv_flags & 0xdfff | ((v_start_gear_flags & 0x20) >> 5 ^ 1) << 0xd;
    return;
  }
  if ((v_drv_flags & 0x2000) != 0) {
    if (((v_engaged_gear_prev == '\0') || (v_gear_copy_a == v_engaged_gear_prev)) ||
       ((v_rpm32 < c_engaged_keep_rpm && (c_engaged_gearchg_tq < v_tq_target_ind)))) {
      if (v_pedal_pos < c_engaged_osc_pedal) {
        uVar3 = lib_abs_s16(v_aj_osc);
        uVar4 = lib_map2d_u16_x8y8(0x8d82,v_gear_copy_a,v_oil_temp);
        if (uVar4 < uVar3) goto LAB_0b5330;
      }
      if ((v_drv_flags & 0x4000) == 0) {
        v_engage_cnt = 0;
        v_engaged_gear_prev = v_gear_copy_a;
        v_aj_osc_prev = v_aj_osc;
        return;
      }
    }
    goto LAB_0b5330;
  }
  if (((v_eng_flags & 0x20) == 0) && ((v_eng_flags & 0x10) == 0)) {
    uVar3 = lib_map1d_u16_x8(0x8d8e,v_vehicle_speed);
    if (((v_pedal_pos <= c_engaged_pedal_min) || (c_engaged_ratio_max <= v_rpm_per_speed_hi)) ||
       (uVar4 = lib_abs_s16(v_aj_osc), uVar3 <= uVar4)) {
      sVar5 = lib_sub_sat_s16(v_aj_osc,v_aj_osc_prev);
      if ((c_engaged_jerk_pedal < v_pedal_pos) &&
         ((((short)uVar3 < v_aj_osc && (sVar5 < c_engaged_jerk_neg)) ||
          ((-v_aj_osc != uVar3 && v_aj_osc <= (short)-uVar3 && (c_engaged_jerk_pos < sVar5)))))) {
        v_drv_flags = v_drv_flags | 0x2000;
      }
LAB_0b5322:
      v_engage_cnt = 0;
      goto LAB_0b5326;
    }
    if (((v_drv_flags2 & 2) != 0) || ((v_drv_flags2 & 4) != 0)) {
      v_engage_cnt = 0;
    }
    if (v_engage_cnt < c_engaged_passes_drive) {
LAB_0b52e8:
      v_engage_cnt = v_engage_cnt + 1;
      goto LAB_0b5326;
    }
  }
  else {
    if (v_rpm_grad <= c_engaged_grad_overrun) goto LAB_0b5322;
    if (((v_drv_flags2 & 2) == 0) && ((v_drv_flags2 & 4) == 0)) {
      v_engage_cnt = 0;
    }
    if (v_engage_cnt < c_engaged_passes_overrun) goto LAB_0b52e8;
  }
  v_drv_flags = v_drv_flags | 0x2000;
LAB_0b5326:
  v_engaged_gear_prev = v_gear_copy_a;
  v_aj_osc_prev = v_aj_osc;
  v_drv_flags2 = v_drv_flags2 & 0xfff9 | ((v_eng_flags & 0x10) >> 4) << 1 |
                 ((v_eng_flags & 0x20) >> 5) << 2;
  return;
}


/* ---- disassembly ----
0b505e  mov [-r0],r8
0b5060  jnb 0xfdbe.0x0,0x0b5068
0b5064  jmpa cc_UC,0x0b535e
0b5068  LAB_0b5068: movb RL1,0xcbba
0b506c  jmpa cc_NE,0x0b5348
0b5070  movb RL2,0x48d
0b5074  jmpa cc_EQ,0x0b50ec
0b5078  jb 0xfd42.0x3,0x0b5080
0b507c  jb 0xfdc4.0x5,0x0b50d4
0b5080  LAB_0b5080: movb RL1,0xcbc2
0b5084  jmpr cc_NE,0x0b5090
0b5086  movb RL2,0xcbc6
0b508a  cmpb RL2,0x44a
0b508e  jmpr cc_C,0x0b50d4
0b5090  LAB_0b5090: jb 0xfdc4.0x5,0x0b50e4
0b5094  movb RL1,0x4c0
0b5098  jmpr cc_EQ,0x0b50d8
0b509a  movb RL2,0xcbc2
0b509e  jmpr cc_EQ,0x0b50d4
0b50a0  movb RL3,0xcada
0b50a4  cmpb RL3,0x245
0b50a8  jmpr cc_UGT,0x0b50d8
0b50aa  mov r12,#0x8d76
0b50ae  movbz r13,RL3
0b50b0  movbz r14,0xcb55
0b50b4  calls 0x0a3b5c
0b50b8  mov r12,r4
0b50ba  jnb 0xfd70.0x8,0x0b50c8
0b50be  jb 0xfdc4.0x6,0x0b50c8
0b50c2  mov r13,0x644
0b50c6  jmpr cc_UC,0x0b50ca
0b50c8  LAB_0b50c8: mov r13,#0x0
0b50ca  LAB_0b50ca: calls 0x0a4eb2
0b50ce  cmp r4,0xd6de
0b50d2  jmpr cc_C,0x0b50d8
0b50d4  LAB_0b50d4: bclr 0xfd40.0xd
0b50d6  jmpr cc_UC,0x0b50e4
0b50d8  LAB_0b50d8: movb RL1,0xcadb
0b50dc  cmpb RL1,0x9ee
0b50e0  jmpr cc_SLE,0x0b50e4
0b50e2  bset 0xfd40.0xd
0b50e4  LAB_0b50e4: bmov 0xfd42.0x3,0xfdc4.0x5
0b50e8  jmpa cc_UC,0x0b5364
0b50ec  LAB_0b50ec: jnb 0xfdc4.0x5,0x0b5106
0b50f0  movb RL1,0x4b1
0b50f4  jmpr cc_EQ,0x0b5106
0b50f6  movb RL2,0xc7f3
0b50fa  cmpb RL2,0x328
0b50fe  jmpr cc_NC,0x0b510a
0b5100  subb 0xc7f3,0xff1e
0b5104  jmpr cc_UC,0x0b510a
0b5106  LAB_0b5106: movb 0xc7f3,0xff1c
0b510a  LAB_0b510a: movb RL1,0xcb35
0b510e  jmpa cc_NE,0x0b51ea
0b5112  jb 0xfdbe.0x4,0x0b511a
0b5116  jnb 0xfdbe.0x5,0x0b51ea
0b511a  LAB_0b511a: movb RL1,0xcbc6
0b511e  cmpb RL1,0x457
0b5122  jmpa cc_ULE,0x0b51ea
0b5126  movb RL2,0xcb55
0b512a  cmpb RL2,0x37a
0b512e  jmpa cc_ULE,0x0b51ea
0b5132  movb RL3,0x4b1
0b5136  jmpr cc_EQ,0x0b5190
0b5138  movb RL4,0xc7f3
0b513c  cmpb RL4,0x328
0b5140  jmpr cc_NC,0x0b5190
0b5142  jb 0xfd9e.0xa,0x0b5190
0b5146  mov r12,0xcff2
0b514a  mov r13,0xe4e6
0b514e  calls 0x0a4e2a
0b5152  cmp r4,0x98c
0b5156  jmpa cc_SLE,0x0b51e6
0b515a  movb RL1,0xc7f3
0b515e  cmpb RL1,0x32e
0b5162  jmpa cc_ULE,0x0b51e6
0b5166  cmpb RL1,0x328
0b516a  jmpa cc_NC,0x0b51e6
0b516e  mov r12,#0x8d96
0b5172  movbz r13,0xcada
0b5176  calls 0x0a349a
0b517a  subb RL4,#0x80
0b517e  cmpb RL4,0xcadb
0b5182  jmpr cc_SGE,0x0b51e6
0b5184  mov r8,0xd1b4
0b5188  cmp r8,0x956
0b518c  jmpr cc_SGE,0x0b51e6
0b518e  jmpr cc_UC,0x0b51e2
0b5190  LAB_0b5190: mov r8,0xd1b6
0b5194  jmpr cc_NE,0x0b519e
0b5196  mov r12,0xe15a
0b519a  mov 0xd1b6,r12
0b519e  LAB_0b519e: mov r12,#0x8d56
0b51a2  mov r13,0xd180
0b51a6  add r13,#0x8000
0b51aa  calls 0x0a363a
0b51ae  mov r13,r4
0b51b0  mov r12,0xd1b6
0b51b4  calls 0x0a42e6
0b51b8  cmp r4,0xe15a
0b51bc  jmpr cc_NC,0x0b51e6
0b51be  mov r12,#0x8d5e
0b51c2  mov r13,0xd180
0b51c6  add r13,#0x8000
0b51ca  calls 0x0a3524
0b51ce  subb RL4,#0x80
0b51d2  cmpb RL4,0xcadb
0b51d6  jmpr cc_SGE,0x0b51e6
0b51d8  mov r8,0xd1b4
0b51dc  cmp r8,0x958
0b51e0  jmpr cc_SGE,0x0b51e6
0b51e2  LAB_0b51e2: bset 0xfd40.0xe
0b51e4  jmpr cc_UC,0x0b51f0
0b51e6  LAB_0b51e6: bclr 0xfd40.0xe
0b51e8  jmpr cc_UC,0x0b51f0
0b51ea  LAB_0b51ea: bclr 0xfd40.0xe
0b51ec  mov 0xd1b6,0xff1c
0b51f0  LAB_0b51f0: movb RL1,0xcbc6
0b51f4  cmpb RL1,0x44a
0b51f8  jmpa cc_C,0x0b5330
0b51fc  jnb 0xfdbe.0x2,0x0b5212
0b5200  mov r8,0xe16c
0b5204  cmp r8,0x936
0b5208  jmpr cc_SLE,0x0b5212
0b520a  bmovn 0xfd40.0xd,0xfdc4.0x5
0b520e  jmpa cc_UC,0x0b5332
0b5212  LAB_0b5212: jnb 0xfd40.0xd,0x0b5274
0b5216  movb RL1,0xc7f4
0b521a  jmpr cc_EQ,0x0b523e
0b521c  movb RL2,0xcbc2
0b5220  cmpb RL2,0xc7f4
0b5224  jmpr cc_EQ,0x0b523e
0b5226  movb RL3,0xcada
0b522a  cmpb RL3,0x246
0b522e  jmpa cc_NC,0x0b5330
0b5232  mov r8,0xe592
0b5236  cmp r8,0x9d2
0b523a  jmpa cc_SLE,0x0b5330
0b523e  LAB_0b523e: movb RL1,0xcb35
0b5242  cmpb RL1,0x2b2
0b5246  jmpr cc_NC,0x0b5268
0b5248  mov r12,0xe5fe
0b524c  calls 0x0a4d24
0b5250  mov r8,r4
0b5252  mov r12,#0x8d82
0b5256  movbz r13,0xcbc2
0b525a  movbz r14,0xcb19
0b525e  calls 0x0a3b5c
0b5262  cmp r8,r4
0b5264  jmpa cc_UGT,0x0b5330
0b5268  LAB_0b5268: jb 0xfd40.0xe,0x0b5270
0b526c  jmpa cc_UC,0x0b5332
0b5270  LAB_0b5270: jmpa cc_UC,0x0b5330
0b5274  LAB_0b5274: jb 0xfdbe.0x5,0x0b527c
0b5278  jnb 0xfdbe.0x4,0x0b52a0
0b527c  LAB_0b527c: movb RL1,0xcadb
0b5280  cmpb RL1,0x9ef
0b5284  jmpa cc_SLE,0x0b5322
0b5288  jb 0xfd42.0x1,0x0b5294
0b528c  jb 0xfd42.0x2,0x0b5294
0b5290  movb 0xc7f2,0xff1c
0b5294  LAB_0b5294: movb RL1,0xc7f2
0b5298  cmpb RL1,0x304
0b529c  jmpr cc_C,0x0b52e8
0b529e  jmpr cc_UC,0x0b52e4
0b52a0  LAB_0b52a0: mov r12,#0x8d8e
0b52a4  movbz r13,0xcbc6
0b52a8  calls 0x0a35ae
0b52ac  mov r8,r4
0b52ae  movb RL1,0xcb35
0b52b2  cmpb RL1,0x2b4
0b52b6  jmpr cc_ULE,0x0b52ee
0b52b8  movb RL2,0xcbc4
0b52bc  cmpb RL2,0x2c7
0b52c0  jmpr cc_NC,0x0b52ee
0b52c2  mov r12,0xe5fe
0b52c6  calls 0x0a4d24
0b52ca  cmp r4,r8
0b52cc  jmpr cc_NC,0x0b52ee
0b52ce  jb 0xfd42.0x1,0x0b52d6
0b52d2  jnb 0xfd42.0x2,0x0b52da
0b52d6  LAB_0b52d6: movb 0xc7f2,0xff1c
0b52da  LAB_0b52da: movb RL1,0xc7f2
0b52de  cmpb RL1,0x303
0b52e2  jmpr cc_C,0x0b52e8
0b52e4  LAB_0b52e4: bset 0xfd40.0xd
0b52e6  jmpr cc_UC,0x0b5326
0b52e8  LAB_0b52e8: subb 0xc7f2,0xff1e
0b52ec  jmpr cc_UC,0x0b5326
0b52ee  LAB_0b52ee: mov r12,0xe5fe
0b52f2  mov r13,0xd1bc
0b52f6  calls 0x0a4e2a
0b52fa  mov r12,r4
0b52fc  movb RL1,0xcb35
0b5300  cmpb RL1,0x2b3
0b5304  jmpr cc_ULE,0x0b5322
0b5306  cmp r8,0xe5fe
0b530a  jmpr cc_SGE,0x0b5312
0b530c  cmp r12,0x940
0b5310  jmpr cc_SLT,0x0b5320
0b5312  LAB_0b5312: neg r8
0b5314  cmp r8,0xe5fe
0b5318  jmpr cc_SLE,0x0b5322
0b531a  cmp r12,0x942
0b531e  jmpr cc_SLE,0x0b5322
0b5320  LAB_0b5320: bset 0xfd40.0xd
0b5322  LAB_0b5322: movb 0xc7f2,0xff1c
0b5326  LAB_0b5326: bmov 0xfd42.0x1,0xfdbe.0x4
0b532a  bmov 0xfd42.0x2,0xfdbe.0x5
0b532e  jmpr cc_UC,0x0b5336
0b5330  LAB_0b5330: bclr 0xfd40.0xd
0b5332  LAB_0b5332: movb 0xc7f2,0xff1c
0b5336  LAB_0b5336: mov r8,0xe5fe
0b533a  mov 0xd1bc,r8
0b533e  movb RL1,0xcbc2
0b5342  movb 0xc7f4,RL1
0b5346  jmpr cc_UC,0x0b5364
0b5348  LAB_0b5348: jnb 0xfdc4.0x6,0x0b535a
0b534c  movb RL1,0xcbc6
0b5350  cmpb RL1,0x44a
0b5354  jmpr cc_C,0x0b535a
0b5356  bset 0xfd40.0xd
0b5358  jmpr cc_UC,0x0b5364
0b535a  LAB_0b535a: bclr 0xfd40.0xd
0b535c  jmpr cc_UC,0x0b5364
0b535e  LAB_0b535e: bclr 0xfd40.0xd
0b5360  movb 0xc7f2,0xff1c
0b5364  LAB_0b5364: mov r8,[r0+]
0b5366  rets
*/
