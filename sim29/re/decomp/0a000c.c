// gear_ratio_calc_10ms @ 0a000c  (878 bytes)

/* 10 ms Q1 (task 0x0F 0d2822) gear detection & clutch debounce: computes RPM/VSS ratio
   0xE44A=muldiv(0xD198,0x6464,0xD474), matches 6-gear windows 0xF1A66..0xF1A7D (Focus IB5 vs Morgan
   MT75) -> v_gear_mt 0xE062, or CAN AT gear 0xE0A0 -> v_gear_at 0xE063 */

void gear_ratio_calc_10ms(void)

{
  undefined1 uVar1;
  char cVar2;
  byte bVar3;
  undefined1 uVar4;
  undefined2 uVar5;
  short sVar6;
  undefined2 uVar7;
  undefined2 uVar8;
  ushort uVar9;
  ushort uVar10;
  short sVar11;
  
  if (c_gear_raw_mode == '\0') {
    sVar11 = DAT_00d474;
    if ((sVar11 == 0) || (uVar9 = v_vss_tc_flags, (uVar9 & 0x10) != 0)) {
      v_gear_ratio_raw = 0xffff;
    }
    else {
      uVar7 = v_rpm_u16;
      uVar7 = lib_muldiv_u16_rnd_sat(uVar7,0x6464,sVar11);
      v_gear_ratio_raw = uVar7;
    }
    uVar4 = v_rpm_u8;
    uVar1 = v_gear_mt;
    uVar8 = lib_step2d_u16_x8y8(0x52c4,uVar4,uVar1);
    uVar5 = v_gear_ratio_filt;
    uVar7 = v_gear_ratio_raw;
    uVar9 = lib_lerp_u16(uVar5,uVar7,uVar8);
    v_gear_ratio_filt = uVar9;
  }
  else {
    uVar9 = v_baro_hist_flags;
    if ((((uVar9 & 0x2000) == 0) && (sVar11 = DAT_00d474, sVar11 != 0)) &&
       (uVar9 = v_vss_tc_flags, (uVar9 & 0x10) == 0)) {
      uVar7 = v_rpm_u16;
      uVar7 = lib_muldiv_u16_rnd_sat(uVar7,0x6464,sVar11);
      v_gear_ratio_raw = uVar7;
    }
    else {
      v_gear_ratio_raw = 0xffff;
    }
    uVar9 = v_gear_ratio_raw;
  }
  uVar10 = v_sys_cfg_flags;
  if ((uVar10 & 8) == 0) {
    v_gear_at = 0;
    uVar10 = v_eng_state_flags;
    if ((((uVar10 & 0x100) == 0) && (uVar10 = v_eng_state_flags, (uVar10 & 0x200) == 0)) &&
       (sVar11 = v_gear_ratio_raw, sVar11 != -1)) {
      if ((uVar9 < c_gear_ratio_lo) || (c_gear_ratio_hi <= uVar9)) {
        if ((uVar9 < DAT_0f1a74) || (DAT_0f1a68 <= uVar9)) {
          if ((uVar9 < DAT_0f1a76) || (DAT_0f1a6a <= uVar9)) {
            if ((uVar9 < DAT_0f1a78) || (DAT_0f1a6c <= uVar9)) {
              if ((uVar9 < DAT_0f1a7a) || (DAT_0f1a6e <= uVar9)) {
                if ((uVar9 < DAT_0f1a7c) || (DAT_0f1a70 <= uVar9)) {
                  sVar11 = 0;
                }
                else {
                  sVar11 = 6;
                }
              }
              else {
                sVar11 = 5;
              }
            }
            else {
              sVar11 = 4;
            }
          }
          else {
            sVar11 = 3;
          }
        }
        else {
          sVar11 = 2;
        }
      }
      else {
        sVar11 = 1;
      }
      sVar6 = v_gear_cand;
      if (sVar11 != sVar6) {
        v_gear_cand = sVar11;
        if (sVar11 == 0) {
          if (c_gear_raw_mode == '\0') {
            v_gear_deb_cnt = DAT_0f1a64;
          }
          else {
            v_gear_deb_cnt = DAT_0f1a62;
          }
        }
        else if (c_gear_raw_mode == '\0') {
          v_gear_deb_cnt = DAT_0f1a63;
        }
        else {
          v_gear_deb_cnt = DAT_0f1a61;
        }
      }
      cVar2 = v_gear_deb_cnt;
      if (cVar2 == '\0') {
        v_gear_mt = (char)sVar11;
      }
      else {
        cVar2 = v_gear_deb_cnt;
        v_gear_deb_cnt = cVar2 + -1;
      }
    }
    else {
      v_gear_mt = 0;
    }
  }
  else {
    v_gear_mt = 0;
    uVar9 = v_eng_state_flags;
    if (((uVar9 & 0x100) == 0) && (uVar9 = v_eng_state_flags, (uVar9 & 0x200) == 0)) {
      cVar2 = DAT_00e0a0;
      if (cVar2 == '\x0f') {
        v_gear_at = DAT_0f1a7e;
      }
      else {
        uVar1 = DAT_00e0a0;
        v_gear_at = uVar1;
      }
    }
    else {
      v_gear_at = 0;
    }
  }
  uVar9 = v_sys_cfg_flags;
  if ((uVar9 & 8) == 0) {
    uVar9 = v_can_rx_flags_a;
    uVar10 = v_eng_thst_flags;
    if (((uVar10 & 1) != (uVar9 >> 6 & 1)) && (uVar9 = v_can_rx_flags_a, (uVar9 & 0x40) == 0)) {
      v_clutch_deb_cnt = 0;
    }
    uVar9 = PSW;
    uVar10 = PSW;
    PSW = uVar10 & 0xffbf | ((uVar9 & 8) >> 3 ^ 1) << 6;
    uVar10 = PSW;
    uVar9 = v_eng_thst_flags;
    v_eng_thst_flags = uVar9 & 0xfffe | (uVar10 & 0x40) >> 6;
    uVar9 = v_can_rx_flags_a;
    if ((uVar9 & 0x40) == 0) {
      uVar9 = v_baro_hist_flags;
      v_baro_hist_flags = uVar9 & 0xbfff;
      v_clutch_deb_cnt = 0;
    }
    else {
      uVar9 = v_clutch_deb_cnt;
      if (DAT_0f18f2 <= uVar9) {
        uVar9 = v_baro_hist_flags;
        v_baro_hist_flags = uVar9 | 0x4000;
      }
      uVar9 = v_clutch_deb_cnt;
      if (uVar9 < DAT_0f18f2) {
        v_clutch_deb_cnt = uVar9 + 1;
      }
      else {
        v_clutch_deb_cnt = DAT_0f18f2;
      }
    }
  }
  else {
    uVar9 = v_baro_hist_flags;
    v_baro_hist_flags = uVar9 & 0xbfff;
  }
  uVar9 = v_sys_cfg_flags;
  if ((uVar9 & 8) == 0) {
    uVar9 = PSW;
    if (((uVar9 & 1) != 0) && (uVar9 = v_baro_hist_flags, (uVar9 & 0x4000) == 0)) {
      DAT_00e44e = 0;
    }
    uVar9 = v_baro_hist_flags;
    uVar10 = v_eng_thst_flags;
    v_eng_thst_flags = uVar10 & 0xfffd | ((uVar9 & 0x4000) >> 0xe) << 1;
    uVar9 = v_baro_hist_flags;
    if ((uVar9 & 0x4000) == 0) {
      uVar9 = v_baro_hist_flags;
      v_baro_hist_flags = uVar9 & 0xdfff;
      DAT_00e44e = 0;
    }
    else {
      uVar9 = DAT_00e44e;
      if ((uVar9 < DAT_0f18f6) && (uVar9 = v_mon_flags_fd2c, (uVar9 & 0x2000) != 0)) {
        uVar9 = v_baro_hist_flags;
        v_baro_hist_flags = uVar9 | 0x2000;
      }
      uVar9 = DAT_00e44e;
      if (uVar9 < DAT_0f18f6) {
        DAT_00e44e = uVar9 + 1;
      }
      else {
        DAT_00e44e = DAT_0f18f6;
      }
    }
  }
  else {
    uVar9 = v_baro_hist_flags;
    v_baro_hist_flags = uVar9 & 0xdfff;
  }
  if (c_gear_raw_mode == '\0') {
    uVar9 = v_eng_state_flags;
    if ((uVar9 & 0x100) == 0) {
      uVar9 = v_sys_cfg_flags;
      if ((uVar9 & 8) == 0) {
        cVar2 = v_gear_mt;
        if ((cVar2 == '\0') || (bVar3 = v_vss_kmh, bVar3 < DAT_0f21ef)) {
          uVar9 = v_baro_hist_flags;
          v_baro_hist_flags = uVar9 & 0xefff;
        }
        else {
          uVar9 = v_tq_revlim_ac_flags;
          uVar10 = DAT_0f1b64;
          if (((uVar9 & 0x8000) != 0) && (uVar9 = v_baro_hist_flags, (uVar9 & 0x800) == 0)) {
            uVar10 = lib_sub_sat_u16(DAT_0f1b64,DAT_0f1b66);
          }
          bVar3 = v_rpm_u8;
          if ((DAT_0f1c75 < bVar3) || (uVar9 = v_air_charge, uVar10 < uVar9)) {
            uVar9 = v_baro_hist_flags;
            v_baro_hist_flags = uVar9 | 0x1000;
          }
          else {
            uVar9 = v_baro_hist_flags;
            v_baro_hist_flags = uVar9 & 0xefff;
          }
        }
      }
      else {
        bVar3 = v_vss_kmh;
        if (bVar3 < DAT_0f21ef) {
          uVar9 = v_baro_hist_flags;
          v_baro_hist_flags = uVar9 & 0xefff;
        }
        else {
          uVar9 = v_baro_hist_flags;
          uVar10 = v_baro_hist_flags;
          v_baro_hist_flags = uVar10 & 0xefff | ((uVar9 & 0x800) >> 0xb) << 0xc;
        }
      }
    }
    else {
      uVar9 = v_baro_hist_flags;
      v_baro_hist_flags = uVar9 & 0xefff;
    }
  }
  else {
    uVar9 = v_eng_state_flags;
    if ((uVar9 & 0x100) == 0) {
      uVar9 = v_sys_cfg_flags;
      if ((uVar9 & 8) == 0) {
        uVar9 = v_baro_hist_flags;
        if ((((uVar9 & 0x2000) == 0) && (cVar2 = v_gear_mt, cVar2 != '\0')) &&
           (bVar3 = v_vss_kmh, DAT_0f21ef <= bVar3)) {
          uVar9 = v_tq_revlim_ac_flags;
          uVar10 = DAT_0f1b64;
          if (((uVar9 & 0x8000) != 0) && (uVar9 = v_baro_hist_flags, (uVar9 & 0x800) == 0)) {
            uVar10 = lib_sub_sat_u16(DAT_0f1b64,DAT_0f1b66);
          }
          bVar3 = v_rpm_u8;
          if ((DAT_0f1c75 < bVar3) || (uVar9 = v_air_charge, uVar10 < uVar9)) {
            uVar9 = v_baro_hist_flags;
            v_baro_hist_flags = uVar9 | 0x1000;
          }
          else {
            uVar9 = v_baro_hist_flags;
            v_baro_hist_flags = uVar9 & 0xefff;
          }
        }
        else {
          uVar9 = v_baro_hist_flags;
          v_baro_hist_flags = uVar9 & 0xefff;
        }
      }
      else {
        bVar3 = v_vss_kmh;
        if (bVar3 < DAT_0f21ef) {
          uVar9 = v_baro_hist_flags;
          v_baro_hist_flags = uVar9 & 0xefff;
        }
        else {
          uVar9 = v_baro_hist_flags;
          uVar10 = v_baro_hist_flags;
          v_baro_hist_flags = uVar10 & 0xefff | ((uVar9 & 0x800) >> 0xb) << 0xc;
        }
      }
    }
    else {
      uVar9 = v_baro_hist_flags;
      v_baro_hist_flags = uVar9 & 0xefff;
    }
  }
  uVar9 = PSW;
  uVar10 = PSW;
  PSW = uVar10 & 0xffbf | ((uVar9 & 8) >> 3 ^ 1) << 6;
  uVar10 = PSW;
  uVar9 = v_baro_hist_flags;
  v_baro_hist_flags = uVar9 & 0x7fff | ((uVar10 & 0x40) >> 6) << 0xf;
  uVar9 = v_sys_cfg_flags;
  if ((uVar9 & 8) == 0) {
    uVar9 = v_baro_hist_flags;
    v_baro_hist_flags = uVar9 & 0xf7ff;
  }
  else {
    bVar3 = DAT_00e0a1;
    if ((bVar3 < 0x10) && (uVar9 = v_sys_cfg_flags, (uVar9 & 0x800) == 0)) {
      if ((bVar3 == 0) || ((((bVar3 == 1 || (bVar3 == 3)) || (bVar3 == 4)) || (bVar3 == 5)))) {
        uVar9 = v_baro_hist_flags;
        v_baro_hist_flags = uVar9 & 0xf7ff;
      }
      else {
        uVar9 = v_baro_hist_flags;
        v_baro_hist_flags = uVar9 | 0x800;
      }
    }
  }
  return;
}


