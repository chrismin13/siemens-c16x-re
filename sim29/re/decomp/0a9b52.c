// evap_sm_10ms @ 0a9b52  (2136 bytes)

/* 10 ms (task 0x31 0d2980, 2136B): main 8-state EVAP canister purge SM (0xE0E9=0..7, substate
   0xE0EA); calls 0a9284 every 20 ms, looks up max air frac 0xC9FC (12x12 u16 0xFC2F4) & min frac
   0xFC534, coordinates vapor learning & purge ramp */

void evap_sm_10ms(void)

{
  short sVar1;
  ushort uVar2;
  undefined2 uVar3;
  ushort uVar4;
  ushort uVar5;
  undefined1 uVar6;
  char cVar7;
  undefined1 uVar8;
  undefined2 uVar9;
  
  uVar2 = v_evap_flags_fd2a;
  if ((uVar2 & 4) != 0) {
    evap_cond_arbitrate_20ms();
  }
  uVar2 = v_evap_flags_fd2a;
  uVar4 = v_evap_flags_fd2a;
  v_evap_flags_fd2a = uVar4 & 0xfffb | ((uVar2 & 4) >> 2 ^ 1) << 2;
  uVar8 = v_rpm_u8;
  uVar6 = v_air_charge._1_1_;
  uVar9 = lib_map2d_u16_x8y8(0x5e2e,uVar8,uVar6);
  v_evap_max_air_frac = uVar9;
  if (DAT_0f227e == '\0') {
    uVar9 = DAT_00ce74;
    DAT_00c9f8 = uVar9;
    uVar9 = DAT_00d0fc;
    DAT_00ca10 = uVar9;
  }
  else {
    uVar9 = DAT_00ce74;
    DAT_00c9f8 = uVar9;
    uVar9 = DAT_00d0fc;
    DAT_00ca10 = uVar9;
  }
  uVar6 = v_evap_sm_state;
  switch(uVar6) {
  case 0:
    uVar2 = v_fan_evap_flags_fd28;
    if ((uVar2 & 8) != 0) {
      v_evap_sm_state = 1;
    }
    break;
  case 1:
    cVar7 = v_evap_cond_mode;
    if ((cVar7 == '\x01') || (uVar2 = v_evap_flags_fd2a, (uVar2 & 0x8000) == 0)) {
      uVar2 = v_evap_flags_fd2a;
      if ((uVar2 & 0x100) != 0) {
        v_evap_sm_sub = 0;
      }
    }
    else {
      cVar7 = v_evap_cond_mode;
      if (cVar7 == '\x02') {
        v_evap_sm_state = 2;
        v_evap_sm_sub = 2;
        uVar2 = v_evap_flags_fd2a;
        v_evap_flags_fd2a = uVar2 & 0xfeff;
      }
      else {
        cVar7 = DAT_00e0eb;
        if (cVar7 == '\x02') {
          v_evap_sm_state = 5;
          v_evap_sm_sub = 0;
          uVar9 = v_evap_vapor_saved;
          v_evap_vapor_raw = uVar9;
          v_evap_vapor_conc = uVar9;
          uVar9 = DAT_00ca02;
          v_evap_air_frac = uVar9;
          DAT_00e0eb = 0;
          uVar2 = v_fan_evap_flags_fd28;
          v_fan_evap_flags_fd28 = uVar2 | 0x2000;
          if (DAT_0f227b != '\0') {
            uVar2 = v_evap_flags_fd2a;
            v_evap_flags_fd2a = uVar2 | 0x800;
            uVar9 = v_evap_vapor_conc;
            lib_axis_set_a_u16(0xf40,0x3d,uVar9);
            uVar9 = lib_split1d_u16(0x3028,0x3d);
            v_evap_vapor_gain = uVar9;
          }
        }
        else {
          uVar2 = v_evap_off_tmr;
          if ((uVar2 < c_evap_relearn_win) &&
             ((cVar7 = v_evap_cond_mode, cVar7 == '\x04' || (cVar7 == '\x03')))) {
            uVar2 = v_evap_flags_fd2a;
            if ((uVar2 & 0x200) == 0) {
              v_evap_sm_state = 4;
              evap_vapor_adapt_init();
            }
            else {
              v_evap_sm_state = 7;
              uVar2 = v_evap_flags_fd2a;
              v_evap_flags_fd2a = uVar2 | 0x40;
            }
            v_evap_sm_sub = 0;
          }
          else {
            cVar7 = v_evap_cond_mode;
            if (cVar7 == '\x03') {
              uVar2 = v_evap_flags_fd2a;
              if ((uVar2 & 0x200) == 0) {
                v_evap_sm_state = 3;
                cVar7 = DAT_00e0eb;
                if (cVar7 == '\x01') {
                  uVar9 = v_evap_vapor_saved;
                  v_evap_vapor_raw = uVar9;
                  v_evap_vapor_conc = uVar9;
                  uVar9 = DAT_00ca22;
                  DAT_00ca20 = uVar9;
                  uVar9 = DAT_00ca02;
                  v_evap_air_frac = uVar9;
                  uVar9 = DAT_00ca06;
                  DAT_00ca04 = uVar9;
                  DAT_00e0eb = 0;
                  uVar2 = v_fan_evap_flags_fd28;
                  v_fan_evap_flags_fd28 = uVar2 | 0x8000;
                }
                else {
                  evap_vapor_adapt_init();
                }
              }
              else {
                v_evap_sm_state = 7;
                uVar2 = v_evap_flags_fd2a;
                v_evap_flags_fd2a = uVar2 & 0xffbf;
              }
              v_evap_sm_sub = 0;
            }
            else {
              v_evap_sm_state = 2;
              v_evap_sm_sub = 2;
              uVar2 = v_evap_flags_fd2a;
              v_evap_flags_fd2a = uVar2 & 0xfeff;
            }
          }
        }
      }
    }
    break;
  case 2:
    cVar7 = v_evap_cond_mode;
    if ((cVar7 == '\x01') || (uVar2 = v_evap_flags_fd2a, (uVar2 & 0x8000) == 0)) {
      v_evap_sm_state = 1;
      v_evap_sm_sub = 1;
      uVar2 = v_evap_flags_fd2a;
      v_evap_flags_fd2a = uVar2 & 0xfeff;
      uVar2 = v_evap_flags_fd2a;
      v_evap_flags_fd2a = uVar2 & 0xfffe;
    }
    else {
      cVar7 = v_evap_cond_mode;
      if (cVar7 == '\x02') {
        uVar2 = v_evap_flags_fd2a;
        if ((uVar2 & 0x100) != 0) {
          v_evap_sm_sub = 0;
        }
      }
      else {
        cVar7 = DAT_00e0eb;
        if (cVar7 == '\x02') {
          v_evap_sm_state = 5;
          v_evap_sm_sub = 0;
          uVar9 = v_evap_vapor_saved;
          v_evap_vapor_raw = uVar9;
          v_evap_vapor_conc = uVar9;
          uVar9 = DAT_00ca02;
          v_evap_air_frac = uVar9;
          DAT_00e0eb = 0;
          uVar2 = v_fan_evap_flags_fd28;
          v_fan_evap_flags_fd28 = uVar2 | 0x2000;
          uVar2 = v_evap_flags_fd2a;
          v_evap_flags_fd2a = uVar2 & 0xfffe;
        }
        else {
          uVar2 = v_evap_off_tmr;
          if ((uVar2 < c_evap_relearn_win) &&
             ((cVar7 = v_evap_cond_mode, cVar7 == '\x04' || (cVar7 == '\x03')))) {
            v_evap_sm_state = 7;
            v_evap_sm_sub = 0;
            uVar2 = v_evap_flags_fd2a;
            v_evap_flags_fd2a = uVar2 & 0xfffe;
            uVar2 = v_evap_flags_fd2a;
            v_evap_flags_fd2a = uVar2 | 0x200;
            uVar2 = v_evap_flags_fd2a;
            v_evap_flags_fd2a = uVar2 | 0x40;
          }
          else {
            cVar7 = v_evap_cond_mode;
            if (cVar7 == '\x03') {
              cVar7 = DAT_00e0eb;
              if (cVar7 == '\x01') {
                v_evap_sm_state = 3;
                uVar9 = v_evap_vapor_saved;
                v_evap_vapor_raw = uVar9;
                v_evap_vapor_conc = uVar9;
                uVar9 = DAT_00ca22;
                DAT_00ca20 = uVar9;
                uVar9 = DAT_00ca02;
                v_evap_air_frac = uVar9;
                uVar9 = DAT_00ca06;
                DAT_00ca04 = uVar9;
                DAT_00e0eb = 0;
                uVar2 = v_fan_evap_flags_fd28;
                v_fan_evap_flags_fd28 = uVar2 | 0x8000;
              }
              else {
                v_evap_sm_state = 7;
                uVar2 = v_evap_flags_fd2a;
                v_evap_flags_fd2a = uVar2 | 0x200;
                uVar2 = v_evap_flags_fd2a;
                v_evap_flags_fd2a = uVar2 & 0xffbf;
              }
              v_evap_sm_sub = 0;
              uVar2 = v_evap_flags_fd2a;
              v_evap_flags_fd2a = uVar2 & 0xfffe;
            }
            else {
              uVar2 = v_evap_flags_fd2a;
              if ((uVar2 & 0x100) != 0) {
                v_evap_sm_sub = 0;
              }
            }
          }
        }
      }
    }
    break;
  case 3:
    cVar7 = v_evap_cond_mode;
    if (cVar7 == '\x01') {
      v_evap_sm_state = 1;
      v_evap_sm_sub = 3;
      uVar2 = v_evap_flags_fd2a;
      v_evap_flags_fd2a = uVar2 & 0xfeff;
      DAT_00e0eb = 1;
      DAT_00f81e = DAT_0f1e20;
      evap_vapor_save_a();
    }
    else {
      cVar7 = v_evap_cond_mode;
      if (((cVar7 == '\0') || (cVar7 == '\x02')) || (uVar2 = v_evap_flags_fd2a, (uVar2 & 0x80) != 0)
         ) {
        v_evap_sm_state = 2;
        v_evap_sm_sub = 4;
        uVar2 = v_evap_flags_fd2a;
        v_evap_flags_fd2a = uVar2 & 0xfeff;
        uVar2 = v_evap_flags_fd2a;
        if ((uVar2 & 0x80) == 0) {
          DAT_00e0eb = 1;
          DAT_00f81e = DAT_0f1e20;
        }
        uVar2 = v_evap_flags_fd2a;
        v_evap_flags_fd2a = uVar2 & 0xff7f;
        evap_vapor_save_a();
      }
      else {
        uVar2 = v_evap_flags_fd2a;
        if ((uVar2 & 0x8000) == 0) {
          v_evap_sm_state = 6;
          uVar2 = v_fan_evap_flags_fd28;
          v_fan_evap_flags_fd28 = uVar2 | 0x4000;
          evap_vapor_save_a();
          uVar9 = v_evap_vapor_conc;
          DAT_00c9f2 = uVar9;
        }
        else {
          uVar4 = DAT_00ca0c;
          uVar2 = v_evap_max_fuel_flow;
          if ((uVar2 <= uVar4) || (uVar2 = v_evap_flags_fd2a, (uVar2 & 0x20) != 0)) {
            uVar2 = v_evap_flags_fd2a;
            if (((uVar2 & 8) == 0) && (uVar2 = v_evap_flags_fd2a, (uVar2 & 0x20) != 0)) {
              v_evap_sm_state = 2;
              v_evap_sm_sub = 4;
              uVar2 = v_evap_flags_fd2a;
              v_evap_flags_fd2a = uVar2 & 0xfeff;
              evap_vapor_save_a();
            }
            else {
              v_evap_sm_state = 5;
              evap_vapor_save_a();
              uVar2 = v_evap_flags_fd2a;
              v_evap_flags_fd2a = uVar2 | 2;
              uVar9 = DAT_00c9f6;
              DAT_00c9fe = uVar9;
              DAT_00c9f6 = 0;
              uVar2 = v_evap_flags_fd2a;
              v_evap_flags_fd2a = uVar2 | 8;
              DAT_00f836 = DAT_0f1e44;
              uVar2 = v_evap_flags_fd2a;
              v_evap_flags_fd2a = uVar2 | 0x800;
              uVar9 = v_evap_vapor_conc;
              lib_axis_set_a_u16(0xf40,0x3d,uVar9);
              uVar9 = lib_split1d_u16(0x3028,0x3d);
              v_evap_vapor_gain = uVar9;
              uVar2 = v_fan_evap_flags_fd28;
              v_fan_evap_flags_fd28 = uVar2 | 0x2000;
              evap_timeshare_dur_calc();
              obd_inh_stub_a();
            }
          }
        }
      }
    }
    break;
  case 4:
    cVar7 = v_evap_cond_mode;
    if (cVar7 == '\x01') {
      v_evap_sm_state = 1;
      v_evap_sm_sub = 5;
      uVar2 = v_evap_flags_fd2a;
      v_evap_flags_fd2a = uVar2 & 0xfeff;
      uVar2 = v_fan_evap_flags_fd28;
      v_fan_evap_flags_fd28 = uVar2 & 0x7fff;
      uVar4 = v_evap_max_air_frac;
      uVar2 = v_evap_air_frac;
      if (uVar4 < uVar2) {
        uVar9 = v_evap_max_air_frac;
        v_evap_air_frac = uVar9;
      }
    }
    else {
      cVar7 = v_evap_cond_mode;
      if (((cVar7 == '\0') || (cVar7 == '\x02')) || (uVar2 = v_evap_flags_fd2a, (uVar2 & 0x80) != 0)
         ) {
        v_evap_sm_state = 2;
        v_evap_sm_sub = 6;
        uVar2 = v_evap_flags_fd2a;
        v_evap_flags_fd2a = uVar2 & 0xfeff;
        uVar2 = v_evap_flags_fd2a;
        v_evap_flags_fd2a = uVar2 & 0xff7f;
        uVar2 = v_fan_evap_flags_fd28;
        v_fan_evap_flags_fd28 = uVar2 & 0x7fff;
        uVar4 = v_evap_max_air_frac;
        uVar2 = v_evap_air_frac;
        if (uVar4 < uVar2) {
          uVar9 = v_evap_max_air_frac;
          v_evap_air_frac = uVar9;
        }
      }
      else {
        uVar2 = v_evap_flags_fd2a;
        if ((uVar2 & 0x8000) == 0) {
          v_evap_sm_state = 6;
          uVar2 = v_fan_evap_flags_fd28;
          v_fan_evap_flags_fd28 = uVar2 | 0x4000;
          uVar2 = v_fan_evap_flags_fd28;
          v_fan_evap_flags_fd28 = uVar2 & 0x7fff;
          uVar9 = v_evap_vapor_conc;
          DAT_00c9f2 = uVar9;
          uVar4 = v_evap_max_air_frac;
          uVar2 = v_evap_air_frac;
          if (uVar4 < uVar2) {
            uVar9 = v_evap_max_air_frac;
            v_evap_air_frac = uVar9;
          }
        }
        else {
          uVar2 = v_evap_air_frac;
          uVar4 = v_evap_max_air_frac;
          if ((uVar2 < uVar4) && (uVar4 = DAT_00ca00, uVar2 < uVar4)) {
            uVar4 = DAT_00ca0c;
            uVar2 = v_evap_max_fuel_flow;
            if (uVar4 < uVar2) break;
          }
          v_evap_sm_state = 5;
          uVar2 = v_fan_evap_flags_fd28;
          v_fan_evap_flags_fd28 = uVar2 & 0x7fff;
          uVar2 = v_fan_evap_flags_fd28;
          v_fan_evap_flags_fd28 = uVar2 | 0x2000;
          uVar2 = v_evap_flags_fd2a;
          v_evap_flags_fd2a = uVar2 | 0x800;
          uVar9 = v_evap_vapor_conc;
          lib_axis_set_a_u16(0xf40,0x3d,uVar9);
          uVar9 = lib_split1d_u16(0x3028,0x3d);
          v_evap_vapor_gain = uVar9;
          evap_timeshare_dur_calc();
          evap_biquad_init_vapor();
          obd_inh_stub_a();
        }
      }
    }
    break;
  case 5:
    cVar7 = v_evap_cond_mode;
    if (cVar7 == '\x01') {
      v_evap_sm_state = 1;
      v_evap_sm_sub = 7;
      uVar2 = v_evap_flags_fd2a;
      v_evap_flags_fd2a = uVar2 & 0xfeff;
      DAT_00e0eb = 2;
      DAT_00f81e = c_evap_sm_tmr_a;
      evap_vapor_save_b();
    }
    else {
      cVar7 = v_evap_cond_mode;
      if ((cVar7 == '\x02') || (uVar2 = v_evap_flags_fd2a, (uVar2 & 0x80) != 0)) {
        v_evap_sm_state = 2;
        v_evap_sm_sub = 8;
        uVar2 = v_evap_flags_fd2a;
        v_evap_flags_fd2a = uVar2 & 0xfeff;
        uVar2 = v_evap_flags_fd2a;
        if ((uVar2 & 0x80) == 0) {
          DAT_00e0eb = 2;
          DAT_00f81e = c_evap_sm_tmr_a;
        }
        uVar2 = v_evap_flags_fd2a;
        v_evap_flags_fd2a = uVar2 & 0xff7f;
        evap_vapor_save_b();
      }
      else {
        uVar2 = v_evap_flags_fd2a;
        if ((uVar2 & 0x8000) == 0) {
          v_evap_sm_state = 6;
          uVar2 = v_fan_evap_flags_fd28;
          v_fan_evap_flags_fd28 = uVar2 | 0x4000;
          uVar9 = v_evap_vapor_conc;
          DAT_00c9f2 = uVar9;
          evap_vapor_save_b();
        }
      }
    }
    break;
  case 6:
    cVar7 = v_evap_cond_mode;
    if (((cVar7 == '\x01') || (cVar7 == '\x02')) || (uVar2 = v_evap_flags_fd2a, (uVar2 & 0x10) != 0)
       ) {
      v_evap_sm_state = 1;
      uVar2 = v_fan_evap_flags_fd28;
      v_fan_evap_flags_fd28 = uVar2 & 0xbfff;
      uVar2 = v_evap_flags_fd2a;
      if ((uVar2 & 0x10) == 0) {
        v_evap_sm_sub = 9;
        uVar2 = v_evap_flags_fd2a;
        v_evap_flags_fd2a = uVar2 & 0xfeff;
      }
    }
    break;
  case 7:
    cVar7 = v_evap_cond_mode;
    if ((cVar7 == '\x01') || (uVar2 = v_evap_flags_fd2a, (uVar2 & 0x8000) == 0)) {
      v_evap_sm_state = 1;
      v_evap_sm_sub = 10;
      uVar2 = v_evap_flags_fd2a;
      v_evap_flags_fd2a = uVar2 & 0xfeff;
    }
    else {
      cVar7 = v_evap_cond_mode;
      if ((cVar7 == '\0') || (cVar7 == '\x02')) {
        v_evap_sm_state = 2;
        v_evap_sm_sub = 0xb;
        uVar2 = v_evap_flags_fd2a;
        v_evap_flags_fd2a = uVar2 & 0xfeff;
      }
      else {
        uVar2 = v_evap_flags_fd2a;
        if ((uVar2 & 0x200) == 0) {
          uVar2 = v_evap_flags_fd2a;
          if ((uVar2 & 0x40) == 0) {
            v_evap_sm_state = 3;
          }
          else {
            v_evap_sm_state = 4;
          }
          evap_vapor_adapt_init();
        }
      }
    }
    break;
  default:
    v_evap_sm_state = 2;
    v_evap_sm_sub = 0;
    DAT_00e0eb = 0;
    uVar2 = v_evap_flags_fd2a;
    v_evap_flags_fd2a = uVar2 | 0x100;
  }
  cVar7 = v_evap_sm_sub;
  if (cVar7 == '\0') {
    uVar6 = v_evap_sm_state;
    switch(uVar6) {
    case 0:
      break;
    case 1:
      v_evap_air_frac = 0;
      DAT_00ca0c = 0;
      DAT_00c9fa = 0;
      break;
    case 2:
      uVar6 = v_rpm_u8;
      lib_axis_set_a_u8((short)&DAT_0f1356,0x3d,uVar6);
      uVar6 = v_air_charge._1_1_;
      lib_axis_set_b_u8(0x10db,0x3d,uVar6);
      uVar9 = lib_split2d_u16(0x534,0x3f);
      v_evap_air_frac = uVar9;
      DAT_00ca0c = 0;
      DAT_00c9fa = 0;
      uVar2 = v_evap_flags_fd2a;
      v_evap_flags_fd2a = uVar2 | 1;
      break;
    case 3:
      evap_max_fuel_flow_calc();
      sVar1 = DAT_00c9f6;
      if (DAT_0f1b04 < sVar1) {
        uVar9 = v_evap_vapor_conc;
        DAT_00ca20 = uVar9;
        uVar9 = DAT_00c994;
        DAT_00ca04 = uVar9;
        uVar2 = v_evap_flags_fd2a;
        v_evap_flags_fd2a = uVar2 | 2;
        DAT_00c9fe = sVar1;
        DAT_00c9f6 = 0;
        uVar2 = v_evap_flags_fd2a;
        v_evap_flags_fd2a = uVar2 | 8;
      }
      uVar4 = DAT_00ca20;
      uVar2 = DAT_00ca04;
      uVar9 = v_air_cyl_flow;
      uVar9 = lib_mul_u16_shrn_sat((short)((uint)uVar4 * (uint)uVar2 >> 0x10),uVar9,7);
      DAT_00c9fa = uVar9;
      uVar2 = v_evap_flags_fd2a;
      if ((uVar2 & 8) == 0) {
        sVar1 = DAT_00ca2a;
        if (sVar1 == 0) {
          uVar2 = v_evap_flags_fd2a;
          v_evap_flags_fd2a = uVar2 | 0x20;
        }
        else {
          sVar1 = DAT_00ca2a;
          DAT_00ca2a = sVar1 + -1;
        }
      }
      else {
        uVar2 = v_evap_vapor_conc;
        uVar4 = DAT_00ca24;
        uVar5 = DAT_00ca24;
        if ((uVar2 == uVar5 || uVar2 < uVar4) || (uVar4 = DAT_00ca26, uVar4 <= uVar2)) {
          uVar9 = v_evap_vapor_conc;
          uVar9 = lib_sub_sat_u16(uVar9,c_evap_vap_step_lim);
          DAT_00ca24 = uVar9;
          uVar9 = v_evap_vapor_conc;
          uVar9 = lib_add_sat_u16(uVar9,c_evap_vap_step_lim);
          DAT_00ca26 = uVar9;
          uVar9 = v_air_cyl_flow;
          lib_axis_set_a_u16(0x1084,0x3d,uVar9);
          uVar9 = lib_split1d_u16(0xce6,0x3f);
          DAT_00ca2a = uVar9;
          uVar2 = v_evap_flags_fd2a;
          v_evap_flags_fd2a = uVar2 & 0xffdf;
        }
        else {
          sVar1 = DAT_00ca2a;
          if (sVar1 == 0) {
            uVar2 = v_evap_flags_fd2a;
            v_evap_flags_fd2a = uVar2 | 0x20;
          }
          else {
            sVar1 = DAT_00ca2a;
            DAT_00ca2a = sVar1 + -1;
          }
        }
      }
      break;
    case 4:
      evap_max_fuel_flow_calc();
      sVar1 = v_air_cyl_flow;
      if ((sVar1 == 0) || (sVar1 = v_evap_vapor_conc, sVar1 == 0)) {
        DAT_00ca00 = 0xffff;
      }
      else {
        uVar5 = v_air_cyl_flow;
        uVar2 = v_evap_vapor_conc;
        uVar4 = v_evap_max_fuel_flow;
        uVar9 = lib_div_u32_u16_rnd_sat
                          (uVar4 << 8,uVar4 >> 8,
                           (ushort)((uint)uVar5 * (uint)uVar2) >> 0xf |
                           (short)((uint)uVar5 * (uint)uVar2 >> 0x10) << 1);
        DAT_00ca00 = uVar9;
      }
      uVar9 = v_evap_flow_raw;
      uVar3 = v_evap_vapor_conc;
      uVar9 = lib_mul_u16_shr15_sat(uVar9,uVar3);
      DAT_00c9fa = uVar9;
      break;
    case 5:
      v_evap_off_tmr = 0;
      evap_max_fuel_flow_calc();
      sVar1 = v_air_cyl_flow;
      if ((sVar1 == 0) || (sVar1 = v_evap_vapor_conc, sVar1 == 0)) {
        v_evap_air_frac = 0xffff;
      }
      else {
        uVar5 = v_air_cyl_flow;
        uVar2 = v_evap_vapor_conc;
        uVar4 = v_evap_max_fuel_flow;
        uVar9 = lib_div_u32_u16_rnd_sat
                          (uVar4 << 8,uVar4 >> 8,
                           (ushort)((uint)uVar5 * (uint)uVar2) >> 0xf |
                           (short)((uint)uVar5 * (uint)uVar2 >> 0x10) << 1);
        v_evap_air_frac = uVar9;
      }
      uVar9 = v_evap_flow_raw;
      uVar3 = v_evap_vapor_conc;
      uVar9 = lib_mul_u16_shr15_sat(uVar9,uVar3);
      DAT_00c9fa = uVar9;
      break;
    case 6:
      uVar9 = v_evap_flow_raw;
      uVar3 = v_evap_vapor_conc;
      uVar9 = lib_mul_u16_shr15_sat(uVar9,uVar3);
      DAT_00c9fa = uVar9;
      break;
    case 7:
      DAT_00ca0c = 0;
      DAT_00c9fa = 0;
      sVar1 = v_evap_flow_raw;
      if ((sVar1 == 0) && (uVar2 = v_evap_flags_fd2a, (uVar2 & 0x200) != 0)) {
        uVar2 = v_evap_flags_fd2a;
        if ((uVar2 & 0x400) == 0) {
          uVar2 = v_evap_flags_fd2a;
          v_evap_flags_fd2a = uVar2 | 0x400;
          DAT_00f820 = c_evap_sm_tmr_b;
        }
      }
      else {
        uVar2 = v_evap_flags_fd2a;
        v_evap_flags_fd2a = uVar2 & 0xfbff;
      }
      break;
    default:
      v_evap_air_frac = 0;
      v_evap_vapor_conc = 0;
      DAT_00c9fa = 0;
    }
  }
  else {
    cVar7 = v_evap_sm_state;
    if ((cVar7 == '\x01') &&
       ((uVar2 = v_inj_cut_flags, (uVar2 & 0x20) != 0 ||
        (uVar2 = v_fan_evap_flags_fd28, (uVar2 & 0x40) != 0)))) {
      v_evap_air_frac = 0;
      uVar2 = v_evap_flags_fd2a;
      v_evap_flags_fd2a = uVar2 | 0x100;
    }
    uVar6 = v_evap_sm_sub;
    switch(uVar6) {
    case 1:
    case 2:
    case 10:
    case 0xb:
      DAT_00c9fa = 0;
      DAT_00ca0c = 0;
      break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
      uVar9 = v_evap_flow_raw;
      uVar3 = v_evap_vapor_saved;
      uVar9 = lib_mul_u16_shr15_sat(uVar9,uVar3);
      DAT_00c9fa = uVar9;
      DAT_00ca0c = 0;
      break;
    default:
      DAT_00ca0c = 0;
      DAT_00c9fa = 0;
    }
  }
  return;
}


