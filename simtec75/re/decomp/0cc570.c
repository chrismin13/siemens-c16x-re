// diag_pid_read @ 0cc570  (6010 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* GMLAN/OBD PID read switch (OBD 00..4C + 94 GM PIDs 1144..F120): writes RAM values to dest buffer;
   serves $AA DPID builder (0b8d00), Mode 01/02, and $1A 3A */

undefined2 diag_pid_read(short param_1,ushort param_2,byte param_3,char param_4)

{
  bool bVar1;
  ushort uVar2;
  int iVar3;
  char cVar4;
  undefined1 uVar5;
  byte bVar6;
  undefined2 uVar7;
  short sVar8;
  ushort uVar9;
  byte bVar10;
  undefined4 uVar11;
  
  if (param_1 == 0x1901) {
    if (2 < param_3) {
      iVar3 = CONCAT22(v_odometer_hi >> 3,v_odometer_lo >> 3 | v_odometer_hi << 0xd);
LAB_0ccb50:
      DAT_00e43c = (undefined1)((uint)iVar3 >> 0x10);
      *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) = DAT_00e43c;
      _DAT_00e43a = iVar3;
      *(undefined1 *)((uint3)(param_2 + 1 & 0x3fff) + 0x70000) = DAT_00e43b;
      *(undefined1 *)((uint3)(param_2 + 2 & 0x3fff) + 0x70000) = DAT_00e43a;
      uVar7 = 3;
      iVar3 = _DAT_00e43a;
      goto LAB_0cdcde;
    }
  }
  else {
    if (param_1 != 0x1902) {
      if (param_1 == 0x1905) {
        *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) = v_config_word._1_1_;
        *(undefined1 *)((uint3)(param_2 + 1 & 0x3fff) + 0x70000) = (undefined1)v_config_word;
      }
      else {
        if (param_1 != (short)&DAT_071906) {
          if (param_1 == (short)&DAT_071907) {
            *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) = DAT_00cc9e;
          }
          else if (param_1 == 0x1908) {
            *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) = DAT_00cc9d;
          }
          else {
            if (param_1 == 0x190a) {
              DAT_00fdb2 = (ushort)(DAT_003d00 != -1);
              DAT_00fdb2 = DAT_00fdb2 | ((DAT_00fd74 & 0x40) >> 6) << 1 |
                           ((v_can_flags & 0x1000) >> 0xc) << 2 | ((DAT_00fd48 & 0x40) >> 6) << 3 |
                           ((DAT_00fd48 & 0x80) >> 7) << 5 | _v_thr_adapt_flags & 0x80;
            }
            else {
              if (param_1 == (short)&DAT_07190b) {
                *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) = v_fan_out_bits;
                goto LAB_0cd7aa;
              }
              if (param_1 == 0x190c) {
                DAT_00fdb2 = (v_pwr_flags & 0x800) >> 0xb | ((DAT_00fdcc & 0x200) >> 9) << 1 |
                             ((v_out_cmd_flags & 0x4000) >> 0xe) << 2 |
                             ((v_crk_flags & 0x40) >> 6) << 3;
                if (((v_eng_flags & 2) == 0) && ((v_eng_flags & 1) == 0)) {
                  DAT_00fdb2 = DAT_00fdb2 | 0x10;
                }
                uVar2 = (v_start_gear_flags & 0x10) >> 4 ^ 1;
                uVar9 = uVar2 << 6;
                DAT_00fdb2 = DAT_00fdb2 | uVar2 << 5;
                if ((v_eng_flags2 & 0x2000) != 0) {
                  uVar9 = ((v_eng_flags2 & 0x200) >> 9 ^ 1) << 6;
                  DAT_00fdb2 = DAT_00fdb2 | uVar9;
                }
                PSW = PSW & 0xffbf | uVar9;
                if ((DAT_00fd76 & 0x400) != 0) {
LAB_0cd778:
                  DAT_00fdb2 = DAT_00fdb2 | 0x80;
                }
              }
              else if (param_1 == 0x190d) {
                DAT_00fdb2 = (v_cru_flags2 & 0x1000) >> 0xc |
                             ((v_mon_faults_c & 0x2000) >> 0xd) << 1;
                DAT_00cb34 = 0;
                do {
                  if ((&v_knk_retard_cyl)[DAT_00cb34] != -0x80) {
                    DAT_00fdb2 = DAT_00fdb2 | 4;
                    break;
                  }
                  DAT_00cb34 = DAT_00cb34 + 1;
                } while (DAT_00cb34 < 4);
                DAT_00fdb2 = DAT_00fdb2 | ((v_eng_flags & 0x20) >> 5) << 3;
                if (0 < v_fuel_tc) {
                  DAT_00fdb2 = DAT_00fdb2 | 0x10;
                }
                DAT_00fdb2 = DAT_00fdb2 | ((DAT_00fd7c & 8) >> 3) << 5;
                if (v_cam_ctrl_state == 2) goto LAB_0cd778;
              }
              else if (param_1 == 0x190e) {
                DAT_00fdb2 = v_lam_obj & 1 | ((v_evap_flags & 0x100) >> 8) << 2 |
                             ((v_eng_flags & 0x20) >> 5) << 3 |
                             ((v_eng_flags2 & 0x4000) >> 0xe) << 4;
              }
              else if (param_1 == 0x190f) {
                if ((*(ushort *)((uint3)(v_lam_obj_ptr + 0x68U & 0x3fff) + 0x70000) & 4) == 0) {
                  PSW = PSW | 0x40;
                }
                else {
                  PSW = PSW & 0xffbf;
                }
                DAT_00fdb2 = (PSW & 0x40) >> 6;
                if (c_o2_up_rich_thr < v_lam_o2_dn_adc) {
                  DAT_00fdb2 = DAT_00fdb2 | 2;
                }
                if ((v_o2h_front_state != 0) && (v_o2h_front_state != 5)) {
                  DAT_00fdb2 = DAT_00fdb2 | 0x10;
                }
                if ((v_o2h_rear_state == 4) || (v_o2h_rear_state == 2)) {
LAB_0cce02:
                  DAT_00fdb2 = DAT_00fdb2 | 0x20;
                }
              }
              else {
                if (param_1 == 0x1910) {
                  *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) = v_idle_target_src;
                  goto LAB_0cd7aa;
                }
                if (param_1 == 0x1911) {
                  DAT_00fdb2 = DAT_00fd7a & 1 | ((v_misf_map_flags & 0x200) >> 9) << 1;
                  DAT_00cb34 = 0;
                  if (v_flt_count != 0) {
                    do {
                      uVar9 = DAT_00fdb2;
                      if (((*(byte *)((uint3)(*(short *)((uint3)(byte)(&v_flt_tab)
                                                                      [(uint3)DAT_00cb34 * 0x20] * 8
                                                        + 0x90e90) + 0xf +
                                              (ushort)*(byte *)(&DAT_00d1fc +
                                                               (uint3)DAT_00cb34 * 0x10) & 0x3fff) +
                                     0x70000) & 8) != 0) &&
                         (uVar9 = DAT_00fdb2 | 8,
                         ((&v_flt_id_state)[(uint3)(byte)(&v_flt_tab)[(uint3)DAT_00cb34 * 0x20] * 2]
                         & 8) != 0)) {
                        uVar9 = DAT_00fdb2 | 0xc;
                      }
                      DAT_00fdb2 = uVar9;
                      DAT_00cb34 = DAT_00cb34 + 1;
                    } while (DAT_00cb34 < v_flt_count);
                  }
                  DAT_00fdb2 = DAT_00fdb2 | (v_eng_flags2 & 1) << 4 | (DAT_00fd78 >> 0xf) << 5;
                  DAT_00cb34 = 0;
                  if (v_flt_count != 0) {
                    do {
                      bVar6 = (&DAT_00d1fe)[(uint3)DAT_00cb34 * 0x20];
                      cVar4 = obd_fault_mil_cond(DAT_00cb34);
                      if (cVar4 != '\0') {
                        if ((bVar6 & 2) != 0) {
                          DAT_00fdb2 = DAT_00fdb2 | 0x40;
                        }
                        if ((bVar6 & 0x10) != 0) {
                          DAT_00fdb2 = DAT_00fdb2 | 0x80;
                        }
                      }
                      DAT_00cb34 = DAT_00cb34 + 1;
                    } while (DAT_00cb34 < v_flt_count);
                  }
                }
                else if (param_1 == 0x1912) {
                  DAT_00fdb2 = (ushort)((v_thr_limp_level & 3) != 0);
                  if ((v_thr_limp_level & 0x10) != 0) {
                    DAT_00fdb2 = DAT_00fdb2 | 2;
                  }
                  if ((v_thr_limp_level & 8) != 0) {
                    DAT_00fdb2 = DAT_00fdb2 | 4;
                  }
                  if ((v_thr_limp_level & 0x20) != 0) {
                    DAT_00fdb2 = DAT_00fdb2 | 8;
                  }
                  if ((v_thr_limp_level == 4) ||
                     (((v_thr_limp_level != 0 && ((v_tps_start_flags & 0x100) == 0)) &&
                      ((((DAT_00fda6 & 1) == 0 &&
                        (((DAT_00fda4 & 0x8000) == 0 && ((DAT_00fda4 & 0x4000) == 0)))) &&
                       ((DAT_00fda6 & 1) == 0)))))) {
                    DAT_00fdb2 = DAT_00fdb2 | 0x10;
                    DAT_00cb34 = 0;
                    if (v_flt_count != 0) {
                      do {
                        if ((*(byte *)((uint3)(*(short *)((uint3)(byte)(&v_flt_tab)
                                                                       [(uint3)DAT_00cb34 * 0x20] *
                                                          8 + 0x90e90) + 0xf +
                                               (ushort)*(byte *)(&DAT_00d1fc +
                                                                (uint3)DAT_00cb34 * 0x10) & 0x3fff)
                                      + 0x70000) & 8) != 0) goto LAB_0cce02;
                        DAT_00cb34 = DAT_00cb34 + 1;
                      } while (DAT_00cb34 < v_flt_count);
                    }
                  }
                }
                else {
                  if (param_1 == (short)&DAT_071913) {
                    *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) = (undefined1)v_ac_flags;
                    goto LAB_0cd7aa;
                  }
                  if (param_1 == 0x1914) {
                    DAT_00fdb2 = 0;
                    if (((v_trans_mode == '\x01') || (v_trans_mode == '\x02')) &&
                       ((v_can_tcu_gear == '\n' || (v_can_tcu_gear == '\t')))) {
                      DAT_00fdb2 = 1;
                    }
                    if (((((DAT_00fd2e & 0x200) != 0) || ((DAT_00fd2e & 0x400) != 0)) ||
                        ((DAT_00fd2e & 0x1000) != 0)) || ((DAT_00fd2e & 0x800) != 0)) {
                      DAT_00fdb2 = DAT_00fdb2 | 2;
                    }
                    DAT_00fdb2 = DAT_00fdb2 | ((DAT_00fd30 & 8) >> 3) << 2 |
                                 (DAT_00fd2e >> 0xf) << 3 | ((DAT_00fd30 & 0x2000) >> 0xd) << 4 |
                                 (v_tps_start_flags >> 0xf) << 5 |
                                 ((DAT_00fd32 & 0x2000) >> 0xd) << 6;
                  }
                  else {
                    if (param_1 != 0x1915) {
                      if (param_1 == 0x1916) {
                        *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) = v_ubatt;
                      }
                      else if (param_1 == 0x1917) {
                        uVar7 = lib_mul_u16_shr16(v_idle_target_base,0x147a);
                        uVar5 = lib_clamp_u16(uVar7,0,0xff);
                        *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) = uVar5;
                      }
                      else if (param_1 == 0x1918) {
                        uVar7 = lib_mul_s16_u16_shr16(v_veh_accel,0x8b40);
                        uVar5 = lib_clamp_s16(uVar7,0xff80,0x7f);
                        *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) = uVar5;
                      }
                      else if (param_1 == (short)&DAT_071919) {
                        *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) = DAT_00cb52;
                      }
                      else if (param_1 == 0x191a) {
LAB_0cd61a:
                        *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) = v_iat_adc8;
                      }
                      else if (param_1 == 0x191b) {
LAB_0cd622:
                        uVar5 = lib_mul_u8_shr7_sat(v_amb_temp,0x60);
                        uVar5 = lib_sub_sat_u8(uVar5,8);
                        *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) = uVar5;
                      }
                      else if (param_1 == 0x191c) {
LAB_0cd63c:
                        *(char *)((uint3)(param_2 & 0x3fff) + 0x70000) =
                             (char)((DAT_00f9b2 & 0x3ff) >> 2);
                      }
                      else if (param_1 == 0x191e) {
                        *(char *)((uint3)(param_2 & 0x3fff) + 0x70000) = (char)(v_map_adc >> 2);
                      }
                      else if (param_1 == 0x191f) {
LAB_0cd64e:
                        uVar5 = lib_mul_u8_u16_shr8_sat(c_ped1_min_u8,0x270);
                        *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) = uVar5;
                      }
                      else if (param_1 == 0x1920) {
LAB_0cd660:
                        *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) = v_pedal_pos;
                      }
                      else if (param_1 == 0x1921) {
                        uVar7 = lib_mul_u16_shr16(v_thr_closed_tps1,0x9c18);
                        uVar5 = lib_clamp_u16(uVar7,0,0xff);
                        *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) = uVar5;
                      }
                      else if (param_1 == 0x1922) {
                        uVar7 = lib_mul_u16_shr16(v_thr_closed_tps2,0x9c18);
                        uVar5 = lib_clamp_u16(uVar7,0,0xff);
                        *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) = uVar5;
                      }
                      else if (param_1 == 0x1923) {
                        *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) = DAT_00d0a0._1_1_;
                      }
                      else {
                        if (param_1 == 0x1924) goto LAB_0cd7a6;
                        if (param_1 == 0x1925) {
                          uVar7 = lib_mul_u16_shr16(v_coil_dwell,0xda7);
                          uVar5 = lib_clamp_u16(uVar7,0,0xff);
                          *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) = uVar5;
                        }
                        else if (param_1 == 0x1926) {
                          _DAT_00e436 = v_fuel_base;
                          uVar7 = lib_mul_u16_shr16(v_fuel_base,0xda7);
                          uVar5 = lib_clamp_u16(uVar7,0,0xff);
                          *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) = uVar5;
                        }
                        else if (param_1 == 0x1928) {
                          *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) = v_ac_pressure;
                        }
                        else if (param_1 == 0x1929) {
                          sVar8 = lib_add_sat_s16(DAT_00d13e,0xc80);
                          uVar5 = lib_s16_shr2_to_u8_sat
                                            ((short)(((ushort)(sVar8 >> 3) >> 0xc) + sVar8) >> 4);
                          *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) = uVar5;
                        }
                        else if (param_1 == 0x192a) {
                          sVar8 = lib_add_sat_s16(v_esp_tq_red_min,0xc80);
                          uVar5 = lib_s16_shr2_to_u8_sat
                                            ((short)(((ushort)(sVar8 >> 3) >> 0xc) + sVar8) >> 4);
                          *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) = uVar5;
                        }
                        else if (param_1 == 0x192c) {
                          *(char *)((uint3)(param_2 & 0x3fff) + 0x70000) =
                               (char)((DAT_00f9c8 & 0x3ff) >> 2);
                        }
                        else if (param_1 == 0x192d) {
                          *(char *)((uint3)(param_2 & 0x3fff) + 0x70000) =
                               (char)((DAT_00f9c4 & 0x3ff) >> 2);
                        }
                        else if (param_1 == 0x1933) {
                          uVar7 = lib_div_u32_u16_rnd_sat(DAT_00e6d6,0,0x3c);
                          uVar5 = lib_u16_to_u8_sat(uVar7);
                          *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) = uVar5;
                        }
                        else if (param_1 == 0x1934) {
                          *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) = DAT_00cb23;
                        }
                        else if (param_1 == 0x1935) {
                          *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) = DAT_00cb24;
                        }
                        else if (param_1 == 0x1936) {
                          *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) = DAT_00cb25;
                        }
                        else if (param_1 == 0x1937) {
                          *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) = DAT_00cb26;
                        }
                        else if (param_1 == 0x1938) {
                          *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) = DAT_00cb27;
                        }
                        else if (param_1 == 0x1939) {
                          *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) = DAT_00cb29;
                        }
                        else if (param_1 == (short)&DAT_07193a) {
                          *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) = v_oil_lvl_status;
                        }
                        else if (param_1 == 0x193b) {
                          *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) = DAT_00cb28;
                        }
                        else if (param_1 == 0x193c) {
                          *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) = DAT_00c7e2;
                        }
                        else if (param_1 == 0x193d) {
                          uVar7 = lib_mul_u16_shr16n(DAT_00e0ae,0xc80,3);
                          uVar5 = lib_u16_to_u8_sat(uVar7);
                          *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) = uVar5;
                        }
                        else if (param_1 == 0x193e) {
                          *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) = DAT_00cc9c;
                        }
                        else if (param_1 == 0x193f) {
                          *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) = DAT_00cc9b;
                        }
                        else {
                          if (param_1 == 0x1940) {
                            DAT_00fdb2 = ((DAT_00fd48 & 0x100) >> 8) << 1;
                            goto LAB_0cd7a0;
                          }
                          if (param_1 == 0x2001) {
                            uVar5 = diag_scale_temp_obd(v_ect2);
                            *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) = uVar5;
                          }
                          else if (param_1 == 0x2003) {
                            uVar5 = diag_scale_temp_obd(v_thst_target);
                            *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) = uVar5;
                          }
                          else if (param_1 == (short)&DAT_072004) {
                            *(char *)((uint3)(param_2 & 0x3fff) + 0x70000) =
                                 (char)((ushort)v_thst_duty >> 8);
                          }
                          else if (param_1 == 0x2006) {
                            *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) = v_thst_state;
                          }
                          else {
                            if (param_1 == 0x2014) {
                              _DAT_00e436 = lib_mul_u16_shr15_sat(v_air_p_man,0x84aa);
                              goto LAB_0cda30;
                            }
                            if (param_1 == 0x201c) {
                              uVar7 = lib_mul_u16_shr16(v_air_p_amb,0x43f);
                              uVar5 = lib_u16_to_u8_sat(uVar7);
                              *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) = uVar5;
                            }
                            else if (param_1 == 0x201e) {
LAB_0cd25a:
                              uVar5 = obd_trim_pct_encode(v_lam_stft);
                              *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) = uVar5;
                            }
                            else if (param_1 == 0x2020) {
                              uVar7 = lib_muldiv_s16_trunc_sat(c_fuel_cons_trim - 0x80,32000,0x2000)
                              ;
                              uVar5 = lib_s16_to_s8_sat(uVar7);
                              *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) = uVar5;
                            }
                            else {
                              if (param_1 != (short)&PTR_DAT_072021) {
                                if (param_1 == 0x2024) {
                                  uVar5 = lib_add_sat_u8(0x3a,DAT_00d17f);
                                  bVar6 = lib_sub_sat_u8(uVar5,DAT_00d17e);
                                  goto LAB_0cd614;
                                }
                                if (param_1 == 0x2025) {
                                  _DAT_00e436 = lib_add_u16_s16_sat_u16(800,v_tq_act_eff >> 3);
                                }
                                else if (param_1 == 0x2026) {
                                  sVar8 = lib_sub_sat_s16(v_tq_act_eff,v_tq_target_capped);
                                  _DAT_00e436 = lib_add_u16_s16_sat_u16(800,sVar8 >> 3);
                                }
                                else if (param_1 == (short)&DAT_072266) {
                                  uVar11 = lib_mul_u32_u16_sat(0x86a0,1,v_misf_emiss_peak_dc);
                                  _DAT_00e436 = lib_div_u32_u16_rnd_sat
                                                          ((short)uVar11,
                                                           (short)((uint)uVar11 >> 0x10),2000);
                                }
                                else {
                                  if (param_1 != 0x2267) {
                                    if (param_1 == 4) {
                                      if (param_4 == '\0') {
                                        uVar5 = diag_scale_load_obd(v_air_charge_sens);
                                        *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) = uVar5
                                        ;
                                      }
                                      else {
                                        if ((v_obd_dc_flags & 4) == 0) goto LAB_0cdcd4;
                                        if (c_air_maf_en == '\0') {
                                          uVar5 = diag_scale_load_obd(DAT_00e1f6);
                                          *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) =
                                               uVar5;
                                        }
                                        else {
                                          uVar5 = diag_scale_load_obd(DAT_00e1e6);
                                          *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) =
                                               uVar5;
                                        }
                                      }
                                    }
                                    else if (param_1 == 5) {
                                      if (param_4 == '\0') {
                                        uVar5 = diag_scale_temp_obd(v_ect_raw);
                                        *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) = uVar5
                                        ;
                                      }
                                      else {
                                        if ((v_obd_dc_flags & 4) == 0) goto LAB_0cdcd4;
                                        uVar5 = diag_scale_temp_obd(DAT_00e1f2);
                                        *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) = uVar5
                                        ;
                                      }
                                    }
                                    else if (param_1 == 6) {
                                      if (param_4 == '\0') goto LAB_0cd25a;
                                      if ((v_obd_dc_flags & 4) == 0) goto LAB_0cdcd4;
                                      uVar5 = obd_trim_pct_encode(DAT_00e1ea);
                                      *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) = uVar5;
                                    }
                                    else if (param_1 == 7) {
                                      if (param_4 == '\0') {
                                        if ((v_lam_cl_flags & 1) == 0) {
                                          *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) =
                                               0x80;
                                        }
                                        else {
                                          uVar5 = obd_trim_pct_encode(v_lam_ltft_mul);
                                          *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) =
                                               uVar5;
                                        }
                                      }
                                      else {
                                        if ((v_obd_dc_flags & 4) == 0) goto LAB_0cdcd4;
                                        uVar5 = obd_trim_pct_encode(DAT_00e1ee);
                                        *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) = uVar5
                                        ;
                                      }
                                    }
                                    else if (param_1 == 0xb) {
                                      if (param_4 == '\0') {
                                        uVar9 = lib_mul_u16_shr16(v_map_pres,0x21f);
                                      }
                                      else {
                                        if ((v_obd_dc_flags & 4) == 0) goto LAB_0cdcd4;
                                        if (c_air_map_en == '\0') {
                                          uVar9 = lib_mul_u16_shr16(DAT_00e1e8,0x21f);
                                        }
                                        else {
                                          uVar9 = lib_mul_u16_shr16(DAT_00e1f4,0x21f);
                                        }
                                      }
                                      if (0xfe < uVar9) {
                                        uVar9 = 0xff;
                                      }
                                      *(char *)((uint3)(param_2 & 0x3fff) + 0x70000) = (char)uVar9;
                                    }
                                    else if (param_1 == 0xd) {
                                      if (param_4 == '\0') {
                                        *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) =
                                             v_vehicle_speed;
                                      }
                                      else {
                                        if ((v_obd_dc_flags & 4) == 0) goto LAB_0cdcd4;
                                        *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) =
                                             DAT_00e1f1;
                                      }
                                    }
                                    else if (param_1 == 0xe) {
                                      bVar6 = v_ign_adv;
                                      if ((param_4 != '\0') &&
                                         (bVar6 = DAT_00e1f8, (v_obd_dc_flags & 4) == 0))
                                      goto LAB_0cdcd4;
                                      DAT_00cb34 = ~bVar6;
                                      if (DAT_00cb34 < 0x17) {
                                        DAT_00cb34 = 0x17;
                                      }
                                      uVar5 = lib_mul_u8_shr8(DAT_00cb34,0xc0);
                                      DAT_00cb34 = lib_sub_sat_u16(0x110,uVar5);
                                      *(byte *)((uint3)(param_2 & 0x3fff) + 0x70000) = DAT_00cb34;
                                    }
                                    else if (param_1 == 0xf) {
                                      uVar5 = v_iat_raw;
                                      if ((param_4 != '\0') &&
                                         (uVar5 = DAT_00e1f9, (v_obd_dc_flags & 4) == 0))
                                      goto LAB_0cdcd4;
                                      uVar5 = diag_scale_temp_obd(uVar5);
                                      *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) = uVar5;
                                    }
                                    else if (param_1 == 0x11) {
                                      if (param_4 != '\0') goto LAB_0cdcd4;
LAB_0cd4e4:
                                      *(char *)((uint3)(param_2 & 0x3fff) + 0x70000) =
                                           (char)(v_tps1_raw >> 2);
                                    }
                                    else if (param_1 == 0x13) {
                                      if (param_4 != '\0') goto LAB_0cdcd4;
                                      *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) =
                                           c_obd_o2_present;
                                    }
                                    else if (param_1 == 0x1c) {
                                      if (param_4 != '\0') goto LAB_0cdcd4;
                                      *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) =
                                           c_obd_std_code;
                                    }
                                    else if (param_1 == 0x2e) {
                                      if (param_4 != '\0') goto LAB_0cdcd4;
                                      *(char *)((uint3)(param_2 & 0x3fff) + 0x70000) =
                                           (char)(DAT_00d07e >> 7);
                                    }
                                    else if (param_1 == 0x2f) {
                                      if (param_4 != '\0') goto LAB_0cdcd4;
                                      if (c_fuel_lvl_can_en == '\0') {
                                        uVar7 = lib_map1d_u16_x16(0xa048,0);
                                      }
                                      else {
                                        uVar7 = lib_map1d_u16_x8(0xa050,0);
                                      }
                                      uVar9 = lib_muldiv_u16_rnd_sat(0xff,_v_fuel_level_f,uVar7);
                                      if (uVar9 < 0x100) {
                                        uVar5 = lib_muldiv_u16_rnd_sat(0xff,_v_fuel_level_f,uVar7);
                                      }
                                      else {
                                        uVar5 = 0xff;
                                      }
                                      *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) = uVar5;
                                    }
                                    else if (param_1 == 0x45) {
                                      if (param_4 != '\0') goto LAB_0cdcd4;
                                      uVar9 = lib_sub_sat_u16(v_tps1_raw,v_thr_zero_tps1);
                                      *(char *)((uint3)(param_2 & 0x3fff) + 0x70000) =
                                           (char)(uVar9 >> 2);
                                    }
                                    else if (param_1 == 0x49) {
                                      if (param_4 != '\0') goto LAB_0cdcd4;
LAB_0cd500:
                                      *(char *)((uint3)(param_2 & 0x3fff) + 0x70000) =
                                           (char)(v_pedal1_adc >> 2);
                                    }
                                    else if (param_1 == 0x4a) {
                                      if (param_4 != '\0') goto LAB_0cdcd4;
LAB_0cd4f2:
                                      *(char *)((uint3)(param_2 & 0x3fff) + 0x70000) =
                                           (char)(v_pedal2_adc >> 2);
                                    }
                                    else if (param_1 == 0x4c) {
                                      if (param_4 != '\0') goto LAB_0cdcd4;
                                      uVar9 = lib_muldiv_u16_rnd_sat
                                                        (0xff,v_thr_setpoint,c_thr_sp_max);
                                      if (uVar9 < 0x100) {
                                        uVar5 = lib_muldiv_u16_rnd_sat
                                                          (0xff,v_thr_setpoint,c_thr_sp_max);
                                      }
                                      else {
                                        uVar5 = 0xff;
                                      }
                                      *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) = uVar5;
                                    }
                                    else if (param_1 == 0x1144) {
                                      *(char *)((uint3)(param_2 & 0x3fff) + 0x70000) =
                                           (char)((DAT_00f996 & 0x3ff) >> 2);
                                    }
                                    else if (param_1 == 0x114b) {
LAB_0cd7a6:
                                      *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) = 0;
                                    }
                                    else if (param_1 == 0x1155) {
                                      if (c_pid_1155_en == '\0') goto LAB_0cd7a6;
                                      *(char *)((uint3)(param_2 & 0x3fff) + 0x70000) =
                                           (char)(v_fuel_level_raw2 >> 1);
                                    }
                                    else if (param_1 == 0x1170) {
                                      *(char *)((uint3)(param_2 & 0x3fff) + 0x70000) =
                                           (char)(v_evap_valve_duty >> 7);
                                    }
                                    else if (param_1 == 0x1192) {
                                      uVar7 = lib_mul_u16_shr16(v_idle_target,0x147a);
                                      uVar5 = lib_clamp_u16(uVar7,0,0xff);
                                      *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) = uVar5;
                                    }
                                    else {
                                      if (param_1 == 0x119b) goto LAB_0cd7a6;
                                      if (param_1 == 0x12b9) {
                                        *(char *)((uint3)(param_2 & 0x3fff) + 0x70000) =
                                             (char)(v_tps2_raw >> 2);
                                      }
                                      else {
                                        if (param_1 == (short)&ax_evap_ctrl_transition_712ba)
                                        goto LAB_0cd4e4;
                                        if (param_1 == 0x12bc) goto LAB_0cd4f2;
                                        if (param_1 == 0x12bd) goto LAB_0cd500;
                                        if (param_1 == 0x1339) {
                                          *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) =
                                               DAT_00d341;
                                        }
                                        else if (param_1 == 0x137b) {
                                          uVar5 = diag_scale_ign_obd(v_knk_retard_cyl);
                                          *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) =
                                               uVar5;
                                        }
                                        else if (param_1 == 0x137c) {
                                          uVar5 = diag_scale_ign_obd(DAT_00ca5d);
                                          *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) =
                                               uVar5;
                                        }
                                        else if (param_1 == 0x137d) {
                                          uVar5 = diag_scale_ign_obd(DAT_00ca5b);
                                          *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) =
                                               uVar5;
                                        }
                                        else if (param_1 == 0x137e) {
                                          uVar5 = diag_scale_ign_obd(DAT_00ca5c);
                                          *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) =
                                               uVar5;
                                        }
                                        else if (param_1 == 0x1761) {
                                          *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) =
                                               DAT_00cb5e;
                                        }
                                        else if (param_1 == (short)&m_cru_ramp_resume_t_data) {
                                          *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) =
                                               v_cam_in_test_time_out;
                                        }
                                        else if (param_1 == 0x7201) {
                                          *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) =
                                               v_cam_in_test_time_back;
                                        }
                                        else if (param_1 == 0x7202) {
                                          *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) =
                                               v_cam_ex_test_time_out;
                                        }
                                        else if (param_1 == 0x7203) {
                                          *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) =
                                               v_cam_ex_test_time_back;
                                        }
                                        else if (param_1 == 0x7206) {
                                          *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) =
                                               v_cam_in_pos_filt;
                                        }
                                        else if (param_1 == 0x7207) {
                                          *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) =
                                               v_cam_ex_pos_filt;
                                        }
                                        else if (param_1 == 0x7208) {
                                          *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) =
                                               v_cam_in_test_state;
                                        }
                                        else if (param_1 == 0x7209) {
                                          *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) =
                                               v_cam_ex_test_state;
                                        }
                                        else if (param_1 == 0x7303) {
                                          *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) =
                                               (undefined1)v_cam_ctrl_state;
                                        }
                                        else if (param_1 == -0x1eff) {
                                          *(byte *)((uint3)(param_2 & 0x3fff) + 0x70000) =
                                               v_flt_count;
                                        }
                                        else {
                                          if (param_1 == -0x1efd) {
                                            v_flt_status_tmp = (ushort)DAT_00d1fe;
                                            if ((DAT_00d1fe & 0x80) == 0) {
                                              bVar6 = 0;
                                            }
                                            else {
                                              bVar6 = 0x80;
                                            }
                                            if ((DAT_00d1fe & 2) != 0) {
                                              bVar6 = bVar6 + 0x40;
                                            }
                                            if ((DAT_00d1fe & 0x10) != 0) {
                                              bVar6 = bVar6 + 0x20 |
                                                      (byte)(1 << (ushort)(((byte)DAT_00d1fc & 3) -
                                                                           1 & 3));
                                            }
                                          }
                                          else {
                                            if (param_1 != -0x1efb) {
                                              if (param_1 == -0x1ef6) goto LAB_0cd61a;
                                              if (param_1 == -0x1ef5) goto LAB_0cd622;
                                              if (param_1 == -0x1ef4) goto LAB_0cd63c;
                                              if (param_1 == -0x1ef3) goto LAB_0cd64e;
                                              if (param_1 == -0x1ef2) goto LAB_0cd660;
                                              if (param_1 == -0x1ef1) {
                                                uVar7 = lib_mul_u16_shr15_sat
                                                                  (v_thr_closed_tps1,0x9c18);
                                                uVar5 = lib_clamp_u16(uVar7,0,0xff);
                                                *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000)
                                                     = uVar5;
                                              }
                                              else if (param_1 == -0x1ef0) {
                                                uVar5 = lib_div_shl8_sat_u8(v_thr_setpoint,
                                                                            c_thr_sp_max);
                                                *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000)
                                                     = uVar5;
                                              }
                                              else if (param_1 == -0x1ee6) {
                                                *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000)
                                                     = uRam090110;
                                              }
                                              else if (param_1 == -0x1ee5) {
                                                *(byte *)((uint3)(param_2 & 0x3fff) + 0x70000) =
                                                     ~DAT_00cd2e;
                                              }
                                              else if (param_1 == -0x1edc) {
                                                *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000)
                                                     = v_lam_cmd;
                                              }
                                              else if (param_1 == -0x1eda) {
                                                *(char *)((uint3)(param_2 & 0x3fff) + 0x70000) =
                                                     (char)(v_thr_angle >> 6);
                                              }
                                              else if (param_1 == -0x1ed9) {
                                                *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000)
                                                     = v_mon_freeze_code;
                                              }
                                              else if (param_1 == -0x1ed8) {
                                                *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000)
                                                     = v_mon_freeze_1;
                                              }
                                              else if (param_1 == -0x1ed7) {
                                                *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000)
                                                     = v_mon_freeze_2;
                                              }
                                              else if (param_1 == -0x1ed6) {
                                                *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000)
                                                     = v_mon_freeze_3;
                                              }
                                              else if (param_1 == -0x1ed5) {
                                                *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000)
                                                     = v_mon_tq_permitted._1_1_;
                                              }
                                              else if (param_1 == -0x1ed4) {
                                                uVar5 = lib_clamp_u8(v_coil_time_f >> 3,0,0xff);
                                                *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000)
                                                     = uVar5;
                                              }
                                              else if (param_1 == -0x1ed3) {
                                                uVar5 = lib_clamp_u8(DAT_00d368 >> 3,0,0xff);
                                                *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000)
                                                     = uVar5;
                                              }
                                              else if (param_1 == -0x1ed2) {
                                                uVar5 = lib_clamp_u8(DAT_00d364 >> 3,0,0xff);
                                                *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000)
                                                     = uVar5;
                                              }
                                              else if (param_1 == -0x1ed1) {
                                                uVar5 = lib_clamp_u8(DAT_00d366 >> 3,0,0xff);
                                                *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000)
                                                     = uVar5;
                                              }
                                              else if (param_1 == -0x1dd7) {
                                                *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000)
                                                     = v_crk_err_weight;
                                              }
                                              else if (param_1 == -0xeff) {
                                                *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000)
                                                     = v_config_word._1_1_;
                                              }
                                              else {
                                                if (param_1 != -0xefd) {
                                                  if (param_1 == -0xeec) {
                                                    DAT_00fdb2 = ((DAT_00fd48 & 0x40) >> 6) << 5 |
                                                                 DAT_00fd74 & 0x40;
                                                    if (DAT_003d00 != -1) goto LAB_0cd778;
                                                  }
                                                  else {
                                                    if (param_1 != -0xeeb) {
                                                      if (param_1 == -0xeea) {
                                                        *(char *)((uint3)(param_2 & 0x3fff) +
                                                                 0x70000) =
                                                             (char)(_v_thr_adapt_flags >> 8);
                                                      }
                                                      else {
                                                        if (param_1 != -0xee9) {
                                                          if (param_1 == -0xee0) {
                                                            DAT_00fdb2 = (v_lam_oil_flags & 0x2000)
                                                                         >> 0xd;
                                                            goto LAB_0cd7a0;
                                                          }
                                                          if (param_1 == -0x1e01) goto LAB_0cd7a6;
                                                          if (param_1 == 2) {
                                                            if (param_4 != '\0') {
                                                              if ((v_obd_dc_flags & 4) == 0) {
                                                                *(undefined1 *)
                                                                 ((uint3)(param_2 & 0x3fff) +
                                                                 0x70000) = 0;
                                                                *(undefined1 *)
                                                                 ((uint3)(param_2 + 1 & 0x3fff) +
                                                                 0x70000) = 0;
                                                              }
                                                              else {
                                                                *(undefined1 *)
                                                                 ((uint3)(param_2 & 0x3fff) +
                                                                 0x70000) = v_obd_ff_buf;
                                                                *(undefined1 *)
                                                                 ((uint3)(param_2 + 1 & 0x3fff) +
                                                                 0x70000) = DAT_00e1e1;
                                                              }
                                                              goto LAB_0cdac4;
                                                            }
                                                            goto LAB_0cdcd4;
                                                          }
                                                          if (param_1 == 3) {
                                                            if (param_4 == '\0') {
                                                              uVar5 = diag_obd_fuel_sys_status();
                                                              *(undefined1 *)
                                                               ((uint3)(param_2 & 0x3fff) + 0x70000)
                                                                   = uVar5;
                                                            }
                                                            else {
                                                              if ((v_obd_dc_flags & 4) == 0)
                                                              goto LAB_0cdcd4;
                                                              *(undefined1 *)
                                                               ((uint3)(param_2 & 0x3fff) + 0x70000)
                                                                   = DAT_00e1e3;
                                                            }
                                                            *(undefined1 *)
                                                             ((uint3)(param_2 + 1 & 0x3fff) +
                                                             0x70000) = 0;
                                                            goto LAB_0cdac4;
                                                          }
                                                          if (param_1 != 0xc) {
                                                            if (param_1 == 0x10) {
                                                              if (param_4 == '\0') {
                                                                _DAT_00e436 = lib_mul_u16_shr16(
                                                  v_air_maf_flow,0xde38);
                                                  goto LAB_0cda30;
                                                  }
                                                  }
                                                  else if (param_1 == 0x3c) {
                                                    if (param_4 == '\0') {
                                                      uVar7 = lib_muldiv_u16_rnd_sat
                                                                        (v_cat_temp_scaled,10,0x40);
                                                      uVar7 = lib_add_sat_u16(uVar7,0x46);
                                                      goto LAB_0cd94a;
                                                    }
                                                  }
                                                  else if (param_1 == 0x14) {
                                                    if (param_4 == '\0') {
                                                      uVar5 = lib_mul_u8_u16_shr8_sat
                                                                        (v_lam_o2_up_adc >> 2,1000);
                                                      *(undefined1 *)
                                                       ((uint3)(param_2 & 0x3fff) + 0x70000) = uVar5
                                                      ;
                                                      uVar5 = obd_trim_pct_encode(v_lam_stft);
                                                      *(undefined1 *)
                                                       ((uint3)(param_2 + 1 & 0x3fff) + 0x70000) =
                                                           uVar5;
                                                      goto LAB_0cdac4;
                                                    }
                                                  }
                                                  else if (param_1 == 0x15) {
                                                    if (param_4 == '\0') {
                                                      uVar5 = lib_mul_u8_u16_shr8_sat
                                                                        (v_lam_o2_dn_adc >> 2,1000);
                                                      *(undefined1 *)
                                                       ((uint3)(param_2 & 0x3fff) + 0x70000) = uVar5
                                                      ;
                                                      goto LAB_0cd8c4;
                                                    }
                                                  }
                                                  else if (param_1 == 0x21) {
                                                    uVar7 = v_mil_distance_km;
                                                    if (param_4 == '\0') goto LAB_0cd94a;
                                                  }
                                                  else if (param_1 != 0x23) {
                                                    if (param_1 == 0x42) {
                                                      if (param_4 == '\0') {
                                                        uVar7 = lib_muldiv_u16_rnd_sat
                                                                          (v_ubatt,26000,0xff);
LAB_0cd94a:
                                                        *(char *)((uint3)(param_2 & 0x3fff) +
                                                                 0x70000) =
                                                             (char)((ushort)uVar7 >> 8);
                                                        *(char *)((uint3)(param_2 + 1 & 0x3fff) +
                                                                 0x70000) = (char)uVar7;
                                                        goto LAB_0cdac4;
                                                      }
                                                    }
                                                    else if (param_1 == 0x43) {
                                                      if (param_4 == '\0') {
                                                        if ((v_eng_flags & 1) == 0) {
                                                          uVar7 = lib_mul_sat_u16(0xff,4);
                                                          uVar7 = lib_muldiv_u16_u32_sat
                                                                            (v_air_charge_pred,uVar7
                                                                             ,(short)((uint)
                                                  c_air_init_charge_k * 0x15d2),
                                                  (short)((uint)c_air_init_charge_k * 0x15d2 >> 0x10
                                                         ),uVar7);
                                                  }
                                                  else {
                                                    uVar7 = 0;
                                                  }
                                                  goto LAB_0cd94a;
                                                  }
                                                  }
                                                  else {
                                                    if (param_1 != 0x44) {
                                                      if (param_1 == 0x1379) {
                                                        *(undefined1 *)
                                                         ((uint3)(param_2 & 0x3fff) + 0x70000) =
                                                             DAT_00f95d;
                                                        *(undefined1 *)
                                                         ((uint3)(param_2 + 1 & 0x3fff) + 0x70000) =
                                                             DAT_00f95c;
                                                      }
                                                      else if (param_1 == 0x7204) {
                                                        *(undefined1 *)
                                                         ((uint3)(param_2 & 0x3fff) + 0x70000) =
                                                             v_cam_in_park_corr._1_1_;
                                                        *(undefined1 *)
                                                         ((uint3)(param_2 + 1 & 0x3fff) + 0x70000) =
                                                             (undefined1)v_cam_in_park_corr;
                                                      }
                                                      else if (param_1 ==
                                                               (short)&m_road_drag_coeff_data) {
                                                        *(undefined1 *)
                                                         ((uint3)(param_2 & 0x3fff) + 0x70000) =
                                                             v_cam_ex_park_corr._1_1_;
                                                        *(undefined1 *)
                                                         ((uint3)(param_2 + 1 & 0x3fff) + 0x70000) =
                                                             (undefined1)v_cam_ex_park_corr;
                                                      }
                                                      else if (param_1 == 0x7302) {
                                                        uVar7 = lib_div_u32_u16_rnd_sat
                                                                          (v_odometer_lo,
                                                                           v_odometer_hi,0x20);
                                                        *(char *)((uint3)(param_2 & 0x3fff) +
                                                                 0x70000) =
                                                             (char)((ushort)uVar7 >> 8);
                                                        *(char *)((uint3)(param_2 + 1 & 0x3fff) +
                                                                 0x70000) = (char)uVar7;
                                                      }
                                                      else if (param_1 == -0x1dfe) {
                                                        *(undefined1 *)
                                                         ((uint3)(param_2 & 0x3fff) + 0x70000) =
                                                             DAT_00d206;
                                                        *(undefined1 *)
                                                         ((uint3)(param_2 + 1 & 0x3fff) + 0x70000) =
                                                             DAT_00d205;
                                                      }
                                                      else if (param_1 == -0x1dfc) {
                                                        *(undefined1 *)
                                                         ((uint3)(param_2 & 0x3fff) + 0x70000) =
                                                             DAT_00d226;
                                                        *(undefined1 *)
                                                         ((uint3)(param_2 + 1 & 0x3fff) + 0x70000) =
                                                             DAT_00d225;
                                                      }
                                                      else if (param_1 == -0x1de4) {
                                                        *(undefined1 *)
                                                         ((uint3)(param_2 & 0x3fff) + 0x70000) =
                                                             v_exh_temp._1_1_;
                                                        *(undefined1 *)
                                                         ((uint3)(param_2 + 1 & 0x3fff) + 0x70000) =
                                                             (undefined1)v_exh_temp;
                                                      }
                                                      else if (param_1 == -0x1de3) {
                                                        *(undefined1 *)
                                                         ((uint3)(param_2 & 0x3fff) + 0x70000) =
                                                             DAT_00e457;
                                                        *(undefined1 *)
                                                         ((uint3)(param_2 + 1 & 0x3fff) + 0x70000) =
                                                             v_exh_temp_target;
                                                      }
                                                      else if (param_1 == -0x1de2) {
                                                        *(undefined1 *)
                                                         ((uint3)(param_2 & 0x3fff) + 0x70000) =
                                                             DAT_00d385;
                                                        *(undefined1 *)
                                                         ((uint3)(param_2 + 1 & 0x3fff) + 0x70000) =
                                                             v_idle_adapt_0;
                                                      }
                                                      else if (param_1 == -0x1de1) {
                                                        *(undefined1 *)
                                                         ((uint3)(param_2 & 0x3fff) + 0x70000) =
                                                             DAT_00d389;
                                                        *(undefined1 *)
                                                         ((uint3)(param_2 + 1 & 0x3fff) + 0x70000) =
                                                             v_idle_adapt_2;
                                                      }
                                                      else {
                                                        if (param_1 != -0x1de0) {
                                                          if (param_1 == -0x1ddf) {
                                                            _DAT_00e436 = v_lam_ltft_add;
                                                          }
                                                          else {
                                                            if (param_1 != -0x1dde) {
                                                              if (param_1 == -0x1ddd) {
                                                                _DAT_00e438 = v_lam_stft;
                                                                uVar7 = _DAT_00e438;
                                                                DAT_00e439 = (undefined1)
                                                                             ((ushort)v_lam_stft >>
                                                                             8);
                                                                *(undefined1 *)
                                                                 ((uint3)(param_2 & 0x3fff) +
                                                                 0x70000) = DAT_00e439;
                                                                _DAT_00e438 = uVar7;
                                                                *(undefined1 *)
                                                                 ((uint3)(param_2 + 1 & 0x3fff) +
                                                                 0x70000) = DAT_00e438;
                                                              }
                                                              else if (param_1 == -0x1ddb) {
                                                                *(undefined1 *)
                                                                 ((uint3)(param_2 & 0x3fff) +
                                                                 0x70000) = v_air_charge_sens._1_1_;
                                                                *(undefined1 *)
                                                                 ((uint3)(param_2 + 1 & 0x3fff) +
                                                                 0x70000) = (undefined1)
                                                                            v_air_charge_sens;
                                                              }
                                                              else if (param_1 == -0x1dda) {
                                                                *(undefined1 *)
                                                                 ((uint3)(param_2 & 0x3fff) +
                                                                 0x70000) = DAT_00e751;
                                                                *(undefined1 *)
                                                                 ((uint3)(param_2 + 1 & 0x3fff) +
                                                                 0x70000) = v_rom_fault_src;
                                                              }
                                                              else if (param_1 == -0x1dd9) {
                                                                *(undefined1 *)
                                                                 ((uint3)(param_2 & 0x3fff) +
                                                                 0x70000) = v_rstcnt_a;
                                                                *(undefined1 *)
                                                                 ((uint3)(param_2 + 1 & 0x3fff) +
                                                                 0x70000) = DAT_00cf0f;
                                                              }
                                                              else if (param_1 == -0x1dd8) {
                                                                *(undefined1 *)
                                                                 ((uint3)(param_2 & 0x3fff) +
                                                                 0x70000) = v_rstcnt_mon;
                                                                *(undefined1 *)
                                                                 ((uint3)(param_2 + 1 & 0x3fff) +
                                                                 0x70000) = DAT_00cf10;
                                                              }
                                                              else if (param_1 == -0x1dd6) {
                                                                *(undefined1 *)
                                                                 ((uint3)(param_2 & 0x3fff) +
                                                                 0x70000) = DAT_00f751;
                                                                *(undefined1 *)
                                                                 ((uint3)(param_2 + 1 & 0x3fff) +
                                                                 0x70000) = v_crk_sync_err;
                                                              }
                                                              else if (param_1 == -0x1dd5) {
                                                                *(undefined1 *)
                                                                 ((uint3)(param_2 & 0x3fff) +
                                                                 0x70000) = DAT_00f72f;
                                                                *(undefined1 *)
                                                                 ((uint3)(param_2 + 1 & 0x3fff) +
                                                                 0x70000) = DAT_00f72e;
                                                              }
                                                              else if (param_1 == -0x1dbe) {
                                                                *(undefined1 *)
                                                                 ((uint3)(param_2 & 0x3fff) +
                                                                 0x70000) = DAT_00d341;
                                                                *(undefined1 *)
                                                                 ((uint3)(param_2 + 1 & 0x3fff) +
                                                                 0x70000) = v_fuel_level_f;
                                                              }
                                                              else {
                                                                if (param_1 != -0x1dbd) {
                                                                  if (param_1 == 0) {
                                                                    if (param_3 < 4)
                                                                    goto LAB_0cdcda;
                                                                    if (param_4 == '\0') {
                                                                      *(byte *)((uint3)(param_2 &
                                                                                       0x3fff) +
                                                                               0x70000) =
                                                                           c_obd_pid00_mask_b0 &
                                                                           0xbe;
                                                                      *(byte *)((uint3)(param_2 + 1
                                                                                       & 0x3fff) +
                                                                               0x70000) =
                                                                           c_obd_pid00_mask_b1 &
                                                                           0x1f;
                                                                      *(byte *)((uint3)(param_2 + 2
                                                                                       & 0x3fff) +
                                                                               0x70000) =
                                                                           c_obd_pid00_mask_b2 &
                                                                           0xb8;
                                                                      *(byte *)((uint3)(param_2 + 3
                                                                                       & 0x3fff) +
                                                                               0x70000) =
                                                                           c_obd_pid00_mask_b3 &
                                                                           0x11;
                                                                    }
                                                                    else {
                                                                      *(byte *)((uint3)(param_2 &
                                                                                       0x3fff) +
                                                                               0x70000) =
                                                                           c_obd_m02_pid00_mask_b0 &
                                                                           0x7e;
                                                                      *(byte *)((uint3)(param_2 + 1
                                                                                       & 0x3fff) +
                                                                               0x70000) =
                                                                           c_obd_m02_pid00_mask_b1 &
                                                                           0x1e;
LAB_0cdcc6:
                                                                      *(undefined1 *)
                                                                       ((uint3)(param_2 + 2 & 0x3fff
                                                                               ) + 0x70000) = 0;
                                                                      *(undefined1 *)
                                                                       ((uint3)(param_2 + 3 & 0x3fff
                                                                               ) + 0x70000) = 0;
                                                                    }
LAB_0cdcd0:
                                                                    iVar3 = CONCAT22(_DAT_00e43c,
                                                                                     _DAT_00e43a);
                                                                    uVar7 = 4;
                                                                    goto LAB_0cdcde;
                                                                  }
                                                                  if (param_1 == 1) {
                                                                    if ((3 < param_3) &&
                                                                       (param_4 == '\0')) {
                                                                      bVar10 = 0;
                                                                      bVar6 = 0;
                                                                      if (v_flt_count != 0) {
                                                                        do {
                                                                          uVar9 = (ushort)bVar10 *
                                                                                  0x20 + 0xd1fa;
                                                                          if ((((&v_flt_id_state)
                                                                                [(uint3)*(byte *)((
                                                  uint3)(uVar9 & 0x3fff) + 0x70000) * 2] & 4) != 0)
                                                  && (uVar9 = obd_fault_symptom_flags
                                                                        (*(undefined1 *)
                                                                          ((uint3)(uVar9 & 0x3fff) +
                                                                          0x70000)),
                                                     (uVar9 & 8) != 0)) {
                                                    bVar6 = bVar6 + 1;
                                                  }
                                                  bVar10 = bVar10 + 1;
                                                  } while (bVar10 < v_flt_count);
                                                  }
                                                  uVar9 = obd_mil_status_summary();
                                                  if ((uVar9 & 4) == 0) {
                                                    *(byte *)((uint3)(param_2 & 0x3fff) + 0x70000) =
                                                         bVar6 & 0x7f;
                                                  }
                                                  else {
                                                    *(byte *)((uint3)(param_2 & 0x3fff) + 0x70000) =
                                                         bVar6 | 0x80;
                                                  }
                                                  *(undefined1 *)
                                                   ((uint3)(param_2 + 1 & 0x3fff) + 0x70000) = 7;
                                                  *(undefined1 *)
                                                   ((uint3)(param_2 + 2 & 0x3fff) + 0x70000) =
                                                       c_obd_mon_support;
                                                  bVar6 = 0;
                                                  do {
                                                    bVar1 = ((&v_flt_not_complete)[DAT_072058 >> 4]
                                                            & 1 << (ushort)(DAT_072058 & 0xf)) != 0;
                                                    if (bVar1) {
                                                      bVar6 = 1;
                                                    }
                                                  } while (bVar1 == true);
                                                  do {
                                                    bVar1 = ((&v_flt_not_complete)[DAT_07205a >> 4]
                                                            & 1 << (ushort)(DAT_07205a & 0xf)) != 0;
                                                    if (bVar1) {
                                                      bVar6 = bVar6 | 4;
                                                    }
                                                  } while (bVar1 == true);
                                                  bVar10 = 0;
                                                  do {
                                                    if (((&v_flt_not_complete)
                                                         [*(byte *)((uint3)(bVar10 + 0xa05c & 0x3fff
                                                                           ) + 0x70000) >> 4] &
                                                        1 << (ushort)(*(byte *)((uint3)(bVar10 + 
                                                  0xa05c & 0x3fff) + 0x70000) & 0xf)) != 0) {
                                                    bVar6 = bVar6 | 0x20;
                                                    bVar10 = 6;
                                                  }
                                                  bVar10 = bVar10 + 1;
                                                  } while (bVar10 < 6);
                                                  bVar10 = 0;
                                                  do {
                                                    if (((&v_flt_not_complete)
                                                         [*(byte *)((uint3)(bVar10 + 0xa063 & 0x3fff
                                                                           ) + 0x70000) >> 4] &
                                                        1 << (ushort)(*(byte *)((uint3)(bVar10 + 
                                                  0xa063 & 0x3fff) + 0x70000) & 0xf)) != 0) {
                                                    bVar6 = bVar6 | 0x40;
                                                    bVar10 = 2;
                                                  }
                                                  bVar10 = bVar10 + 1;
                                                  } while (bVar10 < 2);
                                                  *(byte *)((uint3)(param_2 + 3 & 0x3fff) + 0x70000)
                                                       = bVar6;
                                                  goto LAB_0cdcd0;
                                                  }
                                                  }
                                                  else if (param_1 == 0x20) {
                                                    if ((3 < param_3) && (param_4 == '\0')) {
                                                      *(byte *)((uint3)(param_2 & 0x3fff) + 0x70000)
                                                           = c_obd_pid20_mask_b0 & 0x80;
                                                      *(byte *)((uint3)(param_2 + 1 & 0x3fff) +
                                                               0x70000) = c_obd_pid20_mask_b1 & 6;
                                                      *(undefined1 *)
                                                       ((uint3)(param_2 + 2 & 0x3fff) + 0x70000) = 0
                                                      ;
                                                      *(byte *)((uint3)(param_2 + 3 & 0x3fff) +
                                                               0x70000) = c_obd_pid20_mask_b3 & 0x11
                                                      ;
                                                      goto LAB_0cdcd0;
                                                    }
                                                  }
                                                  else if (((param_1 == 0x40) && (3 < param_3)) &&
                                                          (param_4 == '\0')) {
                                                    *(byte *)((uint3)(param_2 & 0x3fff) + 0x70000) =
                                                         c_obd_pid40_mask_b0 & 0x78;
                                                    *(byte *)((uint3)(param_2 + 1 & 0x3fff) +
                                                             0x70000) = c_obd_pid40_mask_b1 & 0xd0;
                                                    goto LAB_0cdcc6;
                                                  }
                                                  goto LAB_0cdcd4;
                                                  }
                                                  *(undefined1 *)
                                                   ((uint3)(param_2 & 0x3fff) + 0x70000) =
                                                       v_air_baro_nvm._1_1_;
                                                  *(undefined1 *)
                                                   ((uint3)(param_2 + 1 & 0x3fff) + 0x70000) =
                                                       (undefined1)v_air_baro_nvm;
                                                  }
                                                  goto LAB_0cdac4;
                                                  }
                                                  _DAT_00e436 = v_lam_ltft_mul;
                                                  }
                                                  goto LAB_0cda30;
                                                  }
                                                  *(undefined1 *)
                                                   ((uint3)(param_2 & 0x3fff) + 0x70000) =
                                                       DAT_00d38b;
                                                  *(undefined1 *)
                                                   ((uint3)(param_2 + 1 & 0x3fff) + 0x70000) =
                                                       v_idle_adapt_ac_f;
                                                  }
                                                  goto LAB_0cdac4;
                                                  }
                                                  if (param_4 == '\0') {
                                                    uVar7 = lib_shl_sat_u16(v_lam_w,5);
                                                    goto LAB_0cd94a;
                                                  }
                                                  }
                                                  }
LAB_0cdcd4:
                                                  *(undefined1 *)
                                                   ((uint3)(param_2 & 0x3fff) + 0x70000) = 0xaa;
                                                  goto LAB_0cdcda;
                                                  }
                                                  if (param_4 == '\0') {
                                                    if (0x3fff < v_rpm) {
                                                      *(undefined1 *)
                                                       ((uint3)(param_2 & 0x3fff) + 0x70000) = 0xff;
LAB_0cd8c4:
                                                      *(undefined1 *)
                                                       ((uint3)(param_2 + 1 & 0x3fff) + 0x70000) =
                                                           0xff;
                                                      goto LAB_0cdac4;
                                                    }
                                                    _DAT_00e436 = v_rpm << 2;
                                                  }
                                                  else {
                                                    if ((v_obd_dc_flags & 4) == 0) goto LAB_0cdcd4;
                                                    _DAT_00e436 = DAT_00e1e4 << 2;
                                                  }
                                                  goto LAB_0cda30;
                                                  }
                                                  *(undefined1 *)
                                                   ((uint3)(param_2 & 0x3fff) + 0x70000) =
                                                       v_thr_adapt_flags;
                                                  }
                                                  goto LAB_0cd7aa;
                                                  }
                                                  DAT_00fdb2 = (v_eng_flags2 & 0x4000) >> 0xe;
                                                  }
                                                  goto LAB_0cd7a0;
                                                }
                                                *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000)
                                                     = v_can_netcfg._1_1_;
                                              }
                                              goto LAB_0cd7aa;
                                            }
                                            v_flt_status_tmp = (ushort)DAT_00d21e;
                                            if ((DAT_00d21e & 0x80) == 0) {
                                              bVar6 = 0;
                                            }
                                            else {
                                              bVar6 = 0x80;
                                            }
                                            if ((DAT_00d21e & 2) != 0) {
                                              bVar6 = bVar6 + 0x40;
                                            }
                                            if ((DAT_00d21e & 0x10) != 0) {
                                              bVar6 = bVar6 + 0x20 |
                                                      (byte)(1 << (ushort)((DAT_00d21c & 3) - 1 & 3)
                                                            );
                                            }
                                          }
