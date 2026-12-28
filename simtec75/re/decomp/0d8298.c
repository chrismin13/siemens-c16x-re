// lam_o2_up_circuit_test @ 0d8298  (1242 bytes)

/* front O2 sensor circuit/load test SM (+0xEA, state 0xF548..0xF56C, heater 0xD6C8==4, writes
   0xF54E/0xF56C used by P0030 0ca774) (verified) */

void lam_o2_up_circuit_test(void)

{
  ushort uVar1;
  short *psVar2;
  short *psVar3;
  short sVar4;
  undefined1 uVar5;
  undefined2 uVar6;
  undefined2 uVar7;
  short sVar8;
  ushort uVar9;
  
  sVar4 = v_lam_obj_ptr;
  if (((((((v_eng_flags & 1) == 0) && ((v_eng_flags2 & 0x2000) != 0)) &&
        (uVar1 = v_lam_obj_ptr + 0xe8, (*(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) & 0x20) == 0)
        ) && (((v_eng_flags & 0x20) == 0 &&
              (*(ushort *)((uint3)(v_lam_obj_ptr + 0x74U & 0x3fff) + 0x70000) <
               *(ushort *)((uint3)(v_lam_obj_ptr + 0x72U & 0x3fff) + 0x70000))))) &&
      ((v_air_flow_ref < c_o2_up_ri_air_max &&
       (((DAT_00fdaa & 0x4000) == 0 || (c_o2_up_ri_exhtemp_min < v_exh_temp)))))) &&
     (v_o2h_front_state == 4)) {
    uVar9 = v_lam_obj_ptr + 0x10a;
    if (*(short *)((uint3)(uVar9 & 0x3fff) + 0x70000) != 0) {
      *(short *)((uint3)(uVar9 & 0x3fff) + 0x70000) =
           *(short *)((uint3)(uVar9 & 0x3fff) + 0x70000) + -1;
    }
    if (*(short *)((uint3)(sVar4 + 0xf6U & 0x3fff) + 0x70000) != -1) {
      *(short *)((uint3)(sVar4 + 0xf6U & 0x3fff) + 0x70000) =
           *(short *)((uint3)(sVar4 + 0xf6U & 0x3fff) + 0x70000) + 1;
    }
    sVar8 = *(short *)((uint3)(sVar4 + 0xeaU & 0x3fff) + 0x70000);
    if (sVar8 == 0) {
      if ((*(ushort *)((uint3)(sVar4 + 0x68U & 0x3fff) + 0x70000) & 0x20) == 0) {
        psVar2 = (short *)(sVar4 + 0x6a);
        if (*(ushort *)((uint3)(sVar4 + 0x76U & 0x3fff) + 0x70000) <=
            *(ushort *)((uint3)((ushort)psVar2 & 0x3fff) + 0x70000)) {
          if (*(ushort *)((uint3)((ushort)psVar2 & 0x3fff) + 0x70000) <=
              *(ushort *)((uint3)(sVar4 + 0x78U & 0x3fff) + 0x70000)) {
            return;
          }
          *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
               *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) & 0xfffc;
          if (*(short *)((uint3)(uVar9 & 0x3fff) + 0x70000) != 0) {
            return;
          }
          *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
               *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) & 0xfff7;
          return;
        }
        if ((*(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) & 8) != 0) {
          return;
        }
        if (*(ushort *)((uint3)(sVar4 + 0x70U & 0x3fff) + 0x70000) < c_o2_up_ri_cyc_min) {
          *(undefined1 *)((uint3)(sVar4 + 0xedU & 0x3fff) + 0x70000) = 4;
          *(undefined1 *)((uint3)(sVar4 + 0xecU & 0x3fff) + 0x70000) = 0x10;
        }
        else {
          lib_axis_set_a_u8(0xdcb,0x1c,*(undefined1 *)((uint3)(sVar4 + 0x6eU & 0x3fff) + 0x70000));
          uVar5 = lib_split1d_u8(0x1d28,0x1d);
          *(undefined1 *)((uint3)(sVar4 + 0xedU & 0x3fff) + 0x70000) = uVar5;
          uVar5 = lib_split1d_u8(0x1d20,0x1d);
          *(undefined1 *)((uint3)(sVar4 + 0xecU & 0x3fff) + 0x70000) = uVar5;
        }
        uVar6 = lib_sub_sat_u16(*(undefined2 *)((uint3)(sVar4 + 0x72U & 0x3fff) + 0x70000),
                                *(undefined2 *)((uint3)(sVar4 + 0x74U & 0x3fff) + 0x70000));
        uVar6 = lib_mul_u16_u8_shr7_sat(uVar6,c_o2_up_ri_amp_k);
        uVar7 = lib_muldiv_u16_s16_u16_rnd_sat
                          (uVar6,c_o2_up_ri_slope_hi_k,(short)m_inj_angle_run_data + 0x2a);
        *(undefined2 *)((uint3)(sVar4 + 0xf8U & 0x3fff) + 0x70000) = uVar7;
        uVar6 = lib_mul_u16_shr8_sat
                          (uVar6,(ushort)*(byte *)((uint3)(sVar4 + 0xedU & 0x3fff) + 0x70000) << 6);
        uVar6 = lib_muldiv_u16_s16_u16_rnd_sat
                          (uVar6,c_o2_up_ri_slope_lo_k,(short)m_inj_angle_run_data + 0x2a);
        psVar3 = (short *)(sVar4 + 0xfa);
        *(undefined2 *)((uint3)((ushort)psVar3 & 0x3fff) + 0x70000) = uVar6;
        sVar8 = lib_mul_s16_u8_shr8(*(undefined2 *)((uint3)(sVar4 + 0x7eU & 0x3fff) + 0x70000),
                                    c_o2_up_ri_slope_pk_k);
        if (sVar8 != *psVar3 && *psVar3 <= sVar8) {
          *(short *)((uint3)((ushort)psVar3 & 0x3fff) + 0x70000) = sVar8;
        }
        if (((*(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) & 1) == 0) &&
           (*psVar3 <= *(short *)((uint3)(sVar4 + 0x7cU & 0x3fff) + 0x70000))) {
          *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
               *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) | 1;
          uVar9 = lib_add_sat_u16(*(undefined2 *)((uint3)(sVar4 + 0x74U & 0x3fff) + 0x70000),
                                  c_o2_up_ri_v_hi_tol);
          if ((uVar9 < (ushort)(*(short *)((uint3)((ushort)psVar2 & 0x3fff) + 0x70000) * 0x40)) ||
             (uVar9 = lib_sub_sat_u16(*(undefined2 *)((uint3)(sVar4 + 0x74U & 0x3fff) + 0x70000),
                                      c_o2_up_ri_v_lo_tol), (ushort)(*psVar2 * 0x40) < uVar9)) {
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
        if (*(short *)((uint3)(sVar4 + 0x7cU & 0x3fff) + 0x70000) < *psVar3) {
          return;
        }
        if (*(short *)((uint3)(sVar4 + 0xf8U & 0x3fff) + 0x70000) <
            *(short *)((uint3)(sVar4 + 0x7cU & 0x3fff) + 0x70000)) {
          return;
        }
        uVar9 = lib_mul_u16_shr8_sat
                          (c_o2_up_ri_ripple_k,
                           (ushort)*(byte *)((uint3)(sVar4 + 0xecU & 0x3fff) + 0x70000) << 4);
        if (uVar9 < *(ushort *)((uint3)(sVar4 + 0x80U & 0x3fff) + 0x70000)) {
          return;
        }
        *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
             *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) | 4;
      }
      else {
        if (*(short *)((uint3)(uVar9 & 0x3fff) + 0x70000) != 0) {
          return;
        }
        *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
             *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) | 4;
        *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
             *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) & 0xfff7;
      }
      *(undefined2 *)((uint3)(sVar4 + 0xeaU & 0x3fff) + 0x70000) = 1;
      return;
    }
    if (sVar8 == 1) {
      *(undefined2 *)((uint3)(uVar9 & 0x3fff) + 0x70000) = c_o2_up_ri_cooldown;
      *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
           *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) & 0xfffb;
      *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
           *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) | 8;
      DAT_00cd1e = c_o2_up_ri_pulse_ms;
      DAT_00cd1f = c_o2_up_ri_settle_ms;
      if (c_o2_up_ri_pulse_ms != '\0') {
        v_nvm_flags = v_nvm_flags | 0x4000;
        DAT_00cd1c = 0;
        *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
             *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) | 0x10;
        *(undefined2 *)((uint3)(sVar4 + 0xeaU & 0x3fff) + 0x70000) = 2;
        return;
      }
    }
    else {
      if (sVar8 == 2) {
        if ((v_nvm_flags & 0x4000) != 0) {
          return;
        }
        *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
             *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) & 0xffef;
        uVar1 = DAT_00f698;
        if (DAT_00f696 < DAT_00f698) {
          sVar8 = DAT_00f698 - DAT_00f696;
          uVar6 = lib_mul_u16_shrn_sat(sVar8,0x793,0xe);
          uVar6 = lib_add_sat_u16(uVar1,uVar6);
          uVar6 = lib_sub_sat_u16(0x3db,uVar6);
          uVar6 = lib_muldiv_u16_rnd_sat(0x15f4,sVar8,uVar6);
          *(undefined2 *)((uint3)(sVar4 + 0xf2U & 0x3fff) + 0x70000) = uVar6;
        }
        else {
          *(undefined2 *)((uint3)(sVar4 + 0xf2U & 0x3fff) + 0x70000) = 0;
        }
        if (c_o2_up_ri_filt_bypass == '\0') {
          lib_axis_set_a_u16((short)&ax_o2_up_ri_temp_filt,0x1c,
                             *(undefined2 *)((uint3)(sVar4 + 0xf2U & 0x3fff) + 0x70000));
          uVar6 = lib_split1d_u16(0x246c,0x1f);
          *(undefined2 *)((uint3)(sVar4 + 0xfcU & 0x3fff) + 0x70000) = uVar6;
          uVar6 = lib_mul_u16_u8_shr8(*(undefined2 *)((uint3)(sVar4 + 0xf2U & 0x3fff) + 0x70000),
                                      -1 - c_o2_up_ri_band_lo_pct);
          lib_axis_set_a_u16((short)&ax_o2_up_ri_temp_filt,0x1c,uVar6);
          uVar6 = lib_split1d_u16(0x246c,0x1f);
          *(undefined2 *)((uint3)(sVar4 + 0xfeU & 0x3fff) + 0x70000) = uVar6;
          uVar6 = lib_mul_u16_u8_shr7_sat
                            (*(undefined2 *)((uint3)(sVar4 + 0xf2U & 0x3fff) + 0x70000),
                             (c_o2_up_ri_band_hi_pct + 0xff) / 2);
          lib_axis_set_a_u16((short)&ax_o2_up_ri_temp_filt,0x1c,uVar6);
          uVar6 = lib_split1d_u16(0x246c,0x1f);
          uVar1 = sVar4 + 0x100;
          *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0x70000) = uVar6;
          uVar5 = c_o2_dn_ri_win_rate_rise._1_1_;
          if (*(ushort *)((uint3)(sVar4 + 0xf2U & 0x3fff) + 0x70000) <
              *(ushort *)((uint3)(sVar4 + 0xf4U & 0x3fff) + 0x70000)) {
            uVar5 = c_o2_dn_ri_win_rate_fall._1_1_;
          }
          uVar9 = lib_mul_u16_u8_shr8(*(undefined2 *)((uint3)(sVar4 + 0xf6U & 0x3fff) + 0x70000),
                                      uVar5);
          psVar2 = (short *)(sVar4 + 0x102);
          *(undefined2 *)((uint3)(sVar4 + 0x104U & 0x3fff) + 0x70000) =
               *(undefined2 *)((uint3)((ushort)psVar2 & 0x3fff) + 0x70000);
          psVar3 = (short *)(sVar4 + 0x106);
          *(undefined2 *)((uint3)(sVar4 + 0x108U & 0x3fff) + 0x70000) =
               *(undefined2 *)((uint3)((ushort)psVar3 & 0x3fff) + 0x70000);
          if (uVar9 < 100) {
            uVar9 = (uVar9 << 8) / 100;
            uVar6 = lib_lerp_s16(*(undefined2 *)((uint3)((ushort)psVar2 & 0x3fff) + 0x70000),
                                 *(undefined2 *)((uint3)(sVar4 + 0xfeU & 0x3fff) + 0x70000),
                                 uVar9 << 8);
            *(undefined2 *)((uint3)((ushort)psVar2 & 0x3fff) + 0x70000) = uVar6;
            uVar6 = lib_lerp_s16(*(undefined2 *)((uint3)((ushort)psVar3 & 0x3fff) + 0x70000),
                                 *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0x70000),uVar9 << 8);
            *(undefined2 *)((uint3)((ushort)psVar3 & 0x3fff) + 0x70000) = uVar6;
          }
          else {
            *(undefined2 *)((uint3)((ushort)psVar2 & 0x3fff) + 0x70000) =
                 *(undefined2 *)((uint3)(sVar4 + 0xfeU & 0x3fff) + 0x70000);
            *(undefined2 *)((uint3)((ushort)psVar3 & 0x3fff) + 0x70000) =
                 *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0x70000);
          }
          sVar8 = *(short *)((uint3)(sVar4 + 0xfcU & 0x3fff) + 0x70000);
          if ((sVar8 == *psVar2 || sVar8 < *psVar2) &&
             (*psVar3 <= *(short *)((uint3)(sVar4 + 0xfcU & 0x3fff) + 0x70000))) {
            *(undefined2 *)((uint3)(sVar4 + 0xf0U & 0x3fff) + 0x70000) =
                 *(undefined2 *)((uint3)(sVar4 + 0xf2U & 0x3fff) + 0x70000);
            *(short *)((uint3)(sVar4 + 0xeeU & 0x3fff) + 0x70000) =
                 *(short *)((uint3)(sVar4 + 0xeeU & 0x3fff) + 0x70000) + 1;
            *(undefined2 *)((uint3)(sVar4 + 0xf6U & 0x3fff) + 0x70000) = 0;
          }
          else {
            *(undefined2 *)((uint3)((ushort)psVar2 & 0x3fff) + 0x70000) =
                 *(undefined2 *)((uint3)(sVar4 + 0x104U & 0x3fff) + 0x70000);
            *(undefined2 *)((uint3)((ushort)psVar3 & 0x3fff) + 0x70000) =
                 *(undefined2 *)((uint3)(sVar4 + 0x108U & 0x3fff) + 0x70000);
          }
          *(undefined2 *)((uint3)(sVar4 + 0xf4U & 0x3fff) + 0x70000) =
               *(undefined2 *)((uint3)(sVar4 + 0xf2U & 0x3fff) + 0x70000);
        }
        else {
          *(undefined2 *)((uint3)(sVar4 + 0xf0U & 0x3fff) + 0x70000) =
               *(undefined2 *)((uint3)(sVar4 + 0xf2U & 0x3fff) + 0x70000);
          *(short *)((uint3)(sVar4 + 0xeeU & 0x3fff) + 0x70000) =
               *(short *)((uint3)(sVar4 + 0xeeU & 0x3fff) + 0x70000) + 1;
        }
        *(undefined2 *)((uint3)(sVar4 + 0xeaU & 0x3fff) + 0x70000) = 0;
        uVar6 = lib_map1d_u16_x16(0xa7be,*(undefined2 *)((uint3)(sVar4 + 0xf0U & 0x3fff) + 0x70000))
        ;
        *(undefined2 *)((uint3)(sVar4 + 0x10cU & 0x3fff) + 0x70000) = uVar6;
        return;
      }
      *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
           *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) | 8;
      *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
           *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) & 0xffe8;
    }
  }
  else {
    *(undefined2 *)((uint3)(v_lam_obj_ptr + 0x10aU & 0x3fff) + 0x70000) = c_o2_up_ri_cooldown;
    *(undefined2 *)((uint3)(sVar4 + 0xf6U & 0x3fff) + 0x70000) = 0xffff;
    uVar1 = sVar4 + 0xe8;
    *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
         *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) | 8;
    *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
         *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) & 0xffe8;
    DAT_00cd1e = '\0';
    DAT_00cd1f = 0;
  }
  *(undefined2 *)((uint3)(sVar4 + 0xeaU & 0x3fff) + 0x70000) = 0;
  return;
}


