// lam_cat_mon_sm @ 0c9af0  (940 bytes)

/* task 0x26: catalyst (P0420) & O2 switching monitor state machine (+0x177), cat temp 0xE45D
   143..233 (~539..899 C), ECT>75 C, calls 0ca0c8/0ca42e/0c38fa */

void lam_cat_mon_sm(void)

{
  ushort *puVar1;
  ushort uVar2;
  undefined2 *puVar3;
  byte bVar4;
  short sVar5;
  byte bVar6;
  ushort uVar7;
  short sVar8;
  byte extraout_RH4;
  undefined2 uVar9;
  ushort uVar10;
  ushort uVar11;
  ushort uVar12;
  
  sVar5 = v_lam_obj_ptr;
  uVar11 = v_lam_obj_ptr + 0x177;
  if ((*(char *)((uint3)(uVar11 & 0x3fff) + 0x70000) == -1) || ((v_obd_dc_flags & 1) == 0)) {
    v_cat_purge_flags = v_cat_purge_flags & 0x7fff;
    goto LAB_0c9e84;
  }
  if ((v_obd_dc_flags & 0x8000) != 0) {
    lib_axis_set_a_u8(0xb41,0x1c,v_rpm32);
    if (((((((v_lam_cl_flags & 1) == 0) || ((v_cat_purge_flags & 0x1000) == 0)) ||
          (v_vehicle_speed < c_cat_mon_spd_min)) ||
         ((c_cat_mon_spd_max < v_vehicle_speed ||
          (uVar10 = lib_split1d_u16((short)&m_cat_mon_load_min,0x1c), v_air_charge_pred <= uVar10)))
         ) || (uVar10 = lib_split1d_u16((short)&m_cat_mon_load_max,0x1c),
              bVar4 = v_cat_temp_scaled._1_1_, uVar10 <= v_air_charge_pred)) ||
       ((((v_evap_flags & 0x100) != 0 && (c_cat_mon_evap_inh_en != '\0')) &&
        (c_cat_mon_evap_max <= v_evap_can_load)))) {
      if (*(char *)((uint3)(uVar11 & 0x3fff) + 0x70000) != '\0') {
LAB_0c9be2:
        *(undefined1 *)((uint3)(uVar11 & 0x3fff) + 0x70000) = 0;
        *(undefined2 *)((uint3)(sVar5 + 0x184U & 0x3fff) + 0x70000) = 0;
        *(undefined2 *)((uint3)(sVar5 + 0x178U & 0x3fff) + 0x70000) = 0;
        *(undefined2 *)((uint3)(sVar5 + 0x17aU & 0x3fff) + 0x70000) = 0;
        *(undefined2 *)((uint3)(sVar5 + 0x17cU & 0x3fff) + 0x70000) = 0;
        *(undefined2 *)((uint3)(sVar5 + 0x17eU & 0x3fff) + 0x70000) = 0;
        *(undefined2 *)((uint3)(sVar5 + 0x180U & 0x3fff) + 0x70000) = 0;
        v_cat_purge_flags = v_cat_purge_flags & 0x5fff;
      }
    }
    else if (*(char *)((uint3)(uVar11 & 0x3fff) + 0x70000) == '\0') {
      if ((((v_cat_purge_flags & 1) == 0) && (c_cat_mon_temp_min < v_cat_temp_scaled._1_1_)) &&
         ((v_cat_temp_scaled._1_1_ < c_cat_mon_temp_max &&
          ((c_cat_mon_ect_min < v_ect &&
           ((*(ushort *)((uint3)(sVar5 + 0x96U & 0x3fff) + 0x70000) & 1) != 0)))))) {
        *(undefined1 *)((uint3)(uVar11 & 0x3fff) + 0x70000) = 1;
      }
    }
    else {
      bVar6 = lib_sub_sat_u8(c_cat_mon_temp_min,c_cat_mon_temp_hyst);
      if (((bVar4 < bVar6) ||
          (bVar6 = lib_add_sat_u8(c_cat_mon_temp_max,c_cat_mon_temp_hyst), bVar6 < bVar4)) ||
         ((*(ushort *)((uint3)(sVar5 + 0x96U & 0x3fff) + 0x70000) & 1) == 0)) goto LAB_0c9be2;
    }
  }
  if (((*(ushort *)((uint3)(sVar5 + 0x68U & 0x3fff) + 0x70000) & 8) != 0) &&
     (*(char *)((uint3)(uVar11 & 0x3fff) + 0x70000) != '\0')) {
    *(char *)((uint3)(uVar11 & 0x3fff) + 0x70000) =
         *(char *)((uint3)(uVar11 & 0x3fff) + 0x70000) + '\x01';
  }
  if ((DAT_00fdbc & 2) == 0) {
    lam_o2_switch_diag();
  }
  if (((DAT_00fdbc & 1) == 0) && ((*(ushort *)((uint3)(sVar5 + 0x68U & 0x3fff) + 0x70000) & 8) != 0)
     ) {
    lam_cat_osc_diag();
  }
  if ((v_obd_dc_flags & 0x8000) != 0) {
    if ((v_obd_mon_inhibit & 1) == 0) {
      v_cat_purge_flags = v_cat_purge_flags & 0x7fff;
      if (3 < *(byte *)((uint3)(uVar11 & 0x3fff) + 0x70000)) {
        *(undefined1 *)((uint3)(uVar11 & 0x3fff) + 0x70000) = 2;
      }
      *(undefined2 *)((uint3)(sVar5 + 0x184U & 0x3fff) + 0x70000) = 0;
      *(undefined2 *)((uint3)(sVar5 + 0x178U & 0x3fff) + 0x70000) = 0;
      *(undefined2 *)((uint3)(sVar5 + 0x17aU & 0x3fff) + 0x70000) = 0;
      *(undefined2 *)((uint3)(sVar5 + 0x17cU & 0x3fff) + 0x70000) = 0;
      *(undefined2 *)((uint3)(sVar5 + 0x17eU & 0x3fff) + 0x70000) = 0;
      *(undefined2 *)((uint3)(sVar5 + 0x180U & 0x3fff) + 0x70000) = 0;
      v_cat_purge_flags = v_cat_purge_flags & 0xdfff;
    }
    else if (1 < *(byte *)((uint3)(uVar11 & 0x3fff) + 0x70000)) {
      if (3 < *(byte *)((uint3)(uVar11 & 0x3fff) + 0x70000)) {
        *(undefined1 *)((uint3)(uVar11 & 0x3fff) + 0x70000) = 2;
        uVar10 = v_cat_purge_flags & 0x7fff;
        uVar2 = sVar5 + 0x184;
        if (*(short *)((uint3)(uVar2 & 0x3fff) + 0x70000) == 0) {
          uVar12 = 0xffff;
        }
        else {
          uVar12 = *(ushort *)((uint3)(sVar5 + 0x178U & 0x3fff) + 0x70000) /
                   *(ushort *)((uint3)(uVar2 & 0x3fff) + 0x70000);
        }
        puVar3 = (undefined2 *)(sVar5 + 0x17a);
        if (((*(short *)((uint3)((ushort)puVar3 & 0x3fff) + 0x70000) == 0) ||
            ((((v_cat_purge_flags & 0x2000) == 0 &&
              (c_cat_mon_dv_min <= *(ushort *)((uint3)(sVar5 + 0x17cU & 0x3fff) + 0x70000))) ||
             (uVar12 <= c_cat_mon_v_lo)))) ||
           ((c_cat_mon_v_hi <= uVar12 ||
            (v_cat_purge_flags = uVar10, uVar7 = lib_absdiff_u16(uVar12,*puVar3),
            uVar10 = v_cat_purge_flags, c_cat_mon_vdiff_max <= uVar7)))) {
          v_cat_purge_flags = uVar10;
          *(ushort *)((uint3)((ushort)puVar3 & 0x3fff) + 0x70000) = uVar12;
        }
        else {
          v_cat_purge_flags = v_cat_purge_flags | 0x8000;
          *(ushort *)((uint3)((ushort)puVar3 & 0x3fff) + 0x70000) = uVar12;
          if (*(short *)((uint3)(uVar2 & 0x3fff) + 0x70000) == 0) {
            *(undefined2 *)((uint3)(sVar5 + 0x182U & 0x3fff) + 0x70000) = 0xffff;
          }
          else {
            *(ushort *)((uint3)(sVar5 + 0x182U & 0x3fff) + 0x70000) =
                 *(ushort *)((uint3)(sVar5 + 0x17eU & 0x3fff) + 0x70000) /
                 *(ushort *)((uint3)(uVar2 & 0x3fff) + 0x70000);
          }
          lib_axis_set_a_u8(0xb48,0x1c,v_rpm32);
          lib_axis_set_b_u8(0xb4f,0x1c,v_air_charge_pred._1_1_);
          if ((v_start_gear_flags & 0x80) == 0) {
            sVar8 = lib_split2d_u16((short)&m_cat_mon_ref_a,0x1c);
          }
          else {
            sVar8 = lib_split2d_u16((short)&m_cat_mon_ref_b,0x1c);
          }
          lib_div_shl16_rnd_sat
                    (*(undefined2 *)((uint3)(sVar5 + 0x182U & 0x3fff) + 0x70000),sVar8 << 1);
          *(byte *)((uint3)(sVar5 + 0x186U & 0x3fff) + 0x70000) = extraout_RH4 >> 1;
          uVar9 = lib_add_sat_u16(*(undefined2 *)((uint3)(sVar5 + 0x18aU & 0x3fff) + 0x70000),
                                  *(undefined1 *)((uint3)(sVar5 + 0x186U & 0x3fff) + 0x70000));
          *(undefined2 *)((uint3)(sVar5 + 0x18aU & 0x3fff) + 0x70000) = uVar9;
          uVar10 = sVar5 + 0x188;
          *(short *)((uint3)(uVar10 & 0x3fff) + 0x70000) =
               *(short *)((uint3)(uVar10 & 0x3fff) + 0x70000) + 1;
          uVar12 = sVar5 + 0x176;
          v_cat_eff_metric =
               (undefined1)
               (*(ushort *)((uint3)(sVar5 + 0x18aU & 0x3fff) + 0x70000) /
               *(ushort *)((uint3)(uVar10 & 0x3fff) + 0x70000));
          *(undefined1 *)((uint3)(uVar12 & 0x3fff) + 0x70000) = v_cat_eff_metric;
          if (c_cat_mon_cnt_min < *(ushort *)((uint3)(uVar10 & 0x3fff) + 0x70000)) {
            if (c_cat_p0420_thr < *(byte *)((uint3)(uVar12 & 0x3fff) + 0x70000)) {
              v_mon_flags_1 = v_mon_flags_1 | 1;
            }
            else {
              v_mon_flags_1 = v_mon_flags_1 & 0xfffe;
            }
            cat_eff_fault_rep();
            *(undefined1 *)((uint3)(sVar5 + 0x16cU & 0x3fff) + 0x70000) =
                 *(undefined1 *)((uint3)(uVar12 & 0x3fff) + 0x70000);
            *(undefined1 *)((uint3)(uVar11 & 0x3fff) + 0x70000) = 0xff;
          }
        }
        *(undefined2 *)((uint3)(sVar5 + 0x178U & 0x3fff) + 0x70000) = 0;
        *(undefined2 *)((uint3)(sVar5 + 0x17cU & 0x3fff) + 0x70000) = 0;
        *(undefined2 *)((uint3)(uVar2 & 0x3fff) + 0x70000) = 0;
        *(undefined2 *)((uint3)(sVar5 + 0x17eU & 0x3fff) + 0x70000) = 0;
        *(undefined2 *)((uint3)(sVar5 + 0x180U & 0x3fff) + 0x70000) = 0;
        v_cat_purge_flags = v_cat_purge_flags & 0xdfff;
      }
      uVar9 = lib_add_sat_u16(*(undefined2 *)((uint3)(sVar5 + 0x178U & 0x3fff) + 0x70000),
                              *(undefined2 *)((uint3)(sVar5 + 0x98U & 0x3fff) + 0x70000));
      *(undefined2 *)((uint3)(sVar5 + 0x178U & 0x3fff) + 0x70000) = uVar9;
      *(short *)((uint3)(sVar5 + 0x184U & 0x3fff) + 0x70000) =
           *(short *)((uint3)(sVar5 + 0x184U & 0x3fff) + 0x70000) + 1;
      if (*(short *)((uint3)(sVar5 + 0x17aU & 0x3fff) + 0x70000) != 0) {
        uVar10 = lib_sub_u16_sat_s16(*(undefined2 *)(sVar5 + 0x17aU),
                                     *(undefined2 *)((uint3)(sVar5 + 0x98U & 0x3fff) + 0x70000));
        uVar11 = uVar10;
        if ((short)uVar10 < 0) {
          uVar11 = -uVar10;
        }
        puVar1 = (ushort *)(sVar5 + 0x17c);
        if (uVar11 != *puVar1 && *puVar1 <= uVar11) {
          uVar11 = uVar10;
          if ((short)uVar10 < 0) {
            uVar11 = -uVar10;
          }
          *(ushort *)((uint3)((ushort)(sVar5 + 0x17c) & 0x3fff) + 0x70000) = uVar11;
        }
        uVar11 = uVar10;
        if ((short)uVar10 < 0) {
          uVar11 = -uVar10;
        }
        uVar9 = lib_add_sat_u16(*(undefined2 *)((uint3)(sVar5 + 0x17eU & 0x3fff) + 0x70000),uVar11);
        *(undefined2 *)((uint3)(sVar5 + 0x17eU & 0x3fff) + 0x70000) = uVar9;
        uVar11 = sVar5 + 0x180;
        if ((*(short *)((uint3)(uVar11 & 0x3fff) + 0x70000) != 0) &&
           (-1 < (short)uVar10 != -1 < *(short *)((uint3)(uVar11 & 0x3fff) + 0x70000))) {
          v_cat_purge_flags = v_cat_purge_flags | 0x2000;
        }
        *(ushort *)((uint3)(uVar11 & 0x3fff) + 0x70000) = uVar10;
      }
    }
  }
LAB_0c9e84:
  if (((DAT_00fdbc & 2) != 0) && ((DAT_00fdbc & 1) != 0)) {
    v_mon_flags_1 = v_mon_flags_1 | 2;
  }
  v_obd_dc_flags = v_obd_dc_flags & 0x7fff | (v_obd_dc_flags >> 0xf ^ 1) << 0xf;
  return;
}


