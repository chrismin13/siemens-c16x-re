// thr_pid_ctrl_5ms @ 09b0a0  (2024 bytes)

/* 5 ms (or 10 ms above c_thr_pid_10ms_rpm) ETC throttle H-bridge PID controller (task 0x1D 0d27b4):
   dual-zone setpoint slew limiter, 5/10 ms P/I/D maps (90fce..90ff6), return-spring FF (90ffe),
   Ubatt gain comp (91006), anti-windup (91016/9101e), scales |duty|*48000>>16 -> v_thr_pwm0_duty
   (24000 @ 1 kHz in 7M51BGA!) */

void thr_pid_ctrl_5ms(void)

{
  bool bVar1;
  ushort uVar2;
  char cVar3;
  byte bVar4;
  undefined1 uVar5;
  ushort uVar6;
  short sVar7;
  short sVar8;
  ushort uVar9;
  undefined2 uVar10;
  undefined2 uVar11;
  undefined4 uVar12;
  undefined2 uVar13;
  int iVar14;
  undefined2 uVar15;
  
  uVar9 = v_thr_misf_flags;
  if (((uVar9 & 0x20) == 0) || (uVar9 = v_thr_misf_flags, (uVar9 & 0x40) == 0)) {
    uVar9 = v_thr_pid_err + 0x8000;
    uVar6 = lib_map1d_u16_x8((short)&ax_tq_ind_charge,DAT_00f3fb);
    if ((short)uVar9 < 0) {
      uVar9 = -uVar9;
    }
    if (uVar6 < uVar9) {
      v_thr_pid_aw_tmr = c_thr_pid_aw_tmr;
      uVar9 = v_thr_misf_flags;
      v_thr_misf_flags = uVar9 & 0xffef;
    }
    else {
      uVar9 = v_thr_pid_i;
      if ((short)v_thr_pid_i < 0) {
        uVar9 = -v_thr_pid_i;
      }
      if (c_thr_pid_aw_i_th < uVar9) {
        if (v_thr_pid_aw_tmr == 0) {
          uVar9 = v_thr_misf_flags;
          v_thr_misf_flags = uVar9 | 0x10;
        }
        else {
          v_thr_pid_aw_tmr = v_thr_pid_aw_tmr + -1;
        }
      }
      else {
        v_thr_pid_aw_tmr = c_thr_pid_aw_tmr;
        uVar9 = v_thr_misf_flags;
        v_thr_misf_flags = uVar9 & 0xffef;
      }
    }
    uVar9 = v_eng_state_flags;
    DAT_00f5b8 = c_thr_sp_min_idle;
    if ((uVar9 & 0x400) == 0) {
      DAT_00f5b8 = c_thr_sp_min_run;
    }
    uVar9 = v_thr_sp_final;
    if (c_thr_sp_max < uVar9) {
      DAT_00f5b8 = c_thr_sp_max;
    }
    else {
      uVar9 = v_thr_sp_final;
      uVar6 = v_thr_sp_final;
      if (DAT_00f5b8 == uVar6 || DAT_00f5b8 < uVar9) {
        DAT_00f5b8 = v_thr_sp_final;
      }
    }
    if (v_thr_sp_filt < DAT_00f5b8) {
      uVar9 = v_thr_sp_filt + c_thr_sp_slew;
      uVar6 = PSW;
      if ((uVar6 & 2) != 0) {
        uVar9 = 0xffff;
      }
      if (uVar9 <= DAT_00f5b8) {
        DAT_00f5b8 = uVar9;
      }
    }
    else {
      if (v_thr_sp_filt < c_thr_sp_slew) {
        uVar9 = 0;
      }
      else {
        uVar9 = v_thr_sp_filt - c_thr_sp_slew;
      }
      if (DAT_00f5b8 <= uVar9) {
        DAT_00f5b8 = uVar9;
      }
    }
    if (c_thr_sp_hi_zone < DAT_00f5b8) {
      if (v_thr_sp_filt < c_thr_sp_hi_zone) {
        DAT_00f5ba = c_thr_sp_hi_zone;
      }
      else {
        uVar9 = v_thr_sp_filt + c_thr_sp_slew_stop;
        uVar6 = PSW;
        if ((uVar6 & 2) != 0) {
          uVar9 = 0xffff;
        }
        DAT_00f5ba = DAT_00f5b8;
        if (uVar9 <= DAT_00f5b8) {
          DAT_00f5ba = uVar9;
        }
      }
    }
    else if (DAT_00f5b8 < c_thr_sp_lo_zone) {
      if (c_thr_sp_lo_zone < v_thr_sp_filt) {
        DAT_00f5ba = c_thr_sp_lo_zone;
      }
      else {
        if (v_thr_sp_filt < c_thr_sp_slew_stop) {
          uVar9 = 0;
        }
        else {
          uVar9 = v_thr_sp_filt - c_thr_sp_slew_stop;
        }
        DAT_00f5ba = DAT_00f5b8;
        if (DAT_00f5b8 <= uVar9) {
          DAT_00f5ba = uVar9;
        }
      }
    }
    else {
      DAT_00f5ba = DAT_00f5b8;
    }
    uVar9 = DAT_00fd7a;
    if ((uVar9 & 0x200) == 0) {
      v_thr_sp_filt = DAT_00f5ba;
    }
    else {
      v_thr_sp_filt = DAT_00d2fa;
    }
    uVar9 = DAT_00fd7a;
    if (((((((uVar9 & 0x200) == 0) && (uVar9 = v_eng_state_flags, (uVar9 & 0x100) != 0)) &&
          (DAT_0f22bc == '\0' && DAT_0f22bd == '\0')) && (uVar9 = DAT_00ca80, (uVar9 & 0x80) == 0))
        || (((uVar9 = DAT_00fd78, (uVar9 & 0x200) != 0 ||
             (uVar9 = v_mon_state_flags, (uVar9 & 0x100) != 0)) ||
            ((uVar9 = DAT_00fd92, (uVar9 & 0x4000) != 0 ||
             (uVar9 = v_thr_misf_flags, (uVar9 & 0x200) != 0)))))) ||
       ((uVar9 = DAT_00fd78, (uVar9 & 0x8000) != 0 && (uVar9 = DAT_00fd7a, (uVar9 & 0x200) == 0))))
    {
      v_thr_pid_duty = 0;
      uVar9 = v_thr_misf_flags;
      v_thr_misf_flags = uVar9 & 0xfff7;
    }
    else {
      uVar9 = DAT_00f6e0;
      sVar8 = (v_thr_sp_filt >> 1) - (uVar9 >> 1);
      v_thr_pid_err = sVar8 + 0x8000;
      if (sVar8 < 0) {
        sVar8 = -sVar8;
      }
      sVar7 = v_thr_pid_err_peak + 0x8000;
      if (sVar7 < 0) {
        sVar7 = -sVar7;
      }
      uVar9 = v_thr_pid_err;
      if (sVar8 <= sVar7) {
        uVar9 = v_thr_pid_err_peak;
      }
      v_thr_pid_err_peak = uVar9;
      v_thr_pid_derr = (v_thr_pid_err - v_thr_pid_err_prev) + 0x8000;
      uVar9 = (ushort)(0x7fff < v_thr_pid_err - v_thr_pid_err_prev) -
              (ushort)(v_thr_pid_err < v_thr_pid_err_prev);
      if (uVar9 == (v_thr_pid_derr != -1) && v_thr_pid_derr == -1 ||
          (short)uVar9 < (short)(ushort)(v_thr_pid_derr != -1)) {
        if ((short)uVar9 < 0) {
          v_thr_pid_derr = 0;
        }
      }
      else {
        v_thr_pid_derr = -1;
      }
      uVar9 = DAT_00f6e0;
      uVar6 = v_thr_nvm_lh_ang;
      v_thr_limp_off = (uVar9 - uVar6 >> 1 | (ushort)(uVar9 < uVar6) * -0x8000) + 0x8000;
      uVar9 = v_thr_sp_filt - uVar6;
      iVar14 = CONCAT22(-(ushort)(v_thr_sp_filt < uVar6),uVar9);
      DAT_00c884 = (uVar9 >> 1 | (ushort)(v_thr_sp_filt < uVar6) * -0x8000) + 0x8000;
      uVar6 = v_thr_misf_flags;
      v_thr_pid_err_prev = v_thr_pid_err;
      if ((uVar6 & 0x20) == 0) {
        sVar8 = lib_map1d_u16_x16(0x4fde,v_thr_pid_derr,uVar9);
      }
      else {
        sVar8 = lib_map1d_u16_x16(0x4ff6,v_thr_pid_derr,uVar9);
      }
      v_thr_pid_d = sVar8 + 0x8000;
      uVar6 = v_thr_misf_flags;
      if ((uVar6 & 0x20) == 0) {
        sVar8 = lib_map1d_u16_x16(0x4fce,v_thr_pid_err,uVar9);
      }
      else {
        sVar8 = lib_map1d_u16_x16(0x4fe6,v_thr_pid_err,uVar9);
      }
      v_thr_pid_p = sVar8 + 0x8000;
      uVar6 = DAT_00fdaa;
      if (((uVar6 & 0x1000) == 0) && (DAT_0f2273 != '\0')) {
        uVar9 = 0;
      }
      else {
        sVar8 = DAT_00c884;
        if (sVar8 + -0x8000 < -c_thr_limp_deadband) {
          uVar6 = v_thr_misf_flags;
          v_thr_misf_flags = uVar6 & 0xff7f;
        }
        else if (c_thr_limp_deadband < sVar8 + -0x8000) {
          uVar6 = v_thr_misf_flags;
          v_thr_misf_flags = uVar6 | 0x80;
        }
        uVar6 = v_thr_misf_flags;
        if ((uVar6 & 0x100) == 0) {
          uVar6 = v_thr_misf_flags;
          if (((uVar6 & 0x80) == 0) || (c_thr_limp_i_jump <= (short)v_thr_pid_i)) {
            DAT_00c882 = v_thr_pid_i;
          }
          else {
            DAT_00c882 = c_thr_limp_i_jump;
          }
        }
        else {
          uVar6 = v_thr_misf_flags;
          if (((uVar6 & 0x80) == 0) && (-c_thr_limp_i_jump < (short)v_thr_pid_i)) {
            DAT_00c882 = -c_thr_limp_i_jump;
          }
          else {
            DAT_00c882 = v_thr_pid_i;
          }
        }
        uVar10 = v_thr_misf_flags;
        uVar6 = v_thr_misf_flags;
        uVar2 = v_thr_misf_flags;
        v_thr_misf_flags = uVar2 & 0xfeff | ((uVar6 & 0x80) >> 7) << 8;
        uVar6 = v_thr_misf_flags;
        if ((uVar6 & 0x20) == 0) {
          sVar8 = lib_map1d_u16_x16(0x4fd6,v_thr_pid_err,uVar9);
        }
        else {
          sVar8 = lib_map1d_u16_x16(0x4fee,v_thr_pid_err,uVar9);
        }
        uVar9 = lib_map1d_u8_x16(0x500e,v_thr_limp_off);
        iVar14 = (int)(short)(uVar9 & 0xff) * (int)(sVar8 + -0x8000);
        uVar9 = DAT_00c882;
        uVar6 = (ushort)(iVar14 >> 5);
        DAT_00f5d2 = uVar6 + uVar9;
        uVar9 = (short)(iVar14 >> 0x15) + ((short)uVar9 >> 0xf) + (ushort)CARRY2(uVar6,uVar9);
        if (uVar9 == DAT_00f5d2 < 0x7fff && DAT_00f5d2 == 0x7fff ||
            (short)uVar9 < (short)(ushort)(DAT_00f5d2 < 0x7fff)) {
          if ((short)((uVar9 + 1) - (ushort)(DAT_00f5d2 < 0x8000)) < 0 !=
              (SBORROW2(uVar9,-1) != SBORROW2(uVar9 + 1,(ushort)(DAT_00f5d2 < 0x8000)))) {
            DAT_00f5d2 = 0x8000;
          }
        }
        else {
          DAT_00f5d2 = 0x7fff;
        }
        cVar3 = v_thr_ubatt_gain;
        if (cVar3 == '\0') {
          uVar12 = 0;
        }
        else {
          uVar5 = v_ubatt;
          uVar9 = lib_map1d_u16_x8(0x5016,uVar5);
          uVar6 = v_thr_misf_flags;
          if ((uVar6 & 8) == 0) {
            uVar9 = ~uVar9;
          }
          if ((short)(uVar9 + 0x8000) < 0) {
            uVar9 = ~(uVar9 + 0x8000);
            uVar5 = v_thr_ubatt_gain;
            lib_rt_div_s32_mem();
            uVar12 = CONCAT22(~(((short)uVar9 >> 0xf) << 6 | uVar9 >> 10),~(uVar9 << 6));
          }
          else {
            uVar5 = v_thr_ubatt_gain;
            uVar12 = lib_rt_div_s32();
          }
        }
        uVar11 = (undefined2)((uint)uVar12 >> 0x10);
        uVar10 = (undefined2)uVar12;
        if ((short)v_thr_pid_p < 1) {
          if ((short)v_thr_pid_p < 0) {
            uVar9 = ~v_thr_pid_p;
            uVar6 = uVar9 * 4;
            uVar9 = (((short)uVar9 >> 0xf) * 2 + (ushort)CARRY2(uVar9,uVar9)) * 2 +
                    (ushort)CARRY2(uVar9 * 2,uVar9 * 2);
            if ((short)v_thr_ff_filt < 1) {
              if ((short)v_thr_ff_filt < 0) {
                uVar2 = ~v_thr_ff_filt;
                iVar14 = CONCAT22(~(uVar9 + ((short)uVar2 >> 0xf) + (ushort)CARRY2(uVar6,uVar2)),
                                  ~(uVar6 + uVar2));
              }
              else {
                iVar14 = CONCAT22(~uVar9,~uVar6);
              }
            }
            else {
              iVar14 = CONCAT22(~((uVar9 - ((short)v_thr_ff_filt >> 0xf)) -
                                 (ushort)(uVar6 < v_thr_ff_filt)),~(uVar6 - v_thr_ff_filt));
            }
          }
          else if ((short)v_thr_ff_filt < 1) {
            iVar14 = CONCAT22(~((short)~v_thr_ff_filt >> 0xf),v_thr_ff_filt);
          }
          else {
            iVar14 = (int)(short)v_thr_ff_filt;
          }
        }
        else {
          uVar9 = v_thr_pid_p * 4;
          sVar8 = (((short)v_thr_pid_p >> 0xf) * 2 + (ushort)CARRY2(v_thr_pid_p,v_thr_pid_p)) * 2 +
                  (ushort)CARRY2(v_thr_pid_p * 2,v_thr_pid_p * 2);
          if ((short)v_thr_ff_filt < 1) {
            uVar6 = ~v_thr_ff_filt;
            iVar14 = CONCAT22((sVar8 - ((short)uVar6 >> 0xf)) - (ushort)(uVar9 < uVar6),
                              uVar9 - uVar6);
          }
          else {
            iVar14 = CONCAT22(sVar8 + ((short)v_thr_ff_filt >> 0xf) +
                              (ushort)CARRY2(uVar9,v_thr_ff_filt),uVar9 + v_thr_ff_filt);
          }
        }
        uVar13 = (undefined2)iVar14;
        uVar15 = (undefined2)((uint)iVar14 >> 0x10);
        uVar12 = lib_sub_sat_s32(uVar10,uVar11,uVar13,uVar15);
        uVar6 = (ushort)((uint)uVar12 >> 0x10);
        uVar9 = (ushort)uVar12;
        if (uVar6 == uVar9 < 0x7fff && uVar9 == 0x7fff ||
            (short)uVar6 < (short)(ushort)(uVar9 < 0x7fff)) {
          uVar12 = lib_sub_sat_s32(uVar10,uVar11,uVar13,uVar15);
          sVar8 = (short)((uint)uVar12 >> 0x10);
          bVar1 = (ushort)uVar12 < 0x8000;
          if ((short)((sVar8 + 1) - (ushort)bVar1) < 0 ==
              (SBORROW2(sVar8,-1) != SBORROW2(sVar8 + 1,(ushort)bVar1))) {
            DAT_00f5d4 = lib_sub_sat_s32(uVar10,uVar11,uVar13,uVar15);
          }
          else {
            DAT_00f5d4 = 0x8000;
          }
        }
        else {
          DAT_00f5d4 = 0x7fff;
        }
        uVar6 = v_thr_misf_flags;
        uVar9 = DAT_00f5d2;
        if ((uVar6 & 0x10) != 0) {
          uVar9 = v_thr_misf_flags;
          if ((uVar9 & 8) == 0) {
            uVar9 = lib_max_s16(DAT_00f5d2,DAT_00f5d4);
          }
          else {
            uVar9 = lib_min_s16(DAT_00f5d2,DAT_00f5d4);
          }
        }
      }
      if ((short)uVar9 < (short)c_thr_pid_i_max) {
        v_thr_pid_i = uVar9;
        if ((short)uVar9 < (short)c_thr_pid_i_min) {
          v_thr_pid_i = c_thr_pid_i_min;
        }
      }
      else {
        v_thr_pid_i = c_thr_pid_i_max;
      }
      uVar9 = v_thr_pid_p + v_thr_pid_d;
      DAT_00f5bc = v_thr_pid_i + uVar9 * 4;
      DAT_00f5be = ((short)v_thr_pid_i >> 0xf) +
                   ((((short)v_thr_pid_p >> 0xf) + ((short)v_thr_pid_d >> 0xf) +
                    (ushort)CARRY2(v_thr_pid_p,v_thr_pid_d)) * 2 + (ushort)CARRY2(uVar9,uVar9)) * 2
                   + (ushort)CARRY2(uVar9 * 2,uVar9 * 2) + (ushort)CARRY2(v_thr_pid_i,uVar9 * 4);
      uVar9 = (ushort)(DAT_00f5bc != 0xffff);
      if (DAT_00f5be - 1U == uVar9 && DAT_00f5bc == 0xffff ||
          (short)((DAT_00f5be - 1U) - uVar9) < 0 !=
          (SBORROW2(DAT_00f5be,1) != SBORROW2(DAT_00f5be + -1,(ushort)(DAT_00f5bc != 0xffff)))) {
        if (DAT_00f5be < -2) {
          DAT_00f5bc = 0;
          DAT_00f5be = -2;
        }
      }
      else {
        DAT_00f5bc = 0xffff;
        DAT_00f5be = 1;
      }
      uVar10 = DAT_00c884;
      sVar8 = lib_map1d_u16_x16(0x4ffe,uVar10,iVar14);
      v_thr_ff_filt = lib_lerp_s16(v_thr_ff_filt,sVar8 + -0x8000,(ushort)c_thr_ff_filt << 8);
      uVar5 = v_ubatt;
      uVar5 = lib_map1d_u8_x8(0x5006,uVar5);
      v_thr_ubatt_gain = uVar5;
      uVar9 = v_thr_ff_filt + DAT_00f5bc;
      uVar6 = ((short)v_thr_ff_filt >> 0xf) + DAT_00f5be + (ushort)CARRY2(v_thr_ff_filt,DAT_00f5bc);
      if (uVar6 == uVar9 < 0x7fff && uVar9 == 0x7fff ||
          (short)uVar6 < (short)(ushort)(uVar9 < 0x7fff)) {
        if ((short)((uVar6 + 1) - (ushort)(uVar9 < 0x8000)) < 0 !=
            (SBORROW2(uVar6,-1) != SBORROW2(uVar6 + 1,(ushort)(uVar9 < 0x8000)))) {
          uVar9 = 0x8000;
        }
      }
      else {
        uVar9 = 0x7fff;
      }
      bVar4 = v_thr_ubatt_gain;
      iVar14 = (int)(short)(ushort)bVar4 * (int)(short)uVar9 >> 6;
      uVar2 = (ushort)((uint)iVar14 >> 0x10);
      uVar6 = (ushort)iVar14;
      if (uVar2 == uVar6 < 0x7fff && uVar6 == 0x7fff ||
          (short)uVar2 < (short)(ushort)(uVar6 < 0x7fff)) {
        sVar8 = (short)((int)(short)(ushort)bVar4 * (int)(short)uVar9 >> 0x16);
        if ((short)((sVar8 + 1) - (ushort)(uVar6 < 0x8000)) < 0 !=
            (SBORROW2(sVar8,-1) != SBORROW2(sVar8 + 1,(ushort)(uVar6 < 0x8000)))) {
          uVar6 = 0x8000;
        }
      }
      else {
        uVar6 = 0x7fff;
      }
      v_thr_pid_duty = c_thr_duty_override;
      if (c_thr_duty_override == 0) {
        v_thr_pid_duty = uVar6;
      }
      if ((short)v_thr_pid_duty < 0) {
        uVar9 = v_thr_misf_flags;
        v_thr_misf_flags = uVar9 & 0xfff7;
        if (v_thr_pid_duty == 0x8000) {
          v_thr_pid_duty = 0x7fff;
        }
        else {
          v_thr_pid_duty = -v_thr_pid_duty;
        }
      }
      else {
        uVar9 = v_thr_misf_flags;
        v_thr_misf_flags = uVar9 | 8;
      }
    }
    uVar9 = DAT_00fd92;
    DAT_00fd92 = uVar9 | 0x2000;
    v_thr_pwm0_duty = (short)((uint)(v_thr_pid_duty << 1) * 48000 >> 0x10);
    uVar10 = DAT_00fd92;
    uVar9 = v_thr_misf_flags;
    uVar6 = DAT_00fd92;
    DAT_00fd92 = uVar6 & 0xefff | ((uVar9 & 8) >> 3) << 0xc;
    uVar9 = DAT_00fd92;
    DAT_00fd92 = uVar9 & 0xdfff;
  }
  return;
}


