// knk_ctrl_bank1 @ 0c1556  (1830 bytes)

/* Main knock detection, sensor/IC diag (DTC ids 0x1C/0x1E/0x20 -> P0325, fallback -11.25 degCA),
   per-cyl ratio 0xCDFC, calls 0c2242/0c22c4/0c2372/0c1e72/0bfb52 */

void knk_ctrl_bank1(void)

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
    if (v_knk_cyl_idx == DAT_0f1abd) {
      sVar5 = v_adc_knk_int;
      v_knk_diag_int_filt = sVar5 << 6;
    }
    DAT_00e20b = DAT_0f1ab2;
    DAT_00e20a = DAT_0f1ae6;
    DAT_00e208 = DAT_0f1ae6;
    DAT_00e209 = DAT_0f1ab2;
    goto LAB_0c1c6c;
  }
  knk_adc_sample_read();
  knk_load_enable_chk();
  if (v_knk_cyl_idx == DAT_0f1abd) {
    uVar3 = v_rpm_u8;
    uVar3 = lib_map1d_u8_x8(0x71f0,uVar3);
    DAT_00e207 = uVar3;
    uVar6 = v_knk_diag_int_filt;
    sVar5 = v_adc_knk_int;
    uVar7 = lib_lerp_u16(uVar6,sVar5 << 6,(ushort)DAT_0f1ae8 << 8);
    v_knk_diag_int_filt = uVar7;
    uVar6 = v_adc_knk_int;
    uVar6 = lib_absdiff_u16(uVar6,uVar7 >> 6);
    v_knk_diag_int_diff = uVar6;
    bVar9 = v_ect;
    if (((DAT_0f1ac1 < bVar9) && (bVar9 = v_air_load_u8, DAT_0f1abf < bVar9)) &&
       (uVar7 = v_thr_misf_flags, (uVar7 & 0x1000) == 0)) {
      local_c = 0x10;
      uVar3 = v_rpm_u8;
      uVar4 = lib_map1d_u16_x8(0x71e8,uVar3);
      uVar7 = v_knk_diag_int_diff;
      uVar10 = v_knk_diag_int_diff;
      if (uVar4 == uVar10 || uVar4 < uVar7) {
        cVar8 = DAT_00e206;
        if (cVar8 != -1) {
          DAT_00e206 = cVar8 + '\x01';
        }
        DAT_00e20a = DAT_0f1ae6;
      }
      else {
        local_c = 0x11;
        uVar7 = v_knk_flags_a;
        if ((uVar7 & 0x400) == 0) {
          cVar8 = DAT_00e20a;
          if (cVar8 == '\0') {
            DAT_00e20a = DAT_0f1ae6;
            local_c = 0x71;
            DAT_00e206 = 0;
          }
        }
        else {
          DAT_00e20a = DAT_0f1ae6;
        }
      }
      uVar7 = v_knk_flags_a;
      if (((uVar7 & 0x400) == 0) || (cVar8 = DAT_00e206, cVar8 == '\0')) {
        uVar7 = PSW;
        uVar10 = PSW;
        PSW = uVar10 & 0xffbf | ((uVar7 & 8) >> 3 ^ 1) << 6;
        uVar7 = PSW;
        if ((uVar7 & 0x40) == 0) goto LAB_0c1654;
        DAT_00e208 = DAT_0f1ae6;
        DAT_00e206 = 0;
      }
      else {
LAB_0c1654:
        cVar8 = DAT_00e208;
        if (cVar8 == '\0') {
          bVar9 = DAT_00e206;
          bVar2 = DAT_00e207;
          if (bVar2 <= bVar9) {
            local_c = local_c | 0xa0;
          }
          DAT_00e206 = 0;
          DAT_00e208 = DAT_0f1ae6;
        }
      }
      bVar9 = v_rpm_u8;
      if ((DAT_0f1ac0 < bVar9) && (uVar7 = v_thr_misf_flags, (uVar7 & 0x800) == 0)) {
        uVar6 = 0x10;
        uVar7 = v_adc_knk_int;
        if (uVar7 < c_knk_diag_adc_min) {
          uVar6 = 0x11;
          uVar7 = v_knk_flags_a;
          if ((uVar7 & 0x200) == 0) {
            cVar8 = DAT_00e20b;
            if (cVar8 == '\0') {
              uVar6 = 0x71;
              DAT_00e20b = DAT_0f1ab2;
            }
          }
          else {
            DAT_00e20b = DAT_0f1ab2;
          }
        }
        else {
          uVar7 = v_knk_flags_a;
          if ((uVar7 & 0x200) == 0) {
            uVar7 = PSW;
            uVar10 = PSW;
            PSW = uVar10 & 0xffbf | ((uVar7 & 8) >> 3 ^ 1) << 6;
            uVar7 = PSW;
            if ((uVar7 & 0x40) != 0) {
              DAT_00e20b = DAT_0f1ab2;
              goto LAB_0c1732;
            }
          }
          cVar8 = DAT_00e20b;
          if (cVar8 == '\0') {
            uVar6 = 0xb0;
            DAT_00e20b = DAT_0f1ab2;
          }
        }
      }
      else {
        uVar6 = 0;
        DAT_00e20b = DAT_0f1ab2;
      }
    }
    else {
      uVar6 = 0;
      DAT_00e20b = DAT_0f1ab2;
      local_c = 0;
      DAT_00e20a = DAT_0f1ae6;
      DAT_00e208 = DAT_0f1ae6;
      DAT_00e206 = 0;
    }
LAB_0c1732:
    obd_fault_report_imm(0x1c,uVar6,1);
    uVar6 = v_knk_flags_a;
    uVar10 = PSW;
    uVar7 = v_knk_flags_a;
    v_knk_flags_a = uVar7 & 0xfdff | ((uVar10 & 0x40) >> 6) << 9;
    obd_fault_report_imm(0x1e,local_c,1);
    uVar10 = PSW;
    uVar7 = v_knk_flags_a;
    v_knk_flags_a = uVar7 & 0xfbff | ((uVar10 & 0x40) >> 6) << 10;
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
            DAT_00e209 = DAT_0f1ab2;
            goto LAB_0c17dc;
          }
        }
        cVar8 = DAT_00e209;
        if (cVar8 == '\0') {
          local_a = 0xb0;
          DAT_00e209 = DAT_0f1ab2;
        }
      }
      else {
        local_a = 0x11;
        uVar7 = v_knk_flags_a;
        if ((uVar7 & 1) == 0) {
          cVar8 = DAT_00e209;
          if (cVar8 == '\0') {
            local_a = 0x71;
            DAT_00e209 = DAT_0f1ab2;
          }
        }
        else {
          DAT_00e209 = DAT_0f1ab2;
        }
      }
    }
    else {
      local_a = 0;
      DAT_00e209 = DAT_0f1ab2;
    }
