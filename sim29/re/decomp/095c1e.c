// mon_pedal_check @ 095c1e  (1142 bytes)

/* slot 1 (40 ms, flow 0xE3C5): rescales APP1 0xD206 (ofs 0xF3F26=6555, gain 0xF3F28=534
   >>16)->0xE2E4 and APP2 0xC94C (ofs 0xF3F58=104, gain 0xF3F5A=134 >>8)->0xE2E5; >0xF3F41 (512 rpm)
   checks dyn PT1 |0xD244|>0xF3F45 (21, 0xF3F07/0xF3F16) & static |APP1-APP2|>max(d1,d2)+0xF3F46
   (17, 0xF3F08/0xF3F17) -> 0xFD64.14/0xFD64.13 sub-code 8; degraded clamped to 0xF3F44 (128=50%) or
   0 on brake 0xFD5A.0 -> 0xE2E1 (S75 0a560c) */

void mon_pedal_check(void)

{
  ushort uVar1;
  undefined1 uVar2;
  byte bVar3;
  char cVar4;
  ushort uVar5;
  byte bVar6;
  byte bVar7;
  byte bVar8;
  byte bVar9;
  undefined1 uVar10;
  byte bVar11;
  undefined2 uVar12;
  ushort uVar13;
  ushort uVar14;
  ushort uVar15;
  
  cVar4 = v_mon_flow_slot1;
  v_mon_flow_slot1 = cVar4 + '\x05';
  uVar13 = v_mon_cpl_bits_b;
  uVar14 = PSW;
  PSW = uVar14 & 0xffbf | ((uVar13 & 4) >> 2 ^ 1) << 6;
  uVar13 = PSW;
  if ((uVar13 & 1) != 0) {
    uVar13 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar13 | 0x80;
    uVar13 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar13 & 0xbfff;
  }
  bVar11 = v_mon_pedal;
  bVar6 = v_mon_pedal_cpl;
  if (bVar11 != (byte)~bVar6) {
    uVar13 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar13 | 0x80;
    uVar13 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar13 & 0xbfff;
  }
  uVar13 = v_mon_cpl_bits_b;
  uVar14 = PSW;
  PSW = uVar14 & 0xffbf | ((uVar13 & 2) >> 1 ^ 1) << 6;
  uVar13 = PSW;
  if ((uVar13 & 1) != 0) {
    uVar13 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar13 | 0x80;
    uVar13 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar13 & 0xbfff;
  }
  bVar11 = v_mon_ped_dyn_cnt;
  bVar6 = v_mon_ped_dyn_cnt_cpl;
  if (bVar11 != (byte)~bVar6) {
    uVar13 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar13 | 0x80;
    uVar13 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar13 & 0xbfff;
  }
  bVar11 = v_mon_ped_stat_cnt;
  bVar6 = v_mon_ped_stat_cnt_cpl;
  if (bVar11 != (byte)~bVar6) {
    uVar13 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar13 | 0x80;
    uVar13 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar13 & 0xbfff;
  }
  uVar13 = v_mon_ped_dyn_filt;
  uVar14 = v_mon_ped_dyn_filt_cpl;
  if (uVar13 != ~uVar14) {
    uVar13 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar13 | 0x80;
    uVar13 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar13 & 0xbfff;
  }
  uVar13 = v_mon_cpl_bits_b;
  uVar14 = PSW;
  PSW = uVar14 & 0xffbf | ((uVar13 & 8) >> 3 ^ 1) << 6;
  uVar13 = PSW;
  if ((uVar13 & 1) != 0) {
    uVar13 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar13 | 0x80;
    uVar13 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar13 & 0xbfff;
  }
  uVar14 = PSW;
  uVar13 = v_mon_ped_flags;
  v_mon_ped_flags = uVar13 & 0x7fff | ((uVar14 & 8) >> 3 ^ 1) << 0xf;
  uVar13 = PSW;
  uVar14 = PSW;
  PSW = uVar14 & 0xffbf | ((uVar13 & 8) >> 3 ^ 1) << 6;
  uVar14 = PSW;
  uVar13 = v_mon_cpl_bits_b;
  v_mon_cpl_bits_b = uVar13 & 0xfff7 | ((uVar14 & 0x40) >> 6 ^ 1) << 3;
  uVar13 = PSW;
  uVar14 = PSW;
  PSW = uVar14 & 0xffbf | ((uVar13 & 8) >> 3 ^ 1) << 6;
  uVar13 = PSW;
  if ((uVar13 & 1) != 0) {
    uVar13 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar13 | 0x80;
    uVar13 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar13 & 0xbfff;
  }
  uVar13 = v_mon_cpl_bits_b;
  uVar14 = PSW;
  PSW = uVar14 & 0xffbf | ((uVar13 & 0x10) >> 4 ^ 1) << 6;
  uVar13 = PSW;
  if ((uVar13 & 1) != 0) {
    uVar13 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar13 | 0x80;
    uVar13 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar13 & 0xbfff;
  }
  uVar14 = PSW;
  uVar13 = v_mon_ped_flags2;
  v_mon_ped_flags2 = uVar13 & 0xfffe | (uVar14 & 8) >> 3 ^ 1;
  uVar13 = PSW;
  uVar14 = PSW;
  PSW = uVar14 & 0xffbf | ((uVar13 & 8) >> 3 ^ 1) << 6;
  uVar14 = PSW;
  uVar13 = v_mon_cpl_bits_b;
  v_mon_cpl_bits_b = uVar13 & 0xffef | ((uVar14 & 0x40) >> 6 ^ 1) << 4;
  uVar13 = PSW;
  uVar14 = PSW;
  PSW = uVar14 & 0xffbf | ((uVar13 & 8) >> 3 ^ 1) << 6;
  uVar13 = PSW;
  if ((uVar13 & 1) != 0) {
    uVar13 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar13 | 0x80;
    uVar13 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar13 & 0xbfff;
  }
  uVar10 = v_mon_app2;
  bVar11 = v_mon_app2;
  bVar6 = v_mon_app2_cpl;
  if (bVar11 != (byte)~bVar6) {
    uVar13 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar13 | 0x80;
    uVar13 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar13 & 0xbfff;
  }
  uVar2 = v_mon_app1;
  bVar11 = v_mon_app1;
  bVar6 = v_mon_app1_cpl;
  if (bVar11 != (byte)~bVar6) {
    uVar13 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar13 | 0x80;
    uVar13 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar13 & 0xbfff;
  }
  uVar13 = v_mon_enable_flags;
  if ((uVar13 & 0x2000) != 0) {
    uVar12 = v_app1_pwm_duty;
    uVar12 = lib_sub_sat_u16(uVar12,c_mon_app1_offset);
    uVar13 = lib_mul_u16_shr16(uVar12,c_mon_app1_gain);
    if (0xfe < uVar13) {
      uVar13 = 0xff;
    }
    bVar6 = (byte)uVar13;
    v_mon_app1 = bVar6;
    v_mon_app1_cpl = ~bVar6;
    bVar11 = v_mon_app1;
    if (bVar6 != bVar11) {
      uVar14 = v_mon_wdm_flags;
      v_mon_wdm_flags = uVar14 | 0x80;
      uVar14 = v_mon_cpl_bits_b;
      v_mon_cpl_bits_b = uVar14 & 0xbfff;
    }
    uVar12 = DAT_00c94c;
    uVar12 = lib_sub_sat_u16(uVar12,c_mon_app2_offset);
    uVar14 = lib_mul_u16_u8_shr8(uVar12,c_mon_app2_gain);
    if (0xfe < uVar14) {
      uVar14 = 0xff;
    }
    bVar7 = (byte)uVar14;
    v_mon_app2 = bVar7;
    v_mon_app2_cpl = ~bVar7;
    bVar11 = v_mon_app2;
    if (bVar7 != bVar11) {
      uVar15 = v_mon_wdm_flags;
      v_mon_wdm_flags = uVar15 | 0x80;
      uVar15 = v_mon_cpl_bits_b;
      v_mon_cpl_bits_b = uVar15 & 0xbfff;
    }
    bVar11 = v_mon_rpm;
    if (bVar11 < c_mon_pedal_rpm_min) {
      uVar15 = v_mon_ped_flags;
      uVar15 = (uVar15 & 0x4000) >> 0xe;
      uVar1 = v_mon_cpl_bits_b;
      if ((uVar1 & 4) == 0) {
        uVar1 = PSW;
        PSW = uVar1 | 0x40;
      }
      else {
        uVar1 = PSW;
        PSW = uVar1 & 0xffbf;
      }
      uVar5 = PSW;
      uVar1 = v_mon_ped_flags;
      if ((uVar1 & 0x4000) >> 0xe != (uVar5 & 0x40) >> 6) {
        uVar1 = v_mon_wdm_flags;
        v_mon_wdm_flags = uVar1 | 0x80;
        uVar1 = v_mon_cpl_bits_b;
        v_mon_cpl_bits_b = uVar1 & 0xbfff;
      }
    }
    else {
      bVar11 = v_mon_app1_delta;
      bVar8 = v_mon_app1_delta_cpl;
      if (bVar11 != (byte)~bVar8) {
        uVar15 = v_mon_wdm_flags;
        v_mon_wdm_flags = uVar15 | 0x80;
        uVar15 = v_mon_cpl_bits_b;
        v_mon_cpl_bits_b = uVar15 & 0xbfff;
      }
      bVar11 = v_mon_app2_delta;
      bVar8 = v_mon_app2_delta_cpl;
      if (bVar11 != (byte)~bVar8) {
        uVar15 = v_mon_wdm_flags;
        v_mon_wdm_flags = uVar15 | 0x80;
        uVar15 = v_mon_cpl_bits_b;
        v_mon_cpl_bits_b = uVar15 & 0xbfff;
      }
      bVar8 = lib_absdiff_u8(uVar13 & 0xff,uVar2);
      v_mon_app1_delta = bVar8;
      v_mon_app1_delta_cpl = ~bVar8;
      bVar11 = v_mon_app1_delta;
      if (bVar8 != bVar11) {
        uVar15 = v_mon_wdm_flags;
        v_mon_wdm_flags = uVar15 | 0x80;
        uVar15 = v_mon_cpl_bits_b;
        v_mon_cpl_bits_b = uVar15 & 0xbfff;
      }
      bVar8 = lib_absdiff_u8(uVar14 & 0xff,uVar10);
      v_mon_app2_delta = bVar8;
      v_mon_app2_delta_cpl = ~bVar8;
      bVar11 = v_mon_app2_delta;
      if (bVar8 != bVar11) {
        uVar15 = v_mon_wdm_flags;
        v_mon_wdm_flags = uVar15 | 0x80;
        uVar15 = v_mon_cpl_bits_b;
        v_mon_cpl_bits_b = uVar15 & 0xbfff;
      }
      bVar11 = v_mon_app1_delta;
      bVar8 = v_mon_app2_delta;
      v_mon_ped_dyn_raw = (ushort)bVar11 - (ushort)bVar8;
      uVar12 = v_mon_ped_dyn_filt;
      uVar15 = v_mon_ped_dyn_filt;
      uVar1 = v_mon_ped_dyn_filt_cpl;
      if (uVar15 != ~uVar1) {
        uVar15 = v_mon_wdm_flags;
        v_mon_wdm_flags = uVar15 | 0x80;
        uVar15 = v_mon_cpl_bits_b;
        v_mon_cpl_bits_b = uVar15 & 0xbfff;
      }
      uVar12 = lib_lerp_s16(uVar12,(ushort)bVar11 - (ushort)bVar8,(ushort)c_mon_ped_dyn_filt_k << 8)
      ;
      uVar15 = lib_clamp_s16(uVar12,0xff01,0xff);
      v_mon_ped_dyn_filt = uVar15;
      v_mon_ped_dyn_filt_cpl = ~uVar15;
      uVar1 = v_mon_ped_dyn_filt;
      if (uVar15 != uVar1) {
        uVar1 = v_mon_wdm_flags;
        v_mon_wdm_flags = uVar1 | 0x80;
        uVar1 = v_mon_cpl_bits_b;
        v_mon_cpl_bits_b = uVar1 & 0xbfff;
      }
      if ((short)uVar15 < 0) {
        uVar15 = -uVar15;
      }
      if ((short)(ushort)c_mon_ped_dyn_tol < (short)uVar15) {
        mon_cnt_inc(0xe2e3,0xe2ea,c_mon_ped_dyn_step,c_mon_ped_dyn_lim);
        uVar15 = PSW;
        if ((uVar15 & 0x40) == 0) {
          uVar15 = 0;
        }
        else {
          uVar15 = v_mon_ped_flags;
          v_mon_ped_flags = uVar15 | 0x4000;
          uVar15 = v_mon_cpl_bits_b;
          v_mon_cpl_bits_b = uVar15 & 0xfffb;
          uVar15 = v_mon_ped_flags;
          if ((uVar15 & 0x4000) == 0) {
            uVar15 = v_mon_wdm_flags;
            v_mon_wdm_flags = uVar15 | 0x80;
            uVar15 = v_mon_cpl_bits_b;
            v_mon_cpl_bits_b = uVar15 & 0xbfff;
          }
          uVar15 = 1;
        }
      }
      else {
        mon_cnt_dec(0xe2e3,0xe2ea);
        uVar15 = 0;
      }
      bVar9 = lib_absdiff_u8(uVar13 & 0xff,uVar14 & 0xff);
      bVar3 = v_mon_app2_delta;
      bVar11 = v_mon_app1_delta;
      bVar8 = v_mon_app1_delta;
      if (bVar3 == bVar8 || bVar3 < bVar11) {
        uVar10 = v_mon_app1_delta;
      }
      else {
        uVar10 = v_mon_app2_delta;
      }
      bVar11 = lib_add_sat_u8(uVar10,c_mon_ped_stat_tol);
      if (bVar11 < bVar9) {
        mon_cnt_inc(0xe2e2,0xe2e9,c_mon_ped_stat_step,c_mon_ped_stat_lim);
        uVar1 = PSW;
        if ((uVar1 & 0x40) != 0) {
          uVar15 = v_mon_ped_flags;
          v_mon_ped_flags = uVar15 | 0x4000;
          uVar15 = v_mon_cpl_bits_b;
          v_mon_cpl_bits_b = uVar15 & 0xfffb;
          uVar15 = v_mon_ped_flags;
          if ((uVar15 & 0x4000) == 0) {
            uVar15 = v_mon_wdm_flags;
            v_mon_wdm_flags = uVar15 | 0x80;
            uVar15 = v_mon_cpl_bits_b;
            v_mon_cpl_bits_b = uVar15 & 0xbfff;
          }
          uVar15 = 1;
        }
      }
      else {
        mon_cnt_dec(0xe2e2,0xe2e9);
      }
      uVar1 = v_imm_sec_flags;
      if ((((uVar1 & 0x200) == 0) && (uVar1 = v_mon_ped_flags, (uVar1 & 0x8000) == 0)) &&
         (uVar1 = v_mon_ped_flags2, (uVar1 & 1) == 0)) {
        if (uVar15 == 0) {
          uVar15 = v_mon_ped_flags;
          uVar15 = (uVar15 & 0x4000) >> 0xe;
          uVar1 = v_mon_cpl_bits_b;
          if ((uVar1 & 4) == 0) {
            uVar1 = PSW;
            PSW = uVar1 | 0x40;
          }
          else {
            uVar1 = PSW;
            PSW = uVar1 & 0xffbf;
          }
          uVar5 = PSW;
          uVar1 = v_mon_ped_flags;
          if ((uVar1 & 0x4000) >> 0xe != (uVar5 & 0x40) >> 6) {
            uVar1 = v_mon_wdm_flags;
            v_mon_wdm_flags = uVar1 | 0x80;
            uVar1 = v_mon_cpl_bits_b;
            v_mon_cpl_bits_b = uVar1 & 0xbfff;
          }
          if (uVar15 != 0) {
            uVar1 = v_mon_ped_flags;
            v_mon_ped_flags = uVar1 | 0x2000;
            uVar1 = v_mon_cpl_bits_b;
            v_mon_cpl_bits_b = uVar1 & 0xfffd;
            uVar1 = v_mon_ped_flags;
            if ((uVar1 & 0x2000) == 0) {
              uVar1 = v_mon_wdm_flags;
              v_mon_wdm_flags = uVar1 | 0x80;
              uVar1 = v_mon_cpl_bits_b;
              v_mon_cpl_bits_b = uVar1 & 0xbfff;
            }
          }
        }
        else {
          uVar1 = v_mon_ped_flags;
          v_mon_ped_flags = uVar1 | 0x2000;
          uVar1 = v_mon_cpl_bits_b;
          v_mon_cpl_bits_b = uVar1 & 0xfffd;
          uVar1 = v_mon_ped_flags;
          if ((uVar1 & 0x2000) == 0) {
            uVar1 = v_mon_wdm_flags;
            v_mon_wdm_flags = uVar1 | 0x80;
            uVar1 = v_mon_cpl_bits_b;
            v_mon_cpl_bits_b = uVar1 & 0xbfff;
          }
        }
      }
      else {
        uVar15 = v_mon_ped_flags;
        v_mon_ped_flags = uVar15 | 0x4000;
        uVar15 = v_mon_cpl_bits_b;
        v_mon_cpl_bits_b = uVar15 & 0xfffb;
        uVar15 = v_mon_ped_flags;
        if ((uVar15 & 0x4000) == 0) {
          uVar15 = v_mon_wdm_flags;
          v_mon_wdm_flags = uVar15 | 0x80;
          uVar15 = v_mon_cpl_bits_b;
          v_mon_cpl_bits_b = uVar15 & 0xbfff;
        }
        uVar15 = 1;
      }
    }
    if ((uVar15 != 0) || (uVar15 = PSW, (uVar15 & 4) != 0)) {
      uVar15 = v_mon_state_flags;
      if ((uVar15 & 1) == 0) {
        uVar15 = v_mon_ped_flags2;
        if ((uVar15 & 1) == 0) {
          uVar15 = v_mon_ped_flags;
          if ((uVar15 & 0x8000) == 0) {
            if (uVar13 < uVar14) {
              if (bVar6 < c_mon_pedal_degrad_max) {
                uVar13 = uVar13 & 0xff;
              }
              else {
                uVar13 = (ushort)c_mon_pedal_degrad_max;
              }
            }
            else if (bVar7 < c_mon_pedal_degrad_max) {
              uVar13 = uVar14 & 0xff;
            }
            else {
              uVar13 = (ushort)c_mon_pedal_degrad_max;
            }
          }
          else if (bVar7 < c_mon_pedal_degrad_max) {
            uVar13 = uVar14 & 0xff;
          }
          else {
            uVar13 = (ushort)c_mon_pedal_degrad_max;
          }
        }
        else {
          uVar14 = v_mon_ped_flags;
          if ((uVar14 & 0x8000) == 0) {
            if (bVar6 < c_mon_pedal_degrad_max) {
              uVar13 = uVar13 & 0xff;
            }
            else {
              uVar13 = (ushort)c_mon_pedal_degrad_max;
            }
          }
          else {
            uVar13 = 0;
          }
        }
      }
      else {
        uVar13 = 0;
      }
    }
    bVar6 = (byte)uVar13;
    v_mon_pedal = bVar6;
    v_mon_pedal_cpl = ~bVar6;
    bVar11 = v_mon_pedal;
    if (bVar6 != bVar11) {
      uVar13 = v_mon_wdm_flags;
      v_mon_wdm_flags = uVar13 | 0x80;
      uVar13 = v_mon_cpl_bits_b;
      v_mon_cpl_bits_b = uVar13 & 0xbfff;
    }
  }
  cVar4 = v_mon_flow_slot1;
  v_mon_flow_slot1 = cVar4 << 1;
  return;
}


