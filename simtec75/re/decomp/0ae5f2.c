// ac_compressor_ctrl @ 0ae5f2  (2180 bytes)

/* 10 ms task 0x4F: decides whether the A/C compressor may run and switches its relay. Request
   0xC741 from CAN 0x380 on this car (0xFD76.7), cut-outs for hot coolant, pressure too high/low,
   revs dropping below the idle target, pull-away, full throttle below 20 km/h and weak brake
   vacuum. A cut-out opens the relay at once; the relay closes 1.0 s after everything allows it, and
   opens 1.5 s after the driver switches the A/C off. The block 0aebd8..0aecf6 only works for a
   compressor on CAN */

undefined2 ac_compressor_ctrl(void)

{
  ushort uVar1;
  undefined1 uVar2;
  byte bVar3;
  ushort uVar4;
  undefined2 uVar5;
  undefined4 uVar6;
  
  if ((DAT_00fd74 & 0x800) == 0) {
    v_ac_flags = v_ac_flags & 0xfffd;
    v_ac_state = '\0';
  }
  else {
    if ((DAT_00fd76 & 0x80) == 0) {
      if ((v_drv_flags & 0x10) == 0) {
        v_ac_state = '\x02';
      }
      else {
        v_ac_state = '\x01';
      }
    }
    else {
      v_ac_state = DAT_00c78c;
    }
    if (v_ac_state != '\0') {
      if (v_ac_state == '\x01') {
        v_ac_flags = v_ac_flags | 2;
      }
      else {
        v_ac_flags = v_ac_flags & 0xfffd;
      }
    }
  }
  if ((c_ac_overheat_ect_q2 < v_ect_q2) || ((v_flt_present_bits & 0x80) != 0)) {
    v_ac_flags = v_ac_flags | 0x10;
  }
  else if (v_ect_q2 < c_ac_overheat_ect_q2 - c_ac_overheat_ect_hyst) {
    v_ac_flags = v_ac_flags & 0xffef;
  }
  if (c_ac_p_high < v_ac_pressure) {
    v_ac_flags = v_ac_flags | 4;
  }
  else if ((short)(ushort)v_ac_pressure < (short)((ushort)c_ac_p_high - (ushort)c_ac_p_high_hyst)) {
    v_ac_flags = v_ac_flags & 0xfffb;
  }
  if (((DAT_00fd32 & 0x80) == 0) || ((DAT_00fd32 & 0x100) != 0)) {
    if (v_ac_pressure < c_ac_p_low) {
      v_ac_flags = v_ac_flags | 8;
    }
    else if ((ushort)c_ac_p_low + (ushort)c_ac_p_low_hyst < (ushort)v_ac_pressure) {
      v_ac_flags = v_ac_flags & 0xfff7;
    }
LAB_0ae6e4:
    DAT_00fd2a = DAT_00fd2a & 0xffef;
  }
  else {
    if (v_ac_pressure < c_ac_p_low_b) {
      v_ac_flags = v_ac_flags | 8;
    }
    else if ((ushort)c_ac_p_low_b + (ushort)c_ac_p_low_b_hyst < (ushort)v_ac_pressure) {
      v_ac_flags = v_ac_flags & 0xfff7;
    }
    if (v_amb_temp < c_ac_amb_min) {
      DAT_00fd2a = DAT_00fd2a | 0x10;
    }
    else if ((ushort)c_ac_amb_min + (ushort)c_ac_amb_min_hyst < (ushort)v_amb_temp) goto LAB_0ae6e4;
  }
  if ((((v_eng_flags & 2) == 0) && ((v_eng_flags & 1) == 0)) && ((v_ac_flags & 0x2000) == 0)) {
    uVar4 = lib_sub_sat_u16(v_idle_target,v_rpm);
    uVar4 = uVar4 >> 2;
    uVar1 = DAT_00f652;
    if ((v_ac_flags & 0x100) == 0) {
      if (((v_rpm_grad < c_ac_droop_grad) && (c_ac_droop_rpm4_falling <= uVar4)) ||
         (c_ac_droop_rpm4 <= uVar4)) {
        v_ac_flags = v_ac_flags & 0xefff | 0x100;
        DAT_00f652 = 0;
        uVar1 = DAT_00f652;
      }
    }
    else if (uVar4 <= c_ac_droop_rpm4_off) {
      v_ac_flags = v_ac_flags & 0xfeff;
      bVar3 = c_ac_droop_restart_delay_b;
      if ((v_start_gear_flags & 2) == 0) {
        bVar3 = c_ac_droop_restart_delay;
      }
      uVar1 = (ushort)bVar3;
      if (bVar3 == 0) {
        v_ac_flags = v_ac_flags | 0x1000;
        uVar1 = DAT_00f652;
      }
    }
  }
  else {
    v_ac_flags = v_ac_flags & 0xfeff;
    uVar1 = DAT_00f652;
  }
  DAT_00f652 = uVar1;
  if ((v_eng_flags2 & 0x400) == 0) {
    if ((v_ac_flags & 0x80) != 0) {
      if (DAT_00c744 == '\0') {
LAB_0ae7ce:
        v_ac_flags = v_ac_flags & 0xff7f;
        DAT_00f656 = 0;
        DAT_00fd2a = DAT_00fd2a | 0x100;
        DAT_00f658 = (ushort)c_ac_wot_low_holdoff;
      }
      else {
        DAT_00c744 = DAT_00c744 + -1;
      }
    }
  }
  else {
    DAT_00c744 = c_ac_start_hold;
    if ((DAT_00fd2a & 0x100) == 0) {
      if (v_rpm32 < c_ac_wot_low_rpm32) {
        if ((v_ac_flags & 0x80) == 0) {
          v_ac_flags = v_ac_flags | 0x80;
          uVar4 = DAT_00d0fc;
          if (DAT_00d0fc <= DAT_00d0fa) {
            uVar4 = DAT_00d0fa;
          }
          uVar5 = lib_mul_u16_shr16_dup(uVar4,0x1980);
          uVar2 = lib_u16_to_u8_sat(uVar5);
          uVar4 = lib_sub_sat_u8(c_ac_wot_low_off_time,uVar2);
          DAT_00f656 = uVar4 & 0xff;
        }
      }
      else if (((ushort)c_ac_wot_low_rpm32 + (ushort)c_ac_start_rpm32_hyst < (ushort)v_rpm32) &&
              ((v_ac_flags & 0x80) != 0)) goto LAB_0ae7ce;
    }
  }
  if (((((DAT_00fd2c & 4) == 0) && ((v_eng_flags & 2) == 0)) && ((v_eng_flags & 1) == 0)) &&
     ((v_rpm32 < c_ac_wot_rpm32_max && (c_ac_wot_ped_on < v_pedal_pos)))) {
    DAT_00fd2c = DAT_00fd2c | 4;
    DAT_00c749 = '\0';
    DAT_00d0fa = 0;
    DAT_00d0fe = 0;
  }
  if ((DAT_00fd2c & 4) != 0) {
    DAT_00c74a = DAT_00c749;
    if ((((DAT_00fd2c & 0x10) == 0) && ((DAT_00fd2c & 1) == 0)) &&
       (((DAT_00fd2a & 0x100) == 0 && (((DAT_00fd2c & 2) == 0 && ((DAT_00fd2a & 0x4000) == 0)))))) {
      DAT_00fd2a = DAT_00fd2a | 0x4000;
      uVar4 = DAT_00d0fc;
      if (DAT_00d0fc <= DAT_00f656 * 10) {
        uVar4 = DAT_00f656 * 10;
      }
      DAT_00d0fa = lib_sub_sat_u16(c_ac_wot_time,uVar4);
    }
    if (DAT_00c749 != '\0') {
      DAT_00c749 = DAT_00c749 + -1;
    }
    if (DAT_00d0fa != 0) {
      DAT_00d0fa = DAT_00d0fa - 1;
    }
    if (DAT_00d0fe == 0) {
      uVar4 = DAT_00fd2c & 0xfffe;
      if (((DAT_00fd2c & 0x10) != 0) && (v_pedal_pos < c_ac_wot_ped_off)) {
        uVar4 = DAT_00fd2c & 0xffee;
      }
    }
    else {
      DAT_00d0fe = DAT_00d0fe + -1;
      uVar4 = DAT_00fd2c;
    }
    DAT_00fd2c = uVar4;
    if (((((DAT_00fd2a & 0x4000) != 0) && (v_pedal_pos < c_ac_wot_ped_off)) && (DAT_00c74a == '\0'))
       && (DAT_00c749 == '\0')) {
      DAT_00c749 = c_ac_wot_hold;
    }
    if (((v_pedal_pos < c_ac_wot_ped_off) && (DAT_00c74a != '\0')) && (DAT_00c749 == '\0')) {
      DAT_00d0fa = 0;
    }
    if ((DAT_00d0fa == 0) && ((DAT_00fd2a & 0x4000) != 0)) {
      DAT_00fd2a = DAT_00fd2a & 0xbfff;
      DAT_00d0fe = c_ac_wot_lock;
      DAT_00fd2c = DAT_00fd2c | 0x11;
    }
    if (((DAT_00d0fe == 0) && (DAT_00d0fa == 0)) && ((DAT_00fd2c & 0x10) == 0)) {
      DAT_00fd2c = DAT_00fd2c & 0xfffb;
    }
  }
  lib_axis_set_a_u8(3,0x1d,v_rpm32);
  if (((((DAT_00fd2c & 8) == 0) && ((v_eng_flags & 2) == 0)) &&
      (((v_eng_flags & 1) == 0 &&
       ((v_vehicle_speed < c_ac_pullaway_kmh &&
        (bVar3 = lib_split1d_u8(0x31eb,0x1d), bVar3 < v_pedal_pos)))))) &&
     ((c_ac_pullaway_manual_only == '\0' ||
      ((c_ac_pullaway_manual_only != '\0' && (v_trans_mode == '\0')))))) {
    DAT_00fd2c = DAT_00fd2c | 8;
    DAT_00c74b = '\0';
    DAT_00d0fc = 0;
    DAT_00d100 = 0;
  }
  if ((DAT_00fd2c & 8) != 0) {
    DAT_00c74c = DAT_00c74b;
    if (((((DAT_00fd2c & 0x20) == 0) && ((DAT_00fd2c & 2) == 0)) && ((DAT_00fd2a & 0x100) == 0)) &&
       (((DAT_00fd2c & 1) == 0 && ((DAT_00fd2a & 0x8000) == 0)))) {
      DAT_00fd2a = DAT_00fd2a | 0x8000;
      uVar4 = DAT_00d0fa;
      if (DAT_00d0fa <= DAT_00f656 * 10) {
        uVar4 = DAT_00f656 * 10;
      }
      DAT_00d0fc = lib_sub_sat_u16(c_ac_pullaway_time,uVar4);
    }
    if (DAT_00c74b != '\0') {
      DAT_00c74b = DAT_00c74b + -1;
    }
    if (DAT_00d0fc != 0) {
      DAT_00d0fc = DAT_00d0fc - 1;
    }
    if (DAT_00d100 == 0) {
      uVar4 = DAT_00fd2c & 0xfffd;
      uVar1 = DAT_00fd2c & 0x20;
      DAT_00fd2c = uVar4;
      if ((uVar1 != 0) &&
         ((bVar3 = lib_split1d_u8((short)&DAT_0731db,0x1d), v_pedal_pos < bVar3 ||
          (c_ac_pullaway_end_kmh < v_vehicle_speed)))) {
        DAT_00fd2c = DAT_00fd2c & 0xffdf;
      }
    }
    else {
      DAT_00d100 = DAT_00d100 + -1;
    }
    if (((((DAT_00fd2a & 0x8000) != 0) && (v_vehicle_speed < c_ac_pullaway_end_kmh)) &&
        (bVar3 = lib_split1d_u8((short)&DAT_0731db,0x1d), v_pedal_pos < bVar3)) &&
       ((DAT_00c74c == '\0' && (DAT_00c74b == '\0')))) {
      DAT_00c74b = c_ac_pullaway_hold;
    }
    bVar3 = lib_split1d_u8((short)&DAT_0731db,0x1d);
    if (((v_pedal_pos < bVar3) || (c_ac_pullaway_end_kmh < v_vehicle_speed)) &&
       ((DAT_00c74c != '\0' && (DAT_00c74b == '\0')))) {
      DAT_00d0fc = 0;
    }
    if ((DAT_00d0fc == 0) && ((DAT_00fd2a & 0x8000) != 0)) {
      DAT_00fd2a = DAT_00fd2a & 0x7fff;
      DAT_00d100 = c_ac_pullaway_lock;
      DAT_00fd2c = DAT_00fd2c | 0x22;
    }
    if ((c_ac_pullaway_end_kmh < v_vehicle_speed) && ((DAT_00fd2a & 0x8000) != 0)) {
      DAT_00d0fc = 0;
      DAT_00fd2a = DAT_00fd2a & 0x7fff;
      DAT_00d100 = c_ac_pullaway_lock;
      DAT_00fd2c = DAT_00fd2c | 0x22;
    }
    if (((DAT_00d100 == 0) && (DAT_00d0fc == 0)) && ((DAT_00fd2c & 0x20) == 0)) {
      DAT_00fd2c = DAT_00fd2c & 0xfff7;
    }
  }
  if ((v_trans_mode == '\x01') || (v_trans_mode == '\x03')) {
    if (((v_vehicle_speed < 0x14) && (0xf2 < v_pedal_pos)) && (v_veh_accel < 0x1b)) {
      v_ac_flags = v_ac_flags | 0x200;
    }
    if (((0x19 < v_vehicle_speed) || (v_pedal_pos < 0xea)) || (0x29 < v_veh_accel)) {
      v_ac_flags = v_ac_flags & 0xfdff;
    }
    if (((c_ac_lowspd_wot_iat < v_iat) && (v_vehicle_speed < c_ac_lowspd_wot_kmh)) &&
       ((c_ac_lowspd_wot_ped < v_pedal_pos &&
        ((v_rpm32 < c_ac_lowspd_wot_rpm32 && ((DAT_00fd2a & 0x100) == 0)))))) {
      v_ac_flags = v_ac_flags | 0x40;
    }
    else {
      if (c_ac_lowspd_wot_iat_off <= v_iat) {
LAB_0aeb74:
        if (((v_vehicle_speed <= c_ac_lowspd_wot_kmh_off) &&
            (c_ac_lowspd_wot_ped_off <= v_pedal_pos)) && (v_rpm32 <= c_ac_lowspd_wot_rpm32_off))
        goto LAB_0aeb94;
      }
LAB_0aeb92:
      v_ac_flags = v_ac_flags & 0xffbf;
    }
  }
  else {
    uVar4 = v_ac_flags & 0xfdff;
    if (((c_ac_lowspd_wot_iat < v_iat) || (c_ac_lowspd_wot_pac < v_ac_pressure)) &&
       (((v_vehicle_speed < c_ac_lowspd_wot_kmh && (c_ac_lowspd_wot_ped < v_pedal_pos)) &&
        (v_rpm32 < c_ac_lowspd_wot_rpm32)))) {
      uVar1 = v_ac_flags & 0x40;
      v_ac_flags = uVar4;
      if (uVar1 == 0) {
        DAT_00fd2a = DAT_00fd2a | 0x200;
        DAT_00f64c = (ushort)c_ac_lowspd_wot_time;
        v_ac_flags = uVar4 | 0x40;
      }
    }
    else {
      v_ac_flags = uVar4;
      if ((DAT_00fd2a & 0x200) == 0) {
        if ((c_ac_lowspd_wot_iat_off <= v_iat) && (c_ac_lowspd_wot_pac_off <= v_ac_pressure))
        goto LAB_0aeb74;
        goto LAB_0aeb92;
      }
    }
  }
LAB_0aeb94:
  if (((v_ac_flags & 1) != 0) && ((DAT_00fd2c & 0x40) == 0)) {
    uVar4 = lib_map2d_u16_x8y16(0x8bac,v_rpm32,v_air_p_amb);
    if (uVar4 < v_booster_p) {
      if (c_ac_load_cutout_delay == 0) {
        ac_load_cutout_check();
      }
      else if (DAT_00f65a == 0) {
        DAT_00f65a = (ushort)c_ac_load_cutout_delay;
      }
    }
    else {
      DAT_00f65a = 0;
    }
  }
  if ((DAT_00fd74 & 0x1000) != 0) {
    if (((((((DAT_00fd2a & 0x2000) == 0) && ((v_pwr_flags & 0x800) != 0)) ||
          ((v_ac_state == '\x02' || ((v_eng_flags2 & 0x2000) == 0)))) ||
         (((DAT_00fd2a & 0x800) != 0 && (DAT_00c742 == '\x03')))) ||
        (((DAT_00fd2a & 0x1000) != 0 && (DAT_00c743 == '\x03')))) ||
       (((((((v_ac_flags & 1) == 0 && (c_ac_rpm32_max <= v_rpm32)) || ((v_ac_flags & 0x2000) != 0))
          || (((v_ac_flags & 0x100) != 0 || ((DAT_00fda0 & 0x10) != 0)))) ||
         ((v_flt_present_bits & 0x80) != 0)) ||
        ((((v_ac_flags & 0x10) != 0 || ((v_ac_flags & 4) != 0)) ||
         (((v_ac_flags & 8) != 0 || ((DAT_00fd2a & 0x10) != 0)))))))) {
      DAT_00c740 = '\x03';
    }
    else if ((((DAT_00fd2a & 0x800) == 0) || (DAT_00c742 != '\x02')) &&
            (((DAT_00fd2a & 0x1000) == 0 || (DAT_00c743 != '\x02')))) {
      if (((((DAT_00fd32 & 0x200) == 0) && ((v_eng_flags & 4) == 0)) &&
          (((DAT_00fd2a & 0x800) == 0 || (DAT_00c742 != '\x01')))) &&
         (((DAT_00fd2a & 0x1000) == 0 || (DAT_00c743 != '\x01')))) {
        DAT_00c740 = '\0';
      }
      else {
        DAT_00c740 = '\x01';
      }
    }
    else {
      DAT_00c740 = '\x02';
    }
    if ((((((v_ac_flags & 0x80) != 0) || ((DAT_00fd2a & 0x4000) != 0)) ||
         ((DAT_00fd2a & 0x8000) != 0)) || ((v_ac_flags & 0x200) != 0)) &&
       ((c_ac_cutout_d14a_a < DAT_00d14a && (DAT_00fd2a = DAT_00fd2a | 0x800, DAT_00f64e == 0)))) {
      DAT_00f64e = (ushort)c_ac_cutout_timer_a;
    }
    DAT_00c742 = c_ac_cutout_state_a;
    if ((((v_ac_flags & 0x40) != 0) && (c_ac_cutout_d14a_b < DAT_00d14a)) &&
       (DAT_00fd2a = DAT_00fd2a | 0x1000, DAT_00f650 == 0)) {
      DAT_00f650 = (ushort)c_ac_cutout_timer_b;
    }
    DAT_00c743 = c_ac_cutout_state_b;
    if ((v_ac_state == '\x01') && ((DAT_00c740 == '\0' || (DAT_00c740 == '\x01')))) {
      v_ac_flags = v_ac_flags | 1;
    }
    else {
      v_ac_flags = v_ac_flags & 0xfffe;
    }
  }
  if ((((((v_ac_flags & 0x1000) == 0) || ((v_eng_flags & 2) != 0)) || ((v_eng_flags & 1) != 0)) ||
      ((((v_ac_flags & 8) != 0 || ((v_ac_flags & 4) != 0)) ||
       (((((v_ac_flags & 0x100) != 0 || (((v_ac_flags & 0x10) != 0 || ((DAT_00fd2a & 0x10) != 0))))
         || ((v_ac_flags & 0x200) != 0)) ||
        ((((((v_ac_flags & 0x80) != 0 || ((v_ac_flags & 0x40) != 0)) || ((DAT_00fd2c & 0x40) != 0))
          || (((DAT_00fd2a & 0x4000) != 0 || ((DAT_00fd2a & 0x8000) != 0)))) ||
         (((DAT_00fd2a & 0x400) != 0 || (((v_ac_flags & 1) == 0 && (c_ac_rpm32_max <= v_rpm32)))))))
        ))))) || (((v_ac_flags & 1) == 0 && ((DAT_00fd30 & 4) != 0)))) {
    DAT_00fd2a = DAT_00fd2a & 0xfff7;
  }
  else {
    DAT_00fd2a = DAT_00fd2a | 8;
  }
  if ((DAT_00fd30 & 4) != 0) {
    DAT_00f5fa = 0;
    DAT_00f5fc = 0;
    DAT_00f5fe = 0;
    DAT_00fd2a = DAT_00fd2a & 0xffdf | (v_ac_flags & 1) << 5;
    v_ac_flags = v_ac_flags & 0xf3ff;
    goto LAB_0aedf0;
  }
  if ((DAT_00fd2a & 8) == 0) {
    if ((DAT_00fd74 & 0x1000) != 0) goto LAB_0aedf0;
    DAT_00f5fa = 0;
    DAT_00f5fc = 0;
    v_ac_flags = v_ac_flags & 0xf3ff;
    DAT_00f5fe = 0;
  }
  else {
    if ((DAT_00fd74 & 0x1000) != 0) goto LAB_0aedf0;
    if (v_ac_state == '\x01') {
      if ((((v_ac_flags & 0x800) == 0) && ((v_ac_flags & 1) == 0)) && ((v_ac_flags & 0x400) == 0)) {
        if (c_ac_relay_on_delay == 0) {
          ac_relay_set(1);
        }
        else {
          DAT_00f5fa = (ushort)c_ac_relay_on_delay;
          v_ac_flags = v_ac_flags | 0x400;
        }
        if (c_ac_on_flag_delay == 0) {
          DAT_00fd2a = DAT_00fd2a | 0x20;
        }
        else {
          DAT_00f5fe = (ushort)c_ac_on_flag_delay;
        }
      }
      goto LAB_0aedf0;
    }
    if (((v_ac_flags & 0x800) != 0) || ((v_ac_flags & 1) == 0)) {
      if ((v_ac_flags & 0x400) != 0) {
        DAT_00f5fa = 0;
        v_ac_flags = v_ac_flags & 0xfbff;
        DAT_00f5fe = 0;
      }
      goto LAB_0aedf0;
    }
    if (c_ac_relay_off_delay != 0) {
      DAT_00f5fc = (ushort)c_ac_relay_off_delay;
      v_ac_flags = v_ac_flags | 0x800;
      goto LAB_0aedf0;
    }
  }
  ac_relay_set(0);
LAB_0aedf0:
  DAT_00fd2a = DAT_00fd2a & 0xfbff;
  uVar6 = lib_bitset_u32(0,0,7);
  DAT_00d0f8 = (ushort)((uint)uVar6 >> 0x10);
  DAT_00d0f6 = (ushort)uVar6;
  if ((DAT_00d0f6 & DAT_00d34a) == 0 && (DAT_00d0f8 & DAT_00d34c) == 0) {
    uVar5 = 0;
  }
  else if ((bRam0917eb & v_eng_flags) == 0) {
    DAT_00d0cd = 0;
    DAT_00d0ce = 3;
    uVar5 = diag_devctl_abort_e3(0);
    uVar6 = CONCAT22(DAT_00d0f8,DAT_00d0f6);
  }
  else {
    uVar6 = lib_bitset_u32(0,0,7);
    DAT_00d0f8 = (ushort)((uint)uVar6 >> 0x10);
    DAT_00d0f6 = (ushort)uVar6;
    if ((DAT_00d0f6 & DAT_00d34e) == 0 && (DAT_00d0f8 & DAT_00d350) == 0) {
      uVar5 = ac_relay_set(0);
      uVar6 = CONCAT22(DAT_00d0f8,DAT_00d0f6);
    }
    else {
      uVar5 = ac_relay_set(1);
      uVar6 = CONCAT22(DAT_00d0f8,DAT_00d0f6);
    }
  }
  DAT_00d0f8 = (ushort)((uint)uVar6 >> 0x10);
  DAT_00d0f6 = (ushort)uVar6;
  DAT_00fd2a = DAT_00fd2a & 0xdfff | ((v_pwr_flags & 0x800) >> 0xb) << 0xd;
  DAT_00c746 = (undefined1)DAT_00f5fa;
  DAT_00c747 = (undefined1)DAT_00f5fc;
  DAT_00c748 = (undefined1)DAT_00f5fe;
  return uVar5;
}


