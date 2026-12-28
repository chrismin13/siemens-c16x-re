// drv_brake_booster_model @ 0af5b2  (1504 bytes)

/* Estimates the pressure in the brake booster 0xD10E every 10 ms (task 0x33). It follows the
   manifold pressure down (cal 0x70127), and every use of the brake raises it towards outside
   pressure by an amount taken from the strongest braking 0xD11A. For that it also estimates the
   road slope 0xD114 from wheel power, drag and car weight. Stands still with a brake switch fault
   (0xFD2C.8), a speed fault (0xFDA0.3) or 0xFDA8.6 (0af5b4). The clutch and pedal logic does not
   use it */

void drv_brake_booster_model(void)

{
  undefined2 uVar1;
  ushort uVar2;
  undefined2 uVar3;
  short sVar4;
  undefined4 uVar5;
  uint uVar6;
  
  if ((((DAT_00fd2c & 0x100) != 0) || ((DAT_00fda0 & 8) != 0)) || ((v_flt_active_50 & 0x40) != 0))
  goto LAB_0afb7e;
  uVar1 = lib_mul_s16_u16_sat(v_veh_accel,10);
  if (v_air_p_man < v_booster_p) {
    v_booster_p = lib_lerp_u16(v_booster_p,v_air_p_man,(ushort)c_booster_fill_k << 8);
  }
  if ((short)v_tq_act_eff < 1) {
    DAT_00d116 = 0;
  }
  else {
    uVar5 = lib_shr_u32((short)((uint)v_tq_act_eff * (uint)v_rpm),
                        (short)((uint)v_tq_act_eff * (uint)v_rpm >> 0x10),4);
    uVar5 = lib_mul_u32_u16_sat((short)uVar5,(short)((uint)uVar5 >> 0x10),c_road_power_k);
    DAT_00d116 = lib_div_u32_u16_rnd_sat((short)uVar5,(short)((uint)uVar5 >> 0x10),0x4a50);
  }
  uVar2 = lib_map1d_u8_x8(0x8bd6,v_vehicle_speed);
  DAT_00d118 = lib_muldiv_u16_rnd_sat((uVar2 & 0xff) * (ushort)v_vehicle_speed,0x8000,0xb34d);
  if (c_booster_speed_min < v_vehicle_speed) {
    uVar3 = lib_sub_u16_sat_s16(DAT_00d116,DAT_00d118);
    DAT_00d112 = lib_muldiv_u16_s16_u16_rnd_sat
                           (0x286,uVar3,(ushort)c_road_accel_k * (ushort)v_vehicle_speed);
  }
  else {
    DAT_00d112 = 0;
  }
  if ((((v_drv_flags & 0x100) == 0) && ((v_drv_flags & 0x200) == 0)) &&
     ((v_drv_flags & 0x2000) != 0)) {
    uVar3 = lib_sub_sat_s16(DAT_00d112,uVar1);
    v_road_resid = lib_lerp_s16(v_road_resid,uVar3,c_road_resid_k);
  }
  if (v_brake_event_state == '\0') {
    if ((((v_drv_flags & 0x100) != 0) && ((DAT_00fd2c & 0x4000) == 0)) ||
       (((v_drv_flags & 0x200) != 0 && ((DAT_00fd2c & 0x8000) == 0)))) {
      DAT_00c757 = v_vehicle_speed;
      v_brake_decel_peak = lib_abs_s16(uVar1);
      if (((v_drv_flags & 0x200) == 0) || ((DAT_00fd2c & 0x8000) != 0)) {
        v_brake_event_state = '\x01';
      }
      else {
LAB_0af8f4:
        v_brake_event_state = '\x02';
        DAT_00d11c = v_tq_act_eff;
        if ((v_vehicle_speed < c_booster_speed_min) || (c_booster_tq_thr < (short)v_tq_act_eff)) {
          DAT_00c758 = c_booster_use_lo;
        }
        else {
          DAT_00c758 = c_booster_use_hi;
        }
        v_booster_p = lib_lerp_u16(v_booster_p,v_air_p_amb,
                                   (ushort)DAT_00c758 * (ushort)c_booster_air_k);
      }
    }
  }
  else if (v_brake_event_state == '\x01') {
    uVar1 = lib_abs_s16(uVar1);
    v_brake_decel_peak = lib_max_u16(uVar1,v_brake_decel_peak);
    if (DAT_00c757 < v_vehicle_speed) {
      DAT_00c757 = v_vehicle_speed;
    }
    if (((v_drv_flags & 0x100) == 0) && ((DAT_00fd2c & 0x4000) != 0)) {
      v_brake_event_state = '\0';
      if (DAT_00c757 < c_booster_speed_min) {
        uVar1 = lib_mul_sat_u16(c_booster_air_k,c_booster_use_min_a);
        v_booster_p = lib_lerp_u16(v_booster_p,v_air_p_amb,uVar1);
      }
      else {
        lib_div_s32(1);
        uVar5 = lib_div_s32();
        uVar1 = lib_s32_to_s16_sat((short)uVar5,(short)((uint)uVar5 >> 0x10));
        uVar3 = lib_add_u16_s16_sat_u16(0x8000,v_road_resid,v_brake_decel_peak,0);
        uVar5 = lib_add_sat_u32(c_booster_decel_ref,0,uVar3,0);
        lib_sub_sat_u32((short)uVar5,(short)((uint)uVar5 >> 0x10),0x8000,0);
        uVar6 = lib_div_u32();
        uVar3 = lib_u32_to_u16_sat((short)(uVar6 >> 8),(short)((uVar6 >> 8) >> 0x10));
        uVar2 = lib_sub_u16_s16_sat_u16(uVar3,uVar1);
        if (c_booster_use_min_a < uVar2) {
          lib_div_s32(1);
          uVar5 = lib_div_s32();
          uVar1 = lib_s32_to_s16_sat((short)uVar5,(short)((uint)uVar5 >> 0x10));
          uVar3 = lib_add_u16_s16_sat_u16(0x8000,v_road_resid,v_brake_decel_peak,0);
          uVar5 = lib_add_sat_u32(c_booster_decel_ref,0,uVar3,0);
          lib_sub_sat_u32((short)uVar5,(short)((uint)uVar5 >> 0x10),0x8000,0);
          uVar6 = lib_div_u32();
          uVar3 = lib_u32_to_u16_sat((short)(uVar6 >> 8),(short)((uVar6 >> 8) >> 0x10));
          uVar2 = lib_sub_u16_s16_sat_u16(uVar3,uVar1);
        }
        else {
          uVar2 = (ushort)c_booster_use_min_a;
        }
        if (0xff < uVar2) {
          uVar2 = 0xff;
        }
        v_booster_p = lib_lerp_u16(v_booster_p,v_air_p_amb,uVar2 * c_booster_air_k);
      }
    }
    if (((v_drv_flags & 0x200) != 0) && ((DAT_00fd2c & 0x8000) == 0)) goto LAB_0af8f4;
  }
  else if (v_brake_event_state == '\x02') {
    uVar1 = lib_abs_s16(uVar1);
    v_brake_decel_peak = lib_max_u16(uVar1,v_brake_decel_peak);
    if (DAT_00c757 < v_vehicle_speed) {
      DAT_00c757 = v_vehicle_speed;
    }
    if ((((v_drv_flags & 0x100) == 0) && ((DAT_00fd2c & 0x4000) != 0)) ||
       (((v_drv_flags & 0x200) == 0 && ((DAT_00fd2c & 0x8000) != 0)))) {
      v_brake_event_state = '\0';
      if ((DAT_00c757 < c_booster_speed_min) || (c_booster_tq_thr < (short)DAT_00d11c)) {
        v_booster_p = lib_lerp_u16(v_booster_p,v_air_p_amb,
                                   (0xff - (ushort)DAT_00c758) * (ushort)c_booster_air_k);
      }
      else {
        lib_div_s32(1);
        uVar5 = lib_div_s32();
        uVar1 = lib_s32_to_s16_sat((short)uVar5,(short)((uint)uVar5 >> 0x10));
        uVar3 = lib_add_u16_s16_sat_u16(0x8000,v_road_resid,v_brake_decel_peak,0);
        uVar5 = lib_add_sat_u32(c_booster_decel_ref,0,uVar3,0);
        lib_sub_sat_u32((short)uVar5,(short)((uint)uVar5 >> 0x10),0x8000,0);
        uVar6 = lib_div_u32();
        uVar3 = lib_u32_to_u16_sat((short)(uVar6 >> 8),(short)((uVar6 >> 8) >> 0x10));
        uVar2 = lib_sub_u16_s16_sat_u16(uVar3,uVar1);
        if (c_booster_use_min_b < uVar2) {
          lib_div_s32(1);
          uVar5 = lib_div_s32();
          uVar1 = lib_s32_to_s16_sat((short)uVar5,(short)((uint)uVar5 >> 0x10));
          uVar3 = lib_add_u16_s16_sat_u16(0x8000,v_road_resid,v_brake_decel_peak,0);
          uVar5 = lib_add_sat_u32(c_booster_decel_ref,0,uVar3,0);
          lib_sub_sat_u32((short)uVar5,(short)((uint)uVar5 >> 0x10),0x8000,0);
          uVar6 = lib_div_u32();
          uVar3 = lib_u32_to_u16_sat((short)(uVar6 >> 8),(short)((uVar6 >> 8) >> 0x10));
          uVar2 = lib_sub_u16_s16_sat_u16(uVar3,uVar1);
        }
        else {
          uVar2 = (ushort)c_booster_use_min_b;
        }
        if (0xff < uVar2) {
          uVar2 = 0xff;
        }
        sVar4 = lib_sub_sat_u16(uVar2,DAT_00c758);
        v_booster_p = lib_lerp_u16(v_booster_p,v_air_p_amb,sVar4 * (ushort)c_booster_air_k);
      }
    }
  }
  if (((v_drv_flags & 0x200) != 0) && (sVar4 = lib_sub_sat_s16(v_veh_accel,DAT_00d11e), 0 < sVar4))
  {
    uVar1 = lib_sub_sat_s16(v_veh_accel,DAT_00d11e);
    uVar1 = lib_muldiv_u16_s16_u16_rnd_sat((ushort)c_booster_accel_k << 8,uVar1,0x2637);
    v_booster_p = lib_add_u16_s16_sat_u16(v_booster_p,uVar1);
  }
LAB_0afb7e:
  DAT_00fd2c = DAT_00fd2c & 0x3fff | ((v_drv_flags & 0x100) >> 8) << 0xe |
               ((v_drv_flags & 0x200) >> 9) << 0xf;
  DAT_00d11e = v_veh_accel;
  return;
}


