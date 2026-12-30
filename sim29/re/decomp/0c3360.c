// lam_pi_ctrl_core @ 0c3360  (1660 bytes)

/* 1660B closed-loop lambda PI core: asymmetric lean/rich switching delays (0xFD1FE..0xFD3FD 8x8
   u16), P-jumps & I-ramps (0xFA694..0xFA853), calls 0c3a80/0c3afc & 0c3b78/0c3c82 */

void lam_pi_ctrl_core(short param_1)

{
  short *psVar1;
  ushort uVar2;
  short sVar3;
  ushort uVar4;
  ushort uVar5;
  undefined1 uVar6;
  undefined2 uVar7;
  short sVar8;
  ushort uVar9;
  undefined4 uVar10;
  
  uVar4 = v_lam_adapt_flags;
  if ((((uVar4 & 0x40) == 0) || (uVar4 = v_lam_sw_flags, (uVar4 & 0x200) != 0)) &&
     ((uVar4 = v_lam_adapt_flags, (uVar4 & 0x40) != 0 ||
      (uVar4 = v_lam_sw_flags, (uVar4 & 0x200) == 0)))) {
    uVar4 = PSW;
    PSW = uVar4 & 0xffbf;
  }
  else {
    uVar4 = PSW;
    PSW = uVar4 | 0x40;
  }
  uVar4 = PSW;
  uVar4 = (uVar4 & 0x40) >> 6;
  if (((uVar4 != 0) || (*(char *)((uint3)(param_1 + 0x3eU & 0x3fff) + 0xf0000) != '\0')) ||
     ((uVar9 = v_lam_flags_a, (uVar9 & 8) == 0 && (uVar9 = v_knk_flags_b, (uVar9 & 0x200) != 0)))) {
    uVar9 = v_eng_state_flags;
    if (((uVar9 & 0x400) == 0) || (uVar9 = v_lam_cl_flags, (uVar9 & 0x100) != 0)) {
      uVar9 = PSW;
      if (((uVar9 & 4) != 0) || (uVar9 = PSW, (uVar9 & 2) != 0)) {
        uVar9 = PSW;
        if ((uVar9 & 2) == 0) {
          uVar9 = v_lam_cl_flags;
          v_lam_cl_flags = uVar9 | 0x100;
          *(undefined1 *)((uint3)(param_1 + 0x34U & 0x3fff) + 0xf0000) =
               *(undefined1 *)((uint3)(param_1 + 0x2fU & 0x3fff) + 0xf0000);
        }
        else if (DAT_0f1b23 <=
                 (byte)(*(char *)((uint3)(param_1 + 0x2fU & 0x3fff) + 0xf0000) -
                       *(char *)((uint3)(param_1 + 0x34U & 0x3fff) + 0xf0000))) {
          uVar9 = v_lam_cl_flags;
          v_lam_cl_flags = uVar9 & 0xfeff;
        }
        uVar6 = v_rpm_u8;
        lib_axis_set_a_u8(0x1288,0x3d,uVar6);
        uVar7 = v_air_charge;
        lib_axis_set_b_u16(0x1052,0x3d,uVar7);
        if (uVar4 != 0) {
          uVar4 = v_sys_cfg_flags;
          if ((uVar4 & 8) == 0) {
            uVar7 = lib_split2d_u16(0x137e,0x3f);
            *(undefined2 *)((uint3)(param_1 + 0x38U & 0x3fff) + 0xf0000) = uVar7;
          }
          else {
            uVar7 = lib_split2d_u16(0x12fe,0x3f);
            *(undefined2 *)((uint3)(param_1 + 0x38U & 0x3fff) + 0xf0000) = uVar7;
          }
          uVar4 = *(ushort *)((uint3)(param_1 + 0x38U & 0x3fff) + 0xf0000);
          uVar5 = (ushort)*(byte *)((uint3)(param_1 + 0x81U & 0x3fff) + 0xf0000);
          uVar2 = uVar4 + uVar5;
          uVar9 = *(ushort *)((uint3)(param_1 + 0x5eU & 0x3fff) + 0xf0000);
          sVar8 = uVar2 + uVar9 * 4;
          sVar3 = (ushort)CARRY2(uVar4,uVar5) +
                  (((short)uVar9 >> 0xf) * 2 + (ushort)CARRY2(uVar9,uVar9)) * 2 +
                  (ushort)CARRY2(uVar9 * 2,uVar9 * 2) + (ushort)CARRY2(uVar2,uVar9 * 4);
          uVar4 = v_lam_sw_flags;
          if ((uVar4 & 0x200) == 0) {
            uVar7 = lib_s32_to_u16_sat(sVar8,sVar3);
            *(undefined2 *)((uint3)(param_1 + 0x36U & 0x3fff) + 0xf0000) = uVar7;
            *(byte *)((uint3)(param_1 + 0x3eU & 0x3fff) + 0xf0000) =
                 (byte)((ushort)*(undefined2 *)((uint3)(param_1 + 0x36U & 0x3fff) + 0xf0000) >> 9) +
                 1;
          }
          else {
            uVar4 = v_sys_cfg_flags;
            if ((uVar4 & 8) == 0) {
              uVar7 = lib_split2d_u16(0x127e,0x3f);
              *(undefined2 *)((uint3)(param_1 + 0x3cU & 0x3fff) + 0xf0000) = uVar7;
            }
            else {
              uVar7 = lib_split2d_u16(0x11fe,0x3f);
              *(undefined2 *)((uint3)(param_1 + 0x3cU & 0x3fff) + 0xf0000) = uVar7;
            }
            if (*(short *)((uint3)(param_1 + 0x36U & 0x3fff) + 0xf0000) == 0) {
              uVar10 = lib_sub_sat_s32(*(undefined2 *)((uint3)(param_1 + 0x3cU & 0x3fff) + 0xf0000),
                                       0,sVar8,sVar3);
              uVar7 = lib_s32_to_u16_sat((short)uVar10,(short)((uint)uVar10 >> 0x10),uVar10);
              *(undefined2 *)((uint3)(param_1 + 0x3aU & 0x3fff) + 0xf0000) = uVar7;
            }
            else {
              *(undefined2 *)((uint3)(param_1 + 0x3aU & 0x3fff) + 0xf0000) =
                   *(undefined2 *)((uint3)(param_1 + 0x3cU & 0x3fff) + 0xf0000);
            }
            *(byte *)((uint3)(param_1 + 0x3eU & 0x3fff) + 0xf0000) =
                 (byte)((ushort)*(undefined2 *)((uint3)(param_1 + 0x3aU & 0x3fff) + 0xf0000) >> 9) +
                 1;
          }
        }
        uVar6 = lib_split2d_u8(0x143e,0x3f);
        DAT_00e242 = uVar6;
        if (*(char *)((uint3)(param_1 + 0x3eU & 0x3fff) + 0xf0000) == '\0') {
          uVar4 = v_lam_sw_flags;
          if ((uVar4 & 0x200) == 0) {
            uVar4 = v_fan_evap_flags_fd28;
            if ((uVar4 & 0x8000) == 0) {
              uVar7 = lib_split2d_u16(0x24f4,0x3e);
              DAT_00d006 = uVar7;
            }
            else {
              uVar7 = lib_split2d_u16(0x2574,0x3e);
              DAT_00d006 = uVar7;
            }
            lam_pi_i_gain_rich_calc(param_1);
            uVar7 = lib_sub_s16_u16_sat_s16
                              (*(undefined2 *)((uint3)(param_1 + 0x46U & 0x3fff) + 0xf0000),
                               *(undefined2 *)((uint3)(param_1 + 0x50U & 0x3fff) + 0xf0000));
            *(undefined2 *)((uint3)(param_1 + 0x46U & 0x3fff) + 0xf0000) = uVar7;
          }
          else {
            uVar4 = v_fan_evap_flags_fd28;
            if ((uVar4 & 0x8000) == 0) {
              uVar7 = lib_split2d_u16(0x26a4,0x3e);
              DAT_00d004 = uVar7;
            }
            else {
              uVar7 = lib_split2d_u16(0x2724,0x3e);
              DAT_00d004 = uVar7;
            }
            lam_pi_i_gain_lean_calc(param_1);
            uVar7 = lib_add_u16_s16_sat_s16
                              (*(undefined2 *)((uint3)(param_1 + 0x4eU & 0x3fff) + 0xf0000),
                               *(undefined2 *)((uint3)(param_1 + 0x46U & 0x3fff) + 0xf0000));
            *(undefined2 *)((uint3)(param_1 + 0x46U & 0x3fff) + 0xf0000) = uVar7;
          }
        }
        else if (*(char *)((uint3)(param_1 + 0x3eU & 0x3fff) + 0xf0000) == '\x01') {
          uVar4 = v_lam_sw_flags;
          if ((uVar4 & 0x200) == 0) {
            uVar7 = lib_split2d_u16(0x2614,0x3e);
            uVar7 = lib_sub_s16_u16_sat_s16
                              (*(undefined2 *)((uint3)(param_1 + 0x46U & 0x3fff) + 0xf0000),uVar7);
            *(undefined2 *)((uint3)(param_1 + 0x46U & 0x3fff) + 0xf0000) = uVar7;
            lam_pi_period_adapt_rich(param_1);
          }
          else {
            uVar7 = lib_split2d_u16(0x27c4,0x3e);
            uVar7 = lib_add_u16_s16_sat_s16
                              (uVar7,*(undefined2 *)((uint3)(param_1 + 0x46U & 0x3fff) + 0xf0000));
            *(undefined2 *)((uint3)(param_1 + 0x46U & 0x3fff) + 0xf0000) = uVar7;
            lam_pi_period_adapt_lean(param_1);
          }
        }
        else {
          *(undefined2 *)((uint3)(param_1 + 0x46U & 0x3fff) + 0xf0000) =
               *(undefined2 *)((uint3)(param_1 + 4U & 0x3fff) + 0xf0000);
        }
      }
    }
    else {
      if (uVar4 != 0) {
        uVar4 = v_sys_cfg_flags;
        uVar9 = DAT_0f1e82;
        if ((uVar4 & 8) == 0) {
          uVar9 = DAT_0f1e84;
        }
        uVar5 = (ushort)*(byte *)((uint3)(param_1 + 0x81U & 0x3fff) + 0xf0000);
        uVar2 = uVar9 + uVar5;
        uVar4 = *(ushort *)((uint3)(param_1 + 0x5eU & 0x3fff) + 0xf0000);
        sVar8 = uVar2 + uVar4 * 4;
        sVar3 = (ushort)CARRY2(uVar9,uVar5) +
                (((short)uVar4 >> 0xf) * 2 + (ushort)CARRY2(uVar4,uVar4)) * 2 +
                (ushort)CARRY2(uVar4 * 2,uVar4 * 2) + (ushort)CARRY2(uVar2,uVar4 * 4);
        uVar4 = v_lam_sw_flags;
        if ((uVar4 & 0x200) == 0) {
          uVar7 = lib_s32_to_u16_sat(sVar8,sVar3);
          *(undefined2 *)((uint3)(param_1 + 0x36U & 0x3fff) + 0xf0000) = uVar7;
          *(byte *)((uint3)(param_1 + 0x3eU & 0x3fff) + 0xf0000) =
               (byte)((ushort)*(undefined2 *)((uint3)(param_1 + 0x36U & 0x3fff) + 0xf0000) >> 9) + 1
          ;
        }
        else {
          uVar4 = v_sys_cfg_flags;
          uVar7 = DAT_0f1e7e;
          if ((uVar4 & 8) == 0) {
            uVar7 = DAT_0f1e80;
          }
          *(undefined2 *)((uint3)(param_1 + 0x3aU & 0x3fff) + 0xf0000) = uVar7;
          if (*(short *)((uint3)(param_1 + 0x36U & 0x3fff) + 0xf0000) == 0) {
            uVar10 = lib_sub_sat_s32(*(undefined2 *)((uint3)(param_1 + 0x3aU & 0x3fff) + 0xf0000),0,
                                     sVar8,sVar3);
            uVar7 = lib_s32_to_u16_sat((short)uVar10,(short)((uint)uVar10 >> 0x10),uVar10);
            *(undefined2 *)((uint3)(param_1 + 0x3aU & 0x3fff) + 0xf0000) = uVar7;
          }
          *(byte *)((uint3)(param_1 + 0x3eU & 0x3fff) + 0xf0000) =
               (byte)((ushort)*(undefined2 *)((uint3)(param_1 + 0x3aU & 0x3fff) + 0xf0000) >> 9) + 1
          ;
        }
      }
      uVar6 = v_rpm_u8;
      lib_axis_set_a_u8(0x1288,0x3d,uVar6);
      uVar7 = v_air_charge;
      lib_axis_set_b_u16(0x1052,0x3d,uVar7);
      uVar6 = lib_split2d_u8(0x143e,0x3f);
      DAT_00e242 = uVar6;
      if (*(char *)((uint3)(param_1 + 0x3eU & 0x3fff) + 0xf0000) == '\0') {
        uVar4 = v_lam_sw_flags;
        if ((uVar4 & 0x200) == 0) {
          uVar4 = v_fan_evap_flags_fd28;
          if ((uVar4 & 0x8000) == 0) {
            uVar7 = v_air_charge;
            uVar7 = lib_map1d_u16_x16(0x7248,uVar7);
            DAT_00d006 = uVar7;
          }
          else {
            uVar7 = v_air_charge;
            uVar7 = lib_map1d_u16_x16(0x7250,uVar7);
            DAT_00d006 = uVar7;
          }
          lam_pi_i_gain_rich_calc(param_1);
          uVar7 = lib_sub_s16_u16_sat_s16
                            (*(undefined2 *)((uint3)(param_1 + 0x46U & 0x3fff) + 0xf0000),
                             *(undefined2 *)((uint3)(param_1 + 0x50U & 0x3fff) + 0xf0000));
          *(undefined2 *)((uint3)(param_1 + 0x46U & 0x3fff) + 0xf0000) = uVar7;
        }
        else {
          uVar4 = v_fan_evap_flags_fd28;
          if ((uVar4 & 0x8000) == 0) {
            uVar7 = v_air_charge;
            uVar7 = lib_map1d_u16_x16(0x7238,uVar7);
            DAT_00d004 = uVar7;
          }
          else {
            uVar7 = v_air_charge;
            uVar7 = lib_map1d_u16_x16(0x7240,uVar7);
            DAT_00d004 = uVar7;
          }
          lam_pi_i_gain_lean_calc(param_1);
          uVar7 = lib_add_u16_s16_sat_s16
                            (*(undefined2 *)((uint3)(param_1 + 0x4eU & 0x3fff) + 0xf0000),
                             *(undefined2 *)((uint3)(param_1 + 0x46U & 0x3fff) + 0xf0000));
          *(undefined2 *)((uint3)(param_1 + 0x46U & 0x3fff) + 0xf0000) = uVar7;
        }
      }
      else if (*(char *)((uint3)(param_1 + 0x3eU & 0x3fff) + 0xf0000) == '\x01') {
        uVar4 = v_lam_sw_flags;
        if ((uVar4 & 0x200) == 0) {
          uVar7 = v_air_charge;
          uVar7 = lib_map1d_u16_x16(0x7230,uVar7);
          uVar7 = lib_sub_s16_u16_sat_s16
                            (*(undefined2 *)((uint3)(param_1 + 0x46U & 0x3fff) + 0xf0000),uVar7);
          *(undefined2 *)((uint3)(param_1 + 0x46U & 0x3fff) + 0xf0000) = uVar7;
          lam_pi_period_adapt_rich(param_1);
        }
        else {
          uVar7 = v_air_charge;
          uVar7 = lib_map1d_u16_x16(0x7228,uVar7);
          uVar7 = lib_add_u16_s16_sat_s16
                            (uVar7,*(undefined2 *)((uint3)(param_1 + 0x46U & 0x3fff) + 0xf0000));
          *(undefined2 *)((uint3)(param_1 + 0x46U & 0x3fff) + 0xf0000) = uVar7;
          lam_pi_period_adapt_lean(param_1);
        }
      }
      else {
        *(undefined2 *)((uint3)(param_1 + 0x46U & 0x3fff) + 0xf0000) =
             *(undefined2 *)((uint3)(param_1 + 4U & 0x3fff) + 0xf0000);
      }
    }
    uVar4 = v_evap_flags_fd2a;
    if ((uVar4 & 2) != 0) {
      uVar4 = v_lam_cl_flags;
      if ((uVar4 & 0x4000) == 0) {
        uVar7 = DAT_00c9fe;
        uVar7 = lib_add_sat_s16(*(undefined2 *)((uint3)(param_1 + 0x4cU & 0x3fff) + 0xf0000),uVar7);
        *(undefined2 *)((uint3)(param_1 + 0x4cU & 0x3fff) + 0xf0000) = uVar7;
        uVar7 = DAT_00c9fe;
        uVar7 = lib_add_sat_s16(*(undefined2 *)((uint3)(param_1 + 0x4aU & 0x3fff) + 0xf0000),uVar7);
        *(undefined2 *)((uint3)(param_1 + 0x4aU & 0x3fff) + 0xf0000) = uVar7;
        uVar7 = DAT_00c9fe;
        uVar7 = lib_add_sat_s16(*(undefined2 *)((uint3)(param_1 + 0x46U & 0x3fff) + 0xf0000),uVar7);
        *(undefined2 *)((uint3)(param_1 + 0x46U & 0x3fff) + 0xf0000) = uVar7;
      }
      else {
        evap_lam_pi_hook();
      }
    }
    uVar4 = v_evap_flags_fd2a;
    uVar9 = v_lam_cl_flags;
    v_lam_cl_flags = uVar9 & 0xbfff | ((uVar4 & 2) >> 1) << 0xe;
    if (*(short *)((uint3)(param_1 + 0x46U & 0x3fff) + 0xf0000) < *(short *)(param_1 + 0xe)) {
      sVar8 = *(short *)((uint3)(param_1 + 0x46U & 0x3fff) + 0xf0000);
      psVar1 = (short *)(param_1 + 0xc);
      if (sVar8 == *psVar1 || sVar8 < *psVar1) {
        *(undefined2 *)((uint3)(param_1 + 0x46U & 0x3fff) + 0xf0000) =
             *(undefined2 *)((uint3)((ushort)(param_1 + 0xc) & 0x3fff) + 0xf0000);
        uVar4 = v_lam_cl_flags;
        v_lam_cl_flags = uVar4 | 4;
      }
      else {
        uVar4 = v_lam_cl_flags;
        v_lam_cl_flags = uVar4 & 0xfff7;
        uVar4 = v_lam_cl_flags;
        v_lam_cl_flags = uVar4 & 0xfffb;
      }
    }
    else {
      *(undefined2 *)((uint3)(param_1 + 0x46U & 0x3fff) + 0xf0000) =
           *(undefined2 *)((uint3)((ushort)(param_1 + 0xe) & 0x3fff) + 0xf0000);
      uVar4 = v_lam_cl_flags;
      v_lam_cl_flags = uVar4 | 8;
    }
    if (*(char *)((uint3)(param_1 + 0x3eU & 0x3fff) + 0xf0000) == '\x01') {
      *(short *)((uint3)(param_1 + 0x48U & 0x3fff) + 0xf0000) =
           (*(short *)((uint3)(param_1 + 0x46U & 0x3fff) + 0xf0000) >> 1) +
           (*(short *)((uint3)(param_1 + 6U & 0x3fff) + 0xf0000) >> 1);
      *(undefined2 *)((uint3)(param_1 + 6U & 0x3fff) + 0xf0000) =
           *(undefined2 *)((uint3)(param_1 + 0x46U & 0x3fff) + 0xf0000);
      *(char *)((uint3)(param_1 + 0x2fU & 0x3fff) + 0xf0000) =
           *(char *)((uint3)(param_1 + 0x2fU & 0x3fff) + 0xf0000) + '\x01';
    }
    uVar7 = lib_lerp_s16(*(undefined2 *)((uint3)(param_1 + 0x4aU & 0x3fff) + 0xf0000),
                         *(undefined2 *)((uint3)(param_1 + 0x48U & 0x3fff) + 0xf0000),
                         (ushort)DAT_0f1b1e << 8);
    *(undefined2 *)((uint3)(param_1 + 0x4aU & 0x3fff) + 0xf0000) = uVar7;
    uVar7 = v_air_cyl_flow;
    sVar8 = lib_map1d_u8_x16(0x7264,uVar7);
    uVar7 = lib_lerp_s16(*(undefined2 *)((uint3)(param_1 + 0x4cU & 0x3fff) + 0xf0000),
                         *(undefined2 *)((uint3)(param_1 + 0x46U & 0x3fff) + 0xf0000),sVar8 << 8);
    *(undefined2 *)((uint3)(param_1 + 0x4cU & 0x3fff) + 0xf0000) = uVar7;
  }
  uVar4 = v_knk_flags_b;
  uVar9 = v_knk_flags_b;
  v_knk_flags_b = uVar9 & 0xfdff | ((uVar4 & 0x200) >> 9 ^ 1) << 9;
  return;
}