/* ---- disassembly ----
0a000c  mov [-r0],r9
0a000e  movb RL4,0x2268
0a0012  cmpb RL4,#0x0
0a0014  jmpr cc_EQ,0x0a0044
0a0016  jb 0xfd1c.0xd,0x0a003a
0a001a  mov r4,0xd474
0a001e  cmp r4,#0x0
0a0020  jmpr cc_EQ,0x0a003a
0a0022  jb 0xfd8c.0x4,0x0a003a
0a0026  mov r12,0xd198
0a002a  mov r13,#0x6464
0a002e  mov r14,r4
0a0030  calls 0x098794
0a0034  mov 0xe44a,r4
0a0038  jmpr cc_UC,0x0a003e
0a003a  LAB_0a003a: mov 0xe44a,0xff1e
0a003e  LAB_0a003e: mov r9,0xe44a
0a0042  jmpr cc_UC,0x0a008c
0a0044  LAB_0a0044: mov r4,0xd474
0a0048  cmp r4,#0x0
0a004a  jmpr cc_EQ,0x0a0064
0a004c  jb 0xfd8c.0x4,0x0a0064
0a0050  mov r12,0xd198
0a0054  mov r13,#0x6464
0a0058  mov r14,r4
0a005a  calls 0x098794
0a005e  mov 0xe44a,r4
0a0062  jmpr cc_UC,0x0a0068
0a0064  LAB_0a0064: mov 0xe44a,0xff1e
0a0068  LAB_0a0068: mov r12,#0x52c4
0a006c  movbz r13,0xe2c0
0a0070  movbz r14,0xe062
0a0074  calls 0x098410
0a0078  mov r14,r4
0a007a  mov r12,0xe44c
0a007e  mov r13,0xe44a
0a0082  calls 0x098580
0a0086  mov 0xe44c,r4
0a008a  mov r9,r4
0a008c  LAB_0a008c: jnb 0xfdf4.0x3,0x0a00c6
0a0090  movb 0xe062,0xff1c
0a0094  jb 0xfd30.0x8,0x0a009c
0a0098  jnb 0xfd30.0x9,0x0a00a4
0a009c  LAB_0a009c: movb 0xe063,0xff1c
0a00a0  jmpa cc_UC,0x0a019c
0a00a4  LAB_0a00a4: movb RL4,0xe0a0
0a00a8  cmpb RL4,#0xf
0a00ac  jmpr cc_NE,0x0a00ba
0a00ae  movb RL5,0x1a7e
0a00b2  movb 0xe063,RL5
0a00b6  jmpa cc_UC,0x0a019c
0a00ba  LAB_0a00ba: movb RL4,0xe0a0
0a00be  movb 0xe063,RL4
0a00c2  jmpa cc_UC,0x0a019c
0a00c6  LAB_0a00c6: movb 0xe063,0xff1c
0a00ca  jb 0xfd30.0x8,0x0a00dc
0a00ce  jb 0xfd30.0x9,0x0a00dc
0a00d2  mov r4,0xe44a
0a00d6  cmp r4,#0xffff
0a00da  jmpr cc_NE,0x0a00e2
0a00dc  LAB_0a00dc: movb 0xe062,0xff1c
0a00e0  jmpr cc_UC,0x0a019c
0a00e2  LAB_0a00e2: cmp r9,0x1a72
0a00e6  jmpr cc_C,0x0a00f2
0a00e8  cmp r9,0x1a66
0a00ec  jmpr cc_NC,0x0a00f2
0a00ee  mov r9,#0x1
0a00f0  jmpr cc_UC,0x0a0144
0a00f2  LAB_0a00f2: cmp r9,0x1a74
0a00f6  jmpr cc_C,0x0a0102
0a00f8  cmp r9,0x1a68
0a00fc  jmpr cc_NC,0x0a0102
0a00fe  mov r9,#0x2
0a0100  jmpr cc_UC,0x0a0144
0a0102  LAB_0a0102: cmp r9,0x1a76
0a0106  jmpr cc_C,0x0a0112
0a0108  cmp r9,0x1a6a
0a010c  jmpr cc_NC,0x0a0112
0a010e  mov r9,#0x3
0a0110  jmpr cc_UC,0x0a0144
0a0112  LAB_0a0112: cmp r9,0x1a78
0a0116  jmpr cc_C,0x0a0122
0a0118  cmp r9,0x1a6c
0a011c  jmpr cc_NC,0x0a0122
0a011e  mov r9,#0x4
0a0120  jmpr cc_UC,0x0a0144
0a0122  LAB_0a0122: cmp r9,0x1a7a
0a0126  jmpr cc_C,0x0a0132
0a0128  cmp r9,0x1a6e
0a012c  jmpr cc_NC,0x0a0132
0a012e  mov r9,#0x5
0a0130  jmpr cc_UC,0x0a0144
0a0132  LAB_0a0132: cmp r9,0x1a7c
0a0136  jmpr cc_C,0x0a0142
0a0138  cmp r9,0x1a70
0a013c  jmpr cc_NC,0x0a0142
0a013e  mov r9,#0x6
0a0140  jmpr cc_UC,0x0a0144
0a0142  LAB_0a0142: mov r9,#0x0
0a0144  LAB_0a0144: cmp r9,0xe452
0a0148  jmpr cc_EQ,0x0a0188
0a014a  mov 0xe452,r9
0a014e  cmp r9,#0x0
0a0150  jmpr cc_NE,0x0a016e
0a0152  movb RL4,0x2268
0a0156  cmpb RL4,#0x0
0a0158  jmpr cc_EQ,0x0a0164
0a015a  movb RL5,0x1a62
0a015e  movb 0xe064,RL5
0a0162  jmpr cc_UC,0x0a0188
0a0164  LAB_0a0164: movb RL4,0x1a64
0a0168  movb 0xe064,RL4
0a016c  jmpr cc_UC,0x0a0188
0a016e  LAB_0a016e: movb RL4,0x2268
0a0172  cmpb RL4,#0x0
0a0174  jmpr cc_EQ,0x0a0180
0a0176  movb RL5,0x1a61
0a017a  movb 0xe064,RL5
0a017e  jmpr cc_UC,0x0a0188
0a0180  LAB_0a0180: movb RL4,0x1a63
0a0184  movb 0xe064,RL4
0a0188  LAB_0a0188: movb RL4,0xe064
0a018c  cmpb RL4,#0x0
0a018e  jmpr cc_NE,0x0a0198
0a0190  mov r5,r9
0a0192  movb 0xe062,RL5
0a0196  jmpr cc_UC,0x0a019c
0a0198  LAB_0a0198: addb 0xe064,0xff1e
0a019c  LAB_0a019c: jb 0xfdf4.0x3,0x0a0208
0a01a0  mov r4,0xc946
0a01a4  shr r4,#0x6
0a01a6  and r4,#0x1
0a01a8  mov r5,#0x0
0a01aa  bmov r5.0x0,0xfd1e.0x0
0a01ae  cmp r5,r4
0a01b0  jmpr cc_EQ,0x0a01be
0a01b2  mov r4,0xc946
0a01b6  jb r4.0x6,0x0a01be
0a01ba  mov 0xe450,0xff1c
0a01be  LAB_0a01be: mov r4,0xc946
0a01c2  shr r4,#0x6
0a01c4  and r4,#0x1
0a01c6  cmp r4,#0x0
0a01c8  bmovn 0xff10.0x6,0xff10.0x3
0a01cc  bmov 0xfd1e.0x0,0xff10.0x6
0a01d0  mov r4,0xc946
0a01d4  jnb r4.0x6,0x0a0200
0a01d8  mov r5,0xe450
0a01dc  cmp r5,0x18f2
0a01e0  jmpr cc_C,0x0a01e4
0a01e2  bset 0xfd1c.0xe
0a01e4  LAB_0a01e4: mov r4,0xe450
0a01e8  cmp r4,0x18f2
0a01ec  jmpr cc_NC,0x0a01f6
0a01ee  add r4,#0x1
0a01f0  mov 0xe450,r4
0a01f4  jmpr cc_UC,0x0a020a
0a01f6  LAB_0a01f6: mov r4,0x18f2
0a01fa  mov 0xe450,r4
0a01fe  jmpr cc_UC,0x0a020a
0a0200  LAB_0a0200: bclr 0xfd1c.0xe
0a0202  mov 0xe450,0xff1c
0a0206  jmpr cc_UC,0x0a020a
0a0208  LAB_0a0208: bclr 0xfd1c.0xe
0a020a  LAB_0a020a: jb 0xfdf4.0x3,0x0a025a
0a020e  bcmp 0xfd1e.0x1,0xfd1c.0xe
0a0212  jnb 0xff10.0x0,0x0a021e
0a0216  jb 0xfd1c.0xe,0x0a021e
0a021a  mov 0xe44e,0xff1c
0a021e  LAB_0a021e: bmov 0xfd1e.0x1,0xfd1c.0xe
0a0222  jnb 0xfd1c.0xe,0x0a0252
0a0226  mov r4,0xe44e
0a022a  cmp r4,0x18f6
0a022e  jmpr cc_NC,0x0a0236
0a0230  jnb 0xfd2c.0xd,0x0a0236
0a0234  bset 0xfd1c.0xd
0a0236  LAB_0a0236: mov r4,0xe44e
0a023a  cmp r4,0x18f6
0a023e  jmpr cc_NC,0x0a0248
0a0240  add r4,#0x1
0a0242  mov 0xe44e,r4
0a0246  jmpr cc_UC,0x0a025c
0a0248  LAB_0a0248: mov r4,0x18f6
0a024c  mov 0xe44e,r4
0a0250  jmpr cc_UC,0x0a025c
0a0252  LAB_0a0252: bclr 0xfd1c.0xd
0a0254  mov 0xe44e,0xff1c
0a0258  jmpr cc_UC,0x0a025c
0a025a  LAB_0a025a: bclr 0xfd1c.0xd
0a025c  LAB_0a025c: movb RL4,0x2268
0a0260  cmpb RL4,#0x0
0a0262  jmpr cc_EQ,0x0a02d0
0a0264  jnb 0xfd30.0x8,0x0a026e
0a0268  bclr 0xfd1c.0xc
0a026a  jmpa cc_UC,0x0a0334
0a026e  LAB_0a026e: jnb 0xfdf4.0x3,0x0a0286
0a0272  movb RL4,0xe39e
0a0276  cmpb RL4,0x21ef
0a027a  jmpr cc_C,0x0a0282
0a027c  bmov 0xfd1c.0xc,0xfd1c.0xb
0a0280  jmpr cc_UC,0x0a0334
0a0282  LAB_0a0282: bclr 0xfd1c.0xc
0a0284  jmpr cc_UC,0x0a0334
0a0286  LAB_0a0286: jb 0xfd1c.0xd,0x0a02cc
0a028a  movb RL4,0xe062
0a028e  cmpb RL4,#0x0
0a0290  jmpr cc_ULE,0x0a02cc
0a0292  movb RL5,0xe39e
0a0296  cmpb RL5,0x21ef
0a029a  jmpr cc_C,0x0a02cc
0a029c  mov r9,0x1b64
0a02a0  jnb 0xfd14.0xf,0x0a02b4
0a02a4  jb 0xfd1c.0xb,0x0a02b4
0a02a8  mov r12,r9
0a02aa  mov r13,0x1b66
0a02ae  calls 0x09909e
0a02b2  mov r9,r4
0a02b4  LAB_0a02b4: movb RL4,0xe2c0
0a02b8  cmpb RL4,0x1c75
0a02bc  jmpr cc_UGT,0x0a02c8
0a02be  cmp r9,0xd046
0a02c2  jmpr cc_C,0x0a02c8
0a02c4  bclr 0xfd1c.0xc
0a02c6  jmpr cc_UC,0x0a0334
0a02c8  LAB_0a02c8: bset 0xfd1c.0xc
0a02ca  jmpr cc_UC,0x0a0334
0a02cc  LAB_0a02cc: bclr 0xfd1c.0xc
0a02ce  jmpr cc_UC,0x0a0334
0a02d0  LAB_0a02d0: jnb 0xfd30.0x8,0x0a02d8
0a02d4  bclr 0xfd1c.0xc
0a02d6  jmpr cc_UC,0x0a0334
0a02d8  LAB_0a02d8: jnb 0xfdf4.0x3,0x0a02f0
0a02dc  movb RL4,0xe39e
0a02e0  cmpb RL4,0x21ef
0a02e4  jmpr cc_C,0x0a02ec
0a02e6  bmov 0xfd1c.0xc,0xfd1c.0xb
0a02ea  jmpr cc_UC,0x0a0334
0a02ec  LAB_0a02ec: bclr 0xfd1c.0xc
0a02ee  jmpr cc_UC,0x0a0334
0a02f0  LAB_0a02f0: movb RL4,0xe062
0a02f4  cmpb RL4,#0x0
0a02f6  jmpr cc_ULE,0x0a0332
0a02f8  movb RL5,0xe39e
0a02fc  cmpb RL5,0x21ef
0a0300  jmpr cc_C,0x0a0332
0a0302  mov r9,0x1b64
0a0306  jnb 0xfd14.0xf,0x0a031a
0a030a  jb 0xfd1c.0xb,0x0a031a
0a030e  mov r12,r9
0a0310  mov r13,0x1b66
0a0314  calls 0x09909e
0a0318  mov r9,r4
0a031a  LAB_0a031a: movb RL4,0xe2c0
0a031e  cmpb RL4,0x1c75
0a0322  jmpr cc_UGT,0x0a032e
0a0324  cmp r9,0xd046
0a0328  jmpr cc_C,0x0a032e
0a032a  bclr 0xfd1c.0xc
0a032c  jmpr cc_UC,0x0a0334
0a032e  LAB_0a032e: bset 0xfd1c.0xc
0a0330  jmpr cc_UC,0x0a0334
0a0332  LAB_0a0332: bclr 0xfd1c.0xc
0a0334  LAB_0a0334: mov r4,0xc94a
0a0338  shr r4,#0x4
0a033a  and r4,#0x1
0a033c  cmp r4,#0x0
0a033e  bmovn 0xff10.0x6,0xff10.0x3
0a0342  bmov 0xfd1c.0xf,0xff10.0x6
0a0346  jnb 0xfdf4.0x3,0x0a0374
0a034a  movb RL4,0xe0a1
0a034e  cmpb RL4,#0x10
0a0352  jmpr cc_NC,0x0a0376
0a0354  jb 0xfdf4.0xb,0x0a0376
0a0358  cmpb RL4,#0x0
0a035a  jmpr cc_EQ,0x0a036c
0a035c  cmpb RL4,#0x1
0a035e  jmpr cc_EQ,0x0a036c
0a0360  cmpb RL4,#0x3
0a0362  jmpr cc_EQ,0x0a036c
0a0364  cmpb RL4,#0x4
0a0366  jmpr cc_EQ,0x0a036c
0a0368  cmpb RL4,#0x5
0a036a  jmpr cc_NE,0x0a0370
0a036c  LAB_0a036c: bclr 0xfd1c.0xb
0a036e  jmpr cc_UC,0x0a0376
0a0370  LAB_0a0370: bset 0xfd1c.0xb
0a0372  jmpr cc_UC,0x0a0376
0a0374  LAB_0a0374: bclr 0xfd1c.0xb
0a0376  LAB_0a0376: mov r9,[r0+]
0a0378  rets
*/