LAB_0c17dc:
    obd_fault_report_imm(0x20,local_a,1);
    uVar10 = PSW;
    uVar7 = v_knk_flags_a;
    v_knk_flags_a = uVar7 & 0xfffe | (uVar10 & 0x40) >> 6;
    uVar7 = v_knk_flags_a;
    if (((uVar7 & 0x200) == 0) && (uVar7 = v_knk_flags_a, (uVar7 & 0x400) == 0)) {
      uVar7 = PSW;
      PSW = uVar7 & 0xffbf;
    }
    else {
      uVar7 = PSW;
      PSW = uVar7 | 0x40;
    }
    uVar10 = PSW;
    uVar7 = v_cam_flags_c;
    v_cam_flags_c = uVar7 & 0x7fff | ((uVar10 & 0x40) >> 6) << 0xf;
    uVar7 = v_cam_flags_c;
    if (((uVar7 & 0x8000) == 0) && (uVar7 = v_knk_flags_a, (uVar7 & 1) == 0)) {
      uVar7 = PSW;
      PSW = uVar7 & 0xffbf;
    }
    else {
      uVar7 = PSW;
      PSW = uVar7 | 0x40;
    }
    uVar10 = PSW;
    uVar7 = v_cam_flags_c;
    v_cam_flags_c = uVar7 & 0xbfff | ((uVar10 & 0x40) >> 6) << 0xe;
    uVar7 = PSW;
    uVar10 = PSW;
    PSW = uVar10 & 0xffbf | ((uVar7 & 8) >> 3 ^ 1) << 6;
    uVar7 = PSW;
    if ((uVar7 & 0x40) == 0) {
      uVar7 = PSW;
      uVar10 = PSW;
      PSW = uVar10 & 0xffbf | ((uVar7 & 8) >> 3 ^ 1) << 6;
      uVar7 = PSW;
      if ((uVar7 & 0x40) != 0) goto LAB_0c1846;
      uVar7 = PSW;
      uVar10 = PSW;
      PSW = uVar10 & 0xffbf | ((uVar7 & 8) >> 3 ^ 1) << 6;
      uVar7 = PSW;
      if ((uVar7 & 0x40) != 0) goto LAB_0c1846;
      uVar7 = v_knk_flags_a;
      v_knk_flags_a = uVar7 | 0x8000;
    }
    else {
LAB_0c1846:
      uVar7 = v_knk_flags_a;
      v_knk_flags_a = uVar7 & 0x7fff;
    }
    sVar5 = DAT_00f7da;
    if (sVar5 == 0) {
      DAT_00f7da = 0x32;
    }
  }
  cVar8 = v_knk_init_skip;
  if (cVar8 == '\0') {
    uVar7 = v_cam_flags_c;
    if ((((uVar7 & 0x4000) == 0) && (uVar7 = v_sys_cfg_flags, (uVar7 & 0x80) == 0)) &&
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
        uVar7 = v_knk_flags_a;
        v_knk_flags_a = uVar7 | 0x800;
      }
      else {
        uVar7 = v_knk_flags_a;
        v_knk_flags_a = uVar7 & 0xf7ff;
      }
      uVar7 = v_knk_excess_ratio;
      if ((*(ushort *)((uint3)((ushort)v_knk_cyl_idx * 2 + 0x19dc) + 0xf4000) < uVar7) &&
         (uVar7 = v_mon_flags_fd2c, (uVar7 & 0x2000) == 0)) {
        uVar7 = v_knk_flags_a;
        v_knk_flags_a = uVar7 | 0x1000;
        DAT_00e20c = DAT_0f1abc;
      }
      else {
        uVar7 = v_knk_flags_a;
        v_knk_flags_a = uVar7 & 0xefff;
        cVar8 = DAT_00e20c;
        if (cVar8 != '\0') {
          DAT_00e20c = cVar8 + -1;
        }
      }
      knk_noise_floor_filter();
      knk_ic_gain_adapt_chk();
      knk_retard_adapt_ch1();
      knk_trans_and_final_retard();
    }
    else {
      uVar7 = v_knk_flags_a;
      v_knk_flags_a = uVar7 & 0xf7ff;
      uVar7 = v_knk_flags_a;
      v_knk_flags_a = uVar7 & 0x7fff;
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
          if ((uVar10 & 8) == 0) {
            v_knk_int_cyl = DAT_0f1ac8;
            v_knk_noise_floor = (ushort)DAT_0f1ac8 * 0x101;
            v_knk_final_ret = cVar8;
          }
        }
        else if (uVar7 == 1) {
          uVar10 = v_knk_flags_a;
          if ((uVar10 & 0x10) == 0) {
            DAT_00e200 = DAT_0f1ac8;
            DAT_00ce06 = (ushort)DAT_0f1ac8 * 0x101;
            DAT_00e1fb = cVar8;
          }
        }
        else if (uVar7 == 2) {
          uVar10 = v_knk_flags_a;
          if ((uVar10 & 0x20) == 0) {
            UNK_00e201 = DAT_0f1ac8;
            Ram00ce08 = (ushort)DAT_0f1ac8 * 0x101;
            DAT_00e1fc = cVar8;
          }
        }
        else if ((uVar7 == 3) && (uVar10 = v_knk_flags_a, (uVar10 & 0x40) == 0)) {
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
    (&UNK_00e20d)[v_knk_cyl_idx] = c_knk_gain_adapt_cnt;
  }