/* ---- disassembly ----
0c3360  mov [-r0],r12
0c3362  mov [-r0],r9
0c3364  mov [-r0],r8
0c3366  mov [-r0],r7
0c3368  mov [-r0],r6
0c336a  sub r0,#0x4
0c336c  jnb 0xfdb6.0x6,0x0c3378
0c3370  jmpr cc_UC,0x0c3372
0c3372  LAB_0c3372: jb 0xfdb2.0x9,0x0c3378
0c3376  jmpr cc_UC,0x0c3384
0c3378  LAB_0c3378: jnb 0xfdb6.0x6,0x0c337e
0c337c  jmpr cc_UC,0x0c3388
0c337e  LAB_0c337e: jb 0xfdb2.0x9,0x0c3384
0c3382  jmpr cc_UC,0x0c3388
0c3384  LAB_0c3384: bset 0xff10.0x6
0c3386  jmpr cc_UC,0x0c338a
0c3388  LAB_0c3388: bclr 0xff10.0x6
0c338a  LAB_0c338a: bmov r9.0x0,0xff10.0x6
0c338e  jb r9.0x0,0x0c33ae
0c3392  mov r4,[r0+#0xc]
0c3396  movb RL5,[r4+#0x3e]
0c339a  cmpb RL5,#0x0
0c339c  jmpr cc_UGT,0x0c33ae
0c339e  jnb 0xfd4a.0x3,0x0c33a6
0c33a2  jmpa cc_UC,0x0c39ca
0c33a6  LAB_0c33a6: jb 0xfd48.0x9,0x0c33ae
0c33aa  jmpa cc_UC,0x0c39ca
0c33ae  LAB_0c33ae: jb 0xfd30.0xa,0x0c33b6
0c33b2  jmpa cc_UC,0x0c35e8
0c33b6  LAB_0c33b6: jnb 0xfdae.0x8,0x0c33be
0c33ba  jmpa cc_UC,0x0c35e8
0c33be  LAB_0c33be: jnb r9.0x0,0x0c347e
0c33c2  jnb 0xfdf4.0x3,0x0c33ce
0c33c6  jmpr cc_UC,0x0c33c8
0c33c8  LAB_0c33c8: mov r6,0x1e82
0c33cc  jmpr cc_UC,0x0c33d2
0c33ce  LAB_0c33ce: mov r6,0x1e84
0c33d2  LAB_0c33d2: mov r4,[r0+#0xc]
0c33d6  movb RL5,[r4+#0x81]
0c33da  movbz r10,RL5
0c33dc  mov r11,#0x0
0c33de  mov r7,r6
0c33e0  mov r8,#0x0
0c33e2  add r7,r10
0c33e4  addc r8,r11
0c33e6  mov r5,[r4+#0x5e]
0c33ea  mov r10,r5
0c33ec  mov r11,r10
0c33ee  ashr r11,#0xf
0c33f0  add r10,r10
0c33f2  addc r11,r11
0c33f4  add r10,r10
0c33f6  addc r11,r11
0c33f8  add r7,r10
0c33fa  addc r8,r11
0c33fc  jb 0xfdb2.0x9,0x0c3422
0c3400  mov r12,r7
0c3402  mov r13,r8
0c3404  calls 0x098f36
0c3408  mov r1,[r0+#0xc]
0c340c  add r1,#0x36
0c3410  mov [r1],r4
0c3412  mov r4,[r1]
0c3414  shr r4,#0x9
0c3416  addb RL4,#0x1
0c3418  mov r5,[r0+#0xc]
0c341c  movb [r5+#0x3e],RL4
0c3420  jmpr cc_UC,0x0c347e
0c3422  LAB_0c3422: jnb 0xfdf4.0x3,0x0c342e
0c3426  jmpr cc_UC,0x0c3428
0c3428  LAB_0c3428: mov r4,0x1e7e
0c342c  jmpr cc_UC,0x0c3432
0c342e  LAB_0c342e: mov r4,0x1e80
0c3432  LAB_0c3432: mov r5,[r0+#0xc]
0c3436  add r5,#0x3a
0c343a  mov [r5],r4
0c343c  mov r4,[r0+#0xc]
0c3440  mov r5,[r4+#0x36]
0c3444  cmp r5,#0x0
0c3446  jmpr cc_NE,0x0c346e
0c3448  mov r5,[r4+#0x3a]
0c344c  mov r12,r5
0c344e  mov r13,#0x0
0c3450  mov r14,r7
0c3452  mov r15,r8
0c3454  calls 0x0990ec
0c3458  mov [r0],r4
0c345a  mov [r0+#0x2],r5
0c345e  mov r12,r4
0c3460  mov r13,r5
0c3462  calls 0x098f36
0c3466  mov r5,[r0+#0xc]
0c346a  mov [r5+#0x3a],r4
0c346e  LAB_0c346e: mov r4,[r0+#0xc]
0c3472  mov r5,[r4+#0x3a]
0c3476  shr r5,#0x9
0c3478  addb RL5,#0x1
0c347a  movb [r4+#0x3e],RL5
0c347e  LAB_0c347e: mov r12,#0x1288
0c3482  mov r13,#0x3d
0c3486  movbz r14,0xe2c0
0c348a  calls 0x0973ea
0c348e  mov r12,#0x1052
0c3492  mov r13,#0x3d
0c3496  mov r14,0xd046
0c349a  calls 0x097440
0c349e  mov r12,#0x143e
0c34a2  mov r13,#0x3f
0c34a6  calls 0x097624
0c34aa  movb 0xe242,RL4
0c34ae  mov r4,[r0+#0xc]
0c34b2  add r4,#0x3e
0c34b6  movb RL5,[r4]
0c34b8  cmpb RL5,#0x0
0c34ba  jmpr cc_NE,0x0c3560
0c34bc  jb 0xfdb2.0x9,0x0c3512
0c34c0  jnb 0xfd28.0xf,0x0c34d6
0c34c4  mov r12,#0x7250
0c34c8  mov r13,0xd046
0c34cc  calls 0x097dbc
0c34d0  mov 0xd006,r4
0c34d4  jmpr cc_UC,0x0c34e6
0c34d6  LAB_0c34d6: mov r12,#0x7248
0c34da  mov r13,0xd046
0c34de  calls 0x097dbc
0c34e2  mov 0xd006,r4
0c34e6  LAB_0c34e6: mov r12,[r0+#0xc]
0c34ea  calls 0x0c3a80
0c34ee  mov r4,[r0+#0xc]
0c34f2  add r4,#0x46
0c34f6  mov r12,[r4]
0c34f8  mov r4,[r0+#0xc]
0c34fc  mov r13,[r4+#0x50]
0c3500  calls 0x09910c
0c3504  mov r5,[r0+#0xc]
0c3508  add r5,#0x46
0c350c  mov [r5],r4
0c350e  jmpa cc_UC,0x0c3892
0c3512  LAB_0c3512: jnb 0xfd28.0xf,0x0c3528
0c3516  mov r12,#0x7240
0c351a  mov r13,0xd046
0c351e  calls 0x097dbc
0c3522  mov 0xd004,r4
0c3526  jmpr cc_UC,0x0c3538
0c3528  LAB_0c3528: mov r12,#0x7238
0c352c  mov r13,0xd046
0c3530  calls 0x097dbc
0c3534  mov 0xd004,r4
0c3538  LAB_0c3538: mov r12,[r0+#0xc]
0c353c  calls 0x0c3afc
0c3540  mov r4,[r0+#0xc]
0c3544  mov r12,[r4+#0x4e]
0c3548  add r4,#0x46
0c354c  mov r13,[r4]
0c354e  calls 0x098570
0c3552  mov r5,[r0+#0xc]
0c3556  add r5,#0x46
0c355a  mov [r5],r4
0c355c  jmpa cc_UC,0x0c3892
0c3560  LAB_0c3560: mov r4,[r0+#0xc]
0c3564  movb RL5,[r4+#0x3e]
0c3568  cmpb RL5,#0x1
0c356a  jmpr cc_NE,0x0c35d8
0c356c  jb 0xfdb2.0x9,0x0c35a4
0c3570  mov r12,#0x7230
0c3574  mov r13,0xd046
0c3578  calls 0x097dbc
0c357c  mov r6,r4
0c357e  mov r4,[r0+#0xc]
0c3582  add r4,#0x46
0c3586  mov r12,[r4]
0c3588  mov r13,r6
0c358a  calls 0x09910c
0c358e  mov r5,[r0+#0xc]
0c3592  add r5,#0x46
0c3596  mov [r5],r4
0c3598  mov r12,[r0+#0xc]
0c359c  calls 0x0c3b78
0c35a0  jmpa cc_UC,0x0c3892
0c35a4  LAB_0c35a4: mov r12,#0x7228
0c35a8  mov r13,0xd046
0c35ac  calls 0x097dbc
0c35b0  mov r6,r4
0c35b2  mov r12,r6
0c35b4  mov r4,[r0+#0xc]
0c35b8  add r4,#0x46
0c35bc  mov r13,[r4]
0c35be  calls 0x098570
0c35c2  mov r5,[r0+#0xc]
0c35c6  add r5,#0x46
0c35ca  mov [r5],r4
0c35cc  mov r12,[r0+#0xc]
0c35d0  calls 0x0c3c82
0c35d4  jmpa cc_UC,0x0c3892
0c35d8  LAB_0c35d8: mov r4,[r0+#0xc]
0c35dc  mov r5,[r4+#0x4]
0c35e0  mov [r4+#0x46],r5
0c35e4  jmpa cc_UC,0x0c3892
0c35e8  LAB_0c35e8: bcmp 0xfd30.0xb,0xfd30.0xc
0c35ec  jb 0xff10.0x2,0x0c35fc
0c35f0  bcmp 0xfdae.0x8,0xfd30.0xa
0c35f4  jb 0xff10.0x1,0x0c35fc
0c35f8  jmpa cc_UC,0x0c3892
0c35fc  LAB_0c35fc: bcmp 0xfdae.0x8,0xfd30.0xa
0c3600  jnb 0xff10.0x1,0x0c361e
0c3604  mov r4,[r0+#0xc]
0c3608  movb RL5,[r4+#0x2f]
0c360c  movb RL3,[r4+#0x34]
0c3610  subb RL5,RL3
0c3612  movb RL4,0x1b23
0c3616  cmpb RL5,RL4
0c3618  jmpr cc_C,0x0c362c
0c361a  bclr 0xfdae.0x8
0c361c  jmpr cc_UC,0x0c362c
0c361e  LAB_0c361e: bset 0xfdae.0x8
0c3620  mov r4,[r0+#0xc]
0c3624  movb RL5,[r4+#0x2f]
0c3628  movb [r4+#0x34],RL5
0c362c  LAB_0c362c: mov r12,#0x1288
0c3630  mov r13,#0x3d
0c3634  movbz r14,0xe2c0
0c3638  calls 0x0973ea
0c363c  mov r12,#0x1052
0c3640  mov r13,#0x3d
0c3644  mov r14,0xd046
0c3648  calls 0x097440
0c364c  jb r9.0x0,0x0c3654
0c3650  jmpa cc_UC,0x0c3754
0c3654  LAB_0c3654: jnb 0xfdf4.0x3,0x0c366e
0c3658  mov r12,#0x12fe
0c365c  mov r13,#0x3f
0c3660  calls 0x0974f2
0c3664  mov r5,[r0+#0xc]
0c3668  mov [r5+#0x38],r4
0c366c  jmpr cc_UC,0x0c3682
0c366e  LAB_0c366e: mov r12,#0x137e
0c3672  mov r13,#0x3f
0c3676  calls 0x0974f2
0c367a  mov r5,[r0+#0xc]
0c367e  mov [r5+#0x38],r4
0c3682  LAB_0c3682: mov r4,[r0+#0xc]
0c3686  mov r5,[r4+#0x38]
0c368a  mov r7,r5
0c368c  mov r8,#0x0
0c368e  movb RL5,[r4+#0x81]
0c3692  movbz r10,RL5
0c3694  mov r11,#0x0
0c3696  add r7,r10
0c3698  addc r8,r11
0c369a  mov r5,[r4+#0x5e]
0c369e  mov r10,r5
0c36a0  mov r11,r10
0c36a2  ashr r11,#0xf
0c36a4  add r10,r10
0c36a6  addc r11,r11
0c36a8  add r10,r10
0c36aa  addc r11,r11
0c36ac  add r7,r10
0c36ae  addc r8,r11
0c36b0  jb 0xfdb2.0x9,0x0c36d6
0c36b4  mov r12,r7
0c36b6  mov r13,r8
0c36b8  calls 0x098f36
0c36bc  mov r1,[r0+#0xc]
0c36c0  add r1,#0x36
0c36c4  mov [r1],r4
0c36c6  mov r4,[r1]
0c36c8  shr r4,#0x9
0c36ca  addb RL4,#0x1
0c36cc  mov r5,[r0+#0xc]
0c36d0  movb [r5+#0x3e],RL4
0c36d4  jmpr cc_UC,0x0c3754
0c36d6  LAB_0c36d6: jnb 0xfdf4.0x3,0x0c36f0
0c36da  mov r12,#0x11fe
0c36de  mov r13,#0x3f
0c36e2  calls 0x0974f2
0c36e6  mov r5,[r0+#0xc]
0c36ea  mov [r5+#0x3c],r4
0c36ee  jmpr cc_UC,0x0c3704
0c36f0  LAB_0c36f0: mov r12,#0x127e
0c36f4  mov r13,#0x3f
0c36f8  calls 0x0974f2
0c36fc  mov r5,[r0+#0xc]
0c3700  mov [r5+#0x3c],r4
0c3704  LAB_0c3704: mov r4,[r0+#0xc]
0c3708  mov r5,[r4+#0x36]
0c370c  cmp r5,#0x0
0c370e  jmpr cc_NE,0x0c3738
0c3710  mov r5,[r4+#0x3c]
0c3714  mov r12,r5
0c3716  mov r13,#0x0
0c3718  mov r14,r7
0c371a  mov r15,r8
0c371c  calls 0x0990ec
0c3720  mov [r0],r4
0c3722  mov [r0+#0x2],r5
0c3726  mov r12,r4
0c3728  mov r13,r5
0c372a  calls 0x098f36
0c372e  mov r5,[r0+#0xc]
0c3732  mov [r5+#0x3a],r4
0c3736  jmpr cc_UC,0x0c3744
0c3738  LAB_0c3738: mov r4,[r0+#0xc]
0c373c  mov r5,[r4+#0x3c]
0c3740  mov [r4+#0x3a],r5
0c3744  LAB_0c3744: mov r4,[r0+#0xc]
0c3748  mov r5,[r4+#0x3a]
0c374c  shr r5,#0x9
0c374e  addb RL5,#0x1
0c3750  movb [r4+#0x3e],RL5
0c3754  LAB_0c3754: mov r12,#0x143e
0c3758  mov r13,#0x3f
0c375c  calls 0x097624
0c3760  movb 0xe242,RL4
0c3764  mov r4,[r0+#0xc]
0c3768  add r4,#0x3e
0c376c  movb RL5,[r4]
0c376e  cmpb RL5,#0x0
0c3770  jmpr cc_NE,0x0c3812
0c3772  jb 0xfdb2.0x9,0x0c37c6
0c3776  jnb 0xfd28.0xf,0x0c378c
0c377a  mov r12,#0x2574
0c377e  mov r13,#0x3e
0c3782  calls 0x0974f2
0c3786  mov 0xd006,r4
0c378a  jmpr cc_UC,0x0c379c
0c378c  LAB_0c378c: mov r12,#0x24f4
0c3790  mov r13,#0x3e
0c3794  calls 0x0974f2
0c3798  mov 0xd006,r4
0c379c  LAB_0c379c: mov r12,[r0+#0xc]
0c37a0  calls 0x0c3a80
0c37a4  mov r4,[r0+#0xc]
0c37a8  add r4,#0x46
0c37ac  mov r12,[r4]
0c37ae  mov r4,[r0+#0xc]
0c37b2  mov r13,[r4+#0x50]
0c37b6  calls 0x09910c
0c37ba  mov r5,[r0+#0xc]
0c37be  add r5,#0x46
0c37c2  mov [r5],r4
0c37c4  jmpr cc_UC,0x0c3892
0c37c6  LAB_0c37c6: jnb 0xfd28.0xf,0x0c37dc
0c37ca  mov r12,#0x2724
0c37ce  mov r13,#0x3e
0c37d2  calls 0x0974f2
0c37d6  mov 0xd004,r4
0c37da  jmpr cc_UC,0x0c37ec
0c37dc  LAB_0c37dc: mov r12,#0x26a4
0c37e0  mov r13,#0x3e
0c37e4  calls 0x0974f2
0c37e8  mov 0xd004,r4
0c37ec  LAB_0c37ec: mov r12,[r0+#0xc]
0c37f0  calls 0x0c3afc
0c37f4  mov r4,[r0+#0xc]
0c37f8  mov r12,[r4+#0x4e]
0c37fc  add r4,#0x46
0c3800  mov r13,[r4]
0c3802  calls 0x098570
0c3806  mov r5,[r0+#0xc]
0c380a  add r5,#0x46
0c380e  mov [r5],r4
0c3810  jmpr cc_UC,0x0c3892
0c3812  LAB_0c3812: mov r4,[r0+#0xc]
0c3816  movb RL5,[r4+#0x3e]
0c381a  cmpb RL5,#0x1
0c381c  jmpr cc_NE,0x0c3886
0c381e  jb 0xfdb2.0x9,0x0c3854
0c3822  mov r12,#0x2614
0c3826  mov r13,#0x3e
0c382a  calls 0x0974f2
0c382e  mov r6,r4
0c3830  mov r4,[r0+#0xc]
0c3834  add r4,#0x46
0c3838  mov r12,[r4]
0c383a  mov r13,r6
0c383c  calls 0x09910c
0c3840  mov r5,[r0+#0xc]
0c3844  add r5,#0x46
0c3848  mov [r5],r4
0c384a  mov r12,[r0+#0xc]
0c384e  calls 0x0c3b78
0c3852  jmpr cc_UC,0x0c3892
0c3854  LAB_0c3854: mov r12,#0x27c4
0c3858  mov r13,#0x3e
0c385c  calls 0x0974f2
0c3860  mov r6,r4
0c3862  mov r12,r6
0c3864  mov r4,[r0+#0xc]
0c3868  add r4,#0x46
0c386c  mov r13,[r4]
0c386e  calls 0x098570
0c3872  mov r5,[r0+#0xc]
0c3876  add r5,#0x46
0c387a  mov [r5],r4
0c387c  mov r12,[r0+#0xc]
0c3880  calls 0x0c3c82
0c3884  jmpr cc_UC,0x0c3892
0c3886  LAB_0c3886: mov r4,[r0+#0xc]
0c388a  mov r5,[r4+#0x4]
0c388e  mov [r4+#0x46],r5
0c3892  LAB_0c3892: jnb 0xfd2a.0x1,0x0c38f4
0c3896  jb 0xfdae.0xe,0x0c38f0
0c389a  mov r4,[r0+#0xc]
0c389e  add r4,#0x4c
0c38a2  mov r12,[r4]
0c38a4  mov r13,0xc9fe
0c38a8  calls 0x0984b2
0c38ac  mov r5,[r0+#0xc]
0c38b0  add r5,#0x4c
0c38b4  mov [r5],r4
0c38b6  mov r4,[r0+#0xc]
0c38ba  add r4,#0x4a
0c38be  mov r12,[r4]
0c38c0  mov r13,0xc9fe
0c38c4  calls 0x0984b2
0c38c8  mov r5,[r0+#0xc]
0c38cc  add r5,#0x4a
0c38d0  mov [r5],r4
0c38d2  mov r4,[r0+#0xc]
0c38d6  add r4,#0x46
0c38da  mov r12,[r4]
0c38dc  mov r13,0xc9fe
0c38e0  calls 0x0984b2
0c38e4  mov r5,[r0+#0xc]
0c38e8  add r5,#0x46
0c38ec  mov [r5],r4
0c38ee  jmpr cc_UC,0x0c38f4
0c38f0  LAB_0c38f0: calls 0x0aa5e4
0c38f4  LAB_0c38f4: bmov 0xfdae.0xe,0xfd2a.0x1
0c38f8  mov r4,[r0+#0xc]
0c38fc  add r4,#0x46
0c3900  mov r5,[r4]
0c3902  mov r1,[r0+#0xc]
0c3906  add r1,#0xe
0c390a  cmp r5,[r1]
0c390c  jmpr cc_SLT,0x0c391c
0c390e  mov r4,[r1]
0c3910  mov r5,[r0+#0xc]
0c3914  mov [r5+#0x46],r4
0c3918  bset 0xfdae.0x3
0c391a  jmpr cc_UC,0x0c393c
0c391c  LAB_0c391c: mov r4,[r0+#0xc]
0c3920  mov r5,[r4+#0x46]
0c3924  mov r1,r4
0c3926  add r1,#0xc
0c392a  cmp r5,[r1]
0c392c  jmpr cc_SGT,0x0c3938
0c392e  mov r5,[r1]
0c3930  mov [r4+#0x46],r5
0c3934  bset 0xfdae.0x2
0c3936  jmpr cc_UC,0x0c393c
0c3938  LAB_0c3938: bclr 0xfdae.0x3
0c393a  bclr 0xfdae.0x2
0c393c  LAB_0c393c: mov r4,[r0+#0xc]
0c3940  movb RL5,[r4+#0x3e]
0c3944  cmpb RL5,#0x1
0c3946  jmpr cc_NE,0x0c3974
0c3948  mov r5,[r4+#0x46]
0c394c  ashr r5,#0x1
0c394e  mov r1,r4
0c3950  add r1,#0x6
0c3952  mov r2,[r1]
0c3954  ashr r2,#0x1
0c3956  add r5,r2
0c3958  mov [r4+#0x48],r5
0c395c  mov r4,[r0+#0xc]
0c3960  mov r5,[r4+#0x46]
0c3964  mov [r1],r5
0c3966  mov r4,[r0+#0xc]
0c396a  add r4,#0x2f
0c396e  movb RL5,[r4]
0c3970  addb RL5,#0x1
0c3972  movb [r4],RL5
0c3974  LAB_0c3974: mov r4,[r0+#0xc]
0c3978  add r4,#0x4a
0c397c  mov r12,[r4]
0c397e  mov r4,[r0+#0xc]
0c3982  mov r13,[r4+#0x48]
0c3986  movbz r14,0x1b1e
0c398a  shl r14,#0x8
0c398c  calls 0x0985e2
0c3990  mov r5,[r0+#0xc]
0c3994  add r5,#0x4a
0c3998  mov [r5],r4
0c399a  mov r12,#0x7264
0c399e  mov r13,0xd04a
0c39a2  calls 0x098116
0c39a6  movbz r14,RL4
0c39a8  shl r14,#0x8
0c39aa  mov r4,[r0+#0xc]
0c39ae  add r4,#0x4c
0c39b2  mov r12,[r4]
0c39b4  mov r4,[r0+#0xc]
0c39b8  mov r13,[r4+#0x46]
0c39bc  calls 0x0985e2
0c39c0  mov r5,[r0+#0xc]
0c39c4  add r5,#0x4c
0c39c8  mov [r5],r4
0c39ca  LAB_0c39ca: bxor 0xfd48.0x9,0xfd1e.0x0
0c39ce  add r0,#0x4
0c39d0  mov r6,[r0+]
0c39d2  mov r7,[r0+]
0c39d4  mov r8,[r0+]
0c39d6  mov r9,[r0+]
0c39d8  add r0,#0x2
0c39da  rets
*/
