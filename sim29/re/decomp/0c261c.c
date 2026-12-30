// knk_eval_ch2 @ 0c261c  (1830 bytes)

/* Sensor-2 per-cyl knock evaluation (1830B twin of 0c1556 when v_knk_flags_a.3..6=1); integrator
   diag 0xCE20/0xCE22, knock detect v_knk_flags_b.3, calls 0c2d42/0c2dc4/0c2e72 */

void knk_eval_ch2(void)

{
  int iVar1;
  byte bVar2;
  undefined1 uVar3;
  ushort uVar4;
  short sVar5;
  undefined2 uVar6;
  ushort uVar7;
  char cVar8;
  byte bVar9;
  ushort uVar10;
  ushort local_c;
  undefined2 local_a;
  
  uVar7 = v_eng_state_flags;
  if ((uVar7 & 0x8000) == 0) {
    v_knk_init_skip = 4;
    uVar7 = v_knk_flags_a;
    v_knk_flags_a = uVar7 & 0xbfff;
    v_knk_gain_adapt_err = 0;
    if (v_knk_cyl_idx == DAT_0f1abe) {
      sVar5 = v_adc_knk_int;
      v_knk_ch2_diag_filt = sVar5 << 6;
    }
    DAT_00e224 = DAT_0f1ab3;
    DAT_00e223 = DAT_0f1ae7;
    DAT_00e221 = DAT_0f1ae7;
    DAT_00e222 = DAT_0f1ab3;
    goto LAB_0c2d32;
  }
  knk_adc_sample_read();
  knk_load_enable_chk();
  if (v_knk_cyl_idx == DAT_0f1abe) {
    uVar3 = v_rpm_u8;
    uVar3 = lib_map1d_u8_x8(0x71f0,uVar3);
    DAT_00e207 = uVar3;
    uVar6 = v_knk_ch2_diag_filt;
    sVar5 = v_adc_knk_int;
    uVar7 = lib_lerp_u16(uVar6,sVar5 << 6,(ushort)DAT_0f1ae8 << 8);
    v_knk_ch2_diag_filt = uVar7;
    uVar6 = v_adc_knk_int;
    uVar6 = lib_absdiff_u16(uVar6,uVar7 >> 6);
    v_knk_ch2_diag_diff = uVar6;
    bVar9 = v_ect;
    if (((DAT_0f1ac1 < bVar9) && (bVar9 = v_air_load_u8, DAT_0f1abf < bVar9)) &&
       (uVar7 = v_thr_misf_flags, (uVar7 & 0x1000) == 0)) {
      local_c = 0x10;
      uVar3 = v_rpm_u8;
      uVar4 = lib_map1d_u16_x8(0x7220,uVar3);
      uVar7 = v_knk_ch2_diag_diff;
      uVar10 = v_knk_ch2_diag_diff;
      if (uVar4 == uVar10 || uVar4 < uVar7) {
        cVar8 = DAT_00e220;
        if (cVar8 != -1) {
          DAT_00e220 = cVar8 + '\x01';
        }
        DAT_00e223 = DAT_0f1ae7;
      }
      else {
        local_c = 0x11;
        uVar7 = v_knk_flags_b;
        if ((uVar7 & 4) == 0) {
          cVar8 = DAT_00e223;
          if (cVar8 == '\0') {
            DAT_00e223 = DAT_0f1ae7;
            local_c = 0x71;
            DAT_00e220 = 0;
          }
        }
        else {
          DAT_00e223 = DAT_0f1ae7;
        }
      }
      uVar7 = v_knk_flags_b;
      if (((uVar7 & 4) == 0) || (cVar8 = DAT_00e220, cVar8 == '\0')) {
        uVar7 = PSW;
        uVar10 = PSW;
        PSW = uVar10 & 0xffbf | ((uVar7 & 8) >> 3 ^ 1) << 6;
        uVar7 = PSW;
        if ((uVar7 & 0x40) == 0) goto LAB_0c271a;
        DAT_00e221 = DAT_0f1ae7;
        DAT_00e220 = 0;
      }
      else {
LAB_0c271a:
        cVar8 = DAT_00e221;
        if (cVar8 == '\0') {
          bVar2 = DAT_00e220;
          bVar9 = DAT_00e207;
          if (bVar9 <= bVar2) {
            local_c = local_c | 0xa0;
          }
          DAT_00e220 = 0;
          DAT_00e221 = DAT_0f1ae7;
        }
      }
      bVar9 = v_rpm_u8;
      if ((DAT_0f1ac0 < bVar9) && (uVar7 = v_thr_misf_flags, (uVar7 & 0x800) == 0)) {
        uVar6 = 0x10;
        uVar7 = v_adc_knk_int;
        if (uVar7 < c_knk_diag_adc_min) {
          uVar6 = 0x11;
          uVar7 = v_knk_flags_b;
          if ((uVar7 & 2) == 0) {
            cVar8 = DAT_00e224;
            if (cVar8 == '\0') {
              uVar6 = 0x71;
              DAT_00e224 = DAT_0f1ab3;
            }
          }
          else {
            DAT_00e224 = DAT_0f1ab3;
          }
        }
        else {
          uVar7 = v_knk_flags_b;
          if ((uVar7 & 2) == 0) {
            uVar7 = PSW;
            uVar10 = PSW;
            PSW = uVar10 & 0xffbf | ((uVar7 & 8) >> 3 ^ 1) << 6;
            uVar7 = PSW;
            if ((uVar7 & 0x40) != 0) {
              DAT_00e224 = DAT_0f1ab3;
              goto LAB_0c27f8;
            }
          }
          cVar8 = DAT_00e224;
          if (cVar8 == '\0') {
            uVar6 = 0xb0;
            DAT_00e224 = DAT_0f1ab3;
          }
        }
      }
      else {
        uVar6 = 0;
        DAT_00e224 = DAT_0f1ab3;
      }
    }
    else {
      uVar6 = 0;
      DAT_00e224 = DAT_0f1ab3;
      local_c = 0;
      DAT_00e223 = DAT_0f1ae7;
      DAT_00e221 = DAT_0f1ae7;
      DAT_00e220 = 0;
    }
LAB_0c27f8:
    obd_fault_report_imm(0x1d,uVar6,1);
    uVar6 = v_knk_flags_b;
    uVar10 = PSW;
    uVar7 = v_knk_flags_b;
    v_knk_flags_b = uVar7 & 0xfffd | ((uVar10 & 0x40) >> 6) << 1;
    obd_fault_report_imm(0x1f,local_c,1);
    uVar10 = PSW;
    uVar7 = v_knk_flags_b;
    v_knk_flags_b = uVar7 & 0xfffb | ((uVar10 & 0x40) >> 6) << 2;
    uVar7 = v_eng_state_flags;
    if ((uVar7 & 0x100) == 0) {
      local_a = 0x10;
      uVar7 = DAT_00fd94;
      if ((uVar7 & 4) == 0) {
        uVar7 = v_knk_flags_a;
        if ((uVar7 & 1) == 0) {
          uVar7 = PSW;
          uVar10 = PSW;
          PSW = uVar10 & 0xffbf | ((uVar7 & 8) >> 3 ^ 1) << 6;
          uVar7 = PSW;
          if ((uVar7 & 0x40) != 0) {
            DAT_00e222 = DAT_0f1ab3;
            goto LAB_0c28a2;
          }
        }
        cVar8 = DAT_00e222;
        if (cVar8 == '\0') {
          local_a = 0xb0;
          DAT_00e222 = DAT_0f1ab3;
        }
      }
      else {
        local_a = 0x11;
        uVar7 = v_knk_flags_a;
        if ((uVar7 & 1) == 0) {
          cVar8 = DAT_00e222;
          if (cVar8 == '\0') {
            local_a = 0x71;
            DAT_00e222 = DAT_0f1ab3;
          }
        }
        else {
          DAT_00e222 = DAT_0f1ab3;
        }
      }
    }
    else {
      local_a = 0;
      DAT_00e222 = DAT_0f1ab3;
    }
LAB_0c28a2:
    obd_fault_report_imm(0x20,local_a,1);
    uVar10 = PSW;
    uVar7 = v_knk_flags_a;
    v_knk_flags_a = uVar7 & 0xfffe | (uVar10 & 0x40) >> 6;
    uVar7 = v_knk_flags_b;
    if (((uVar7 & 2) == 0) && (uVar7 = v_knk_flags_b, (uVar7 & 4) == 0)) {
      uVar7 = PSW;
      PSW = uVar7 & 0xffbf;
    }
    else {
      uVar7 = PSW;
      PSW = uVar7 | 0x40;
    }
    uVar10 = PSW;
    uVar7 = v_knk_flags_a;
    v_knk_flags_a = uVar7 & 0xfffb | ((uVar10 & 0x40) >> 6) << 2;
    uVar7 = v_knk_flags_a;
    if (((uVar7 & 4) == 0) && (uVar7 = v_knk_flags_a, (uVar7 & 1) == 0)) {
      uVar7 = PSW;
      PSW = uVar7 & 0xffbf;
    }
    else {
      uVar7 = PSW;
      PSW = uVar7 | 0x40;
    }
    uVar10 = PSW;
    uVar7 = v_knk_flags_a;
    v_knk_flags_a = uVar7 & 0xfffd | ((uVar10 & 0x40) >> 6) << 1;
    uVar7 = PSW;
    uVar10 = PSW;
    PSW = uVar10 & 0xffbf | ((uVar7 & 8) >> 3 ^ 1) << 6;
    uVar7 = PSW;
    if ((uVar7 & 0x40) == 0) {
      uVar7 = PSW;
      uVar10 = PSW;
      PSW = uVar10 & 0xffbf | ((uVar7 & 8) >> 3 ^ 1) << 6;
      uVar7 = PSW;
      if ((uVar7 & 0x40) != 0) goto LAB_0c290c;
      uVar7 = PSW;
      uVar10 = PSW;
      PSW = uVar10 & 0xffbf | ((uVar7 & 8) >> 3 ^ 1) << 6;
      uVar7 = PSW;
      if ((uVar7 & 0x40) != 0) goto LAB_0c290c;
      uVar7 = v_knk_flags_b;
      v_knk_flags_b = uVar7 | 1;
    }
    else {
LAB_0c290c:
      uVar7 = v_knk_flags_b;
      v_knk_flags_b = uVar7 & 0xfffe;
    }
    sVar5 = DAT_00f7da;
    if (sVar5 == 0) {
      DAT_00f7da = 0x32;
    }
  }
  cVar8 = v_knk_init_skip;
  if (cVar8 == '\0') {
    uVar7 = v_knk_flags_a;
    if ((((uVar7 & 2) == 0) && (uVar7 = v_sys_cfg_flags, (uVar7 & 0x80) == 0)) &&
       (uVar7 = v_mon_flags_fd2c, (uVar7 & 0x40) == 0)) {
      uVar3 = v_air_load_u8;
      lib_axis_set_a_u8(0x109f,0x3d,uVar3);
      uVar3 = v_rpm_u8;
      lib_axis_set_b_u8(0x12fa,0x3d,uVar3);
      if (v_knk_cyl_idx == 0) {
        uVar3 = lib_split2d_u8(0x242c,0x3e);
        sVar5 = lib_sub_sat_u16((&v_knk_int_cyl)[v_knk_cyl_idx],uVar3);
        uVar6 = lib_add_sat_u16((&v_knk_noise_floor)[v_knk_cyl_idx],1);
        uVar7 = lib_split2d_u8(0x236c,0x3e);
        iVar1 = (uint)(uVar7 * 0x100 + (uVar7 & 0xff)) * (uint)(ushort)(sVar5 * 0x101);
        uVar6 = lib_div_u32_u16_rnd_sat((short)iVar1,(short)((uint)iVar1 >> 0x10),uVar6);
        v_knk_excess_ratio = uVar6;
      }
      else if (v_knk_cyl_idx == 1) {
        uVar3 = lib_split2d_u8(0x245c,0x3e);
        sVar5 = lib_sub_sat_u16((&v_knk_int_cyl)[v_knk_cyl_idx],uVar3);
        uVar6 = lib_add_sat_u16((&v_knk_noise_floor)[v_knk_cyl_idx],1);
        uVar7 = lib_split2d_u8(0x239c,0x3e);
        iVar1 = (uint)(uVar7 * 0x100 + (uVar7 & 0xff)) * (uint)(ushort)(sVar5 * 0x101);
        uVar6 = lib_div_u32_u16_rnd_sat((short)iVar1,(short)((uint)iVar1 >> 0x10),uVar6);
        v_knk_excess_ratio = uVar6;
      }
      else if (v_knk_cyl_idx == 2) {
        uVar3 = lib_split2d_u8(0x248c,0x3e);
        sVar5 = lib_sub_sat_u16((&v_knk_int_cyl)[v_knk_cyl_idx],uVar3);
        uVar6 = lib_add_sat_u16((&v_knk_noise_floor)[v_knk_cyl_idx],1);
        uVar7 = lib_split2d_u8(0x23cc,0x3e);
        iVar1 = (uint)(uVar7 * 0x100 + (uVar7 & 0xff)) * (uint)(ushort)(sVar5 * 0x101);
        uVar6 = lib_div_u32_u16_rnd_sat((short)iVar1,(short)((uint)iVar1 >> 0x10),uVar6);
        v_knk_excess_ratio = uVar6;
      }
      else if (v_knk_cyl_idx == 3) {
        uVar3 = lib_split2d_u8(0x24bc,0x3e);
        sVar5 = lib_sub_sat_u16((&v_knk_int_cyl)[v_knk_cyl_idx],uVar3);
        uVar6 = lib_add_sat_u16((&v_knk_noise_floor)[v_knk_cyl_idx],1);
        uVar7 = lib_split2d_u8(0x23fc,0x3e);
        iVar1 = (uint)(uVar7 * 0x100 + (uVar7 & 0xff)) * (uint)(ushort)(sVar5 * 0x101);
        uVar6 = lib_div_u32_u16_rnd_sat((short)iVar1,(short)((uint)iVar1 >> 0x10),uVar6);
        v_knk_excess_ratio = uVar6;
      }
      else {
        uVar3 = lib_split2d_u8(0x242c,0x3e);
        sVar5 = lib_sub_sat_u16((&v_knk_int_cyl)[v_knk_cyl_idx],uVar3);
        uVar6 = lib_add_sat_u16((&v_knk_noise_floor)[v_knk_cyl_idx],1);
        uVar7 = lib_split2d_u8(0x236c,0x3e);
        iVar1 = (uint)(uVar7 * 0x100 + (uVar7 & 0xff)) * (uint)(ushort)(sVar5 * 0x101);
        uVar6 = lib_div_u32_u16_rnd_sat((short)iVar1,(short)((uint)iVar1 >> 0x10),uVar6);
        v_knk_excess_ratio = uVar6;
      }
      uVar7 = v_eng_state_flags;
      uVar10 = c_knk_det_thr_fl;
      if ((uVar7 & 0x4000) == 0) {
        uVar10 = c_knk_det_thr_pl;
      }
      uVar7 = v_knk_excess_ratio;
      if ((uVar10 < uVar7) &&
         ((((uVar7 = DAT_00fd72, (uVar7 & 0x100) == 0 && (bVar9 = v_ect, DAT_0f1ac2 < bVar9)) ||
           ((uVar7 = DAT_00fd72, (uVar7 & 0x100) != 0 && (bVar9 = v_ect, DAT_0f1ac3 < bVar9)))) &&
          (uVar7 = v_mon_flags_fd2c, (uVar7 & 0x2000) == 0)))) {
        uVar7 = v_knk_flags_b;
        v_knk_flags_b = uVar7 | 8;
      }
      else {
        uVar7 = v_knk_flags_b;
        v_knk_flags_b = uVar7 & 0xfff7;
      }
      uVar7 = v_knk_excess_ratio;
      if ((*(ushort *)((uint3)((ushort)v_knk_cyl_idx * 2 + 0x19dc) + 0xf4000) < uVar7) &&
         (uVar7 = v_mon_flags_fd2c, (uVar7 & 0x2000) == 0)) {
        uVar7 = v_knk_flags_b;
        v_knk_flags_b = uVar7 | 0x10;
        DAT_00e225 = DAT_0f1abc;
      }
      else {
        uVar7 = v_knk_flags_b;
        v_knk_flags_b = uVar7 & 0xffef;
        cVar8 = DAT_00e225;
        if (cVar8 != '\0') {
          DAT_00e225 = cVar8 + -1;
        }
      }
      knk_bg_ref_update_ch2();
      knk_gain_err_calc_ch2();
      knk_retard_adapt_ch2();
      knk_trans_and_final_retard();
    }
    else {
      uVar7 = v_knk_flags_b;
      v_knk_flags_b = uVar7 & 0xfff7;
      uVar7 = v_knk_flags_b;
      v_knk_flags_b = uVar7 & 0xfffe;
      uVar7 = v_knk_flags_a;
      v_knk_flags_a = uVar7 & 0xbfff;
      v_knk_gain_adapt_err = 0;
      uVar7 = v_knk_flags_a;
      if ((uVar7 & 0x2000) == 0) {
        cVar8 = '\0';
      }
      else {
        bVar9 = v_ect;
        if (DAT_0f1ac1 < bVar9) {
          bVar9 = c_knk_fault_ret;
          if (0x7f < c_knk_fault_ret) {
            bVar9 = 0x7f;
          }
          cVar8 = -bVar9;
        }
        else {
          cVar8 = '\0';
        }
      }
      uVar7 = 0;
      do {
        if (uVar7 == 0) {
          uVar10 = v_knk_flags_a;
          if ((uVar10 & 8) != 0) {
            v_knk_int_cyl = DAT_0f1ac8;
            v_knk_noise_floor = (ushort)DAT_0f1ac8 * 0x101;
            v_knk_final_ret = cVar8;
          }
        }
        else if (uVar7 == 1) {
          uVar10 = v_knk_flags_a;
          if ((uVar10 & 0x10) != 0) {
            DAT_00e200 = DAT_0f1ac8;
            DAT_00ce06 = (ushort)DAT_0f1ac8 * 0x101;
            DAT_00e1fb = cVar8;
          }
        }
        else if (uVar7 == 2) {
          uVar10 = v_knk_flags_a;
          if ((uVar10 & 0x20) != 0) {
            UNK_00e201 = DAT_0f1ac8;
            Ram00ce08 = (ushort)DAT_0f1ac8 * 0x101;
            DAT_00e1fc = cVar8;
          }
        }
        else if ((uVar7 == 3) && (uVar10 = v_knk_flags_a, (uVar10 & 0x40) != 0)) {
          UNK_00e202 = DAT_0f1ac8;
          Ram00ce0a = (ushort)DAT_0f1ac8 * 0x101;
          DAT_00e1fd = cVar8;
        }
        uVar7 = uVar7 + 1;
      } while (uVar7 < 4);
    }
  }
  else {
    cVar8 = v_knk_init_skip;
    v_knk_init_skip = cVar8 + -1;
    (&v_knk_noise_floor)[v_knk_cyl_idx] = (ushort)(byte)(&v_knk_int_cyl)[v_knk_cyl_idx] * 0x101;
    v_knk_excess_ratio = 0;
    uVar7 = v_knk_flags_a;
    v_knk_flags_a = uVar7 & 0xbfff;
    v_knk_gain_adapt_err = 0;
    (&UNK_00e20d)[v_knk_cyl_idx] = DAT_0f1aa5;
  }
LAB_0c2d32:
  knk_ic_cfg_bank2();
  return;
}


