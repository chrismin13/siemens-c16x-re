// lam_o2_down_circuit_test @ 0d7cd6  (1262 bytes)

/* rear O2 sensor circuit/load test SM (+0xC2, state 0xF520..0xF546, heater 0xF56E==4, writes 0xF52A
   used by rear heater PI 0c407a) (verified) */

void lam_o2_down_circuit_test(void)

{
  ushort uVar1;
  ushort uVar2;
  short *psVar3;
  short *psVar4;
  short sVar5;
  undefined1 uVar6;
  undefined2 uVar7;
  undefined2 uVar8;
  short sVar9;
  ushort uVar10;
  
  sVar5 = v_lam_obj_ptr;
  if (((((((v_eng_flags & 1) == 0) && ((v_eng_flags2 & 0x2000) != 0)) &&
        (uVar1 = v_lam_obj_ptr + 0xc0, (*(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) & 0x20) == 0)
        ) && ((uVar10 = v_lam_obj_ptr + 0x96,
              (*(ushort *)((uint3)(uVar10 & 0x3fff) + 0x70000) & 4) != 0 &&
              (v_air_flow_ref < c_o2_dn_ri_air_max)))) &&
      ((*(ushort *)((uint3)(v_lam_obj_ptr + 0xa2U & 0x3fff) + 0x70000) <
        *(ushort *)((uint3)(v_lam_obj_ptr + 0xa0U & 0x3fff) + 0x70000) &&
       (*(short *)((uint3)(v_lam_obj_ptr + 0x10eU & 0x3fff) + 0x70000) == 4)))) &&
     ((c_o2_dn_ri_cattemp_min < v_cat_temp_scaled || ((DAT_00fdac & 2) == 0)))) {
    uVar2 = v_lam_obj_ptr + 0xe4;
    if (*(short *)((uint3)(uVar2 & 0x3fff) + 0x70000) != 0) {
      *(short *)((uint3)(uVar2 & 0x3fff) + 0x70000) =
           *(short *)((uint3)(uVar2 & 0x3fff) + 0x70000) + -1;
    }
    if (*(short *)((uint3)(sVar5 + 0xd0U & 0x3fff) + 0x70000) != -1) {
      *(short *)((uint3)(sVar5 + 0xd0U & 0x3fff) + 0x70000) =
           *(short *)((uint3)(sVar5 + 0xd0U & 0x3fff) + 0x70000) + 1;
    }
    sVar9 = *(short *)((uint3)(sVar5 + 0xc2U & 0x3fff) + 0x70000);
    if (sVar9 == 0) {
      if ((*(ushort *)((uint3)(uVar10 & 0x3fff) + 0x70000) & 2) == 0) {
        psVar3 = (short *)(sVar5 + 0x98);
        if (*(ushort *)((uint3)(sVar5 + 0x9cU & 0x3fff) + 0x70000) <=
            *(ushort *)((uint3)((ushort)psVar3 & 0x3fff) + 0x70000)) {
          if (*(ushort *)((uint3)((ushort)psVar3 & 0x3fff) + 0x70000) <=
              *(ushort *)((uint3)(sVar5 + 0x9eU & 0x3fff) + 0x70000)) {
            return;
          }
          *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
               *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) & 0xfffc;
          if (*(short *)((uint3)(uVar2 & 0x3fff) + 0x70000) != 0) {
            return;
          }
          *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
               *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) & 0xfff7;
          return;
        }
        *(undefined1 *)((uint3)(sVar5 + 0xc6U & 0x3fff) + 0x70000) =
             *(undefined1 *)((uint3)(sVar5 + 0x6eU & 0x3fff) + 0x70000);
        if ((*(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) & 8) != 0) {
          return;
        }
        if (*(ushort *)((uint3)(sVar5 + 0x70U & 0x3fff) + 0x70000) < c_o2_dn_ri_cyc_min) {
          *(undefined1 *)((uint3)(sVar5 + 0xc5U & 0x3fff) + 0x70000) = 4;
          *(undefined1 *)((uint3)(sVar5 + 0xc4U & 0x3fff) + 0x70000) = 0x10;
        }
        else {
          lib_axis_set_a_u8(0xdcb,0x1c,*(undefined1 *)((uint3)(sVar5 + 0xc6U & 0x3fff) + 0x70000));
          uVar6 = lib_split1d_u8(0x1d18,0x1d);
          *(undefined1 *)((uint3)(sVar5 + 0xc5U & 0x3fff) + 0x70000) = uVar6;
          uVar6 = lib_split1d_u8(0x1d10,0x1d);
          *(undefined1 *)((uint3)(sVar5 + 0xc4U & 0x3fff) + 0x70000) = uVar6;
        }
        uVar7 = lib_sub_sat_u16(*(undefined2 *)((uint3)(sVar5 + 0xa0U & 0x3fff) + 0x70000),
                                *(undefined2 *)((uint3)(sVar5 + 0xa2U & 0x3fff) + 0x70000));
        uVar7 = lib_mul_u16_u8_shr7_sat(uVar7,c_o2_dn_ri_amp_k);
        uVar8 = lib_muldiv_u16_s16_u16_rnd_sat
                          (uVar7,c_o2_dn_ri_slope_hi_k,(short)m_inj_angle_run_data + 0x2a);
        *(undefined2 *)((uint3)(sVar5 + 0xd2U & 0x3fff) + 0x70000) = uVar8;
        uVar7 = lib_mul_u16_shr8_sat
                          (uVar7,(ushort)*(byte *)((uint3)(sVar5 + 0xc5U & 0x3fff) + 0x70000) << 6);
        uVar7 = lib_muldiv_u16_s16_u16_rnd_sat
                          (uVar7,c_o2_dn_ri_slope_lo_k,(short)m_inj_angle_run_data + 0x2a);
        psVar4 = (short *)(sVar5 + 0xd4);
        *(undefined2 *)((uint3)((ushort)psVar4 & 0x3fff) + 0x70000) = uVar7;
        sVar9 = lib_mul_s16_u8_shr8(*(undefined2 *)((uint3)(sVar5 + 0xa8U & 0x3fff) + 0x70000),
                                    c_o2_dn_ri_slope_pk_k);
        if (sVar9 != *psVar4 && *psVar4 <= sVar9) {
          *(short *)((uint3)((ushort)psVar4 & 0x3fff) + 0x70000) = sVar9;
        }
        if (((*(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) & 1) == 0) &&
           (*psVar4 <= *(short *)((uint3)(sVar5 + 0xa6U & 0x3fff) + 0x70000))) {
          *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
               *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) | 1;
          uVar10 = lib_add_sat_u16(*(undefined2 *)((uint3)(sVar5 + 0xa2U & 0x3fff) + 0x70000),
                                   c_o2_dn_ri_v_hi_tol);
          if ((uVar10 < (ushort)(*(short *)((uint3)((ushort)psVar3 & 0x3fff) + 0x70000) * 0x40)) ||
             (uVar10 = lib_sub_sat_u16(*(undefined2 *)((uint3)(sVar5 + 0xa2U & 0x3fff) + 0x70000),
                                       c_o2_dn_ri_v_lo_tol), (ushort)(*psVar3 * 0x40) < uVar10)) {
            *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
                 *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) & 0xfffd;
          }
          else {
            *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
                 *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) | 2;
          }
        }
        if ((*(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) & 2) == 0) {
          return;
        }
        if (*(short *)((uint3)(sVar5 + 0xa6U & 0x3fff) + 0x70000) < *psVar4) {
          return;
        }
        if (*(short *)((uint3)(sVar5 + 0xd2U & 0x3fff) + 0x70000) <
            *(short *)((uint3)(sVar5 + 0xa6U & 0x3fff) + 0x70000)) {
          return;
        }
        uVar10 = lib_mul_u16_shr8_sat
                           (c_o2_dn_ri_ripple_k,
                            (ushort)*(byte *)((uint3)(sVar5 + 0xc4U & 0x3fff) + 0x70000) << 4);
        if (uVar10 < *(ushort *)((uint3)(sVar5 + 0xaaU & 0x3fff) + 0x70000)) {
          return;
        }
        *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
             *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) | 4;
      }
      else {
        if (*(short *)((uint3)(uVar2 & 0x3fff) + 0x70000) != 0) {
          return;
        }
        *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
             *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) | 4;
        *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
             *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) & 0xfff7;
      }
      *(undefined2 *)((uint3)(sVar5 + 0xc2U & 0x3fff) + 0x70000) = 1;
      return;
    }
    if (sVar9 == 1) {
      *(undefined2 *)((uint3)(uVar2 & 0x3fff) + 0x70000) = c_o2_dn_ri_cooldown;
      *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
           *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) & 0xfffb;
      *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
           *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) | 8;
      DAT_00cd1a = c_o2_dn_ri_pulse_ms;
      DAT_00cd1b = c_o2_dn_ri_settle_ms;
      if (c_o2_dn_ri_pulse_ms != '\0') {
        v_nvm_flags = v_nvm_flags | 0x2000;
        DAT_00cd18 = 0;
        *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
             *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) | 0x10;
        *(undefined2 *)((uint3)(sVar5 + 0xc2U & 0x3fff) + 0x70000) = 2;
        return;
      }
    }
    else {
      if (sVar9 == 2) {
        if ((v_nvm_flags & 0x2000) != 0) {
          return;
        }
        *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
             *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) & 0xffef;
        uVar1 = DAT_00f694;
        if (DAT_00f694 < DAT_00f692) {
          *(undefined2 *)((uint3)(sVar5 + 0xccU & 0x3fff) + 0x70000) = 0;
        }
        else {
          sVar9 = DAT_00f694 - DAT_00f692;
          uVar7 = lib_mul_u16_shrn_sat(sVar9,0x793,0xe);
          uVar7 = lib_add_sat_u16(uVar1,uVar7);
          uVar7 = lib_sub_sat_u16(0x3db,uVar7);
          uVar7 = lib_muldiv_u16_rnd_sat(0x15f4,sVar9,uVar7);
          *(undefined2 *)((uint3)(sVar5 + 0xccU & 0x3fff) + 0x70000) = uVar7;
        }
        if (c_o2_dn_ri_filt_bypass == '\0') {
          lib_axis_set_a_u16((short)&ax_o2_dn_ri_temp_filt,0x1c,
                             *(undefined2 *)((uint3)(sVar5 + 0xccU & 0x3fff) + 0x70000));
          uVar7 = lib_split1d_u16(0x245c,0x1f);
          *(undefined2 *)((uint3)(sVar5 + 0xd6U & 0x3fff) + 0x70000) = uVar7;
          uVar7 = lib_mul_u16_u8_shr8(*(undefined2 *)((uint3)(sVar5 + 0xccU & 0x3fff) + 0x70000),
                                      -1 - c_o2_dn_ri_band_lo_pct);
          lib_axis_set_a_u16((short)&ax_o2_dn_ri_temp_filt,0x1c,uVar7);
          uVar7 = lib_split1d_u16(0x245c,0x1f);
          *(undefined2 *)((uint3)(sVar5 + 0xd8U & 0x3fff) + 0x70000) = uVar7;
          uVar7 = lib_mul_u16_u8_shr7_sat
                            (*(undefined2 *)((uint3)(sVar5 + 0xccU & 0x3fff) + 0x70000),
                             (c_o2_dn_ri_band_hi_pct + 0xff) / 2);
          lib_axis_set_a_u16((short)&ax_o2_dn_ri_temp_filt,0x1c,uVar7);
          uVar7 = lib_split1d_u16(0x245c,0x1f);
          uVar1 = sVar5 + 0xda;
          *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0x70000) = uVar7;
          uVar6 = (undefined1)c_o2_dn_ri_win_rate_rise;
          if (*(ushort *)((uint3)(sVar5 + 0xccU & 0x3fff) + 0x70000) <
              *(ushort *)((uint3)(sVar5 + 0xceU & 0x3fff) + 0x70000)) {
            uVar6 = (undefined1)c_o2_dn_ri_win_rate_fall;
          }
          uVar10 = lib_mul_u16_u8_shr8(*(undefined2 *)((uint3)(sVar5 + 0xd0U & 0x3fff) + 0x70000),
                                       uVar6);
          psVar3 = (short *)(sVar5 + 0xdc);
          *(undefined2 *)((uint3)(sVar5 + 0xdeU & 0x3fff) + 0x70000) =
               *(undefined2 *)((uint3)((ushort)psVar3 & 0x3fff) + 0x70000);
          psVar4 = (short *)(sVar5 + 0xe0);
          *(undefined2 *)((uint3)(sVar5 + 0xe2U & 0x3fff) + 0x70000) =
               *(undefined2 *)((uint3)((ushort)psVar4 & 0x3fff) + 0x70000);
          if (uVar10 < 100) {
            uVar10 = (uVar10 << 8) / 100;
            uVar7 = lib_lerp_s16(*(undefined2 *)((uint3)((ushort)psVar3 & 0x3fff) + 0x70000),
                                 *(undefined2 *)((uint3)(sVar5 + 0xd8U & 0x3fff) + 0x70000),
                                 uVar10 << 8);
            *(undefined2 *)((uint3)((ushort)psVar3 & 0x3fff) + 0x70000) = uVar7;
            uVar7 = lib_lerp_s16(*(undefined2 *)((uint3)((ushort)psVar4 & 0x3fff) + 0x70000),
                                 *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0x70000),uVar10 << 8);
            *(undefined2 *)((uint3)((ushort)psVar4 & 0x3fff) + 0x70000) = uVar7;
          }
          else {
            *(undefined2 *)((uint3)((ushort)psVar3 & 0x3fff) + 0x70000) =
                 *(undefined2 *)((uint3)(sVar5 + 0xd8U & 0x3fff) + 0x70000);
            *(undefined2 *)((uint3)((ushort)psVar4 & 0x3fff) + 0x70000) =
                 *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0x70000);
          }
          sVar9 = *(short *)((uint3)(sVar5 + 0xd6U & 0x3fff) + 0x70000);
          if ((sVar9 == *psVar3 || sVar9 < *psVar3) &&
             (*psVar4 <= *(short *)((uint3)(sVar5 + 0xd6U & 0x3fff) + 0x70000))) {
            *(undefined2 *)((uint3)(sVar5 + 0xcaU & 0x3fff) + 0x70000) =
                 *(undefined2 *)((uint3)(sVar5 + 0xccU & 0x3fff) + 0x70000);
            *(short *)((uint3)(sVar5 + 200U & 0x3fff) + 0x70000) =
                 *(short *)((uint3)(sVar5 + 200U & 0x3fff) + 0x70000) + 1;
            *(undefined2 *)((uint3)(sVar5 + 0xd0U & 0x3fff) + 0x70000) = 0;
          }
          else {
            *(undefined2 *)((uint3)((ushort)psVar3 & 0x3fff) + 0x70000) =
                 *(undefined2 *)((uint3)(sVar5 + 0xdeU & 0x3fff) + 0x70000);
            *(undefined2 *)((uint3)((ushort)psVar4 & 0x3fff) + 0x70000) =
                 *(undefined2 *)((uint3)(sVar5 + 0xe2U & 0x3fff) + 0x70000);
          }
          *(undefined2 *)((uint3)(sVar5 + 0xceU & 0x3fff) + 0x70000) =
               *(undefined2 *)((uint3)(sVar5 + 0xccU & 0x3fff) + 0x70000);
        }
        else {
          *(undefined2 *)((uint3)(sVar5 + 0xcaU & 0x3fff) + 0x70000) =
               *(undefined2 *)((uint3)(sVar5 + 0xccU & 0x3fff) + 0x70000);
          *(short *)((uint3)(sVar5 + 200U & 0x3fff) + 0x70000) =
               *(short *)((uint3)(sVar5 + 200U & 0x3fff) + 0x70000) + 1;
        }
        *(undefined2 *)((uint3)(sVar5 + 0xc2U & 0x3fff) + 0x70000) = 0;
        uVar7 = lib_map1d_u16_x16(0xa7b6,*(undefined2 *)((uint3)(sVar5 + 0xcaU & 0x3fff) + 0x70000))
        ;
        *(undefined2 *)((uint3)(sVar5 + 0xe6U & 0x3fff) + 0x70000) = uVar7;
        return;
      }
      *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
           *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) | 8;
      *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
           *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) & 0xffe8;
    }
  }
  else {
    *(undefined2 *)((uint3)(v_lam_obj_ptr + 0xe4U & 0x3fff) + 0x70000) = c_o2_dn_ri_cooldown;
    *(undefined2 *)((uint3)(sVar5 + 0xd0U & 0x3fff) + 0x70000) = 0xffff;
    uVar1 = sVar5 + 0xc0;
    *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
         *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) | 8;
    *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
         *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) & 0xffe8;
    DAT_00cd1a = '\0';
    DAT_00cd1b = 0;
  }
  *(undefined2 *)((uint3)(sVar5 + 0xc2U & 0x3fff) + 0x70000) = 0;
  return;
}