/* ---- disassembly ----
0c9af0  mov [-r0],r9
0c9af2  mov [-r0],r8
0c9af4  mov [-r0],r7
0c9af6  mov [-r0],r6
0c9af8  mov r9,0xf5ec
0c9afc  mov r7,r9
0c9afe  add r7,#0x177
0c9b02  movb RL1,[r7]
0c9b04  cmpb RL1,#0xff
0c9b08  jmpa cc_EQ,0x0c9e82
0c9b0c  jb 0xfd60.0x0,0x0c9b14
0c9b10  jmpa cc_UC,0x0c9e82
0c9b14  LAB_0c9b14: jb 0xfd60.0xf,0x0c9b1c
0c9b18  jmpa cc_UC,0x0c9c04
0c9b1c  LAB_0c9b1c: mov r12,#0xb41
0c9b20  mov r13,#0x1c
0c9b24  movbz r14,0xcada
0c9b28  calls 0x0a3002
0c9b2c  jnb 0xfdb6.0x0,0x0c9bde
0c9b30  jnb 0xfdba.0xc,0x0c9bde
0c9b34  movb RL6,0xcbc6
0c9b38  cmpb RL6,0x448
0c9b3c  jmpa cc_C,0x0c9bde
0c9b40  cmpb RL6,0x43e
0c9b44  jmpa cc_UGT,0x0c9bde
0c9b48  mov r12,#0x1b74
0c9b4c  mov r13,#0x1c
0c9b50  calls 0x0a31a0
0c9b54  cmp r4,0xd6de
0c9b58  jmpa cc_NC,0x0c9bde
0c9b5c  mov r12,#0x1b68
0c9b60  mov r13,#0x1c
0c9b64  calls 0x0a31a0
0c9b68  cmp r4,0xd6de
0c9b6c  jmpa cc_ULE,0x0c9bde
0c9b70  jnb 0xfd26.0x8,0x0c9b84
0c9b74  movb RL6,0x473
0c9b78  jmpr cc_EQ,0x0c9b84
0c9b7a  mov r8,0xd02a
0c9b7e  cmp r8,0x52a
0c9b82  jmpr cc_NC,0x0c9bde
0c9b84  LAB_0c9b84: movb RL6,0xe45d
0c9b88  movb RL1,[r7]
0c9b8a  jmpr cc_EQ,0x0c9bb6
0c9b8c  movbz r12,0x3a0
0c9b90  movbz r13,0x39e
0c9b94  calls 0x0a4e94
0c9b98  cmpb RL4,RL6
0c9b9a  jmpr cc_UGT,0x0c9be2
0c9b9c  movbz r12,0x39f
0c9ba0  movbz r13,0x39e
0c9ba4  calls 0x0a42ce
0c9ba8  cmpb RL4,RL6
0c9baa  jmpr cc_C,0x0c9be2
0c9bac  mov r8,[r9+#0x96]
0c9bb0  jb r8.0x0,0x0c9c04
0c9bb4  jmpr cc_UC,0x0c9be2
0c9bb6  LAB_0c9bb6: jb 0xfdba.0x0,0x0c9c04
0c9bba  cmpb RL6,0x3a0
0c9bbe  jmpr cc_ULE,0x0c9c04
0c9bc0  cmpb RL6,0x39f
0c9bc4  jmpr cc_NC,0x0c9c04
0c9bc6  movb RL6,0xcb55
0c9bca  cmpb RL6,0x378
0c9bce  jmpr cc_ULE,0x0c9c04
0c9bd0  mov r8,[r9+#0x96]
0c9bd4  jnb r8.0x0,0x0c9c04
0c9bd8  movb RL1,#0x1
0c9bda  movb [r7],RL1
0c9bdc  jmpr cc_UC,0x0c9c04
0c9bde  LAB_0c9bde: movb RL6,[r7]
0c9be0  jmpr cc_EQ,0x0c9c04
0c9be2  LAB_0c9be2: movb RL6,#0x0
0c9be4  movb [r7],RL6
0c9be6  mov r8,#0x0
0c9be8  mov [r9+#0x184],r8
0c9bec  mov [r9+#0x178],r8
0c9bf0  mov [r9+#0x17a],r8
0c9bf4  mov [r9+#0x17c],r8
0c9bf8  mov [r9+#0x17e],r8
0c9bfc  mov [r9+#0x180],r8
0c9c00  bclr 0xfdba.0xd
0c9c02  bclr 0xfdba.0xf
0c9c04  LAB_0c9c04: mov r12,r9
0c9c06  add r12,#0x68
0c9c0a  mov r8,[r12]
0c9c0c  jnb r8.0x3,0x0c9c1a
0c9c10  movb RL6,[r7]
0c9c12  jmpr cc_EQ,0x0c9c1a
0c9c14  movb RL6,[r7]
0c9c16  addb RL6,#0x1
0c9c18  movb [r7],RL6
0c9c1a  LAB_0c9c1a: jb 0xfdbc.0x1,0x0c9c26
0c9c1e  mov r8,r12
0c9c20  calls 0x0ca0c8
0c9c24  mov r12,r8
0c9c26  LAB_0c9c26: jb 0xfdbc.0x0,0x0c9c34
0c9c2a  mov r8,[r12]
0c9c2c  jnb r8.0x3,0x0c9c34
0c9c30  calls 0x0ca42e
0c9c34  LAB_0c9c34: jb 0xfd60.0xf,0x0c9c3c
0c9c38  jmpa cc_UC,0x0c9e84
0c9c3c  LAB_0c9c3c: jb 0xfd44.0x0,0x0c9c44
0c9c40  jmpa cc_UC,0x0c9e58
0c9c44  LAB_0c9c44: movb RL6,[r7]
0c9c46  cmpb RL6,#0x1
0c9c48  jmpa cc_ULE,0x0c9e84
0c9c4c  movb RL6,[r7]
0c9c4e  cmpb RL6,#0x4
0c9c50  jmpa cc_C,0x0c9dbc
0c9c54  movb RL6,#0x2
0c9c56  movb [r7],RL6
0c9c58  bclr 0xfdba.0xf
0c9c5a  mov r6,r9
0c9c5c  add r6,#0x184
0c9c60  mov r8,[r6]
0c9c62  jmpr cc_EQ,0x0c9c76
0c9c64  mov r8,[r9+#0x178]
0c9c68  mov r12,[r6]
0c9c6a  mov 0xfe0e,r8
0c9c6e  divu r12
0c9c70  mov r8,0xfe0e
0c9c74  jmpr cc_UC,0x0c9c7a
0c9c76  LAB_0c9c76: mov r8,#0xffff
0c9c7a  LAB_0c9c7a: mov r12,r9
0c9c7c  add r12,#0x17a
0c9c80  mov r13,[r12]
0c9c82  jmpa cc_EQ,0x0c9da4
0c9c86  jb 0xfdba.0xd,0x0c9c96
0c9c8a  mov r13,[r9+#0x17c]
0c9c8e  cmp r13,0x846
0c9c92  jmpa cc_NC,0x0c9da4
0c9c96  LAB_0c9c96: cmp r8,0x84c
0c9c9a  jmpa cc_ULE,0x0c9da4
0c9c9e  cmp r8,0x84a
0c9ca2  jmpa cc_NC,0x0c9da4
0c9ca6  mov [-r0],r12
0c9ca8  mov r12,r8
0c9caa  mov r13,[r0]
0c9cac  mov r13,[r13]
0c9cae  calls 0x0a4ea8
0c9cb2  mov r12,[r0+]
0c9cb4  cmp r4,0x848
0c9cb8  jmpa cc_NC,0x0c9da4
0c9cbc  bset 0xfdba.0xf
0c9cbe  mov [r12],r8
0c9cc0  mov r8,[r6]
0c9cc2  jmpr cc_EQ,0x0c9cda
0c9cc4  mov r8,[r9+#0x17e]
0c9cc8  mov r12,[r6]
0c9cca  mov 0xfe0e,r8
0c9cce  divu r12
0c9cd0  mov r8,0xfe0e
0c9cd4  mov [r9+#0x182],r8
0c9cd8  jmpr cc_UC,0x0c9ce2
0c9cda  LAB_0c9cda: mov r8,#0xffff
0c9cde  mov [r9+#0x182],r8
0c9ce2  LAB_0c9ce2: mov r12,#0xb48
0c9ce6  mov r13,#0x1c
0c9cea  movbz r14,0xcada
0c9cee  calls 0x0a3002
0c9cf2  mov r12,#0xb4f
0c9cf6  mov r13,#0x1c
0c9cfa  movbz r14,0xd6df
0c9cfe  calls 0x0a3058
0c9d02  jb 0xfdc4.0x7,0x0c9d16
0c9d06  mov r12,#0x214e
0c9d0a  mov r13,#0x1c
0c9d0e  calls 0x0a3296
0c9d12  mov r8,r4
0c9d14  jmpr cc_UC,0x0c9d24
0c9d16  LAB_0c9d16: mov r12,#0x2106
0c9d1a  mov r13,#0x1c
0c9d1e  calls 0x0a3296
0c9d22  mov r8,r4
0c9d24  LAB_0c9d24: mov r12,[r9+#0x182]
0c9d28  mov r13,r8
0c9d2a  shl r13,#0x1
0c9d2c  calls 0x0a4504
0c9d30  shr r4,#0x9
0c9d32  mov r12,r9
0c9d34  add r12,#0x186
0c9d38  movb [r12],RL4
0c9d3a  mov r13,r12
0c9d3c  mov r12,[r9+#0x18a]
0c9d40  movb RL1,[r13]
0c9d42  movbz r13,RL1
0c9d44  calls 0x0a42e6
0c9d48  mov r8,r4
0c9d4a  mov [r9+#0x18a],r8
0c9d4e  mov r13,r9
0c9d50  add r13,#0x188
0c9d54  mov r8,[r13]
0c9d56  add r8,#0x1
0c9d58  mov [r13],r8
0c9d5a  mov r8,[r9+#0x18a]
0c9d5e  mov r14,[r13]
0c9d60  mov 0xfe0e,r8
0c9d64  divu r14
0c9d66  mov r8,0xfe0e
0c9d6a  mov r1,r8
0c9d6c  mov r12,r9
0c9d6e  add r12,#0x176
0c9d72  movb [r12],RL1
0c9d74  movb 0xf5be,RL1
0c9d78  mov r8,[r13]
0c9d7a  cmp r8,0x6e2
0c9d7e  jmpr cc_ULE,0x0c9da6
0c9d80  movb RL2,[r12]
0c9d82  cmpb RL2,0x11b
0c9d86  jmpr cc_ULE,0x0c9d8c
0c9d88  bset 0xfd62.0x0
0c9d8a  jmpr cc_UC,0x0c9d8e
0c9d8c  LAB_0c9d8c: bclr 0xfd62.0x0
0c9d8e  LAB_0c9d8e: mov r8,r12
0c9d90  calls 0x0c38fa
0c9d94  mov r12,r8
0c9d96  movb RL1,[r12]
0c9d98  movb [r9+#0x16c],RL1
0c9d9c  movb RL1,#0xff
0c9da0  movb [r7],RL1
0c9da2  jmpr cc_UC,0x0c9da6
0c9da4  LAB_0c9da4: mov [r12],r8
0c9da6  LAB_0c9da6: mov r8,#0x0
0c9da8  mov [r9+#0x178],r8
0c9dac  mov [r9+#0x17c],r8
0c9db0  mov [r6],r8
0c9db2  mov [r9+#0x17e],r8
0c9db6  mov [r9+#0x180],r8
0c9dba  bclr 0xfdba.0xd
0c9dbc  LAB_0c9dbc: mov r12,[r9+#0x178]
0c9dc0  mov r13,[r9+#0x98]
0c9dc4  calls 0x0a42e6
0c9dc8  mov [r9+#0x178],r4
0c9dcc  mov r8,r9
0c9dce  add r8,#0x184
0c9dd2  mov r6,[r8]
0c9dd4  add r6,#0x1
0c9dd6  mov [r8],r6
0c9dd8  mov r12,r9
0c9dda  add r12,#0x17a
0c9dde  mov r8,[r12]
0c9de0  jmpa cc_EQ,0x0c9e84
0c9de4  mov r12,[r12]
0c9de6  mov r13,[r9+#0x98]
0c9dea  calls 0x0a4e66
0c9dee  mov r8,r4
0c9df0  cmp r8,#0x0
0c9df2  jmpr cc_SGE,0x0c9dfa
0c9df4  mov r6,r8
0c9df6  neg r6
0c9df8  jmpr cc_UC,0x0c9dfc
0c9dfa  LAB_0c9dfa: mov r6,r8
0c9dfc  LAB_0c9dfc: mov r12,r9
0c9dfe  add r12,#0x17c
0c9e02  mov r1,r12
0c9e04  cmp r6,[r1]
0c9e06  jmpr cc_ULE,0x0c9e16
0c9e08  cmp r8,#0x0
0c9e0a  jmpr cc_SGE,0x0c9e12
0c9e0c  mov r6,r8
0c9e0e  neg r6
0c9e10  jmpr cc_UC,0x0c9e14
0c9e12  LAB_0c9e12: mov r6,r8
0c9e14  LAB_0c9e14: mov [r12],r6
0c9e16  LAB_0c9e16: mov r12,[r9+#0x17e]
0c9e1a  cmp r8,#0x0
0c9e1c  jmpr cc_SGE,0x0c9e24
0c9e1e  mov r13,r8
0c9e20  neg r13
0c9e22  jmpr cc_UC,0x0c9e26
0c9e24  LAB_0c9e24: mov r13,r8
0c9e26  LAB_0c9e26: calls 0x0a42e6
0c9e2a  mov [r9+#0x17e],r4
0c9e2e  mov r6,r9
0c9e30  add r6,#0x180
0c9e34  mov r9,[r6]
0c9e36  jmpr cc_EQ,0x0c9e54
0c9e38  cmp r8,#0x0
0c9e3a  jmpr cc_SLT,0x0c9e40
0c9e3c  mov r9,#0x1
0c9e3e  jmpr cc_UC,0x0c9e42
0c9e40  LAB_0c9e40: mov r9,#0x0
0c9e42  LAB_0c9e42: mov r7,[r6]
0c9e44  cmp r7,#0x0
0c9e46  jmpr cc_SLT,0x0c9e4c
0c9e48  mov r7,#0x1
0c9e4a  jmpr cc_UC,0x0c9e4e
0c9e4c  LAB_0c9e4c: mov r7,#0x0
0c9e4e  LAB_0c9e4e: cmp r9,r7
0c9e50  jmpr cc_EQ,0x0c9e54
0c9e52  bset 0xfdba.0xd
0c9e54  LAB_0c9e54: mov [r6],r8
0c9e56  jmpr cc_UC,0x0c9e84
0c9e58  LAB_0c9e58: bclr 0xfdba.0xf
0c9e5a  movb RL6,[r7]
0c9e5c  cmpb RL6,#0x4
0c9e5e  jmpr cc_C,0x0c9e64
0c9e60  movb RL6,#0x2
0c9e62  movb [r7],RL6
0c9e64  LAB_0c9e64: mov r8,#0x0
0c9e66  mov [r9+#0x184],r8
0c9e6a  mov [r9+#0x178],r8
0c9e6e  mov [r9+#0x17a],r8
0c9e72  mov [r9+#0x17c],r8
0c9e76  mov [r9+#0x17e],r8
0c9e7a  mov [r9+#0x180],r8
0c9e7e  bclr 0xfdba.0xd
0c9e80  jmpr cc_UC,0x0c9e84
0c9e82  LAB_0c9e82: bclr 0xfdba.0xf
0c9e84  LAB_0c9e84: jnb 0xfdbc.0x1,0x0c9e8e
0c9e88  jnb 0xfdbc.0x0,0x0c9e8e
0c9e8c  bset 0xfd62.0x1
0c9e8e  LAB_0c9e8e: bxor 0xfd60.0xf,0xfd1e.0x0
0c9e92  mov r6,[r0+]
0c9e94  mov r7,[r0+]
0c9e96  mov r8,[r0+]
0c9e98  mov r9,[r0+]
0c9e9a  rets
*/