LAB_0cd614:
                                          *(byte *)((uint3)(param_2 & 0x3fff) + 0x70000) = bVar6;
                                        }
                                      }
                                    }
                                    goto LAB_0cd7aa;
                                  }
                                  uVar11 = lib_mul_u32_u16_sat(0x86a0,1,v_misf_cat_peak_dc);
                                  _DAT_00e436 = lib_div_u32_u16_rnd_sat
                                                          ((short)uVar11,
                                                           (short)((uint)uVar11 >> 0x10),
                                                           c_misf_cat_sum_thresh);
                                }
LAB_0cda30:
                                *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) = DAT_00e437;
                                *(undefined1 *)((uint3)(param_2 + 1 & 0x3fff) + 0x70000) =
                                     DAT_00e436;
                                goto LAB_0cdac4;
                              }
                              *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) =
                                   v_cru_cancel_status;
                            }
                          }
                        }
                      }
                      goto LAB_0cd7aa;
                    }
                    DAT_00fdb2 = (ushort)((v_cru_switch_bits & 1) != 0);
                    if ((v_cru_switch_bits & 2) != 0) {
                      DAT_00fdb2 = DAT_00fdb2 | 2;
                    }
                    uVar9 = (PSW & 8) >> 3 ^ 1;
                    DAT_00fdb2 = DAT_00fdb2 | uVar9 << 2 | ((v_drv_flags & 0x100) >> 8) << 3;
                    if ((v_drv_flags & 0x200) != 0) {
                      DAT_00fdb2 = DAT_00fdb2 | 0x10;
                    }
                    if (v_trans_mode == '\0') {
                      uVar2 = (v_drv_flags & 0x80) >> 7;
                    }
                    else {
                      uVar2 = (v_start_gear_flags & 0x40) >> 6 ^ 1;
                      uVar9 = uVar2;
                    }
                    PSW = PSW & 0xffbf | uVar9 << 6;
                    DAT_00fdb2 = DAT_00fdb2 | uVar2 << 5;
                    if ((c_cru_vmin < v_veh_speed_f) && (v_veh_speed_f < c_cru_vmax)) {
                      DAT_00fdb2 = DAT_00fdb2 | 0x40;
                    }
                    if (v_cru_ctrl_state == '\x02') goto LAB_0cd778;
                  }
                }
              }
            }
