// fuel_cut_ramp_mgr @ 0b69bc  (1528 bytes)

/* Segment task 0x08 (0d2714): overrun fuel-cut ramp state machine (mode 1=entry, 2=coast return,
   3=pedal return) driving 0xE179 & timers 0xF7F4/F6 */

void fuel_cut_ramp_mgr(void)

{
  ushort uVar1;
  short sVar2;
  byte bVar3;
  char cVar4;
  undefined2 uVar5;
  ushort uVar6;
  undefined1 uVar7;
  undefined1 uVar8;
  
  cVar4 = v_fuel_cut_ramp_mode;
  if (cVar4 == '\0') {
    uVar1 = v_ign_flags_b;
    v_ign_flags_b = uVar1 & 0xfdff;
    DAT_00e17c = 1;
    DAT_00e17f = 0;
    uVar1 = v_ign_flags_b;
    v_ign_flags_b = uVar1 & 0xbfff;
    uVar1 = v_sys_cfg_flags;
    if ((uVar1 & 8) == 0) {
      uVar8 = v_gear_mt;
      uVar7 = v_rpm_u8;
      uVar8 = lib_map2d_u8_x8y8(0x6dba,uVar8,uVar7);
      DAT_00e17b = uVar8;
    }
    else {
      uVar1 = v_sys_cfg_flags;
      if (((uVar1 & 8) == 0) || (DAT_0f22a1 == '\0')) {
        uVar8 = v_gear_at;
        uVar7 = v_rpm_u8;
        uVar8 = lib_map2d_u8_x8y8(0x6dc6,uVar8,uVar7);
        DAT_00e17b = uVar8;
      }
      else {
        DAT_00e17b = 0;
      }
    }
    if (DAT_0f2255 == '\0') {
      bVar3 = DAT_00e17b;
      DAT_00e17a = bVar3 >> 2;
    }
    else {
      bVar3 = DAT_00e17b;
      DAT_00e17a = bVar3 >> 1;
    }
    DAT_00f7f4 = 0;
    DAT_00f7f6 = 0;
    uVar1 = v_ign_flags_b;
    v_ign_flags_b = uVar1 & 0xf7ff;
    uVar1 = PSW;
    if ((uVar1 & 2) != 0) {
      v_fuel_cut_ramp_mode = 1;
      DAT_00e17e = 1;
      uVar1 = v_ign_flags_b;
      v_ign_flags_b = uVar1 | 0x400;
    }
    uVar1 = PSW;
    if ((uVar1 & 2) != 0) {
      v_fuel_cut_ramp_mode = 2;
      DAT_00e17e = 1;
      uVar1 = v_ign_flags_b;
      v_ign_flags_b = uVar1 | 0x400;
    }
    uVar1 = PSW;
    if ((uVar1 & 2) != 0) {
      v_fuel_cut_ramp_mode = 3;
      DAT_00e17e = 1;
      uVar1 = v_ign_flags_b;
      v_ign_flags_b = uVar1 | 0x400;
    }
  }
  else {
    cVar4 = v_fuel_cut_ramp_mode;
    if (((cVar4 == '\x02') && (uVar1 = v_eng_state_flags, (uVar1 & 0x800) != 0)) &&
       (DAT_0f225b != '\0')) {
      uVar1 = v_ign_flags_b;
      v_ign_flags_b = uVar1 | 0x4000;
      v_fuel_cut_ramp_mode = 3;
      DAT_00e17a = 0;
    }
  }
  uVar1 = v_eng_state_flags;
  if ((((uVar1 & 0x100) == 0) && (uVar1 = v_eng_state_flags, (uVar1 & 0x200) == 0)) &&
     (uVar1 = DAT_00fdaa, (uVar1 & 0x1000) != 0)) {
    cVar4 = v_fuel_cut_ramp_mode;
    if (cVar4 == '\x01') {
      uVar1 = PSW;
      if ((uVar1 & 4) == 0) {
        if (DAT_0f2254 == '\0') {
          fuel_cut_ramp_seg_step();
          uVar1 = v_ign_flags_b;
          if ((uVar1 & 0x200) == 0) {
            v_fuel_cut_ramp_mode = 0;
          }
        }
        else {
          uVar1 = v_baro_hist_flags;
          if (((uVar1 & 0x1000) == 0) && (DAT_0f2270 == '\0')) {
            DAT_00e17c = 8;
            uVar8 = v_fuel_cut_ramp_mode;
            uVar8 = lib_step2d_u8_x8y8(0x6dae,uVar8,8);
            v_fuel_cut_ramp_idx = uVar8;
            v_fuel_cut_ramp_mode = 0;
          }
          else if (DAT_0f2255 == '\0') {
            uVar1 = v_ign_flags_b;
            if ((uVar1 & 0x400) != 0) {
              uVar1 = v_ign_flags_b;
              v_ign_flags_b = uVar1 & 0xfbff;
              uVar8 = v_fuel_cut_ramp_mode;
              uVar7 = DAT_00e17e;
              uVar7 = lib_step2d_u8_x8y8(0x6dd2,uVar8,uVar7);
              DAT_00e17c = uVar7;
              uVar8 = v_fuel_cut_ramp_mode;
              uVar8 = lib_step2d_u8_x8y8(0x6dae,uVar8,uVar7);
              v_fuel_cut_ramp_idx = uVar8;
              uVar1 = v_ign_flags_b;
              v_ign_flags_b = uVar1 | 0x200;
              uVar1 = v_ign_flags_b;
              if ((uVar1 & 0x800) == 0) {
                uVar1 = v_ign_flags_b;
                v_ign_flags_b = uVar1 | 0x800;
                uVar1 = v_sys_cfg_flags;
                if ((uVar1 & 8) == 0) {
                  uVar8 = v_gear_mt;
                  uVar7 = v_rpm_u8;
                  uVar8 = lib_map2d_u8_x8y8(0x6dba,uVar8,uVar7);
                  DAT_00e17b = uVar8;
                }
                else {
                  uVar1 = v_sys_cfg_flags;
                  if (((uVar1 & 8) == 0) || (DAT_0f22a1 == '\0')) {
                    uVar8 = v_gear_at;
                    uVar7 = v_rpm_u8;
                    uVar8 = lib_map2d_u8_x8y8(0x6dc6,uVar8,uVar7);
                    DAT_00e17b = uVar8;
                  }
                  else {
                    DAT_00e17b = 0;
                  }
                }
                bVar3 = DAT_00e17b;
                DAT_00e17a = bVar3 >> 2;
                DAT_00f7f6 = 1;
              }
            }
          }
          else {
            DAT_00e17c = DAT_0f1d33;
            uVar8 = v_fuel_cut_ramp_mode;
            uVar8 = lib_step2d_u8_x8y8(0x6dae,uVar8,DAT_0f1d33);
            v_fuel_cut_ramp_idx = uVar8;
            uVar1 = v_ign_flags_b;
            v_ign_flags_b = uVar1 | 0x200;
            uVar1 = v_ign_flags_b;
            if ((uVar1 & 0x800) == 0) {
              uVar1 = v_ign_flags_b;
              v_ign_flags_b = uVar1 | 0x800;
              uVar1 = v_sys_cfg_flags;
              if ((uVar1 & 8) == 0) {
                uVar8 = v_gear_mt;
                uVar7 = v_rpm_u8;
                uVar8 = lib_map2d_u8_x8y8(0x6dba,uVar8,uVar7);
                DAT_00e17b = uVar8;
              }
              else {
                uVar1 = v_sys_cfg_flags;
                if (((uVar1 & 8) == 0) || (DAT_0f22a1 == '\0')) {
                  uVar8 = v_gear_at;
                  uVar7 = v_rpm_u8;
                  uVar8 = lib_map2d_u8_x8y8(0x6dc6,uVar8,uVar7);
                  DAT_00e17b = uVar8;
                }
                else {
                  DAT_00e17b = 0;
                }
              }
              bVar3 = DAT_00e17b;
              DAT_00e17a = bVar3 >> 1;
              DAT_00f7f4 = 1;
            }
          }
        }
      }
      else {
        v_fuel_cut_ramp_idx = 0;
        v_fuel_cut_ramp_mode = 0;
      }
    }
    else if (cVar4 == '\x02') {
      cVar4 = v_rpm_accel_s8;
      if ((((DAT_0f1cce < cVar4) && (sVar2 = v_idle_rpm_err_eff, sVar2 < DAT_0f1cae)) &&
          (uVar1 = v_eng_wot_io_flags, (uVar1 & 1) == 0)) &&
         ((bVar3 = DAT_00e33c, bVar3 < (byte)DAT_0f203e &&
          (uVar1 = v_air_charge, uVar1 < DAT_0f1ba0)))) {
        if (DAT_0f2254 == '\0') {
          fuel_cut_ramp_seg_step();
          uVar1 = v_ign_flags_b;
          if ((uVar1 & 0x200) == 0) {
            uVar1 = v_eng_state_flags;
            if ((uVar1 & 0x2000) == 0) {
              v_fuel_cut_ramp_mode = 0;
            }
            else {
              v_fuel_cut_ramp_mode = 1;
            }
          }
        }
        else {
          uVar1 = v_baro_hist_flags;
          if (((uVar1 & 0x1000) == 0) && (DAT_0f2270 == '\0')) {
            DAT_00e17c = 8;
            uVar8 = v_fuel_cut_ramp_mode;
            uVar8 = lib_step2d_u8_x8y8(0x6dae,uVar8,8);
            v_fuel_cut_ramp_idx = uVar8;
            v_fuel_cut_ramp_mode = 0;
          }
          else if (DAT_0f2255 == '\0') {
            uVar1 = v_ign_flags_b;
            if ((uVar1 & 0x400) != 0) {
              uVar1 = v_ign_flags_b;
              v_ign_flags_b = uVar1 & 0xfbff;
              uVar8 = v_fuel_cut_ramp_mode;
              uVar7 = DAT_00e17e;
              uVar7 = lib_step2d_u8_x8y8(0x6dd2,uVar8,uVar7);
              DAT_00e17c = uVar7;
              uVar8 = v_fuel_cut_ramp_mode;
              uVar8 = lib_step2d_u8_x8y8(0x6dae,uVar8,uVar7);
              v_fuel_cut_ramp_idx = uVar8;
              uVar1 = v_ign_flags_b;
              v_ign_flags_b = uVar1 | 0x200;
              uVar1 = v_ign_flags_b;
              if ((uVar1 & 0x800) == 0) {
                uVar1 = v_ign_flags_b;
                v_ign_flags_b = uVar1 | 0x800;
                uVar1 = v_sys_cfg_flags;
                if ((uVar1 & 8) == 0) {
                  uVar8 = v_gear_mt;
                  uVar7 = v_rpm_u8;
                  uVar8 = lib_map2d_u8_x8y8(0x6dba,uVar8,uVar7);
                  DAT_00e17b = uVar8;
                }
                else {
                  uVar1 = v_sys_cfg_flags;
                  if (((uVar1 & 8) == 0) || (DAT_0f22a1 == '\0')) {
                    uVar8 = v_gear_at;
                    uVar7 = v_rpm_u8;
                    uVar8 = lib_map2d_u8_x8y8(0x6dc6,uVar8,uVar7);
                    DAT_00e17b = uVar8;
                  }
                  else {
                    DAT_00e17b = 0;
                  }
                }
                bVar3 = DAT_00e17b;
                DAT_00e17a = bVar3 >> 2;
                DAT_00f7f6 = 1;
              }
            }
          }
          else {
            DAT_00e17c = DAT_0f1d34;
            uVar8 = v_fuel_cut_ramp_mode;
            uVar8 = lib_step2d_u8_x8y8(0x6dae,uVar8,DAT_0f1d34);
            v_fuel_cut_ramp_idx = uVar8;
            uVar1 = v_ign_flags_b;
            v_ign_flags_b = uVar1 | 0x200;
            uVar1 = v_ign_flags_b;
            if ((uVar1 & 0x800) == 0) {
              uVar1 = v_ign_flags_b;
              v_ign_flags_b = uVar1 | 0x800;
              uVar1 = v_sys_cfg_flags;
              if ((uVar1 & 8) == 0) {
                uVar8 = v_gear_mt;
                uVar7 = v_rpm_u8;
                uVar8 = lib_map2d_u8_x8y8(0x6dba,uVar8,uVar7);
                DAT_00e17b = uVar8;
              }
              else {
                uVar1 = v_sys_cfg_flags;
                if (((uVar1 & 8) == 0) || (DAT_0f22a1 == '\0')) {
                  uVar8 = v_gear_at;
                  uVar7 = v_rpm_u8;
                  uVar8 = lib_map2d_u8_x8y8(0x6dc6,uVar8,uVar7);
                  DAT_00e17b = uVar8;
                }
                else {
                  DAT_00e17b = 0;
                }
              }
              bVar3 = DAT_00e17b;
              DAT_00e17a = bVar3 >> 1;
              DAT_00f7f4 = 1;
            }
          }
        }
      }
      else {
        DAT_00e17c = 8;
        uVar8 = v_fuel_cut_ramp_mode;
        uVar8 = lib_step2d_u8_x8y8(0x6dae,uVar8,8);
        v_fuel_cut_ramp_idx = uVar8;
        v_fuel_cut_ramp_mode = 0;
      }
    }
    else if (cVar4 == '\x03') {
      bVar3 = DAT_00e33c;
      if (((bVar3 < (byte)DAT_0f203e) && (uVar1 = v_air_charge, uVar1 < DAT_0f1ba0)) ||
         (uVar1 = v_ign_flags_b, (uVar1 & 0x4000) != 0)) {
        if (DAT_0f2254 == '\0') {
          fuel_cut_ramp_seg_step();
          uVar1 = v_ign_flags_b;
          if ((uVar1 & 0x200) == 0) {
            uVar1 = v_eng_state_flags;
            if ((uVar1 & 0x2000) == 0) {
              v_fuel_cut_ramp_mode = 0;
            }
            else {
              v_fuel_cut_ramp_mode = 1;
            }
          }
        }
        else {
          uVar1 = v_baro_hist_flags;
          if (((uVar1 & 0x1000) == 0) && (DAT_0f2270 == '\0')) {
            DAT_00e17c = 8;
            uVar8 = v_fuel_cut_ramp_mode;
            uVar8 = lib_step2d_u8_x8y8(0x6dae,uVar8,8);
            v_fuel_cut_ramp_idx = uVar8;
            v_fuel_cut_ramp_mode = 0;
          }
          else if (DAT_0f2255 == '\0') {
            uVar1 = v_ign_flags_b;
            if ((uVar1 & 0x400) != 0) {
              uVar1 = v_ign_flags_b;
              v_ign_flags_b = uVar1 & 0xfbff;
              uVar8 = v_fuel_cut_ramp_mode;
              uVar7 = DAT_00e17e;
              uVar7 = lib_step2d_u8_x8y8(0x6dd2,uVar8,uVar7);
              DAT_00e17c = uVar7;
              uVar8 = v_fuel_cut_ramp_mode;
              uVar8 = lib_step2d_u8_x8y8(0x6dae,uVar8,uVar7);
              v_fuel_cut_ramp_idx = uVar8;
              uVar1 = v_ign_flags_b;
              v_ign_flags_b = uVar1 | 0x200;
              uVar1 = v_ign_flags_b;
              if ((uVar1 & 0x800) == 0) {
                uVar1 = v_ign_flags_b;
                v_ign_flags_b = uVar1 | 0x800;
                uVar1 = v_sys_cfg_flags;
                if ((uVar1 & 8) == 0) {
                  uVar8 = v_gear_mt;
                  uVar7 = v_rpm_u8;
                  uVar8 = lib_map2d_u8_x8y8(0x6dba,uVar8,uVar7);
                  DAT_00e17b = uVar8;
                }
                else {
                  uVar1 = v_sys_cfg_flags;
                  if (((uVar1 & 8) == 0) || (DAT_0f22a1 == '\0')) {
                    uVar8 = v_gear_at;
                    uVar7 = v_rpm_u8;
                    uVar8 = lib_map2d_u8_x8y8(0x6dc6,uVar8,uVar7);
                    DAT_00e17b = uVar8;
                  }
                  else {
                    DAT_00e17b = 0;
                  }
                }
                bVar3 = DAT_00e17b;
                DAT_00e17a = bVar3 >> 2;
                DAT_00f7f6 = 1;
              }
            }
          }
          else {
            DAT_00e17c = DAT_0f1d35;
            uVar8 = v_fuel_cut_ramp_mode;
            uVar8 = lib_step2d_u8_x8y8(0x6dae,uVar8,DAT_0f1d35);
            v_fuel_cut_ramp_idx = uVar8;
            uVar1 = v_ign_flags_b;
            v_ign_flags_b = uVar1 | 0x200;
            uVar1 = v_ign_flags_b;
            if ((uVar1 & 0x800) == 0) {
              uVar1 = v_ign_flags_b;
              v_ign_flags_b = uVar1 | 0x800;
              uVar1 = v_sys_cfg_flags;
              if ((uVar1 & 8) == 0) {
                uVar8 = v_gear_mt;
                uVar7 = v_rpm_u8;
                uVar8 = lib_map2d_u8_x8y8(0x6dba,uVar8,uVar7);
                DAT_00e17b = uVar8;
              }
              else {
                uVar1 = v_sys_cfg_flags;
                if (((uVar1 & 8) == 0) || (DAT_0f22a1 == '\0')) {
                  uVar8 = v_gear_at;
                  uVar7 = v_rpm_u8;
                  uVar8 = lib_map2d_u8_x8y8(0x6dc6,uVar8,uVar7);
                  DAT_00e17b = uVar8;
                }
                else {
                  DAT_00e17b = 0;
                }
              }
              bVar3 = DAT_00e17b;
              DAT_00e17a = bVar3 >> 1;
              DAT_00f7f4 = 1;
            }
          }
        }
      }
      else {
        DAT_00e17c = 8;
        uVar8 = v_fuel_cut_ramp_mode;
        uVar8 = lib_step2d_u8_x8y8(0x6dae,uVar8,8);
        v_fuel_cut_ramp_idx = uVar8;
        v_fuel_cut_ramp_mode = 0;
      }
    }
  }
  else {
    v_fuel_cut_ramp_idx = 0;
    v_fuel_cut_ramp_mode = 0;
  }
  uVar5 = v_ign_flags_b;
  uVar1 = v_eng_state_flags;
  uVar6 = v_ign_flags_b;
  v_ign_flags_b = uVar6 & 0xefff | uVar1 & 0x1000;
  uVar5 = v_ign_flags_b;
  uVar1 = v_eng_state_flags;
  uVar6 = v_ign_flags_b;
  v_ign_flags_b = uVar6 & 0xdfff | uVar1 & 0x2000;
  return;
}