/* ---- disassembly ----
0ae5f2  sub r0,#0x4
0ae5f4  jnb 0xfd74.0xb,0x0ae62a
0ae5f8  jnb 0xfd76.0x7,0x0ae606
0ae5fc  movb RL1,0xc78c
0ae600  movb 0xc741,RL1
0ae604  jmpr cc_UC,0x0ae618
0ae606  LAB_0ae606: jnb 0xfd40.0x4,0x0ae612
0ae60a  movb RL1,#0x1
0ae60c  movb 0xc741,RL1
0ae610  jmpr cc_UC,0x0ae618
0ae612  LAB_0ae612: movb RL1,#0x2
0ae614  movb 0xc741,RL1
0ae618  LAB_0ae618: movb RL1,0xc741
0ae61c  jmpr cc_EQ,0x0ae630
0ae61e  cmpb RL1,#0x1
0ae620  jmpr cc_NE,0x0ae626
0ae622  bset 0xfd9a.0x1
0ae624  jmpr cc_UC,0x0ae630
0ae626  LAB_0ae626: bclr 0xfd9a.0x1
0ae628  jmpr cc_UC,0x0ae630
0ae62a  LAB_0ae62a: bclr 0xfd9a.0x1
0ae62c  movb 0xc741,0xff1c
0ae630  LAB_0ae630: mov r12,0xe46e
0ae634  cmp r12,0x786
0ae638  jmpr cc_UGT,0x0ae63e
0ae63a  jnb 0xfd9e.0x7,0x0ae642
0ae63e  LAB_0ae63e: bset 0xfd9a.0x4
0ae640  jmpr cc_UC,0x0ae654
0ae642  LAB_0ae642: mov r12,0x786
0ae646  movbz r13,0x372
0ae64a  sub r12,r13
0ae64c  cmp r12,0xe46e
0ae650  jmpr cc_ULE,0x0ae654
0ae652  bclr 0xfd9a.0x4
0ae654  LAB_0ae654: movb RL1,0xc74d
0ae658  cmpb RL1,0xd5
0ae65c  jmpr cc_ULE,0x0ae662
0ae65e  bset 0xfd9a.0x2
0ae660  jmpr cc_UC,0x0ae676
0ae662  LAB_0ae662: movbz r12,0xd5
0ae666  movbz r13,0xd7
0ae66a  sub r12,r13
0ae66c  movbz r13,0xc74d
0ae670  cmp r12,r13
0ae672  jmpr cc_SLE,0x0ae676
0ae674  bclr 0xfd9a.0x2
0ae676  LAB_0ae676: jnb 0xfd32.0x7,0x0ae6c2
0ae67a  jb 0xfd32.0x8,0x0ae6c2
0ae67e  movb RL1,0xc74d
0ae682  cmpb RL1,0xd9
0ae686  jmpr cc_NC,0x0ae68c
0ae688  bset 0xfd9a.0x3
0ae68a  jmpr cc_UC,0x0ae6a0
0ae68c  LAB_0ae68c: movbz r12,0xd9
0ae690  movbz r13,0xdb
0ae694  add r12,r13
0ae696  movbz r13,0xc74d
0ae69a  cmp r12,r13
0ae69c  jmpr cc_SGE,0x0ae6a0
0ae69e  bclr 0xfd9a.0x3
0ae6a0  LAB_0ae6a0: movb RL1,0xcb44
0ae6a4  cmpb RL1,0x34d
0ae6a8  jmpr cc_NC,0x0ae6ae
0ae6aa  bset 0xfd2a.0x4
0ae6ac  jmpr cc_UC,0x0ae6e6
0ae6ae  LAB_0ae6ae: movbz r12,0x34d
0ae6b2  movbz r13,0x34f
0ae6b6  add r12,r13
0ae6b8  movbz r13,0xcb44
0ae6bc  cmp r12,r13
0ae6be  jmpr cc_SGE,0x0ae6e6
0ae6c0  jmpr cc_UC,0x0ae6e4
0ae6c2  LAB_0ae6c2: movb RL1,0xc74d
0ae6c6  cmpb RL1,0xd8
0ae6ca  jmpr cc_NC,0x0ae6d0
0ae6cc  bset 0xfd9a.0x3
0ae6ce  jmpr cc_UC,0x0ae6e4
0ae6d0  LAB_0ae6d0: movbz r12,0xd8
0ae6d4  movbz r13,0xda
0ae6d8  add r12,r13
0ae6da  movbz r13,0xc74d
0ae6de  cmp r12,r13
0ae6e0  jmpr cc_SGE,0x0ae6e4
0ae6e2  bclr 0xfd9a.0x3
0ae6e4  LAB_0ae6e4: bclr 0xfd2a.0x4
0ae6e6  LAB_0ae6e6: jb 0xfdbe.0x1,0x0ae750
0ae6ea  jb 0xfdbe.0x0,0x0ae750
0ae6ee  jb 0xfd9a.0xd,0x0ae750
0ae6f2  mov r12,0xe16a
0ae6f6  mov r13,0xe15a
0ae6fa  calls 0x0a4eb2
0ae6fe  shr r4,#0x2
0ae700  mov r12,r4
0ae702  jb 0xfd9a.0x8,0x0ae72a
0ae706  movb RL1,0xcadb
0ae70a  cmpb RL1,0x9f1
0ae70e  jmpr cc_SGE,0x0ae718
0ae710  movbz r13,0x259
0ae714  cmp r13,r12
0ae716  jmpr cc_ULE,0x0ae720
0ae718  LAB_0ae718: movbz r13,0x25a
0ae71c  cmp r13,r12
0ae71e  jmpr cc_UGT,0x0ae752
0ae720  LAB_0ae720: bclr 0xfd9a.0xc
0ae722  bset 0xfd9a.0x8
0ae724  mov 0xf652,0xff1c
0ae728  jmpr cc_UC,0x0ae752
0ae72a  LAB_0ae72a: movbz r13,0x25b
0ae72e  cmp r13,r12
0ae730  jmpr cc_C,0x0ae752
0ae732  bclr 0xfd9a.0x8
0ae734  jnb 0xfdc4.0x1,0x0ae73e
0ae738  movbz r12,0x2d3
0ae73c  jmpr cc_UC,0x0ae742
0ae73e  LAB_0ae73e: movbz r12,0x2d2
0ae742  LAB_0ae742: cmp r12,#0x0
0ae744  jmpr cc_NE,0x0ae74a
0ae746  bset 0xfd9a.0xc
0ae748  jmpr cc_UC,0x0ae752
0ae74a  LAB_0ae74a: mov 0xf652,r12
0ae74e  jmpr cc_UC,0x0ae752
0ae750  LAB_0ae750: bclr 0xfd9a.0x8
0ae752  LAB_0ae752: jnb 0xfdc2.0xa,0x0ae7be
0ae756  movb RL1,0x30b
0ae75a  movb 0xc744,RL1
0ae75e  jb 0xfd2a.0x8,0x0ae7de
0ae762  movb RL2,0xcada
0ae766  cmpb RL2,0x285
0ae76a  jmpr cc_NC,0x0ae7a6
0ae76c  jb 0xfd9a.0x7,0x0ae7de
0ae770  bset 0xfd9a.0x7
0ae772  mov r12,0xd0fc
0ae776  cmp r12,0xd0fa
0ae77a  jmpr cc_ULE,0x0ae782
0ae77c  mov r12,0xd0fc
0ae780  jmpr cc_UC,0x0ae786
0ae782  LAB_0ae782: mov r12,0xd0fa
0ae786  LAB_0ae786: mov r13,#0x1980
0ae78a  calls 0x0a4afa
0ae78e  mov r12,r4
0ae790  calls 0x0a4c94
0ae794  movbz r13,RL4
0ae796  movbz r12,0x2f0
0ae79a  calls 0x0a4e94
0ae79e  movbz r12,RL4
0ae7a0  mov 0xf656,r12
0ae7a4  jmpr cc_UC,0x0ae7de
0ae7a6  LAB_0ae7a6: movbz r12,0x285
0ae7aa  movbz r13,0x25f
0ae7ae  add r12,r13
0ae7b0  movbz r13,0xcada
0ae7b4  cmp r12,r13
0ae7b6  jmpr cc_SGE,0x0ae7de
0ae7b8  jnb 0xfd9a.0x7,0x0ae7de
0ae7bc  jmpr cc_UC,0x0ae7ce
0ae7be  LAB_0ae7be: jnb 0xfd9a.0x7,0x0ae7de
0ae7c2  movb RL1,0xc744
0ae7c6  jmpr cc_EQ,0x0ae7ce
0ae7c8  addb 0xc744,0xff1e
0ae7cc  jmpr cc_UC,0x0ae7de
0ae7ce  LAB_0ae7ce: bclr 0xfd9a.0x7
0ae7d0  mov 0xf656,0xff1c
0ae7d4  bset 0xfd2a.0x8
0ae7d6  movbz r12,0x313
0ae7da  mov 0xf658,r12
0ae7de  LAB_0ae7de: jb 0xfd2c.0x2,0x0ae80c
0ae7e2  jb 0xfdbe.0x1,0x0ae80c
0ae7e6  jb 0xfdbe.0x0,0x0ae80c
0ae7ea  movb RL1,0xcada
0ae7ee  cmpb RL1,0x290
0ae7f2  jmpr cc_NC,0x0ae80c
0ae7f4  movb RL2,0xcb35
0ae7f8  cmpb RL2,0x2ba
0ae7fc  jmpr cc_ULE,0x0ae80c
0ae7fe  bset 0xfd2c.0x2
0ae800  movb 0xc749,0xff1c
0ae804  mov 0xd0fa,0xff1c
0ae808  mov 0xd0fe,0xff1c
0ae80c  LAB_0ae80c: jb 0xfd2c.0x2,0x0ae814
0ae810  jmpa cc_UC,0x0ae8f2
0ae814  LAB_0ae814: movb RL1,0xc749
0ae818  caseD_4b: movb 0xc74a,RL1
0ae81c  jb 0xfd2c.0x4,0x0ae85a
0ae820  jb 0xfd2c.0x0,0x0ae85a
0ae824  jb 0xfd2a.0x8,0x0ae85a
0ae828  jb 0xfd2c.0x1,0x0ae85a
0ae82c  jb 0xfd2a.0xe,0x0ae85a
0ae830  bset 0xfd2a.0xe
0ae832  mov r12,0x714
0ae836  mov r13,0xf656
0ae83a  mov r14,r13
0ae83c  shl r14,#0x2
0ae83e  add r14,r13
0ae840  shl r14,#0x1
0ae842  mov [r0],r14
0ae844  cmp r14,0xd0fc
0ae848  jmpr cc_NC,0x0ae850
0ae84a  mov r13,0xd0fc
0ae84e  jmpr cc_UC,0x0ae852
0ae850  LAB_0ae850: mov r13,[r0]
0ae852  LAB_0ae852: calls 0x0a4eb2
0ae856  mov 0xd0fa,r4
0ae85a  LAB_0ae85a: movb RL1,0xc749
0ae85e  jmpr cc_EQ,0x0ae864
0ae860  addb 0xc749,0xff1e
0ae864  LAB_0ae864: mov r12,0xd0fa
0ae868  jmpr cc_EQ,0x0ae86e
0ae86a  add 0xd0fa,0xff1e
0ae86e  LAB_0ae86e: mov r12,0xd0fe
0ae872  jmpr cc_EQ,0x0ae87a
0ae874  add 0xd0fe,0xff1e
0ae878  jmpr cc_UC,0x0ae88c
0ae87a  LAB_0ae87a: bclr 0xfd2c.0x0
0ae87c  jnb 0xfd2c.0x4,0x0ae88c
0ae880  movb RL1,0xcb35
0ae884  cmpb RL1,0x2b9
0ae888  jmpr cc_NC,0x0ae88c
0ae88a  bclr 0xfd2c.0x4
0ae88c  LAB_0ae88c: jnb 0xfd2a.0xe,0x0ae8ae
0ae890  movb RL1,0xcb35
0ae894  cmpb RL1,0x2b9
0ae898  jmpr cc_NC,0x0ae8ae
0ae89a  movb RL2,0xc74a
0ae89e  jmpr cc_NE,0x0ae8ae
0ae8a0  movb RL3,0xc749
0ae8a4  jmpr cc_NE,0x0ae8ae
0ae8a6  movb RL4,0x33b
0ae8aa  movb 0xc749,RL4
0ae8ae  LAB_0ae8ae: movb RL1,0xcb35
0ae8b2  cmpb RL1,0x2b9
0ae8b6  jmpr cc_NC,0x0ae8c8
0ae8b8  movb RL2,0xc74a
0ae8bc  jmpr cc_EQ,0x0ae8c8
0ae8be  movb RL3,0xc749
0ae8c2  jmpr cc_NE,0x0ae8c8
0ae8c4  mov 0xd0fa,0xff1c
0ae8c8  LAB_0ae8c8: mov r12,0xd0fa
0ae8cc  jmpr cc_NE,0x0ae8e0
0ae8ce  jnb 0xfd2a.0xe,0x0ae8e0
0ae8d2  bclr 0xfd2a.0xe
0ae8d4  bset 0xfd2c.0x0
0ae8d6  mov r13,0x730
0ae8da  mov 0xd0fe,r13
0ae8de  bset 0xfd2c.0x4
0ae8e0  LAB_0ae8e0: mov r12,0xd0fe
0ae8e4  jmpr cc_NE,0x0ae8f2
0ae8e6  mov r13,0xd0fa
0ae8ea  jmpr cc_NE,0x0ae8f2
0ae8ec  jb 0xfd2c.0x4,0x0ae8f2
0ae8f0  bclr 0xfd2c.0x2
0ae8f2  LAB_0ae8f2: mov r12,#0x3
0ae8f6  mov r13,#0x1d
0ae8fa  movbz r14,0xcada
0ae8fe  calls 0x0a3002
0ae902  jb 0xfd2c.0x3,0x0ae948
0ae906  jb 0xfdbe.0x1,0x0ae948
0ae90a  jb 0xfdbe.0x0,0x0ae948
0ae90e  movb RL1,0xcbc6
0ae912  cmpb RL1,0x455
0ae916  jmpr cc_NC,0x0ae948
0ae918  mov r12,#0x31eb
0ae91c  mov r13,#0x1d
0ae920  calls 0x0a3168
0ae924  cmpb RL4,0xcb35
0ae928  jmpr cc_NC,0x0ae948
0ae92a  movb RL1,0x4bf
0ae92e  jmpr cc_EQ,0x0ae93a
0ae930  cmpb RL1,#0x0
0ae932  jmpr cc_EQ,0x0ae948
0ae934  movb RL2,0xcbba
0ae938  jmpr cc_NE,0x0ae948
0ae93a  LAB_0ae93a: bset 0xfd2c.0x3
0ae93c  movb 0xc74b,0xff1c
0ae940  mov 0xd0fc,0xff1c
0ae944  mov 0xd100,0xff1c
0ae948  LAB_0ae948: jb 0xfd2c.0x3,0x0ae950
0ae94c  jmpa cc_UC,0x0aea88
0ae950  LAB_0ae950: movb RL1,0xc74b
0ae954  movb 0xc74c,RL1
0ae958  jb 0xfd2c.0x5,0x0ae99a
0ae95c  jb 0xfd2c.0x1,0x0ae99a
0ae960  jb 0xfd2a.0x8,0x0ae99a
0ae964  jb 0xfd2c.0x0,0x0ae99a
0ae968  jb 0xfd2a.0xf,0x0ae99a
0ae96c  bset 0xfd2a.0xf
0ae96e  mov r12,0x716
0ae972  mov r13,0xf656
0ae976  mov r14,r13
0ae978  shl r14,#0x2
0ae97a  add r14,r13
0ae97c  shl r14,#0x1
0ae97e  mov [r0+#0x2],r14
0ae982  cmp r14,0xd0fa
0ae986  jmpr cc_NC,0x0ae98e
0ae988  mov r13,0xd0fa
0ae98c  jmpr cc_UC,0x0ae992
0ae98e  LAB_0ae98e: mov r13,[r0+#0x2]
0ae992  LAB_0ae992: calls 0x0a4eb2
0ae996  mov 0xd0fc,r4
0ae99a  LAB_0ae99a: movb RL1,0xc74b
0ae99e  jmpr cc_EQ,0x0ae9a4
0ae9a0  addb 0xc74b,0xff1e
0ae9a4  LAB_0ae9a4: mov r12,0xd0fc
0ae9a8  jmpr cc_EQ,0x0ae9ae
0ae9aa  add 0xd0fc,0xff1e
0ae9ae  LAB_0ae9ae: mov r12,0xd100
0ae9b2  jmpr cc_EQ,0x0ae9ba
0ae9b4  add 0xd100,0xff1e
0ae9b8  jmpr cc_UC,0x0ae9de
0ae9ba  LAB_0ae9ba: bclr 0xfd2c.0x1
0ae9bc  jnb 0xfd2c.0x5,0x0ae9de
0ae9c0  mov r12,#0x31db
0ae9c4  mov r13,#0x1d
0ae9c8  calls 0x0a3168
0ae9cc  cmpb RL4,0xcb35
0ae9d0  jmpr cc_UGT,0x0ae9dc
0ae9d2  movb RL1,0xcbc6
0ae9d6  cmpb RL1,0x44e
0ae9da  jmpr cc_ULE,0x0ae9de
0ae9dc  LAB_0ae9dc: bclr 0xfd2c.0x5
0ae9de  LAB_0ae9de: jnb 0xfd2a.0xf,0x0aea12
0ae9e2  movb RL1,0xcbc6
0ae9e6  cmpb RL1,0x44e
0ae9ea  jmpr cc_NC,0x0aea12
0ae9ec  mov r12,#0x31db
0ae9f0  mov r13,#0x1d
0ae9f4  calls 0x0a3168
0ae9f8  cmpb RL4,0xcb35
0ae9fc  jmpr cc_ULE,0x0aea12
0ae9fe  movb RL1,0xc74c
0aea02  jmpr cc_NE,0x0aea12
0aea04  movb RL2,0xc74b
0aea08  jmpr cc_NE,0x0aea12
0aea0a  movb RL3,0x33c
0aea0e  movb 0xc74b,RL3
0aea12  LAB_0aea12: mov r12,#0x31db
0aea16  mov r13,#0x1d
0aea1a  calls 0x0a3168
0aea1e  cmpb RL4,0xcb35
0aea22  jmpr cc_UGT,0x0aea2e
0aea24  movb RL1,0xcbc6
0aea28  cmpb RL1,0x44e
0aea2c  jmpr cc_ULE,0x0aea3e
0aea2e  LAB_0aea2e: movb RL1,0xc74c
0aea32  jmpr cc_EQ,0x0aea3e
0aea34  movb RL2,0xc74b
0aea38  jmpr cc_NE,0x0aea3e
0aea3a  mov 0xd0fc,0xff1c
0aea3e  LAB_0aea3e: mov r12,0xd0fc
0aea42  jmpr cc_NE,0x0aea56
0aea44  jnb 0xfd2a.0xf,0x0aea56
0aea48  bclr 0xfd2a.0xf
0aea4a  bset 0xfd2c.0x1
0aea4c  mov r13,0x732
0aea50  mov 0xd100,r13
0aea54  bset 0xfd2c.0x5
0aea56  LAB_0aea56: movb RL1,0xcbc6
0aea5a  cmpb RL1,0x44e
0aea5e  jmpr cc_ULE,0x0aea76
0aea60  jnb 0xfd2a.0xf,0x0aea76
0aea64  mov 0xd0fc,0xff1c
0aea68  bclr 0xfd2a.0xf
0aea6a  bset 0xfd2c.0x1
0aea6c  mov r12,0x732
0aea70  mov 0xd100,r12
0aea74  bset 0xfd2c.0x5
0aea76  LAB_0aea76: mov r12,0xd100
0aea7a  jmpr cc_NE,0x0aea88
0aea7c  mov r13,0xd0fc
0aea80  jmpr cc_NE,0x0aea88
0aea82  jb 0xfd2c.0x5,0x0aea88
0aea86  bclr 0xfd2c.0x3
0aea88  LAB_0aea88: movb RL1,0xcbba
0aea8c  cmpb RL1,#0x1
0aea8e  jmpr cc_EQ,0x0aea96
0aea90  cmpb RL1,#0x3
0aea92  jmpa cc_NE,0x0aeb16
0aea96  LAB_0aea96: movb RL1,0xcbc6
0aea9a  cmpb RL1,#0x14
0aea9e  jmpr cc_NC,0x0aeab6
0aeaa0  movb RL2,0xcb35
0aeaa4  cmpb RL2,#0xf2
0aeaa8  jmpr cc_ULE,0x0aeab6
0aeaaa  mov r12,0xd180
0aeaae  cmp r12,#0x1b
0aeab2  jmpr cc_SGE,0x0aeab6
0aeab4  bset 0xfd9a.0x9
0aeab6  LAB_0aeab6: movb RL1,0xcbc6
0aeaba  cmpb RL1,#0x19
0aeabe  jmpr cc_UGT,0x0aead4
0aeac0  movb RL2,0xcb35
0aeac4  cmpb RL2,#0xea
0aeac8  jmpr cc_C,0x0aead4
0aeaca  mov r12,0xd180
0aeace  cmp r12,#0x29
0aead2  jmpr cc_SLE,0x0aead6
0aead4  LAB_0aead4: bclr 0xfd9a.0x9
0aead6  LAB_0aead6: movb RL1,0xcb4f
0aeada  cmpb RL1,0x3b1
0aeade  jmpr cc_ULE,0x0aeb08
0aeae0  movb RL2,0xcbc6
0aeae4  cmpb RL2,0x43c
0aeae8  jmpr cc_NC,0x0aeb08
0aeaea  movb RL3,0xcb35
0aeaee  cmpb RL3,0x2bd
0aeaf2  jmpr cc_ULE,0x0aeb08
0aeaf4  movb RL4,0xcada
0aeaf8  cmpb RL4,0x26b
0aeafc  jmpr cc_NC,0x0aeb08
0aeafe  jb 0xfd2a.0x8,0x0aeb08
0aeb02  bset 0xfd9a.0x6
0aeb04  jmpa cc_UC,0x0aeb94
0aeb08  LAB_0aeb08: movb RL1,0xcb4f
0aeb0c  cmpb RL1,0x3b2
0aeb10  jmpa cc_C,0x0aeb92
0aeb14  jmpr cc_UC,0x0aeb74
0aeb16  LAB_0aeb16: bclr 0xfd9a.0x9
0aeb18  movb RL1,0xcb4f
0aeb1c  cmpb RL1,0x3b1
0aeb20  jmpr cc_UGT,0x0aeb2c
0aeb22  movb RL2,0xc74d
0aeb26  cmpb RL2,0xdc
0aeb2a  jmpr cc_ULE,0x0aeb5c
0aeb2c  LAB_0aeb2c: movb RL1,0xcbc6
0aeb30  cmpb RL1,0x43c
0aeb34  jmpr cc_NC,0x0aeb5c
0aeb36  movb RL2,0xcb35
0aeb3a  cmpb RL2,0x2bd
0aeb3e  jmpr cc_ULE,0x0aeb5c
0aeb40  movb RL3,0xcada
0aeb44  cmpb RL3,0x26b
0aeb48  jmpr cc_NC,0x0aeb5c
0aeb4a  jb 0xfd9a.0x6,0x0aeb94
0aeb4e  bset 0xfd9a.0x6
0aeb50  bset 0xfd2a.0x9
0aeb52  movbz r12,0x32c
0aeb56  mov 0xf64c,r12
0aeb5a  jmpr cc_UC,0x0aeb94
0aeb5c  LAB_0aeb5c: jb 0xfd2a.0x9,0x0aeb94
0aeb60  movb RL1,0xcb4f
0aeb64  cmpb RL1,0x3b2
0aeb68  jmpr cc_C,0x0aeb92
0aeb6a  movb RL2,0xc74d
0aeb6e  cmpb RL2,0xdd
0aeb72  jmpr cc_C,0x0aeb92
0aeb74  LAB_0aeb74: movb RL1,0xcbc6
0aeb78  cmpb RL1,0x43d
0aeb7c  jmpr cc_UGT,0x0aeb92
0aeb7e  movb RL2,0xcb35
0aeb82  cmpb RL2,0x2be
0aeb86  jmpr cc_C,0x0aeb92
0aeb88  movb RL3,0xcada
0aeb8c  cmpb RL3,0x26c
0aeb90  jmpr cc_ULE,0x0aeb94
0aeb92  LAB_0aeb92: bclr 0xfd9a.0x6
0aeb94  LAB_0aeb94: jnb 0xfd9a.0x0,0x0aebd0
0aeb98  jb 0xfd2c.0x6,0x0aebd0
0aeb9c  mov r12,#0x8bac
0aeba0  movbz r13,0xcada
0aeba4  mov r14,0xd706
0aeba8  calls 0x0a3c84
0aebac  cmp r4,0xd10e
0aebb0  jmpr cc_NC,0x0aebcc
0aebb2  movb RL1,0x2db
0aebb6  jmpr cc_EQ,0x0aebc6
0aebb8  mov r12,0xf65a
0aebbc  jmpr cc_NE,0x0aebd0
0aebbe  movbz r13,RL1
0aebc0  mov 0xf65a,r13
0aebc4  jmpr cc_UC,0x0aebd0
0aebc6  LAB_0aebc6: calls 0x0aeeb2
0aebca  jmpr cc_UC,0x0aebd0
0aebcc  LAB_0aebcc: mov 0xf65a,0xff1c
0aebd0  LAB_0aebd0: jb 0xfd74.0xc,0x0aebd8
0aebd4  jmpa cc_UC,0x0aecf8
0aebd8  LAB_0aebd8: jb 0xfd2a.0xd,0x0aebe0
0aebdc  jb 0xfd8a.0xb,0x0aec34
0aebe0  LAB_0aebe0: movb RL1,0xc741
0aebe4  cmpb RL1,#0x2
0aebe6  jmpa cc_EQ,0x0aec34
0aebea  jnb 0xfdc2.0xd,0x0aec34
0aebee  jnb 0xfd2a.0xb,0x0aebfa
0aebf2  movb RL2,0xc742
0aebf6  cmpb RL2,#0x3
0aebf8  jmpr cc_EQ,0x0aec34
0aebfa  LAB_0aebfa: jnb 0xfd2a.0xc,0x0aec06
0aebfe  movb RL1,0xc743
0aec02  cmpb RL1,#0x3
0aec04  jmpr cc_EQ,0x0aec34
0aec06  LAB_0aec06: jb 0xfd9a.0x0,0x0aec14
0aec0a  movb RL1,0xcada
0aec0e  cmpb RL1,0x26a
0aec12  jmpr cc_NC,0x0aec34
0aec14  LAB_0aec14: jb 0xfd9a.0xd,0x0aec34
0aec18  jb 0xfd9a.0x8,0x0aec34
0aec1c  jb 0xfda0.0x4,0x0aec34
0aec20  jb 0xfd9e.0x7,0x0aec34
0aec24  jb 0xfd9a.0x4,0x0aec34
0aec28  jb 0xfd9a.0x2,0x0aec34
0aec2c  jb 0xfd9a.0x3,0x0aec34
0aec30  jnb 0xfd2a.0x4,0x0aec3c
0aec34  LAB_0aec34: movb RL1,#0x3
0aec36  movb 0xc740,RL1
0aec3a  jmpr cc_UC,0x0aec88
0aec3c  LAB_0aec3c: jnb 0xfd2a.0xb,0x0aec48
0aec40  movb RL1,0xc742
0aec44  cmpb RL1,#0x2
0aec46  jmpr cc_EQ,0x0aec54
0aec48  LAB_0aec48: jnb 0xfd2a.0xc,0x0aec5c
0aec4c  movb RL1,0xc743
0aec50  cmpb RL1,#0x2
0aec52  jmpr cc_NE,0x0aec5c
0aec54  LAB_0aec54: movb RL1,#0x2
0aec56  movb 0xc740,RL1
0aec5a  jmpr cc_UC,0x0aec88
0aec5c  LAB_0aec5c: jb 0xfd32.0x9,0x0aec7c
0aec60  jb 0xfdbe.0x2,0x0aec7c
0aec64  jnb 0xfd2a.0xb,0x0aec70
0aec68  movb RL1,0xc742
0aec6c  cmpb RL1,#0x1
0aec6e  jmpr cc_EQ,0x0aec7c
0aec70  LAB_0aec70: jnb 0xfd2a.0xc,0x0aec84
0aec74  movb RL1,0xc743
0aec78  cmpb RL1,#0x1
0aec7a  jmpr cc_NE,0x0aec84
0aec7c  LAB_0aec7c: movb RL1,#0x1
0aec7e  movb 0xc740,RL1
0aec82  jmpr cc_UC,0x0aec88
0aec84  LAB_0aec84: movb 0xc740,0xff1c
0aec88  LAB_0aec88: jb 0xfd9a.0x7,0x0aec98
0aec8c  jb 0xfd2a.0xe,0x0aec98
0aec90  jb 0xfd2a.0xf,0x0aec98
0aec94  jnb 0xfd9a.0x9,0x0aecb2
0aec98  LAB_0aec98: mov r12,0xd14a
0aec9c  cmp r12,0x8e0
0aeca0  jmpr cc_SLE,0x0aecb2
0aeca2  bset 0xfd2a.0xb
0aeca4  mov r13,0xf64e
0aeca8  jmpr cc_NE,0x0aecb2
0aecaa  movbz r14,0x311
0aecae  mov 0xf64e,r14
0aecb2  LAB_0aecb2: movb RL1,0x11c
0aecb6  movb 0xc742,RL1
0aecba  jnb 0xfd9a.0x6,0x0aecd8
0aecbe  mov r12,0xd14a
0aecc2  cmp r12,0x8e2
0aecc6  jmpr cc_SLE,0x0aecd8
0aecc8  bset 0xfd2a.0xc
0aecca  mov r13,0xf650
0aecce  jmpr cc_NE,0x0aecd8
0aecd0  movbz r14,0x312
0aecd4  mov 0xf650,r14
0aecd8  LAB_0aecd8: movb RL1,0x11d
0aecdc  movb 0xc743,RL1
0aece0  movb RL2,0xc741
0aece4  cmpb RL2,#0x1
0aece6  jmpr cc_NE,0x0aecf6
0aece8  movb RL3,0xc740
0aecec  jmpr cc_EQ,0x0aecf2
0aecee  cmpb RL3,#0x1
0aecf0  jmpr cc_NE,0x0aecf6
0aecf2  LAB_0aecf2: bset 0xfd9a.0x0
0aecf4  jmpr cc_UC,0x0aecf8
0aecf6  LAB_0aecf6: bclr 0xfd9a.0x0
0aecf8  LAB_0aecf8: jnb 0xfd9a.0xc,0x0aed4e
0aecfc  jb 0xfdbe.0x1,0x0aed4e
0aed00  jb 0xfdbe.0x0,0x0aed4e
0aed04  jb 0xfd9a.0x3,0x0aed4e
0aed08  jb 0xfd9a.0x2,0x0aed4e
0aed0c  jb 0xfd9a.0x8,0x0aed4e
0aed10  jb 0xfd9a.0x4,0x0aed4e
0aed14  jb 0xfd2a.0x4,0x0aed4e
0aed18  jb 0xfd9a.0x9,0x0aed4e
0aed1c  jb 0xfd9a.0x7,0x0aed4e
0aed20  jb 0xfd9a.0x6,0x0aed4e
0aed24  jb 0xfd2c.0x6,0x0aed4e
0aed28  jb 0xfd2a.0xe,0x0aed4e
0aed2c  jb 0xfd2a.0xf,0x0aed4e
0aed30  jb 0xfd2a.0xa,0x0aed4e
0aed34  jb 0xfd9a.0x0,0x0aed42
0aed38  movb RL1,0xcada
0aed3c  cmpb RL1,0x26a
0aed40  jmpr cc_NC,0x0aed4e
0aed42  LAB_0aed42: jb 0xfd9a.0x0,0x0aed4a
0aed46  jb 0xfd30.0x2,0x0aed4e
0aed4a  LAB_0aed4a: bset 0xfd2a.0x3
0aed4c  jmpr cc_UC,0x0aed50
0aed4e  LAB_0aed4e: bclr 0xfd2a.0x3
0aed50  LAB_0aed50: jb 0xfd30.0x2,0x0aeddc
0aed54  jnb 0xfd2a.0x3,0x0aedc0
0aed58  jb 0xfd74.0xc,0x0aedf0
0aed5c  movb RL1,0xc741
0aed60  cmpb RL1,#0x1
0aed62  jmpr cc_NE,0x0aed98
0aed64  jb 0xfd9a.0xb,0x0aedf0
0aed68  jb 0xfd9a.0x0,0x0aedf0
0aed6c  jb 0xfd9a.0xa,0x0aedf0
0aed70  movb RL2,0x336
0aed74  jmpr cc_EQ,0x0aed80
0aed76  movbz r12,RL2
0aed78  mov 0xf5fa,r12
0aed7c  bset 0xfd9a.0xa
0aed7e  jmpr cc_UC,0x0aed86
0aed80  LAB_0aed80: mov r12,#0x1
0aed82  calls 0x0aefc6
0aed86  LAB_0aed86: movb RL1,0x2e4
0aed8a  jmpr cc_EQ,0x0aed94
0aed8c  movbz r12,RL1
0aed8e  mov 0xf5fe,r12
0aed92  jmpr cc_UC,0x0aedf0
0aed94  LAB_0aed94: bset 0xfd2a.0x5
0aed96  jmpr cc_UC,0x0aedf0
0aed98  LAB_0aed98: jb 0xfd9a.0xb,0x0aedb0
0aed9c  jnb 0xfd9a.0x0,0x0aedb0
0aeda0  movb RL1,0x335
0aeda4  jmpr cc_EQ,0x0aedd4
0aeda6  movbz r12,RL1
0aeda8  mov 0xf5fc,r12
0aedac  bset 0xfd9a.0xb
0aedae  jmpr cc_UC,0x0aedf0
0aedb0  LAB_0aedb0: jnb 0xfd9a.0xa,0x0aedf0
0aedb4  mov 0xf5fa,0xff1c
0aedb8  bclr 0xfd9a.0xa
0aedba  mov 0xf5fe,0xff1c
0aedbe  jmpr cc_UC,0x0aedf0
0aedc0  LAB_0aedc0: jb 0xfd74.0xc,0x0aedf0
0aedc4  mov 0xf5fa,0xff1c
0aedc8  bclr 0xfd9a.0xa
0aedca  mov 0xf5fc,0xff1c
0aedce  bclr 0xfd9a.0xb
0aedd0  mov 0xf5fe,0xff1c
0aedd4  LAB_0aedd4: mov r12,#0x0
0aedd6  calls 0x0aefc6
0aedda  jmpr cc_UC,0x0aedf0
0aeddc  LAB_0aeddc: mov 0xf5fa,0xff1c
0aede0  bclr 0xfd9a.0xa
0aede2  mov 0xf5fc,0xff1c
0aede6  bclr 0xfd9a.0xb
0aede8  mov 0xf5fe,0xff1c
0aedec  bmov 0xfd2a.0x5,0xfd9a.0x0
0aedf0  LAB_0aedf0: bclr 0xfd2a.0xa
0aedf2  mov r12,#0x0
0aedf4  mov r13,#0x0
0aedf6  mov r14,#0x7
0aedf8  calls 0x0ae07a
0aedfc  mov 0xd0f6,r4
0aee00  mov 0xd0f8,r5
0aee04  and r4,0xd34a
0aee08  and r5,0xd34c
0aee0c  or r4,r5
0aee0e  jmpr cc_EQ,0x0aee56
0aee10  caseD_19: movbz r12,0x97eb
0aee14  and r12,0xfdbe
0aee18  jmpr cc_EQ,0x0aee48
0aee1a  mov r12,#0x0
0aee1c  mov r13,#0x0
0aee1e  mov r14,#0x7
0aee20  calls 0x0ae07a
0aee24  mov 0xd0f6,r4
0aee28  mov 0xd0f8,r5
0aee2c  and r4,0xd34e
0aee30  and r5,0xd350
0aee34  or r4,r5
0aee36  jmpr cc_EQ,0x0aee40
0aee38  mov r12,#0x1
0aee3a  calls 0x0aefc6
0aee3e  jmpr cc_UC,0x0aee56
0aee40  LAB_0aee40: mov r12,#0x0
0aee42  calls 0x0aefc6
0aee46  jmpr cc_UC,0x0aee56
0aee48  LAB_0aee48: movb 0xd0cd,0xff1c
0aee4c  movb RL1,#0x3
0aee4e  movb 0xd0ce,RL1
0aee52  calls 0x0ae094
0aee56  LAB_0aee56: bmov 0xfd2a.0xd,0xfd8a.0xb
0aee5a  movb RL1,0xf5fa
0aee5e  movb 0xc746,RL1
0aee62  movb RL2,0xf5fc
0aee66  movb 0xc747,RL2
0aee6a  movb RL3,0xf5fe
0aee6e  movb 0xc748,RL3
0aee72  add r0,#0x4
0aee74  rets
*/