/* ---- disassembly ----
0d7cd6  mov [-r0],r9
0d7cd8  mov [-r0],r8
0d7cda  mov [-r0],r7
0d7cdc  mov [-r0],r6
0d7cde  mov r9,0xf5ec
0d7ce2  jnb 0xfdbe.0x0,0x0d7cea
0d7ce6  jmpa cc_UC,0x0d8186
0d7cea  LAB_0d7cea: jb 0xfdc2.0xd,0x0d7cf2
0d7cee  jmpa cc_UC,0x0d8186
0d7cf2  LAB_0d7cf2: mov r6,r9
0d7cf4  add r6,#0xc0
0d7cf8  mov r12,[r6]
0d7cfa  jnb r12.0x5,0x0d7d02
0d7cfe  jmpa cc_UC,0x0d8186
0d7d02  LAB_0d7d02: mov r13,r9
0d7d04  add r13,#0x96
0d7d08  mov r12,[r13]
0d7d0a  jb r12.0x2,0x0d7d12
0d7d0e  jmpa cc_UC,0x0d8186
0d7d12  LAB_0d7d12: mov r12,0xd6e4
0d7d16  cmp r12,0x62e
0d7d1a  jmpa cc_NC,0x0d8186
0d7d1e  mov r14,[r9+#0xa2]
0d7d22  mov r15,[r9+#0xa0]
0d7d26  cmp r14,r15
0d7d28  jmpa cc_NC,0x0d8186
0d7d2c  mov r14,[r9+#0x10e]
0d7d30  cmp r14,#0x4
0d7d32  jmpa cc_NE,0x0d8186
0d7d36  mov r14,0xe45c
0d7d3a  cmp r14,0x7b2
0d7d3e  jmpr cc_UGT,0x0d7d48
0d7d40  jnb 0xfdac.0x1,0x0d7d48
0d7d44  jmpa cc_UC,0x0d8186
0d7d48  LAB_0d7d48: mov r12,r9
0d7d4a  add r12,#0xe4
0d7d4e  mov r8,[r12]
0d7d50  jmpr cc_EQ,0x0d7d58
0d7d52  mov r8,[r12]
0d7d54  sub r8,#0x1
0d7d56  mov [r12],r8
0d7d58  LAB_0d7d58: mov r8,[r9+#0xd0]
0d7d5c  cmp r8,#0xffff
0d7d60  jmpr cc_NC,0x0d7d6e
0d7d62  mov r8,r9
0d7d64  add r8,#0xd0
0d7d68  mov r7,[r8]
0d7d6a  add r7,#0x1
0d7d6c  mov [r8],r7
0d7d6e  LAB_0d7d6e: mov r8,[r9+#0xc2]
0d7d72  jmpr cc_EQ,0x0d7d84
0d7d74  cmp r8,#0x1
0d7d76  jmpa cc_EQ,0x0d7f40
0d7d7a  cmp r8,#0x2
0d7d7c  jmpa cc_EQ,0x0d7f82
0d7d80  jmpa cc_UC,0x0d8174
0d7d84  LAB_0d7d84: mov r8,[r13]
0d7d86  jnb r8.0x1,0x0d7d8e
0d7d8a  jmpa cc_UC,0x0d7f22
0d7d8e  LAB_0d7d8e: mov r7,r9
0d7d90  add r7,#0x98
0d7d94  mov r8,[r7]
0d7d96  mov r13,[r9+#0x9c]
0d7d9a  cmp r8,r13
0d7d9c  jmpa cc_NC,0x0d7efc
0d7da0  movb RL1,[r9+#0x6e]
0d7da4  mov r12,r9
0d7da6  add r12,#0xc6
0d7daa  movb [r12],RL1
0d7dac  mov r8,[r6]
0d7dae  jnb r8.0x3,0x0d7db6
0d7db2  jmpa cc_UC,0x0d81ba
0d7db6  LAB_0d7db6: mov r8,[r9+#0x70]
0d7dba  cmp r8,0x550
0d7dbe  jmpr cc_C,0x0d7df4
0d7dc0  mov r8,r12
0d7dc2  mov r12,#0xdcb
0d7dc6  mov r13,#0x1c
0d7dca  movb RL1,[r8]
0d7dcc  movbz r14,RL1
0d7dce  calls 0x0a3002
0d7dd2  mov r12,#0x1d18
0d7dd6  mov r13,#0x1d
0d7dda  calls 0x0a3168
0d7dde  movb [r9+#0xc5],RL4
0d7de2  mov r12,#0x1d10
0d7de6  mov r13,#0x1d
0d7dea  calls 0x0a3168
0d7dee  movb [r9+#0xc4],RL4
0d7df2  jmpr cc_UC,0x0d7e02
0d7df4  LAB_0d7df4: movb RL1,#0x4
0d7df6  movb [r9+#0xc5],RL1
0d7dfa  movb RL2,#0x10
0d7dfe  movb [r9+#0xc4],RL2
0d7e02  LAB_0d7e02: mov r12,[r9+#0xa0]
0d7e06  mov r13,[r9+#0xa2]
0d7e0a  calls 0x0a4eb2
0d7e0e  mov r12,r4
0d7e10  movbz r13,0x18f
0d7e14  calls 0x0a4b2a
0d7e18  mov r8,r4
0d7e1a  mov r12,r8
0d7e1c  mov r13,0x8f4
0d7e20  mov r14,#0x3333
0d7e24  calls 0x0a45be
0d7e28  mov [r9+#0xd2],r4
0d7e2c  mov r12,r8
0d7e2e  movb RL1,[r9+#0xc5]
0d7e32  movbz r13,RL1
0d7e34  shl r13,#0x6
0d7e36  calls 0x0a4b02
0d7e3a  mov r12,r4
0d7e3c  mov r13,0x8f6
0d7e40  mov r14,#0x3333
0d7e44  calls 0x0a45be
0d7e48  mov r8,r9
0d7e4a  add r8,#0xd4
0d7e4e  mov [r8],r4
0d7e50  mov r12,[r9+#0xa8]
0d7e54  movbz r13,0x180
0d7e58  calls 0x0a4970
0d7e5c  mov r12,r4
0d7e5e  mov r1,r8
0d7e60  cmp r12,[r1]
0d7e62  jmpr cc_SLE,0x0d7e66
0d7e64  mov [r8],r12
0d7e66  LAB_0d7e66: mov r12,[r6]
0d7e68  jb r12.0x0,0x0d7eb4
0d7e6c  mov r12,[r9+#0xa6]
0d7e70  mov r1,r8
0d7e72  cmp r12,[r1]
0d7e74  jmpr cc_SLT,0x0d7eb4
0d7e76  mov r12,[r6]
0d7e78  or r12,#0x1
0d7e7a  mov [r6],r12
0d7e7c  mov r12,[r9+#0xa2]
0d7e80  mov r13,0x878
0d7e84  calls 0x0a42e6
0d7e88  mov r12,[r7]
0d7e8a  shl r12,#0x6
0d7e8c  cmp r4,r12
0d7e8e  jmpr cc_C,0x0d7eac
0d7e90  mov r12,[r9+#0xa2]
0d7e94  mov r13,0x874
0d7e98  calls 0x0a4eb2
0d7e9c  mov r7,[r7]
0d7e9e  shl r7,#0x6
0d7ea0  cmp r4,r7
0d7ea2  jmpr cc_UGT,0x0d7eac
0d7ea4  mov r7,[r6]
0d7ea6  or r7,#0x2
0d7ea8  mov [r6],r7
0d7eaa  jmpr cc_UC,0x0d7eb4
0d7eac  LAB_0d7eac: mov r7,[r6]
0d7eae  and r7,#0xfffd
0d7eb2  mov [r6],r7
0d7eb4  LAB_0d7eb4: mov r7,[r6]
0d7eb6  jb r7.0x1,0x0d7ebe
0d7eba  jmpa cc_UC,0x0d81ba
0d7ebe  LAB_0d7ebe: mov r12,r9
0d7ec0  add r12,#0xa6
0d7ec4  mov r7,[r12]
0d7ec6  mov r1,r8
0d7ec8  cmp r7,[r1]
0d7eca  jmpa cc_SLT,0x0d81ba
0d7ece  mov r8,[r12]
0d7ed0  mov r7,[r9+#0xd2]
0d7ed4  cmp r8,r7
0d7ed6  jmpa cc_SGT,0x0d81ba
0d7eda  mov r12,0x56e
0d7ede  movb RL7,[r9+#0xc4]
0d7ee2  movbz r13,RL7
0d7ee4  shl r13,#0x4
0d7ee6  calls 0x0a4b02
0d7eea  mov r8,[r9+#0xaa]
0d7eee  cmp r4,r8
0d7ef0  jmpa cc_C,0x0d81ba
0d7ef4  mov r8,[r6]
0d7ef6  or r8,#0x4
0d7ef8  mov [r6],r8
0d7efa  jmpr cc_UC,0x0d7f36
0d7efc  LAB_0d7efc: mov r8,[r7]
0d7efe  mov r7,[r9+#0x9e]
0d7f02  cmp r8,r7
0d7f04  jmpa cc_ULE,0x0d81ba
0d7f08  mov r8,[r6]
0d7f0a  and r8,#0xfffc
0d7f0e  mov [r6],r8
0d7f10  mov r8,[r12]
0d7f12  jmpa cc_NE,0x0d81ba
0d7f16  mov r8,[r6]
0d7f18  and r8,#0xfff7
0d7f1c  mov [r6],r8
0d7f1e  jmpa cc_UC,0x0d81ba
0d7f22  LAB_0d7f22: mov r8,[r12]
0d7f24  jmpa cc_NE,0x0d81ba
0d7f28  mov r8,[r6]
0d7f2a  or r8,#0x4
0d7f2c  mov [r6],r8
0d7f2e  mov r8,[r6]
0d7f30  and r8,#0xfff7
0d7f34  mov [r6],r8
0d7f36  LAB_0d7f36: mov r8,#0x1
0d7f38  mov [r9+#0xc2],r8
0d7f3c  jmpa cc_UC,0x0d81ba
0d7f40  LAB_0d7f40: mov [r12],0x6fa
0d7f44  mov r8,[r6]
0d7f46  and r8,#0xfffb
0d7f4a  mov [r6],r8
0d7f4c  mov r8,[r6]
0d7f4e  or r8,#0x8
0d7f52  mov [r6],r8
0d7f54  movb RL7,0x2e2
0d7f58  movb 0xcd1a,RL7
0d7f5c  movb RL1,0x2e0
0d7f60  movb 0xcd1b,RL1
0d7f64  cmpb RL7,#0x0
0d7f66  jmpa cc_ULE,0x0d81b4
0d7f6a  bset 0xfd84.0xd
0d7f6c  movb 0xcd18,0xff1c
0d7f70  mov r8,[r6]
0d7f72  or r8,#0x10
0d7f76  mov [r6],r8
0d7f78  mov r8,#0x2
0d7f7a  mov [r9+#0xc2],r8
0d7f7e  jmpa cc_UC,0x0d81ba
0d7f82  LAB_0d7f82: jnb 0xfd84.0xd,0x0d7f8a
0d7f86  jmpa cc_UC,0x0d81ba
0d7f8a  LAB_0d7f8a: mov r8,[r6]
0d7f8c  and r8,#0xffef
0d7f90  mov [r6],r8
0d7f92  mov r13,0xf694
0d7f96  mov r12,0xf692
0d7f9a  cmp r13,r12
0d7f9c  jmpr cc_C,0x0d7fd4
0d7f9e  mov r8,r13
0d7fa0  sub r8,r12
0d7fa2  mov r6,r13
0d7fa4  mov r12,r8
0d7fa6  mov r13,#0x793
0d7faa  mov r14,#0xe
0d7fac  calls 0x0a4b52
0d7fb0  mov r13,r4
0d7fb2  mov r12,r6
0d7fb4  calls 0x0a42e6
0d7fb8  mov r13,r4
0d7fba  mov r12,#0x3db
0d7fbe  calls 0x0a4eb2
0d7fc2  mov r14,r4
0d7fc4  mov r12,#0x15f4
0d7fc8  mov r13,r8
0d7fca  calls 0x0a461a
0d7fce  mov [r9+#0xcc],r4
0d7fd2  jmpr cc_UC,0x0d7fda
0d7fd4  LAB_0d7fd4: mov r8,#0x0
0d7fd6  mov [r9+#0xcc],r8
0d7fda  LAB_0d7fda: movb RL6,0x49e
0d7fde  jmpa cc_NE,0x0d8148
0d7fe2  mov r12,#0x13d2
0d7fe6  mov r13,#0x1c
0d7fea  mov r14,[r9+#0xcc]
0d7fee  calls 0x0a30b6
0d7ff2  mov r12,#0x245c
0d7ff6  mov r13,#0x1f
0d7ffa  calls 0x0a31a0
0d7ffe  mov [r9+#0xd6],r4
0d8002  mov r12,[r9+#0xcc]
0d8006  movb RL6,#0xff
0d800a  subb RL6,0x183
0d800e  movbz r13,RL6
0d8010  calls 0x0a4b1a
0d8014  mov r8,r4
0d8016  mov r12,#0x13d2
0d801a  mov r13,#0x1c
0d801e  mov r14,r8
0d8020  calls 0x0a30b6
0d8024  mov r12,#0x245c
0d8028  mov r13,#0x1f
0d802c  calls 0x0a31a0
0d8030  mov [r9+#0xd8],r4
0d8034  mov r12,[r9+#0xcc]
0d8038  movbz r13,0x185
0d803c  add r13,#0xff
0d8040  mov r6,r13
0d8042  shr r13,#0xf
0d8044  add r13,r6
0d8046  ashr r13,#0x1
0d8048  calls 0x0a4b2a
0d804c  mov r8,r4
0d804e  mov r12,#0x13d2
0d8052  mov r13,#0x1c
0d8056  mov r14,r8
0d8058  calls 0x0a30b6
0d805c  mov r12,#0x245c
0d8060  mov r13,#0x1f
0d8064  calls 0x0a31a0
0d8068  mov r12,r9
0d806a  add r12,#0xda
0d806e  mov [r12],r4
0d8070  mov r8,[r9+#0xcc]
0d8074  mov r6,[r9+#0xce]
0d8078  cmp r8,r6
0d807a  jmpr cc_C,0x0d8082
0d807c  movb RL1,0x135
0d8080  jmpr cc_UC,0x0d8086
0d8082  LAB_0d8082: movb RL1,0x137
0d8086  LAB_0d8086: mov r6,r1
0d8088  mov r7,r12
0d808a  mov r12,[r9+#0xd0]
0d808e  mov r1,r6
0d8090  movbz r13,RL1
0d8092  calls 0x0a4b1a
0d8096  mov r8,r4
0d8098  mov r12,r7
0d809a  mov r7,r9
0d809c  add r7,#0xdc
0d80a0  mov r14,r9
0d80a2  add r14,#0xde
0d80a6  mov [r14],[r7]
0d80a8  mov r6,r9
0d80aa  add r6,#0xe0
0d80ae  mov r13,r9
0d80b0  add r13,#0xe2
0d80b4  mov [r13],[r6]
0d80b6  cmp r8,#0x63
0d80ba  jmpr cc_ULE,0x0d80c6
0d80bc  mov r8,[r9+#0xd8]
0d80c0  mov [r7],r8
0d80c2  mov [r6],[r12]
0d80c4  jmpr cc_UC,0x0d810a
0d80c6  LAB_0d80c6: shl r8,#0x8
0d80c8  mov r15,#0x64
0d80cc  mov 0xfe0e,r8
0d80d0  divu r15
0d80d2  mov r8,0xfe0e
0d80d6  mov [-r0],r14
0d80d8  mov [-r0],r13
0d80da  mov [-r0],r12
0d80dc  mov r12,[r7]
0d80de  mov r13,[r9+#0xd8]
0d80e2  mov r14,r8
0d80e4  shl r14,#0x8
0d80e6  calls 0x0a4352
0d80ea  mov [r7],r4
0d80ec  mov r12,[r0+]
0d80ee  mov r13,[r0+]
0d80f0  mov r14,[r0+]
0d80f2  mov [-r0],r13
0d80f4  mov [-r0],r14
0d80f6  mov r15,r12
0d80f8  mov r12,[r6]
0d80fa  mov r13,[r15]
0d80fc  mov r14,r8
0d80fe  shl r14,#0x8
0d8100  calls 0x0a4352
0d8104  mov [r6],r4
0d8106  mov r14,[r0+]
0d8108  mov r13,[r0+]
0d810a  LAB_0d810a: mov r8,[r9+#0xd6]
0d810e  mov r1,r7
0d8110  cmp r8,[r1]
0d8112  jmpr cc_SGT,0x0d813a
0d8114  mov r8,[r9+#0xd6]
0d8118  mov r1,r6
0d811a  cmp r8,[r1]
0d811c  jmpr cc_SLT,0x0d813a
0d811e  mov r8,[r9+#0xcc]
0d8122  mov [r9+#0xca],r8
0d8126  mov r8,r9
0d8128  add r8,#0xc8
0d812c  mov r6,[r8]
0d812e  add r6,#0x1
0d8130  mov [r8],r6
0d8132  mov r8,#0x0
0d8134  mov [r9+#0xd0],r8
0d8138  jmpr cc_UC,0x0d813e
0d813a  LAB_0d813a: mov [r7],[r14]
0d813c  mov [r6],[r13]
0d813e  LAB_0d813e: mov r8,[r9+#0xcc]
0d8142  mov [r9+#0xce],r8
0d8146  jmpr cc_UC,0x0d815c
0d8148  LAB_0d8148: mov r8,[r9+#0xcc]
0d814c  mov [r9+#0xca],r8
0d8150  mov r8,r9
0d8152  add r8,#0xc8
0d8156  mov r6,[r8]
0d8158  add r6,#0x1
0d815a  mov [r8],r6
0d815c  LAB_0d815c: mov r8,#0x0
0d815e  mov [r9+#0xc2],r8
0d8162  mov r12,#0xa7b6
0d8166  mov r13,[r9+#0xca]
0d816a  calls 0x0a363a
0d816e  mov [r9+#0xe6],r4
0d8172  jmpr cc_UC,0x0d81ba
0d8174  LAB_0d8174: mov r8,[r6]
0d8176  or r8,#0x8
0d817a  mov [r6],r8
0d817c  mov r8,[r6]
0d817e  and r8,#0xffe8
0d8182  mov [r6],r8
0d8184  jmpr cc_UC,0x0d81b4
0d8186  LAB_0d8186: mov r8,0x6fa
0d818a  mov [r9+#0xe4],r8
0d818e  mov r8,#0xffff
0d8192  mov [r9+#0xd0],r8
0d8196  mov r12,r9
0d8198  add r12,#0xc0
0d819c  mov r6,[r12]
0d819e  or r6,#0x8
0d81a2  mov [r12],r6
0d81a4  mov r6,[r12]
0d81a6  and r6,#0xffe8
0d81aa  mov [r12],r6
0d81ac  movb 0xcd1a,0xff1c
0d81b0  movb 0xcd1b,0xff1c
0d81b4  LAB_0d81b4: mov r8,#0x0
0d81b6  mov [r9+#0xc2],r8
0d81ba  LAB_0d81ba: mov r6,[r0+]
0d81bc  mov r7,[r0+]
0d81be  mov r8,[r0+]
0d81c0  mov r9,[r0+]
0d81c2  rets
*/