/* ---- disassembly ----
09b0a0  mov [-r0],r9
09b0a2  mov [-r0],r8
09b0a4  mov [-r0],r7
09b0a6  mov [-r0],r6
09b0a8  sub r0,#0x4
09b0aa  jnb 0xfd0e.0x5,0x09b0b6
09b0ae  jnb 0xfd0e.0x6,0x09b0b6
09b0b2  jmpa cc_UC,0x09b87c
09b0b6  LAB_09b0b6: mov r6,0xf5b6
09b0ba  sub r6,#0x8000
09b0be  mov r12,#0x501e
09b0c2  movbz r13,0xf3fb
09b0c6  calls 0x09808a
09b0ca  mov [-r0],r4
09b0cc  cmp r6,#0x0
09b0ce  jmpr cc_SGE,0x09b0d8
09b0d0  jmpr cc_UC,0x09b0d2
09b0d2  LAB_09b0d2: mov r4,r6
09b0d4  neg r4
09b0d6  jmpr cc_UC,0x09b0da
09b0d8  LAB_09b0d8: mov r4,r6
09b0da  LAB_09b0da: mov r5,[r0+]
09b0dc  cmp r4,r5
09b0de  jmpr cc_ULE,0x09b0ec
09b0e0  mov r4,0x1f02
09b0e4  mov 0xf5d0,r4
09b0e8  bclr 0xfd0e.0x4
09b0ea  jmpr cc_UC,0x09b124
09b0ec  LAB_09b0ec: mov r4,0xf5c2
09b0f0  cmp r4,#0x0
09b0f2  jmpr cc_SGE,0x09b0fe
09b0f4  jmpr cc_UC,0x09b0f6
09b0f6  LAB_09b0f6: mov r4,0xf5c2
09b0fa  neg r4
09b0fc  jmpr cc_UC,0x09b102
09b0fe  LAB_09b0fe: mov r4,0xf5c2
09b102  LAB_09b102: cmp r4,0x1c6a
09b106  jmpr cc_ULE,0x09b11a
09b108  mov r4,0xf5d0
09b10c  cmp r4,#0x0
09b10e  jmpr cc_NE,0x09b114
09b110  bset 0xfd0e.0x4
09b112  jmpr cc_UC,0x09b124
09b114  LAB_09b114: add 0xf5d0,0xff1e
09b118  jmpr cc_UC,0x09b124
09b11a  LAB_09b11a: mov r4,0x1f02
09b11e  mov 0xf5d0,r4
09b122  bclr 0xfd0e.0x4
09b124  LAB_09b124: jnb 0xfd30.0xa,0x09b12e
09b128  mov r7,0x2072
09b12c  jmpr cc_UC,0x09b132
09b12e  LAB_09b12e: mov r7,0x2070
09b132  LAB_09b132: mov r4,0xd194
09b136  cmp r4,0x206e
09b13a  jmpr cc_ULE,0x09b146
09b13c  mov r5,0x206e
09b140  mov 0xf5b8,r5
09b144  jmpr cc_UC,0x09b15a
09b146  LAB_09b146: cmp r7,0xd194
09b14a  jmpr cc_ULE,0x09b152
09b14c  mov 0xf5b8,r7
09b150  jmpr cc_UC,0x09b15a
09b152  LAB_09b152: mov r4,0xd194
09b156  mov 0xf5b8,r4
09b15a  LAB_09b15a: mov r4,0xf5b8
09b15e  cmp r4,0xf5b4
09b162  jmpr cc_ULE,0x09b188
09b164  mov r7,0xf5b4
09b168  add r7,0x2068
09b16c  jnb 0xff10.0x1,0x09b178
09b170  jmpr cc_UC,0x09b172
09b172  LAB_09b172: mov r7,#0xffff
09b176  jmpr cc_UC,0x09b178
09b178  LAB_09b178: cmp r7,0xf5b8
09b17c  jmpr cc_ULE,0x09b182
09b17e  jmpr cc_UC,0x09b180
09b180  LAB_09b180: jmpr cc_UC,0x09b186
09b182  LAB_09b182: mov 0xf5b8,r7
09b186  LAB_09b186: jmpr cc_UC,0x09b1ac
09b188  LAB_09b188: mov r4,0x2068
09b18c  cmp r4,0xf5b4
09b190  jmpr cc_ULE,0x09b196
09b192  mov r7,#0x0
09b194  jmpr cc_UC,0x09b19e
09b196  LAB_09b196: mov r7,0xf5b4
09b19a  sub r7,0x2068
09b19e  LAB_09b19e: cmp r7,0xf5b8
09b1a2  jmpr cc_NC,0x09b1a8
09b1a4  jmpr cc_UC,0x09b1a6
09b1a6  LAB_09b1a6: jmpr cc_UC,0x09b1ac
09b1a8  LAB_09b1a8: mov 0xf5b8,r7
09b1ac  LAB_09b1ac: mov r4,0xf5b8
09b1b0  cmp r4,0x207a
09b1b4  jmpr cc_ULE,0x09b1f4
09b1b6  mov r5,0xf5b4
09b1ba  cmp r5,0x207a
09b1be  jmpr cc_NC,0x09b1ca
09b1c0  mov r2,0x207a
09b1c4  mov 0xf5ba,r2
09b1c8  jmpr cc_UC,0x09b246
09b1ca  LAB_09b1ca: mov r7,0xf5b4
09b1ce  add r7,0x2066
09b1d2  jnb 0xff10.0x1,0x09b1de
09b1d6  jmpr cc_UC,0x09b1d8
09b1d8  LAB_09b1d8: mov r7,#0xffff
09b1dc  jmpr cc_UC,0x09b1de
09b1de  LAB_09b1de: cmp r7,0xf5b8
09b1e2  jmpr cc_ULE,0x09b1ec
09b1e4  jmpr cc_UC,0x09b1e6
09b1e6  LAB_09b1e6: mov r4,0xf5b8
09b1ea  jmpr cc_UC,0x09b1ee
09b1ec  LAB_09b1ec: mov r4,r7
09b1ee  LAB_09b1ee: mov 0xf5ba,r4
09b1f2  jmpr cc_UC,0x09b246
09b1f4  LAB_09b1f4: mov r4,0xf5b8
09b1f8  cmp r4,0x2062
09b1fc  jmpr cc_NC,0x09b23e
09b1fe  mov r5,0xf5b4
09b202  cmp r5,0x2062
09b206  jmpr cc_ULE,0x09b212
09b208  mov r2,0x2062
09b20c  mov 0xf5ba,r2
09b210  jmpr cc_UC,0x09b246
09b212  LAB_09b212: mov r4,0x2066
09b216  cmp r4,0xf5b4
09b21a  jmpr cc_ULE,0x09b220
09b21c  mov r7,#0x0
09b21e  jmpr cc_UC,0x09b228
09b220  LAB_09b220: mov r7,0xf5b4
09b224  sub r7,0x2066
09b228  LAB_09b228: cmp r7,0xf5b8
09b22c  jmpr cc_NC,0x09b236
09b22e  jmpr cc_UC,0x09b230
09b230  LAB_09b230: mov r4,0xf5b8
09b234  jmpr cc_UC,0x09b238
09b236  LAB_09b236: mov r4,r7
09b238  LAB_09b238: mov 0xf5ba,r4
09b23c  jmpr cc_UC,0x09b246
09b23e  LAB_09b23e: mov r4,0xf5b8
09b242  mov 0xf5ba,r4
09b246  LAB_09b246: jnb 0xfd7a.0x9,0x09b254
09b24a  mov r4,0xd2fa
09b24e  mov 0xf5b4,r4
09b252  jmpr cc_UC,0x09b25c
09b254  LAB_09b254: mov r4,0xf5ba
09b258  mov 0xf5b4,r4
09b25c  LAB_09b25c: jb 0xfd7a.0x9,0x09b278
09b260  jnb 0xfd30.0x8,0x09b278
09b264  movb RL4,0x22bc
09b268  orb RL4,0x22bd
09b26c  cmpb RL4,#0x0
09b26e  jmpr cc_NE,0x09b278
09b270  mov r4,0xca80
09b274  jnb r4.0x7,0x09b290
09b278  LAB_09b278: jb 0xfd78.0x9,0x09b290
09b27c  jb 0xfd5a.0x8,0x09b290
09b280  jb 0xfd92.0xe,0x09b290
09b284  jb 0xfd0e.0x9,0x09b290
09b288  jnb 0xfd78.0xf,0x09b29a
09b28c  jb 0xfd7a.0x9,0x09b29a
09b290  LAB_09b290: mov 0xf5b2,0xff1c
09b294  bclr 0xfd0e.0x3
09b296  jmpa cc_UC,0x09b85c
09b29a  LAB_09b29a: mov r4,0xf5b4
09b29e  shr r4,#0x1
09b2a0  mov r5,0xf6e0
09b2a4  shr r5,#0x1
09b2a6  sub r4,r5
09b2a8  add r4,#0x8000
09b2ac  mov 0xf5b6,r4
09b2b0  mov r1,r4
09b2b2  sub r1,#0x8000
09b2b6  mov r5,r1
09b2b8  cmp r5,#0x0
09b2ba  jmpr cc_SGE,0x09b2c4
09b2bc  jmpr cc_UC,0x09b2be
09b2be  LAB_09b2be: mov r4,r1
09b2c0  neg r4
09b2c2  jmpr cc_UC,0x09b2c6
09b2c4  LAB_09b2c4: mov r4,r1
09b2c6  LAB_09b2c6: mov [-r0],r4
09b2c8  mov r1,0xf5c6
09b2cc  sub r1,#0x8000
09b2d0  mov r4,r1
09b2d2  cmp r4,#0x0
09b2d4  jmpr cc_SGE,0x09b2de
09b2d6  jmpr cc_UC,0x09b2d8
09b2d8  LAB_09b2d8: mov r4,r1
09b2da  neg r4
09b2dc  jmpr cc_UC,0x09b2e0
09b2de  LAB_09b2de: mov r4,r1
09b2e0  LAB_09b2e0: mov r5,[r0+]
09b2e2  cmp r5,r4
09b2e4  jmpr cc_SLE,0x09b2ee
09b2e6  mov r4,0xf5b6
09b2ea  mov 0xf5c6,r4
09b2ee  LAB_09b2ee: mov r4,0xf5b6
09b2f2  mov r5,#0x0
09b2f4  mov r10,0xf5ca
09b2f8  mov r11,#0x0
09b2fa  sub r4,r10
09b2fc  subc r5,r11
09b2fe  mov [r0],r4
09b300  mov [r0+#0x2],r5
09b304  add r4,#0x8000
09b308  addc r5,#0x0
09b30a  mov [r0],r4
09b30c  mov [r0+#0x2],r5
09b310  mov r2,0xf5b6
09b314  mov 0xf5ca,r2
09b318  sub r4,#0xffff
09b31c  subc r5,#0x0
09b31e  jmpr cc_SLE,0x09b328
09b320  jmpr cc_UC,0x09b322
09b322  LAB_09b322: mov r4,#0xffff
09b326  jmpr cc_UC,0x09b33c
09b328  LAB_09b328: mov r4,[r0]
09b32a  mov r5,[r0+#0x2]
09b32e  sub r4,#0x0
09b330  subc r5,#0x0
09b332  jmpr cc_SGE,0x09b33a
09b334  jmpr cc_UC,0x09b336
09b336  LAB_09b336: mov r4,#0x0
09b338  jmpr cc_UC,0x09b33c
09b33a  LAB_09b33a: mov r4,[r0]
09b33c  LAB_09b33c: mov 0xf5cc,r4
09b340  mov r4,0xf6e0
09b344  mov r5,#0x0
09b346  mov r10,0xe78c
09b34a  mov r11,#0x0
09b34c  sub r4,r10
09b34e  subc r5,r11
09b350  mov [r0],r4
09b352  mov [r0+#0x2],r5
09b356  shr r4,#0x1
09b358  bmov r4.0xf,r5.0x0
09b35c  ashr r5,#0x1
09b35e  mov r6,r4
09b360  mov r4,#0x8000
09b364  add r4,r6
09b366  mov 0xf5ce,r4
09b36a  mov r4,0xf5b4
09b36e  mov r5,#0x0
09b370  sub r4,r10
09b372  subc r5,r11
09b374  mov [r0],r4
09b376  mov [r0+#0x2],r5
09b37a  shr r4,#0x1
09b37c  bmov r4.0xf,r5.0x0
09b380  ashr r5,#0x1
09b382  mov r6,r4
09b384  mov r4,#0x8000
09b388  add r4,r6
09b38a  mov 0xc884,r4
09b38e  jnb 0xfd0e.0x5,0x09b3a8
09b392  mov r12,#0x4ff6
09b396  mov r13,0xf5cc
09b39a  calls 0x097dbc
09b39e  sub r4,#0x8000
09b3a2  mov 0xf5c4,r4
09b3a6  jmpr cc_UC,0x09b3bc
09b3a8  LAB_09b3a8: mov r12,#0x4fde
09b3ac  mov r13,0xf5cc
09b3b0  calls 0x097dbc
09b3b4  sub r4,#0x8000
09b3b8  mov 0xf5c4,r4
09b3bc  LAB_09b3bc: jnb 0xfd0e.0x5,0x09b3d6
09b3c0  mov r12,#0x4fe6
09b3c4  mov r13,0xf5b6
09b3c8  calls 0x097dbc
09b3cc  sub r4,#0x8000
09b3d0  mov 0xf5c0,r4
09b3d4  jmpr cc_UC,0x09b3ea
09b3d6  LAB_09b3d6: mov r12,#0x4fce
09b3da  mov r13,0xf5b6
09b3de  calls 0x097dbc
09b3e2  sub r4,#0x8000
09b3e6  mov 0xf5c0,r4
09b3ea  LAB_09b3ea: jb 0xfdaa.0xc,0x09b3fc
09b3ee  movb RL4,0x2273
09b3f2  cmpb RL4,#0x0
09b3f4  jmpr cc_EQ,0x09b3fc
09b3f6  mov r6,#0x0
09b3f8  jmpa cc_UC,0x09b6ea
09b3fc  LAB_09b3fc: mov r6,0xc884
09b400  sub r6,#0x8000
09b404  mov r4,0x206a
09b408  neg r4
09b40a  cmp r6,r4
09b40c  jmpr cc_SGE,0x09b412
09b40e  bclr 0xfd0e.0x7
09b410  jmpr cc_UC,0x09b41c
09b412  LAB_09b412: mov r4,0x206a
09b416  cmp r6,r4
09b418  jmpr cc_SLE,0x09b41c
09b41a  bset 0xfd0e.0x7
09b41c  LAB_09b41c: jb 0xfd0e.0x8,0x09b442
09b420  jnb 0xfd0e.0x7,0x09b438
09b424  mov r4,0xf5c2
09b428  cmp r4,0x1c6c
09b42c  jmpr cc_SGE,0x09b438
09b42e  mov r5,0x1c6c
09b432  mov 0xc882,r5
09b436  jmpr cc_UC,0x09b460
09b438  LAB_09b438: mov r4,0xf5c2
09b43c  mov 0xc882,r4
09b440  jmpr cc_UC,0x09b460
09b442  LAB_09b442: jb 0xfd0e.0x7,0x09b458
09b446  mov r1,0x1c6c
09b44a  neg r1
09b44c  cmp r1,0xf5c2
09b450  jmpr cc_SGE,0x09b458
09b452  mov 0xc882,r1
09b456  jmpr cc_UC,0x09b460
09b458  LAB_09b458: mov r4,0xf5c2
09b45c  mov 0xc882,r4
09b460  LAB_09b460: bmov 0xfd0e.0x8,0xfd0e.0x7
09b464  jnb 0xfd0e.0x5,0x09b47c
09b468  mov r12,#0x4fee
09b46c  mov r13,0xf5b6
09b470  calls 0x097dbc
09b474  mov r6,r4
09b476  sub r6,#0x8000
09b47a  jmpr cc_UC,0x09b48e
09b47c  LAB_09b47c: mov r12,#0x4fd6
09b480  mov r13,0xf5b6
09b484  calls 0x097dbc
09b488  mov r6,r4
09b48a  sub r6,#0x8000
09b48e  LAB_09b48e: mov r12,#0x500e
09b492  mov r13,0xf5ce
09b496  calls 0x098116
09b49a  movbz r4,RL4
09b49c  mul r4,r6
09b49e  mov r5,0xfe0c
09b4a2  mov r4,0xfe0e
09b4a6  mov r2,r5
09b4a8  shr r4,#0x5
09b4aa  ashr r5,#0x5
09b4ac  shl r2,#0xb
09b4ae  or r4,r2
09b4b0  mov [r0],r4
09b4b2  mov [r0+#0x2],r5
09b4b6  mov r4,0xc882
09b4ba  mov r5,r4
09b4bc  ashr r5,#0xf
09b4be  mov r10,[r0]
09b4c0  mov r11,[r0+#0x2]
09b4c4  add r10,r4
09b4c6  addc r11,r5
09b4c8  mov [r0],r10
09b4ca  mov [r0+#0x2],r11
09b4ce  sub r10,#0x7fff
09b4d2  subc r11,#0x0
09b4d4  jmpr cc_SLE,0x09b4de
09b4d6  jmpr cc_UC,0x09b4d8
09b4d8  LAB_09b4d8: mov r4,#0x7fff
09b4dc  jmpr cc_UC,0x09b4f8
09b4de  LAB_09b4de: mov r4,[r0]
09b4e0  mov r5,[r0+#0x2]
09b4e4  sub r4,#0x8000
09b4e8  subc r5,#0xffff
09b4ec  jmpr cc_SGE,0x09b4f6
09b4ee  jmpr cc_UC,0x09b4f0
09b4f0  LAB_09b4f0: mov r4,#0x8000
09b4f4  jmpr cc_UC,0x09b4f8
09b4f6  LAB_09b4f6: mov r4,[r0]
09b4f8  LAB_09b4f8: mov 0xf5d2,r4
09b4fc  movb RL4,0xe005
09b500  cmpb RL4,#0x0
09b502  jmpr cc_NE,0x09b50a
09b504  mov r8,#0x0
09b506  mov r9,#0x0
09b508  jmpr cc_UC,0x09b57a
09b50a  LAB_09b50a: mov r12,#0x5016
09b50e  movbz r13,0xe382
09b512  calls 0x09808a
09b516  mov r7,r4
09b518  jb 0xfd0e.0x3,0x09b522
09b51c  mov r4,r7
09b51e  cpl r4
09b520  mov r7,r4
09b522  LAB_09b522: mov r6,#0x8000
09b526  add r6,r7
09b528  cmp r6,#0x0
09b52a  jmpr cc_SGE,0x09b55c
09b52c  mov r4,r6
09b52e  cpl r4
09b530  mov r5,r4
09b532  ashr r5,#0xf
09b534  mov r2,r4
09b536  shl r4,#0x6
09b538  shl r5,#0x6
09b53a  shr r2,#0xa
09b53c  or r5,r2
09b53e  mov [r0],r4
09b540  mov [r0+#0x2],r5
09b544  movbz r10,0xe005
09b548  mov r11,#0x0
09b54a  mov r4,r0
09b54c  calls 0x0df4d6
09b550  mov r8,[r0]
09b552  mov r9,[r0+#0x2]
09b556  cpl r8
09b558  cpl r9
09b55a  jmpr cc_UC,0x09b57a
09b55c  LAB_09b55c: mov r4,r6
09b55e  mov r5,r4
09b560  ashr r5,#0xf
09b562  mov r2,r4
09b564  shl r4,#0x6
09b566  shl r5,#0x6
09b568  shr r2,#0xa
09b56a  or r5,r2
09b56c  movbz r10,0xe005
09b570  mov r11,#0x0
09b572  calls 0x0df60a
09b576  mov r8,r4
09b578  mov r9,r5
09b57a  LAB_09b57a: mov r4,0xf5c0
09b57e  cmp r4,#0x0
09b580  jmpr cc_SLE,0x09b5c8
09b582  mov r5,r4
09b584  ashr r5,#0xf
09b586  add r4,r4
09b588  addc r5,r5
09b58a  add r4,r4
09b58c  addc r5,r5
09b58e  mov [r0],r4
09b590  mov [r0+#0x2],r5
09b594  mov r2,0xf5c8
09b598  cmp r2,#0x0
09b59a  jmpr cc_SLE,0x09b5ac
09b59c  mov r3,r2
09b59e  ashr r3,#0xf
09b5a0  add r4,r2
09b5a2  addc r5,r3
09b5a4  mov [r0],r4
09b5a6  mov [r0+#0x2],r5
09b5aa  jmpr cc_UC,0x09b670
09b5ac  LAB_09b5ac: mov r4,0xf5c8
09b5b0  cpl r4
09b5b2  mov r5,r4
09b5b4  ashr r5,#0xf
09b5b6  mov r10,[r0]
09b5b8  mov r11,[r0+#0x2]
09b5bc  sub r10,r4
09b5be  subc r11,r5
09b5c0  mov [r0],r10
09b5c2  mov [r0+#0x2],r11
09b5c6  jmpr cc_UC,0x09b670
09b5c8  LAB_09b5c8: mov r4,0xf5c0
09b5cc  cmp r4,#0x0
09b5ce  jmpr cc_SGE,0x09b642
09b5d0  cpl r4
09b5d2  mov r5,r4
09b5d4  ashr r5,#0xf
09b5d6  add r4,r4
09b5d8  addc r5,r5
09b5da  add r4,r4
09b5dc  addc r5,r5
09b5de  mov [r0],r4
09b5e0  mov [r0+#0x2],r5
09b5e4  mov r2,0xf5c8
09b5e8  cmp r2,#0x0
09b5ea  jmpr cc_SLE,0x09b606
09b5ec  mov r3,r2
09b5ee  ashr r3,#0xf
09b5f0  sub r4,r2
09b5f2  subc r5,r3
09b5f4  mov [r0],r4
09b5f6  mov [r0+#0x2],r5
09b5fa  cpl r4
09b5fc  cpl r5
09b5fe  mov [r0],r4
09b600  mov [r0+#0x2],r5
09b604  jmpr cc_UC,0x09b670
09b606  LAB_09b606: mov r4,0xf5c8
09b60a  cmp r4,#0x0
09b60c  jmpr cc_SGE,0x09b630
09b60e  cpl r4
09b610  mov r5,r4
09b612  ashr r5,#0xf
09b614  mov r10,[r0]
09b616  mov r11,[r0+#0x2]
09b61a  add r10,r4
09b61c  addc r11,r5
09b61e  mov [r0],r10
09b620  mov [r0+#0x2],r11
09b624  cpl r10
09b626  cpl r11
09b628  mov [r0],r10
09b62a  mov [r0+#0x2],r11
09b62e  jmpr cc_UC,0x09b670
09b630  LAB_09b630: mov r4,[r0]
09b632  mov r5,[r0+#0x2]
09b636  cpl r4
09b638  cpl r5
09b63a  mov [r0],r4
09b63c  mov [r0+#0x2],r5
09b640  jmpr cc_UC,0x09b670
09b642  LAB_09b642: mov r4,0xf5c8
09b646  cmp r4,#0x0
09b648  jmpr cc_SLE,0x09b656
09b64a  mov r5,r4
09b64c  ashr r5,#0xf
09b64e  mov [r0],r4
09b650  mov [r0+#0x2],r5
09b654  jmpr cc_UC,0x09b670
09b656  LAB_09b656: mov r4,0xf5c8
09b65a  cpl r4
09b65c  mov r5,r4
09b65e  ashr r5,#0xf
09b660  mov [r0],r4
09b662  mov [r0+#0x2],r5
09b666  cpl r4
09b668  cpl r5
09b66a  mov [r0],r4
09b66c  mov [r0+#0x2],r5
09b670  LAB_09b670: mov r12,r8
09b672  mov r13,r9
09b674  mov r14,[r0]
09b676  mov r15,[r0+#0x2]
09b67a  calls 0x0990ec
09b67e  sub r4,#0x7fff
09b682  subc r5,#0x0
09b684  jmpr cc_SLE,0x09b68e
09b686  jmpr cc_UC,0x09b688
09b688  LAB_09b688: mov r4,#0x7fff
09b68c  jmpr cc_UC,0x09b6bc
09b68e  LAB_09b68e: mov r12,r8
09b690  mov r13,r9
09b692  mov r14,[r0]
09b694  mov r15,[r0+#0x2]
09b698  calls 0x0990ec
09b69c  sub r4,#0x8000
09b6a0  subc r5,#0xffff
09b6a4  jmpr cc_SGE,0x09b6ae
09b6a6  jmpr cc_UC,0x09b6a8
09b6a8  LAB_09b6a8: mov r4,#0x8000
09b6ac  jmpr cc_UC,0x09b6bc
09b6ae  LAB_09b6ae: mov r12,r8
09b6b0  mov r13,r9
09b6b2  mov r14,[r0]
09b6b4  mov r15,[r0+#0x2]
09b6b8  calls 0x0990ec
09b6bc  LAB_09b6bc: mov 0xf5d4,r4
09b6c0  jnb 0xfd0e.0x4,0x09b6e6
09b6c4  jnb 0xfd0e.0x3,0x09b6d6
09b6c8  mov r12,0xf5d2
09b6cc  mov r13,r4
09b6ce  calls 0x098a54
09b6d2  mov r6,r4
09b6d4  jmpr cc_UC,0x09b6ea
09b6d6  LAB_09b6d6: mov r12,0xf5d2
09b6da  mov r13,0xf5d4
09b6de  calls 0x098aac
09b6e2  mov r6,r4
09b6e4  jmpr cc_UC,0x09b6ea
09b6e6  LAB_09b6e6: mov r6,0xf5d2
09b6ea  LAB_09b6ea: cmp r6,0x1c70
09b6ee  jmpr cc_SGE,0x09b706
09b6f0  cmp r6,0x1c6e
09b6f4  jmpr cc_SGE,0x09b700
09b6f6  mov r4,0x1c6e
09b6fa  mov 0xf5c2,r4
09b6fe  jmpr cc_UC,0x09b70e
09b700  LAB_09b700: mov 0xf5c2,r6
09b704  jmpr cc_UC,0x09b70e
09b706  LAB_09b706: mov r4,0x1c70
09b70a  mov 0xf5c2,r4
09b70e  LAB_09b70e: mov r4,0xf5c0
09b712  mov r5,r4
09b714  ashr r5,#0xf
09b716  mov r10,0xf5c4
09b71a  mov r11,r10
09b71c  ashr r11,#0xf
09b71e  add r4,r10
09b720  addc r5,r11
09b722  add r4,r4
09b724  addc r5,r5
09b726  add r4,r4
09b728  addc r5,r5
09b72a  mov r10,0xf5c2
09b72e  mov r11,r10
09b730  ashr r11,#0xf
09b732  add r10,r4
09b734  addc r11,r5
09b736  mov 0xf5bc,r10
09b73a  mov 0xf5be,r11
09b73e  sub r10,#0xffff
09b742  subc r11,#0x1
09b744  jmpr cc_SLE,0x09b752
09b746  mov 0xf5bc,0xff1e
09b74a  mov r4,#0x1
09b74c  mov 0xf5be,r4
09b750  jmpr cc_UC,0x09b76e
09b752  LAB_09b752: mov r4,0xf5bc
09b756  mov r5,0xf5be
09b75a  sub r4,#0x0
09b75c  subc r5,#0xfffe
09b760  jmpr cc_SGE,0x09b76e
09b762  mov 0xf5bc,0xff1c
09b766  mov r4,#0xfffe
09b76a  mov 0xf5be,r4
09b76e  LAB_09b76e: mov r12,#0x4ffe
09b772  mov r13,0xc884
09b776  calls 0x097dbc
09b77a  mov r13,r4
09b77c  sub r13,#0x8000
09b780  mov r12,0xf5c8
09b784  movbz r14,0x1c66
09b788  shl r14,#0x8
09b78a  calls 0x0985e2
09b78e  mov 0xf5c8,r4
09b792  mov r12,#0x5006
09b796  movbz r13,0xe382
09b79a  calls 0x0979ca
09b79e  movb 0xe005,RL4
09b7a2  mov r4,0xf5c8
09b7a6  mov r5,r4
09b7a8  ashr r5,#0xf
09b7aa  add r4,0xf5bc
09b7ae  addc r5,0xf5be
09b7b2  mov [r0],r4
09b7b4  mov [r0+#0x2],r5
09b7b8  sub r4,#0x7fff
09b7bc  subc r5,#0x0
09b7be  jmpr cc_SLE,0x09b7c8
09b7c0  jmpr cc_UC,0x09b7c2
09b7c2  LAB_09b7c2: mov r6,#0x7fff
09b7c6  jmpr cc_UC,0x09b7e2
09b7c8  LAB_09b7c8: mov r4,[r0]
09b7ca  mov r5,[r0+#0x2]
09b7ce  sub r4,#0x8000
09b7d2  subc r5,#0xffff
09b7d6  jmpr cc_SGE,0x09b7e0
09b7d8  jmpr cc_UC,0x09b7da
09b7da  LAB_09b7da: mov r6,#0x8000
09b7de  jmpr cc_UC,0x09b7e2
09b7e0  LAB_09b7e0: mov r6,[r0]
09b7e2  LAB_09b7e2: movbz r4,0xe005
09b7e6  mul r4,r6
09b7e8  mov r5,0xfe0c
09b7ec  mov r4,0xfe0e
09b7f0  mov r2,r5
09b7f2  shr r4,#0x6
09b7f4  ashr r5,#0x6
09b7f6  shl r2,#0xa
09b7f8  or r4,r2
09b7fa  mov [r0],r4
09b7fc  mov [r0+#0x2],r5
09b800  sub r4,#0x7fff
09b804  subc r5,#0x0
09b806  jmpr cc_SLE,0x09b810
09b808  jmpr cc_UC,0x09b80a
09b80a  LAB_09b80a: mov r6,#0x7fff
09b80e  jmpr cc_UC,0x09b82a
09b810  LAB_09b810: mov r4,[r0]
09b812  mov r5,[r0+#0x2]
09b816  sub r4,#0x8000
09b81a  subc r5,#0xffff
09b81e  jmpr cc_SGE,0x09b828
09b820  jmpr cc_UC,0x09b822
09b822  LAB_09b822: mov r6,#0x8000
09b826  jmpr cc_UC,0x09b82a
09b828  LAB_09b828: mov r6,[r0]
09b82a  LAB_09b82a: mov r4,0x1c68
09b82e  cmp r4,#0x0
09b830  jmpr cc_EQ,0x09b834
09b832  mov r6,r4
09b834  LAB_09b834: cmp r6,#0x0
09b836  jmpr cc_SGE,0x09b854
09b838  bclr 0xfd0e.0x3
09b83a  cmp r6,#0x8000
09b83e  jmpr cc_NE,0x09b84a
09b840  mov r4,#0x7fff
09b844  mov 0xf5b2,r4
09b848  jmpr cc_UC,0x09b85c
09b84a  LAB_09b84a: mov r4,r6
09b84c  neg r4
09b84e  mov 0xf5b2,r4
09b852  jmpr cc_UC,0x09b85c
09b854  LAB_09b854: bset 0xfd0e.0x3
09b856  mov r4,r6
09b858  mov 0xf5b2,r4
09b85c  LAB_09b85c: mov r4,0xf5b2
09b860  shl r4,#0x1
09b862  mov r2,#0xbb80
09b866  mulu r4,r2
09b868  mov r5,0xfe0c
09b86c  mov r4,0xfe0e
09b870  bset 0xfd92.0xd
09b872  mov 0xf784,0xfe0c
09b876  bmov 0xfd92.0xc,0xfd0e.0x3
09b87a  bclr 0xfd92.0xd
09b87c  LAB_09b87c: add r0,#0x4
09b87e  mov r6,[r0+]
09b880  mov r7,[r0+]
09b882  mov r8,[r0+]
09b884  mov r9,[r0+]
09b886  rets
*/