/* ---- disassembly ----
0c261c  mov [-r0],r9
0c261e  mov [-r0],r8
0c2620  mov [-r0],r7
0c2622  mov [-r0],r6
0c2624  sub r0,#0x4
0c2626  jb 0xfd30.0xf,0x0c262e
0c262a  jmpa cc_UC,0x0c2cf2
0c262e  LAB_0c262e: calla cc_UC,0x0c1dfe
0c2632  calla cc_UC,0x0c1e0e
0c2636  movb RL4,0xf429
0c263a  cmpb RL4,0x1abe
0c263e  jmpa cc_NE,0x0c2922
0c2642  mov r12,#0x71f0
0c2646  movbz r13,0xe2c0
0c264a  calls 0x0979ca
0c264e  movb 0xe207,RL4
0c2652  mov r12,0xce20
0c2656  mov r13,0xf908
0c265a  shl r13,#0x6
0c265c  movbz r14,0x1ae8
0c2660  shl r14,#0x8
0c2662  calls 0x098580
0c2666  mov 0xce20,r4
0c266a  mov r12,0xf908
0c266e  mov r13,r4
0c2670  shr r13,#0x6
0c2672  calls 0x099070
0c2676  mov 0xce22,r4
0c267a  movb RL4,0xe30e
0c267e  cmpb RL4,0x1ac1
0c2682  jmpa cc_ULE,0x0c27d6
0c2686  movb RL5,0xe254
0c268a  cmpb RL5,0x1abf
0c268e  jmpa cc_ULE,0x0c27d6
0c2692  jnb 0xfd0e.0xc,0x0c269a
0c2696  jmpa cc_UC,0x0c27d6
0c269a  LAB_0c269a: mov r4,#0x10
0c269e  mov [r0],r4
0c26a0  mov r12,#0x7220
0c26a4  movbz r13,0xe2c0
0c26a8  calls 0x09808a
0c26ac  cmp r4,0xce22
0c26b0  jmpr cc_ULE,0x0c26e2
0c26b2  mov r4,#0x11
0c26b6  mov [r0],r4
0c26b8  jb 0xfd48.0x2,0x0c26d8
0c26bc  movb RL4,0xe223
0c26c0  cmpb RL4,#0x0
0c26c2  jmpr cc_NE,0x0c26fa
0c26c4  movb RL5,0x1ae7
0c26c8  movb 0xe223,RL5
0c26cc  mov r4,#0x71
0c26d0  mov [r0],r4
0c26d2  movb 0xe220,0xff1c
0c26d6  jmpr cc_UC,0x0c26fa
0c26d8  LAB_0c26d8: movb RL4,0x1ae7
0c26dc  movb 0xe223,RL4
0c26e0  jmpr cc_UC,0x0c26fa
0c26e2  LAB_0c26e2: movb RL4,0xe220
0c26e6  cmpb RL4,#0xff
0c26ea  jmpr cc_NC,0x0c26f2
0c26ec  addb RL4,#0x1
0c26ee  movb 0xe220,RL4
0c26f2  LAB_0c26f2: movb RL4,0x1ae7
0c26f6  movb 0xe223,RL4
0c26fa  LAB_0c26fa: jnb 0xfd48.0x2,0x0c2706
0c26fe  movb RL4,0xe220
0c2702  cmpb RL4,#0x0
0c2704  jmpr cc_NE,0x0c271a
0c2706  LAB_0c2706: mov r4,0x6452
0c270a  mov r5,[r4]
0c270c  shr r5,#0x5
0c270e  and r5,#0x1
0c2710  cmp r5,#0x0
0c2712  bmovn 0xff10.0x6,0xff10.0x3
0c2716  jb 0xff10.0x6,0x0c2742
0c271a  LAB_0c271a: movb RL4,0xe221
0c271e  cmpb RL4,#0x0
0c2720  jmpr cc_NE,0x0c274e
0c2722  movb RL5,0xe220
0c2726  cmpb RL5,0xe207
0c272a  jmpr cc_C,0x0c2734
0c272c  mov r4,[r0]
0c272e  or r4,#0xa0
0c2732  mov [r0],r4
0c2734  LAB_0c2734: movb 0xe220,0xff1c
0c2738  movb RL4,0x1ae7
0c273c  movb 0xe221,RL4
0c2740  jmpr cc_UC,0x0c274e
0c2742  LAB_0c2742: movb RL4,0x1ae7
0c2746  movb 0xe221,RL4
0c274a  movb 0xe220,0xff1c
0c274e  LAB_0c274e: movb RL4,0xe2c0
0c2752  cmpb RL4,0x1ac0
0c2756  jmpr cc_ULE,0x0c27ca
0c2758  jb 0xfd0e.0xb,0x0c27ca
0c275c  mov r7,#0x10
0c2760  mov r4,0xf908
0c2764  cmp r4,0x1ab0
0c2768  jmpr cc_NC,0x0c2792
0c276a  mov r7,#0x11
0c276e  jb 0xfd48.0x1,0x0c2788
0c2772  movb RL4,0xe224
0c2776  cmpb RL4,#0x0
0c2778  jmpr cc_NE,0x0c27f8
0c277a  mov r7,#0x71
0c277e  movb RL5,0x1ab3
0c2782  movb 0xe224,RL5
0c2786  jmpr cc_UC,0x0c27f8
0c2788  LAB_0c2788: movb RL4,0x1ab3
0c278c  movb 0xe224,RL4
0c2790  jmpr cc_UC,0x0c27f8
0c2792  LAB_0c2792: jb 0xfd48.0x1,0x0c27aa
0c2796  mov r4,0x643e
0c279a  mov r5,[r4]
0c279c  shr r5,#0x5
0c279e  and r5,#0x1
0c27a0  cmp r5,#0x0
0c27a2  bmovn 0xff10.0x6,0xff10.0x3
0c27a6  jb 0xff10.0x6,0x0c27c0
0c27aa  LAB_0c27aa: movb RL4,0xe224
0c27ae  cmpb RL4,#0x0
0c27b0  jmpr cc_NE,0x0c27f8
0c27b2  mov r7,#0xb0
0c27b6  movb RL5,0x1ab3
0c27ba  movb 0xe224,RL5
0c27be  jmpr cc_UC,0x0c27f8
0c27c0  LAB_0c27c0: movb RL4,0x1ab3
0c27c4  movb 0xe224,RL4
0c27c8  jmpr cc_UC,0x0c27f8
0c27ca  LAB_0c27ca: mov r7,#0x0
0c27cc  movb RL4,0x1ab3
0c27d0  movb 0xe224,RL4
0c27d4  jmpr cc_UC,0x0c27f8
0c27d6  LAB_0c27d6: mov r7,#0x0
0c27d8  movb RL4,0x1ab3
0c27dc  movb 0xe224,RL4
0c27e0  mov r4,#0x0
0c27e2  mov [r0],r4
0c27e4  movb RL4,0x1ae7
0c27e8  movb 0xe223,RL4
0c27ec  movb RL5,0x1ae7
0c27f0  movb 0xe221,RL5
0c27f4  movb 0xe220,0xff1c
0c27f8  LAB_0c27f8: mov r12,#0x1d
0c27fc  mov r13,r7
0c27fe  mov r14,#0x1
0c2800  calls 0x0ae4fc
0c2804  bmov 0xfd48.0x1,0xff10.0x6
0c2808  mov r12,#0x1f
0c280c  mov r13,[r0]
0c280e  mov r14,#0x1
0c2810  calls 0x0ae4fc
0c2814  bmov 0xfd48.0x2,0xff10.0x6
0c2818  jb 0xfd30.0x8,0x0c2894
0c281c  mov r4,#0x10
0c2820  mov [r0+#0x2],r4
0c2824  jnb 0xfd94.0x2,0x0c2858
0c2828  mov r5,#0x11
0c282c  mov [r0+#0x2],r5
0c2830  jb 0xfd46.0x0,0x0c284e
0c2834  movb RL4,0xe222
0c2838  cmpb RL4,#0x0
0c283a  jmpr cc_NE,0x0c28a2
0c283c  mov r4,#0x71
0c2840  mov [r0+#0x2],r4
0c2844  movb RL4,0x1ab3
0c2848  movb 0xe222,RL4
0c284c  jmpr cc_UC,0x0c28a2
0c284e  LAB_0c284e: movb RL4,0x1ab3
0c2852  movb 0xe222,RL4
0c2856  jmpr cc_UC,0x0c28a2
0c2858  LAB_0c2858: jb 0xfd46.0x0,0x0c2870
0c285c  mov r4,0x645c
0c2860  mov r5,[r4]
0c2862  shr r5,#0x5
0c2864  and r5,#0x1
0c2866  cmp r5,#0x0
0c2868  bmovn 0xff10.0x6,0xff10.0x3
0c286c  jb 0xff10.0x6,0x0c288a
0c2870  LAB_0c2870: movb RL4,0xe222
0c2874  cmpb RL4,#0x0
0c2876  jmpr cc_NE,0x0c28a2
0c2878  mov r4,#0xb0
0c287c  mov [r0+#0x2],r4
0c2880  movb RL4,0x1ab3
0c2884  movb 0xe222,RL4
0c2888  jmpr cc_UC,0x0c28a2
0c288a  LAB_0c288a: movb RL4,0x1ab3
0c288e  movb 0xe222,RL4
0c2892  jmpr cc_UC,0x0c28a2
0c2894  LAB_0c2894: mov r4,#0x0
0c2896  mov [r0+#0x2],r4
0c289a  movb RL4,0x1ab3
0c289e  movb 0xe222,RL4
0c28a2  LAB_0c28a2: mov r12,#0x20
0c28a6  mov r13,[r0+#0x2]
0c28aa  mov r14,#0x1
0c28ac  calls 0x0ae4fc
0c28b0  bmov 0xfd46.0x0,0xff10.0x6
0c28b4  jb 0xfd48.0x1,0x0c28c0
0c28b8  jmpr cc_UC,0x0c28ba
0c28ba  LAB_0c28ba: jb 0xfd48.0x2,0x0c28c0
0c28be  jmpr cc_UC,0x0c28c4
0c28c0  LAB_0c28c0: bset 0xff10.0x6
0c28c2  jmpr cc_UC,0x0c28c6
0c28c4  LAB_0c28c4: bclr 0xff10.0x6
0c28c6  LAB_0c28c6: bmov 0xfd46.0x2,0xff10.0x6
0c28ca  jb 0xfd46.0x2,0x0c28d6
0c28ce  jmpr cc_UC,0x0c28d0
0c28d0  LAB_0c28d0: jb 0xfd46.0x0,0x0c28d6
0c28d4  jmpr cc_UC,0x0c28da
0c28d6  LAB_0c28d6: bset 0xff10.0x6
0c28d8  jmpr cc_UC,0x0c28dc
0c28da  LAB_0c28da: bclr 0xff10.0x6
0c28dc  LAB_0c28dc: bmov 0xfd46.0x1,0xff10.0x6
0c28e0  mov r4,#0x1
0c28e2  and r4,r7
0c28e4  cmp r4,#0x0
0c28e6  bmovn 0xff10.0x6,0xff10.0x3
0c28ea  jb 0xff10.0x6,0x0c290c
0c28ee  mov r4,[r0]
0c28f0  and r4,#0x1
0c28f2  cmp r4,#0x0
0c28f4  bmovn 0xff10.0x6,0xff10.0x3
0c28f8  jb 0xff10.0x6,0x0c290c
0c28fc  mov r4,[r0+#0x2]
0c2900  and r4,#0x1
0c2902  cmp r4,#0x0
0c2904  bmovn 0xff10.0x6,0xff10.0x3
0c2908  jnb 0xff10.0x6,0x0c2910
0c290c  LAB_0c290c: bclr 0xfd48.0x0
0c290e  jmpr cc_UC,0x0c2912
0c2910  LAB_0c2910: bset 0xfd48.0x0
0c2912  LAB_0c2912: mov r4,0xf7da
0c2916  cmp r4,#0x0
0c2918  jmpr cc_NE,0x0c2922
0c291a  mov r5,#0x32
0c291e  mov 0xf7da,r5
0c2922  LAB_0c2922: movb RL4,0xe205
0c2926  cmpb RL4,#0x0
0c2928  jmpa cc_NE,0x0c2cbc
0c292c  jnb 0xfd46.0x1,0x0c2934
0c2930  jmpa cc_UC,0x0c2bda
0c2934  LAB_0c2934: jnb 0xfdf4.0x7,0x0c293c
0c2938  jmpa cc_UC,0x0c2bda
0c293c  LAB_0c293c: jnb 0xfd2c.0x6,0x0c2944
0c2940  jmpa cc_UC,0x0c2bda
0c2944  LAB_0c2944: mov r12,#0x109f
0c2948  mov r13,#0x3d
0c294c  movbz r14,0xe254
0c2950  calls 0x0973ea
0c2954  mov r12,#0x12fa
0c2958  mov r13,#0x3d
0c295c  movbz r14,0xe2c0
0c2960  calls 0x09738c
0c2964  movb RL4,0xf429
0c2968  cmpb RL4,#0x0
0c296a  jmpr cc_EQ,0x0c297e
0c296c  cmpb RL4,#0x1
0c296e  jmpr cc_EQ,0x0c29de
0c2970  cmpb RL4,#0x2
0c2972  jmpr cc_EQ,0x0c2a3e
0c2974  cmpb RL4,#0x3
0c2976  jmpa cc_EQ,0x0c2a9c
0c297a  jmpa cc_UC,0x0c2afa
0c297e  LAB_0c297e: mov r12,#0x242c
0c2982  mov r13,#0x3e
0c2986  calls 0x097624
0c298a  movbz r13,RL4
0c298c  movbz r4,0xf429
0c2990  movb RL5,[r4+#0xe1ff]
0c2994  movbz r12,RL5
0c2996  calls 0x09909e
0c299a  mov r9,r4
0c299c  shl r9,#0x8
0c299e  add r9,r4
0c29a0  movbz r4,0xf429
0c29a4  shl r4,#0x1
0c29a6  mov r12,[r4+#0xce04]
0c29aa  mov r13,#0x1
0c29ac  calls 0x09854e
0c29b0  mov r8,r4
0c29b2  mov r12,#0x236c
0c29b6  mov r13,#0x3e
0c29ba  calls 0x097624
0c29be  movbz r4,RL4
0c29c0  mov r12,r4
0c29c2  shl r12,#0x8
0c29c4  add r12,r4
0c29c6  mulu r12,r9
0c29c8  mov r13,0xfe0c
0c29cc  mov r12,0xfe0e
0c29d0  mov r14,r8
0c29d2  calls 0x09888e
0c29d6  mov 0xcdfc,r4
0c29da  jmpa cc_UC,0x0c2b56
0c29de  LAB_0c29de: mov r12,#0x245c
0c29e2  mov r13,#0x3e
0c29e6  calls 0x097624
0c29ea  movbz r13,RL4
0c29ec  movbz r4,0xf429
0c29f0  movb RL5,[r4+#0xe1ff]
0c29f4  movbz r12,RL5
0c29f6  calls 0x09909e
0c29fa  mov r9,r4
0c29fc  shl r9,#0x8
0c29fe  add r9,r4
0c2a00  movbz r4,0xf429
0c2a04  shl r4,#0x1
0c2a06  mov r12,[r4+#0xce04]
0c2a0a  mov r13,#0x1
0c2a0c  calls 0x09854e
0c2a10  mov r8,r4
0c2a12  mov r12,#0x239c
0c2a16  mov r13,#0x3e
0c2a1a  calls 0x097624
0c2a1e  movbz r4,RL4
0c2a20  mov r12,r4
0c2a22  shl r12,#0x8
0c2a24  add r12,r4
0c2a26  mulu r12,r9
0c2a28  mov r13,0xfe0c
0c2a2c  mov r12,0xfe0e
0c2a30  mov r14,r8
0c2a32  calls 0x09888e
0c2a36  mov 0xcdfc,r4
0c2a3a  jmpa cc_UC,0x0c2b56
0c2a3e  LAB_0c2a3e: mov r12,#0x248c
0c2a42  mov r13,#0x3e
0c2a46  calls 0x097624
0c2a4a  movbz r13,RL4
0c2a4c  movbz r4,0xf429
0c2a50  movb RL5,[r4+#0xe1ff]
0c2a54  movbz r12,RL5
0c2a56  calls 0x09909e
0c2a5a  mov r9,r4
0c2a5c  shl r9,#0x8
0c2a5e  add r9,r4
0c2a60  movbz r4,0xf429
0c2a64  shl r4,#0x1
0c2a66  mov r12,[r4+#0xce04]
0c2a6a  mov r13,#0x1
0c2a6c  calls 0x09854e
0c2a70  mov r8,r4
0c2a72  mov r12,#0x23cc
0c2a76  mov r13,#0x3e
0c2a7a  calls 0x097624
0c2a7e  movbz r4,RL4
0c2a80  mov r12,r4
0c2a82  shl r12,#0x8
0c2a84  add r12,r4
0c2a86  mulu r12,r9
0c2a88  mov r13,0xfe0c
0c2a8c  mov r12,0xfe0e
0c2a90  mov r14,r8
0c2a92  calls 0x09888e
0c2a96  mov 0xcdfc,r4
0c2a9a  jmpr cc_UC,0x0c2b56
0c2a9c  LAB_0c2a9c: mov r12,#0x24bc
0c2aa0  mov r13,#0x3e
0c2aa4  calls 0x097624
0c2aa8  movbz r13,RL4
0c2aaa  movbz r4,0xf429
0c2aae  movb RL5,[r4+#0xe1ff]
0c2ab2  movbz r12,RL5
0c2ab4  calls 0x09909e
0c2ab8  mov r9,r4
0c2aba  shl r9,#0x8
0c2abc  add r9,r4
0c2abe  movbz r4,0xf429
0c2ac2  shl r4,#0x1
0c2ac4  mov r12,[r4+#0xce04]
0c2ac8  mov r13,#0x1
0c2aca  calls 0x09854e
0c2ace  mov r8,r4
0c2ad0  mov r12,#0x23fc
0c2ad4  mov r13,#0x3e
0c2ad8  calls 0x097624
0c2adc  movbz r4,RL4
0c2ade  mov r12,r4
0c2ae0  shl r12,#0x8
0c2ae2  add r12,r4
0c2ae4  mulu r12,r9
0c2ae6  mov r13,0xfe0c
0c2aea  mov r12,0xfe0e
0c2aee  mov r14,r8
0c2af0  calls 0x09888e
0c2af4  mov 0xcdfc,r4
0c2af8  jmpr cc_UC,0x0c2b56
0c2afa  LAB_0c2afa: mov r12,#0x242c
0c2afe  mov r13,#0x3e
0c2b02  calls 0x097624
0c2b06  movbz r13,RL4
0c2b08  movbz r4,0xf429
0c2b0c  movb RL5,[r4+#0xe1ff]
0c2b10  movbz r12,RL5
0c2b12  calls 0x09909e
0c2b16  mov r9,r4
0c2b18  shl r9,#0x8
0c2b1a  add r9,r4
0c2b1c  movbz r4,0xf429
0c2b20  shl r4,#0x1
0c2b22  mov r12,[r4+#0xce04]
0c2b26  mov r13,#0x1
0c2b28  calls 0x09854e
0c2b2c  mov r8,r4
0c2b2e  mov r12,#0x236c
0c2b32  mov r13,#0x3e
0c2b36  calls 0x097624
0c2b3a  movbz r4,RL4
0c2b3c  mov r12,r4
0c2b3e  shl r12,#0x8
0c2b40  add r12,r4
0c2b42  mulu r12,r9
0c2b44  mov r13,0xfe0c
0c2b48  mov r12,0xfe0e
0c2b4c  mov r14,r8
0c2b4e  calls 0x09888e
0c2b52  mov 0xcdfc,r4
0c2b56  LAB_0c2b56: jnb 0xfd30.0xe,0x0c2b60
0c2b5a  mov r9,0x1ac4
0c2b5e  jmpr cc_UC,0x0c2b64
0c2b60  LAB_0c2b60: mov r9,0x1ac6
0c2b64  LAB_0c2b64: cmp r9,0xcdfc
0c2b68  jmpr cc_NC,0x0c2b8e
0c2b6a  jb 0xfd72.0x8,0x0c2b78
0c2b6e  movb RL4,0xe30e
0c2b72  cmpb RL4,0x1ac2
0c2b76  jmpr cc_UGT,0x0c2b86
0c2b78  LAB_0c2b78: jnb 0xfd72.0x8,0x0c2b8e
0c2b7c  movb RL4,0xe30e
0c2b80  cmpb RL4,0x1ac3
0c2b84  jmpr cc_ULE,0x0c2b8e
0c2b86  LAB_0c2b86: jb 0xfd2c.0xd,0x0c2b8e
0c2b8a  bset 0xfd48.0x3
0c2b8c  jmpr cc_UC,0x0c2b90
0c2b8e  LAB_0c2b8e: bclr 0xfd48.0x3
0c2b90  LAB_0c2b90: movbz r4,0xf429
0c2b94  shl r4,#0x1
0c2b96  extp 0x3d, #0x2
0c2b9a  mov r9,[r4+#0x19dc]
0c2b9e  nop
0c2ba0  cmp r9,0xcdfc
0c2ba4  jmpr cc_NC,0x0c2bb6
0c2ba6  jb 0xfd2c.0xd,0x0c2bb6
0c2baa  bset 0xfd48.0x4
0c2bac  movb RL4,0x1abc
0c2bb0  movb 0xe225,RL4
0c2bb4  jmpr cc_UC,0x0c2bc6
0c2bb6  LAB_0c2bb6: bclr 0xfd48.0x4
0c2bb8  movb RL4,0xe225
0c2bbc  cmpb RL4,#0x0
0c2bbe  jmpr cc_EQ,0x0c2bc6
0c2bc0  subb RL4,#0x1
0c2bc2  movb 0xe225,RL4
0c2bc6  LAB_0c2bc6: calla cc_UC,0x0c2d42
0c2bca  calla cc_UC,0x0c2dc4
0c2bce  calla cc_UC,0x0c2e72
0c2bd2  calla cc_UC,0x0c1e72
0c2bd6  jmpa cc_UC,0x0c2d32
0c2bda  LAB_0c2bda: bclr 0xfd48.0x3
0c2bdc  bclr 0xfd48.0x0
0c2bde  bclr 0xfd46.0xe
0c2be0  mov 0xcdf8,0xff1c
0c2be4  jb 0xfd46.0xd,0x0c2bec
0c2be8  movb RL6,#0x0
0c2bea  jmpr cc_UC,0x0c2c12
0c2bec  LAB_0c2bec: movb RL4,0xe30e
0c2bf0  cmpb RL4,0x1ac1
0c2bf4  jmpr cc_ULE,0x0c2c10
0c2bf6  movb RL5,0x1ab9
0c2bfa  cmpb RL5,#0x7f
0c2bfe  jmpr cc_ULE,0x0c2c08
0c2c00  jmpr cc_UC,0x0c2c02
0c2c02  LAB_0c2c02: movb RL6,#0x7f
0c2c06  jmpr cc_UC,0x0c2c0c
0c2c08  LAB_0c2c08: movb RL6,0x1ab9
0c2c0c  LAB_0c2c0c: negb RL6
0c2c0e  jmpr cc_UC,0x0c2c12
0c2c10  LAB_0c2c10: movb RL6,#0x0
0c2c12  LAB_0c2c12: mov r9,#0x0
0c2c14  LAB_0c2c14: cmp r9,#0x0
0c2c16  jmpr cc_EQ,0x0c2c26
0c2c18  cmp r9,#0x1
0c2c1a  jmpr cc_EQ,0x0c2c4a
0c2c1c  cmp r9,#0x2
0c2c1e  jmpr cc_EQ,0x0c2c6e
0c2c20  cmp r9,#0x3
0c2c22  jmpr cc_EQ,0x0c2c92
0c2c24  jmpr cc_UC,0x0c2cb4
0c2c26  LAB_0c2c26: jnb 0xfd46.0x3,0x0c2cb4
0c2c2a  movb RL4,0x1ac8
0c2c2e  movb [r9+#0xe1ff],RL4
0c2c32  movbz r4,0x1ac8
0c2c36  mov r5,r4
0c2c38  shl r5,#0x8
0c2c3a  add r5,r4
0c2c3c  mov r4,r9
0c2c3e  shl r4,#0x1
0c2c40  mov [r4+#0xce04],r5
0c2c44  movb [r9+#0xe1fa],RL6
0c2c48  jmpr cc_UC,0x0c2cb4
0c2c4a  LAB_0c2c4a: jnb 0xfd46.0x4,0x0c2cb4
0c2c4e  movb RL4,0x1ac8
0c2c52  movb [r9+#0xe1ff],RL4
0c2c56  movbz r4,0x1ac8
0c2c5a  mov r5,r4
0c2c5c  shl r5,#0x8
0c2c5e  add r5,r4
0c2c60  mov r4,r9
0c2c62  shl r4,#0x1
0c2c64  mov [r4+#0xce04],r5
0c2c68  movb [r9+#0xe1fa],RL6
0c2c6c  jmpr cc_UC,0x0c2cb4
0c2c6e  LAB_0c2c6e: jnb 0xfd46.0x5,0x0c2cb4
0c2c72  movb RL4,0x1ac8
0c2c76  movb [r9+#0xe1ff],RL4
0c2c7a  movbz r4,0x1ac8
0c2c7e  mov r5,r4
0c2c80  shl r5,#0x8
0c2c82  add r5,r4
0c2c84  mov r4,r9
0c2c86  shl r4,#0x1
0c2c88  mov [r4+#0xce04],r5
0c2c8c  movb [r9+#0xe1fa],RL6
0c2c90  jmpr cc_UC,0x0c2cb4
0c2c92  LAB_0c2c92: jnb 0xfd46.0x6,0x0c2cb4
0c2c96  movb RL4,0x1ac8
0c2c9a  movb [r9+#0xe1ff],RL4
0c2c9e  movbz r4,0x1ac8
0c2ca2  mov r5,r4
0c2ca4  shl r5,#0x8
0c2ca6  add r5,r4
0c2ca8  mov r4,r9
0c2caa  shl r4,#0x1
0c2cac  mov [r4+#0xce04],r5
0c2cb0  movb [r9+#0xe1fa],RL6
0c2cb4  LAB_0c2cb4: add r9,#0x1
0c2cb6  cmp r9,#0x4
0c2cb8  jmpr cc_C,0x0c2c14
0c2cba  jmpr cc_UC,0x0c2d32
0c2cbc  LAB_0c2cbc: addb 0xe205,0xff1e
0c2cc0  movbz r4,0xf429
0c2cc4  movb RL5,[r4+#0xe1ff]
0c2cc8  movbz r4,RL5
0c2cca  mov r5,r4
0c2ccc  shl r5,#0x8
0c2cce  add r5,r4
0c2cd0  movbz r4,0xf429
0c2cd4  shl r4,#0x1
0c2cd6  mov [r4+#0xce04],r5
0c2cda  mov 0xcdfc,0xff1c
0c2cde  bclr 0xfd46.0xe
0c2ce0  mov 0xcdf8,0xff1c
0c2ce4  movb RL4,0x1aa5
0c2ce8  movbz r5,0xf429
0c2cec  movb [r5+#0xe20d],RL4
0c2cf0  jmpr cc_UC,0x0c2d32
0c2cf2  LAB_0c2cf2: movb RL4,#0x4
0c2cf4  movb 0xe205,RL4
0c2cf8  bclr 0xfd46.0xe
0c2cfa  mov 0xcdf8,0xff1c
0c2cfe  movb RL5,0xf429
0c2d02  cmpb RL5,0x1abe
0c2d06  jmpr cc_NE,0x0c2d12
0c2d08  mov r4,0xf908
0c2d0c  shl r4,#0x6
0c2d0e  mov 0xce20,r4
0c2d12  LAB_0c2d12: movb RL4,0x1ab3
0c2d16  movb 0xe224,RL4
0c2d1a  movb RL5,0x1ae7
0c2d1e  movb 0xe223,RL5
0c2d22  movb RL3,0x1ae7
0c2d26  movb 0xe221,RL3
0c2d2a  movb RL2,0x1ab3
0c2d2e  movb 0xe222,RL2
0c2d32  LAB_0c2d32: calls 0x0bfc72
0c2d36  add r0,#0x4
0c2d38  mov r6,[r0+]
0c2d3a  mov r7,[r0+]
0c2d3c  mov r8,[r0+]
0c2d3e  mov r9,[r0+]
0c2d40  ret
*/