LAB_0c1c6c:
  knk_ic_cfg_bank1();
  return;
}


/* ---- disassembly ----
0c1556  mov [-r0],r9
0c1558  mov [-r0],r8
0c155a  mov [-r0],r7
0c155c  mov [-r0],r6
0c155e  sub r0,#0x4
0c1560  jb 0xfd30.0xf,0x0c1568
0c1564  jmpa cc_UC,0x0c1c2c
0c1568  LAB_0c1568: calla cc_UC,0x0c1dfe
0c156c  calla cc_UC,0x0c1e0e
0c1570  movb RL4,0xf429
0c1574  cmpb RL4,0x1abd
0c1578  jmpa cc_NE,0x0c185c
0c157c  mov r12,#0x71f0
0c1580  movbz r13,0xe2c0
0c1584  calls 0x0979ca
0c1588  movb 0xe207,RL4
0c158c  mov r12,0xce00
0c1590  mov r13,0xf908
0c1594  shl r13,#0x6
0c1596  movbz r14,0x1ae8
0c159a  shl r14,#0x8
0c159c  calls 0x098580
0c15a0  mov 0xce00,r4
0c15a4  mov r12,0xf908
0c15a8  mov r13,r4
0c15aa  shr r13,#0x6
0c15ac  calls 0x099070
0c15b0  mov 0xce02,r4
0c15b4  movb RL4,0xe30e
0c15b8  cmpb RL4,0x1ac1
0c15bc  jmpa cc_ULE,0x0c1710
0c15c0  movb RL5,0xe254
0c15c4  cmpb RL5,0x1abf
0c15c8  jmpa cc_ULE,0x0c1710
0c15cc  jnb 0xfd0e.0xc,0x0c15d4
0c15d0  jmpa cc_UC,0x0c1710
0c15d4  LAB_0c15d4: mov r4,#0x10
0c15d8  mov [r0],r4
0c15da  mov r12,#0x71e8
0c15de  movbz r13,0xe2c0
0c15e2  calls 0x09808a
0c15e6  cmp r4,0xce02
0c15ea  jmpr cc_ULE,0x0c161c
0c15ec  mov r4,#0x11
0c15f0  mov [r0],r4
0c15f2  jb 0xfd46.0xa,0x0c1612
0c15f6  movb RL4,0xe20a
0c15fa  cmpb RL4,#0x0
0c15fc  jmpr cc_NE,0x0c1634
0c15fe  movb RL5,0x1ae6
0c1602  movb 0xe20a,RL5
0c1606  mov r4,#0x71
0c160a  mov [r0],r4
0c160c  movb 0xe206,0xff1c
0c1610  jmpr cc_UC,0x0c1634
0c1612  LAB_0c1612: movb RL4,0x1ae6
0c1616  movb 0xe20a,RL4
0c161a  jmpr cc_UC,0x0c1634
0c161c  LAB_0c161c: movb RL4,0xe206
0c1620  cmpb RL4,#0xff
0c1624  jmpr cc_NC,0x0c162c
0c1626  addb RL4,#0x1
0c1628  movb 0xe206,RL4
0c162c  LAB_0c162c: movb RL4,0x1ae6
0c1630  movb 0xe20a,RL4
0c1634  LAB_0c1634: jnb 0xfd46.0xa,0x0c1640
0c1638  movb RL4,0xe206
0c163c  cmpb RL4,#0x0
0c163e  jmpr cc_NE,0x0c1654
0c1640  LAB_0c1640: mov r4,0x6448
0c1644  mov r5,[r4]
0c1646  shr r5,#0x5
0c1648  and r5,#0x1
0c164a  cmp r5,#0x0
0c164c  bmovn 0xff10.0x6,0xff10.0x3
0c1650  jb 0xff10.0x6,0x0c167c
0c1654  LAB_0c1654: movb RL4,0xe208
0c1658  cmpb RL4,#0x0
0c165a  jmpr cc_NE,0x0c1688
0c165c  movb RL5,0xe206
0c1660  cmpb RL5,0xe207
0c1664  jmpr cc_C,0x0c166e
0c1666  mov r4,[r0]
0c1668  or r4,#0xa0
0c166c  mov [r0],r4
0c166e  LAB_0c166e: movb 0xe206,0xff1c
0c1672  movb RL4,0x1ae6
0c1676  movb 0xe208,RL4
0c167a  jmpr cc_UC,0x0c1688
0c167c  LAB_0c167c: movb RL4,0x1ae6
0c1680  movb 0xe208,RL4
0c1684  movb 0xe206,0xff1c
0c1688  LAB_0c1688: movb RL4,0xe2c0
0c168c  cmpb RL4,0x1ac0
0c1690  jmpr cc_ULE,0x0c1704
0c1692  jb 0xfd0e.0xb,0x0c1704
0c1696  mov r7,#0x10
0c169a  mov r4,0xf908
0c169e  cmp r4,0x1ab0
0c16a2  jmpr cc_NC,0x0c16cc
0c16a4  mov r7,#0x11
0c16a8  jb 0xfd46.0x9,0x0c16c2
0c16ac  movb RL4,0xe20b
0c16b0  cmpb RL4,#0x0
0c16b2  jmpr cc_NE,0x0c1732
0c16b4  mov r7,#0x71
0c16b8  movb RL5,0x1ab2
0c16bc  movb 0xe20b,RL5
0c16c0  jmpr cc_UC,0x0c1732
0c16c2  LAB_0c16c2: movb RL4,0x1ab2
0c16c6  movb 0xe20b,RL4
0c16ca  jmpr cc_UC,0x0c1732
0c16cc  LAB_0c16cc: jb 0xfd46.0x9,0x0c16e4
0c16d0  mov r4,0x6434
0c16d4  mov r5,[r4]
0c16d6  shr r5,#0x5
0c16d8  and r5,#0x1
0c16da  cmp r5,#0x0
0c16dc  bmovn 0xff10.0x6,0xff10.0x3
0c16e0  jb 0xff10.0x6,0x0c16fa
0c16e4  LAB_0c16e4: movb RL4,0xe20b
0c16e8  cmpb RL4,#0x0
0c16ea  jmpr cc_NE,0x0c1732
0c16ec  mov r7,#0xb0
0c16f0  movb RL5,0x1ab2
0c16f4  movb 0xe20b,RL5
0c16f8  jmpr cc_UC,0x0c1732
0c16fa  LAB_0c16fa: movb RL4,0x1ab2
0c16fe  movb 0xe20b,RL4
0c1702  jmpr cc_UC,0x0c1732
0c1704  LAB_0c1704: mov r7,#0x0
0c1706  movb RL4,0x1ab2
0c170a  movb 0xe20b,RL4
0c170e  jmpr cc_UC,0x0c1732
0c1710  LAB_0c1710: mov r7,#0x0
0c1712  movb RL4,0x1ab2
0c1716  movb 0xe20b,RL4
0c171a  mov r4,#0x0
0c171c  mov [r0],r4
0c171e  movb RL4,0x1ae6
0c1722  movb 0xe20a,RL4
0c1726  movb RL5,0x1ae6
0c172a  movb 0xe208,RL5
0c172e  movb 0xe206,0xff1c
0c1732  LAB_0c1732: mov r12,#0x1c
0c1736  mov r13,r7
0c1738  mov r14,#0x1
0c173a  calls 0x0ae4fc
0c173e  bmov 0xfd46.0x9,0xff10.0x6
0c1742  mov r12,#0x1e
0c1746  mov r13,[r0]
0c1748  mov r14,#0x1
0c174a  calls 0x0ae4fc
0c174e  bmov 0xfd46.0xa,0xff10.0x6
0c1752  jb 0xfd30.0x8,0x0c17ce
0c1756  mov r4,#0x10
0c175a  mov [r0+#0x2],r4
0c175e  jnb 0xfd94.0x2,0x0c1792
0c1762  mov r5,#0x11
0c1766  mov [r0+#0x2],r5
0c176a  jb 0xfd46.0x0,0x0c1788
0c176e  movb RL4,0xe209
0c1772  cmpb RL4,#0x0
0c1774  jmpr cc_NE,0x0c17dc
0c1776  mov r4,#0x71
0c177a  mov [r0+#0x2],r4
0c177e  movb RL4,0x1ab2
0c1782  movb 0xe209,RL4
0c1786  jmpr cc_UC,0x0c17dc
0c1788  LAB_0c1788: movb RL4,0x1ab2
0c178c  movb 0xe209,RL4
0c1790  jmpr cc_UC,0x0c17dc
0c1792  LAB_0c1792: jb 0xfd46.0x0,0x0c17aa
0c1796  mov r4,0x645c
0c179a  mov r5,[r4]
0c179c  shr r5,#0x5
0c179e  and r5,#0x1
0c17a0  cmp r5,#0x0
0c17a2  bmovn 0xff10.0x6,0xff10.0x3
0c17a6  jb 0xff10.0x6,0x0c17c4
0c17aa  LAB_0c17aa: movb RL4,0xe209
0c17ae  cmpb RL4,#0x0
0c17b0  jmpr cc_NE,0x0c17dc
0c17b2  mov r4,#0xb0
0c17b6  mov [r0+#0x2],r4
0c17ba  movb RL4,0x1ab2
0c17be  movb 0xe209,RL4
0c17c2  jmpr cc_UC,0x0c17dc
0c17c4  LAB_0c17c4: movb RL4,0x1ab2
0c17c8  movb 0xe209,RL4
0c17cc  jmpr cc_UC,0x0c17dc
0c17ce  LAB_0c17ce: mov r4,#0x0
0c17d0  mov [r0+#0x2],r4
0c17d4  movb RL4,0x1ab2
0c17d8  movb 0xe209,RL4
0c17dc  LAB_0c17dc: mov r12,#0x20
0c17e0  mov r13,[r0+#0x2]
0c17e4  mov r14,#0x1
0c17e6  calls 0x0ae4fc
0c17ea  bmov 0xfd46.0x0,0xff10.0x6
0c17ee  jb 0xfd46.0x9,0x0c17fa
0c17f2  jmpr cc_UC,0x0c17f4
0c17f4  LAB_0c17f4: jb 0xfd46.0xa,0x0c17fa
0c17f8  jmpr cc_UC,0x0c17fe
0c17fa  LAB_0c17fa: bset 0xff10.0x6
0c17fc  jmpr cc_UC,0x0c1800
0c17fe  LAB_0c17fe: bclr 0xff10.0x6
0c1800  LAB_0c1800: bmov 0xfd44.0xf,0xff10.0x6
0c1804  jb 0xfd44.0xf,0x0c1810
0c1808  jmpr cc_UC,0x0c180a
0c180a  LAB_0c180a: jb 0xfd46.0x0,0x0c1810
0c180e  jmpr cc_UC,0x0c1814
0c1810  LAB_0c1810: bset 0xff10.0x6
0c1812  jmpr cc_UC,0x0c1816
0c1814  LAB_0c1814: bclr 0xff10.0x6
0c1816  LAB_0c1816: bmov 0xfd44.0xe,0xff10.0x6
0c181a  mov r4,#0x1
0c181c  and r4,r7
0c181e  cmp r4,#0x0
0c1820  bmovn 0xff10.0x6,0xff10.0x3
0c1824  jb 0xff10.0x6,0x0c1846
0c1828  mov r4,[r0]
0c182a  and r4,#0x1
0c182c  cmp r4,#0x0
0c182e  bmovn 0xff10.0x6,0xff10.0x3
0c1832  jb 0xff10.0x6,0x0c1846
0c1836  mov r4,[r0+#0x2]
0c183a  and r4,#0x1
0c183c  cmp r4,#0x0
0c183e  bmovn 0xff10.0x6,0xff10.0x3
0c1842  jnb 0xff10.0x6,0x0c184a
0c1846  LAB_0c1846: bclr 0xfd46.0xf
0c1848  jmpr cc_UC,0x0c184c
0c184a  LAB_0c184a: bset 0xfd46.0xf
0c184c  LAB_0c184c: mov r4,0xf7da
0c1850  cmp r4,#0x0
0c1852  jmpr cc_NE,0x0c185c
0c1854  mov r5,#0x32
0c1858  mov 0xf7da,r5
0c185c  LAB_0c185c: movb RL4,0xe205
0c1860  cmpb RL4,#0x0
0c1862  jmpa cc_NE,0x0c1bf6
0c1866  jnb 0xfd44.0xe,0x0c186e
0c186a  jmpa cc_UC,0x0c1b14
0c186e  LAB_0c186e: jnb 0xfdf4.0x7,0x0c1876
0c1872  jmpa cc_UC,0x0c1b14
0c1876  LAB_0c1876: jnb 0xfd2c.0x6,0x0c187e
0c187a  jmpa cc_UC,0x0c1b14
0c187e  LAB_0c187e: mov r12,#0x109f
0c1882  mov r13,#0x3d
0c1886  movbz r14,0xe254
0c188a  calls 0x0973ea
0c188e  mov r12,#0x12fa
0c1892  mov r13,#0x3d
0c1896  movbz r14,0xe2c0
0c189a  calls 0x09738c
0c189e  movb RL4,0xf429
0c18a2  cmpb RL4,#0x0
0c18a4  jmpr cc_EQ,0x0c18b8
0c18a6  cmpb RL4,#0x1
0c18a8  jmpr cc_EQ,0x0c1918
0c18aa  cmpb RL4,#0x2
0c18ac  jmpr cc_EQ,0x0c1978
0c18ae  cmpb RL4,#0x3
0c18b0  jmpa cc_EQ,0x0c19d6
0c18b4  jmpa cc_UC,0x0c1a34
0c18b8  LAB_0c18b8: mov r12,#0x242c
0c18bc  mov r13,#0x3e
0c18c0  calls 0x097624
0c18c4  movbz r13,RL4
0c18c6  movbz r4,0xf429
0c18ca  movb RL5,[r4+#0xe1ff]
0c18ce  movbz r12,RL5
0c18d0  calls 0x09909e
0c18d4  mov r9,r4
0c18d6  shl r9,#0x8
0c18d8  add r9,r4
0c18da  movbz r4,0xf429
0c18de  shl r4,#0x1
0c18e0  mov r12,[r4+#0xce04]
0c18e4  mov r13,#0x1
0c18e6  calls 0x09854e
0c18ea  mov r8,r4
0c18ec  mov r12,#0x236c
0c18f0  mov r13,#0x3e
0c18f4  calls 0x097624
0c18f8  movbz r4,RL4
0c18fa  mov r12,r4
0c18fc  shl r12,#0x8
0c18fe  add r12,r4
0c1900  mulu r12,r9
0c1902  mov r13,0xfe0c
0c1906  mov r12,0xfe0e
0c190a  mov r14,r8
0c190c  calls 0x09888e
0c1910  mov 0xcdfc,r4
0c1914  jmpa cc_UC,0x0c1a90
0c1918  LAB_0c1918: mov r12,#0x245c
0c191c  mov r13,#0x3e
0c1920  calls 0x097624
0c1924  movbz r13,RL4
0c1926  movbz r4,0xf429
0c192a  movb RL5,[r4+#0xe1ff]
0c192e  movbz r12,RL5
0c1930  calls 0x09909e
0c1934  mov r9,r4
0c1936  shl r9,#0x8
0c1938  add r9,r4
0c193a  movbz r4,0xf429
0c193e  shl r4,#0x1
0c1940  mov r12,[r4+#0xce04]
0c1944  mov r13,#0x1
0c1946  calls 0x09854e
0c194a  mov r8,r4
0c194c  mov r12,#0x239c
0c1950  mov r13,#0x3e
0c1954  calls 0x097624
0c1958  movbz r4,RL4
0c195a  mov r12,r4
0c195c  shl r12,#0x8
0c195e  add r12,r4
0c1960  mulu r12,r9
0c1962  mov r13,0xfe0c
0c1966  mov r12,0xfe0e
0c196a  mov r14,r8
0c196c  calls 0x09888e
0c1970  mov 0xcdfc,r4
0c1974  jmpa cc_UC,0x0c1a90
0c1978  LAB_0c1978: mov r12,#0x248c
0c197c  mov r13,#0x3e
0c1980  calls 0x097624
0c1984  movbz r13,RL4
0c1986  movbz r4,0xf429
0c198a  movb RL5,[r4+#0xe1ff]
0c198e  movbz r12,RL5
0c1990  calls 0x09909e
0c1994  mov r9,r4
0c1996  shl r9,#0x8
0c1998  add r9,r4
0c199a  movbz r4,0xf429
0c199e  shl r4,#0x1
0c19a0  mov r12,[r4+#0xce04]
0c19a4  mov r13,#0x1
0c19a6  calls 0x09854e
0c19aa  mov r8,r4
0c19ac  mov r12,#0x23cc
0c19b0  mov r13,#0x3e
0c19b4  calls 0x097624
0c19b8  movbz r4,RL4
0c19ba  mov r12,r4
0c19bc  shl r12,#0x8
0c19be  add r12,r4
0c19c0  mulu r12,r9
0c19c2  mov r13,0xfe0c
0c19c6  mov r12,0xfe0e
0c19ca  mov r14,r8
0c19cc  calls 0x09888e
0c19d0  mov 0xcdfc,r4
0c19d4  jmpr cc_UC,0x0c1a90
0c19d6  LAB_0c19d6: mov r12,#0x24bc
0c19da  mov r13,#0x3e
0c19de  calls 0x097624
0c19e2  movbz r13,RL4
0c19e4  movbz r4,0xf429
0c19e8  movb RL5,[r4+#0xe1ff]
0c19ec  movbz r12,RL5
0c19ee  calls 0x09909e
0c19f2  mov r9,r4
0c19f4  shl r9,#0x8
0c19f6  add r9,r4
0c19f8  movbz r4,0xf429
0c19fc  shl r4,#0x1
0c19fe  mov r12,[r4+#0xce04]
0c1a02  mov r13,#0x1
0c1a04  calls 0x09854e
0c1a08  mov r8,r4
0c1a0a  mov r12,#0x23fc
0c1a0e  mov r13,#0x3e
0c1a12  calls 0x097624
0c1a16  movbz r4,RL4
0c1a18  mov r12,r4
0c1a1a  shl r12,#0x8
0c1a1c  add r12,r4
0c1a1e  mulu r12,r9
0c1a20  mov r13,0xfe0c
0c1a24  mov r12,0xfe0e
0c1a28  mov r14,r8
0c1a2a  calls 0x09888e
0c1a2e  mov 0xcdfc,r4
0c1a32  jmpr cc_UC,0x0c1a90
0c1a34  LAB_0c1a34: mov r12,#0x242c
0c1a38  mov r13,#0x3e
0c1a3c  calls 0x097624
0c1a40  movbz r13,RL4
0c1a42  movbz r4,0xf429
0c1a46  movb RL5,[r4+#0xe1ff]
0c1a4a  movbz r12,RL5
0c1a4c  calls 0x09909e
0c1a50  mov r9,r4
0c1a52  shl r9,#0x8
0c1a54  add r9,r4
0c1a56  movbz r4,0xf429
0c1a5a  shl r4,#0x1
0c1a5c  mov r12,[r4+#0xce04]
0c1a60  mov r13,#0x1
0c1a62  calls 0x09854e
0c1a66  mov r8,r4
0c1a68  mov r12,#0x236c
0c1a6c  mov r13,#0x3e
0c1a70  calls 0x097624
0c1a74  movbz r4,RL4
0c1a76  mov r12,r4
0c1a78  shl r12,#0x8
0c1a7a  add r12,r4
0c1a7c  mulu r12,r9
0c1a7e  mov r13,0xfe0c
0c1a82  mov r12,0xfe0e
0c1a86  mov r14,r8
0c1a88  calls 0x09888e
0c1a8c  mov 0xcdfc,r4
0c1a90  LAB_0c1a90: jnb 0xfd30.0xe,0x0c1a9a
0c1a94  mov r9,0x1ac4
0c1a98  jmpr cc_UC,0x0c1a9e
0c1a9a  LAB_0c1a9a: mov r9,0x1ac6
0c1a9e  LAB_0c1a9e: cmp r9,0xcdfc
0c1aa2  jmpr cc_NC,0x0c1ac8
0c1aa4  jb 0xfd72.0x8,0x0c1ab2
0c1aa8  movb RL4,0xe30e
0c1aac  cmpb RL4,0x1ac2
0c1ab0  jmpr cc_UGT,0x0c1ac0
0c1ab2  LAB_0c1ab2: jnb 0xfd72.0x8,0x0c1ac8
0c1ab6  movb RL4,0xe30e
0c1aba  cmpb RL4,0x1ac3
0c1abe  jmpr cc_ULE,0x0c1ac8
0c1ac0  LAB_0c1ac0: jb 0xfd2c.0xd,0x0c1ac8
0c1ac4  bset 0xfd46.0xb
0c1ac6  jmpr cc_UC,0x0c1aca
0c1ac8  LAB_0c1ac8: bclr 0xfd46.0xb
0c1aca  LAB_0c1aca: movbz r4,0xf429
0c1ace  shl r4,#0x1
0c1ad0  extp 0x3d, #0x2
0c1ad4  mov r9,[r4+#0x19dc]
0c1ad8  nop
0c1ada  cmp r9,0xcdfc
0c1ade  jmpr cc_NC,0x0c1af0
0c1ae0  jb 0xfd2c.0xd,0x0c1af0
0c1ae4  bset 0xfd46.0xc
0c1ae6  movb RL4,0x1abc
0c1aea  movb 0xe20c,RL4
0c1aee  jmpr cc_UC,0x0c1b00
0c1af0  LAB_0c1af0: bclr 0xfd46.0xc
0c1af2  movb RL4,0xe20c
0c1af6  cmpb RL4,#0x0
0c1af8  jmpr cc_EQ,0x0c1b00
0c1afa  subb RL4,#0x1
0c1afc  movb 0xe20c,RL4
0c1b00  LAB_0c1b00: calla cc_UC,0x0c2242
0c1b04  calla cc_UC,0x0c22c4
0c1b08  calla cc_UC,0x0c2372
0c1b0c  calla cc_UC,0x0c1e72
0c1b10  jmpa cc_UC,0x0c1c6c
0c1b14  LAB_0c1b14: bclr 0xfd46.0xb
0c1b16  bclr 0xfd46.0xf
0c1b18  bclr 0xfd46.0xe
0c1b1a  mov 0xcdf8,0xff1c
0c1b1e  jb 0xfd46.0xd,0x0c1b26
0c1b22  movb RL6,#0x0
0c1b24  jmpr cc_UC,0x0c1b4c
0c1b26  LAB_0c1b26: movb RL4,0xe30e
0c1b2a  cmpb RL4,0x1ac1
0c1b2e  jmpr cc_ULE,0x0c1b4a
0c1b30  movb RL5,0x1ab9
0c1b34  cmpb RL5,#0x7f
0c1b38  jmpr cc_ULE,0x0c1b42
0c1b3a  jmpr cc_UC,0x0c1b3c
0c1b3c  LAB_0c1b3c: movb RL6,#0x7f
0c1b40  jmpr cc_UC,0x0c1b46
0c1b42  LAB_0c1b42: movb RL6,0x1ab9
0c1b46  LAB_0c1b46: negb RL6
0c1b48  jmpr cc_UC,0x0c1b4c
0c1b4a  LAB_0c1b4a: movb RL6,#0x0
0c1b4c  LAB_0c1b4c: mov r9,#0x0
0c1b4e  LAB_0c1b4e: cmp r9,#0x0
0c1b50  jmpr cc_EQ,0x0c1b60
0c1b52  cmp r9,#0x1
0c1b54  jmpr cc_EQ,0x0c1b84
0c1b56  cmp r9,#0x2
0c1b58  jmpr cc_EQ,0x0c1ba8
0c1b5a  cmp r9,#0x3
0c1b5c  jmpr cc_EQ,0x0c1bcc
0c1b5e  jmpr cc_UC,0x0c1bee
0c1b60  LAB_0c1b60: jb 0xfd46.0x3,0x0c1bee
0c1b64  movb RL4,0x1ac8
0c1b68  movb [r9+#0xe1ff],RL4
0c1b6c  movbz r4,0x1ac8
0c1b70  mov r5,r4
0c1b72  shl r5,#0x8
0c1b74  add r5,r4
0c1b76  mov r4,r9
0c1b78  shl r4,#0x1
0c1b7a  mov [r4+#0xce04],r5
0c1b7e  movb [r9+#0xe1fa],RL6
0c1b82  jmpr cc_UC,0x0c1bee
0c1b84  LAB_0c1b84: jb 0xfd46.0x4,0x0c1bee
0c1b88  movb RL4,0x1ac8
0c1b8c  movb [r9+#0xe1ff],RL4
0c1b90  movbz r4,0x1ac8
0c1b94  mov r5,r4
0c1b96  shl r5,#0x8
0c1b98  add r5,r4
0c1b9a  mov r4,r9
0c1b9c  shl r4,#0x1
0c1b9e  mov [r4+#0xce04],r5
0c1ba2  movb [r9+#0xe1fa],RL6
0c1ba6  jmpr cc_UC,0x0c1bee
0c1ba8  LAB_0c1ba8: jb 0xfd46.0x5,0x0c1bee
0c1bac  movb RL4,0x1ac8
0c1bb0  movb [r9+#0xe1ff],RL4
0c1bb4  movbz r4,0x1ac8
0c1bb8  mov r5,r4
0c1bba  shl r5,#0x8
0c1bbc  add r5,r4
0c1bbe  mov r4,r9
0c1bc0  shl r4,#0x1
0c1bc2  mov [r4+#0xce04],r5
0c1bc6  movb [r9+#0xe1fa],RL6
0c1bca  jmpr cc_UC,0x0c1bee
0c1bcc  LAB_0c1bcc: jb 0xfd46.0x6,0x0c1bee
0c1bd0  movb RL4,0x1ac8
0c1bd4  movb [r9+#0xe1ff],RL4
0c1bd8  movbz r4,0x1ac8
0c1bdc  mov r5,r4
0c1bde  shl r5,#0x8
0c1be0  add r5,r4
0c1be2  mov r4,r9
0c1be4  shl r4,#0x1
0c1be6  mov [r4+#0xce04],r5
0c1bea  movb [r9+#0xe1fa],RL6
0c1bee  LAB_0c1bee: add r9,#0x1
0c1bf0  cmp r9,#0x4
0c1bf2  jmpr cc_C,0x0c1b4e
0c1bf4  jmpr cc_UC,0x0c1c6c
0c1bf6  LAB_0c1bf6: addb 0xe205,0xff1e
0c1bfa  movbz r4,0xf429
0c1bfe  movb RL5,[r4+#0xe1ff]
0c1c02  movbz r4,RL5
0c1c04  mov r5,r4
0c1c06  shl r5,#0x8
0c1c08  add r5,r4
0c1c0a  movbz r4,0xf429
0c1c0e  shl r4,#0x1
0c1c10  mov [r4+#0xce04],r5
0c1c14  mov 0xcdfc,0xff1c
0c1c18  bclr 0xfd46.0xe
0c1c1a  mov 0xcdf8,0xff1c
0c1c1e  movb RL4,0x1aa4
0c1c22  movbz r5,0xf429
0c1c26  movb [r5+#0xe20d],RL4
0c1c2a  jmpr cc_UC,0x0c1c6c
0c1c2c  LAB_0c1c2c: movb RL4,#0x4
0c1c2e  movb 0xe205,RL4
0c1c32  bclr 0xfd46.0xe
0c1c34  mov 0xcdf8,0xff1c
0c1c38  movb RL5,0xf429
0c1c3c  cmpb RL5,0x1abd
0c1c40  jmpr cc_NE,0x0c1c4c
0c1c42  mov r4,0xf908
0c1c46  shl r4,#0x6
0c1c48  mov 0xce00,r4
0c1c4c  LAB_0c1c4c: movb RL4,0x1ab2
0c1c50  movb 0xe20b,RL4
0c1c54  movb RL5,0x1ae6
0c1c58  movb 0xe20a,RL5
0c1c5c  movb RL3,0x1ae6
0c1c60  movb 0xe208,RL3
0c1c64  movb RL2,0x1ab2
0c1c68  movb 0xe209,RL2
0c1c6c  LAB_0c1c6c: calls 0x0bfb52
0c1c70  add r0,#0x4
0c1c72  mov r6,[r0+]
0c1c74  mov r7,[r0+]
0c1c76  mov r8,[r0+]
0c1c78  mov r9,[r0+]
0c1c7a  ret
*/