/* ---- disassembly ----
0a9b52  mov [-r0],r9
0a9b54  jnb 0xfd2a.0x2,0x0a9b5c
0a9b58  calls 0x0a9284
0a9b5c  LAB_0a9b5c: bxor 0xfd2a.0x2,0xfd1e.0x0
0a9b60  mov r12,#0x5e2e
0a9b64  movbz r13,0xe2c0
0a9b68  movbz r14,0xd047
0a9b6c  calls 0x097e3e
0a9b70  mov 0xc9fc,r4
0a9b74  movb RL4,0x227e
0a9b78  cmpb RL4,#0x0
0a9b7a  jmpr cc_NE,0x0a9b8e
0a9b7c  mov r4,0xce74
0a9b80  mov 0xc9f8,r4
0a9b84  mov r5,0xd0fc
0a9b88  mov 0xca10,r5
0a9b8c  jmpr cc_UC,0x0a9b9e
0a9b8e  LAB_0a9b8e: mov r4,0xce74
0a9b92  mov 0xc9f8,r4
0a9b96  mov r5,0xd0fc
0a9b9a  mov 0xca10,r5
0a9b9e  LAB_0a9b9e: movb RL4,0xe0e9
0a9ba2  cmpb RL4,#0x7
0a9ba4  default: jmpa cc_UGT,0x0aa0e4
0a9ba8  movbz r4,RL4
0a9baa  shl r4,#0x1
0a9bac  add r4,#0x5e66
0a9bb0  mov r4,[r4]
0a9bb2  switchD: jmpi cc_UC,[r4]
0a9bb4  caseD_0: jb 0xfd28.0x3,0x0a9bbc
0a9bb8  jmpa cc_UC,0x0aa0f4
0a9bbc  LAB_0a9bbc: movb RL4,#0x1
0a9bbe  movb 0xe0e9,RL4
0a9bc2  jmpa cc_UC,0x0aa0f4
0a9bc6  caseD_1: movb RL4,0xe0e4
0a9bca  cmpb RL4,#0x1
0a9bcc  jmpr cc_EQ,0x0a9bd2
0a9bce  jb 0xfd2a.0xf,0x0a9be2
0a9bd2  LAB_0a9bd2: jb 0xfd2a.0x8,0x0a9bda
0a9bd6  jmpa cc_UC,0x0aa0f4
0a9bda  LAB_0a9bda: movb 0xe0ea,0xff1c
0a9bde  jmpa cc_UC,0x0aa0f4
0a9be2  LAB_0a9be2: movb RL4,0xe0e4
0a9be6  cmpb RL4,#0x2
0a9be8  jmpr cc_NE,0x0a9bfc
0a9bea  movb RL5,#0x2
0a9bec  movb 0xe0e9,RL5
0a9bf0  movb RL3,#0x2
0a9bf2  movb 0xe0ea,RL3
0a9bf6  bclr 0xfd2a.0x8
0a9bf8  jmpa cc_UC,0x0aa0f4
0a9bfc  LAB_0a9bfc: movb RL4,0xe0eb
0a9c00  cmpb RL4,#0x2
0a9c02  jmpr cc_NE,0x0a9c58
0a9c04  movb RL5,#0x5
0a9c06  movb 0xe0e9,RL5
0a9c0a  movb 0xe0ea,0xff1c
0a9c0e  mov r4,0xca1e
0a9c12  mov 0xca1a,r4
0a9c16  mov 0xc9f0,r4
0a9c1a  mov r5,0xca02
0a9c1e  mov 0xc9f4,r5
0a9c22  movb 0xe0eb,0xff1c
0a9c26  bset 0xfd28.0xd
0a9c28  movb RL4,0x227b
0a9c2c  cmpb RL4,#0x0
0a9c2e  jmpa cc_EQ,0x0aa0f4
0a9c32  bset 0xfd2a.0xb
0a9c34  mov r12,#0xf40
0a9c38  mov r13,#0x3d
0a9c3c  mov r14,0xc9f0
0a9c40  calls 0x09749e
0a9c44  mov r12,#0x3028
0a9c48  mov r13,#0x3d
0a9c4c  calls 0x0975b4
0a9c50  mov 0xca1c,r4
0a9c54  jmpa cc_UC,0x0aa0f4
0a9c58  LAB_0a9c58: mov r4,0xca28
0a9c5c  cmp r4,0x1e36
0a9c60  jmpr cc_NC,0x0a9c8e
0a9c62  movb RL4,0xe0e4
0a9c66  cmpb RL4,#0x4
0a9c68  jmpr cc_EQ,0x0a9c6e
0a9c6a  cmpb RL4,#0x3
0a9c6c  jmpr cc_NE,0x0a9c8e
0a9c6e  LAB_0a9c6e: jnb 0xfd2a.0x9,0x0a9c7c
0a9c72  movb RL4,#0x7
0a9c74  movb 0xe0e9,RL4
0a9c78  bset 0xfd2a.0x6
0a9c7a  jmpr cc_UC,0x0a9c86
0a9c7c  LAB_0a9c7c: movb RL4,#0x4
0a9c7e  movb 0xe0e9,RL4
0a9c82  calls 0x0aa5ec
0a9c86  LAB_0a9c86: movb 0xe0ea,0xff1c
0a9c8a  jmpa cc_UC,0x0aa0f4
0a9c8e  LAB_0a9c8e: movb RL4,0xe0e4
0a9c92  cmpb RL4,#0x3
0a9c94  jmpr cc_NE,0x0a9cea
0a9c96  jnb 0xfd2a.0x9,0x0a9ca4
0a9c9a  movb RL5,#0x7
0a9c9c  movb 0xe0e9,RL5
0a9ca0  bclr 0xfd2a.0x6
0a9ca2  jmpr cc_UC,0x0a9ce2
0a9ca4  LAB_0a9ca4: movb RL4,#0x3
0a9ca6  movb 0xe0e9,RL4
0a9caa  movb RL5,0xe0eb
0a9cae  cmpb RL5,#0x1
0a9cb0  jmpr cc_NE,0x0a9cde
0a9cb2  mov r4,0xca1e
0a9cb6  mov 0xca1a,r4
0a9cba  mov 0xc9f0,r4
0a9cbe  mov r5,0xca22
0a9cc2  mov 0xca20,r5
0a9cc6  mov r2,0xca02
0a9cca  mov 0xc9f4,r2
0a9cce  mov r3,0xca06
0a9cd2  mov 0xca04,r3
0a9cd6  movb 0xe0eb,0xff1c
0a9cda  bset 0xfd28.0xf
0a9cdc  jmpr cc_UC,0x0a9ce2
0a9cde  LAB_0a9cde: calls 0x0aa5ec
0a9ce2  LAB_0a9ce2: movb 0xe0ea,0xff1c
0a9ce6  jmpa cc_UC,0x0aa0f4
0a9cea  LAB_0a9cea: movb RL4,#0x2
0a9cec  movb 0xe0e9,RL4
0a9cf0  movb RL5,#0x2
0a9cf2  movb 0xe0ea,RL5
0a9cf6  bclr 0xfd2a.0x8
0a9cf8  jmpa cc_UC,0x0aa0f4
0a9cfc  caseD_2: movb RL4,0xe0e4
0a9d00  cmpb RL4,#0x1
0a9d02  jmpr cc_EQ,0x0a9d08
0a9d04  jb 0xfd2a.0xf,0x0a9d1c
0a9d08  LAB_0a9d08: movb RL4,#0x1
0a9d0a  movb 0xe0e9,RL4
0a9d0e  movb RL5,#0x1
0a9d10  movb 0xe0ea,RL5
0a9d14  bclr 0xfd2a.0x8
0a9d16  bclr 0xfd2a.0x0
0a9d18  jmpa cc_UC,0x0aa0f4
0a9d1c  LAB_0a9d1c: movb RL4,0xe0e4
0a9d20  cmpb RL4,#0x2
0a9d22  jmpr cc_NE,0x0a9d34
0a9d24  jb 0xfd2a.0x8,0x0a9d2c
0a9d28  jmpa cc_UC,0x0aa0f4
0a9d2c  LAB_0a9d2c: movb 0xe0ea,0xff1c
0a9d30  jmpa cc_UC,0x0aa0f4
0a9d34  LAB_0a9d34: movb RL4,0xe0eb
0a9d38  cmpb RL4,#0x2
0a9d3a  jmpr cc_NE,0x0a9d66
0a9d3c  movb RL5,#0x5
0a9d3e  movb 0xe0e9,RL5
0a9d42  movb 0xe0ea,0xff1c
0a9d46  mov r4,0xca1e
0a9d4a  mov 0xca1a,r4
0a9d4e  mov 0xc9f0,r4
0a9d52  mov r5,0xca02
0a9d56  mov 0xc9f4,r5
0a9d5a  movb 0xe0eb,0xff1c
0a9d5e  bset 0xfd28.0xd
0a9d60  bclr 0xfd2a.0x0
0a9d62  jmpa cc_UC,0x0aa0f4
0a9d66  LAB_0a9d66: mov r4,0xca28
0a9d6a  cmp r4,0x1e36
0a9d6e  jmpr cc_NC,0x0a9d90
0a9d70  movb RL4,0xe0e4
0a9d74  cmpb RL4,#0x4
0a9d76  jmpr cc_EQ,0x0a9d7c
0a9d78  cmpb RL4,#0x3
0a9d7a  jmpr cc_NE,0x0a9d90
0a9d7c  LAB_0a9d7c: movb RL4,#0x7
0a9d7e  movb 0xe0e9,RL4
0a9d82  movb 0xe0ea,0xff1c
0a9d86  bclr 0xfd2a.0x0
0a9d88  bset 0xfd2a.0x9
0a9d8a  bset 0xfd2a.0x6
0a9d8c  jmpa cc_UC,0x0aa0f4
0a9d90  LAB_0a9d90: movb RL4,0xe0e4
0a9d94  cmpb RL4,#0x3
0a9d96  jmpr cc_NE,0x0a9de6
0a9d98  movb RL5,0xe0eb
0a9d9c  cmpb RL5,#0x1
0a9d9e  jmpr cc_NE,0x0a9dd2
0a9da0  movb RL3,#0x3
0a9da2  movb 0xe0e9,RL3
0a9da6  mov r4,0xca1e
0a9daa  mov 0xca1a,r4
0a9dae  mov 0xc9f0,r4
0a9db2  mov r5,0xca22
0a9db6  mov 0xca20,r5
0a9dba  mov r2,0xca02
0a9dbe  mov 0xc9f4,r2
0a9dc2  mov r3,0xca06
0a9dc6  mov 0xca04,r3
0a9dca  movb 0xe0eb,0xff1c
0a9dce  bset 0xfd28.0xf
0a9dd0  jmpr cc_UC,0x0a9ddc
0a9dd2  LAB_0a9dd2: movb RL4,#0x7
0a9dd4  movb 0xe0e9,RL4
0a9dd8  bset 0xfd2a.0x9
0a9dda  bclr 0xfd2a.0x6
0a9ddc  LAB_0a9ddc: movb 0xe0ea,0xff1c
0a9de0  bclr 0xfd2a.0x0
0a9de2  jmpa cc_UC,0x0aa0f4
0a9de6  LAB_0a9de6: jb 0xfd2a.0x8,0x0a9dee
0a9dea  jmpa cc_UC,0x0aa0f4
0a9dee  LAB_0a9dee: movb 0xe0ea,0xff1c
0a9df2  jmpa cc_UC,0x0aa0f4
0a9df6  caseD_3: movb RL4,0xe0e4
0a9dfa  cmpb RL4,#0x1
0a9dfc  jmpr cc_NE,0x0a9e22
0a9dfe  movb RL5,#0x1
0a9e00  movb 0xe0e9,RL5
0a9e04  movb RL3,#0x3
0a9e06  movb 0xe0ea,RL3
0a9e0a  bclr 0xfd2a.0x8
0a9e0c  movb RL2,#0x1
0a9e0e  movb 0xe0eb,RL2
0a9e12  mov r4,0x1e20
0a9e16  mov 0xf81e,r4
0a9e1a  calls 0x0aa646
0a9e1e  jmpa cc_UC,0x0aa0f4
0a9e22  LAB_0a9e22: movb RL4,0xe0e4
0a9e26  cmpb RL4,#0x0
0a9e28  jmpr cc_EQ,0x0a9e32
0a9e2a  cmpb RL4,#0x2
0a9e2c  jmpr cc_EQ,0x0a9e32
0a9e2e  jnb 0xfd2a.0x7,0x0a9e5c
0a9e32  LAB_0a9e32: movb RL4,#0x2
0a9e34  movb 0xe0e9,RL4
0a9e38  movb RL5,#0x4
0a9e3a  movb 0xe0ea,RL5
0a9e3e  bclr 0xfd2a.0x8
0a9e40  jb 0xfd2a.0x7,0x0a9e52
0a9e44  movb RL3,#0x1
0a9e46  movb 0xe0eb,RL3
0a9e4a  mov r4,0x1e20
0a9e4e  mov 0xf81e,r4
0a9e52  LAB_0a9e52: bclr 0xfd2a.0x7
0a9e54  calls 0x0aa646
0a9e58  jmpa cc_UC,0x0aa0f4
0a9e5c  LAB_0a9e5c: jb 0xfd2a.0xf,0x0a9e78
0a9e60  movb RL4,#0x6
0a9e62  movb 0xe0e9,RL4
0a9e66  bset 0xfd28.0xe
0a9e68  calls 0x0aa646
0a9e6c  mov r4,0xc9f0
0a9e70  mov 0xc9f2,r4
0a9e74  jmpa cc_UC,0x0aa0f4
0a9e78  LAB_0a9e78: mov r4,0xca0c
0a9e7c  cmp r4,0xca08
0a9e80  jmpr cc_NC,0x0a9e8a
0a9e82  jb 0xfd2a.0x5,0x0a9e8a
0a9e86  jmpa cc_UC,0x0aa0f4
0a9e8a  LAB_0a9e8a: jb 0xfd2a.0x3,0x0a9ea8
0a9e8e  jnb 0xfd2a.0x5,0x0a9ea8
0a9e92  movb RL4,#0x2
0a9e94  movb 0xe0e9,RL4
0a9e98  movb RL5,#0x4
0a9e9a  movb 0xe0ea,RL5
0a9e9e  bclr 0xfd2a.0x8
0a9ea0  calls 0x0aa646
0a9ea4  jmpa cc_UC,0x0aa0f4
0a9ea8  LAB_0a9ea8: movb RL4,#0x5
0a9eaa  movb 0xe0e9,RL4
0a9eae  calls 0x0aa646
0a9eb2  bset 0xfd2a.0x1
0a9eb4  mov r4,0xc9f6
0a9eb8  mov 0xc9fe,r4
0a9ebc  mov 0xc9f6,0xff1c
0a9ec0  bset 0xfd2a.0x3
0a9ec2  mov r5,0x1e44
0a9ec6  mov 0xf836,r5
0a9eca  bset 0xfd2a.0xb
0a9ecc  mov r12,#0xf40
0a9ed0  mov r13,#0x3d
0a9ed4  mov r14,0xc9f0
0a9ed8  calls 0x09749e
0a9edc  mov r12,#0x3028
0a9ee0  mov r13,#0x3d
0a9ee4  calls 0x0975b4
0a9ee8  mov 0xca1c,r4
0a9eec  bset 0xfd28.0xd
0a9eee  calls 0x0aaf56
0a9ef2  calls 0x09ffa6
0a9ef6  jmpa cc_UC,0x0aa0f4
0a9efa  caseD_4: movb RL4,0xe0e4
0a9efe  cmpb RL4,#0x1
0a9f00  jmpr cc_NE,0x0a9f2c
0a9f02  movb RL5,#0x1
0a9f04  movb 0xe0e9,RL5
0a9f08  movb RL3,#0x5
0a9f0a  movb 0xe0ea,RL3
0a9f0e  bclr 0xfd2a.0x8
0a9f10  bclr 0xfd28.0xf
0a9f12  mov r4,0xc9fc
0a9f16  cmp r4,0xc9f4
0a9f1a  jmpr cc_NC,0x0a9f28
0a9f1c  jmpr cc_UC,0x0a9f1e
0a9f1e  LAB_0a9f1e: mov r4,0xc9fc
0a9f22  mov 0xc9f4,r4
0a9f26  jmpr cc_UC,0x0a9f28
0a9f28  LAB_0a9f28: jmpa cc_UC,0x0aa0f4
0a9f2c  LAB_0a9f2c: movb RL4,0xe0e4
0a9f30  cmpb RL4,#0x0
0a9f32  jmpr cc_EQ,0x0a9f3c
0a9f34  cmpb RL4,#0x2
0a9f36  jmpr cc_EQ,0x0a9f3c
0a9f38  jnb 0xfd2a.0x7,0x0a9f68
0a9f3c  LAB_0a9f3c: movb RL4,#0x2
0a9f3e  movb 0xe0e9,RL4
0a9f42  movb RL5,#0x6
0a9f44  movb 0xe0ea,RL5
0a9f48  bclr 0xfd2a.0x8
0a9f4a  bclr 0xfd2a.0x7
0a9f4c  bclr 0xfd28.0xf
0a9f4e  mov r4,0xc9fc
0a9f52  cmp r4,0xc9f4
0a9f56  jmpr cc_NC,0x0a9f64
0a9f58  jmpr cc_UC,0x0a9f5a
0a9f5a  LAB_0a9f5a: mov r4,0xc9fc
0a9f5e  mov 0xc9f4,r4
0a9f62  jmpr cc_UC,0x0a9f64
0a9f64  LAB_0a9f64: jmpa cc_UC,0x0aa0f4
0a9f68  LAB_0a9f68: jb 0xfd2a.0xf,0x0a9f98
0a9f6c  movb RL4,#0x6
0a9f6e  movb 0xe0e9,RL4
0a9f72  bset 0xfd28.0xe
0a9f74  bclr 0xfd28.0xf
0a9f76  mov r4,0xc9f0
0a9f7a  mov 0xc9f2,r4
0a9f7e  mov r5,0xc9fc
0a9f82  cmp r5,0xc9f4
0a9f86  jmpr cc_NC,0x0a9f94
0a9f88  jmpr cc_UC,0x0a9f8a
0a9f8a  LAB_0a9f8a: mov r4,0xc9fc
0a9f8e  mov 0xc9f4,r4
0a9f92  jmpr cc_UC,0x0a9f94
0a9f94  LAB_0a9f94: jmpa cc_UC,0x0aa0f4
0a9f98  LAB_0a9f98: mov r4,0xc9f4
0a9f9c  cmp r4,0xc9fc
0a9fa0  jmpr cc_NC,0x0a9fb4
0a9fa2  cmp r4,0xca00
0a9fa6  jmpr cc_NC,0x0a9fb4
0a9fa8  mov r5,0xca0c
0a9fac  cmp r5,0xca08
0a9fb0  jmpa cc_C,0x0aa0f4
0a9fb4  LAB_0a9fb4: movb RL4,#0x5
0a9fb6  movb 0xe0e9,RL4
0a9fba  bclr 0xfd28.0xf
0a9fbc  bset 0xfd28.0xd
0a9fbe  bset 0xfd2a.0xb
0a9fc0  mov r12,#0xf40
0a9fc4  mov r13,#0x3d
0a9fc8  mov r14,0xc9f0
0a9fcc  calls 0x09749e
0a9fd0  mov r12,#0x3028
0a9fd4  mov r13,#0x3d
0a9fd8  calls 0x0975b4
0a9fdc  mov 0xca1c,r4
0a9fe0  calls 0x0aaf56
0a9fe4  calls 0x0a99a6
0a9fe8  calls 0x09ffa6
0a9fec  jmpa cc_UC,0x0aa0f4
0a9ff0  caseD_5: movb RL4,0xe0e4
0a9ff4  cmpb RL4,#0x1
0a9ff6  jmpr cc_NE,0x0aa01c
0a9ff8  movb RL5,#0x1
0a9ffa  movb 0xe0e9,RL5
0a9ffe  movb RL3,#0x7
0aa000  movb 0xe0ea,RL3
0aa004  bclr 0xfd2a.0x8
0aa006  movb RL2,#0x2
0aa008  movb 0xe0eb,RL2
0aa00c  mov r4,0x1e1e
0aa010  mov 0xf81e,r4
0aa014  calls 0x0aa680
0aa018  jmpa cc_UC,0x0aa0f4
0aa01c  LAB_0aa01c: movb RL4,0xe0e4
0aa020  cmpb RL4,#0x2
0aa022  jmpr cc_EQ,0x0aa028
0aa024  jnb 0xfd2a.0x7,0x0aa050
0aa028  LAB_0aa028: movb RL4,#0x2
0aa02a  movb 0xe0e9,RL4
0aa02e  movb RL5,#0x8
0aa030  movb 0xe0ea,RL5
0aa034  bclr 0xfd2a.0x8
0aa036  jb 0xfd2a.0x7,0x0aa048
0aa03a  movb RL3,#0x2
0aa03c  movb 0xe0eb,RL3
0aa040  mov r4,0x1e1e
0aa044  mov 0xf81e,r4
0aa048  LAB_0aa048: bclr 0xfd2a.0x7
0aa04a  calls 0x0aa680
0aa04e  jmpr cc_UC,0x0aa0f4
0aa050  LAB_0aa050: jb 0xfd2a.0xf,0x0aa0f4
0aa054  movb RL4,#0x6
0aa056  movb 0xe0e9,RL4
0aa05a  bset 0xfd28.0xe
0aa05c  mov r4,0xc9f0
0aa060  mov 0xc9f2,r4
0aa064  calls 0x0aa680
0aa068  jmpr cc_UC,0x0aa0f4
0aa06a  caseD_6: movb RL4,0xe0e4
0aa06e  cmpb RL4,#0x1
0aa070  jmpr cc_EQ,0x0aa07a
0aa072  cmpb RL4,#0x2
0aa074  jmpr cc_EQ,0x0aa07a
0aa076  jnb 0xfd2a.0x4,0x0aa0f4
0aa07a  LAB_0aa07a: movb RL4,#0x1
0aa07c  movb 0xe0e9,RL4
0aa080  bclr 0xfd28.0xe
0aa082  jb 0xfd2a.0x4,0x0aa0f4
0aa086  movb RL5,#0x9
0aa088  movb 0xe0ea,RL5
0aa08c  bclr 0xfd2a.0x8
0aa08e  jmpr cc_UC,0x0aa0f4
0aa090  caseD_7: movb RL4,0xe0e4
0aa094  cmpb RL4,#0x1
0aa096  jmpr cc_EQ,0x0aa09c
0aa098  jb 0xfd2a.0xf,0x0aa0ac
0aa09c  LAB_0aa09c: movb RL4,#0x1
0aa09e  movb 0xe0e9,RL4
0aa0a2  movb RL5,#0xa
0aa0a4  movb 0xe0ea,RL5
0aa0a8  bclr 0xfd2a.0x8
0aa0aa  jmpr cc_UC,0x0aa0f4
0aa0ac  LAB_0aa0ac: movb RL4,0xe0e4
0aa0b0  cmpb RL4,#0x0
0aa0b2  jmpr cc_EQ,0x0aa0b8
0aa0b4  cmpb RL4,#0x2
0aa0b6  jmpr cc_NE,0x0aa0c8
0aa0b8  LAB_0aa0b8: movb RL4,#0x2
0aa0ba  movb 0xe0e9,RL4
0aa0be  movb RL5,#0xb
0aa0c0  movb 0xe0ea,RL5
0aa0c4  bclr 0xfd2a.0x8
0aa0c6  jmpr cc_UC,0x0aa0f4
0aa0c8  LAB_0aa0c8: jb 0xfd2a.0x9,0x0aa0f4
0aa0cc  jnb 0xfd2a.0x6,0x0aa0d8
0aa0d0  movb RL4,#0x4
0aa0d2  movb 0xe0e9,RL4
0aa0d6  jmpr cc_UC,0x0aa0de
0aa0d8  LAB_0aa0d8: movb RL4,#0x3
0aa0da  movb 0xe0e9,RL4
0aa0de  LAB_0aa0de: calls 0x0aa5ec
0aa0e2  jmpr cc_UC,0x0aa0f4
0aa0e4  LAB_0aa0e4: movb RL4,#0x2
0aa0e6  movb 0xe0e9,RL4
0aa0ea  movb 0xe0ea,0xff1c
0aa0ee  movb 0xe0eb,0xff1c
0aa0f2  bset 0xfd2a.0x8
0aa0f4  LAB_0aa0f4: movb RL4,0xe0ea
0aa0f8  cmpb RL4,#0x0
0aa0fa  jmpa cc_NE,0x0aa350
0aa0fe  movb RL5,0xe0e9
0aa102  cmpb RL5,#0x7
0aa104  default: jmpa cc_UGT,0x0aa342
0aa108  movbz r5,RL5
0aa10a  shl r5,#0x1
0aa10c  add r5,#0x5e76
0aa110  mov r5,[r5]
0aa112  switchD: jmpi cc_UC,[r5]
0aa114  caseD_1: mov 0xc9f4,0xff1c
0aa118  mov 0xca0c,0xff1c
0aa11c  mov 0xc9fa,0xff1c
0aa120  jmpa cc_UC,0x0aa3a6
0aa124  caseD_2: mov r12,#0x1356
0aa128  mov r13,#0x3d
0aa12c  movbz r14,0xe2c0
0aa130  calls 0x0973ea
0aa134  mov r12,#0x10db
0aa138  mov r13,#0x3d
0aa13c  movbz r14,0xd047
0aa140  calls 0x09738c
0aa144  mov r12,#0x534
0aa148  mov r13,#0x3f
0aa14c  calls 0x0974f2
0aa150  mov 0xc9f4,r4
0aa154  mov 0xca0c,0xff1c
0aa158  mov 0xc9fa,0xff1c
0aa15c  bset 0xfd2a.0x0
0aa15e  jmpa cc_UC,0x0aa3a6
0aa162  caseD_3: calls 0x0aa6b0
0aa166  mov r4,0xc9f6
0aa16a  cmp r4,0x1b04
0aa16e  jmpr cc_SLE,0x0aa18c
0aa170  mov r5,0xc9f0
0aa174  mov 0xca20,r5
0aa178  mov r2,0xc994
0aa17c  mov 0xca04,r2
0aa180  bset 0xfd2a.0x1
0aa182  mov 0xc9fe,r4
0aa186  mov 0xc9f6,0xff1c
0aa18a  bset 0xfd2a.0x3
0aa18c  LAB_0aa18c: mov r4,0xca20
0aa190  mov r2,0xca04
0aa194  mulu r4,r2
0aa196  mov r5,0xfe0c
0aa19a  mov r4,0xfe0e
0aa19e  mov r4,r5
0aa1a0  mov r5,0xff1c
0aa1a4  mov r12,r4
0aa1a6  mov r13,0xd04a
0aa1aa  mov r14,#0x7
0aa1ac  calls 0x098cda
0aa1b0  mov 0xc9fa,r4
0aa1b4  jb 0xfd2a.0x3,0x0aa1ce
0aa1b8  mov r5,0xca2a
0aa1bc  cmp r5,#0x0
0aa1be  jmpr cc_NE,0x0aa1c6
0aa1c0  bset 0xfd2a.0x5
0aa1c2  jmpa cc_UC,0x0aa3a6
0aa1c6  LAB_0aa1c6: add 0xca2a,0xff1e
0aa1ca  jmpa cc_UC,0x0aa3a6
0aa1ce  LAB_0aa1ce: mov r4,0xc9f0
0aa1d2  cmp r4,0xca24
0aa1d6  jmpr cc_ULE,0x0aa1de
0aa1d8  cmp r4,0xca26
0aa1dc  jmpr cc_C,0x0aa224
0aa1de  LAB_0aa1de: mov r12,0xc9f0
0aa1e2  mov r13,0x1896
0aa1e6  calls 0x09909e
0aa1ea  mov 0xca24,r4
0aa1ee  mov r12,0xc9f0
0aa1f2  mov r13,0x1896
0aa1f6  calls 0x09854e
0aa1fa  mov 0xca26,r4
0aa1fe  mov r12,#0x1084
0aa202  mov r13,#0x3d
0aa206  mov r14,0xd04a
0aa20a  calls 0x09749e
0aa20e  mov r12,#0xce6
0aa212  mov r13,#0x3f
0aa216  calls 0x0975b4
0aa21a  mov 0xca2a,r4
0aa21e  bclr 0xfd2a.0x5
0aa220  jmpa cc_UC,0x0aa3a6
0aa224  LAB_0aa224: mov r4,0xca2a
0aa228  cmp r4,#0x0
0aa22a  jmpr cc_NE,0x0aa232
0aa22c  bset 0xfd2a.0x5
0aa22e  jmpa cc_UC,0x0aa3a6
0aa232  LAB_0aa232: add 0xca2a,0xff1e
0aa236  jmpa cc_UC,0x0aa3a6
0aa23a  caseD_4: calls 0x0aa6b0
0aa23e  mov r4,0xd04a
0aa242  cmp r4,#0x0
0aa244  jmpr cc_EQ,0x0aa24e
0aa246  mov r5,0xc9f0
0aa24a  cmp r5,#0x0
0aa24c  jmpr cc_NE,0x0aa254
0aa24e  LAB_0aa24e: mov 0xca00,0xff1e
0aa252  jmpr cc_UC,0x0aa28c
0aa254  LAB_0aa254: mov r4,0xd04a
0aa258  mov r2,0xc9f0
0aa25c  mulu r4,r2
0aa25e  mov r5,0xfe0c
0aa262  mov r4,0xfe0e
0aa266  mov r3,r5
0aa268  shr r4,#0xf
0aa26a  shr r5,#0xf
0aa26c  shl r3,#0x1
0aa26e  or r4,r3
0aa270  mov r9,r4
0aa272  mov r12,0xca08
0aa276  mov r13,#0x0
0aa278  mov r4,r12
0aa27a  shl r12,#0x8
0aa27c  shl r13,#0x8
0aa27e  shr r4,#0x8
0aa280  or r13,r4
0aa282  mov r14,r9
0aa284  calls 0x09888e
0aa288  mov 0xca00,r4
0aa28c  LAB_0aa28c: mov r12,0xc992
0aa290  mov r13,0xc9f0
0aa294  calls 0x098c60
0aa298  mov 0xc9fa,r4
0aa29c  jmpa cc_UC,0x0aa3a6
0aa2a0  caseD_5: mov 0xca28,0xff1c
0aa2a4  calls 0x0aa6b0
0aa2a8  mov r4,0xd04a
0aa2ac  cmp r4,#0x0
0aa2ae  jmpr cc_EQ,0x0aa2b8
0aa2b0  mov r5,0xc9f0
0aa2b4  cmp r5,#0x0
0aa2b6  jmpr cc_NE,0x0aa2be
0aa2b8  LAB_0aa2b8: mov 0xc9f4,0xff1e
0aa2bc  jmpr cc_UC,0x0aa2f6
0aa2be  LAB_0aa2be: mov r4,0xd04a
0aa2c2  mov r2,0xc9f0
0aa2c6  mulu r4,r2
0aa2c8  mov r5,0xfe0c
0aa2cc  mov r4,0xfe0e
0aa2d0  mov r3,r5
0aa2d2  shr r4,#0xf
0aa2d4  shr r5,#0xf
0aa2d6  shl r3,#0x1
0aa2d8  or r4,r3
0aa2da  mov r9,r4
0aa2dc  mov r12,0xca08
0aa2e0  mov r13,#0x0
0aa2e2  mov r4,r12
0aa2e4  shl r12,#0x8
0aa2e6  shl r13,#0x8
0aa2e8  shr r4,#0x8
0aa2ea  or r13,r4
0aa2ec  mov r14,r9
0aa2ee  calls 0x09888e
0aa2f2  mov 0xc9f4,r4
0aa2f6  LAB_0aa2f6: mov r12,0xc992
0aa2fa  mov r13,0xc9f0
0aa2fe  calls 0x098c60
0aa302  mov 0xc9fa,r4
0aa306  jmpr cc_UC,0x0aa3a6
0aa308  caseD_6: mov r12,0xc992
0aa30c  mov r13,0xc9f0
0aa310  calls 0x098c60
0aa314  mov 0xc9fa,r4
0aa318  jmpr cc_UC,0x0aa3a6
0aa31a  caseD_7: mov 0xca0c,0xff1c
0aa31e  mov 0xc9fa,0xff1c
0aa322  mov r4,0xc992
0aa326  cmp r4,#0x0
0aa328  jmpr cc_NE,0x0aa33e
0aa32a  jnb 0xfd2a.0x9,0x0aa33e
0aa32e  jb 0xfd2a.0xa,0x0aa3a6
0aa332  bset 0xfd2a.0xa
0aa334  mov r5,0x1e22
0aa338  mov 0xf820,r5
0aa33c  jmpr cc_UC,0x0aa3a6
0aa33e  LAB_0aa33e: bclr 0xfd2a.0xa
0aa340  jmpr cc_UC,0x0aa3a6
0aa342  LAB_0aa342: mov 0xc9f4,0xff1c
0aa346  mov 0xc9f0,0xff1c
0aa34a  mov 0xc9fa,0xff1c
0aa34e  jmpr cc_UC,0x0aa3a6
0aa350  LAB_0aa350: movb RL4,0xe0e9
0aa354  cmpb RL4,#0x1
0aa356  jmpr cc_NE,0x0aa366
0aa358  jb 0xfd3e.0x5,0x0aa360
0aa35c  jnb 0xfd28.0x6,0x0aa366
0aa360  LAB_0aa360: mov 0xc9f4,0xff1c
0aa364  bset 0xfd2a.0x8
0aa366  LAB_0aa366: movb RL4,0xe0ea
0aa36a  subb RL4,#0x1
0aa36c  cmpb RL4,#0xa
0aa370  default: jmpr cc_UGT,0x0aa39e
0aa372  movbz r4,RL4
0aa374  shl r4,#0x1
0aa376  add r4,#0x5e86
0aa37a  mov r4,[r4]
0aa37c  switchD: jmpi cc_UC,[r4]
0aa37e  caseD_1: mov 0xc9fa,0xff1c
0aa382  mov 0xca0c,0xff1c
0aa386  jmpr cc_UC,0x0aa3a6
0aa388  caseD_3: mov r12,0xc992
0aa38c  mov r13,0xca1e
0aa390  calls 0x098c60
0aa394  mov 0xc9fa,r4
0aa398  mov 0xca0c,0xff1c
0aa39c  jmpr cc_UC,0x0aa3a6
0aa39e  LAB_0aa39e: mov 0xca0c,0xff1c
0aa3a2  mov 0xc9fa,0xff1c
0aa3a6  caseD_0: mov r9,[r0+]
0aa3a8  rets
*/