LAB_0cd7a0:
            *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) = (undefined1)DAT_00fdb2;
          }
LAB_0cd7aa:
          iVar3 = CONCAT22(_DAT_00e43c,_DAT_00e43a);
          uVar7 = 1;
          goto LAB_0cdcde;
        }
        *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000) = v_can_netcfg._1_1_;
        *(undefined1 *)((uint3)(param_2 + 1 & 0x3fff) + 0x70000) = (undefined1)v_can_netcfg;
      }
LAB_0cdac4:
      iVar3 = CONCAT22(_DAT_00e43c,_DAT_00e43a);
      uVar7 = 2;
      goto LAB_0cdcde;
    }
    if (2 < param_3) {
      iVar3 = (uint)DAT_00d1f6 * 6;
      goto LAB_0ccb50;
    }
  }
LAB_0cdcda:
  uVar7 = 0xfe;
  iVar3 = CONCAT22(_DAT_00e43c,_DAT_00e43a);
LAB_0cdcde:
  _DAT_00e43c = (undefined2)((uint)iVar3 >> 0x10);
  _DAT_00e43a = (undefined2)iVar3;
  return uVar7;
}


/* ---- disassembly ----
0cc570  mov [-r0],r9
0cc572  mov [-r0],r8
0cc574  mov [-r0],r7
0cc576  mov [-r0],r6
0cc578  sub r0,#0x2
0cc57a  mov r9,r13
0cc57c  mov r1,r15
0cc57e  mov r2,r14
0cc580  mov r13,0xf5ec
0cc584  cmp r12,#0x1901
0cc588  jmpa cc_EQ,0x0ccb10
0cc58c  cmp r12,#0x1902
0cc590  jmpa cc_EQ,0x0ccb32
0cc594  cmp r12,#0x1905
0cc598  jmpa cc_EQ,0x0ccb6a
0cc59c  cmp r12,#0x1906
0cc5a0  jmpa cc_EQ,0x0ccb7a
0cc5a4  cmp r12,#0x1907
0cc5a8  jmpa cc_EQ,0x0ccb8a
0cc5ac  cmp r12,#0x1908
0cc5b0  jmpa cc_EQ,0x0ccb92
0cc5b4  cmp r12,#0x190a
0cc5b8  jmpa cc_EQ,0x0ccb9a
0cc5bc  cmp r12,#0x190b
0cc5c0  jmpa cc_EQ,0x0ccbca
0cc5c4  cmp r12,#0x190c
0cc5c8  jmpa cc_EQ,0x0ccbd2
0cc5cc  cmp r12,#0x190d
0cc5d0  jmpa cc_EQ,0x0ccc10
0cc5d4  cmp r12,#0x190e
0cc5d8  jmpa cc_EQ,0x0ccc5e
0cc5dc  cmp r12,#0x190f
0cc5e0  jmpa cc_EQ,0x0ccc7c
0cc5e4  cmp r12,#0x1910
0cc5e8  jmpa cc_EQ,0x0cccbe
0cc5ec  cmp r12,#0x1911
0cc5f0  jmpa cc_EQ,0x0cccc6
0cc5f4  cmp r12,#0x1912
0cc5f8  jmpa cc_EQ,0x0ccd6c
0cc5fc  cmp r12,#0x1913
0cc600  jmpa cc_EQ,0x0cce1a
0cc604  cmp r12,#0x1914
0cc608  jmpa cc_EQ,0x0cce22
0cc60c  cmp r12,#0x1915
0cc610  jmpa cc_EQ,0x0cce6e
0cc614  cmp r12,#0x1916
0cc618  jmpa cc_EQ,0x0cced4
0cc61c  cmp r12,#0x1917
0cc620  jmpa cc_EQ,0x0ccedc
0cc624  cmp r12,#0x1918
0cc628  jmpa cc_EQ,0x0ccefa
0cc62c  cmp r12,#0x1919
0cc630  jmpa cc_EQ,0x0ccf1a
0cc634  cmp r12,#0x191a
0cc638  jmpa cc_EQ,0x0cd61a
0cc63c  cmp r12,#0x191b
0cc640  jmpa cc_EQ,0x0cd622
0cc644  cmp r12,#0x191c
0cc648  jmpa cc_EQ,0x0cd63c
0cc64c  cmp r12,#0x191e
0cc650  jmpa cc_EQ,0x0ccf22
0cc654  cmp r12,#0x191f
0cc658  jmpa cc_EQ,0x0cd64e
0cc65c  cmp r12,#0x1920
0cc660  jmpa cc_EQ,0x0cd660
0cc664  cmp r12,#0x1921
0cc668  jmpa cc_EQ,0x0ccf30
0cc66c  cmp r12,#0x1922
0cc670  jmpa cc_EQ,0x0ccf4e
0cc674  cmp r12,#0x1923
0cc678  jmpa cc_EQ,0x0ccf6c
0cc67c  cmp r12,#0x1924
0cc680  jmpa cc_EQ,0x0cd7a6
0cc684  cmp r12,#0x1925
0cc688  jmpa cc_EQ,0x0ccf74
0cc68c  cmp r12,#0x1926
0cc690  jmpa cc_EQ,0x0ccf92
0cc694  cmp r12,#0x1928
0cc698  jmpa cc_EQ,0x0ccfb6
0cc69c  cmp r12,#0x1929
0cc6a0  jmpa cc_EQ,0x0ccfbe
0cc6a4  cmp r12,#0x192a
0cc6a8  jmpa cc_EQ,0x0ccfe0
0cc6ac  cmp r12,#0x192c
0cc6b0  jmpa cc_EQ,0x0cd002
0cc6b4  cmp r12,#0x192d
0cc6b8  jmpa cc_EQ,0x0cd014
0cc6bc  cmp r12,#0x1933
0cc6c0  jmpa cc_EQ,0x0cd026
0cc6c4  cmp r12,#0x1934
0cc6c8  jmpa cc_EQ,0x0cd040
0cc6cc  cmp r12,#0x1935
0cc6d0  jmpa cc_EQ,0x0cd048
0cc6d4  cmp r12,#0x1936
0cc6d8  jmpa cc_EQ,0x0cd050
0cc6dc  cmp r12,#0x1937
0cc6e0  jmpa cc_EQ,0x0cd058
0cc6e4  cmp r12,#0x1938
0cc6e8  jmpa cc_EQ,0x0cd060
0cc6ec  cmp r12,#0x1939
0cc6f0  jmpa cc_EQ,0x0cd068
0cc6f4  cmp r12,#0x193a
0cc6f8  jmpa cc_EQ,0x0cd070
0cc6fc  cmp r12,#0x193b
0cc700  jmpa cc_EQ,0x0cd078
0cc704  cmp r12,#0x193c
0cc708  jmpa cc_EQ,0x0cd080
0cc70c  cmp r12,#0x193d
0cc710  jmpa cc_EQ,0x0cd088
0cc714  cmp r12,#0x193e
0cc718  jmpa cc_EQ,0x0cd0a2
0cc71c  cmp r12,#0x193f
0cc720  jmpa cc_EQ,0x0cd0aa
0cc724  cmp r12,#0x1940
0cc728  jmpa cc_EQ,0x0cd0b2
0cc72c  cmp r12,#0x2001
0cc730  jmpa cc_EQ,0x0cd0be
0cc734  cmp r12,#0x2003
0cc738  jmpa cc_EQ,0x0cd0cc
0cc73c  cmp r12,#0x2004
0cc740  jmpa cc_EQ,0x0cd0da
0cc744  cmp r12,#0x2006
0cc748  jmpa cc_EQ,0x0cd0e8
0cc74c  cmp r12,#0x2014
0cc750  jmpa cc_EQ,0x0cd0f0
0cc754  cmp r12,#0x201c
0cc758  jmpa cc_EQ,0x0cd104
0cc75c  cmp r12,#0x201e
0cc760  jmpa cc_EQ,0x0cd25a
0cc764  cmp r12,#0x2020
0cc768  jmpa cc_EQ,0x0cd11c
0cc76c  cmp r12,#0x2021
0cc770  jmpa cc_EQ,0x0cd13c
0cc774  cmp r12,#0x2024
0cc778  jmpa cc_EQ,0x0cd144
0cc77c  cmp r12,#0x2025
0cc780  jmpa cc_EQ,0x0cd162
0cc784  cmp r12,#0x2026
0cc788  jmpa cc_EQ,0x0cd178
0cc78c  cmp r12,#0x2266
0cc790  jmpa cc_EQ,0x0cd198
0cc794  cmp r12,#0x2267
0cc798  jmpa cc_EQ,0x0cd1ba
0cc79c  cmp r12,#0x4
0cc79e  jmpa cc_EQ,0x0cd1dc
0cc7a2  cmp r12,#0x5
0cc7a4  jmpa cc_EQ,0x0cd218
0cc7a8  cmp r12,#0x6
0cc7aa  jmpa cc_EQ,0x0cd240
0cc7ae  cmp r12,#0x7
0cc7b0  jmpa cc_EQ,0x0cd268
0cc7b4  cmp r12,#0xb
0cc7b8  jmpa cc_EQ,0x0cd29e
0cc7bc  cmp r12,#0xd
0cc7c0  jmpa cc_EQ,0x0cd2f2
0cc7c4  cmp r12,#0xe
0cc7c8  jmpa cc_EQ,0x0cd30e
0cc7cc  cmp r12,#0xf
0cc7d0  jmpa cc_EQ,0x0cd364
0cc7d4  cmp r12,#0x11
0cc7d8  jmpa cc_EQ,0x0cd386
0cc7dc  cmp r12,#0x13
0cc7e0  jmpa cc_EQ,0x0cd390
0cc7e4  cmp r12,#0x1c
0cc7e8  jmpa cc_EQ,0x0cd39e
0cc7ec  cmp r12,#0x2e
0cc7f0  jmpa cc_EQ,0x0cd3ac
0cc7f4  cmp r12,#0x2f
0cc7f8  jmpa cc_EQ,0x0cd3c0
0cc7fc  cmp r12,#0x45
0cc800  jmpa cc_EQ,0x0cd418
0cc804  cmp r12,#0x49
0cc808  jmpa cc_EQ,0x0cd432
0cc80c  cmp r12,#0x4a
0cc810  jmpa cc_EQ,0x0cd43c
0cc814  cmp r12,#0x4c
0cc818  jmpa cc_EQ,0x0cd446
0cc81c  cmp r12,#0x1144
0cc820  jmpa cc_EQ,0x0cd482
0cc824  cmp r12,#0x114b
0cc828  jmpa cc_EQ,0x0cd7a6
0cc82c  cmp r12,#0x1155
0cc830  jmpa cc_EQ,0x0cd494
0cc834  cmp r12,#0x1170
0cc838  jmpa cc_EQ,0x0cd4aa
0cc83c  cmp r12,#0x1192
0cc840  jmpa cc_EQ,0x0cd4b8
0cc844  cmp r12,#0x119b
0cc848  jmpa cc_EQ,0x0cd7a6
0cc84c  cmp r12,#0x12b9
0cc850  jmpa cc_EQ,0x0cd4d6
0cc854  cmp r12,#0x12ba
0cc858  jmpa cc_EQ,0x0cd4e4
0cc85c  cmp r12,#0x12bc
0cc860  jmpa cc_EQ,0x0cd4f2
0cc864  cmp r12,#0x12bd
0cc868  jmpa cc_EQ,0x0cd500
0cc86c  cmp r12,#0x1339
0cc870  jmpa cc_EQ,0x0cd50e
0cc874  cmp r12,#0x137b
0cc878  jmpa cc_EQ,0x0cd516
0cc87c  cmp r12,#0x137c
0cc880  jmpa cc_EQ,0x0cd524
0cc884  cmp r12,#0x137d
0cc888  jmpa cc_EQ,0x0cd532
0cc88c  cmp r12,#0x137e
0cc890  jmpa cc_EQ,0x0cd540
0cc894  cmp r12,#0x1761
0cc898  jmpa cc_EQ,0x0cd54e
0cc89c  cmp r12,#0x7200
0cc8a0  jmpa cc_EQ,0x0cd556
0cc8a4  cmp r12,#0x7201
0cc8a8  jmpa cc_EQ,0x0cd55e
0cc8ac  cmp r12,#0x7202
0cc8b0  jmpa cc_EQ,0x0cd566
0cc8b4  cmp r12,#0x7203
0cc8b8  jmpa cc_EQ,0x0cd56e
0cc8bc  cmp r12,#0x7206
0cc8c0  jmpa cc_EQ,0x0cd576
0cc8c4  cmp r12,#0x7207
0cc8c8  jmpa cc_EQ,0x0cd57e
0cc8cc  cmp r12,#0x7208
0cc8d0  jmpa cc_EQ,0x0cd586
0cc8d4  cmp r12,#0x7209
0cc8d8  jmpa cc_EQ,0x0cd58e
0cc8dc  cmp r12,#0x7303
0cc8e0  jmpa cc_EQ,0x0cd596
0cc8e4  cmp r12,#0xe101
0cc8e8  jmpa cc_EQ,0x0cd59e
0cc8ec  cmp r12,#0xe103
0cc8f0  jmpa cc_EQ,0x0cd5a6
0cc8f4  cmp r12,#0xe105
0cc8f8  jmpa cc_EQ,0x0cd5de
0cc8fc  cmp r12,#0xe10a
0cc900  jmpa cc_EQ,0x0cd61a
0cc904  cmp r12,#0xe10b
0cc908  jmpa cc_EQ,0x0cd622
0cc90c  cmp r12,#0xe10c
0cc910  jmpa cc_EQ,0x0cd63c
0cc914  cmp r12,#0xe10d
0cc918  jmpa cc_EQ,0x0cd64e
0cc91c  cmp r12,#0xe10e
0cc920  jmpa cc_EQ,0x0cd660
0cc924  cmp r12,#0xe10f
0cc928  jmpa cc_EQ,0x0cd668
0cc92c  cmp r12,#0xe110
0cc930  jmpa cc_EQ,0x0cd686
0cc934  cmp r12,#0xe11a
0cc938  jmpa cc_EQ,0x0cd698
0cc93c  cmp r12,#0xe11b
0cc940  jmpa cc_EQ,0x0cd6a0
0cc944  cmp r12,#0xe124
0cc948  jmpa cc_EQ,0x0cd6ac
0cc94c  cmp r12,#0xe126
0cc950  jmpa cc_EQ,0x0cd6b4
0cc954  cmp r12,#0xe127
0cc958  jmpa cc_EQ,0x0cd6c2
0cc95c  cmp r12,#0xe128
0cc960  jmpa cc_EQ,0x0cd6ca
0cc964  cmp r12,#0xe129
0cc968  jmpa cc_EQ,0x0cd6d2
0cc96c  cmp r12,#0xe12a
0cc970  jmpa cc_EQ,0x0cd6da
0cc974  cmp r12,#0xe12b
0cc978  jmpa cc_EQ,0x0cd6e2
0cc97c  cmp r12,#0xe12c
0cc980  jmpa cc_EQ,0x0cd6ea
0cc984  cmp r12,#0xe12d
0cc988  jmpa cc_EQ,0x0cd700
0cc98c  cmp r12,#0xe12e
0cc990  jmpa cc_EQ,0x0cd716
0cc994  cmp r12,#0xe12f
0cc998  jmpa cc_EQ,0x0cd72c
0cc99c  cmp r12,#0xe229
0cc9a0  jmpa cc_EQ,0x0cd740
0cc9a4  cmp r12,#0xf101
0cc9a8  jmpa cc_EQ,0x0cd746
0cc9ac  cmp r12,#0xf103
0cc9b0  jmpa cc_EQ,0x0cd752
0cc9b4  cmp r12,#0xf114
0cc9b8  jmpa cc_EQ,0x0cd75e
0cc9bc  cmp r12,#0xf115
0cc9c0  jmpa cc_EQ,0x0cd77c
0cc9c4  cmp r12,#0xf116
0cc9c8  jmpa cc_EQ,0x0cd786
0cc9cc  cmp r12,#0xf117
0cc9d0  jmpa cc_EQ,0x0cd792
0cc9d4  cmp r12,#0xf120
0cc9d8  jmpa cc_EQ,0x0cd798
0cc9dc  cmp r12,#0xe1ff
0cc9e0  jmpa cc_EQ,0x0cd7a6
0cc9e4  cmp r12,#0x2
0cc9e6  jmpa cc_EQ,0x0cd7b0
0cc9ea  cmp r12,#0x3
0cc9ec  jmpa cc_EQ,0x0cd7d8
0cc9f0  cmp r12,#0xc
0cc9f4  jmpa cc_EQ,0x0cd804
0cc9f8  cmp r12,#0x10
0cc9fc  jmpa cc_EQ,0x0cd844
0cca00  cmp r12,#0x3c
0cca04  jmpa cc_EQ,0x0cd85e
0cca08  cmp r12,#0x14
0cca0c  jmpa cc_EQ,0x0cd882
0cca10  cmp r12,#0x15
0cca14  jmpa cc_EQ,0x0cd8aa
0cca18  cmp r12,#0x21
0cca1c  jmpa cc_EQ,0x0cd8ce
0cca20  cmp r12,#0x23
0cca24  jmpa cc_EQ,0x0cdcd4
0cca28  cmp r12,#0x42
0cca2c  jmpa cc_EQ,0x0cd8da
0cca30  cmp r12,#0x43
0cca34  jmpa cc_EQ,0x0cd8f4
0cca38  cmp r12,#0x44
0cca3c  jmpa cc_EQ,0x0cd938
0cca40  cmp r12,#0x1379
0cca44  jmpa cc_EQ,0x0cd95c
0cca48  cmp r12,#0x7204
0cca4c  jmpa cc_EQ,0x0cd96c
0cca50  cmp r12,#0x7205
0cca54  jmpa cc_EQ,0x0cd97c
0cca58  cmp r12,#0x7302
0cca5c  jmpa cc_EQ,0x0cd98c
0cca60  cmp r12,#0xe202
0cca64  jmpa cc_EQ,0x0cd9ae
0cca68  cmp r12,#0xe204
0cca6c  jmpa cc_EQ,0x0cd9be
0cca70  cmp r12,#0xe21c
0cca74  jmpa cc_EQ,0x0cd9ce
0cca78  cmp r12,#0xe21d
0cca7c  jmpa cc_EQ,0x0cd9de
0cca80  cmp r12,#0xe21e
0cca84  jmpa cc_EQ,0x0cd9ee
0cca88  cmp r12,#0xe21f
0cca8c  jmpa cc_EQ,0x0cd9fe
0cca90  cmp r12,#0xe220
0cca94  jmpa cc_EQ,0x0cda0e
0cca98  cmp r12,#0xe221
0cca9c  jmpa cc_EQ,0x0cda1e
0ccaa0  cmp r12,#0xe222
0ccaa4  jmpa cc_EQ,0x0cda28
0ccaa8  cmp r12,#0xe223
0ccaac  jmpa cc_EQ,0x0cda40
0ccab0  cmp r12,#0xe225
0ccab4  jmpa cc_EQ,0x0cda56
0ccab8  cmp r12,#0xe226
0ccabc  jmpa cc_EQ,0x0cda64
0ccac0  cmp r12,#0xe227
0ccac4  jmpa cc_EQ,0x0cda72
0ccac8  cmp r12,#0xe228
0ccacc  jmpa cc_EQ,0x0cda80
0ccad0  cmp r12,#0xe22a
0ccad4  jmpa cc_EQ,0x0cda8e
0ccad8  cmp r12,#0xe22b
0ccadc  jmpa cc_EQ,0x0cda9c
0ccae0  cmp r12,#0xe242
0ccae4  jmpa cc_EQ,0x0cdaaa
0ccae8  cmp r12,#0xe243
0ccaec  jmpa cc_EQ,0x0cdab8
0ccaf0  cmp r12,#0x0
0ccaf2  jmpa cc_EQ,0x0cdaca
0ccaf6  cmp r12,#0x1
0ccaf8  jmpa cc_EQ,0x0cdb2c
0ccafc  cmp r12,#0x20
0ccb00  jmpa cc_EQ,0x0cdc6c
0ccb04  cmp r12,#0x40
0ccb08  jmpa cc_EQ,0x0cdca2
0ccb0c  jmpa cc_UC,0x0cdcd4
0ccb10  LAB_0ccb10: cmpb RL2,#0x3
0ccb12  jmpa cc_C,0x0cdcda
0ccb16  mov r8,0xe6a6
0ccb1a  mov r6,0xe6a8
0ccb1e  mov r7,r6
0ccb20  shr r8,#0x3
0ccb22  shr r6,#0x3
0ccb24  shl r7,#0xd
0ccb26  or r8,r7
0ccb28  mov 0xe43a,r8
0ccb2c  mov 0xe43c,r6
0ccb30  jmpr cc_UC,0x0ccb50
0ccb32  LAB_0ccb32: cmpb RL2,#0x3
0ccb34  jmpa cc_C,0x0cdcda
0ccb38  mov r8,0xd1f6
0ccb3c  mov r7,#0x6
0ccb3e  mulu r8,r7
0ccb40  mov r6,0xfe0c
0ccb44  mov 0xe43a,0xfe0e
0ccb48  mov r8,0xfe0e
0ccb4c  mov 0xe43c,r6
0ccb50  LAB_0ccb50: mov r8,r9
0ccb52  add r9,#0x1
0ccb54  movb [r8],0xe43c
0ccb58  mov r8,r9
0ccb5a  add r9,#0x1
0ccb5c  movb [r8],0xe43b
0ccb60  movb [r9],0xe43a
0ccb64  movb RL4,#0x3
0ccb66  jmpa cc_UC,0x0cdcde
0ccb6a  LAB_0ccb6a: mov r8,r9
0ccb6c  add r9,#0x1
0ccb6e  movb [r8],0xe67f
0ccb72  movb [r9],0xe67e
0ccb76  jmpa cc_UC,0x0cdac4
0ccb7a  LAB_0ccb7a: mov r8,r9
0ccb7c  add r9,#0x1
0ccb7e  movb [r8],0xd155
0ccb82  movb [r9],0xd154
0ccb86  jmpa cc_UC,0x0cdac4
0ccb8a  LAB_0ccb8a: movb [r9],0xcc9e
0ccb8e  jmpa cc_UC,0x0cd7aa
0ccb92  LAB_0ccb92: movb [r9],0xcc9d
0ccb96  jmpa cc_UC,0x0cd7aa
0ccb9a  LAB_0ccb9a: mov 0xfdb2,0xff1c
0ccb9e  extp 0x0, #0x1
0ccba2  movb RL6,0x3d00
0ccba6  cmpb RL6,#0xff
0ccbaa  jmpr cc_EQ,0x0ccbae
0ccbac  bset 0xfdb2.0x0
0ccbae  LAB_0ccbae: bmov 0xfdb2.0x1,0xfd74.0x6
0ccbb2  bmov 0xfdb2.0x2,0xfd36.0xc
0ccbb6  bmov 0xfdb2.0x3,0xfd48.0x6
0ccbba  bmov 0xfdb2.0x5,0xfd48.0x7
0ccbbe  mov r8,0xe49e
0ccbc2  bmov 0xfdb2.0x7,r8.0x7
0ccbc6  jmpa cc_UC,0x0cd7a0
0ccbca  LAB_0ccbca: movb [r9],0xc806
0ccbce  jmpa cc_UC,0x0cd7aa
0ccbd2  LAB_0ccbd2: mov 0xfdb2,0xff1c
0ccbd6  bmov 0xfdb2.0x0,0xfd8a.0xb
0ccbda  bmov 0xfdb2.0x1,0xfdcc.0x9
0ccbde  bmov 0xfdb2.0x2,0xfde8.0xe
0ccbe2  bmov 0xfdb2.0x3,0xfd8c.0x6
0ccbe6  jb 0xfdbe.0x1,0x0ccbf0
0ccbea  jb 0xfdbe.0x0,0x0ccbf0
0ccbee  bset 0xfdb2.0x4
0ccbf0  LAB_0ccbf0: bmovn 0xff10.0x6,0xfdc4.0x4
0ccbf4  bmov 0xfdb2.0x5,0xff10.0x6
0ccbf8  jnb 0xfdc2.0xd,0x0ccc04
0ccbfc  bmovn 0xff10.0x6,0xfdc2.0x9
0ccc00  bmov 0xfdb2.0x6,0xff10.0x6
0ccc04  LAB_0ccc04: jb 0xfd76.0xa,0x0ccc0c
0ccc08  jmpa cc_UC,0x0cd7a0
0ccc0c  LAB_0ccc0c: jmpa cc_UC,0x0cd778
0ccc10  LAB_0ccc10: mov 0xfdb2,0xff1c
0ccc14  bmov 0xfdb2.0x0,0xfd3e.0xc
0ccc18  bmov 0xfdb2.0x1,0xfd28.0xd
0ccc1c  movb 0xcb34,0xff1c
0ccc20  LAB_0ccc20: movbz r8,0xcb34
0ccc24  movb RL6,[r8+#0xca5a]
0ccc28  cmpb RL6,#0x80
0ccc2c  jmpr cc_EQ,0x0ccc32
0ccc2e  bset 0xfdb2.0x2
0ccc30  jmpr cc_UC,0x0ccc3e
0ccc32  LAB_0ccc32: subb 0xcb34,0xff1e
0ccc36  movb RL6,0xcb34
0ccc3a  cmpb RL6,#0x4
0ccc3c  jmpr cc_C,0x0ccc20
0ccc3e  LAB_0ccc3e: bmov 0xfdb2.0x3,0xfdbe.0x5
0ccc42  mov r8,0xe6b4
0ccc46  cmp r8,#0x0
0ccc48  jmpr cc_SLE,0x0ccc4c
0ccc4a  bset 0xfdb2.0x4
0ccc4c  LAB_0ccc4c: bmov 0xfdb2.0x5,0xfd7c.0x3
0ccc50  mov r8,0xd3ea
0ccc54  cmp r8,#0x2
0ccc56  jmpa cc_NE,0x0cd7a0
0ccc5a  jmpa cc_UC,0x0cd778
0ccc5e  LAB_0ccc5e: mov 0xfdb2,0xff1c
0ccc62  mov r8,0xf460
0ccc66  bmov 0xfdb2.0x0,r8.0x0
0ccc6a  bclr 0xfdb2.0x1
0ccc6c  bmov 0xfdb2.0x2,0xfd26.0x8
0ccc70  bmov 0xfdb2.0x3,0xfdbe.0x5
0ccc74  bmov 0xfdb2.0x4,0xfdc2.0xe
0ccc78  jmpa cc_UC,0x0cd7a0
0ccc7c  LAB_0ccc7c: mov 0xfdb2,0xff1c
0ccc80  mov r8,[r13+#0x68]
0ccc84  jb r8.0x2,0x0ccc8c
0ccc88  bset 0xff10.0x6
0ccc8a  jmpr cc_UC,0x0ccc8e
0ccc8c  LAB_0ccc8c: bclr 0xff10.0x6
0ccc8e  LAB_0ccc8e: bmov 0xfdb2.0x0,0xff10.0x6
0ccc92  mov r8,0xf4f8
0ccc96  cmp r8,0x840
0ccc9a  jmpr cc_ULE,0x0ccc9e
0ccc9c  bset 0xfdb2.0x1
0ccc9e  LAB_0ccc9e: mov r8,0xd6c8
0ccca2  jmpr cc_EQ,0x0cccaa
0ccca4  cmp r8,#0x5
0ccca6  jmpr cc_EQ,0x0cccaa
0ccca8  bset 0xfdb2.0x4
0cccaa  LAB_0cccaa: mov r8,0xf56e
0cccae  cmp r8,#0x4
0cccb0  jmpa cc_EQ,0x0cce02
0cccb4  cmp r8,#0x2
0cccb6  jmpa cc_NE,0x0cd7a0
0cccba  jmpa cc_UC,0x0cce02
0cccbe  LAB_0cccbe: movb [r9],0xcae1
0cccc2  jmpa cc_UC,0x0cd7aa
0cccc6  LAB_0cccc6: mov 0xfdb2,0xff1c
0cccca  bmov 0xfdb2.0x0,0xfd7a.0x0
0cccce  bmov 0xfdb2.0x1,0xfd58.0x9
0cccd2  movb 0xcb34,0xff1c
0cccd6  movb RL6,#0x0
0cccd8  cmpb RL6,0xc81a
0cccdc  jmpr cc_NC,0x0ccd20
0cccde  LAB_0cccde: movbz r13,0xcb34
0ccce2  shl r13,#0x5
0ccce4  movb RL6,[r13+#0xd1fa]
0ccce8  movbz r12,RL6
0cccea  movb RL6,[r13+#0xd1fc]
0cccee  movbz r8,RL6
0cccf0  mov r6,r12
0cccf2  shl r6,#0x3
0cccf4  mov r7,[r6+#0x8e90]
0cccf8  add r7,#0xf
0cccfc  add r7,r8
0cccfe  movb RL6,[r7]
0ccd00  jnb r6.0x3,0x0ccd12
0ccd04  bset 0xfdb2.0x3
0ccd06  shl r12,#0x1
0ccd08  movb RL6,[r12+#0xe24e]
0ccd0c  jnb r6.0x3,0x0ccd12
0ccd10  bset 0xfdb2.0x2
0ccd12  LAB_0ccd12: subb 0xcb34,0xff1e
0ccd16  movb RL6,0xcb34
0ccd1a  cmpb RL6,0xc81a
0ccd1e  jmpr cc_C,0x0cccde
0ccd20  LAB_0ccd20: bmov 0xfdb2.0x4,0xfdc2.0x0
0ccd24  bmov 0xfdb2.0x5,0xfd78.0xf
0ccd28  movb 0xcb34,0xff1c
0ccd2c  movb RL6,#0x0
0ccd2e  cmpb RL6,0xc81a
0ccd32  jmpa cc_NC,0x0cd7a0
0ccd36  LAB_0ccd36: movbz r6,0xcb34
0ccd3a  shl r6,#0x5
0ccd3c  movb RL7,[r6+#0xd1fe]
0ccd40  movbz r8,RL7
0ccd42  movbz r12,0xcb34
0ccd46  calls 0x0b7720
0ccd4a  cmpb RL4,#0x0
0ccd4c  jmpr cc_EQ,0x0ccd5a
0ccd4e  jnb r8.0x1,0x0ccd54
0ccd52  bset 0xfdb2.0x6
0ccd54  LAB_0ccd54: jnb r8.0x4,0x0ccd5a
0ccd58  bset 0xfdb2.0x7
0ccd5a  LAB_0ccd5a: subb 0xcb34,0xff1e
0ccd5e  movb RL6,0xcb34
0ccd62  cmpb RL6,0xc81a
0ccd66  jmpr cc_C,0x0ccd36
0ccd68  jmpa cc_UC,0x0cd7a0
0ccd6c  LAB_0ccd6c: mov 0xfdb2,0xff1c
0ccd70  movb RL6,0xc804
0ccd74  and r6,#0x3
0ccd76  jmpr cc_EQ,0x0ccd7a
0ccd78  bset 0xfdb2.0x0
0ccd7a  LAB_0ccd7a: movb RL6,0xc804
0ccd7e  jnb r6.0x4,0x0ccd84
0ccd82  bset 0xfdb2.0x1
0ccd84  LAB_0ccd84: movb RL6,0xc804
0ccd88  jnb r6.0x3,0x0ccd8e
0ccd8c  bset 0xfdb2.0x2
0ccd8e  LAB_0ccd8e: movb RL6,0xc804
0ccd92  jnb r6.0x5,0x0ccd98
0ccd96  bset 0xfdb2.0x3
0ccd98  LAB_0ccd98: movb RL6,0xc804
0ccd9c  cmpb RL6,#0x4
0ccd9e  jmpr cc_EQ,0x0ccdce
0ccda0  cmpb RL6,#0x0
0ccda2  jmpa cc_EQ,0x0cd7a0
0ccda6  jnb 0xfd6a.0x8,0x0ccdae
0ccdaa  jmpa cc_UC,0x0cd7a0
0ccdae  LAB_0ccdae: jnb 0xfda6.0x0,0x0ccdb6
0ccdb2  jmpa cc_UC,0x0cd7a0
0ccdb6  LAB_0ccdb6: jnb 0xfda4.0xf,0x0ccdbe
0ccdba  jmpa cc_UC,0x0cd7a0
0ccdbe  LAB_0ccdbe: jnb 0xfda4.0xe,0x0ccdc6
0ccdc2  jmpa cc_UC,0x0cd7a0
0ccdc6  LAB_0ccdc6: jnb 0xfda6.0x0,0x0ccdce
0ccdca  jmpa cc_UC,0x0cd7a0
0ccdce  LAB_0ccdce: bset 0xfdb2.0x4
0ccdd0  movb 0xcb34,0xff1c
0ccdd4  movb RL6,#0x0
0ccdd6  cmpb RL6,0xc81a
0ccdda  jmpa cc_NC,0x0cd7a0
0ccdde  LAB_0ccdde: movbz r13,0xcb34
0ccde2  shl r13,#0x5
0ccde4  movb RL6,[r13+#0xd1fa]
0ccde8  movbz r12,RL6
0ccdea  movb RL6,[r13+#0xd1fc]
0ccdee  movbz r8,RL6
0ccdf0  shl r12,#0x3
0ccdf2  mov r6,[r12+#0x8e90]
0ccdf6  add r6,#0xf
0ccdfa  add r6,r8
0ccdfc  movb RL6,[r6]
0ccdfe  jnb r6.0x3,0x0cce08
0cce02  LAB_0cce02: bset 0xfdb2.0x5
0cce04  jmpa cc_UC,0x0cd7a0
0cce08  LAB_0cce08: subb 0xcb34,0xff1e
0cce0c  movb RL6,0xcb34
0cce10  cmpb RL6,0xc81a
0cce14  jmpr cc_C,0x0ccdde
0cce16  jmpa cc_UC,0x0cd7a0
0cce1a  LAB_0cce1a: movb [r9],0xfd9a
0cce1e  jmpa cc_UC,0x0cd7aa
0cce22  LAB_0cce22: mov 0xfdb2,0xff1c
0cce26  movb RL6,0xcbba
0cce2a  cmpb RL6,#0x1
0cce2c  jmpr cc_EQ,0x0cce32
0cce2e  cmpb RL6,#0x2
0cce30  jmpr cc_NE,0x0cce44
0cce32  LAB_0cce32: movb RL6,0xc77f
0cce36  cmpb RL6,#0xa
0cce3a  jmpr cc_EQ,0x0cce42
0cce3c  cmpb RL6,#0x9
0cce40  jmpr cc_NE,0x0cce44
0cce42  LAB_0cce42: bset 0xfdb2.0x0
0cce44  LAB_0cce44: jb 0xfd2e.0x9,0x0cce54
0cce48  jb 0xfd2e.0xa,0x0cce54
0cce4c  jb 0xfd2e.0xc,0x0cce54
0cce50  jnb 0xfd2e.0xb,0x0cce56
0cce54  LAB_0cce54: bset 0xfdb2.0x1
0cce56  LAB_0cce56: bmov 0xfdb2.0x2,0xfd30.0x3
0cce5a  bmov 0xfdb2.0x3,0xfd2e.0xf
0cce5e  bmov 0xfdb2.0x4,0xfd30.0xd
0cce62  bmov 0xfdb2.0x5,0xfd6a.0xf
0cce66  bmov 0xfdb2.0x6,0xfd32.0xd
0cce6a  jmpa cc_UC,0x0cd7a0
0cce6e  LAB_0cce6e: mov 0xfdb2,0xff1c
0cce72  movb RL6,0xc7dd
0cce76  jnb r6.0x0,0x0cce7c
0cce7a  bset 0xfdb2.0x0
0cce7c  LAB_0cce7c: movb RL6,0xc7dd
0cce80  jnb r6.0x1,0x0cce86
0cce84  bset 0xfdb2.0x1
0cce86  LAB_0cce86: movbz r8,0xc7dd
0cce8a  and r8,#0x30
0cce8e  bmovn 0xff10.0x6,0xff10.0x3
0cce92  bmov 0xfdb2.0x2,0xff10.0x6
0cce96  bmov 0xfdb2.0x3,0xfd40.0x8
0cce9a  jnb 0xfd40.0x9,0x0ccea0
0cce9e  bset 0xfdb2.0x4
0ccea0  LAB_0ccea0: movb RL6,0xcbba
0ccea4  jmpr cc_NE,0x0cceac
0ccea6  bmov 0xfdb2.0x5,0xfd40.0x7
0cceaa  jmpr cc_UC,0x0cceb4
0cceac  LAB_0cceac: bmovn 0xff10.0x6,0xfdc4.0x6
0cceb0  bmov 0xfdb2.0x5,0xff10.0x6
0cceb4  LAB_0cceb4: mov r8,0xd1ac
0cceb8  cmp r8,0x88c
0ccebc  jmpr cc_ULE,0x0ccec6
0ccebe  cmp r8,0x88a
0ccec2  jmpr cc_NC,0x0ccec6
0ccec4  bset 0xfdb2.0x6
0ccec6  LAB_0ccec6: movb RL6,0xc7c7
0cceca  cmpb RL6,#0x2
0ccecc  jmpa cc_NE,0x0cd7a0
0cced0  jmpa cc_UC,0x0cd778
0cced4  LAB_0cced4: movb [r9],0xcd3a
0cced8  jmpa cc_UC,0x0cd7aa
0ccedc  LAB_0ccedc: mov r12,0xe180
0ccee0  mov r13,#0x147a
0ccee4  calls 0x0a4b74
0ccee8  mov r12,r4
0cceea  mov r13,#0x0
0cceec  mov r14,#0xff
0ccef0  calls 0x0a478a
0ccef4  movb [r9],RL4
0ccef6  jmpa cc_UC,0x0cd7aa
0ccefa  LAB_0ccefa: mov r12,0xd180
0ccefe  mov r13,#0x8b40
0ccf02  calls 0x0a4a42
0ccf06  mov r12,r4
0ccf08  mov r13,#0xff80
0ccf0c  mov r14,#0x7f
0ccf10  calls 0x0a4756
0ccf14  movb [r9],RL4
0ccf16  jmpa cc_UC,0x0cd7aa
0ccf1a  LAB_0ccf1a: movb [r9],0xcb52
0ccf1e  jmpa cc_UC,0x0cd7aa
0ccf22  LAB_0ccf22: mov r8,0xe0dc
0ccf26  shr r8,#0x2
0ccf28  mov r6,r8
0ccf2a  movb [r9],RL6
0ccf2c  jmpa cc_UC,0x0cd7aa
0ccf30  LAB_0ccf30: mov r12,0xe48e
0ccf34  mov r13,#0x9c18
0ccf38  calls 0x0a4b74
0ccf3c  mov r12,r4
0ccf3e  mov r13,#0x0
0ccf40  mov r14,#0xff
0ccf44  calls 0x0a478a
0ccf48  movb [r9],RL4
0ccf4a  jmpa cc_UC,0x0cd7aa
0ccf4e  LAB_0ccf4e: mov r12,0xe490
0ccf52  mov r13,#0x9c18
0ccf56  calls 0x0a4b74
0ccf5a  mov r12,r4
0ccf5c  mov r13,#0x0
0ccf5e  mov r14,#0xff
0ccf62  calls 0x0a478a
0ccf66  movb [r9],RL4
0ccf68  jmpa cc_UC,0x0cd7aa
0ccf6c  LAB_0ccf6c: movb [r9],0xd0a1
0ccf70  jmpa cc_UC,0x0cd7aa
0ccf74  LAB_0ccf74: mov r12,0xf6ec
0ccf78  mov r13,#0xda7
0ccf7c  calls 0x0a4b74
0ccf80  mov r12,r4
0ccf82  mov r13,#0x0
0ccf84  mov r14,#0xff
0ccf88  calls 0x0a478a
0ccf8c  movb [r9],RL4
0ccf8e  jmpa cc_UC,0x0cd7aa
0ccf92  LAB_0ccf92: mov r8,0xcc74
0ccf96  mov 0xe436,r8
0ccf9a  mov r12,r8
0ccf9c  mov r13,#0xda7
0ccfa0  calls 0x0a4b74
0ccfa4  mov r12,r4
0ccfa6  mov r13,#0x0
0ccfa8  mov r14,#0xff
0ccfac  calls 0x0a478a
0ccfb0  movb [r9],RL4
0ccfb2  jmpa cc_UC,0x0cd7aa
0ccfb6  LAB_0ccfb6: movb [r9],0xc74d
0ccfba  jmpa cc_UC,0x0cd7aa
0ccfbe  LAB_0ccfbe: mov r12,0xd13e
0ccfc2  mov r13,#0xc80
0ccfc6  calls 0x0a4270
0ccfca  mov r12,r4
0ccfcc  mov r8,r12
0ccfce  ashr r12,#0x3
0ccfd0  shr r12,#0xc
0ccfd2  add r12,r8
0ccfd4  ashr r12,#0x4
0ccfd6  calls 0x0a4c7a
0ccfda  movb [r9],RL4
0ccfdc  jmpa cc_UC,0x0cd7aa
0ccfe0  LAB_0ccfe0: mov r12,0xd172
0ccfe4  mov r13,#0xc80
0ccfe8  calls 0x0a4270
0ccfec  mov r12,r4
0ccfee  mov r8,r12
0ccff0  ashr r12,#0x3
0ccff2  shr r12,#0xc
0ccff4  add r12,r8
0ccff6  ashr r12,#0x4
0ccff8  calls 0x0a4c7a
0ccffc  movb [r9],RL4
0ccffe  jmpa cc_UC,0x0cd7aa
0cd002  LAB_0cd002: mov r8,0xf9c8
0cd006  and r8,#0x3ff
0cd00a  shr r8,#0x2
0cd00c  mov r6,r8
0cd00e  movb [r9],RL6
0cd010  jmpa cc_UC,0x0cd7aa
0cd014  LAB_0cd014: mov r8,0xf9c4
0cd018  and r8,#0x3ff
0cd01c  shr r8,#0x2
0cd01e  mov r6,r8
0cd020  movb [r9],RL6
0cd022  jmpa cc_UC,0x0cd7aa
0cd026  LAB_0cd026: mov r12,0xe6d6
0cd02a  mov r13,#0x0
0cd02c  mov r14,#0x3c
0cd030  calls 0x0a4528
0cd034  mov r12,r4
0cd036  calls 0x0a4c94
0cd03a  movb [r9],RL4
0cd03c  jmpa cc_UC,0x0cd7aa
0cd040  LAB_0cd040: movb [r9],0xcb23
0cd044  jmpa cc_UC,0x0cd7aa
0cd048  LAB_0cd048: movb [r9],0xcb24
0cd04c  jmpa cc_UC,0x0cd7aa
0cd050  LAB_0cd050: movb [r9],0xcb25
0cd054  jmpa cc_UC,0x0cd7aa
0cd058  LAB_0cd058: movb [r9],0xcb26
0cd05c  jmpa cc_UC,0x0cd7aa
0cd060  LAB_0cd060: movb [r9],0xcb27
0cd064  jmpa cc_UC,0x0cd7aa
0cd068  LAB_0cd068: movb [r9],0xcb29
0cd06c  jmpa cc_UC,0x0cd7aa
0cd070  LAB_0cd070: movb [r9],0xca78
0cd074  jmpa cc_UC,0x0cd7aa
0cd078  LAB_0cd078: movb [r9],0xcb28
0cd07c  jmpa cc_UC,0x0cd7aa
0cd080  LAB_0cd080: movb [r9],0xc7e2
0cd084  jmpa cc_UC,0x0cd7aa
0cd088  LAB_0cd088: mov r12,0xe0ae
0cd08c  mov r13,#0xc80
0cd090  mov r14,#0x3
0cd092  calls 0x0a4b48
0cd096  mov r12,r4
0cd098  calls 0x0a4c94
0cd09c  movb [r9],RL4
0cd09e  jmpa cc_UC,0x0cd7aa
0cd0a2  LAB_0cd0a2: movb [r9],0xcc9c
0cd0a6  jmpa cc_UC,0x0cd7aa
0cd0aa  LAB_0cd0aa: movb [r9],0xcc9b
0cd0ae  jmpa cc_UC,0x0cd7aa
0cd0b2  LAB_0cd0b2: mov 0xfdb2,0xff1c
0cd0b6  bmov 0xfdb2.0x1,0xfd48.0x8
0cd0ba  jmpa cc_UC,0x0cd7a0
0cd0be  LAB_0cd0be: movbz r12,0xcb5c
0cd0c2  calls 0x0cdd1a
0cd0c6  movb [r9],RL4
0cd0c8  jmpa cc_UC,0x0cd7aa
0cd0cc  LAB_0cd0cc: movbz r12,0xc7fa
0cd0d0  calls 0x0cdd1a
0cd0d4  movb [r9],RL4
0cd0d6  jmpa cc_UC,0x0cd7aa
0cd0da  LAB_0cd0da: mov r8,0xd1c0
0cd0de  shr r8,#0x8
0cd0e0  mov r6,r8
0cd0e2  movb [r9],RL6
0cd0e4  jmpa cc_UC,0x0cd7aa
0cd0e8  LAB_0cd0e8: movb [r9],0xc7fb
0cd0ec  jmpa cc_UC,0x0cd7aa
0cd0f0  LAB_0cd0f0: mov r12,0xd702
0cd0f4  mov r13,#0x84aa
0cd0f8  calls 0x0a4b7c
0cd0fc  mov 0xe436,r4
0cd100  jmpa cc_UC,0x0cda30
0cd104  LAB_0cd104: mov r12,0xd706
0cd108  mov r13,#0x43f
0cd10c  calls 0x0a4b74
0cd110  mov r12,r4
0cd112  calls 0x0a4c94
0cd116  movb [r9],RL4
0cd118  jmpa cc_UC,0x0cd7aa
0cd11c  LAB_0cd11c: movbz r12,0x17b
0cd120  sub r12,#0x80
0cd124  mov r13,#0x7d00
0cd128  mov r14,#0x2000
0cd12c  calls 0x0a48dc
0cd130  mov r12,r4
0cd132  calls 0x0a4d0e
0cd136  movb [r9],RL4
0cd138  jmpa cc_UC,0x0cd7aa
0cd13c  LAB_0cd13c: movb [r9],0xc7c0
0cd140  jmpa cc_UC,0x0cd7aa
0cd144  LAB_0cd144: mov r12,#0x3a
0cd148  movbz r13,0xd17f
0cd14c  calls 0x0a42ce
0cd150  movb RL6,RL4
0cd152  movbz r12,RL6
0cd154  movbz r13,0xd17e
0cd158  calls 0x0a4e94
0cd15c  movb RL6,RL4
0cd15e  jmpa cc_UC,0x0cd614
0cd162  LAB_0cd162: mov r12,#0x320
0cd166  mov r13,0xcff2
0cd16a  ashr r13,#0x3
0cd16c  calls 0x0a42f4
0cd170  mov 0xe436,r4
0cd174  jmpa cc_UC,0x0cda30
0cd178  LAB_0cd178: mov r12,0xcff2
0cd17c  mov r13,0xe4ea
0cd180  calls 0x0a4e2a
0cd184  mov r13,r4
0cd186  ashr r13,#0x3
0cd188  mov r12,#0x320
0cd18c  calls 0x0a42f4
0cd190  mov 0xe436,r4
0cd194  jmpa cc_UC,0x0cda30
0cd198  LAB_0cd198: mov r12,#0x86a0
0cd19c  mov r13,#0x1
0cd19e  mov r14,0xe10c
0cd1a2  calls 0x0a4b96
0cd1a6  mov r12,r4
0cd1a8  mov r13,r5
0cd1aa  mov r14,#0x7d0
0cd1ae  calls 0x0a4528
0cd1b2  mov 0xe436,r4
0cd1b6  jmpa cc_UC,0x0cda30
0cd1ba  LAB_0cd1ba: mov r12,#0x86a0
0cd1be  mov r13,#0x1
0cd1c0  mov r14,0xe10a
0cd1c4  calls 0x0a4b96
0cd1c8  mov r12,r4
0cd1ca  mov r13,r5
0cd1cc  mov r14,0x658
0cd1d0  calls 0x0a4528
0cd1d4  mov 0xe436,r4
0cd1d8  jmpa cc_UC,0x0cda30
0cd1dc  LAB_0cd1dc: cmpb RL1,#0x0
0cd1de  jmpr cc_EQ,0x0cd20a
0cd1e0  jb 0xfd60.0x2,0x0cd1e8
0cd1e4  jmpa cc_UC,0x0cdcd4
0cd1e8  LAB_0cd1e8: movb RL6,0x4a5
0cd1ec  jmpr cc_EQ,0x0cd1fc
0cd1ee  mov r12,0xe1e6
0cd1f2  calls 0x0cdd4e
0cd1f6  movb [r9],RL4
0cd1f8  jmpa cc_UC,0x0cd7aa
0cd1fc  LAB_0cd1fc: mov r12,0xe1f6
0cd200  calls 0x0cdd4e
0cd204  movb [r9],RL4
0cd206  jmpa cc_UC,0x0cd7aa
0cd20a  LAB_0cd20a: mov r12,0xd6d2
0cd20e  calls 0x0cdd4e
0cd212  movb [r9],RL4
0cd214  jmpa cc_UC,0x0cd7aa
0cd218  LAB_0cd218: cmpb RL1,#0x0
0cd21a  jmpr cc_EQ,0x0cd232
0cd21c  jb 0xfd60.0x2,0x0cd224
0cd220  jmpa cc_UC,0x0cdcd4
0cd224  LAB_0cd224: movbz r12,0xe1f2
0cd228  calls 0x0cdd1a
0cd22c  movb [r9],RL4
0cd22e  jmpa cc_UC,0x0cd7aa
0cd232  LAB_0cd232: movbz r12,0xcb53
0cd236  calls 0x0cdd1a
0cd23a  movb [r9],RL4
0cd23c  jmpa cc_UC,0x0cd7aa
0cd240  LAB_0cd240: cmpb RL1,#0x0
0cd242  jmpr cc_EQ,0x0cd25a
0cd244  jb 0xfd60.0x2,0x0cd24c
0cd248  jmpa cc_UC,0x0cdcd4
0cd24c  LAB_0cd24c: mov r12,0xe1ea
0cd250  calls 0x0cdcea
0cd254  movb [r9],RL4
0cd256  jmpa cc_UC,0x0cd7aa
0cd25a  LAB_0cd25a: mov r12,0xf464
0cd25e  calls 0x0cdcea
0cd262  movb [r9],RL4
0cd264  jmpa cc_UC,0x0cd7aa
0cd268  LAB_0cd268: cmpb RL1,#0x0
0cd26a  jmpr cc_EQ,0x0cd282
0cd26c  jb 0xfd60.0x2,0x0cd274
0cd270  jmpa cc_UC,0x0cdcd4
0cd274  LAB_0cd274: mov r12,0xe1ee
0cd278  calls 0x0cdcea
0cd27c  movb [r9],RL4
0cd27e  jmpa cc_UC,0x0cd7aa
0cd282  LAB_0cd282: jnb 0xfdb6.0x0,0x0cd294
0cd286  mov r12,0xf470
0cd28a  calls 0x0cdcea
0cd28e  movb [r9],RL4
0cd290  jmpa cc_UC,0x0cd7aa
0cd294  LAB_0cd294: movb RL6,#0x80
0cd298  movb [r9],RL6
0cd29a  jmpa cc_UC,0x0cd7aa
0cd29e  LAB_0cd29e: cmpb RL1,#0x0
0cd2a0  jmpr cc_EQ,0x0cd2d0
0cd2a2  jb 0xfd60.0x2,0x0cd2aa
0cd2a6  jmpa cc_UC,0x0cdcd4
0cd2aa  LAB_0cd2aa: movb RL6,0x4a7
0cd2ae  jmpr cc_EQ,0x0cd2c0
0cd2b0  mov r12,0xe1f4
0cd2b4  mov r13,#0x21f
0cd2b8  calls 0x0a4b74
0cd2bc  mov [r0],r4
0cd2be  jmpr cc_UC,0x0cd2de
0cd2c0  LAB_0cd2c0: mov r12,0xe1e8
0cd2c4  mov r13,#0x21f
0cd2c8  calls 0x0a4b74
0cd2cc  mov [r0],r4
0cd2ce  jmpr cc_UC,0x0cd2de
0cd2d0  LAB_0cd2d0: mov r12,0xe0da
0cd2d4  mov r13,#0x21f
0cd2d8  calls 0x0a4b74
0cd2dc  mov [r0],r4
0cd2de  LAB_0cd2de: mov r8,[r0]
0cd2e0  cmp r8,#0xff
0cd2e4  jmpr cc_C,0x0cd2ec
0cd2e6  mov r6,#0xff
0cd2ea  mov [r0],r6
0cd2ec  LAB_0cd2ec: movb [r9],[r0]
0cd2ee  jmpa cc_UC,0x0cd7aa
0cd2f2  LAB_0cd2f2: cmpb RL1,#0x0
0cd2f4  jmpr cc_EQ,0x0cd306
0cd2f6  jb 0xfd60.0x2,0x0cd2fe
0cd2fa  jmpa cc_UC,0x0cdcd4
0cd2fe  LAB_0cd2fe: movb [r9],0xe1f1
0cd302  jmpa cc_UC,0x0cd7aa
0cd306  LAB_0cd306: movb [r9],0xcbc6
0cd30a  jmpa cc_UC,0x0cd7aa
0cd30e  LAB_0cd30e: cmpb RL1,#0x0
0cd310  jmpr cc_NE,0x0cd31e
0cd312  movb RL6,0xc906
0cd316  cplb RL6
0cd318  movb 0xcb34,RL6
0cd31c  jmpr cc_UC,0x0cd330
0cd31e  LAB_0cd31e: jb 0xfd60.0x2,0x0cd326
0cd322  jmpa cc_UC,0x0cdcd4
0cd326  LAB_0cd326: movb RL6,0xe1f8
0cd32a  cplb RL6
0cd32c  movb 0xcb34,RL6
0cd330  LAB_0cd330: movb RL6,0xcb34
0cd334  cmpb RL6,#0x17
0cd338  jmpr cc_NC,0x0cd342
0cd33a  movb RL7,#0x17
0cd33e  movb 0xcb34,RL7
0cd342  LAB_0cd342: movbz r12,0xcb34
0cd346  mov r13,#0xc0
0cd34a  calls 0x0a4ad0
0cd34e  movbz r13,RL4
0cd350  mov r12,#0x110
0cd354  calls 0x0a4eb2
0cd358  movb 0xcb34,RL4
0cd35c  movb [r9],0xcb34
0cd360  jmpa cc_UC,0x0cd7aa
0cd364  LAB_0cd364: cmpb RL1,#0x0
0cd366  jmpr cc_NE,0x0cd36e
0cd368  movb RL6,0xcb50
0cd36c  jmpr cc_UC,0x0cd37a
0cd36e  LAB_0cd36e: jb 0xfd60.0x2,0x0cd376
0cd372  jmpa cc_UC,0x0cdcd4
0cd376  LAB_0cd376: movb RL6,0xe1f9
0cd37a  LAB_0cd37a: movbz r12,RL6
0cd37c  calls 0x0cdd1a
0cd380  movb [r9],RL4
0cd382  jmpa cc_UC,0x0cd7aa
0cd386  LAB_0cd386: cmpb RL1,#0x0
0cd388  jmpa cc_NE,0x0cdcd4
0cd38c  jmpa cc_UC,0x0cd4e4
0cd390  LAB_0cd390: cmpb RL1,#0x0
0cd392  jmpa cc_NE,0x0cdcd4
0cd396  movb [r9],0x2b0
0cd39a  jmpa cc_UC,0x0cd7aa
0cd39e  LAB_0cd39e: cmpb RL1,#0x0
0cd3a0  jmpa cc_NE,0x0cdcd4
0cd3a4  movb [r9],0x2a6
0cd3a8  jmpa cc_UC,0x0cd7aa
0cd3ac  LAB_0cd3ac: cmpb RL1,#0x0
0cd3ae  jmpa cc_NE,0x0cdcd4
0cd3b2  mov r8,0xd07e
0cd3b6  shr r8,#0x7
0cd3b8  mov r6,r8
0cd3ba  movb [r9],RL6
0cd3bc  jmpa cc_UC,0x0cd7aa
0cd3c0  LAB_0cd3c0: cmpb RL1,#0x0
0cd3c2  jmpa cc_NE,0x0cdcd4
0cd3c6  movb RL6,0x48b
0cd3ca  jmpr cc_EQ,0x0cd3da
0cd3cc  mov r12,#0xa050
0cd3d0  mov r13,#0x0
0cd3d2  calls 0x0a35ae
0cd3d6  mov [r0],r4
0cd3d8  jmpr cc_UC,0x0cd3e6
0cd3da  LAB_0cd3da: mov r12,#0xa048
0cd3de  mov r13,#0x0
0cd3e0  calls 0x0a363a
0cd3e4  mov [r0],r4
0cd3e6  LAB_0cd3e6: mov r12,#0xff
0cd3ea  mov r13,0xd340
0cd3ee  mov r14,[r0]
0cd3f0  calls 0x0a461a
0cd3f4  cmp r4,#0xff
0cd3f8  jmpr cc_ULE,0x0cd400
0cd3fa  mov r8,#0xff
0cd3fe  jmpr cc_UC,0x0cd410
0cd400  LAB_0cd400: mov r12,#0xff
0cd404  mov r13,0xd340
0cd408  mov r14,[r0]
0cd40a  calls 0x0a461a
0cd40e  mov r8,r4
0cd410  LAB_0cd410: mov r6,r8
0cd412  movb [r9],RL6
0cd414  jmpa cc_UC,0x0cd7aa
0cd418  LAB_0cd418: cmpb RL1,#0x0
0cd41a  jmpa cc_NE,0x0cdcd4
0cd41e  mov r12,0xd0c6
0cd422  mov r13,0xe494
0cd426  calls 0x0a4eb2
0cd42a  shr r4,#0x2
0cd42c  movb [r9],RL4
0cd42e  jmpa cc_UC,0x0cd7aa
0cd432  LAB_0cd432: cmpb RL1,#0x0
0cd434  jmpa cc_NE,0x0cdcd4
0cd438  jmpa cc_UC,0x0cd500
0cd43c  LAB_0cd43c: cmpb RL1,#0x0
0cd43e  jmpa cc_NE,0x0cdcd4
0cd442  jmpa cc_UC,0x0cd4f2
0cd446  LAB_0cd446: cmpb RL1,#0x0
0cd448  jmpa cc_NE,0x0cdcd4
0cd44c  mov r12,#0xff
0cd450  mov r13,0xd0be
0cd454  mov r14,0x7f8
0cd458  calls 0x0a461a
0cd45c  cmp r4,#0xff
0cd460  jmpr cc_ULE,0x0cd468
0cd462  mov r8,#0xff
0cd466  jmpr cc_UC,0x0cd47a
0cd468  LAB_0cd468: mov r12,#0xff
0cd46c  mov r13,0xd0be
0cd470  mov r14,0x7f8
0cd474  calls 0x0a461a
0cd478  mov r8,r4
0cd47a  LAB_0cd47a: mov r6,r8
0cd47c  movb [r9],RL6
0cd47e  jmpa cc_UC,0x0cd7aa
0cd482  LAB_0cd482: mov r8,0xf996
0cd486  and r8,#0x3ff
0cd48a  shr r8,#0x2
0cd48c  mov r6,r8
0cd48e  movb [r9],RL6
0cd490  jmpa cc_UC,0x0cd7aa
0cd494  LAB_0cd494: movb RL6,0x4e1
0cd498  jmpa cc_EQ,0x0cd7a6
0cd49c  mov r8,0xd33a
0cd4a0  shr r8,#0x1
0cd4a2  mov r7,r8
0cd4a4  movb [r9],RL7
0cd4a6  jmpa cc_UC,0x0cd7aa
0cd4aa  LAB_0cd4aa: mov r8,0xd070
0cd4ae  shr r8,#0x7
0cd4b0  mov r6,r8
0cd4b2  movb [r9],RL6
0cd4b4  jmpa cc_UC,0x0cd7aa
0cd4b8  LAB_0cd4b8: mov r12,0xe16a
0cd4bc  mov r13,#0x147a
0cd4c0  calls 0x0a4b74
0cd4c4  mov r12,r4
0cd4c6  mov r13,#0x0
0cd4c8  mov r14,#0xff
0cd4cc  calls 0x0a478a
0cd4d0  movb [r9],RL4
0cd4d2  jmpa cc_UC,0x0cd7aa
0cd4d6  LAB_0cd4d6: mov r8,0xd0c8
0cd4da  shr r8,#0x2
0cd4dc  mov r6,r8
0cd4de  movb [r9],RL6
0cd4e0  jmpa cc_UC,0x0cd7aa
0cd4e4  LAB_0cd4e4: mov r8,0xd0c6
0cd4e8  shr r8,#0x2
0cd4ea  mov r6,r8
0cd4ec  movb [r9],RL6
0cd4ee  jmpa cc_UC,0x0cd7aa
0cd4f2  LAB_0cd4f2: mov r8,0xe440
0cd4f6  shr r8,#0x2
0cd4f8  mov r6,r8
0cd4fa  movb [r9],RL6
0cd4fc  jmpa cc_UC,0x0cd7aa
0cd500  LAB_0cd500: mov r8,0xe43e
0cd504  shr r8,#0x2
0cd506  mov r6,r8
0cd508  movb [r9],RL6
0cd50a  jmpa cc_UC,0x0cd7aa
0cd50e  LAB_0cd50e: movb [r9],0xd341
0cd512  jmpa cc_UC,0x0cd7aa
0cd516  LAB_0cd516: movbz r12,0xca5a
0cd51a  calls 0x0cdd32
0cd51e  movb [r9],RL4
0cd520  jmpa cc_UC,0x0cd7aa
0cd524  LAB_0cd524: movbz r12,0xca5d
0cd528  calls 0x0cdd32
0cd52c  movb [r9],RL4
0cd52e  jmpa cc_UC,0x0cd7aa
0cd532  LAB_0cd532: movbz r12,0xca5b
0cd536  calls 0x0cdd32
0cd53a  movb [r9],RL4
0cd53c  jmpa cc_UC,0x0cd7aa
0cd540  LAB_0cd540: movbz r12,0xca5c
0cd544  calls 0x0cdd32
0cd548  movb [r9],RL4
0cd54a  jmpa cc_UC,0x0cd7aa
0cd54e  LAB_0cd54e: movb [r9],0xcb5e
0cd552  jmpa cc_UC,0x0cd7aa
0cd556  LAB_0cd556: movb [r9],0xd4ec
0cd55a  jmpa cc_UC,0x0cd7aa
0cd55e  LAB_0cd55e: movb [r9],0xd4ed
0cd562  jmpa cc_UC,0x0cd7aa
0cd566  LAB_0cd566: movb [r9],0xd620
0cd56a  jmpa cc_UC,0x0cd7aa
0cd56e  LAB_0cd56e: movb [r9],0xd621
0cd572  jmpa cc_UC,0x0cd7aa
0cd576  LAB_0cd576: movb [r9],0xd41e
0cd57a  jmpa cc_UC,0x0cd7aa
0cd57e  LAB_0cd57e: movb [r9],0xd552
0cd582  jmpa cc_UC,0x0cd7aa
0cd586  LAB_0cd586: movb [r9],0xd4dc
0cd58a  jmpa cc_UC,0x0cd7aa
0cd58e  LAB_0cd58e: movb [r9],0xd610
0cd592  jmpa cc_UC,0x0cd7aa
0cd596  LAB_0cd596: movb [r9],0xd3ea
0cd59a  jmpa cc_UC,0x0cd7aa
0cd59e  LAB_0cd59e: movb [r9],0xc81a
0cd5a2  jmpa cc_UC,0x0cd7aa
0cd5a6  LAB_0cd5a6: movbz r8,0xd1fe
0cd5aa  mov 0xfd9c,r8
0cd5ae  jnb 0xfd9c.0x7,0x0cd5b8
0cd5b2  movb RL6,#0x80
0cd5b6  jmpr cc_UC,0x0cd5ba
0cd5b8  LAB_0cd5b8: movb RL6,#0x0
0cd5ba  LAB_0cd5ba: jnb 0xfd9c.0x1,0x0cd5c2
0cd5be  addb RL6,#0x40
0cd5c2  LAB_0cd5c2: jnb 0xfd9c.0x4,0x0cd614
0cd5c6  addb RL6,#0x20
0cd5ca  movbz r7,0xd1fc
0cd5ce  and r7,#0x3
0cd5d0  subb RL7,#0x1
0cd5d2  andb RL7,#0x3
0cd5d4  movbz r8,RL7
0cd5d6  mov r7,#0x1
0cd5d8  shl r7,r8
0cd5da  orb RL6,RL7
0cd5dc  jmpr cc_UC,0x0cd614
0cd5de  LAB_0cd5de: movbz r8,0xd21e
0cd5e2  mov 0xfd9c,r8
0cd5e6  jnb 0xfd9c.0x7,0x0cd5f0
0cd5ea  movb RL6,#0x80
0cd5ee  jmpr cc_UC,0x0cd5f2
0cd5f0  LAB_0cd5f0: movb RL6,#0x0
0cd5f2  LAB_0cd5f2: jnb 0xfd9c.0x1,0x0cd5fa
0cd5f6  addb RL6,#0x40
0cd5fa  LAB_0cd5fa: jnb 0xfd9c.0x4,0x0cd614
0cd5fe  addb RL6,#0x20
0cd602  movbz r7,0xd21c
0cd606  and r7,#0x3
0cd608  subb RL7,#0x1
0cd60a  andb RL7,#0x3
0cd60c  movbz r8,RL7
0cd60e  mov r7,#0x1
0cd610  shl r7,r8
0cd612  orb RL6,RL7
0cd614  LAB_0cd614: movb [r9],RL6
0cd616  jmpa cc_UC,0x0cd7aa
0cd61a  LAB_0cd61a: movb [r9],0xcb4e
0cd61e  jmpa cc_UC,0x0cd7aa
0cd622  LAB_0cd622: movbz r12,0xcb44
0cd626  mov r13,#0x60
0cd62a  calls 0x0a4ae0
0cd62e  movbz r12,RL4
0cd630  mov r13,#0x8
0cd632  calls 0x0a4e94
0cd636  movb [r9],RL4
0cd638  jmpa cc_UC,0x0cd7aa
0cd63c  LAB_0cd63c: mov r8,0xf9b2
0cd640  and r8,#0x3ff
0cd644  shr r8,#0x2
0cd646  mov r6,r8
0cd648  movb [r9],RL6
0cd64a  jmpa cc_UC,0x0cd7aa
0cd64e  LAB_0cd64e: movbz r12,0x3f4
0cd652  mov r13,#0x270
0cd656  calls 0x0a4abc
0cd65a  movb [r9],RL4
0cd65c  jmpa cc_UC,0x0cd7aa
0cd660  LAB_0cd660: movb [r9],0xcb35
0cd664  jmpa cc_UC,0x0cd7aa
0cd668  LAB_0cd668: mov r12,0xe48e
0cd66c  mov r13,#0x9c18
0cd670  calls 0x0a4b7c
0cd674  mov r12,r4
0cd676  mov r13,#0x0
0cd678  mov r14,#0xff
0cd67c  calls 0x0a478a
0cd680  movb [r9],RL4
0cd682  jmpa cc_UC,0x0cd7aa
0cd686  LAB_0cd686: mov r12,0xd0be
0cd68a  mov r13,0x7f8
0cd68e  calls 0x0a44e6
0cd692  movb [r9],RL4
0cd694  jmpa cc_UC,0x0cd7aa
0cd698  LAB_0cd698: movb [r9],0x8110
0cd69c  jmpa cc_UC,0x0cd7aa
0cd6a0  LAB_0cd6a0: movb RL6,0xcd2e
0cd6a4  cplb RL6
0cd6a6  movb [r9],RL6
0cd6a8  jmpa cc_UC,0x0cd7aa
0cd6ac  LAB_0cd6ac: movb [r9],0xcc0d
0cd6b0  jmpa cc_UC,0x0cd7aa
0cd6b4  LAB_0cd6b4: mov r8,0xd0bc
0cd6b8  shr r8,#0x6
0cd6ba  mov r6,r8
0cd6bc  movb [r9],RL6
0cd6be  jmpa cc_UC,0x0cd7aa
0cd6c2  LAB_0cd6c2: movb [r9],0xcab7
0cd6c6  jmpa cc_UC,0x0cd7aa
0cd6ca  LAB_0cd6ca: movb [r9],0xcab8
0cd6ce  jmpa cc_UC,0x0cd7aa
0cd6d2  LAB_0cd6d2: movb [r9],0xcab9
0cd6d6  jmpa cc_UC,0x0cd7aa
0cd6da  LAB_0cd6da: movb [r9],0xcaba
0cd6de  jmpa cc_UC,0x0cd7aa
0cd6e2  LAB_0cd6e2: movb [r9],0xe5f1
0cd6e6  jmpa cc_UC,0x0cd7aa
0cd6ea  LAB_0cd6ea: mov r12,0xd362
0cd6ee  shr r12,#0x3
0cd6f0  mov r13,#0x0
0cd6f2  mov r14,#0xff
0cd6f6  calls 0x0a476a
0cd6fa  movb [r9],RL4
0cd6fc  jmpa cc_UC,0x0cd7aa
0cd700  LAB_0cd700: mov r12,0xd368
0cd704  shr r12,#0x3
0cd706  mov r13,#0x0
0cd708  mov r14,#0xff
0cd70c  calls 0x0a476a
0cd710  movb [r9],RL4
0cd712  jmpa cc_UC,0x0cd7aa
0cd716  LAB_0cd716: mov r12,0xd364
0cd71a  shr r12,#0x3
0cd71c  mov r13,#0x0
0cd71e  mov r14,#0xff
0cd722  calls 0x0a476a
0cd726  movb [r9],RL4
0cd728  jmpa cc_UC,0x0cd7aa
0cd72c  LAB_0cd72c: mov r12,0xd366
0cd730  shr r12,#0x3
0cd732  mov r13,#0x0
0cd734  mov r14,#0xff
0cd738  calls 0x0a476a
0cd73c  movb [r9],RL4
0cd73e  jmpr cc_UC,0x0cd7aa
0cd740  LAB_0cd740: movb [r9],0xc7bb
0cd744  jmpr cc_UC,0x0cd7aa
0cd746  LAB_0cd746: mov r8,0xe67e
0cd74a  shr r8,#0x8
0cd74c  mov r6,r8
0cd74e  movb [r9],RL6
0cd750  jmpr cc_UC,0x0cd7aa
0cd752  LAB_0cd752: mov r8,0xd154
0cd756  shr r8,#0x8
0cd758  mov r6,r8
0cd75a  movb [r9],RL6
0cd75c  jmpr cc_UC,0x0cd7aa
0cd75e  LAB_0cd75e: mov 0xfdb2,0xff1c
0cd762  bmov 0xfdb2.0x5,0xfd48.0x6
0cd766  bmov 0xfdb2.0x6,0xfd74.0x6
0cd76a  extp 0x0, #0x1
0cd76e  movb RL6,0x3d00
0cd772  cmpb RL6,#0xff
0cd776  jmpr cc_EQ,0x0cd7a0
0cd778  LAB_0cd778: bset 0xfdb2.0x7
0cd77a  jmpr cc_UC,0x0cd7a0
0cd77c  LAB_0cd77c: mov 0xfdb2,0xff1c
0cd780  bmov 0xfdb2.0x0,0xfdc2.0xe
0cd784  jmpr cc_UC,0x0cd7a0
0cd786  LAB_0cd786: mov r8,0xe49e
0cd78a  shr r8,#0x8
0cd78c  mov r6,r8
0cd78e  movb [r9],RL6
0cd790  jmpr cc_UC,0x0cd7aa
0cd792  LAB_0cd792: movb [r9],0xe49e
0cd796  jmpr cc_UC,0x0cd7aa
0cd798  LAB_0cd798: mov 0xfdb2,0xff1c
0cd79c  bmov 0xfdb2.0x0,0xfd52.0xd
0cd7a0  LAB_0cd7a0: movb [r9],0xfdb2
0cd7a4  jmpr cc_UC,0x0cd7aa
0cd7a6  LAB_0cd7a6: movb RL6,#0x0
0cd7a8  movb [r9],RL6
0cd7aa  LAB_0cd7aa: movb RL4,#0x1
0cd7ac  jmpa cc_UC,0x0cdcde
0cd7b0  LAB_0cd7b0: cmpb RL1,#0x0
0cd7b2  jmpa cc_EQ,0x0cdcd4
0cd7b6  jnb 0xfd60.0x2,0x0cd7ca
0cd7ba  mov r8,r9
0cd7bc  add r9,#0x1
0cd7be  movb [r8],0xe1e0
0cd7c2  movb [r9],0xe1e1
0cd7c6  jmpa cc_UC,0x0cdac4
0cd7ca  LAB_0cd7ca: movb RL6,#0x0
0cd7cc  mov r8,r9
0cd7ce  add r9,#0x1
0cd7d0  movb [r8],RL6
0cd7d2  movb [r9],RL6
0cd7d4  jmpa cc_UC,0x0cdac4
0cd7d8  LAB_0cd7d8: cmpb RL1,#0x0
0cd7da  jmpr cc_EQ,0x0cd7ee
0cd7dc  jb 0xfd60.0x2,0x0cd7e4
0cd7e0  jmpa cc_UC,0x0cdcd4
0cd7e4  LAB_0cd7e4: mov r8,r9
0cd7e6  add r9,#0x1
0cd7e8  movb [r8],0xe1e3
0cd7ec  jmpr cc_UC,0x0cd7f8
0cd7ee  LAB_0cd7ee: calls 0x0cdcf6
0cd7f2  mov r8,r9
0cd7f4  add r9,#0x1
0cd7f6  movb [r8],RL4
0cd7f8  LAB_0cd7f8: movb RL6,#0x0
0cd7fa  mov r8,r9
0cd7fc  add r9,#0x1
0cd7fe  movb [r8],RL6
0cd800  jmpa cc_UC,0x0cdac4
0cd804  LAB_0cd804: cmpb RL1,#0x0
0cd806  jmpr cc_EQ,0x0cd81e
0cd808  jb 0xfd60.0x2,0x0cd810
0cd80c  jmpa cc_UC,0x0cdcd4
0cd810  LAB_0cd810: mov r8,0xe1e4
0cd814  shl r8,#0x2
0cd816  mov 0xe436,r8
0cd81a  jmpa cc_UC,0x0cda30
0cd81e  LAB_0cd81e: mov r8,0xe15a
0cd822  cmp r8,#0x3fff
0cd826  jmpr cc_ULE,0x0cd836
0cd828  movb RL6,#0xff
0cd82c  mov r7,r9
0cd82e  add r9,#0x1
0cd830  movb [r7],RL6
0cd832  jmpa cc_UC,0x0cd8c4
0cd836  LAB_0cd836: mov r8,0xe15a
0cd83a  shl r8,#0x2
0cd83c  mov 0xe436,r8
0cd840  jmpa cc_UC,0x0cda30
0cd844  LAB_0cd844: cmpb RL1,#0x0
0cd846  jmpa cc_NE,0x0cdcd4
0cd84a  mov r12,0xd6d0
0cd84e  mov r13,#0xde38
0cd852  calls 0x0a4b74
0cd856  mov 0xe436,r4
0cd85a  jmpa cc_UC,0x0cda30
0cd85e  LAB_0cd85e: cmpb RL1,#0x0
0cd860  jmpa cc_NE,0x0cdcd4
0cd864  mov r12,0xe45c
0cd868  mov r13,#0xa
0cd86a  mov r14,#0x40
0cd86e  calls 0x0a461a
0cd872  mov r12,r4
0cd874  mov r13,#0x46
0cd878  calls 0x0a42e6
0cd87c  mov [r0],r4
0cd87e  jmpa cc_UC,0x0cd94a
0cd882  LAB_0cd882: cmpb RL1,#0x0
0cd884  jmpa cc_NE,0x0cdcd4
0cd888  mov r12,0xf4ca
0cd88c  shr r12,#0x2
0cd88e  mov r13,#0x3e8
0cd892  calls 0x0a4abc
0cd896  mov r8,r9
0cd898  add r9,#0x1
0cd89a  movb [r8],RL4
0cd89c  mov r12,0xf464
0cd8a0  calls 0x0cdcea
0cd8a4  movb [r9],RL4
0cd8a6  jmpa cc_UC,0x0cdac4
0cd8aa  LAB_0cd8aa: cmpb RL1,#0x0
0cd8ac  jmpa cc_NE,0x0cdcd4
0cd8b0  mov r12,0xf4f8
0cd8b4  shr r12,#0x2
0cd8b6  mov r13,#0x3e8
0cd8ba  calls 0x0a4abc
0cd8be  mov r8,r9
0cd8c0  add r9,#0x1
0cd8c2  movb [r8],RL4
0cd8c4  LAB_0cd8c4: movb RL6,#0xff
0cd8c8  movb [r9],RL6
0cd8ca  jmpa cc_UC,0x0cdac4
0cd8ce  LAB_0cd8ce: cmpb RL1,#0x0
0cd8d0  jmpa cc_NE,0x0cdcd4
0cd8d4  mov [r0],0xe6aa
0cd8d8  jmpr cc_UC,0x0cd94a
0cd8da  LAB_0cd8da: cmpb RL1,#0x0
0cd8dc  jmpa cc_NE,0x0cdcd4
0cd8e0  movbz r12,0xcd3a
0cd8e4  mov r13,#0x6590
0cd8e8  mov r14,#0xff
0cd8ec  calls 0x0a461a
0cd8f0  mov [r0],r4
0cd8f2  jmpr cc_UC,0x0cd94a
0cd8f4  LAB_0cd8f4: cmpb RL1,#0x0
0cd8f6  jmpa cc_NE,0x0cdcd4
0cd8fa  jnb 0xfdbe.0x0,0x0cd904
0cd8fe  mov r8,#0x0
0cd900  mov [r0],r8
0cd902  jmpr cc_UC,0x0cd94a
0cd904  LAB_0cd904: mov r12,#0xff
0cd908  mov r13,#0x4
0cd90a  calls 0x0a4bfa
0cd90e  mov [r0],r4
0cd910  mov r12,#0x15d2
0cd914  movbz r8,0x15e
0cd918  mulu r12,r8
0cd91a  mov r13,0xfe0c
0cd91e  mov r12,0xfe0e
0cd922  mov r8,r12
0cd924  mov r12,0xd6de
0cd928  mov r6,r13
0cd92a  mov r13,r4
0cd92c  mov r15,r6
0cd92e  mov r14,r8
0cd930  calls 0x0a4640
0cd934  mov [r0],r4
0cd936  jmpr cc_UC,0x0cd94a
0cd938  LAB_0cd938: cmpb RL1,#0x0
0cd93a  jmpa cc_NE,0x0cdcd4
0cd93e  mov r12,0xe74e
0cd942  mov r13,#0x5
0cd944  calls 0x0a4dd4
0cd948  mov [r0],r4
0cd94a  LAB_0cd94a: mov r8,[r0]
0cd94c  shr r8,#0x8
0cd94e  mov r6,r8
0cd950  mov r8,r9
0cd952  add r9,#0x1
0cd954  movb [r8],RL6
0cd956  movb [r9],[r0]
0cd958  jmpa cc_UC,0x0cdac4
0cd95c  LAB_0cd95c: mov r8,r9
0cd95e  add r9,#0x1
0cd960  movb [r8],0xf95d
0cd964  movb [r9],0xf95c
0cd968  jmpa cc_UC,0x0cdac4
0cd96c  LAB_0cd96c: mov r8,r9
0cd96e  add r9,#0x1
0cd970  movb [r8],0xd417
0cd974  movb [r9],0xd416
0cd978  jmpa cc_UC,0x0cdac4
0cd97c  LAB_0cd97c: mov r8,r9
0cd97e  add r9,#0x1
0cd980  movb [r8],0xd54b
0cd984  movb [r9],0xd54a
0cd988  jmpa cc_UC,0x0cdac4
0cd98c  LAB_0cd98c: mov r12,0xe6a6
0cd990  mov r13,0xe6a8
0cd994  mov r14,#0x20
0cd998  calls 0x0a4528
0cd99c  mov [r0],r4
0cd99e  movb RL6,[r0+#0x1]
0cd9a2  mov r8,r9
0cd9a4  add r9,#0x1
0cd9a6  movb [r8],RL6
0cd9a8  movb [r9],[r0]
0cd9aa  jmpa cc_UC,0x0cdac4
0cd9ae  LAB_0cd9ae: mov r8,r9
0cd9b0  add r9,#0x1
0cd9b2  movb [r8],0xd206
0cd9b6  movb [r9],0xd205
0cd9ba  jmpa cc_UC,0x0cdac4
0cd9be  LAB_0cd9be: mov r8,r9
0cd9c0  add r9,#0x1
0cd9c2  movb [r8],0xd226
0cd9c6  movb [r9],0xd225
0cd9ca  jmpa cc_UC,0x0cdac4
0cd9ce  LAB_0cd9ce: mov r8,r9
0cd9d0  add r9,#0x1
0cd9d2  movb [r8],0xe459
0cd9d6  movb [r9],0xe458
0cd9da  jmpa cc_UC,0x0cdac4
0cd9de  LAB_0cd9de: mov r8,r9
0cd9e0  add r9,#0x1
0cd9e2  movb [r8],0xe457
0cd9e6  movb [r9],0xe456
0cd9ea  jmpa cc_UC,0x0cdac4
0cd9ee  LAB_0cd9ee: mov r8,r9
0cd9f0  add r9,#0x1
0cd9f2  movb [r8],0xd385
0cd9f6  movb [r9],0xd384
0cd9fa  jmpa cc_UC,0x0cdac4
0cd9fe  LAB_0cd9fe: mov r8,r9
0cda00  add r9,#0x1
0cda02  movb [r8],0xd389
0cda06  movb [r9],0xd388
0cda0a  jmpa cc_UC,0x0cdac4
0cda0e  LAB_0cda0e: mov r8,r9
0cda10  add r9,#0x1
0cda12  movb [r8],0xd38b
0cda16  movb [r9],0xd38a
0cda1a  jmpa cc_UC,0x0cdac4
0cda1e  LAB_0cda1e: mov r8,0xf47a
0cda22  mov 0xe436,r8
0cda26  jmpr cc_UC,0x0cda30
0cda28  LAB_0cda28: mov r8,0xf470
0cda2c  mov 0xe436,r8
0cda30  LAB_0cda30: mov r8,r9
0cda32  add r9,#0x1
0cda34  movb [r8],0xe437
0cda38  movb [r9],0xe436
0cda3c  jmpa cc_UC,0x0cdac4
0cda40  LAB_0cda40: mov r8,0xf464
0cda44  mov 0xe438,r8
0cda48  mov r6,r9
0cda4a  add r9,#0x1
0cda4c  movb [r6],0xe439
0cda50  movb [r9],0xe438
0cda54  jmpr cc_UC,0x0cdac4
0cda56  LAB_0cda56: mov r8,r9
0cda58  add r9,#0x1
0cda5a  movb [r8],0xd6d3
0cda5e  movb [r9],0xd6d2
0cda62  jmpr cc_UC,0x0cdac4
0cda64  LAB_0cda64: mov r8,r9
0cda66  add r9,#0x1
0cda68  movb [r8],0xe751
0cda6c  movb [r9],0xe750
0cda70  jmpr cc_UC,0x0cdac4
0cda72  LAB_0cda72: mov r8,r9
0cda74  add r9,#0x1
0cda76  movb [r8],0xe7e1
0cda7a  movb [r9],0xcf0f
0cda7e  jmpr cc_UC,0x0cdac4
0cda80  LAB_0cda80: mov r8,r9
0cda82  add r9,#0x1
0cda84  movb [r8],0xe7e2
0cda88  movb [r9],0xcf10
0cda8c  jmpr cc_UC,0x0cdac4
0cda8e  LAB_0cda8e: mov r8,r9
0cda90  add r9,#0x1
0cda92  movb [r8],0xf751
0cda96  movb [r9],0xf750
0cda9a  jmpr cc_UC,0x0cdac4
0cda9c  LAB_0cda9c: mov r8,r9
0cda9e  add r9,#0x1
0cdaa0  movb [r8],0xf72f
0cdaa4  movb [r9],0xf72e
0cdaa8  jmpr cc_UC,0x0cdac4
0cdaaa  LAB_0cdaaa: mov r8,r9
0cdaac  add r9,#0x1
0cdaae  movb [r8],0xd341
0cdab2  movb [r9],0xd340
0cdab6  jmpr cc_UC,0x0cdac4
0cdab8  LAB_0cdab8: mov r8,r9
0cdaba  add r9,#0x1
0cdabc  movb [r8],0xd74f
0cdac0  movb [r9],0xd74e
0cdac4  LAB_0cdac4: movb RL4,#0x2
0cdac6  jmpa cc_UC,0x0cdcde
0cdaca  LAB_0cdaca: cmpb RL2,#0x4
0cdacc  jmpa cc_C,0x0cdcda
0cdad0  cmpb RL1,#0x0
0cdad2  jmpr cc_EQ,0x0cdaf4
0cdad4  movb RL6,0x21f
0cdad8  andb RL6,#0x7e
0cdadc  mov r8,r9
0cdade  add r9,#0x1
0cdae0  movb [r8],RL6
0cdae2  movb RL6,0x220
0cdae6  andb RL6,#0x1e
0cdaea  mov r8,r9
0cdaec  add r9,#0x1
0cdaee  movb [r8],RL6
0cdaf0  jmpa cc_UC,0x0cdcc6
0cdaf4  LAB_0cdaf4: movb RL6,0x216
0cdaf8  andb RL6,#0xbe
0cdafc  mov r8,r9
0cdafe  add r9,#0x1
0cdb00  movb [r8],RL6
0cdb02  movb RL6,0x217
0cdb06  andb RL6,#0x1f
0cdb0a  mov r8,r9
0cdb0c  add r9,#0x1
0cdb0e  movb [r8],RL6
0cdb10  movb RL6,0x218
0cdb14  andb RL6,#0xb8
0cdb18  mov r8,r9
0cdb1a  add r9,#0x1
0cdb1c  movb [r8],RL6
0cdb1e  movb RL6,0x219
0cdb22  andb RL6,#0x11
0cdb26  movb [r9],RL6
0cdb28  jmpa cc_UC,0x0cdcd0
0cdb2c  LAB_0cdb2c: cmpb RL2,#0x4
0cdb2e  jmpa cc_C,0x0cdcd4
0cdb32  cmpb RL1,#0x0
0cdb34  jmpa cc_NE,0x0cdcd4
0cdb38  movb RL7,#0x0
0cdb3a  movb RL6,#0x0
0cdb3c  movb RL1,#0x0
0cdb3e  cmpb RL1,0xc81a
0cdb42  jmpr cc_NC,0x0cdb72
0cdb44  LAB_0cdb44: mov r12,#0xd1fa
0cdb48  movbz r8,RL7
0cdb4a  shl r8,#0x5
0cdb4c  add r12,r8
0cdb4e  movb RL1,[r12]
0cdb50  movbz r8,RL1
0cdb52  shl r8,#0x1
0cdb54  movb RL1,[r8+#0xe24e]
0cdb58  jnb r1.0x2,0x0cdb6a
0cdb5c  movb RL1,[r12]
0cdb5e  movbz r12,RL1
0cdb60  calls 0x0b74aa
0cdb64  jnb r4.0x3,0x0cdb6a
0cdb68  addb RL6,#0x1
0cdb6a  LAB_0cdb6a: addb RL7,#0x1
0cdb6c  cmpb RL7,0xc81a
0cdb70  jmpr cc_C,0x0cdb44
0cdb72  LAB_0cdb72: calls 0x0b77d6
0cdb76  jnb r4.0x2,0x0cdb84
0cdb7a  bset r6.0x7
0cdb7c  mov r8,r9
0cdb7e  add r9,#0x1
0cdb80  movb [r8],RL6
0cdb82  jmpr cc_UC,0x0cdb8c
0cdb84  LAB_0cdb84: bclr r6.0x7
0cdb86  mov r8,r9
0cdb88  add r9,#0x1
0cdb8a  movb [r8],RL6
0cdb8c  LAB_0cdb8c: movb RL6,#0x7
0cdb8e  mov r8,r9
0cdb90  add r9,#0x1
0cdb92  movb [r8],RL6
0cdb94  movb RL6,0x2a7
0cdb98  mov r8,r9
0cdb9a  add r9,#0x1
0cdb9c  movb [r8],RL6
0cdb9e  movb RL6,#0x0
0cdba0  movb RL7,#0x0
0cdba2  LAB_0cdba2: mov r12,#0xa058
0cdba6  movbz r8,RL7
0cdba8  add r12,r8
0cdbaa  movb RL1,[r12]
0cdbac  movbz r1,RL1
0cdbae  shr r1,#0x4
0cdbb0  shl r1,#0x1
0cdbb2  mov r8,[r1+#0xe1d0]
0cdbb6  mov r1,r12
0cdbb8  movb RL1,[r1]
0cdbba  andb RL1,#0xf
0cdbbe  movbz r12,RL1
0cdbc0  mov r13,#0x1
0cdbc2  shl r13,r12
0cdbc4  and r8,r13
0cdbc6  jmpr cc_EQ,0x0cdbcc
0cdbc8  bset r6.0x0
0cdbca  movb RL7,#0x1
0cdbcc  LAB_0cdbcc: addb RL7,#0x1
0cdbce  cmpb RL7,#0x1
0cdbd0  jmpr cc_C,0x0cdba2
0cdbd2  movb RL7,#0x0
0cdbd4  LAB_0cdbd4: mov r12,#0xa05a
0cdbd8  movbz r8,RL7
0cdbda  add r12,r8
0cdbdc  movb RL1,[r12]
0cdbde  movbz r1,RL1
0cdbe0  shr r1,#0x4
0cdbe2  shl r1,#0x1
0cdbe4  mov r8,[r1+#0xe1d0]
0cdbe8  mov r1,r12
0cdbea  movb RL1,[r1]
0cdbec  andb RL1,#0xf
0cdbf0  movbz r12,RL1
0cdbf2  mov r13,#0x1
0cdbf4  shl r13,r12
0cdbf6  and r8,r13
0cdbf8  jmpr cc_EQ,0x0cdbfe
0cdbfa  bset r6.0x2
0cdbfc  movb RL7,#0x1
0cdbfe  LAB_0cdbfe: addb RL7,#0x1
0cdc00  cmpb RL7,#0x1
0cdc02  jmpr cc_C,0x0cdbd4
0cdc04  movb RL7,#0x0
0cdc06  LAB_0cdc06: mov r12,#0xa05c
0cdc0a  movbz r8,RL7
0cdc0c  add r12,r8
0cdc0e  movb RL1,[r12]
0cdc10  movbz r1,RL1
0cdc12  shr r1,#0x4
0cdc14  shl r1,#0x1
0cdc16  mov r8,[r1+#0xe1d0]
0cdc1a  mov r1,r12
0cdc1c  movb RL1,[r1]
0cdc1e  andb RL1,#0xf
0cdc22  movbz r12,RL1
0cdc24  mov r13,#0x1
0cdc26  shl r13,r12
0cdc28  and r8,r13
0cdc2a  jmpr cc_EQ,0x0cdc30
0cdc2c  bset r6.0x5
0cdc2e  movb RL7,#0x6
0cdc30  LAB_0cdc30: addb RL7,#0x1
0cdc32  cmpb RL7,#0x6
0cdc34  jmpr cc_C,0x0cdc06
0cdc36  movb RL7,#0x0
0cdc38  LAB_0cdc38: mov r12,#0xa063
0cdc3c  movbz r8,RL7
0cdc3e  add r12,r8
0cdc40  movb RL1,[r12]
0cdc42  movbz r1,RL1
0cdc44  shr r1,#0x4
0cdc46  shl r1,#0x1
0cdc48  mov r8,[r1+#0xe1d0]
0cdc4c  mov r1,r12
0cdc4e  movb RL1,[r1]
0cdc50  andb RL1,#0xf
0cdc54  movbz r12,RL1
0cdc56  mov r13,#0x1
0cdc58  shl r13,r12
0cdc5a  and r8,r13
0cdc5c  jmpr cc_EQ,0x0cdc62
0cdc5e  bset r6.0x6
0cdc60  movb RL7,#0x2
0cdc62  LAB_0cdc62: addb RL7,#0x1
0cdc64  cmpb RL7,#0x2
0cdc66  jmpr cc_C,0x0cdc38
0cdc68  movb [r9],RL6
0cdc6a  jmpr cc_UC,0x0cdcd0
0cdc6c  LAB_0cdc6c: cmpb RL2,#0x4
0cdc6e  jmpr cc_C,0x0cdcd4
0cdc70  cmpb RL1,#0x0
0cdc72  jmpr cc_NE,0x0cdcd4
0cdc74  movb RL6,0x21a
0cdc78  andb RL6,#0x80
0cdc7c  mov r8,r9
0cdc7e  add r9,#0x1
0cdc80  movb [r8],RL6
0cdc82  movb RL6,0x21b
0cdc86  andb RL6,#0x6
0cdc88  mov r8,r9
0cdc8a  add r9,#0x1
0cdc8c  movb [r8],RL6
0cdc8e  movb RL6,#0x0
0cdc90  mov r8,r9
0cdc92  add r9,#0x1
0cdc94  movb [r8],RL6
0cdc96  movb RL7,0x21d
0cdc9a  andb RL7,#0x11
0cdc9e  movb [r9],RL7
0cdca0  jmpr cc_UC,0x0cdcd0
0cdca2  LAB_0cdca2: cmpb RL2,#0x4
0cdca4  jmpr cc_C,0x0cdcd4
0cdca6  cmpb RL1,#0x0
0cdca8  jmpr cc_NE,0x0cdcd4
0cdcaa  movb RL6,0x21e
0cdcae  andb RL6,#0x78
0cdcb2  mov r8,r9
0cdcb4  add r9,#0x1
0cdcb6  movb [r8],RL6
0cdcb8  movb RL6,0x213
0cdcbc  andb RL6,#0xd0
0cdcc0  mov r8,r9
0cdcc2  add r9,#0x1
0cdcc4  movb [r8],RL6
0cdcc6  LAB_0cdcc6: movb RL6,#0x0
0cdcc8  mov r8,r9
0cdcca  add r9,#0x1
0cdccc  movb [r8],RL6
0cdcce  movb [r9],RL6
0cdcd0  LAB_0cdcd0: movb RL4,#0x4
0cdcd2  jmpr cc_UC,0x0cdcde
0cdcd4  LAB_0cdcd4: movb RL6,#0xaa
0cdcd8  movb [r9],RL6
0cdcda  LAB_0cdcda: movb RL4,#0xfe
0cdcde  LAB_0cdcde: add r0,#0x2
0cdce0  mov r6,[r0+]
0cdce2  mov r7,[r0+]
0cdce4  mov r8,[r0+]
0cdce6  mov r9,[r0+]
0cdce8  rets
*/