/* ---- disassembly ----
0b69bc  movb RL4,0xe17d
0b69c0  cmpb RL4,#0x0
0b69c2  jmpr cc_NE,0x0b6a82
0b69c4  bclr 0xfd3a.0x9
0b69c6  movb RL5,#0x1
0b69c8  movb 0xe17c,RL5
0b69cc  movb 0xe17f,0xff1c
0b69d0  bclr 0xfd3a.0xe
0b69d2  jb 0xfdf4.0x3,0x0b69ec
0b69d6  mov r12,#0x6dba
0b69da  movbz r13,0xe062
0b69de  movbz r14,0xe2c0
0b69e2  calls 0x0978a6
0b69e6  movb 0xe17b,RL4
0b69ea  jmpr cc_UC,0x0b6a12
0b69ec  LAB_0b69ec: jnb 0xfdf4.0x3,0x0b69fe
0b69f0  movb RL4,0x22a1
0b69f4  cmpb RL4,#0x0
0b69f6  jmpr cc_EQ,0x0b69fe
0b69f8  movb 0xe17b,0xff1c
0b69fc  jmpr cc_UC,0x0b6a12
0b69fe  LAB_0b69fe: mov r12,#0x6dc6
0b6a02  movbz r13,0xe063
0b6a06  movbz r14,0xe2c0
0b6a0a  calls 0x0978a6
0b6a0e  movb 0xe17b,RL4
0b6a12  LAB_0b6a12: movb RL4,0x2255
0b6a16  cmpb RL4,#0x0
0b6a18  jmpr cc_EQ,0x0b6a26
0b6a1a  movbz r4,0xe17b
0b6a1e  shr r4,#0x1
0b6a20  movb 0xe17a,RL4
0b6a24  jmpr cc_UC,0x0b6a30
0b6a26  LAB_0b6a26: movbz r4,0xe17b
0b6a2a  shr r4,#0x2
0b6a2c  movb 0xe17a,RL4
0b6a30  LAB_0b6a30: mov 0xf7f4,0xff1c
0b6a34  mov 0xf7f6,0xff1c
0b6a38  bclr 0xfd3a.0xb
0b6a3a  bcmp 0xfd3a.0xc,0xfd30.0xd
0b6a3e  jnb 0xff10.0x1,0x0b6a50
0b6a42  movb RL4,#0x1
0b6a44  movb 0xe17d,RL4
0b6a48  movb RL5,#0x1
0b6a4a  movb 0xe17e,RL5
0b6a4e  bset 0xfd3a.0xa
0b6a50  LAB_0b6a50: bcmp 0xfd30.0xa,0xfd30.0xc
0b6a54  bcmp 0xfd3a.0xd,0xff10.0x2
0b6a58  jnb 0xff10.0x1,0x0b6a6a
0b6a5c  movb RL4,#0x2
0b6a5e  movb 0xe17d,RL4
0b6a62  movb RL5,#0x1
0b6a64  movb 0xe17e,RL5
0b6a68  bset 0xfd3a.0xa
0b6a6a  LAB_0b6a6a: bcmp 0xfd3a.0xd,0xfd30.0xb
0b6a6e  jnb 0xff10.0x1,0x0b6aa2
0b6a72  movb RL4,#0x3
0b6a74  movb 0xe17d,RL4
0b6a78  movb RL5,#0x1
0b6a7a  movb 0xe17e,RL5
0b6a7e  bset 0xfd3a.0xa
0b6a80  jmpr cc_UC,0x0b6aa2
0b6a82  LAB_0b6a82: movb RL4,0xe17d
0b6a86  cmpb RL4,#0x2
0b6a88  jmpr cc_NE,0x0b6aa2
0b6a8a  jnb 0xfd30.0xb,0x0b6aa2
0b6a8e  movb RL5,0x225b
0b6a92  cmpb RL5,#0x0
0b6a94  jmpr cc_EQ,0x0b6aa2
0b6a96  bset 0xfd3a.0xe
0b6a98  movb RL3,#0x3
0b6a9a  movb 0xe17d,RL3
0b6a9e  movb 0xe17a,0xff1c
0b6aa2  LAB_0b6aa2: jnb 0xfd30.0x8,0x0b6aaa
0b6aa6  jmpa cc_UC,0x0b6fa2
0b6aaa  LAB_0b6aaa: jnb 0xfd30.0x9,0x0b6ab2
0b6aae  jmpa cc_UC,0x0b6fa2
0b6ab2  LAB_0b6ab2: jb 0xfdaa.0xc,0x0b6aba
0b6ab6  jmpa cc_UC,0x0b6fa2
0b6aba  LAB_0b6aba: movb RL4,0xe17d
0b6abe  cmpb RL4,#0x1
0b6ac0  jmpr cc_EQ,0x0b6ad2
0b6ac2  cmpb RL4,#0x2
0b6ac4  jmpa cc_EQ,0x0b6c26
0b6ac8  cmpb RL4,#0x3
0b6aca  jmpa cc_EQ,0x0b6de6
0b6ace  jmpa cc_UC,0x0b6faa
0b6ad2  LAB_0b6ad2: bcmp 0xfd30.0xb,0xfd30.0xa
0b6ad6  bcmp 0xff10.0x2,0xfd30.0xc
0b6ada  jnb 0xff10.0x2,0x0b6aea
0b6ade  movb 0xe179,0xff1c
0b6ae2  movb 0xe17d,0xff1c
0b6ae6  jmpa cc_UC,0x0b6faa
0b6aea  LAB_0b6aea: movb RL4,0x2254
0b6aee  cmpb RL4,#0x0
0b6af0  jmpr cc_NE,0x0b6b06
0b6af2  calls 0x0b685e
0b6af6  jnb 0xfd3a.0x9,0x0b6afe
0b6afa  jmpa cc_UC,0x0b6faa
0b6afe  LAB_0b6afe: movb 0xe17d,0xff1c
0b6b02  jmpa cc_UC,0x0b6faa
0b6b06  LAB_0b6b06: jb 0xfd1c.0xc,0x0b6b32
0b6b0a  movb RL4,0x2270
0b6b0e  cmpb RL4,#0x0
0b6b10  jmpr cc_NE,0x0b6b32
0b6b12  movb RL5,#0x8
0b6b14  movb 0xe17c,RL5
0b6b18  mov r12,#0x6dae
0b6b1c  movbz r13,0xe17d
0b6b20  mov r14,#0x8
0b6b22  calls 0x0983a4
0b6b26  movb 0xe179,RL4
0b6b2a  movb 0xe17d,0xff1c
0b6b2e  jmpa cc_UC,0x0b6faa
0b6b32  LAB_0b6b32: movb RL4,0x2255
0b6b36  cmpb RL4,#0x0
0b6b38  jmpr cc_EQ,0x0b6bb4
0b6b3a  movb RL5,0x1d33
0b6b3e  movb 0xe17c,RL5
0b6b42  mov r12,#0x6dae
0b6b46  movbz r13,0xe17d
0b6b4a  movbz r14,RL5
0b6b4c  calls 0x0983a4
0b6b50  movb 0xe179,RL4
0b6b54  bset 0xfd3a.0x9
0b6b56  jnb 0xfd3a.0xb,0x0b6b5e
0b6b5a  jmpa cc_UC,0x0b6faa
0b6b5e  LAB_0b6b5e: bset 0xfd3a.0xb
0b6b60  jb 0xfdf4.0x3,0x0b6b7a
0b6b64  mov r12,#0x6dba
0b6b68  movbz r13,0xe062
0b6b6c  movbz r14,0xe2c0
0b6b70  calls 0x0978a6
0b6b74  movb 0xe17b,RL4
0b6b78  jmpr cc_UC,0x0b6ba0
0b6b7a  LAB_0b6b7a: jnb 0xfdf4.0x3,0x0b6b8c
0b6b7e  movb RL4,0x22a1
0b6b82  cmpb RL4,#0x0
0b6b84  jmpr cc_EQ,0x0b6b8c
0b6b86  movb 0xe17b,0xff1c
0b6b8a  jmpr cc_UC,0x0b6ba0
0b6b8c  LAB_0b6b8c: mov r12,#0x6dc6
0b6b90  movbz r13,0xe063
0b6b94  movbz r14,0xe2c0
0b6b98  calls 0x0978a6
0b6b9c  movb 0xe17b,RL4
0b6ba0  LAB_0b6ba0: movbz r4,0xe17b
0b6ba4  shr r4,#0x1
0b6ba6  movb 0xe17a,RL4
0b6baa  mov r4,#0x1
0b6bac  mov 0xf7f4,r4
0b6bb0  jmpa cc_UC,0x0b6faa
0b6bb4  LAB_0b6bb4: jb 0xfd3a.0xa,0x0b6bbc
0b6bb8  jmpa cc_UC,0x0b6faa
0b6bbc  LAB_0b6bbc: bclr 0xfd3a.0xa
0b6bbe  mov r12,#0x6dd2
0b6bc2  movbz r13,0xe17d
0b6bc6  movbz r14,0xe17e
0b6bca  calls 0x0983a4
0b6bce  movb 0xe17c,RL4
0b6bd2  mov r12,#0x6dae
0b6bd6  movbz r13,0xe17d
0b6bda  movbz r14,RL4
0b6bdc  calls 0x0983a4
0b6be0  movb 0xe179,RL4
0b6be4  bset 0xfd3a.0x9
0b6be6  jnb 0xfd3a.0xb,0x0b6bee
0b6bea  jmpa cc_UC,0x0b6faa
0b6bee  LAB_0b6bee: bset 0xfd3a.0xb
0b6bf0  jb 0xfdf4.0x3,0x0b6c0c
0b6bf4  mov r12,#0x6dba
0b6bf8  movbz r13,0xe062
0b6bfc  movbz r14,0xe2c0
0b6c00  calls 0x0978a6
0b6c04  movb 0xe17b,RL4
0b6c08  jmpa cc_UC,0x0b6f90
0b6c0c  LAB_0b6c0c: jb 0xfdf4.0x3,0x0b6c14
0b6c10  jmpa cc_UC,0x0b6f7c
0b6c14  LAB_0b6c14: movb RL4,0x22a1
0b6c18  cmpb RL4,#0x0
0b6c1a  jmpa cc_EQ,0x0b6f7c
0b6c1e  movb 0xe17b,0xff1c
0b6c22  jmpa cc_UC,0x0b6f90
0b6c26  LAB_0b6c26: movb RL4,0xe2c1
0b6c2a  cmpb RL4,0x1cce
0b6c2e  jmpa cc_SLE,0x0b6dc6
0b6c32  mov r4,0xd1b2
0b6c36  cmp r4,0x1cae
0b6c3a  jmpa cc_SGE,0x0b6dc6
0b6c3e  jnb 0xfd32.0x0,0x0b6c46
0b6c42  jmpa cc_UC,0x0b6dc6
0b6c46  LAB_0b6c46: movb RL4,0xe33c
0b6c4a  cmpb RL4,0x203e
0b6c4e  jmpa cc_NC,0x0b6dc6
0b6c52  mov r4,0xd046
0b6c56  cmp r4,0x1ba0
0b6c5a  jmpa cc_NC,0x0b6dc6
0b6c5e  movb RL4,0x2254
0b6c62  cmpb RL4,#0x0
0b6c64  jmpr cc_NE,0x0b6c88
0b6c66  calls 0x0b685e
0b6c6a  jnb 0xfd3a.0x9,0x0b6c72
0b6c6e  jmpa cc_UC,0x0b6faa
0b6c72  LAB_0b6c72: jnb 0xfd30.0xd,0x0b6c80
0b6c76  movb RL4,#0x1
0b6c78  movb 0xe17d,RL4
0b6c7c  jmpa cc_UC,0x0b6faa
0b6c80  LAB_0b6c80: movb 0xe17d,0xff1c
0b6c84  jmpa cc_UC,0x0b6faa
0b6c88  LAB_0b6c88: jb 0xfd1c.0xc,0x0b6cb4
0b6c8c  movb RL4,0x2270
0b6c90  cmpb RL4,#0x0
0b6c92  jmpr cc_NE,0x0b6cb4
0b6c94  movb RL5,#0x8
0b6c96  movb 0xe17c,RL5
0b6c9a  mov r12,#0x6dae
0b6c9e  movbz r13,0xe17d
0b6ca2  mov r14,#0x8
0b6ca4  calls 0x0983a4
0b6ca8  movb 0xe179,RL4
0b6cac  movb 0xe17d,0xff1c
0b6cb0  jmpa cc_UC,0x0b6faa
0b6cb4  LAB_0b6cb4: movb RL4,0x2255
0b6cb8  cmpb RL4,#0x0
0b6cba  jmpr cc_EQ,0x0b6d36
0b6cbc  movb RL5,0x1d34
0b6cc0  movb 0xe17c,RL5
0b6cc4  mov r12,#0x6dae
0b6cc8  movbz r13,0xe17d
0b6ccc  movbz r14,RL5
0b6cce  calls 0x0983a4
0b6cd2  movb 0xe179,RL4
0b6cd6  bset 0xfd3a.0x9
0b6cd8  jnb 0xfd3a.0xb,0x0b6ce0
0b6cdc  jmpa cc_UC,0x0b6faa
0b6ce0  LAB_0b6ce0: bset 0xfd3a.0xb
0b6ce2  jb 0xfdf4.0x3,0x0b6cfc
0b6ce6  mov r12,#0x6dba
0b6cea  movbz r13,0xe062
0b6cee  movbz r14,0xe2c0
0b6cf2  calls 0x0978a6
0b6cf6  movb 0xe17b,RL4
0b6cfa  jmpr cc_UC,0x0b6d22
0b6cfc  LAB_0b6cfc: jnb 0xfdf4.0x3,0x0b6d0e
0b6d00  movb RL4,0x22a1
0b6d04  cmpb RL4,#0x0
0b6d06  jmpr cc_EQ,0x0b6d0e
0b6d08  movb 0xe17b,0xff1c
0b6d0c  jmpr cc_UC,0x0b6d22
0b6d0e  LAB_0b6d0e: mov r12,#0x6dc6
0b6d12  movbz r13,0xe063
0b6d16  movbz r14,0xe2c0
0b6d1a  calls 0x0978a6
0b6d1e  movb 0xe17b,RL4
0b6d22  LAB_0b6d22: movbz r4,0xe17b
0b6d26  shr r4,#0x1
0b6d28  movb 0xe17a,RL4
0b6d2c  mov r4,#0x1
0b6d2e  mov 0xf7f4,r4
0b6d32  jmpa cc_UC,0x0b6faa
0b6d36  LAB_0b6d36: jb 0xfd3a.0xa,0x0b6d3e
0b6d3a  jmpa cc_UC,0x0b6faa
0b6d3e  LAB_0b6d3e: bclr 0xfd3a.0xa
0b6d40  mov r12,#0x6dd2
0b6d44  movbz r13,0xe17d
0b6d48  movbz r14,0xe17e
0b6d4c  calls 0x0983a4
0b6d50  movb 0xe17c,RL4
0b6d54  mov r12,#0x6dae
0b6d58  movbz r13,0xe17d
0b6d5c  movbz r14,RL4
0b6d5e  calls 0x0983a4
0b6d62  movb 0xe179,RL4
0b6d66  bset 0xfd3a.0x9
0b6d68  jnb 0xfd3a.0xb,0x0b6d70
0b6d6c  jmpa cc_UC,0x0b6faa
0b6d70  LAB_0b6d70: bset 0xfd3a.0xb
0b6d72  jb 0xfdf4.0x3,0x0b6d8c
0b6d76  mov r12,#0x6dba
0b6d7a  movbz r13,0xe062
0b6d7e  movbz r14,0xe2c0
0b6d82  calls 0x0978a6
0b6d86  movb 0xe17b,RL4
0b6d8a  jmpr cc_UC,0x0b6db2
0b6d8c  LAB_0b6d8c: jnb 0xfdf4.0x3,0x0b6d9e
0b6d90  movb RL4,0x22a1
0b6d94  cmpb RL4,#0x0
0b6d96  jmpr cc_EQ,0x0b6d9e
0b6d98  movb 0xe17b,0xff1c
0b6d9c  jmpr cc_UC,0x0b6db2
0b6d9e  LAB_0b6d9e: mov r12,#0x6dc6
0b6da2  movbz r13,0xe063
0b6da6  movbz r14,0xe2c0
0b6daa  calls 0x0978a6
0b6dae  movb 0xe17b,RL4
0b6db2  LAB_0b6db2: movbz r4,0xe17b
0b6db6  shr r4,#0x2
0b6db8  movb 0xe17a,RL4
0b6dbc  mov r4,#0x1
0b6dbe  mov 0xf7f6,r4
0b6dc2  jmpa cc_UC,0x0b6faa
0b6dc6  LAB_0b6dc6: movb RL4,#0x8
0b6dc8  movb 0xe17c,RL4
0b6dcc  mov r12,#0x6dae
0b6dd0  movbz r13,0xe17d
0b6dd4  mov r14,#0x8
0b6dd6  calls 0x0983a4
0b6dda  movb 0xe179,RL4
0b6dde  movb 0xe17d,0xff1c
0b6de2  jmpa cc_UC,0x0b6faa
0b6de6  LAB_0b6de6: movb RL4,0xe33c
0b6dea  cmpb RL4,0x203e
0b6dee  jmpr cc_NC,0x0b6dfa
0b6df0  mov r4,0xd046
0b6df4  cmp r4,0x1ba0
0b6df8  jmpr cc_C,0x0b6e02
0b6dfa  LAB_0b6dfa: jb 0xfd3a.0xe,0x0b6e02
0b6dfe  jmpa cc_UC,0x0b6f5e
0b6e02  LAB_0b6e02: movb RL4,0x2254
0b6e06  cmpb RL4,#0x0
0b6e08  jmpr cc_NE,0x0b6e2c
0b6e0a  calls 0x0b685e
0b6e0e  jnb 0xfd3a.0x9,0x0b6e16
0b6e12  jmpa cc_UC,0x0b6faa
0b6e16  LAB_0b6e16: jnb 0xfd30.0xd,0x0b6e24
0b6e1a  movb RL4,#0x1
0b6e1c  movb 0xe17d,RL4
0b6e20  jmpa cc_UC,0x0b6faa
0b6e24  LAB_0b6e24: movb 0xe17d,0xff1c
0b6e28  jmpa cc_UC,0x0b6faa
0b6e2c  LAB_0b6e2c: jb 0xfd1c.0xc,0x0b6e58
0b6e30  movb RL4,0x2270
0b6e34  cmpb RL4,#0x0
0b6e36  jmpr cc_NE,0x0b6e58
0b6e38  movb RL5,#0x8
0b6e3a  movb 0xe17c,RL5
0b6e3e  mov r12,#0x6dae
0b6e42  movbz r13,0xe17d
0b6e46  mov r14,#0x8
0b6e48  calls 0x0983a4
0b6e4c  movb 0xe179,RL4
0b6e50  movb 0xe17d,0xff1c
0b6e54  jmpa cc_UC,0x0b6faa
0b6e58  LAB_0b6e58: movb RL4,0x2255
0b6e5c  cmpb RL4,#0x0
0b6e5e  jmpr cc_EQ,0x0b6ed8
0b6e60  movb RL5,0x1d35
0b6e64  movb 0xe17c,RL5
0b6e68  mov r12,#0x6dae
0b6e6c  movbz r13,0xe17d
0b6e70  movbz r14,RL5
0b6e72  calls 0x0983a4
0b6e76  movb 0xe179,RL4
0b6e7a  bset 0xfd3a.0x9
0b6e7c  jnb 0xfd3a.0xb,0x0b6e84
0b6e80  jmpa cc_UC,0x0b6faa
0b6e84  LAB_0b6e84: bset 0xfd3a.0xb
0b6e86  jb 0xfdf4.0x3,0x0b6ea0
0b6e8a  mov r12,#0x6dba
0b6e8e  movbz r13,0xe062
0b6e92  movbz r14,0xe2c0
0b6e96  calls 0x0978a6
0b6e9a  movb 0xe17b,RL4
0b6e9e  jmpr cc_UC,0x0b6ec6
0b6ea0  LAB_0b6ea0: jnb 0xfdf4.0x3,0x0b6eb2
0b6ea4  movb RL4,0x22a1
0b6ea8  cmpb RL4,#0x0
0b6eaa  jmpr cc_EQ,0x0b6eb2
0b6eac  movb 0xe17b,0xff1c
0b6eb0  jmpr cc_UC,0x0b6ec6
0b6eb2  LAB_0b6eb2: mov r12,#0x6dc6
0b6eb6  movbz r13,0xe063
0b6eba  movbz r14,0xe2c0
0b6ebe  calls 0x0978a6
0b6ec2  movb 0xe17b,RL4
0b6ec6  LAB_0b6ec6: movbz r4,0xe17b
0b6eca  shr r4,#0x1
0b6ecc  movb 0xe17a,RL4
0b6ed0  mov r4,#0x1
0b6ed2  mov 0xf7f4,r4
0b6ed6  jmpr cc_UC,0x0b6faa
0b6ed8  LAB_0b6ed8: jnb 0xfd3a.0xa,0x0b6faa
0b6edc  bclr 0xfd3a.0xa
0b6ede  mov r12,#0x6dd2
0b6ee2  movbz r13,0xe17d
0b6ee6  movbz r14,0xe17e
0b6eea  calls 0x0983a4
0b6eee  movb 0xe17c,RL4
0b6ef2  mov r12,#0x6dae
0b6ef6  movbz r13,0xe17d
0b6efa  movbz r14,RL4
0b6efc  calls 0x0983a4
0b6f00  movb 0xe179,RL4
0b6f04  bset 0xfd3a.0x9
0b6f06  jb 0xfd3a.0xb,0x0b6faa
0b6f0a  bset 0xfd3a.0xb
0b6f0c  jb 0xfdf4.0x3,0x0b6f26
0b6f10  mov r12,#0x6dba
0b6f14  movbz r13,0xe062
0b6f18  movbz r14,0xe2c0
0b6f1c  calls 0x0978a6
0b6f20  movb 0xe17b,RL4
0b6f24  jmpr cc_UC,0x0b6f4c
0b6f26  LAB_0b6f26: jnb 0xfdf4.0x3,0x0b6f38
0b6f2a  movb RL4,0x22a1
0b6f2e  cmpb RL4,#0x0
0b6f30  jmpr cc_EQ,0x0b6f38
0b6f32  movb 0xe17b,0xff1c
0b6f36  jmpr cc_UC,0x0b6f4c
0b6f38  LAB_0b6f38: mov r12,#0x6dc6
0b6f3c  movbz r13,0xe063
0b6f40  movbz r14,0xe2c0
0b6f44  calls 0x0978a6
0b6f48  movb 0xe17b,RL4
0b6f4c  LAB_0b6f4c: movbz r4,0xe17b
0b6f50  shr r4,#0x2
0b6f52  movb 0xe17a,RL4
0b6f56  mov r4,#0x1
0b6f58  mov 0xf7f6,r4
0b6f5c  jmpr cc_UC,0x0b6faa
0b6f5e  LAB_0b6f5e: movb RL4,#0x8
0b6f60  movb 0xe17c,RL4
0b6f64  mov r12,#0x6dae
0b6f68  movbz r13,0xe17d
0b6f6c  mov r14,#0x8
0b6f6e  calls 0x0983a4
0b6f72  movb 0xe179,RL4
0b6f76  movb 0xe17d,0xff1c
0b6f7a  jmpr cc_UC,0x0b6faa
0b6f7c  LAB_0b6f7c: mov r12,#0x6dc6
0b6f80  movbz r13,0xe063
0b6f84  movbz r14,0xe2c0
0b6f88  calls 0x0978a6
0b6f8c  movb 0xe17b,RL4
0b6f90  LAB_0b6f90: movbz r4,0xe17b
0b6f94  shr r4,#0x2
0b6f96  movb 0xe17a,RL4
0b6f9a  mov r4,#0x1
0b6f9c  mov 0xf7f6,r4
0b6fa0  jmpr cc_UC,0x0b6faa
0b6fa2  LAB_0b6fa2: movb 0xe179,0xff1c
0b6fa6  movb 0xe17d,0xff1c
0b6faa  LAB_0b6faa: bmov 0xfd3a.0xc,0xfd30.0xc
0b6fae  bmov 0xfd3a.0xd,0xfd30.0xd
0b6fb2  rets
*/