/* ---- disassembly ----
0af5b2  mov [-r0],r8
0af5b4  jnb 0xfd2c.0x8,0x0af5bc
0af5b8  jmpa cc_UC,0x0afb7e
0af5bc  LAB_0af5bc: jnb 0xfda0.0x3,0x0af5c4
0af5c0  jmpa cc_UC,0x0afb7e
0af5c4  LAB_0af5c4: jnb 0xfda8.0x6,0x0af5cc
0af5c8  jmpa cc_UC,0x0afb7e
0af5cc  LAB_0af5cc: mov r12,0xd180
0af5d0  mov r13,#0xa
0af5d2  calls 0x0a49da
0af5d6  mov r8,r4
0af5d8  mov r12,0xd702
0af5dc  cmp r12,0xd10e
0af5e0  jmpr cc_NC,0x0af5f8
0af5e2  mov r12,0xd10e
0af5e6  mov r13,0xd702
0af5ea  movbz r14,0x127
0af5ee  shl r14,#0x8
0af5f0  calls 0x0a438a
0af5f4  mov 0xd10e,r4
0af5f8  LAB_0af5f8: mov r12,0xcff2
0af5fc  cmp r12,#0x0
0af5fe  jmpr cc_SLE,0x0af632
0af600  mov r14,0xe15a
0af604  mulu r12,r14
0af606  mov r13,0xfe0c
0af60a  mov r12,0xfe0e
0af60e  mov r14,#0x4
0af610  calls 0x0a4cf8
0af614  mov r12,r4
0af616  mov r13,r5
0af618  movbz r14,0x165
0af61c  calls 0x0a4b96
0af620  mov r12,r4
0af622  mov r13,r5
0af624  mov r14,#0x4a50
0af628  calls 0x0a4528
0af62c  mov 0xd116,r4
0af630  jmpr cc_UC,0x0af636
0af632  LAB_0af632: mov 0xd116,0xff1c
0af636  LAB_0af636: mov r12,#0x8bd6
0af63a  movbz r13,0xcbc6
0af63e  calls 0x0a349a
0af642  movbz r12,RL4
0af644  movbz r13,0xcbc6
0af648  mulu r12,r13
0af64a  mov r12,0xfe0e
0af64e  mov r13,#0x8000
0af652  mov r14,#0xb34d
0af656  calls 0x0a461a
0af65a  mov 0xd118,r4
0af65e  movb RL1,0xcbc6
0af662  cmpb RL1,0x45c
0af666  jmpr cc_ULE,0x0af690
0af668  mov r12,0xd116
0af66c  mov r13,r4
0af66e  calls 0x0a4e66
0af672  mov r13,r4
0af674  mov r12,#0x286
0af678  movbz r14,0x206
0af67c  movbz r15,0xcbc6
0af680  mulu r14,r15
0af682  mov r14,0xfe0e
0af686  calls 0x0a45be
0af68a  mov 0xd112,r4
0af68e  jmpr cc_UC,0x0af694
0af690  LAB_0af690: mov 0xd112,0xff1c
0af694  LAB_0af694: jb 0xfd40.0x8,0x0af6bc
0af698  jb 0xfd40.0x9,0x0af6bc
0af69c  jnb 0xfd40.0xd,0x0af6bc
0af6a0  mov r12,0xd112
0af6a4  mov r13,r8
0af6a6  calls 0x0a4e2a
0af6aa  mov r13,r4
0af6ac  mov r12,0xd114
0af6b0  mov r14,0x534
0af6b4  calls 0x0a4352
0af6b8  mov 0xd114,r4
0af6bc  LAB_0af6bc: movb RL1,0xc756
0af6c0  jmpr cc_EQ,0x0af6d0
0af6c2  cmpb RL1,#0x1
0af6c4  jmpr cc_EQ,0x0af710
0af6c6  cmpb RL1,#0x2
0af6c8  jmpa cc_EQ,0x0af920
0af6cc  jmpa cc_UC,0x0afb40
0af6d0  LAB_0af6d0: jnb 0xfd40.0x8,0x0af6d8
0af6d4  jnb 0xfd2c.0xe,0x0af6e8
0af6d8  LAB_0af6d8: jb 0xfd40.0x9,0x0af6e0
0af6dc  jmpa cc_UC,0x0afb40
0af6e0  LAB_0af6e0: jnb 0xfd2c.0xf,0x0af6e8
0af6e4  jmpa cc_UC,0x0afb40
0af6e8  LAB_0af6e8: movb RL1,0xcbc6
0af6ec  movb 0xc757,RL1
0af6f0  mov r12,r8
0af6f2  calls 0x0a4d24
0af6f6  mov 0xd11a,r4
0af6fa  jnb 0xfd40.0x9,0x0af706
0af6fe  jb 0xfd2c.0xf,0x0af706
0af702  jmpa cc_UC,0x0af8f4
0af706  LAB_0af706: movb RL1,#0x1
0af708  movb 0xc756,RL1
0af70c  jmpa cc_UC,0x0afb40
0af710  LAB_0af710: mov r12,r8
0af712  calls 0x0a4d24
0af716  mov r12,r4
0af718  mov r13,0xd11a
0af71c  calls 0x0a483c
0af720  mov 0xd11a,r4
0af724  movb RL1,0xcbc6
0af728  cmpb RL1,0xc757
0af72c  jmpr cc_ULE,0x0af732
0af72e  movb 0xc757,RL1
0af732  LAB_0af732: jnb 0xfd40.0x8,0x0af73a
0af736  jmpa cc_UC,0x0af8e4
0af73a  LAB_0af73a: jb 0xfd2c.0xe,0x0af742
0af73e  jmpa cc_UC,0x0af8e4
0af742  LAB_0af742: movb 0xc756,0xff1c
0af746  movb RL1,0xc757
0af74a  cmpb RL1,0x45c
0af74e  jmpr cc_NC,0x0af772
0af750  movbz r12,0x16e
0af754  movbz r13,0x171
0af758  calls 0x0a4bfa
0af75c  mov r14,r4
0af75e  mov r12,0xd10e
0af762  mov r13,0xd706
0af766  calls 0x0a438a
0af76a  mov 0xd10e,r4
0af76e  jmpa cc_UC,0x0af8e4
0af772  LAB_0af772: mov r4,0xd114
0af776  mov r5,r4
0af778  ashr r5,#0xf
0af77a  mov r8,#0x0
0af77c  mov r12,#0x1
0af77e  or r5,r5
0af780  jmpr cc_EQ,0x0af788
0af782  mulu r5,r8
0af784  mov r5,0xfe0e
0af788  LAB_0af788: mulu r12,r4
0af78a  add r5,0xfe0e
0af78e  mulu r4,r8
0af790  add r5,0xfe0c
0af794  mov r4,0xfe0e
0af798  mov r10,0x564
0af79c  mov r11,#0x0
0af79e  calls 0x0dfe54
0af7a2  mov r10,#0x100
0af7a6  mov r11,#0x0
0af7a8  calls 0x0dfe54
0af7ac  mov r12,r4
0af7ae  mov r13,r5
0af7b0  calls 0x0a4c66
0af7b4  mov r8,r4
0af7b6  mov r5,0xd11a
0af7ba  mov r4,0xff1c
0af7be  mov [-r0],r4
0af7c0  mov [-r0],r5
0af7c2  mov r12,#0x8000
0af7c6  mov r13,0xd114
0af7ca  calls 0x0a42f4
0af7ce  mov r14,r4
0af7d0  mov r15,#0x0
0af7d2  mov r12,0x564
0af7d6  mov r13,#0x0
0af7d8  calls 0x0a4308
0af7dc  mov r12,r4
0af7de  mov r13,r5
0af7e0  mov r14,#0x8000
0af7e4  mov r15,#0x0
0af7e6  calls 0x0a4ec8
0af7ea  mov r10,r4
0af7ec  mov r11,r5
0af7ee  mov r5,[r0+]
0af7f0  mov r4,[r0+]
0af7f2  calls 0x0dfe7e
0af7f6  mov r12,r4
0af7f8  mov r13,r5
0af7fa  mov r14,r13
0af7fc  shr r12,#0x8
0af7fe  shr r13,#0x8
0af800  shl r14,#0x8
0af802  or r12,r14
0af804  calls 0x0a4cae
0af808  mov r12,r4
0af80a  mov r13,r8
0af80c  calls 0x0a4eda
0af810  movbz r12,0x171
0af814  cmp r4,r12
0af816  jmpa cc_ULE,0x0af8ba
0af81a  mov r4,0xd114
0af81e  mov r5,r4
0af820  ashr r5,#0xf
0af822  mov r8,#0x0
0af824  mov r12,#0x1
0af826  or r5,r5
0af828  jmpr cc_EQ,0x0af830
0af82a  mulu r5,r8
0af82c  mov r5,0xfe0e
0af830  LAB_0af830: mulu r12,r4
0af832  add r5,0xfe0e
0af836  mulu r4,r8
0af838  add r5,0xfe0c
0af83c  mov r4,0xfe0e
0af840  mov r10,0x564
0af844  mov r11,#0x0
0af846  calls 0x0dfe54
0af84a  mov r10,#0x100
0af84e  mov r11,#0x0
0af850  calls 0x0dfe54
0af854  mov r12,r4
0af856  mov r13,r5
0af858  calls 0x0a4c66
0af85c  mov r8,r4
0af85e  mov r5,0xd11a
0af862  mov r4,0xff1c
0af866  mov [-r0],r4
0af868  mov [-r0],r5
0af86a  mov r12,#0x8000
0af86e  mov r13,0xd114
0af872  calls 0x0a42f4
0af876  mov r14,r4
0af878  mov r15,#0x0
0af87a  mov r12,0x564
0af87e  mov r13,#0x0
0af880  calls 0x0a4308
0af884  mov r12,r4
0af886  mov r13,r5
0af888  mov r14,#0x8000
0af88c  mov r15,#0x0
0af88e  calls 0x0a4ec8
0af892  mov r10,r4
0af894  mov r11,r5
0af896  mov r5,[r0+]
0af898  mov r4,[r0+]
0af89a  calls 0x0dfe7e
0af89e  mov r12,r4
0af8a0  mov r13,r5
0af8a2  mov r14,r13
0af8a4  shr r12,#0x8
0af8a6  shr r13,#0x8
0af8a8  shl r14,#0x8
0af8aa  or r12,r14
0af8ac  calls 0x0a4cae
0af8b0  mov r12,r4
0af8b2  mov r13,r8
0af8b4  calls 0x0a4eda
0af8b8  jmpr cc_UC,0x0af8be
0af8ba  LAB_0af8ba: movbz r4,0x171
0af8be  LAB_0af8be: mov r8,r4
0af8c0  cmp r8,#0xff
0af8c4  jmpr cc_ULE,0x0af8ca
0af8c6  mov r8,#0xff
0af8ca  LAB_0af8ca: mov r12,0xd10e
0af8ce  mov r13,0xd706
0af8d2  movbz r14,0x16e
0af8d6  mulu r8,r14
0af8d8  mov r14,0xfe0e
0af8dc  calls 0x0a438a
0af8e0  mov 0xd10e,r4
0af8e4  LAB_0af8e4: jb 0xfd40.0x9,0x0af8ec
0af8e8  jmpa cc_UC,0x0afb40
0af8ec  LAB_0af8ec: jnb 0xfd2c.0xf,0x0af8f4
0af8f0  jmpa cc_UC,0x0afb40
0af8f4  LAB_0af8f4: movb RL1,#0x2
0af8f6  movb 0xc756,RL1
0af8fa  mov r8,0xcff2
0af8fe  mov 0xd11c,r8
0af902  movb RL2,0xcbc6
0af906  cmpb RL2,0x45c
0af90a  jmpr cc_C,0x0af914
0af90c  cmp r8,0x980
0af910  jmpa cc_SLE,0x0afb1a
0af914  LAB_0af914: movb RL1,0x170
0af918  movb 0xc758,RL1
0af91c  jmpa cc_UC,0x0afb22
0af920  LAB_0af920: mov r12,r8
0af922  calls 0x0a4d24
0af926  mov r12,r4
0af928  mov r13,0xd11a
0af92c  calls 0x0a483c
0af930  mov 0xd11a,r4
0af934  movb RL1,0xcbc6
0af938  cmpb RL1,0xc757
0af93c  jmpr cc_ULE,0x0af942
0af93e  movb 0xc757,RL1
0af942  LAB_0af942: jb 0xfd40.0x8,0x0af94a
0af946  jb 0xfd2c.0xe,0x0af95a
0af94a  LAB_0af94a: jnb 0xfd40.0x9,0x0af952
0af94e  jmpa cc_UC,0x0afb40
0af952  LAB_0af952: jb 0xfd2c.0xf,0x0af95a
0af956  jmpa cc_UC,0x0afb40
0af95a  LAB_0af95a: movb 0xc756,0xff1c
0af95e  movb RL1,0xc757
0af962  cmpb RL1,0x45c
0af966  jmpr cc_C,0x0af972
0af968  mov r8,0xd11c
0af96c  cmp r8,0x980
0af970  jmpr cc_SLE,0x0af99a
0af972  LAB_0af972: mov r12,0xd10e
0af976  mov r13,0xd706
0af97a  movbz r8,0xc758
0af97e  mov r14,#0xff
0af982  sub r14,r8
0af984  movbz r8,0x16e
0af988  mulu r14,r8
0af98a  mov r14,0xfe0e
0af98e  calls 0x0a438a
0af992  mov 0xd10e,r4
0af996  jmpa cc_UC,0x0afb40
0af99a  LAB_0af99a: mov r4,0xd114
0af99e  mov r5,r4
0af9a0  ashr r5,#0xf
0af9a2  mov r8,#0x0
0af9a4  mov r12,#0x1
0af9a6  or r5,r5
0af9a8  jmpr cc_EQ,0x0af9b0
0af9aa  mulu r5,r8
0af9ac  mov r5,0xfe0e
0af9b0  LAB_0af9b0: mulu r12,r4
0af9b2  add r5,0xfe0e
0af9b6  mulu r4,r8
0af9b8  add r5,0xfe0c
0af9bc  mov r4,0xfe0e
0af9c0  mov r10,0x564
0af9c4  mov r11,#0x0
0af9c6  calls 0x0dfe54
0af9ca  mov r10,#0x100
0af9ce  mov r11,#0x0
0af9d0  calls 0x0dfe54
0af9d4  mov r12,r4
0af9d6  mov r13,r5
0af9d8  calls 0x0a4c66
0af9dc  mov r8,r4
0af9de  mov r5,0xd11a
0af9e2  mov r4,0xff1c
0af9e6  mov [-r0],r4
0af9e8  mov [-r0],r5
0af9ea  mov r12,#0x8000
0af9ee  mov r13,0xd114
0af9f2  calls 0x0a42f4
0af9f6  mov r14,r4
0af9f8  mov r15,#0x0
0af9fa  mov r12,0x564
0af9fe  mov r13,#0x0
0afa00  calls 0x0a4308
0afa04  mov r12,r4
0afa06  mov r13,r5
0afa08  mov r14,#0x8000
0afa0c  mov r15,#0x0
0afa0e  calls 0x0a4ec8
0afa12  mov r10,r4
0afa14  mov r11,r5
0afa16  mov r5,[r0+]
0afa18  mov r4,[r0+]
0afa1a  calls 0x0dfe7e
0afa1e  mov r12,r4
0afa20  mov r13,r5
0afa22  mov r14,r13
0afa24  shr r12,#0x8
0afa26  shr r13,#0x8
0afa28  shl r14,#0x8
0afa2a  or r12,r14
0afa2c  calls 0x0a4cae
0afa30  mov r12,r4
0afa32  mov r13,r8
0afa34  calls 0x0a4eda
0afa38  movbz r12,0x172
0afa3c  cmp r4,r12
0afa3e  jmpa cc_ULE,0x0afae2
0afa42  mov r4,0xd114
0afa46  mov r5,r4
0afa48  ashr r5,#0xf
0afa4a  mov r8,#0x0
0afa4c  mov r12,#0x1
0afa4e  or r5,r5
0afa50  jmpr cc_EQ,0x0afa58
0afa52  mulu r5,r8
0afa54  mov r5,0xfe0e
0afa58  LAB_0afa58: mulu r12,r4
0afa5a  add r5,0xfe0e
0afa5e  mulu r4,r8
0afa60  add r5,0xfe0c
0afa64  mov r4,0xfe0e
0afa68  mov r10,0x564
0afa6c  mov r11,#0x0
0afa6e  calls 0x0dfe54
0afa72  mov r10,#0x100
0afa76  mov r11,#0x0
0afa78  calls 0x0dfe54
0afa7c  mov r12,r4
0afa7e  mov r13,r5
0afa80  calls 0x0a4c66
0afa84  mov r8,r4
0afa86  mov r5,0xd11a
0afa8a  mov r4,0xff1c
0afa8e  mov [-r0],r4
0afa90  mov [-r0],r5
0afa92  mov r12,#0x8000
0afa96  mov r13,0xd114
0afa9a  calls 0x0a42f4
0afa9e  mov r14,r4
0afaa0  mov r15,#0x0
0afaa2  mov r12,0x564
0afaa6  mov r13,#0x0
0afaa8  calls 0x0a4308
0afaac  mov r12,r4
0afaae  mov r13,r5
0afab0  mov r14,#0x8000
0afab4  mov r15,#0x0
0afab6  calls 0x0a4ec8
0afaba  mov r10,r4
0afabc  mov r11,r5
0afabe  mov r5,[r0+]
0afac0  mov r4,[r0+]
0afac2  calls 0x0dfe7e
0afac6  mov r12,r4
0afac8  mov r13,r5
0afaca  mov r14,r13
0afacc  shr r12,#0x8
0aface  shr r13,#0x8
0afad0  shl r14,#0x8
0afad2  or r12,r14
0afad4  calls 0x0a4cae
0afad8  mov r12,r4
0afada  mov r13,r8
0afadc  calls 0x0a4eda
0afae0  jmpr cc_UC,0x0afae6
0afae2  LAB_0afae2: movbz r4,0x172
0afae6  LAB_0afae6: mov r8,r4
0afae8  cmp r8,#0xff
0afaec  jmpr cc_ULE,0x0afaf2
0afaee  mov r8,#0xff
0afaf2  LAB_0afaf2: mov r12,r8
0afaf4  movbz r13,0xc758
0afaf8  calls 0x0a4eb2
0afafc  mov r8,r4
0afafe  mov r12,0xd10e
0afb02  mov r13,0xd706
0afb06  movbz r14,0x16e
0afb0a  mulu r8,r14
0afb0c  mov r14,0xfe0e
0afb10  calls 0x0a438a
0afb14  mov 0xd10e,r4
0afb18  jmpr cc_UC,0x0afb40
0afb1a  LAB_0afb1a: movb RL1,0x16f
0afb1e  movb 0xc758,RL1
0afb22  LAB_0afb22: mov r12,0xd10e
0afb26  mov r13,0xd706
0afb2a  movbz r8,0xc758
0afb2e  movbz r14,0x16e
0afb32  mulu r8,r14
0afb34  mov r14,0xfe0e
0afb38  calls 0x0a438a
0afb3c  mov 0xd10e,r4
0afb40  LAB_0afb40: jnb 0xfd40.0x9,0x0afb7e
0afb44  mov r12,0xd180
0afb48  mov r13,0xd11e
0afb4c  calls 0x0a4e2a
0afb50  cmp r4,#0x0
0afb52  jmpr cc_SLE,0x0afb7e
0afb54  mov r12,0xd180
0afb58  mov r13,0xd11e
0afb5c  calls 0x0a4e2a
0afb60  mov r13,r4
0afb62  movbz r12,0x16d
0afb66  shl r12,#0x8
0afb68  mov r14,#0x2637
0afb6c  calls 0x0a45be
0afb70  mov r13,r4
0afb72  mov r12,0xd10e
0afb76  calls 0x0a42f4
0afb7a  mov 0xd10e,r4
0afb7e  LAB_0afb7e: bmov 0xfd2c.0xe,0xfd40.0x8
0afb82  bmov 0xfd2c.0xf,0xfd40.0x9
0afb86  mov r8,0xd180
0afb8a  mov 0xd11e,r8
0afb8e  mov r8,[r0+]
0afb90  rets
*/