/* ---- disassembly ----
095c1e  mov [-r0],r9
095c20  mov [-r0],r8
095c22  mov [-r0],r7
095c24  mov [-r0],r6
095c26  movb RL4,#0x5
095c28  addb 0xe3c5,RL4
095c2c  bmovn 0xff10.0x6,0xfdf0.0x2
095c30  bcmp 0xfd64.0xe,0xff10.0x6
095c34  jnb 0xff10.0x0,0x095c3c
095c38  bset 0xfd9a.0x7
095c3a  bclr 0xfdf0.0xe
095c3c  LAB_095c3c: movb RL4,0xe2e1
095c40  movb RL5,0xe2e8
095c44  cplb RL5
095c46  cmpb RL4,RL5
095c48  jmpr cc_EQ,0x095c4e
095c4a  bset 0xfd9a.0x7
095c4c  bclr 0xfdf0.0xe
095c4e  LAB_095c4e: bmovn 0xff10.0x6,0xfdf0.0x1
095c52  bcmp 0xfd64.0xd,0xff10.0x6
095c56  jnb 0xff10.0x0,0x095c5e
095c5a  bset 0xfd9a.0x7
095c5c  bclr 0xfdf0.0xe
095c5e  LAB_095c5e: movb RL4,0xe2e3
095c62  movb RL5,0xe2ea
095c66  cplb RL5
095c68  cmpb RL4,RL5
095c6a  jmpr cc_EQ,0x095c70
095c6c  bset 0xfd9a.0x7
095c6e  bclr 0xfdf0.0xe
095c70  LAB_095c70: movb RL4,0xe2e2
095c74  movb RL5,0xe2e9
095c78  cplb RL5
095c7a  cmpb RL4,RL5
095c7c  jmpr cc_EQ,0x095c82
095c7e  bset 0xfd9a.0x7
095c80  bclr 0xfdf0.0xe
095c82  LAB_095c82: mov r4,0xd244
095c86  mov r5,0xd248
095c8a  cpl r5
095c8c  cmp r4,r5
095c8e  jmpr cc_EQ,0x095c94
095c90  bset 0xfd9a.0x7
095c92  bclr 0xfdf0.0xe
095c94  LAB_095c94: bmovn 0xff10.0x6,0xfdf0.0x3
095c98  bcmp 0xfd64.0xf,0xff10.0x6
095c9c  jnb 0xff10.0x0,0x095ca4
095ca0  bset 0xfd9a.0x7
095ca2  bclr 0xfdf0.0xe
095ca4  LAB_095ca4: mov r7,#0x0
095ca6  bmov r7.0x0,0xfdfe.0x7
095caa  cmp r7,#0x0
095cac  bmovn 0xfd64.0xf,0xff10.0x3
095cb0  cmp r7,#0x0
095cb2  bmovn 0xff10.0x6,0xff10.0x3
095cb6  bmovn 0xfdf0.0x3,0xff10.0x6
095cba  cmp r7,#0x0
095cbc  bmovn 0xff10.0x6,0xff10.0x3
095cc0  bcmp 0xfd64.0xf,0xff10.0x6
095cc4  jnb 0xff10.0x0,0x095ccc
095cc8  bset 0xfd9a.0x7
095cca  bclr 0xfdf0.0xe
095ccc  LAB_095ccc: bmovn 0xff10.0x6,0xfdf0.0x4
095cd0  bcmp 0xfd66.0x0,0xff10.0x6
095cd4  jnb 0xff10.0x0,0x095cdc
095cd8  bset 0xfd9a.0x7
095cda  bclr 0xfdf0.0xe
095cdc  LAB_095cdc: mov r7,#0x0
095cde  bmov r7.0x0,0xfdfe.0x8
095ce2  cmp r7,#0x0
095ce4  bmovn 0xfd66.0x0,0xff10.0x3
095ce8  cmp r7,#0x0
095cea  bmovn 0xff10.0x6,0xff10.0x3
095cee  bmovn 0xfdf0.0x4,0xff10.0x6
095cf2  cmp r7,#0x0
095cf4  bmovn 0xff10.0x6,0xff10.0x3
095cf8  bcmp 0xfd66.0x0,0xff10.0x6
095cfc  jnb 0xff10.0x0,0x095d04
095d00  bset 0xfd9a.0x7
095d02  bclr 0xfdf0.0xe
095d04  LAB_095d04: movbz r7,0xe2e5
095d08  movbz r4,0xe2e5
095d0c  movbz r5,0xe2ec
095d10  cplb RL5
095d12  cmpb RL4,RL5
095d14  jmpr cc_EQ,0x095d1a
095d16  bset 0xfd9a.0x7
095d18  bclr 0xfdf0.0xe
095d1a  LAB_095d1a: movbz r6,0xe2e4
095d1e  movbz r4,0xe2e4
095d22  movbz r5,0xe2eb
095d26  cplb RL5
095d28  cmpb RL4,RL5
095d2a  jmpr cc_EQ,0x095d30
095d2c  bset 0xfd9a.0x7
095d2e  bclr 0xfdf0.0xe
095d30  LAB_095d30: jb 0xfd58.0xd,0x095d38
095d34  jmpa cc_UC,0x096080
095d38  LAB_095d38: mov r12,0xd206
095d3c  mov r13,0x3f26
095d40  calls 0x09909e
095d44  mov r12,r4
095d46  mov r13,0x3f28
095d4a  calls 0x098c20
095d4e  mov r8,r4
095d50  cmp r8,#0xff
095d54  jmpr cc_NC,0x095d5a
095d56  jmpr cc_UC,0x095d58
095d58  LAB_095d58: jmpr cc_UC,0x095d5e
095d5a  LAB_095d5a: mov r8,#0xff
095d5e  LAB_095d5e: mov r4,r8
095d60  movb 0xe2e4,RL4
095d64  mov r4,r8
095d66  cplb RL4
095d68  movb 0xe2eb,RL4
095d6c  mov r5,r8
095d6e  cmpb RL5,0xe2e4
095d72  jmpr cc_EQ,0x095d78
095d74  bset 0xfd9a.0x7
095d76  bclr 0xfdf0.0xe
095d78  LAB_095d78: mov r12,0xc94c
095d7c  mov r13,0x3f58
095d80  calls 0x09909e
095d84  mov r12,r4
095d86  movbz r13,0x3f5a
095d8a  calls 0x098bee
095d8e  mov r9,r4
095d90  cmp r9,#0xff
095d94  jmpr cc_NC,0x095d9a
095d96  jmpr cc_UC,0x095d98
095d98  LAB_095d98: jmpr cc_UC,0x095d9e
095d9a  LAB_095d9a: mov r9,#0xff
095d9e  LAB_095d9e: mov r4,r9
095da0  movb 0xe2e5,RL4
095da4  mov r4,r9
095da6  cplb RL4
095da8  movb 0xe2ec,RL4
095dac  mov r5,r9
095dae  cmpb RL5,0xe2e5
095db2  jmpr cc_EQ,0x095db8
095db4  bset 0xfd9a.0x7
095db6  bclr 0xfdf0.0xe
095db8  LAB_095db8: movb RL4,0xe2ce
095dbc  cmpb RL4,0x3f41
095dc0  jmpa cc_C,0x095fb8
095dc4  movb RL4,0xe2e6
095dc8  movb RL5,0xe2ed
095dcc  cplb RL5
095dce  cmpb RL4,RL5
095dd0  jmpr cc_EQ,0x095dd6
095dd2  bset 0xfd9a.0x7
095dd4  bclr 0xfdf0.0xe
095dd6  LAB_095dd6: movb RL4,0xe2e7
095dda  movb RL5,0xe2ee
095dde  cplb RL5
095de0  cmpb RL4,RL5
095de2  jmpr cc_EQ,0x095de8
095de4  bset 0xfd9a.0x7
095de6  bclr 0xfdf0.0xe
095de8  LAB_095de8: mov r4,r8
095dea  movbz r12,RL4
095dec  mov r4,r6
095dee  movbz r13,RL4
095df0  calls 0x0990e2
095df4  movbz r4,RL4
095df6  mov r6,r4
095df8  mov r1,r6
095dfa  movb 0xe2e6,RL1
095dfe  mov r4,r6
095e00  cplb RL4
095e02  movb 0xe2ed,RL4
095e06  cmpb RL1,0xe2e6
095e0a  jmpr cc_EQ,0x095e10
095e0c  bset 0xfd9a.0x7
095e0e  bclr 0xfdf0.0xe
095e10  LAB_095e10: mov r4,r9
095e12  movbz r12,RL4
095e14  mov r4,r7
095e16  movbz r13,RL4
095e18  calls 0x0990e2
095e1c  movbz r4,RL4
095e1e  mov r7,r4
095e20  mov r1,r7
095e22  movb 0xe2e7,RL1
095e26  mov r4,r7
095e28  cplb RL4
095e2a  movb 0xe2ee,RL4
095e2e  cmpb RL1,0xe2e7
095e32  jmpr cc_EQ,0x095e38
095e34  bset 0xfd9a.0x7
095e36  bclr 0xfdf0.0xe
095e38  LAB_095e38: movbz r7,0xe2e6
095e3c  movbz r4,0xe2e7
095e40  sub r7,r4
095e42  mov 0xd246,r7
095e46  mov r6,0xd244
095e4a  mov r4,0xd244
095e4e  mov r5,0xd248
095e52  cpl r5
095e54  cmp r4,r5
095e56  jmpr cc_EQ,0x095e5c
095e58  bset 0xfd9a.0x7
095e5a  bclr 0xfdf0.0xe
095e5c  LAB_095e5c: mov r12,r6
095e5e  mov r13,r7
095e60  movbz r14,0x3f2a
095e64  shl r14,#0x8
095e66  calls 0x0985e2
095e6a  mov r6,r4
095e6c  mov r12,r6
095e6e  mov r13,#0xff01
095e72  mov r14,#0xff
095e76  calls 0x0989e8
095e7a  mov r6,r4
095e7c  mov 0xd244,r6
095e80  mov r4,r6
095e82  cpl r4
095e84  mov 0xd248,r4
095e88  cmp r6,0xd244
095e8c  jmpr cc_EQ,0x095e92
095e8e  bset 0xfd9a.0x7
095e90  bclr 0xfdf0.0xe
095e92  LAB_095e92: cmp r6,#0x0
095e94  jmpr cc_SGE,0x095e9e
095e96  jmpr cc_UC,0x095e98
095e98  LAB_095e98: mov r4,r6
095e9a  neg r4
095e9c  jmpr cc_UC,0x095ea0
095e9e  LAB_095e9e: mov r4,r6
095ea0  LAB_095ea0: movbz r5,0x3f45
095ea4  cmp r4,r5
095ea6  jmpr cc_SLE,0x095ed4
095ea8  mov r12,#0xe2e3
095eac  mov r13,#0xe2ea
095eb0  movbz r14,0x3f07
095eb4  movbz r15,0x3f16
095eb8  calls 0x094002
095ebc  jnb 0xff10.0x6,0x095ed0
095ec0  bset 0xfd64.0xe
095ec2  bclr 0xfdf0.0x2
095ec4  jb 0xfd64.0xe,0x095ecc
095ec8  bset 0xfd9a.0x7
095eca  bclr 0xfdf0.0xe
095ecc  LAB_095ecc: mov r6,#0x1
095ece  jmpr cc_UC,0x095ee2
095ed0  LAB_095ed0: mov r6,#0x0
095ed2  jmpr cc_UC,0x095ee2
095ed4  LAB_095ed4: mov r12,#0xe2e3
095ed8  mov r13,#0xe2ea
095edc  calls 0x094046
095ee0  mov r6,#0x0
095ee2  LAB_095ee2: mov r4,r8
095ee4  movbz r12,RL4
095ee6  mov r4,r9
095ee8  movbz r13,RL4
095eea  calls 0x0990e2
095eee  movbz r7,RL4
095ef0  movb RL4,0xe2e7
095ef4  cmpb RL4,0xe2e6
095ef8  jmpr cc_ULE,0x095f02
095efa  jmpr cc_UC,0x095efc
095efc  LAB_095efc: movb RL4,0xe2e7
095f00  jmpr cc_UC,0x095f06
095f02  LAB_095f02: movb RL4,0xe2e6
095f06  LAB_095f06: movbz r12,RL4
095f08  movbz r13,0x3f46
095f0c  calls 0x09853e
095f10  mov r5,r7
095f12  cmpb RL5,RL4
095f14  jmpr cc_ULE,0x095f3e
095f16  mov r12,#0xe2e2
095f1a  mov r13,#0xe2e9
095f1e  movbz r14,0x3f08
095f22  movbz r15,0x3f17
095f26  calls 0x094002
095f2a  jnb 0xff10.0x6,0x095f4a
095f2e  bset 0xfd64.0xe
095f30  bclr 0xfdf0.0x2
095f32  jb 0xfd64.0xe,0x095f3a
095f36  bset 0xfd9a.0x7
095f38  bclr 0xfdf0.0xe
095f3a  LAB_095f3a: mov r6,#0x1
095f3c  jmpr cc_UC,0x095f4a
095f3e  LAB_095f3e: mov r12,#0xe2e2
095f42  mov r13,#0xe2e9
095f46  calls 0x094046
095f4a  LAB_095f4a: jb 0xfdfe.0x9,0x095f56
095f4e  jb 0xfd64.0xf,0x095f56
095f52  jnb 0xfd66.0x0,0x095f66
095f56  LAB_095f56: bset 0xfd64.0xe
095f58  bclr 0xfdf0.0x2
095f5a  jb 0xfd64.0xe,0x095f62
095f5e  bset 0xfd9a.0x7
095f60  bclr 0xfdf0.0xe
095f62  LAB_095f62: mov r6,#0x1
095f64  jmpr cc_UC,0x095fe6
095f66  LAB_095f66: cmp r6,#0x0
095f68  jmpr cc_EQ,0x095f78
095f6a  bset 0xfd64.0xd
095f6c  bclr 0xfdf0.0x1
095f6e  jb 0xfd64.0xd,0x095fe6
095f72  bset 0xfd9a.0x7
095f74  bclr 0xfdf0.0xe
095f76  jmpr cc_UC,0x095fe6
095f78  LAB_095f78: mov r6,#0x0
095f7a  bmov r6.0x0,0xfd64.0xe
095f7e  mov r4,#0x0
095f80  bmov r4.0x0,0xfdf0.0x2
095f84  cmp r4,#0x0
095f86  jmpr cc_NE,0x095f8e
095f88  jmpr cc_UC,0x095f8a
095f8a  LAB_095f8a: bset 0xff10.0x6
095f8c  jmpr cc_UC,0x095f90
095f8e  LAB_095f8e: bclr 0xff10.0x6
095f90  LAB_095f90: mov r4,#0x0
095f92  LAB_095f92: bmov r4.0x0,0xff10.0x6
095f96  mov r5,#0x0
095f98  bmov r5.0x0,0xfd64.0xe
095f9c  xor r5,r4
095f9e  cmp r5,#0x0
095fa0  jmpr cc_EQ,0x095fa6
095fa2  bset 0xfd9a.0x7
095fa4  bclr 0xfdf0.0xe
095fa6  LAB_095fa6: cmp r6,#0x0
095fa8  jmpr cc_EQ,0x095fe6
095faa  bset 0xfd64.0xd
095fac  bclr 0xfdf0.0x1
095fae  jb 0xfd64.0xd,0x095fe6
095fb2  bset 0xfd9a.0x7
095fb4  bclr 0xfdf0.0xe
095fb6  jmpr cc_UC,0x095fe6
095fb8  LAB_095fb8: mov r6,#0x0
095fba  bmov r6.0x0,0xfd64.0xe
095fbe  mov r4,#0x0
095fc0  bmov r4.0x0,0xfdf0.0x2
095fc4  cmp r4,#0x0
095fc6  jmpr cc_NE,0x095fce
095fc8  jmpr cc_UC,0x095fca
095fca  LAB_095fca: bset 0xff10.0x6
095fcc  jmpr cc_UC,0x095fd0
095fce  LAB_095fce: bclr 0xff10.0x6
095fd0  LAB_095fd0: mov r4,#0x0
095fd2  bmov r4.0x0,0xff10.0x6
095fd6  mov r5,#0x0
095fd8  bmov r5.0x0,0xfd64.0xe
095fdc  xor r5,r4
095fde  cmp r5,#0x0
095fe0  jmpr cc_EQ,0x095fe6
095fe2  bset 0xfd9a.0x7
095fe4  bclr 0xfdf0.0xe
095fe6  LAB_095fe6: cmp r6,#0x0
095fe8  jmpr cc_NE,0x095ff6
095fea  bcmp 0xfd64.0xf,0xfd66.0x0
095fee  jb 0xff10.0x2,0x095ff6
095ff2  mov r6,r8
095ff4  jmpr cc_UC,0x096068
095ff6  LAB_095ff6: jnb 0xfd5a.0x0,0x095ffe
095ffa  mov r6,#0x0
095ffc  jmpr cc_UC,0x096068
095ffe  LAB_095ffe: jnb 0xfd66.0x0,0x096020
096002  jnb 0xfd64.0xf,0x09600a
096006  mov r6,#0x0
096008  jmpr cc_UC,0x096068
09600a  LAB_09600a: mov r4,r8
09600c  cmpb RL4,0x3f44
096010  jmpr cc_NC,0x09601a
096012  jmpr cc_UC,0x096014
096014  LAB_096014: mov r4,r8
096016  movbz r6,RL4
096018  jmpr cc_UC,0x09601e
09601a  LAB_09601a: movbz r6,0x3f44
09601e  LAB_09601e: jmpr cc_UC,0x096068
096020  LAB_096020: jnb 0xfd64.0xf,0x09603a
096024  mov r4,r9
096026  cmpb RL4,0x3f44
09602a  jmpr cc_NC,0x096034
09602c  jmpr cc_UC,0x09602e
09602e  LAB_09602e: mov r4,r9
096030  movbz r6,RL4
096032  LAB_096032: jmpr cc_UC,0x096038
096034  LAB_096034: movbz r6,0x3f44
096038  LAB_096038: jmpr cc_UC,0x096068
09603a  LAB_09603a: cmp r8,r9
09603c  jmpr cc_NC,0x096054
09603e  mov r4,r8
096040  cmpb RL4,0x3f44
096044  jmpr cc_NC,0x09604e
096046  jmpr cc_UC,0x096048
096048  LAB_096048: mov r4,r8
09604a  movbz r6,RL4
09604c  jmpr cc_UC,0x096052
09604e  LAB_09604e: movbz r6,0x3f44
096052  LAB_096052: jmpr cc_UC,0x096068
096054  LAB_096054: mov r4,r9
096056  cmpb RL4,0x3f44
09605a  jmpr cc_NC,0x096064
09605c  jmpr cc_UC,0x09605e
09605e  LAB_09605e: mov r4,r9
096060  movbz r6,RL4
096062  jmpr cc_UC,0x096068
096064  LAB_096064: movbz r6,0x3f44
096068  LAB_096068: mov r1,r6
09606a  movb 0xe2e1,RL1
09606e  mov r4,r6
096070  cplb RL4
096072  movb 0xe2e8,RL4
096076  cmpb RL1,0xe2e1
09607a  jmpr cc_EQ,0x096080
09607c  bset 0xfd9a.0x7
09607e  bclr 0xfdf0.0xe
096080  LAB_096080: movbz r4,0xe3c5
096084  shl r4,#0x1
096086  movb 0xe3c5,RL4
09608a  mov r6,[r0+]
09608c  mov r7,[r0+]
09608e  mov r8,[r0+]
096090  mov r9,[r0+]
096092  rets
*/