/* ---- disassembly ----
0d8298  mov [-r0],r9
0d829a  mov [-r0],r8
0d829c  mov [-r0],r7
0d829e  mov [-r0],r6
0d82a0  mov r8,0xf5ec
0d82a4  jnb 0xfdbe.0x0,0x0d82ac
0d82a8  jmpa cc_UC,0x0d8734
0d82ac  LAB_0d82ac: jb 0xfdc2.0xd,0x0d82b4
0d82b0  jmpa cc_UC,0x0d8734
0d82b4  LAB_0d82b4: mov r6,r8
0d82b6  add r6,#0xe8
0d82ba  mov r12,[r6]
0d82bc  jnb r12.0x5,0x0d82c4
0d82c0  jmpa cc_UC,0x0d8734
0d82c4  LAB_0d82c4: jnb 0xfdbe.0x5,0x0d82cc
0d82c8  jmpa cc_UC,0x0d8734
0d82cc  LAB_0d82cc: mov r12,[r8+#0x74]
0d82d0  mov r13,[r8+#0x72]
0d82d4  cmp r12,r13
0d82d6  jmpa cc_NC,0x0d8734
0d82da  mov r12,0xd6e4
0d82de  cmp r12,0x630
0d82e2  jmpa cc_NC,0x0d8734
0d82e6  jnb 0xfdaa.0xe,0x0d82f6
0d82ea  mov r13,0xe458
0d82ee  cmp r13,0x7b4
0d82f2  jmpa cc_ULE,0x0d8734
0d82f6  LAB_0d82f6: mov r9,0xd6c8
0d82fa  cmp r9,#0x4
0d82fc  jmpa cc_NE,0x0d8734
0d8300  mov r12,r8
0d8302  add r12,#0x10a
0d8306  mov r7,[r12]
0d8308  jmpr cc_EQ,0x0d8310
0d830a  mov r7,[r12]
0d830c  sub r7,#0x1
0d830e  mov [r12],r7
0d8310  LAB_0d8310: mov r9,[r8+#0xf6]
0d8314  cmp r9,#0xffff
0d8318  jmpr cc_NC,0x0d8326
0d831a  mov r9,r8
0d831c  add r9,#0xf6
0d8320  mov r7,[r9]
0d8322  add r7,#0x1
0d8324  mov [r9],r7
0d8326  LAB_0d8326: mov r9,[r8+#0xea]
0d832a  jmpr cc_EQ,0x0d833c
0d832c  cmp r9,#0x1
0d832e  jmpa cc_EQ,0x0d84ee
0d8332  cmp r9,#0x2
0d8334  jmpa cc_EQ,0x0d8530
0d8338  jmpa cc_UC,0x0d8722
0d833c  LAB_0d833c: mov r9,[r8+#0x68]
0d8340  jnb r9.0x5,0x0d8348
0d8344  jmpa cc_UC,0x0d84d0
0d8348  LAB_0d8348: mov r7,r8
0d834a  add r7,#0x6a
0d834e  mov r9,[r7]
0d8350  mov r13,[r8+#0x76]
0d8354  cmp r9,r13
0d8356  jmpa cc_NC,0x0d84aa
0d835a  mov r9,[r6]
0d835c  jnb r9.0x3,0x0d8364
0d8360  jmpa cc_UC,0x0d8768
0d8364  LAB_0d8364: mov r9,[r8+#0x70]
0d8368  cmp r9,0x552
0d836c  jmpr cc_C,0x0d83a2
0d836e  mov r12,#0xdcb
0d8372  mov r13,#0x1c
0d8376  movb RL1,[r8+#0x6e]
0d837a  movbz r14,RL1
0d837c  calls 0x0a3002
0d8380  mov r12,#0x1d28
0d8384  mov r13,#0x1d
0d8388  calls 0x0a3168
0d838c  movb [r8+#0xed],RL4
0d8390  mov r12,#0x1d20
0d8394  mov r13,#0x1d
0d8398  calls 0x0a3168
0d839c  movb [r8+#0xec],RL4
0d83a0  jmpr cc_UC,0x0d83b0
0d83a2  LAB_0d83a2: movb RL1,#0x4
0d83a4  movb [r8+#0xed],RL1
0d83a8  movb RL2,#0x10
0d83ac  movb [r8+#0xec],RL2
0d83b0  LAB_0d83b0: mov r12,[r8+#0x72]
0d83b4  mov r13,[r8+#0x74]
0d83b8  calls 0x0a4eb2
0d83bc  mov r12,r4
0d83be  movbz r13,0x190
0d83c2  calls 0x0a4b2a
0d83c6  mov r9,r4
0d83c8  mov r12,r9
0d83ca  mov r13,0x8f8
0d83ce  mov r14,#0x3333
0d83d2  calls 0x0a45be
0d83d6  mov [r8+#0xf8],r4
0d83da  mov r12,r9
0d83dc  movb RL1,[r8+#0xed]
0d83e0  movbz r13,RL1
0d83e2  shl r13,#0x6
0d83e4  calls 0x0a4b02
0d83e8  mov r12,r4
0d83ea  mov r13,0x8fa
0d83ee  mov r14,#0x3333
0d83f2  calls 0x0a45be
0d83f6  mov r9,r8
0d83f8  add r9,#0xfa
0d83fc  mov [r9],r4
0d83fe  mov r12,[r8+#0x7e]
0d8402  movbz r13,0x181
0d8406  calls 0x0a4970
0d840a  mov r12,r4
0d840c  mov r1,r9
0d840e  cmp r12,[r1]
0d8410  jmpr cc_SLE,0x0d8414
0d8412  mov [r9],r12
0d8414  LAB_0d8414: mov r12,[r6]
0d8416  jb r12.0x0,0x0d8462
0d841a  mov r12,[r8+#0x7c]
0d841e  mov r1,r9
0d8420  cmp r12,[r1]
0d8422  jmpr cc_SLT,0x0d8462
0d8424  mov r12,[r6]
0d8426  or r12,#0x1
0d8428  mov [r6],r12
0d842a  mov r12,[r8+#0x74]
0d842e  mov r13,0x87a
0d8432  calls 0x0a42e6
0d8436  mov r12,[r7]
0d8438  shl r12,#0x6
0d843a  cmp r4,r12
0d843c  jmpr cc_C,0x0d845a
0d843e  mov r12,[r8+#0x74]
0d8442  mov r13,0x876
0d8446  calls 0x0a4eb2
0d844a  mov r7,[r7]
0d844c  shl r7,#0x6
0d844e  cmp r4,r7
0d8450  jmpr cc_UGT,0x0d845a
0d8452  mov r7,[r6]
0d8454  or r7,#0x2
0d8456  mov [r6],r7
0d8458  jmpr cc_UC,0x0d8462
0d845a  LAB_0d845a: mov r7,[r6]
0d845c  and r7,#0xfffd
0d8460  mov [r6],r7
0d8462  LAB_0d8462: mov r7,[r6]
0d8464  jb r7.0x1,0x0d846c
0d8468  jmpa cc_UC,0x0d8768
0d846c  LAB_0d846c: mov r12,r8
0d846e  add r12,#0x7c
0d8472  mov r7,[r12]
0d8474  mov r1,r9
0d8476  cmp r7,[r1]
0d8478  jmpa cc_SLT,0x0d8768
0d847c  mov r9,[r12]
0d847e  mov r7,[r8+#0xf8]
0d8482  cmp r9,r7
0d8484  jmpa cc_SGT,0x0d8768
0d8488  mov r12,0x570
0d848c  movb RL7,[r8+#0xec]
0d8490  movbz r13,RL7
0d8492  shl r13,#0x4
0d8494  calls 0x0a4b02
0d8498  mov r9,[r8+#0x80]
0d849c  cmp r4,r9
0d849e  jmpa cc_C,0x0d8768
0d84a2  mov r9,[r6]
0d84a4  or r9,#0x4
0d84a6  mov [r6],r9
0d84a8  jmpr cc_UC,0x0d84e4
0d84aa  LAB_0d84aa: mov r9,[r7]
0d84ac  mov r7,[r8+#0x78]
0d84b0  cmp r9,r7
0d84b2  jmpa cc_ULE,0x0d8768
0d84b6  mov r8,[r6]
0d84b8  and r8,#0xfffc
0d84bc  mov [r6],r8
0d84be  mov r8,[r12]
0d84c0  jmpa cc_NE,0x0d8768
0d84c4  mov r8,[r6]
0d84c6  and r8,#0xfff7
0d84ca  mov [r6],r8
0d84cc  jmpa cc_UC,0x0d8768
0d84d0  LAB_0d84d0: mov r9,[r12]
0d84d2  jmpa cc_NE,0x0d8768
0d84d6  mov r9,[r6]
0d84d8  or r9,#0x4
0d84da  mov [r6],r9
0d84dc  mov r9,[r6]
0d84de  and r9,#0xfff7
0d84e2  mov [r6],r9
0d84e4  LAB_0d84e4: mov r9,#0x1
0d84e6  mov [r8+#0xea],r9
0d84ea  jmpa cc_UC,0x0d8768
0d84ee  LAB_0d84ee: mov [r12],0x6fc
0d84f2  mov r9,[r6]
0d84f4  and r9,#0xfffb
0d84f8  mov [r6],r9
0d84fa  mov r9,[r6]
0d84fc  or r9,#0x8
0d8500  mov [r6],r9
0d8502  movb RL7,0x2e3
0d8506  movb 0xcd1e,RL7
0d850a  movb RL1,0x2e1
0d850e  movb 0xcd1f,RL1
0d8512  cmpb RL7,#0x0
0d8514  jmpa cc_ULE,0x0d8762
0d8518  bset 0xfd84.0xe
0d851a  movb 0xcd1c,0xff1c
0d851e  mov r9,[r6]
0d8520  or r9,#0x10
0d8524  mov [r6],r9
0d8526  mov r9,#0x2
0d8528  mov [r8+#0xea],r9
0d852c  jmpa cc_UC,0x0d8768
0d8530  LAB_0d8530: jnb 0xfd84.0xe,0x0d8538
0d8534  jmpa cc_UC,0x0d8768
0d8538  LAB_0d8538: mov r9,[r6]
0d853a  and r9,#0xffef
0d853e  mov [r6],r9
0d8540  mov r12,0xf698
0d8544  mov r13,0xf696
0d8548  cmp r12,r13
0d854a  jmpr cc_ULE,0x0d8582
0d854c  mov r9,r12
0d854e  sub r9,r13
0d8550  mov r6,r12
0d8552  mov r12,r9
0d8554  mov r13,#0x793
0d8558  mov r14,#0xe
0d855a  calls 0x0a4b52
0d855e  mov r13,r4
0d8560  mov r12,r6
0d8562  calls 0x0a42e6
0d8566  mov r13,r4
0d8568  mov r12,#0x3db
0d856c  calls 0x0a4eb2
0d8570  mov r14,r4
0d8572  mov r12,#0x15f4
0d8576  mov r13,r9
0d8578  calls 0x0a461a
0d857c  mov [r8+#0xf2],r4
0d8580  jmpr cc_UC,0x0d8588
0d8582  LAB_0d8582: mov r9,#0x0
0d8584  mov [r8+#0xf2],r9
0d8588  LAB_0d8588: movb RL6,0x49f
0d858c  jmpa cc_NE,0x0d86f6
0d8590  mov r12,#0x13e4
0d8594  mov r13,#0x1c
0d8598  mov r14,[r8+#0xf2]
0d859c  calls 0x0a30b6
0d85a0  mov r12,#0x246c
0d85a4  mov r13,#0x1f
0d85a8  calls 0x0a31a0
0d85ac  mov [r8+#0xfc],r4
0d85b0  mov r12,[r8+#0xf2]
0d85b4  movb RL6,#0xff
0d85b8  subb RL6,0x184
0d85bc  movbz r13,RL6
0d85be  calls 0x0a4b1a
0d85c2  mov r9,r4
0d85c4  mov r12,#0x13e4
0d85c8  mov r13,#0x1c
0d85cc  mov r14,r9
0d85ce  calls 0x0a30b6
0d85d2  mov r12,#0x246c
0d85d6  mov r13,#0x1f
0d85da  calls 0x0a31a0
0d85de  mov [r8+#0xfe],r4
0d85e2  mov r12,[r8+#0xf2]
0d85e6  movbz r13,0x186
0d85ea  add r13,#0xff
0d85ee  mov r6,r13
0d85f0  shr r13,#0xf
0d85f2  add r13,r6
0d85f4  ashr r13,#0x1
0d85f6  calls 0x0a4b2a
0d85fa  mov r9,r4
0d85fc  mov r12,#0x13e4
0d8600  mov r13,#0x1c
0d8604  mov r14,r9
0d8606  calls 0x0a30b6
0d860a  mov r12,#0x246c
0d860e  mov r13,#0x1f
0d8612  calls 0x0a31a0
0d8616  mov r12,r8
0d8618  add r12,#0x100
0d861c  mov [r12],r4
0d861e  mov r9,[r8+#0xf2]
0d8622  mov r6,[r8+#0xf4]
0d8626  cmp r9,r6
0d8628  jmpr cc_C,0x0d8630
0d862a  movb RL1,0x136
0d862e  jmpr cc_UC,0x0d8634
0d8630  LAB_0d8630: movb RL1,0x138
0d8634  LAB_0d8634: mov r6,r1
0d8636  mov r7,r12
0d8638  mov r12,[r8+#0xf6]
0d863c  mov r1,r6
0d863e  movbz r13,RL1
0d8640  calls 0x0a4b1a
0d8644  mov r9,r4
0d8646  mov r12,r7
0d8648  mov r6,r8
0d864a  add r6,#0x102
0d864e  mov r13,r8
0d8650  add r13,#0x104
0d8654  mov [r13],[r6]
0d8656  mov r7,r8
0d8658  add r7,#0x106
0d865c  mov r14,r8
0d865e  add r14,#0x108
0d8662  mov [r14],[r7]
0d8664  cmp r9,#0x63
0d8668  jmpr cc_ULE,0x0d8674
0d866a  mov r9,[r8+#0xfe]
0d866e  mov [r6],r9
0d8670  mov [r7],[r12]
0d8672  jmpr cc_UC,0x0d86b8
0d8674  LAB_0d8674: shl r9,#0x8
0d8676  mov r15,#0x64
0d867a  mov 0xfe0e,r9
0d867e  divu r15
0d8680  mov r9,0xfe0e
0d8684  mov [-r0],r13
0d8686  mov [-r0],r14
0d8688  mov [-r0],r12
0d868a  mov r12,[r6]
0d868c  mov r13,[r8+#0xfe]
0d8690  mov r14,r9
0d8692  shl r14,#0x8
0d8694  calls 0x0a4352
0d8698  mov [r6],r4
0d869a  mov r12,[r0+]
0d869c  mov r14,[r0+]
0d869e  mov r13,[r0+]
0d86a0  mov [-r0],r13
0d86a2  mov [-r0],r14
0d86a4  mov r15,r12
0d86a6  mov r12,[r7]
0d86a8  mov r13,[r15]
0d86aa  mov r14,r9
0d86ac  shl r14,#0x8
0d86ae  calls 0x0a4352
0d86b2  mov [r7],r4
0d86b4  mov r14,[r0+]
0d86b6  mov r13,[r0+]
0d86b8  LAB_0d86b8: mov r9,[r8+#0xfc]
0d86bc  mov r1,r6
0d86be  cmp r9,[r1]
0d86c0  jmpr cc_SGT,0x0d86e8
0d86c2  mov r9,[r8+#0xfc]
0d86c6  mov r1,r7
0d86c8  cmp r9,[r1]
0d86ca  jmpr cc_SLT,0x0d86e8
0d86cc  mov r9,[r8+#0xf2]
0d86d0  mov [r8+#0xf0],r9
0d86d4  mov r9,r8
0d86d6  add r9,#0xee
0d86da  mov r6,[r9]
0d86dc  add r6,#0x1
0d86de  mov [r9],r6
0d86e0  mov r9,#0x0
0d86e2  mov [r8+#0xf6],r9
0d86e6  jmpr cc_UC,0x0d86ec
0d86e8  LAB_0d86e8: mov [r6],[r13]
0d86ea  mov [r7],[r14]
0d86ec  LAB_0d86ec: mov r9,[r8+#0xf2]
0d86f0  mov [r8+#0xf4],r9
0d86f4  jmpr cc_UC,0x0d870a
0d86f6  LAB_0d86f6: mov r9,[r8+#0xf2]
0d86fa  mov [r8+#0xf0],r9
0d86fe  mov r9,r8
0d8700  add r9,#0xee
0d8704  mov r6,[r9]
0d8706  add r6,#0x1
0d8708  mov [r9],r6
0d870a  LAB_0d870a: mov r9,#0x0
0d870c  mov [r8+#0xea],r9
0d8710  mov r12,#0xa7be
0d8714  mov r13,[r8+#0xf0]
0d8718  calls 0x0a363a
0d871c  mov [r8+#0x10c],r4
0d8720  jmpr cc_UC,0x0d8768
0d8722  LAB_0d8722: mov r9,[r6]
0d8724  or r9,#0x8
0d8728  mov [r6],r9
0d872a  mov r9,[r6]
0d872c  and r9,#0xffe8
0d8730  mov [r6],r9
0d8732  jmpr cc_UC,0x0d8762
0d8734  LAB_0d8734: mov r9,0x6fc
0d8738  mov [r8+#0x10a],r9
0d873c  mov r9,#0xffff
0d8740  mov [r8+#0xf6],r9
0d8744  mov r12,r8
0d8746  add r12,#0xe8
0d874a  mov r6,[r12]
0d874c  or r6,#0x8
0d8750  mov [r12],r6
0d8752  mov r6,[r12]
0d8754  and r6,#0xffe8
0d8758  mov [r12],r6
0d875a  movb 0xcd1e,0xff1c
0d875e  movb 0xcd1f,0xff1c
0d8762  LAB_0d8762: mov r9,#0x0
0d8764  mov [r8+#0xea],r9
0d8768  LAB_0d8768: mov r6,[r0+]
0d876a  mov r7,[r0+]
0d876c  mov r8,[r0+]
0d876e  mov r9,[r0+]
0d8770  rets
*/
