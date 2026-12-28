// cru_setpoint_ramp @ 0b4126  (850 bytes)

/* WARNING: Instruction at (ram,0x0b000b) overlaps instruction at (ram,0x0b000a)
    */
/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Type propagation algorithm not settling */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* 100 ms setpoint ramp 0xD19A -> 0xD19C: step table 0x90D26 (0x704EE..0x704F8, def 46), time-scale
   table 0x90D32 (0x90CF6/CFE/D06), speed fade (0x7042D..0x7042C -> 0x700D3), near-target scale
   (0x90CE6/CEE when |0xD190|<0x7089A), lead clamp (+0x70892/-0x70898); NOTE trailing 0b57a8..0b580a
   in decomp are Ghidra artifacts from cool_thst_ctrl (0b559c) */

ushort cru_setpoint_ramp(ushort param_1,ushort param_2,ushort unaff_00000000)

{
  ushort *puVar1;
  ushort *puVar2;
  short *psVar3;
  undefined1 extraout_RH1;
  ushort extraout_r2;
  char extraout_RL3;
  char cVar4;
  undefined1 uVar5;
  byte bVar6;
  ushort uVar7;
  short sVar8;
  ushort in_r4;
  undefined2 uVar9;
  undefined2 uVar10;
  ushort uVar11;
  short sVar12;
  ushort unaff_r6;
  ushort unaff_r7;
  short *unaff_r8;
  ushort uVar13;
  ushort uVar14;
  ushort unaff_r9;
  ushort uVar15;
  ushort uStack_4;
  
  puVar2 = (ushort *)&stack0xfffe;
  puVar1 = (ushort *)&stack0xfffe;
  v_cru_ramp_scale_t = 0xff;
  v_cru_ramp_scale_spd = 0xff;
  v_cru_ramp_up_max = 0x2e;
  v_cru_ramp_dn_max = 0x2e;
  if ((v_cru_state == '\x01') || (v_cru_state == '\0')) {
    v_cru_ref_gap = 0;
    goto LAB_0b4406;
  }
  uVar14 = v_cru_vref;
  uVar11 = v_cru_vtarget;
  in_r4 = lib_sub_u16_sat_s16();
  uVar7 = v_thst_i;
  v_cru_ref_gap = in_r4;
  bVar6 = v_cru_state - 2;
  psVar3 = (short *)CONCAT11(extraout_RH1,bVar6);
  if (5 < bVar6) goto switchD_0b4170_caseD_2;
  uVar15 = (ushort)bVar6 * 2;
  uVar13 = uVar15 + 0x8d26;
  uVar15 = (ushort)(0x72d9 < uVar15) << 1 | (ushort)SCARRY2(uVar15,-0x72da) << 2 |
           (ushort)((short)uVar13 < 0) | (ushort)(uVar13 == 0) << 3;
  uVar13 = *(ushort *)(uVar13 & 0x3fff);
                    /* WARNING: Could not find normalized switch variable to match jumptable */
  switch(bVar6) {
  case 0:
  case 3:
    v_cru_ramp_up_max = c_cru_ramp_up_tap;
    v_cru_ramp_dn_max = c_cru_ramp_dn_tap;
    uVar14 = c_cru_ramp_dn_tap;
    break;
  case 1:
  case 5:
    v_cru_ramp_up_max = c_cru_ramp_up_decel;
    v_cru_ramp_dn_max = c_cru_ramp_dn_decel;
    uVar14 = c_cru_ramp_dn_decel;
    break;
  case 2:
    break;
  case 4:
    v_cru_ramp_up_max = c_cru_ramp_up_resume;
    v_cru_ramp_dn_max = c_cru_ramp_dn_resume;
    uVar14 = c_cru_ramp_dn_resume;
    break;
  case 6:
  case 9:
    goto switchD_0b41ba_caseD_0;
  case 7:
  case 0xb:
    goto switchD_0b41ba_caseD_1;
  case 8:
    goto switchD_0b41ba_caseD_2;
  case 10:
    goto switchD_0b41ba_caseD_4;
  case 0xc:
  case 0xd:
    goto switchD_0b4426_caseD_3;
  case 0xe:
    goto switchD_0b4426_caseD_5;
  case 0xf:
    goto switchD_0b4426_caseD_6;
  case 0x10:
    goto switchD_0b4426_caseD_7;
  case 0x11:
    goto switchD_0b4426_caseD_8;
  case 0x12:
    goto switchD_0b47b6_caseD_0;
  case 0x13:
    goto switchD_0b47b6_caseD_1;
  case 0x14:
    goto switchD_0b47b6_caseD_2;
  case 0x15:
    goto switchD_0b47b6_caseD_3;
  case 0x16:
    goto switchD_0b47b6_caseD_4;
  case 0x17:
    goto switchD_0b47b6_caseD_5;
  case 0x18:
    goto switchD_0b41ba_caseD_12;
  case 0x19:
  case 0x21:
  case 0x25:
  case 0x29:
  case 0x2f:
  case 0x35:
    goto switchD_0b41ba_caseD_13;
  case 0x1a:
  case 0x1e:
    goto switchD_0b41ba_caseD_14;
  default:
    goto switchD_0b41ba_caseD_15;
  case 0x1c:
    goto switchD_0b41ba_caseD_16;
  case 0x20:
    goto switchD_0b41ba_caseD_1a;
  case 0x22:
    goto switchD_0b41ba_caseD_1c;
  case 0x23:
  case 0x27:
  case 0x86:
  case 0x8a:
  case 0x8e:
  case 0x92:
  case 0x96:
  case 0x98:
    goto switchD_0b41ba_caseD_1d;
  case 0x24:
    goto switchD_0b41ba_caseD_1e;
  case 0x26:
    goto switchD_0b41ba_caseD_20;
  case 0x28:
    goto switchD_0b41ba_caseD_22;
  case 0x2a:
    goto switchD_0b41ba_caseD_24;
  case 0x2c:
    goto switchD_0b41ba_caseD_26;
  case 0x2e:
    goto switchD_0b41ba_caseD_28;
  case 0x30:
    goto switchD_0b41ba_caseD_2a;
  case 0x32:
    goto switchD_0b41ba_caseD_2c;
  case 0x34:
    goto switchD_0b41ba_caseD_2e;
  case 0x36:
    goto switchD_0b41ba_caseD_30;
  case 0x38:
    goto switchD_0b41ba_caseD_32;
  case 0x3a:
    goto switchD_0b41ba_caseD_34;
  case 0x3c:
    goto switchD_0b41ba_caseD_36;
  case 0x3e:
    goto switchD_0b41ba_caseD_38;
  case 0x40:
    goto switchD_0b41ba_caseD_3a;
  case 0x42:
    goto switchD_0b41ba_caseD_3c;
  case 0x44:
    goto switchD_0b41ba_caseD_3e;
  case 0x46:
    goto switchD_0b41ba_caseD_40;
  case 0x48:
    goto switchD_0b41ba_caseD_42;
  case 0x4a:
    goto switchD_0b41ba_caseD_44;
  case 0x4c:
    goto switchD_0b41ba_caseD_46;
  case 0x4e:
    goto switchD_0b41ba_caseD_48;
  case 0x50:
    goto switchD_0b41ba_caseD_4a;
  case 0x52:
    goto switchD_0b41ba_caseD_4c;
  case 0x54:
    goto switchD_0b41ba_caseD_4e;
  case 0x56:
    goto switchD_0b41ba_caseD_50;
  case 0x58:
    goto switchD_0b41ba_caseD_52;
  case 0x5a:
    goto switchD_0b41ba_caseD_54;
  case 0x5c:
    goto switchD_0b41ba_caseD_56;
  case 0x5d:
  case 99:
  case 0x69:
  case 0x94:
    goto switchD_0b41ba_caseD_57;
  case 0x5e:
    goto switchD_0b41ba_caseD_58;
  case 0x60:
    goto switchD_0b41ba_caseD_5a;
  case 0x62:
    goto switchD_0b41ba_caseD_5c;
  case 100:
    goto switchD_0b41ba_caseD_5e;
  case 0x66:
    goto switchD_0b41ba_caseD_60;
  case 0x68:
    goto switchD_0b41ba_caseD_62;
  case 0x6a:
    goto switchD_0b41ba_caseD_64;
  case 0x6c:
    goto switchD_0b41ba_caseD_66;
  case 0x6e:
    goto switchD_0b41ba_caseD_68;
  case 0x70:
    goto switchD_0b41ba_caseD_6a;
  case 0x72:
    goto switchD_0b41ba_caseD_6c;
  case 0x74:
    goto switchD_0b5628_caseD_0;
  case 0x75:
    goto switchD_0b5628_caseD_1;
  case 0x76:
    goto switchD_0b5628_caseD_2;
  case 0x77:
    goto switchD_0b5628_caseD_3;
  case 0x78:
    goto switchD_0b5628_caseD_4;
  case 0x79:
    goto switchD_0b5628_caseD_5;
  case 0x7a:
  case 0x7b:
  case 0x82:
    goto switchD_0b41ba_caseD_74;
  case 0x7c:
    goto switchD_0b41ba_caseD_76;
  case 0x7d:
    goto switchD_0b41ba_caseD_77;
  case 0x7e:
  case 0x7f:
  case 0x80:
  case 0x81:
    goto switchD_0b41ba_caseD_78;
  case 0x83:
    goto switchD_0b41ba_caseD_7d;
  case 0x85:
    goto switchD_0b41ba_caseD_7f;
  case 0x87:
    goto switchD_0b41ba_caseD_81;
  case 0x89:
    goto switchD_0b41ba_caseD_83;
  case 0x8b:
    goto switchD_0b41ba_caseD_85;
  case 0x8d:
    goto switchD_0b41ba_caseD_87;
  case 0x8f:
    goto switchD_0b41ba_caseD_89;
  case 0x91:
    goto switchD_0b41ba_caseD_8b;
  case 0x93:
    goto switchD_0b41ba_caseD_8d;
  case 0x95:
    goto switchD_0b41ba_caseD_8f;
  case 0x97:
    goto switchD_0b41ba_caseD_91;
  case 0x99:
    goto switchD_0b41ba_caseD_93;
  case 0x9b:
    goto switchD_0b41ba_caseD_95;
  case 0x9d:
  case 0xa3:
    goto switchD_0b41ba_caseD_97;
  case 0x9f:
    goto switchD_0b41ba_caseD_99;
  case 0xa1:
    goto switchD_0b41ba_caseD_9b;
  case 0xa5:
    goto switchD_0beffe_caseD_0;
  case 0xa6:
    goto switchD_0b41ba_caseD_a0;
  case 0xa7:
    goto switchD_0b41ba_caseD_a1;
  case 0xa8:
    goto switchD_0b41ba_caseD_a2;
  case 0xa9:
    goto switchD_0b41ba_caseD_a3;
  case 0xaa:
  case 0xec:
    goto switchD_0b41ba_caseD_a4;
  case 0xab:
    goto switchD_0b41ba_caseD_a5;
  case 0xac:
  case 0xb8:
  case 0xbc:
  case 0xc0:
  case 0xc4:
  case 200:
  case 0xcc:
  case 0xd0:
  case 0xd4:
  case 0xd8:
  case 0xdc:
  case 0xe0:
  case 0xfc:
    goto switchD_0b41ba_can_api_request_cont;
  case 0xad:
    goto switchD_0b41ba_caseD_a7;
  case 0xae:
  case 0xb0:
  case 0xb1:
  case 0xb2:
  case 0xb3:
    goto switchD_0b41ba_caseD_a8;
  case 0xaf:
    goto switchD_0b41ba_caseD_a9;
  case 0xb4:
    goto switchD_0b41ba_caseD_ae;
  case 0xb5:
    goto switchD_0b41ba_caseD_af;
  case 0xb6:
  case 0xba:
  case 0xbe:
  case 0xc2:
  case 0xc6:
  case 0xca:
  case 0xce:
  case 0xd2:
  case 0xe2:
  case 0xe6:
  case 0xea:
  case 0xee:
  case 0xf2:
  case 0xf6:
  case 0xfa:
    goto switchD_0b41ba_caseD_b0;
  case 0xb7:
  case 0xbb:
  case 0xbf:
  case 0xc3:
  case 199:
  case 0xcb:
  case 0xcf:
  case 0xd3:
  case 0xe3:
  case 0xe7:
  case 0xe8:
  case 0xeb:
  case 0xef:
  case 0xf3:
  case 0xf7:
  case 0xfb:
    goto switchD_0b41ba_caseD_b1;
  case 0xb9:
    goto switchD_0b41ba_caseD_b3;
  case 0xbd:
    goto switchD_0b41ba_caseD_b7;
  case 0xc1:
    goto switchD_0b41ba_caseD_bb;
  case 0xc5:
    goto switchD_0b41ba_caseD_bf;
  case 0xc9:
    goto switchD_0b41ba_caseD_c3;
  case 0xcd:
    goto switchD_0b41ba_caseD_c7;
  case 0xd1:
    goto switchD_0b41ba_caseD_cb;
  case 0xd5:
    goto switchD_0b41ba_caseD_cf;
  case 0xd6:
  case 0xda:
    goto switchD_0b41ba_caseD_d0;
  case 0xd7:
  case 0xdb:
    goto switchD_0b41ba_caseD_d1;
  case 0xd9:
    goto switchD_0b41ba_caseD_d3;
  case 0xdd:
  case 0xe1:
    goto switchD_0b41ba_caseD_d7;
  case 0xde:
    goto switchD_0b41ba_caseD_d8;
  case 0xdf:
  case 0xff:
    goto switchD_0b41ba_caseD_d9;
  case 0xe4:
  case 0xf8:
    goto switchD_0b41ba_caseD_de;
  case 0xe5:
  case 0xe9:
  case 0xed:
  case 0xf1:
  case 0xf5:
  case 0xf9:
    goto switchD_0b41ba_caseD_df;
  case 0xf0:
    goto switchD_0b41ba_caseD_ea;
  case 0xf4:
    goto switchD_0b41ba_caseD_ee;
  case 0xfd:
    goto switchD_0b41ba_caseD_f7;
  case 0xfe:
    goto switchD_0b41ba_caseD_f8;
  }
switchD_0b4170_caseD_2:
  bVar6 = v_cru_state - 2;
  psVar3 = (short *)CONCAT11(extraout_RH1,bVar6);
  if (5 < bVar6) goto switchD_0b41ba_caseD_2;
  uVar15 = (ushort)bVar6 * 2;
  uVar13 = uVar15 + 0x8d32;
  uVar15 = (ushort)(0x72cd < uVar15) << 1 | (ushort)SCARRY2(uVar15,-0x72ce) << 2 |
           (ushort)((short)uVar13 < 0) | (ushort)(uVar13 == 0) << 3;
  uVar13 = *(ushort *)(uVar13 & 0x3fff);
  puVar2 = (ushort *)&stack0xfffe;
                    /* WARNING: Could not find normalized switch variable to match jumptable */
  switch(bVar6) {
  case 0:
  case 3:
switchD_0b41ba_caseD_0:
                    /* WARNING: This code block may not be properly labeled as switch case */
    in_r4 = lib_map1d_u8_x8(0x8cfe,v_cru_state_time);
    v_cru_ramp_scale_t = (byte)in_r4;
  case 2:
switchD_0b41ba_caseD_2:
                    /* WARNING: This code block may not be properly labeled as switch case */
    if (((v_cru_state == '\x05') || (v_cru_state == '\x06')) || (v_cru_state == '\x02')) {
      if ((_c_cru_ramp_spd_fade_lo & 0xff) * 0x80 < v_cru_vref) {
        if ((ushort)c_cru_ramp_spd_fade_hi * 0x80 < v_cru_vref) {
          v_cru_ramp_scale_spd = c_cru_ramp_spd_fade_min;
        }
        else {
          uVar9 = lib_sub_sat_u16(c_cru_ramp_spd_fade_hi,_c_cru_ramp_spd_fade_lo & 0xff);
          uVar10 = lib_sub_sat_u16(c_cru_ramp_spd_fade_hi,v_cru_vref >> 7);
          uVar5 = lib_div_shl8_sat_u8(uVar10,uVar9);
          uVar5 = lib_mul_u8_shr8(-1 - c_cru_ramp_spd_fade_min,uVar5);
          in_r4 = lib_add_sat_u8(c_cru_ramp_spd_fade_min,uVar5);
          v_cru_ramp_scale_spd = (byte)in_r4;
        }
      }
      uVar11 = v_cru_err_shaped;
      if ((short)v_cru_err_shaped < 0) {
        uVar11 = -v_cru_err_shaped;
      }
      if (uVar11 < c_cru_ramp_near_err) {
        if (v_cru_state == '\x06') {
          uVar5 = lib_map1d_u8_x16(0x8ce6,v_cru_ref_gap + 0x8000);
          in_r4 = lib_mul_u8_shr8(v_cru_ramp_scale_spd,uVar5);
          v_cru_ramp_scale_spd = (byte)in_r4;
        }
        else {
          uVar5 = lib_map1d_u8_x16(0x8cee,v_cru_ref_gap + 0x8000);
          in_r4 = lib_mul_u8_shr8(v_cru_ramp_scale_spd,uVar5);
          v_cru_ramp_scale_spd = (byte)in_r4;
        }
      }
    }
    if (v_cru_vtarget == v_cru_vref) {
      v_cru_state = '\x01';
LAB_0b4406:
      v_cru_ramp_step = 0;
    }
    else {
      if (v_cru_vref < v_cru_vtarget) {
        bVar6 = v_cru_ramp_scale_t;
        if (v_cru_ramp_scale_spd <= v_cru_ramp_scale_t) {
          bVar6 = v_cru_ramp_scale_spd;
        }
        uVar11 = lib_mul_u16_u8_shr8(v_cru_ramp_up_max,bVar6);
        if (uVar11 < 2) {
          v_cru_ramp_step = 1;
        }
        else {
          bVar6 = v_cru_ramp_scale_t;
          if (v_cru_ramp_scale_spd <= v_cru_ramp_scale_t) {
            bVar6 = v_cru_ramp_scale_spd;
          }
          v_cru_ramp_step = lib_mul_u16_u8_shr8(v_cru_ramp_up_max,bVar6);
        }
        v_cru_vref_next = lib_add_u16_s16_sat_u16(v_cru_vref,v_cru_ramp_step);
        in_r4 = lib_add_sat_u16(v_veh_speed_f,c_cru_vref_lead_max);
        v_cru_vref = in_r4;
        if (v_cru_vref_next < in_r4) {
          v_cru_vref = v_cru_vref_next;
        }
        if (v_cru_vref < v_cru_vtarget) {
          return in_r4;
        }
      }
      else {
        bVar6 = v_cru_ramp_scale_t;
        if (v_cru_ramp_scale_spd <= v_cru_ramp_scale_t) {
          bVar6 = v_cru_ramp_scale_spd;
        }
        uVar11 = lib_mul_u16_u8_shr8(v_cru_ramp_dn_max,bVar6);
        if (uVar11 < 2) {
          sVar12 = 1;
        }
        else {
          bVar6 = v_cru_ramp_scale_t;
          if (v_cru_ramp_scale_spd <= v_cru_ramp_scale_t) {
            bVar6 = v_cru_ramp_scale_spd;
          }
          sVar12 = lib_mul_u16_u8_shr8(v_cru_ramp_dn_max,bVar6);
        }
        v_cru_ramp_step = -sVar12;
        v_cru_vref_next = lib_add_u16_s16_sat_u16(v_cru_vref,v_cru_ramp_step);
        in_r4 = lib_sub_sat_u16(v_veh_speed_f,c_cru_vref_lag_max);
        v_cru_vref = in_r4;
        if (in_r4 < v_cru_vref_next) {
          v_cru_vref = v_cru_vref_next;
        }
        if (v_cru_vtarget < v_cru_vref) {
          return in_r4;
        }
      }
      v_cru_vref = v_cru_vtarget;
      v_cru_state = '\x01';
    }
    return in_r4;
  case 1:
  case 5:
switchD_0b41ba_caseD_1:
                    /* WARNING: This code block may not be properly labeled as switch case */
    in_r4 = lib_map1d_u8_x8(0x8d06,v_cru_state_time);
    v_cru_ramp_scale_t = (byte)in_r4;
    goto switchD_0b41ba_caseD_2;
  case 4:
switchD_0b41ba_caseD_4:
                    /* WARNING: This code block may not be properly labeled as switch case */
    in_r4 = lib_map1d_u8_x8(0x8cf6,v_cru_state_time);
    v_cru_ramp_scale_t = (byte)in_r4;
    goto switchD_0b41ba_caseD_2;
  case 6:
  case 7:
switchD_0b4426_caseD_3:
                    /* WARNING: This code block may not be properly labeled as switch case */
    if (((v_cru_tap_count != '\0') && (v_cru_state != '\x06')) && (v_cru_state != '\x04')) {
      if (v_cru_tap_count < '\x01') {
        v_cru_state = '\x03';
        uVar9 = lib_mul_sat_u16(c_cru_tap_step,-v_cru_tap_count);
        uVar11 = lib_sub_sat_u16(v_cru_vtarget,uVar9);
        in_r4 = lib_absdiff_u16(v_veh_speed_f,uVar11);
        if (c_cru_tap_delta_max < in_r4) {
          uVar11 = v_cru_vtarget;
        }
        v_cru_vtarget = uVar11;
        if (v_cru_vtarget < c_cru_vset_min) {
          v_cru_vtarget = c_cru_vset_min;
        }
      }
      else {
        v_cru_state = '\x02';
        uVar9 = lib_mul_sat_u16(c_cru_tap_step,v_cru_tap_count);
        uVar11 = lib_add_sat_u16(v_cru_vtarget,uVar9);
        in_r4 = lib_sub_sat_u16(uVar11,v_veh_speed_f);
        if (c_cru_tap_delta_max < in_r4) {
          uVar11 = v_cru_vtarget;
        }
        v_cru_vtarget = uVar11;
        if (v_cru_vset_max < v_cru_vtarget) {
          v_cru_vtarget = v_cru_vset_max;
        }
      }
    }
    v_cru_tap_count = 0;
    return in_r4;
  case 8:
    goto switchD_0b4426_caseD_5;
  case 9:
switchD_0b4426_caseD_6:
                    /* WARNING: This code block may not be properly labeled as switch case */
    v_cru_state = 5;
    v_cru_vtarget = v_cru_vset_max;
    v_cru_ref_gap = in_r4;
    v_cru_flags2 = v_cru_flags2 | 0x400;
    return in_r4;
  case 10:
switchD_0b4426_caseD_7:
                    /* WARNING: This code block may not be properly labeled as switch case */
    if (v_cru_vset_max < v_veh_speed_f) {
      v_cru_vref = v_cru_vset_max;
    }
    else if (v_veh_speed_f < c_cru_vset_min) {
      v_cru_vref = c_cru_vset_min;
    }
    else {
      v_cru_vref = v_veh_speed_f;
    }
    if (c_cru_set_offset_en == '\0') {
      v_cru_vtarget = v_cru_vref;
    }
    else {
      sVar12 = lib_map1d_u16_x16(0x8d0e,v_veh_accel + -0x8000);
      in_r4 = lib_add_u16_s16_sat_u16(v_cru_vref,sVar12 + -0x8000);
      if (in_r4 < c_cru_vset_min) {
        v_cru_vtarget = c_cru_vset_min;
      }
      else {
        v_cru_vtarget = in_r4;
        if (v_cru_vset_max < in_r4) {
          v_cru_vtarget = v_cru_vset_max;
        }
      }
    }
    v_cru_state = 4;
    return in_r4;
  case 0xb:
switchD_0b4426_caseD_8:
                    /* WARNING: This code block may not be properly labeled as switch case */
    if (c_cru_vset_min < v_cru_vref) {
      v_cru_vtarget = c_cru_vset_min;
      v_cru_flags2 = v_cru_flags2 | 0x800;
      v_cru_state = '\a';
    }
    else if ((c_cru_config & 0x20) != 0) {
      v_cru_state = '\0';
      v_cru_flags = v_cru_flags & 0xbfff;
      v_cru_tap_count = '\0';
      v_cru_vref = 0;
    }
switchD_0b4426_caseD_5:
                    /* WARNING: This code block may not be properly labeled as switch case */
    v_cru_ref_gap = in_r4;
    return in_r4;
  case 0xc:
switchD_0b47b6_caseD_0:
                    /* WARNING: This code block may not be properly labeled as switch case */
    if (v_cru_switch_bits == '\0') {
      v_cru_switch_cmd = 0;
      v_cru_ref_gap = in_r4;
      return in_r4;
    }
    if ((v_cru_switch_bits == ' ') || (v_cru_switch_bits == '\x10')) {
      v_cru_switch_state = 5;
      v_cru_switch_timer = 0;
      v_cru_ref_gap = in_r4;
      return in_r4;
    }
    if (v_cru_switch_bits == '\x02') {
      v_cru_switch_state = 3;
      v_cru_switch_timer = 0;
      v_cru_ref_gap = in_r4;
      return in_r4;
    }
    if (v_cru_switch_bits == '\x01') {
      v_cru_switch_state = 1;
      v_cru_switch_timer = 0;
      v_cru_ref_gap = in_r4;
      return in_r4;
    }
    v_cru_switch_cmd = 2;
    v_cru_ref_gap = in_r4;
    return in_r4;
  case 0xd:
switchD_0b47b6_caseD_1:
                    /* WARNING: This code block may not be properly labeled as switch case */
    bVar6 = v_cru_switch_timer + 1;
    if (v_cru_switch_bits == '\x01') {
      if (bVar6 <= c_cru_hold_time) {
        v_cru_switch_timer = bVar6;
        v_cru_ref_gap = in_r4;
        return in_r4;
      }
      v_cru_switch_state = 2;
      v_cru_switch_timer = bVar6;
      v_cru_ref_gap = in_r4;
      return in_r4;
    }
    if (bVar6 <= c_cru_press_deb) {
      v_cru_switch_state = 0;
      v_cru_switch_timer = bVar6;
      v_cru_ref_gap = in_r4;
      return in_r4;
    }
    if ((v_cru_flags & 0x4000) != 0) {
      v_cru_switch_timer = bVar6;
      if ((c_cru_config & 2) == 0) {
        if (v_cru_state == '\x06') {
          if ((c_cru_config & 0x40) != 0) {
            v_cru_switch_state = 0;
            v_cru_ref_gap = in_r4;
            return in_r4;
          }
        }
        else if (((((c_cru_config & 0x40) != 0) || (v_cru_state != '\x01')) ||
                 (in_r4 = lib_absdiff_u16(v_veh_speed_f,v_cru_vtarget),
                 in_r4 <= c_cru_tapdn_hold_diff)) && (v_cru_status != '\x02')) {
          if (v_veh_speed_f <= c_cru_vmin) {
            v_cru_switch_state = 0;
            return in_r4;
          }
          if (c_cru_vmax <= v_veh_speed_f) {
            v_cru_switch_state = 0;
            return in_r4;
          }
          goto LAB_0b4acc;
        }
      }
      else if ((v_cru_state != '\x06') && (v_cru_status != '\x02')) {
        if ((v_cru_state == '\x01') &&
           (in_r4 = lib_absdiff_u16(v_cru_vtarget,v_veh_speed_f), c_cru_tapdn_hold_diff < in_r4)) {
          v_cru_switch_state = 0;
          return in_r4;
        }
        if (v_veh_speed_f <= c_cru_vmin) {
          v_cru_switch_state = 0;
          return in_r4;
        }
        if (c_cru_vmax <= v_veh_speed_f) {
          v_cru_switch_state = 0;
          return in_r4;
        }
        goto LAB_0b4b30;
      }
      if ((uVar13 & 0x8000) != 0) {
        v_cru_switch_cmd = 7;
        v_cru_tap_count = 0;
        v_cru_switch_state = 0;
        return in_r4;
      }
      v_cru_switch_state = 0;
      return in_r4;
    }
    if ((uVar13 & 0x8000) == 0) {
      v_cru_switch_state = 0;
      v_cru_switch_timer = bVar6;
      v_cru_ref_gap = in_r4;
      return in_r4;
    }
    if (bVar6 < c_cru_set_hold_min) {
      v_cru_switch_state = 0;
      v_cru_switch_timer = bVar6;
      v_cru_ref_gap = in_r4;
      return in_r4;
    }
    goto LAB_0b4b4e;
  case 0xe:
switchD_0b47b6_caseD_2:
                    /* WARNING: This code block may not be properly labeled as switch case */
    if (v_cru_switch_bits != '\x01') {
      if (((v_cru_flags & 0x4000) != 0) && (v_cru_status != '\x02')) {
        v_cru_switch_state = 0;
        v_cru_ref_gap = in_r4;
        return in_r4;
      }
      if ((uVar13 & 0x8000) == 0) {
        v_cru_switch_state = 0;
        v_cru_ref_gap = in_r4;
        return in_r4;
      }
      if (v_cru_switch_cmd != '\0') {
        v_cru_switch_state = 0;
        v_cru_ref_gap = in_r4;
        return in_r4;
      }
      v_cru_switch_cmd = 7;
      v_cru_switch_state = 0;
      v_cru_ref_gap = in_r4;
      return in_r4;
    }
    if ((v_cru_flags & 0x4000) == 0) {
      v_cru_ref_gap = in_r4;
      return in_r4;
    }
    if (v_veh_speed_f <= c_cru_vmin) {
      v_cru_ref_gap = in_r4;
      return in_r4;
    }
    if (c_cru_vmax <= v_veh_speed_f) {
      v_cru_ref_gap = in_r4;
      return in_r4;
    }
    if (v_cru_status != '\x01') {
      v_cru_ref_gap = in_r4;
      return in_r4;
    }
    if ((c_cru_config & 0x40) != 0) {
      if (v_cru_state != '\x01') {
        v_cru_ref_gap = in_r4;
        return in_r4;
      }
      in_r4 = lib_absdiff_u16(v_veh_speed_f,v_cru_vtarget);
      if (c_cru_tapdn_hold_diff < in_r4) {
        return in_r4;
      }
    }
    if ((c_cru_config & 2) == 0) {
      v_cru_switch_cmd = 6;
      return in_r4;
    }
    v_cru_switch_cmd = 8;
    return in_r4;
  case 0xf:
switchD_0b47b6_caseD_3:
                    /* WARNING: This code block may not be properly labeled as switch case */
    bVar6 = v_cru_switch_timer + 1;
    if (v_cru_switch_bits == '\x02') {
      if (bVar6 <= c_cru_hold_time) {
        v_cru_switch_timer = bVar6;
        v_cru_ref_gap = in_r4;
        return in_r4;
      }
      v_cru_switch_state = 4;
      v_cru_switch_timer = bVar6;
      v_cru_ref_gap = in_r4;
      return in_r4;
    }
    if (bVar6 <= c_cru_press_deb) {
      v_cru_switch_state = 0;
      v_cru_switch_timer = bVar6;
      v_cru_ref_gap = in_r4;
      return in_r4;
    }
    if ((v_cru_flags & 0x4000) != 0) {
      if (v_cru_state == '\x06') {
        v_cru_switch_state = 0;
        v_cru_switch_timer = bVar6;
        v_cru_ref_gap = in_r4;
        return in_r4;
      }
      if (v_veh_speed_f <= c_cru_vmin) {
        v_cru_switch_state = 0;
        v_cru_switch_timer = bVar6;
        v_cru_ref_gap = in_r4;
        return in_r4;
      }
      if (c_cru_vmax <= v_veh_speed_f) {
        v_cru_switch_state = 0;
        v_cru_switch_timer = bVar6;
        v_cru_ref_gap = in_r4;
        return in_r4;
      }
      if (v_cru_status != '\x01') {
        v_cru_switch_state = 0;
        v_cru_switch_timer = bVar6;
        v_cru_ref_gap = in_r4;
        return in_r4;
      }
      if ((c_cru_config & 2) != 0) {
        v_cru_switch_timer = bVar6;
        if ((v_cru_state == '\x01') &&
           (in_r4 = lib_absdiff_u16(v_veh_speed_f,v_cru_vtarget), c_cru_tapdn_hold_diff < in_r4)) {
          if ((c_cru_config & 0x40) == 0) {
            v_cru_switch_cmd = 7;
            v_cru_tap_count = 0;
            v_cru_switch_state = 0;
            return in_r4;
          }
          v_cru_switch_state = 0;
          return in_r4;
        }
LAB_0b4acc:
        v_cru_switch_cmd = 3;
        v_cru_tap_count = v_cru_tap_count + '\x01';
        v_cru_switch_state = 0;
        return in_r4;
      }
      v_cru_switch_timer = bVar6;
      if ((v_cru_state == '\x01') &&
         (in_r4 = lib_absdiff_u16(v_veh_speed_f,v_cru_vtarget), c_cru_tapdn_hold_diff < in_r4)) {
        v_cru_switch_state = 0;
        return in_r4;
      }
LAB_0b4b30:
      v_cru_switch_cmd = 4;
      v_cru_tap_count = v_cru_tap_count + -1;
      v_cru_switch_state = 0;
      return in_r4;
    }
    if ((uVar13 & 0x8000) == 0) {
      v_cru_switch_state = 0;
      v_cru_switch_timer = bVar6;
      v_cru_ref_gap = in_r4;
      return in_r4;
    }
    if (bVar6 < c_cru_set_hold_min) {
      v_cru_switch_state = 0;
      v_cru_switch_timer = bVar6;
      v_cru_ref_gap = in_r4;
      return in_r4;
    }
    if (v_cru_vtarget != 0) {
      v_cru_switch_timer = bVar6;
      uVar11 = lib_sub_sat_u16(v_veh_speed_f,v_cru_vtarget);
      if (c_cru_res_win_hi < uVar11) {
        v_cru_switch_state = 0;
        return uVar11;
      }
      uVar11 = lib_sub_sat_u16(v_cru_vtarget,v_veh_speed_f);
      if (uVar11 <= c_cru_res_win_lo) {
        v_cru_switch_cmd = 5;
        v_cru_switch_state = 0;
        return uVar11;
      }
      v_cru_switch_state = 0;
      return uVar11;
    }
    if ((c_cru_config & 0x40) != 0) {
      v_cru_switch_state = 0;
      v_cru_switch_timer = bVar6;
      v_cru_ref_gap = in_r4;
      return in_r4;
    }
LAB_0b4b4e:
    v_cru_switch_timer = v_cru_switch_timer + '\x01';
    v_cru_ref_gap = in_r4;
    v_cru_switch_state = 0;
    v_cru_switch_cmd = 7;
    return in_r4;
  case 0x10:
switchD_0b47b6_caseD_4:
                    /* WARNING: This code block may not be properly labeled as switch case */
    if (v_cru_switch_bits == '\x02') {
      if ((v_cru_flags & 0x4000) == 0) {
        v_cru_ref_gap = in_r4;
        return in_r4;
      }
      if (v_veh_speed_f <= c_cru_vmin) {
        v_cru_ref_gap = in_r4;
        return in_r4;
      }
      if (c_cru_vmax <= v_veh_speed_f) {
        v_cru_ref_gap = in_r4;
        return in_r4;
      }
      if (v_cru_status != '\x01') {
        v_cru_ref_gap = in_r4;
        return in_r4;
      }
      if ((c_cru_config & 0x40) != 0) {
        if (v_cru_state != '\x01') {
          v_cru_ref_gap = in_r4;
          return in_r4;
        }
        in_r4 = lib_absdiff_u16(v_veh_speed_f,v_cru_vtarget);
        if (c_cru_tapdn_hold_diff < in_r4) {
          return in_r4;
        }
      }
      if ((c_cru_config & 2) != 0) {
        v_cru_switch_cmd = 6;
        return in_r4;
      }
      v_cru_switch_cmd = 8;
      return in_r4;
    }
    v_cru_switch_state = 0;
    if ((v_cru_flags & 0x4000) != 0) {
      v_cru_switch_state = 0;
      v_cru_ref_gap = in_r4;
      return in_r4;
    }
    if ((uVar13 & 0x8000) == 0) {
      v_cru_switch_state = 0;
      v_cru_ref_gap = in_r4;
      return in_r4;
    }
    if (v_cru_vtarget == 0) {
      if ((c_cru_config & 0x40) != 0) {
        v_cru_switch_state = 0;
        v_cru_ref_gap = in_r4;
        return in_r4;
      }
      v_cru_switch_cmd = 7;
      v_cru_switch_state = 0;
      v_cru_ref_gap = in_r4;
      return in_r4;
    }
    uVar11 = lib_sub_sat_u16(v_veh_speed_f,v_cru_vtarget);
    if (uVar11 <= c_cru_res_win_hi) {
      uVar11 = lib_sub_sat_u16(v_cru_vtarget,v_veh_speed_f);
      if (c_cru_res_win_lo < uVar11) {
        return uVar11;
      }
      v_cru_switch_cmd = 5;
      return uVar11;
    }
    return uVar11;
  case 0x11:
switchD_0b47b6_caseD_5:
                    /* WARNING: This code block may not be properly labeled as switch case */
    v_cru_switch_timer = v_cru_switch_timer + 1;
    if (v_cru_switch_bits == ' ') {
      if (v_cru_switch_timer <= c_cru_press_deb) {
        v_cru_ref_gap = in_r4;
        return in_r4;
      }
      v_cru_flags = v_cru_flags | 0x40;
    }
    else {
      if (v_cru_switch_bits != '\x10') {
        v_cru_switch_state = 0;
        v_cru_ref_gap = in_r4;
        return in_r4;
      }
      if (v_cru_switch_timer <= c_cru_press_deb) {
        v_cru_ref_gap = in_r4;
        return in_r4;
      }
    }
    if ((c_cru_config & 0x8000) == 0) {
      v_cru_cancel_reason = v_cru_cancel_reason & 3 | 4;
      v_cru_switch_cmd = 1;
      v_cru_switch_state = 0;
      v_cru_ref_gap = in_r4;
      return in_r4;
    }
    v_cru_cancel_reason = v_cru_cancel_reason & 3 | 8;
    v_cru_switch_cmd = 1;
    v_cru_switch_state = 0;
    v_cru_ref_gap = in_r4;
    return in_r4;
  case 0x12:
    goto switchD_0b41ba_caseD_12;
  case 0x13:
  case 0x1b:
  case 0x1f:
  case 0x23:
  case 0x29:
  case 0x2f:
switchD_0b41ba_caseD_13:
                    /* WARNING: Bad instruction - Truncating control flow here */
                    /* WARNING: This code block may not be properly labeled as switch case */
    halt_baddata();
  case 0x14:
  case 0x18:
switchD_0b41ba_caseD_14:
                    /* WARNING: This code block may not be properly labeled as switch case */
    _P5 = _P5 & 0xfff7;
    goto code_r0x0b0ab8;
  default:
switchD_0b41ba_caseD_15:
                    /* WARNING: Bad instruction - Truncating control flow here */
                    /* WARNING: This code block may not be properly labeled as switch case */
    halt_baddata();
  case 0x16:
    goto switchD_0b41ba_caseD_16;
  case 0x1a:
    goto switchD_0b41ba_caseD_1a;
  case 0x1c:
switchD_0b41ba_caseD_1c:
                    /* WARNING: This code block may not be properly labeled as switch case */
    while (uVar14 = uVar14 + 1, uVar14 < 6) {
      psVar3 = (short *)(ushort)(byte)(&v_can_tx_buf)[uVar14];
      uVar11 = 5 - uVar14;
switchD_0b41ba_caseD_20:
                    /* WARNING: This code block may not be properly labeled as switch case */
      if ((char)psVar3 != (&DAT_00cc8d)[uVar11]) {
        v_diag_resp_req = v_diag_resp_req | 0x10;
      }
    }
    if ((DAT_00d12a != DAT_00ccbc) || (DAT_00d12b != DAT_00ccbb)) {
      v_diag_resp_req = v_diag_resp_req | 0x10;
    }
    DAT_00c792 = DAT_00c790;
    return in_r4;
  case 0x1d:
  case 0x21:
  case 0x80:
  case 0x84:
  case 0x88:
  case 0x8c:
  case 0x90:
  case 0x92:
    goto switchD_0b41ba_caseD_1d;
  case 0x1e:
switchD_0b41ba_caseD_1e:
                    /* WARNING: This code block may not be properly labeled as switch case */
    DAT_00fd34 = DAT_00fd34 & 0xfffb;
    DAT_00fd32 = DAT_00fd32 & 0xfb5f | 0x300;
switchD_0b41ba_caseD_12:
                    /* WARNING: This code block may not be properly labeled as switch case */
    DAT_00c78b = 0;
    DAT_00c78e = 0;
    v_can_fuel_level = 0;
    DAT_00c786 = 0x61;
    DAT_00c78f = 0;
    DAT_00d14c = 0;
    DAT_00fd34 = DAT_00fd34 & 0xfe1f | 0x10;
    DAT_00c787 = 0;
    DAT_00fd32 = DAT_00fd32 & 0x7ff;
    return in_r4;
  case 0x20:
    goto switchD_0b41ba_caseD_20;
  case 0x22:
switchD_0b41ba_caseD_22:
                    /* WARNING: This code block may not be properly labeled as switch case */
    DAT_00d13e = uVar11;
    DAT_00d13a = 0;
    DAT_00d13c = 0;
    DAT_00d134 = 0;
    DAT_00c782 = 0;
    DAT_00d144 = 0;
    DAT_00d142 = 0;
    if ((v_flt_active_50 & 0x10) == 0) {
      DAT_00c1ff = 0;
    }
    else {
      DAT_00c1ff = 0xff;
    }
    v_can_tcu_temp = 0x14;
    v_can_tcu_gear = 0;
    DAT_00c780 = 0;
    DAT_00fd2e = DAT_00fd2e & 0xdeff;
    DAT_00fd30 = DAT_00fd30 & 0xf603;
    v_tcu_382_b3 = 0;
    _DAT_00d140 = 0;
    return in_r4;
  case 0x24:
switchD_0b41ba_caseD_24:
                    /* WARNING: Bad instruction - Truncating control flow here */
                    /* WARNING: This code block may not be properly labeled as switch case */
    halt_baddata();
  case 0x26:
switchD_0b41ba_caseD_26:
                    /* WARNING: This code block may not be properly labeled as switch case */
    PECC0 = CONCAT11(PECC0._1_1_,(char)PECC0 + 'J' + ((byte)(uVar15 >> 1) & 1));
    goto code_r0x0b0548;
  case 0x28:
switchD_0b41ba_caseD_28:
                    /* WARNING: This code block may not be properly labeled as switch case */
    unique0x0001fb00 = ram0x07083d + CC12IC;
code_r0x0b0f70:
    if ((((v_flt_active_50 & 0x20) == 0) && ((v_flt_active_50 & 4) == 0)) &&
       (((DAT_00fd30 & 0x80) == 0 && ((DAT_00fd30 & 0x40) == 0)))) goto LAB_0b0f90;
    goto LAB_0b0f80;
  case 0x2a:
switchD_0b41ba_caseD_2a:
                    /* WARNING: This code block may not be properly labeled as switch case */
    _c_cru_ramp_spd_fade_lo = _c_cru_ramp_spd_fade_lo + CC12IC;
    goto code_r0x0b0550;
  case 0x2c:
switchD_0b41ba_caseD_2c:
                    /* WARNING: Bad instruction - Truncating control flow here */
                    /* WARNING: This code block may not be properly labeled as switch case */
    halt_baddata();
  case 0x2e:
switchD_0b41ba_caseD_2e:
                    /* WARNING: This code block may not be properly labeled as switch case */
    if (((!SUB21(uVar15 >> 3,0)) && ((DAT_00fd32 & 0x2000) == 0)) && (v_thr_limp_level == 0))
    goto code_r0x0b0f70;
LAB_0b0f80:
    if ((c_sport_force_en == '\0') || (DAT_09004c != -0x58)) {
      DAT_00fd32 = DAT_00fd32 & 0xbfff;
      return in_r4;
    }
LAB_0b0f90:
    DAT_00fd32 = DAT_00fd32 | 0x4000;
    return in_r4;
  case 0x30:
switchD_0b41ba_caseD_30:
                    /* WARNING: Bad instruction - Truncating control flow here */
                    /* WARNING: This code block may not be properly labeled as switch case */
    halt_baddata();
  case 0x32:
switchD_0b41ba_caseD_32:
                    /* WARNING: This code block may not be properly labeled as switch case */
    cVar4 = obd_fault_get_symptom();
    uVar15 = (ushort)(cVar4 == '\x04') << 3;
switchD_0b41ba_caseD_16:
                    /* WARNING: This code block may not be properly labeled as switch case */
    if (((SUB21(uVar15 >> 3,0)) || (cVar4 = obd_fault_get_symptom(1), cVar4 == '\x05')) ||
       (uVar11 = obd_fault_get_symptom(1), (char)uVar11 == '\x02')) {
      uVar11 = obd_fault_heal(1);
      v_flt_present_bits = v_flt_present_bits & 0xfffd | v_flt_status_tmp & 2;
    }
    return uVar11;
  case 0x34:
    goto switchD_0b41ba_caseD_34;
  case 0x36:
switchD_0b41ba_caseD_36:
                    /* WARNING: Bad instruction - Truncating control flow here */
                    /* WARNING: This code block may not be properly labeled as switch case */
    halt_baddata();
  case 0x38:
switchD_0b41ba_caseD_38:
                    /* WARNING: Bad instruction - Truncating control flow here */
                    /* WARNING: This code block may not be properly labeled as switch case */
    halt_baddata();
  case 0x3a:
switchD_0b41ba_caseD_3a:
                    /* WARNING: Bad instruction - Truncating control flow here */
                    /* WARNING: This code block may not be properly labeled as switch case */
    halt_baddata();
  case 0x3c:
switchD_0b41ba_caseD_3c:
                    /* WARNING: This code block may not be properly labeled as switch case */
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x3e:
switchD_0b41ba_caseD_3e:
                    /* WARNING: This code block may not be properly labeled as switch case */
    _P5 = _P5 & 0xfeff;
    if ((unaff_r9 != 0x7fff) || ((short)uVar13 < 1)) goto switchD_0b41ba_caseD_44;
    goto LAB_0b3c32;
  case 0x40:
switchD_0b41ba_caseD_40:
                    /* WARNING: Bad instruction - Truncating control flow here */
                    /* WARNING: This code block may not be properly labeled as switch case */
    halt_baddata();
  case 0x42:
    goto switchD_0b41ba_caseD_42;
  case 0x44:
switchD_0b41ba_caseD_44:
                    /* WARNING: This code block may not be properly labeled as switch case */
    v_cru_integral = lib_add_u16_s16_sat_u16(uVar13);
    uVar11 = (ushort)(v_cru_integral < 0x7fff) << 1 | (ushort)(v_cru_integral == 0x7fff) << 3;
    goto code_r0x0b3c28;
  case 0x46:
switchD_0b41ba_caseD_46:
                    /* WARNING: This code block may not be properly labeled as switch case */
    goto code_r0x0b04e2;
  case 0x48:
    goto switchD_0b41ba_caseD_48;
  case 0x4a:
switchD_0b41ba_caseD_4a:
                    /* WARNING: This code block may not be properly labeled as switch case */
    uVar11 = (ushort)(-1 < (short)DAT_00fdfe) << 3;
    DAT_00fdfe = DAT_00fdfe | 0x8000;
code_r0x0b3c28:
    if (!(bool)((byte)(uVar11 >> 3) | (byte)(uVar11 >> 1) & 1)) {
      v_cru_integral = 0x7fff;
    }
LAB_0b3c32:
    uVar15 = (ushort)(v_cru_ramp_step == 0) << 3;
switchD_0b41ba_caseD_50:
                    /* WARNING: This code block may not be properly labeled as switch case */
    if (SUB21(uVar15 >> 3,0)) {
      sVar8 = lib_muldiv_s16_u16_u16_trunc_sat
                        (v_cru_err_shaped,(ushort)v_cru_kp * (ushort)v_cru_kgear,0x80);
      sVar12 = sVar8;
      if ((v_cru_flags2 & 1) != 0) {
        if (sVar8 < v_cru_prop) {
          sVar12 = lib_sub_sat_s16(v_cru_prop,(ushort)c_cru_prop_slew << 5);
          if (sVar12 <= sVar8) goto LAB_0b3c94;
        }
        else {
          sVar12 = lib_add_sat_s16(v_cru_prop,(ushort)c_cru_prop_slew << 5);
          if (sVar8 <= sVar12) {
LAB_0b3c94:
            v_cru_flags2 = v_cru_flags2 & 0xfffe;
            sVar12 = sVar8;
          }
        }
      }
    }
    else {
      v_cru_flags2 = v_cru_flags2 | 1;
      if (v_cru_ramp_step < 1) {
        uVar9 = lib_abs_s16_rt(v_cru_ramp_step);
        uVar11 = lib_map2d_u8_x8y16(0x8cae,v_rpm32,uVar9);
        v_cru_prop = (uVar11 & 0xff) * -0x80;
      }
      else {
        uVar9 = lib_abs_s16_rt(v_cru_ramp_step);
        uVar11 = lib_map2d_u8_x8y16(0x8ca2,v_rpm32,uVar9);
        v_cru_prop = (uVar11 & 0xff) << 7;
      }
      uVar9 = lib_muldiv_s16_u16_u16_trunc_sat
                        (v_cru_err_shaped,(ushort)v_cru_kp * (ushort)v_cru_kgear,0x80);
      uVar9 = lib_mul_s16_u8_shr8(uVar9,c_cru_kp_ramp_scale);
      uVar10 = lib_mul_s16_shr8_sat(v_cru_prop,(ushort)v_cru_kgear << 2);
      sVar12 = lib_add_sat_s16(uVar10,uVar9);
    }
    v_cru_prop = sVar12;
    v_cru_prop = lib_clamp_s16(v_cru_prop,0xc000,0x4000);
    if (v_cru_prop < 0) {
      if (v_cru_prop == -0x8000) {
        v_cru_prop = -0x7fff;
      }
      uVar11 = lib_sub_sat_u16(v_cru_integral,v_cru_prop * -2);
    }
    else {
      uVar11 = lib_add_sat_u16(v_cru_integral,v_cru_prop << 1);
    }
    uVar14 = uVar11;
    if (0x7fff < uVar11) {
      uVar14 = 0x7fff;
    }
    if ((v_cru_flags & 0x8000) == 0) {
      if (v_cru_demand < uVar14) {
        uVar11 = lib_add_sat_u16(v_cru_demand,c_cru_demand_rate);
        if (uVar14 <= uVar11) goto LAB_0b3db2;
      }
      else {
        uVar11 = lib_sub_sat_u16(v_cru_demand,c_cru_demand_rate);
        if (uVar11 <= uVar14) goto LAB_0b3db2;
      }
      uVar14 = uVar11;
    }
    else {
      v_cru_flags = v_cru_flags & 0x7fff;
    }
LAB_0b3db2:
    v_cru_demand = uVar14;
    if (v_cru_ctrl_state == '\0') {
      v_cru_demand_f = v_pedal_demand;
      v_cru_pedal_equiv = 0;
    }
    else {
      if (v_cru_demand_f < uVar14) {
        v_cru_demand_f = lib_lerp_u16(v_cru_demand_f,uVar14,(ushort)c_cru_demand_filt_dn._1_1_ << 8)
        ;
      }
      else {
        v_cru_demand_f = lib_lerp_u16(v_cru_demand_f,uVar14,(ushort)(byte)c_cru_demand_filt_dn << 8)
        ;
      }
      if (v_trans_mode == '\x02') {
        uVar11 = lib_map2d_u8_x8y16(0x8c96,v_rpm32,v_cru_demand_f);
        v_cru_pedal_equiv = (undefined1)uVar11;
      }
      else {
        uVar11 = lib_map2d_u8_x8y16(0x8c8a,v_rpm32,v_cru_demand_f);
        v_cru_pedal_equiv = (undefined1)uVar11;
      }
    }
    return uVar11;
  case 0x4c:
switchD_0b41ba_caseD_4c:
                    /* WARNING: Bad instruction - Truncating control flow here */
                    /* WARNING: This code block may not be properly labeled as switch case */
    halt_baddata();
  case 0x4e:
    goto switchD_0b41ba_caseD_4e;
  case 0x50:
    goto switchD_0b41ba_caseD_50;
  case 0x52:
    goto switchD_0b41ba_caseD_52;
  case 0x54:
    goto switchD_0b41ba_caseD_54;
  case 0x56:
switchD_0b41ba_caseD_56:
                    /* WARNING: Bad instruction - Truncating control flow here */
                    /* WARNING: This code block may not be properly labeled as switch case */
    halt_baddata();
  case 0x57:
  case 0x5d:
  case 99:
  case 0x8e:
switchD_0b41ba_caseD_57:
                    /* WARNING: This code block may not be properly labeled as switch case */
    DPP0 = DPP0 + -0xd09 + (ushort)((byte)(uVar15 >> 1) & 1);
switchD_0b41ba_caseD_1d:
                    /* WARNING: This code block may not be properly labeled as switch case */
    DAT_00d120 = 0x16;
    DAT_00d122 = *(undefined1 *)((uint3)(uVar14 + 2 & 0x3fff) + 0x70000);
    can_api_request(0xd120);
    sys_call_far_r4r5();
    return 0;
  case 0x58:
switchD_0b41ba_caseD_58:
                    /* WARNING: Bad instruction - Truncating control flow here */
                    /* WARNING: This code block may not be properly labeled as switch case */
    halt_baddata();
  case 0x5a:
switchD_0b41ba_caseD_5a:
                    /* WARNING: This code block may not be properly labeled as switch case */
    goto LAB_0b04ba;
  case 0x5c:
switchD_0b41ba_caseD_5c:
    uVar11 = DAT_00fd2e;
                    /* WARNING: This code block may not be properly labeled as switch case */
    goto LAB_0b0a32;
  case 0x5e:
switchD_0b41ba_caseD_5e:
                    /* WARNING: Bad instruction - Truncating control flow here */
                    /* WARNING: This code block may not be properly labeled as switch case */
    halt_baddata();
  case 0x60:
    goto switchD_0b41ba_caseD_60;
  case 0x62:
switchD_0b41ba_caseD_62:
                    /* WARNING: This code block may not be properly labeled as switch case */
    if ((DAT_00fdb2 & 0x20) == 0) {
      uVar11 = DAT_00fd2e & 0xfdff;
      if ((DAT_00fdb2 & 0x10) != 0) {
        DAT_00fd2e = DAT_00fd2e & 0xedff;
        goto switchD_0b41ba_caseD_5c;
      }
    }
    else {
      uVar11 = DAT_00fd2e & 0xf5ff;
    }
LAB_0b0a32:
    DAT_00fd2e = uVar11;
    if ((DAT_00fd2e & 0x200) == 0) {
      DAT_00d138 = 0x7fff;
    }
    else {
      DAT_00d138 = DAT_00d148 * 8 + 0xe700;
    }
    if ((DAT_00fd2e & 0x400) == 0) {
      DAT_00d136 = 0x7fff;
    }
    else {
      uVar14 = DAT_00d148 * 8 + 0xe700;
switchD_0b41ba_caseD_60:
                    /* WARNING: This code block may not be properly labeled as switch case */
      DAT_00d136 = uVar14;
    }
    if ((DAT_00fd2e & 0x800) == 0) {
      DAT_00d13c = 0;
    }
    else {
switchD_0b41ba_caseD_4e:
                    /* WARNING: This code block may not be properly labeled as switch case */
      uVar14 = DAT_00d148 * 8 + 0xe700;
switchD_0b41ba_caseD_48:
                    /* WARNING: This code block may not be properly labeled as switch case */
      DAT_00d13c = uVar14;
    }
switchD_0b41ba_caseD_42:
                    /* WARNING: This code block may not be properly labeled as switch case */
    if ((DAT_00fd2e & 0x1000) == 0) {
      DAT_00d13a = 0;
    }
    else {
      uVar14 = DAT_00d148 << 3;
switchD_0b41ba_caseD_54:
                    /* WARNING: This code block may not be properly labeled as switch case */
      DAT_00d13a = uVar14 + 0xe700;
    }
    DAT_00d134 = CONCAT11(DAT_00d129,DAT_00d12a) >> 2;
    if (((DAT_00fd2e & 0x200) == 0) && ((DAT_00fd2e & 0x400) == 0)) {
      DAT_00fd30 = DAT_00fd30 | 1;
    }
    else {
      if ((DAT_00fd30 & 1) != 0) {
code_r0x0b0ab8:
        DAT_00d13e = 0x7fff;
        DAT_00fd30 = DAT_00fd30 & 0xfffe;
      }
      if ((short)DAT_00d138 < (short)DAT_00d13e) {
        DAT_00d13e = DAT_00d138;
      }
      if ((short)DAT_00d136 < (short)DAT_00d13e) {
        DAT_00d13e = DAT_00d136;
      }
    }
    return in_r4;
  case 100:
    goto switchD_0b41ba_caseD_64;
  case 0x66:
switchD_0b41ba_caseD_66:
                    /* WARNING: Bad instruction - Truncating control flow here */
                    /* WARNING: This code block may not be properly labeled as switch case */
    halt_baddata();
  case 0x68:
switchD_0b41ba_caseD_68:
                    /* WARNING: This code block may not be properly labeled as switch case */
    goto code_r0x0b04d6;
  case 0x6a:
switchD_0b41ba_caseD_6a:
                    /* WARNING: Bad instruction - Truncating control flow here */
                    /* WARNING: This code block may not be properly labeled as switch case */
    halt_baddata();
  case 0x6c:
switchD_0b41ba_caseD_6c:
                    /* WARNING: Bad instruction - Truncating control flow here */
                    /* WARNING: This code block may not be properly labeled as switch case */
    halt_baddata();
  case 0x6e:
switchD_0b5628_caseD_0:
                    /* WARNING: This code block may not be properly labeled as switch case */
    if (((v_mon_faults_a & 0x20) == 0) && ((v_mon_faults_a & 0x40) == 0)) {
      v_thst_target = c_thst_target_def;
      DAT_00d1c2 = 0;
    }
    else {
      v_thst_target = c_thst_target_low;
      DAT_00d1c2 = 0xffff;
    }
    v_thst_ff = 0;
    DAT_00d1c6 = 0;
    v_thst_i = 0;
    if (((v_pwr_flags & 0x800) == 0) && ((v_eng_flags & 1) != 0)) {
      v_thst_state = 4;
      goto LAB_0b5c1a;
    }
    if ((v_mon_faults_a & 4) != 0) {
      v_thst_state = 5;
      goto LAB_0b5c1a;
    }
    if (((v_mon_faults_a & 0x20) != 0) && ((v_drv_flags2 & 0x20) != 0)) goto LAB_0b5788;
    if (((v_mon_faults_a & 8) != 0) && ((v_drv_flags2 & 0x20) != 0)) goto LAB_0b5b8a;
    if (((v_mon_faults_a & 0x10) == 0) || ((v_drv_flags2 & 0x20) == 0)) goto LAB_0b5c1a;
    goto LAB_0b5ba0;
  case 0x6f:
switchD_0b5628_caseD_1:
                    /* WARNING: This code block may not be properly labeled as switch case */
    v_thst_target = c_thst_target_def;
    v_thst_ff = lib_map2d_u16_x8y8(0x8dde,v_rpm32,c_thst_target_def);
    sVar12 = lib_map2d_u16_x8y16(0x8dea,v_thst_err + 0x80,v_ect_rate_f + -0x8000);
    DAT_00d1c6 = sVar12 + 0x8000;
    bVar6 = v_thst_err;
    if ((char)v_thst_err < '\0') {
      bVar6 = -v_thst_err;
    }
    if (bVar6 <= c_thst_i_err_max) {
      sVar12 = lib_map1d_u16_x8(0x8df6,v_thst_err + 0x80);
      v_thst_i = lib_add_sat_s16(v_thst_i,sVar12 + -0x8000);
    }
    uVar11 = v_thst_ff + v_thst_i + DAT_00d1c6;
    uVar14 = ((short)v_thst_ff >> 0xf) + ((short)v_thst_i >> 0xf) +
             (ushort)CARRY2(v_thst_ff,v_thst_i) + ((short)DAT_00d1c6 >> 0xf) +
             (ushort)CARRY2(v_thst_ff + v_thst_i,DAT_00d1c6);
    if ((short)uVar14 < (short)(ushort)(uVar11 < 0x333)) {
      DAT_00d1c2 = 0x666;
      v_thst_i = uVar7;
    }
    else if (uVar14 == uVar11 < 0x7ccc && uVar11 == 0x7ccc ||
             (short)uVar14 < (short)(ushort)(uVar11 < 0x7ccc)) {
      DAT_00d1c2 = uVar11 * 2;
    }
    else {
      DAT_00d1c2 = 0xf999;
      v_thst_i = uVar7;
    }
    if ((v_drv_flags2 & 0x20) == 0) goto switchD_0b5628_default;
    if ((v_mon_faults_a & 0x20) != 0) {
LAB_0b5788:
      v_thst_state = 3;
      goto LAB_0b5c1a;
    }
LAB_0b5b94:
    if ((((v_mon_faults_a & 0x10) == 0) || ((v_mon_faults_a & 0x20) != 0)) ||
       ((v_mon_faults_a & 8) != 0)) goto LAB_0b5c1a;
LAB_0b5ba0:
    v_thst_state = 2;
    goto LAB_0b5c1a;
  case 0x70:
switchD_0b5628_caseD_2:
                    /* WARNING: This code block may not be properly labeled as switch case */
    if (v_gear < 9) {
                    /* WARNING: Could not recover jumptable at 0x0b57a6. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      uVar11 = (*(code *)((uint3)*(ushort *)((ushort)v_gear * 2 + 0x8e1a & 0x3fff) | 0xb0000))();
      return uVar11;
    }
    break;
  case 0x71:
switchD_0b5628_caseD_3:
                    /* WARNING: This code block may not be properly labeled as switch case */
    v_thst_target = c_thst_target_low;
    v_thst_ff = lib_map2d_u16_x8y8(0x8dde,v_rpm32,c_thst_target_low);
    sVar12 = lib_map2d_u16_x8y16(0x8dea,v_thst_err + 0x80,v_ect_rate_f + -0x8000);
    DAT_00d1c6 = sVar12 + 0x8000;
    bVar6 = v_thst_err;
    if ((char)v_thst_err < '\0') {
      bVar6 = -v_thst_err;
    }
    if (bVar6 <= c_thst_i_err_max) {
      sVar12 = lib_map1d_u16_x8(0x8df6,v_thst_err + 0x80);
      v_thst_i = lib_add_sat_s16(v_thst_i,sVar12 + -0x8000);
    }
    uVar11 = v_thst_ff + v_thst_i + DAT_00d1c6;
    uVar14 = ((short)v_thst_ff >> 0xf) + ((short)v_thst_i >> 0xf) +
             (ushort)CARRY2(v_thst_ff,v_thst_i) + ((short)DAT_00d1c6 >> 0xf) +
             (ushort)CARRY2(v_thst_ff + v_thst_i,DAT_00d1c6);
    if ((short)uVar14 < (short)(ushort)(uVar11 < 0x333)) {
      DAT_00d1c2 = 0x666;
      v_thst_i = uVar7;
    }
    else if (uVar14 == uVar11 < 0x7ccc && uVar11 == 0x7ccc ||
             (short)uVar14 < (short)(ushort)(uVar11 < 0x7ccc)) {
      DAT_00d1c2 = uVar11 * 2;
    }
    else {
      DAT_00d1c2 = 0xf999;
      v_thst_i = uVar7;
    }
    if ((v_drv_flags2 & 0x20) != 0) {
      if (((v_mon_faults_a & 8) != 0) && ((v_mon_faults_a & 0x20) == 0)) {
LAB_0b5b8a:
        v_thst_state = 1;
        goto LAB_0b5c1a;
      }
      goto LAB_0b5b94;
    }
    goto switchD_0b5628_default;
  case 0x72:
switchD_0b5628_caseD_4:
                    /* WARNING: This code block may not be properly labeled as switch case */
    if ((((v_mon_faults_a & 0x20) == 0) && ((v_mon_faults_a & 0x40) == 0)) &&
       ((v_mon_faults_a & 4) == 0)) {
      v_thst_target = c_thst_target_def;
      DAT_00d1c2 = 0;
    }
    else {
      v_thst_target = c_thst_target_low;
      DAT_00d1c2 = 0xffff;
    }
    v_thst_ff = 0;
    DAT_00d1c6 = 0;
    v_thst_i = 0;
    if ((v_pwr_flags & 0x800) == 0) goto LAB_0b5c1a;
    goto switchD_0b5628_default;
  case 0x73:
switchD_0b5628_caseD_5:
                    /* WARNING: This code block may not be properly labeled as switch case */
    v_thst_target = c_thst_target_flt;
    v_thst_ff = lib_map2d_u16_x8y8(0x8dde,v_rpm32,c_thst_target_flt);
    DAT_00d1c2 = v_thst_ff << 1;
    DAT_00d1c6 = 0;
    v_thst_i = 0;
    if ((((v_eng_flags & 1) == 0) || ((v_pwr_flags & 0x800) != 0)) && ((v_mon_faults_a & 4) != 0))
    goto LAB_0b5c1a;
switchD_0b5628_default:
    v_thst_state = 0;
    goto LAB_0b5c1a;
  case 0x74:
  case 0x75:
  case 0x7c:
switchD_0b41ba_caseD_74:
                    /* WARNING: This code block may not be properly labeled as switch case */
    v_thst_target_load = lib_map2d_u8_x8y16(0x8dae,v_rpm32,v_tq_act_ind + -0x8000);
    break;
  case 0x76:
switchD_0b41ba_caseD_76:
                    /* WARNING: This code block may not be properly labeled as switch case */
    v_thst_target_load = lib_map2d_u8_x8y16(0x8dba,v_rpm32,v_tq_act_ind + -0x8000);
    break;
  case 0x77:
switchD_0b41ba_caseD_77:
                    /* WARNING: This code block may not be properly labeled as switch case */
    v_thst_target_load = lib_map2d_u8_x8y16(0x8dc6,v_rpm32,v_tq_act_ind + -0x8000);
    break;
  case 0x78:
  case 0x79:
  case 0x7a:
  case 0x7b:
switchD_0b41ba_caseD_78:
                    /* WARNING: This code block may not be properly labeled as switch case */
    v_thst_target_load = lib_map2d_u8_x8y16(0x8dd2,v_rpm32,v_tq_act_ind + -0x8000);
    break;
  case 0x7d:
switchD_0b41ba_caseD_7d:
                    /* WARNING: Bad instruction - Truncating control flow here */
                    /* WARNING: This code block may not be properly labeled as switch case */
    halt_baddata();
  case 0x7f:
switchD_0b41ba_caseD_7f:
                    /* WARNING: This code block may not be properly labeled as switch case */
    ADCIC = ADCIC | 0x200;
    DAT_00cc80 = 0;
    DAT_00cc9e = DAT_00cc9e & 0x7f;
    goto code_r0x0b133a;
  case 0x81:
    goto switchD_0b41ba_caseD_81;
  case 0x83:
switchD_0b41ba_caseD_83:
                    /* WARNING: Bad instruction - Truncating control flow here */
                    /* WARNING: This code block may not be properly labeled as switch case */
    halt_baddata();
  case 0x85:
switchD_0b41ba_caseD_85:
                    /* WARNING: Bad instruction - Truncating control flow here */
                    /* WARNING: This code block may not be properly labeled as switch case */
    halt_baddata();
  case 0x87:
switchD_0b41ba_caseD_87:
                    /* WARNING: This code block may not be properly labeled as switch case */
    ADCIC = ADCIC & 0xfdff;
code_r0x0b133a:
    if ((DAT_00fd34 & 0x1000) == 0) {
      in_r4 = imm_block_engine();
    }
    return in_r4;
  case 0x89:
switchD_0b41ba_caseD_89:
                    /* WARNING: This code block may not be properly labeled as switch case */
    PSW = PSW | 0x40;
    DAT_00fd32 = DAT_00fd32 & 0xfdff | 0x200;
switchD_0b41ba_caseD_81:
                    /* WARNING: This code block may not be properly labeled as switch case */
code_r0x0b0d90:
    cVar4 = lib_muldiv_u16_rnd_sat();
    DAT_00c786 = cVar4 + '\n';
    DAT_00c78e = DAT_00d127;
    uStack_4 = v_rpm;
    if (3000 < v_rpm) {
      uStack_4 = 3000;
    }
    puVar1 = &uStack_4;
code_r0x0b0dba:
    uVar9 = lib_muldiv_u16_rnd_sat(DAT_00c78e,0x1999,0x7ff);
    uVar13 = lib_muldiv_u16_rnd_sat(uVar9,v_ac_pressure,*puVar1);
switchD_0b41ba_caseD_1a:
                    /* WARNING: This code block may not be properly labeled as switch case */
    in_r4 = lib_mul_sat_u16(uVar13,0x14);
    DAT_00d14a = in_r4;
    if (c_ac_can_load_max < in_r4) {
      DAT_00d14a = c_ac_can_load_max;
    }
    DAT_00c78f = DAT_00d128;
    uVar11 = (ushort)DAT_00d129;
    DAT_00fdb2 = (ushort)DAT_00d12a;
    uVar15 = (DAT_00fdb2 & 4) >> 2;
    uVar14 = uVar15 << 6;
    uVar13 = (DAT_00fdb2 & 2) >> 1;
    uVar7 = uVar13 << 7;
    uVar11 = DAT_00fd32 & 0x437f | ((uVar11 & 0x20) >> 5) << 0xb | ((uVar11 & 8) >> 3) << 10 |
             ((uVar11 & 2) >> 1) << 0xc | (uVar11 & 1) << 7 | (ushort)(DAT_00d12a >> 7) << 0xd |
             DAT_00fdb2 << 0xf;
    if (v_trans_mode == '\0') {
      if ((uVar13 != 0) && (uVar15 == 0)) goto LAB_0b0e64;
LAB_0b0e6c:
      DAT_00fd34 = DAT_00fd34 & 0xfe3f | uVar14 | uVar7;
    }
    else {
      if ((((DAT_00fd30 & 0x20) != 0) || ((DAT_00fd30 & 0x10) != 0)) ||
         (((v_can_tcu_gear != '\b' && (DAT_00c780 != '\b')) || ((v_flt_active_50 & 0x10) != 0))))
      goto LAB_0b0e6c;
LAB_0b0e64:
      if ((v_flt_active_50 & 4) != 0) goto LAB_0b0e6c;
      DAT_00fd34 = DAT_00fd34 & 0xff3f | uVar14 | uVar7 | 0x100;
    }
    if ((v_can_flags & 0x2000) != 0) {
      if (((ushort)DAT_00c78b + ((DAT_00fd32 & 0x20) >> 5) + (DAT_00fd32 & 1) +
           ((DAT_00fd32 & 8) >> 3) + ((DAT_00fd32 & 2) >> 1) + ((DAT_00fd32 & 0x40) >> 6) & 1) == 0)
      {
        DAT_00fd32 = uVar11;
        in_r4 = lib_sub_sat_u8(DAT_00c78a,1);
        DAT_00c78a = (byte)in_r4;
        DAT_00fd34 = DAT_00fd34 & 0xfdff;
        uVar11 = DAT_00fd32;
      }
      else {
        DAT_00fd32 = uVar11;
        bVar6 = lib_add_sat_u8(DAT_00c78a,2);
        if (bVar6 < (byte)c_can380_err_max) {
          in_r4 = lib_add_sat_u8(DAT_00c78a,2);
        }
        else {
          in_r4 = (ushort)(byte)c_can380_err_max;
        }
        DAT_00c78a = (byte)in_r4;
        DAT_00fd34 = DAT_00fd34 | 0x200;
        uVar11 = DAT_00fd32;
      }
    }
    DAT_00fd32 = uVar11;
    if (DAT_00c78a == (byte)c_can380_err_max) {
      DAT_00fd32 = DAT_00fd32 | 0x10;
    }
    if ((((DAT_00fd34 & 2) == 0) || (c_cru_ignore_can_flt != '\0')) &&
       (((DAT_00fd34 & 4) == 0 && ((DAT_00fd34 & 0x200) == 0)))) {
      if ((DAT_00fd32 & 0x10) != 0) {
        uVar15 = (ushort)(c_cru_ignore_can_flt == '\0') << 3;
switchD_0b41ba_caseD_a1:
                    /* WARNING: This code block may not be properly labeled as switch case */
        if (SUB21(uVar15 >> 3,0)) goto LAB_0b0f14;
      }
      if ((((v_flt_active_50 & 0x400) == 0) && ((DAT_00fd30 & 0x20) == 0)) &&
         ((DAT_00fd30 & 0x10) == 0)) {
        DAT_00fd32 = DAT_00fd32 | 4;
        DAT_00fd34 = DAT_00fd34 & 0xfff7;
        return in_r4;
      }
    }
LAB_0b0f14:
    DAT_00fd34 = DAT_00fd34 | 8;
    DAT_00fd32 = DAT_00fd32 & 0xfff0;
    return in_r4;
  case 0x8b:
switchD_0b41ba_caseD_8b:
                    /* WARNING: Bad instruction - Truncating control flow here */
                    /* WARNING: This code block may not be properly labeled as switch case */
    halt_baddata();
  case 0x8d:
switchD_0b41ba_caseD_8d:
                    /* WARNING: This code block may not be properly labeled as switch case */
    uVar11 = DAT_00fdb2 & 0xffef | DAT_00fda0 & 0x10;
    if ((DAT_00fd74 & 0x1000) == 0) {
      uVar11 = v_ac_flags & 1 ^ 1;
      PSW = PSW & 0xffbf | uVar11 << 6;
      uVar11 = DAT_00fdb2 & 0xffeb | DAT_00fda0 & 0x10 | uVar11 << 2;
    }
    DAT_00fdb2 = uVar11;
    if ((v_can_flags & 0x2000) != 0) {
      DAT_00fdb2 = DAT_00fdb2 & 0xfffc | ((v_flt_present_bits & 0x80) >> 7) << 1 |
                   (v_flt_present_bits & 0x40) >> 6;
    }
    if (((DAT_00c769 ^ DAT_00fdb2) & 0xf0) != 0) {
      DAT_00fd2e = DAT_00fd2e | 4;
    }
    DAT_00c769 = (byte)DAT_00fdb2;
    diag_pid_read(5,0xc76a,1,0);
    diag_pid_read(0xf,0xc76b,1,0);
    in_r4 = lib_mul_u8_shr7_sat(v_ac_pressure,0xb6);
    uVar11 = in_r4 & 0xff;
    DAT_00fdb2._0_1_ = (byte)in_r4;
    if ((((DAT_00c77c != '\0') && ((byte)DAT_00fdb2 == '\0')) ||
        ((DAT_00c77c != -1 && ((byte)DAT_00fdb2 == -1)))) ||
       (DAT_00fdb2 = uVar11, in_r4 = lib_absdiff_u8(uVar11,DAT_00c77c), uVar11 = DAT_00fdb2,
       0x14 < (byte)in_r4)) {
      DAT_00fdb2 = uVar11;
      DAT_00fd2e = DAT_00fd2e | 4;
    }
    DAT_00c76c = (byte)DAT_00fdb2;
    if ((DAT_00fd2e & 4) != 0) {
      DAT_00fd2e = DAT_00fd2e & 0xfffb;
      DAT_00d152 = DAT_00d152 | 0x100;
      if (9 < DAT_00c75e) {
        DAT_00c75e = 9;
      }
    }
    DAT_00c771 = 0;
    DAT_00c772 = 0;
    v_can_tx_byte_c773 = c_can_tx_byte_c773;
    DAT_00c774 = DAT_00e418._1_1_;
    DAT_00c775 = (undefined1)DAT_00e418;
    if ((v_crk_flags2 & 4) != 0) {
      DAT_00fdb2 = 0x80;
      goto switchD_0b41ba_caseD_5a;
    }
    DAT_00fdb2 = 0x40;
LAB_0b04ba:
    if (((v_air_sens_flags & 4) == 0) && ((v_air_sens_flags & 8) == 0)) {
      DAT_00fdb2 = DAT_00fdb2 | 0x20;
    }
    else {
switchD_0b41ba_caseD_64:
                    /* WARNING: This code block may not be properly labeled as switch case */
      DAT_00fdb2 = DAT_00fdb2 | 0x10;
    }
    unaff_r6 = (ushort)v_thr_limp_level;
    if (v_thr_limp_level == 0) {
      DAT_00fdb2._0_1_ = (byte)DAT_00fdb2 | 1;
    }
    else if (v_thr_limp_level == 3) {
switchD_0b41ba_caseD_52:
                    /* WARNING: This code block may not be properly labeled as switch case */
      DAT_00fdb2._0_1_ = (byte)DAT_00fdb2 | 2;
    }
    else {
      if (v_thr_limp_level != 4) {
code_r0x0b04d6:
        if ((char)unaff_r6 != '\x10') {
          if ((char)unaff_r6 == '\b') {
            DAT_00fdb2._0_1_ = (byte)DAT_00fdb2 | 5;
          }
          else {
code_r0x0b04e2:
            if ((char)unaff_r6 == ' ') {
              DAT_00fdb2._0_1_ = (byte)DAT_00fdb2 | 7;
            }
            else if (((v_air_sens_flags & 4) == 0) && ((v_air_sens_flags & 8) == 0)) {
              DAT_00fdb2._0_1_ = (byte)DAT_00fdb2 | 3;
            }
          }
          goto LAB_0b0514;
        }
      }
      DAT_00fdb2._0_1_ = (byte)DAT_00fdb2 | 4;
    }
LAB_0b0514:
    if ((byte)DAT_00fdb2 != DAT_00c776) {
      DAT_00fd2e = DAT_00fd2e | 8;
    }
    DAT_00c776 = (byte)DAT_00fdb2;
    if ((((v_cyl_cut_flags & 0x1000) == 0) || ((DAT_00fd2a & 0x40) == 0)) ||
       ((v_obd_mon_inhibit & 0x4000) == 0)) {
      PSW = PSW & 0xffbf;
    }
    else {
      PSW = PSW | 0x40;
    }
    DAT_00fdb2 = (PSW & 0x40) >> 6;
    DAT_00fd2e = DAT_00fd2e & 0xfffe | DAT_00fdb2;
code_r0x0b0548:
    DAT_00fdb2 = DAT_00fdb2 | 2;
    if (v_thr_limp_level == 0) {
      if ((v_tps_start_flags & 0x8000) == 0) {
        DAT_00c77b = 0;
      }
      else {
        unaff_r6 = 1;
switchD_0b41ba_caseD_34:
                    /* WARNING: This code block may not be properly labeled as switch case */
        DAT_00c77b = (byte)unaff_r6;
      }
    }
    else {
code_r0x0b0550:
      DAT_00c77b = 3;
    }
    DAT_00fdb2 = DAT_00fdb2 | (DAT_00c77b & 3) << 6;
    uVar11 = DAT_00fdb2;
    if ((byte)DAT_00fdb2 != DAT_00c777) {
      DAT_00fd2e = DAT_00fd2e | 8;
    }
    DAT_00c777 = (byte)DAT_00fdb2;
    DAT_00c778 = 0;
    if ((DAT_00fd2e & 8) != 0) {
      DAT_00fd2e = DAT_00fd2e & 0xfff7;
      DAT_00d152 = DAT_00d152 | 0x100;
      if (1 < DAT_00c75f) {
        DAT_00c75f = 1;
      }
    }
    DAT_00fdb2 = uVar11;
    return in_r4;
  case 0x8f:
switchD_0b41ba_caseD_8f:
                    /* WARNING: Bad instruction - Truncating control flow here */
                    /* WARNING: This code block may not be properly labeled as switch case */
    halt_baddata();
  case 0x91:
switchD_0b41ba_caseD_91:
                    /* WARNING: Bad instruction - Truncating control flow here */
                    /* WARNING: This code block may not be properly labeled as switch case */
    halt_baddata();
  case 0x93:
switchD_0b41ba_caseD_93:
                    /* WARNING: This code block may not be properly labeled as switch case */
    PSW = PSW & 0xfffe | PSW & 1 | (DP2 & 0x1000) >> 0xc;
    goto code_r0x0b0dba;
  case 0x95:
switchD_0b41ba_caseD_95:
                    /* WARNING: Bad instruction - Truncating control flow here */
                    /* WARNING: This code block may not be properly labeled as switch case */
    halt_baddata();
  case 0x97:
  case 0x9d:
switchD_0b41ba_caseD_97:
                    /* WARNING: Bad instruction - Truncating control flow here */
                    /* WARNING: This code block may not be properly labeled as switch case */
    halt_baddata();
  case 0x99:
switchD_0b41ba_caseD_99:
                    /* WARNING: This code block may not be properly labeled as switch case */
    CC3IC = CC3IC | 0x8000;
    goto code_r0x0b0d90;
  case 0x9b:
switchD_0b41ba_caseD_9b:
                    /* WARNING: This code block may not be properly labeled as switch case */
    DPP0 = DPP0 + DAT_072cc0;
    sys_call_far_r4r5();
    return 0;
  case 0x9f:
switchD_0beffe_caseD_0:
                    /* WARNING: This code block may not be properly labeled as switch case */
    *(undefined1 *)((uint3)(unaff_r9 + 0x18 & 0x3fff) + 0x70000) =
         *(undefined1 *)
          ((uint3)(*(ushort *)((uint3)((ushort)unaff_r8 & 0x3fff) + 0x70000) & 0x3fff) + 0x70000);
    *(short *)((uint3)(uVar13 + 0xcc & 0x3fff) + 0x70000) = v_cam_tick_10ms;
    v_cam_flags = v_cam_flags | 0x10;
    *(undefined2 *)((uint3)(unaff_r6 & 0x3fff) + 0x70000) = 1;
    register0x0000 = (BADSPACEBASE *)&stack0xfffe;
    goto switchD_0beffe_default;
  case 0xa0:
    goto switchD_0b41ba_caseD_a0;
  case 0xa1:
    goto switchD_0b41ba_caseD_a1;
  case 0xa2:
    goto switchD_0b41ba_caseD_a2;
  case 0xa3:
switchD_0b41ba_caseD_a3:
                    /* WARNING: Bad instruction - Truncating control flow here */
                    /* WARNING: This code block may not be properly labeled as switch case */
    halt_baddata();
  case 0xa4:
  case 0xe6:
switchD_0b41ba_caseD_a4:
                    /* WARNING: This code block may not be properly labeled as switch case */
    DAT_00fd00 = DAT_00fd00 & 0xfffe;
  case 0xee:
switchD_0b41ba_caseD_ee:
                    /* WARNING: This code block may not be properly labeled as switch case */
    bVar6 = (char)psVar3 - 0xe;
    psVar3 = (short *)(ushort)bVar6;
    uVar15 = (ushort)(bVar6 < 4) << 1 | (ushort)(bVar6 == 4) << 3;
switchD_0b41ba_caseD_a2:
                    /* WARNING: This code block may not be properly labeled as switch case */
    if (!(bool)((byte)(uVar15 >> 3) | (byte)(uVar15 >> 1) & 1)) {
      v_cru_ref_gap = in_r4;
      return 0;
    }
switchD_0b41ba_caseD_d1:
                    /* WARNING: This code block may not be properly labeled as switch case */
    uVar11 = (ushort)psVar3 & 0xff;
switchD_0b41ba_caseD_a0:
                    /* WARNING: This code block may not be properly labeled as switch case */
                    /* WARNING: Could not recover jumptable at 0x0b0014. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    uVar11 = (*(code *)((uint3)*(ushort *)(uVar11 * 2 + 0x8c02 & 0x3fff) | 0xb0000))();
    return uVar11;
  case 0xa5:
switchD_0b41ba_caseD_a5:
                    /* WARNING: Bad instruction - Truncating control flow here */
                    /* WARNING: This code block may not be properly labeled as switch case */
    halt_baddata();
  case 0xa6:
  case 0xb2:
  case 0xb6:
  case 0xba:
  case 0xbe:
  case 0xc2:
  case 0xc6:
  case 0xca:
  case 0xce:
  case 0xd2:
  case 0xd6:
  case 0xda:
  case 0xf6:
  case 0xfa:
  case 0xfe:
switchD_0b41ba_can_api_request_cont:
                    /* WARNING: This code block may not be properly labeled as switch case */
    psVar3 = (short *)(ushort)*(byte *)((uint3)(uVar14 & 0x3fff) + 0x70000);
    goto switchD_0b41ba_caseD_ee;
  case 0xa7:
switchD_0b41ba_caseD_a7:
    DAT_00d12e = uVar14;
                    /* WARNING: This code block may not be properly labeled as switch case */
    _P5 = _P5 & 0xfffb;
    while( true ) {
      DAT_00d12e = DAT_00d12e + 1;
      uVar13 = uVar13 + 1;
      if ((2 < uVar13) || (6 < DAT_00d12c)) break;
      if (*(char *)((uint3)(DAT_00d12e & 0x3fff) + 0x70000) == '\0') {
        DAT_00c760 = *(byte *)((uint3)DAT_00d12c + 0x90bfa);
        DAT_00d130 = (ushort)DAT_00c760 * 0x10 + -0x4d8c;
        *(undefined1 *)((uint3)(DAT_00d12e & 0x3fff) + 0x70000) =
             *(undefined1 *)((uint3)((ushort)DAT_00c760 * 0x10 + 0xb276 & 0x3fff) + 0x70000);
        DAT_00d120 = 0x18;
        DAT_00d123 = *(undefined1 *)((uint3)(DAT_00d130 + 3U & 0x3fff) + 0x70000);
        DAT_00d122 = DAT_00c760;
        sys_call_far_r4r5();
        in_r4 = can_api_request(0xd120);
      }
      *(char *)((uint3)(DAT_00d12e & 0x3fff) + 0x70000) =
           *(char *)((uint3)(DAT_00d12e & 0x3fff) + 0x70000) + -1;
      DAT_00d12c = DAT_00d12c + 1;
    }
    if (DAT_00d12c < 7) {
      (&v_sched_q2)[v_sched_q2_wr] = 0x61;
      v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
      if (v_sched_q2_wr == v_sched_q2_rd) {
        v_sys_flags = v_sys_flags | 0x800;
        v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
      }
    }
    return in_r4;
  case 0xa8:
  case 0xaa:
  case 0xab:
  case 0xac:
  case 0xad:
switchD_0b41ba_caseD_a8:
                    /* WARNING: Bad instruction - Truncating control flow here */
                    /* WARNING: This code block may not be properly labeled as switch case */
    halt_baddata();
  case 0xa9:
switchD_0b41ba_caseD_a9:
                    /* WARNING: Bad instruction - Truncating control flow here */
                    /* WARNING: This code block may not be properly labeled as switch case */
    halt_baddata();
  case 0xae:
switchD_0b41ba_caseD_ae:
                    /* WARNING: This code block may not be properly labeled as switch case */
    uVar11 = obd_fault_report_deb(0x16,4);
    DAT_00fda0 = DAT_00fda0 & 0xffbf | ((v_flt_status_tmp & 2) >> 1) << 6;
    v_knk_flags = v_knk_flags | 0x10;
    return uVar11;
  case 0xaf:
    goto switchD_0b41ba_caseD_af;
  case 0xb0:
  case 0xb4:
  case 0xb8:
  case 0xbc:
  case 0xc0:
  case 0xc4:
  case 200:
  case 0xcc:
  case 0xdc:
  case 0xe0:
  case 0xe4:
  case 0xe8:
  case 0xec:
  case 0xf0:
  case 0xf4:
  case 0xfc:
switchD_0b41ba_caseD_b0:
                    /* WARNING: This code block may not be properly labeled as switch case */
    return in_r4;
  case 0xb1:
  case 0xb5:
  case 0xb9:
  case 0xbd:
  case 0xc1:
  case 0xc5:
  case 0xc9:
  case 0xcd:
  case 0xdd:
  case 0xe1:
  case 0xe2:
  case 0xe5:
  case 0xe9:
  case 0xed:
  case 0xf1:
  case 0xf5:
  case 0xfd:
switchD_0b41ba_caseD_b1:
                    /* WARNING: Bad instruction - Truncating control flow here */
                    /* WARNING: This code block may not be properly labeled as switch case */
    halt_baddata();
  case 0xb3:
switchD_0b41ba_caseD_b3:
                    /* WARNING: This code block may not be properly labeled as switch case */
    DAT_00c7aa = *(byte *)((uint3)param_1 + (uint3)param_2 * 0x10000);
    DAT_00c7ab = *(byte *)((uint3)(uVar14 + 0xa3) + (uint3)(uVar11 + (0xff5c < uVar14)) * 0x10000);
    uVar11 = (ushort)DAT_00c7aa << 8;
    param_1 = (ushort)DAT_00c7ab;
    goto code_r0x0b25f0;
  case 0xb7:
    goto switchD_0b41ba_caseD_b7;
  case 0xbb:
    goto switchD_0b41ba_caseD_bb;
  case 0xbf:
switchD_0b41ba_caseD_bf:
                    /* WARNING: This code block may not be properly labeled as switch case */
    puVar2 = (ushort *)CONCAT11((char)((ushort)&stack0xfffe >> 8),(char)&stack0xfffe * '\x02');
    uVar11 = extraout_r2;
    while( true ) {
      bVar6 = (&DAT_00cee5)[uVar11 & 0xff];
      *(byte *)puVar2 = bVar6;
      if (((*puVar2 & 0x8000) == 0) || ((v_can_flags & 0x2000) == 0)) {
        v_can_rx_flags = v_can_rx_flags | 0x400;
      }
      else {
        v_can_rx_flags = v_can_rx_flags & 0xfbff;
        psVar3 = (short *)(ushort)(byte)((char)psVar3 + 1);
      }
      if (((v_can_rx_flags & 0x400) != 0) || (3 < (byte)psVar3)) break;
      DAT_00c7b5 = *(byte *)((uint3)(((ushort)psVar3 & 0xff) + 0x1207) + 0x74000);
      uVar11 = (ushort)DAT_00c7b5;
      *(undefined1 *)((short)puVar2 + 1) = (&v_can2_rx2)[DAT_00c7b5];
    }
    if ((v_can_rx_flags & 0x400) == 0) {
      DAT_00c7b5 = 8;
      v_wheel_speed_raw = 0;
      return (ushort)bVar6;
    }
  case 0xc3:
switchD_0b41ba_caseD_c3:
                    /* WARNING: This code block may not be properly labeled as switch case */
    sVar12 = lib_abs_s16_rt(*puVar2 << 1);
    v_wheel_speed_raw = sVar12 >> 3;
    return sVar12 >> 3;
  case 199:
switchD_0b41ba_caseD_c7:
                    /* WARNING: This code block may not be properly labeled as switch case */
    uVar9 = lib_mul_u16_shrn_sat(uVar13,v_evap_air_flow_dly >> 1,4);
    uVar11 = unaff_r9;
    if ((v_evap_flags & 1) == 0) {
      v_purge_flow = evap_purge_flow_ratelim(v_purge_flow);
      uVar9 = evap_purge_flow_ratelim(uVar9,DAT_00d17a);
      uVar11 = v_purge_flow;
    }
    goto switchD_0b2d2e_default;
  case 0xcb:
switchD_0b41ba_caseD_cb:
    uVar11 = v_purge_flow;
    uVar9 = DAT_00d17a;
                    /* WARNING: This code block may not be properly labeled as switch case */
switchD_0b2d2e_default:
    DAT_00d17a = uVar9;
    v_purge_flow = uVar11;
    v_purge_per_stroke =
         lib_muldiv_u16_rnd_sat(v_purge_flow >> 2,c_evap_flow_to_fuel_k >> 1,v_rpm << 3);
    return v_purge_per_stroke;
  case 0xcf:
switchD_0b41ba_caseD_cf:
                    /* WARNING: This code block may not be properly labeled as switch case */
LAB_0b23b0:
    v_flt_active_50 = v_flt_active_50 & 0xffdf | ((v_flt_status_tmp & 2) >> 1) << 5;
LAB_0b23b4:
    if ((v_flt_active_50 & 0x20) != 0) {
      in_r4 = can_rx_init_b();
    }
    goto LAB_0b23bc;
  case 0xd0:
  case 0xd4:
switchD_0b41ba_caseD_d0:
                    /* WARNING: This code block may not be properly labeled as switch case */
    bVar6 = lib_add_sat_u8(*(undefined1 *)
                            ((uint3)(*(ushort *)((uint3)(unaff_00000000 + 4 & 0x3fff) + 0x70000) &
                                    0x3fff) + 0x70000),c_cam_err_deadband._1_1_);
    if (*(byte *)((uint3)(uVar13 + 0x12 & 0x3fff) + 0x70000) <= bVar6) {
      uVar5 = lib_u16_to_u8_sat(v_cam_tick_10ms - *unaff_r8);
      *(undefined1 *)((uint3)(uVar13 + 0xe0 & 0x3fff) + 0x70000) = uVar5;
      *(undefined1 *)((uint3)(unaff_r9 + 0x18 & 0x3fff) + 0x70000) =
           *(undefined1 *)
            ((uint3)(*(ushort *)((uint3)(unaff_00000000 & 0x3fff) + 0x70000) & 0x3fff) + 0x70000);
      *(short *)((uint3)((ushort)unaff_r8 & 0x3fff) + 0x70000) = v_cam_tick_10ms;
      *(undefined2 *)((uint3)(unaff_r6 & 0x3fff) + 0x70000) = 3;
    }
switchD_0beffe_default:
    uVar11 = cam_active_fault_rep(unaff_r7 & 0xff);
    *(char *)((uint3)(uVar13 + 0xd7 & 0x3fff) + 0x70000) = (char)((PSW & 0x40) >> 6);
    if (v_cam_ctrl_state == 2) {
      uVar11 = lib_sub_sat_u8(*(undefined1 *)
                               ((uint3)(*(ushort *)
                                         ((uint3)(*(ushort *)register0x0000 & 0x3fff) + 0x70000) &
                                       0x3fff) + 0x70000),
                              *(undefined1 *)
                               ((uint3)(*(ushort *)
                                         ((uint3)(*(ushort *)register0x0000 + 2 & 0x3fff) + 0x70000)
                                       & 0x3fff) + 0x70000));
      DAT_00c94e = (byte)uVar11;
      if ((DAT_00c94e <= *(byte *)((uint3)(unaff_r9 + 4 & 0x3fff) + 0x70000)) &&
         (DAT_00c94e <= *(byte *)((uint3)(uVar13 + 0x12 & 0x3fff) + 0x70000))) {
        uVar11 = lib_add_sat_u8(uVar11 & 0xff,(undefined1)c_cam_full_travel_band);
        DAT_00c94e = (byte)uVar11;
        if ((*(byte *)((uint3)(unaff_r9 + 4 & 0x3fff) + 0x70000) < DAT_00c94e) &&
           (*(byte *)((uint3)(uVar13 + 0x12 & 0x3fff) + 0x70000) < DAT_00c94e)) {
          *(undefined1 *)((uint3)(uVar13 + 0xd8 & 0x3fff) + 0x70000) = 1;
          return uVar11;
        }
      }
      *(undefined1 *)((uint3)(uVar13 + 0xd8 & 0x3fff) + 0x70000) = 0;
    }
    return uVar11;
  case 0xd1:
  case 0xd5:
    goto switchD_0b41ba_caseD_d1;
  case 0xd3:
switchD_0b41ba_caseD_d3:
                    /* WARNING: This code block may not be properly labeled as switch case */
    _P5 = CONCAT11((undefined1)DAT_00ffa3,P5 ^ bRam00f2f7);
    goto LAB_0b23bc;
  case 0xd7:
  case 0xdb:
switchD_0b41ba_caseD_d7:
                    /* WARNING: This code block may not be properly labeled as switch case */
    obd_dtc_clear(0x58);
    obd_dtc_clear(0x59);
    obd_dtc_clear(0x5a);
    uVar11 = obd_dtc_clear(0x5b);
    return uVar11;
  case 0xd8:
switchD_0b41ba_caseD_d8:
                    /* WARNING: This code block may not be properly labeled as switch case */
    sVar12 = lib_map2d_u16_x16y8((uVar14 - *psVar3) - (ushort)((byte)(uVar15 >> 1) & 1),
                                 (char)psVar3 + -0x80);
    lib_axis_idx_a_u8(0x2d0,0x1d,v_gear_copy_a);
    uVar9 = lib_split1d_step_u16(0x2ba,0x1e);
    v_idle_pd_tq_eng = lib_mul_s16_u16_shr15_sat(sVar12 + -0x8000,uVar9);
    if (v_idle_pd_tq < v_idle_pd_tq_eng) {
      v_cyl_cut_flags = v_cyl_cut_flags | 0x200;
    }
    if (((v_cyl_cut_flags & 0x200) != 0) || (c_idle_pd_eng_direct != '\0')) {
      v_idle_pd_tq = v_idle_pd_tq_eng;
    }
    goto LAB_0bb868;
  case 0xd9:
  case 0xf9:
switchD_0b41ba_caseD_d9:
                    /* WARNING: Bad instruction - Truncating control flow here */
                    /* WARNING: This code block may not be properly labeled as switch case */
    halt_baddata();
  case 0xde:
  case 0xf2:
switchD_0b41ba_caseD_de:
                    /* WARNING: Bad instruction - Truncating control flow here */
                    /* WARNING: This code block may not be properly labeled as switch case */
    halt_baddata();
  case 0xdf:
  case 0xe3:
  case 0xe7:
  case 0xeb:
  case 0xef:
  case 0xf3:
switchD_0b41ba_caseD_df:
                    /* WARNING: This code block may not be properly labeled as switch case */
    if ((bool)((byte)uVar15 & 1 ^ (byte)(uVar15 >> 2) & 1)) {
      in_r4 = (*(code *)((uint3)unaff_r7 | 0xb0000))();
    }
code_r0x0b25f0:
    uVar11 = uVar11 + param_1;
    uVar14 = (uVar11 & 0x5555) + ((uVar11 & 0xaaaa) >> 1);
    uVar14 = (uVar14 & 0x3333) + ((uVar14 & 0xcccc) >> 2);
    param_1 = uVar14 & 0xf0f;
switchD_0b41ba_caseD_af:
                    /* WARNING: This code block may not be properly labeled as switch case */
    param_1 = param_1 + ((uVar14 & 0xf0f0) >> 4);
    if (((DAT_00c7aa == 0xff) && (DAT_00c7ab == 0xff)) || ((param_1 & 0xff) + (param_1 >> 8) < 2)) {
      v_can_netcfg = 0;
    }
    else {
      v_can_flags = v_can_flags | 0x1000;
      v_can_netcfg = uVar11;
    }
    if ((v_can_netcfg & 0x100) == 0) {
      v_can_flags = v_can_flags & 0xbfff;
    }
    else {
      v_can_flags = v_can_flags | 0x4000;
    }
    if ((v_can_netcfg & 0x200) == 0) {
      v_can_flags = v_can_flags & 0x7fff;
    }
    else {
      v_can_flags = v_can_flags | 0x8000;
    }
    if ((v_can_netcfg & 0x400) == 0) {
      v_can_rx_flags = v_can_rx_flags & 0xfffe;
    }
    else {
      v_can_rx_flags = v_can_rx_flags | 1;
    }
    if ((v_can_netcfg & 0x2000) == 0) {
      v_can_rx_flags = v_can_rx_flags & 0xfffd;
    }
    else {
      v_can_rx_flags = v_can_rx_flags | 2;
    }
    if ((v_can_netcfg & 0x1000) == 0) {
      v_can_rx_flags = v_can_rx_flags & 0xfff7;
      return in_r4;
    }
    v_can_rx_flags = v_can_rx_flags | 8;
    return in_r4;
  case 0xea:
switchD_0b41ba_caseD_ea:
                    /* WARNING: Bad instruction - Truncating control flow here */
                    /* WARNING: This code block may not be properly labeled as switch case */
    halt_baddata();
  case 0xf7:
switchD_0b41ba_caseD_f7:
                    /* WARNING: This code block may not be properly labeled as switch case */
    uVar14 = (DAT_00fdb2 & 0x80) >> 7;
    uVar11 = v_drv_misc_flags & 0xfffe | uVar14;
    DAT_00d168 = CONCAT11(DAT_00cedd,DAT_00cede);
    DAT_00d174 = DAT_00d168 & 0xfff;
    DAT_00d166 = CONCAT11(DAT_00cedf,DAT_00cee0);
    bVar6 = v_can2_rx1 & 3;
    uVar7 = (ushort)DAT_00c7b0;
    if (DAT_00c7b0 == 3) {
      DAT_00c7b0 = 0;
    }
    else {
      DAT_00c7b0 = DAT_00c7b0 + 1;
    }
    if (bVar6 == DAT_00c7b0) {
      if ((DAT_00c7b3 != 0) && (DAT_00c7b3 = DAT_00c7b3 + 1, 9 < DAT_00c7b3)) {
        DAT_00c7b3 = 0;
        DAT_00c7b2 = 0;
      }
    }
    else {
      DAT_00c7b0 = bVar6;
      if ((v_can_flags & 0x2000) != 0) {
        DAT_00c7b2 = DAT_00c7b2 + 1;
        DAT_00c7b3 = DAT_00c7b3 + 1;
        if (2 < DAT_00c7b2) {
          DAT_00c7b2 = 0;
          DAT_00c7b3 = 0;
          v_esp_msg_error = '\x01';
        }
      }
    }
    uVar15 = v_can_rx_flags | 0x3c0;
    if (v_esp_msg_error == '\0') {
      if (-CONCAT11(DAT_00cedf,DAT_00cee0) != DAT_00c7b0 + DAT_00d168) {
        if ((v_can_flags & 0x2000) != 0) {
          DAT_00c7b1 = DAT_00c7b1 + 1;
        }
        if (9 < DAT_00c7b1) {
          v_esp_msg_error = '\x02';
          DAT_00c7b1 = 0;
        }
        goto LAB_0b2854;
      }
      if (uVar14 != 0) goto LAB_0b2854;
      DAT_00fdb2 = (ushort)DAT_00cedd;
      if ((DAT_00cedd & 0x80) == 0) {
        v_can_rx_flags = uVar15 & 0xfcff;
        if ((DAT_00cedd & 0x40) == 0) {
          v_can_rx_flags = uVar15 & 0xfc7f;
        }
        else if ((DAT_00cedd & 0x20) == 0) {
          if ((DAT_00cedd & 0x10) != 0) {
            v_can_rx_flags = uVar15 & 0xfc7f;
          }
          goto LAB_0b2894;
        }
        v_can_rx_flags = v_can_rx_flags & 0xffbf;
        goto LAB_0b2894;
      }
      v_can_rx_flags = uVar15 & 0xff3f;
      if ((DAT_00cedd & 0x20) != 0) {
        v_can_rx_flags = uVar15 & 0xfe3f;
        goto LAB_0b2894;
      }
      if ((DAT_00cedd & 0x10) == 0) goto LAB_0b2894;
    }
    else {
LAB_0b2854:
      v_can_rx_flags = uVar15 & 0xfe3f;
    }
    v_can_rx_flags = v_can_rx_flags & 0xfdff;
LAB_0b2894:
    if ((v_can_rx_flags & 0x40) == 0) {
      v_esp_tq_red_fast = 0x7fff;
    }
    else {
      v_esp_tq_red_fast = DAT_00d174 * 8 + -0x1900;
    }
    if ((v_can_rx_flags & 0x80) == 0) {
      v_esp_tq_red_slow = 0x7fff;
    }
    else {
      v_esp_tq_red_slow = DAT_00d174 * 8 + -0x1900;
    }
    if ((v_can_rx_flags & 0x100) == 0) {
      v_esp_tq_inc_fast = 0;
    }
    else {
      v_esp_tq_inc_fast = DAT_00d174 * 8 + -0x1900;
    }
    if ((v_can_rx_flags & 0x200) == 0) {
      v_esp_tq_inc_slow = 0;
    }
    else {
      v_esp_tq_inc_slow = DAT_00d174 * 8 + -0x1900;
    }
    if (((v_can_rx_flags & 0x40) == 0) && ((v_can_rx_flags & 0x80) == 0)) {
      v_drv_misc_flags = uVar11 | 0x20;
    }
    else {
      if ((v_drv_misc_flags & 0x20) != 0) {
        v_esp_tq_red_min = 0x7fff;
        uVar11 = v_drv_misc_flags & 0xffde | uVar14;
      }
      v_drv_misc_flags = uVar11;
      if (v_esp_tq_red_fast < v_esp_tq_red_min) {
        v_esp_tq_red_min = v_esp_tq_red_fast;
      }
      if (v_esp_tq_red_slow < v_esp_tq_red_min) {
        v_esp_tq_red_min = v_esp_tq_red_slow;
      }
    }
    return uVar7;
  case 0xf8:
switchD_0b41ba_caseD_f8:
                    /* WARNING: This code block may not be properly labeled as switch case */
    if (-uVar14 < uVar13) {
      v_idle_pd_tq = 0;
    }
    else {
      v_idle_pd_tq = lib_add_sat_s16(v_idle_pd_tq,v_idle_pd_ramp_step);
    }
LAB_0bb868:
    lib_axis_set_a_u8(0x428,0x1d,v_ect);
    if (c_idle_p_off == '\0') {
      uVar9 = lib_split1d_u16(0x2b8c,0x1e);
      v_idle_tq_p = lib_mul_s16_u16_shr15_sat(v_idle_pd_tq,uVar9);
    }
    else {
      v_idle_tq_p = 0;
    }
    uVar9 = lib_split1d_u16(0x2b7c,0x1e);
    v_idle_tq_spark = lib_mul_s16_u16_shr15_sat(v_idle_pd_tq,uVar9);
    v_idle_pd_ramp_hist = (v_idle_pd_ramp_hist & 0xf) << 1 | (byte)(v_cyl_cut_flags >> 8) & 1;
    return v_idle_tq_spark;
  case 0xfb:
                    /* WARNING: This code block may not be properly labeled as switch case */
    v_sched_q3_rd = extraout_RL3 + 1U & 0x3f;
    return in_r4;
  case 0xff:
                    /* WARNING: This code block may not be properly labeled as switch case */
    PECC0 = PECC0 + sRam070bda;
    if ((DAT_00fd34 & 1) == 0) {
      if ((v_can_rx_flags & 0x20) == 0) {
        in_r4 = obd_fault_report_deb(0x55,0);
        goto LAB_0b23b0;
      }
      DAT_00d152 = DAT_00d152 & 0xdfff;
      if ((v_can_rx_flags & 2) == 0) {
        in_r4 = obd_dtc_clear(0x55);
      }
      else {
        if ((v_eng_flags2 & 0x10) != 0) {
          in_r4 = obd_fault_report_deb(0x55,1);
          goto switchD_0b41ba_caseD_cf;
        }
        v_flt_active_50 = v_flt_active_50 | 0x20;
      }
      goto LAB_0b23b4;
    }
LAB_0b23bc:
    DAT_00c7ac = DAT_00d152._1_1_;
    DAT_00c7ad = (undefined1)DAT_00d152;
    uVar11 = v_flt_active_50;
    if ((v_can_flags & 0x2000) == 0) goto LAB_0b2516;
    if (((v_can_rx_flags & 2) == 0) || ((DAT_00fd74 & 0x1000) == 0)) {
      obd_dtc_clear(0x5b);
    }
    else {
      if ((DAT_00fd32 & 0x200) == 0) {
        obd_fault_report_deb(0x5b,0);
      }
      else {
        obd_fault_report_deb(0x5b,1);
      }
      v_flt_active_50 = v_flt_active_50 & 0xf7ff | ((v_flt_status_tmp & 2) >> 1) << 0xb;
    }
    if (((v_can_rx_flags & 2) == 0) || ((DAT_00fd74 & 0x100) == 0)) {
      obd_dtc_clear(0x5a);
    }
    else {
      if ((DAT_00fd34 & 2) == 0) {
        if ((DAT_00fd34 & 4) == 0) {
          if ((DAT_00fd32 & 0x10) == 0) {
            obd_fault_report_deb(0x5a,0);
          }
          else {
switchD_0b41ba_caseD_bb:
                    /* WARNING: This code block may not be properly labeled as switch case */
            obd_fault_report_deb();
          }
        }
        else {
          obd_fault_report_deb(0x5a,2);
        }
      }
      else {
        obd_fault_report_deb(0x5a,1);
      }
      v_flt_active_50 = v_flt_active_50 & 0xfbff | ((v_flt_status_tmp & 2) >> 1) << 10;
    }
    if ((v_can_flags & 0x8000) == 0) {
      obd_dtc_clear(0x57);
    }
    else {
      psVar3 = (short *)(ushort)DAT_00c77e;
      uVar15 = (ushort)(DAT_00c77e == 1) << 3;
switchD_0b41ba_caseD_b7:
                    /* WARNING: This code block may not be properly labeled as switch case */
      if (SUB21(uVar15 >> 3,0)) {
        uVar9 = 1;
      }
      else if ((char)psVar3 == '\x02') {
        uVar9 = 2;
      }
      else {
        uVar9 = 0;
      }
      obd_fault_report_deb(0x57,uVar9);
      v_flt_active_50 = v_flt_active_50 & 0xff7f | ((v_flt_status_tmp & 2) >> 1) << 7;
    }
    if ((v_can_rx_flags & 1) == 0) {
      obd_dtc_clear(0x58);
      in_r4 = obd_dtc_clear(0x59);
      uVar11 = v_flt_active_50;
      goto LAB_0b2516;
    }
    if (v_esp_msg_error == '\x01') {
      uVar9 = 1;
    }
    else if (v_esp_msg_error == '\x02') {
      uVar9 = 2;
    }
    else {
      uVar9 = 0;
    }
    in_r4 = obd_fault_report_deb(0x58,uVar9);
    uVar11 = v_flt_active_50 & 0xfeff | ((v_flt_status_tmp & 2) >> 1) << 8;
    if (((v_eng_flags & 2) == 0) && ((v_eng_flags2 & 0x10) != 0)) {
      if (DAT_00d156 != 0) {
        DAT_00d156 = DAT_00d156 + -1;
      }
    }
    else {
      DAT_00d156 = 300;
    }
    if (DAT_00d156 != 0) goto LAB_0b2516;
    if ((v_flt_active_50 & 0x40) == 0) {
      if ((v_can_rx_flags & 0x2000) == 0) {
        if ((v_can_rx_flags & 0x8000) == 0) goto LAB_0b24f0;
        uVar9 = 2;
      }
      else {
        uVar9 = 1;
      }
    }
    else {
LAB_0b24f0:
      uVar9 = 0;
    }
    v_flt_active_50 = uVar11;
    in_r4 = obd_fault_report_deb(0x59,uVar9);
    uVar11 = v_flt_active_50 & 0xfdff | ((v_flt_status_tmp & 2) >> 1) << 9;
LAB_0b2516:
    v_flt_active_50 = uVar11;
    if (v_can_busoff_hold == '\0') {
      if ((v_flt_active_50 & 4) == 0) {
        return in_r4;
      }
      uVar11 = obd_fault_report(0x52,0);
    }
    else {
      v_can_busoff_hold = v_can_busoff_hold + -1;
      uVar11 = obd_fault_report(0x52,1);
    }
    v_flt_active_50 = v_flt_active_50 & 0xfffb | ((v_flt_status_tmp & 2) >> 1) << 2;
    return uVar11;
  }
  if ((c_thst_vhigh < v_vehicle_speed) ||
     ((bVar6 = lib_sub_sat_u8(c_thst_vhigh,c_thst_vhigh_hys), bVar6 < v_vehicle_speed &&
      (DAT_00c7fe == c_thst_target_vhigh)))) {
    DAT_00c7fe = c_thst_target_vhigh;
  }
  else {
    DAT_00c7fe = c_thst_target_vnorm;
  }
  bVar6 = v_thst_target_load;
  if (DAT_00c7fe <= v_thst_target_load) {
    bVar6 = DAT_00c7fe;
  }
  if (v_thst_target_max < bVar6) {
    DAT_00c7ff = lib_sub_u8_sat_s8(v_thst_target_max,v_thst_target);
  }
  else if (bVar6 < v_thst_target_min) {
    DAT_00c7ff = lib_sub_u8_sat_s8(v_thst_target_min,v_thst_target);
  }
  else {
    DAT_00c7ff = lib_sub_u8_sat_s8(bVar6,v_thst_target);
  }
  DAT_00c800 = v_thst_target;
  if (DAT_00c801 == '\0') {
    if (DAT_00c7ff < c_thst_dtarget_dn) {
      DAT_00c801 = lib_step1d_u8_x8(0x8dfe,DAT_00c7ff + -0x80);
    }
  }
  else if ((c_thst_delay_ped_max < v_pedal_pos) || (c_thst_dtarget_dn < DAT_00c7ff)) {
    DAT_00c801 = '\0';
  }
  else {
    DAT_00c801 = DAT_00c801 + -1;
  }
  if (DAT_00c802 == '\0') {
    if (c_thst_dtarget_up < DAT_00c7ff) {
      DAT_00c802 = lib_step1d_u8_x8(0x8e06,DAT_00c7ff + -0x80);
    }
  }
  else if (DAT_00c7ff < c_thst_dtarget_up) {
    DAT_00c802 = '\0';
  }
  else {
    DAT_00c802 = DAT_00c802 + -1;
  }
  uVar11 = v_thst_i;
  if ((DAT_00c801 == '\0') && (DAT_00c802 == '\0')) {
    v_thst_target = v_thst_target_load;
    if (DAT_00c7fe <= v_thst_target_load) {
      v_thst_target = DAT_00c7fe;
    }
    if (v_thst_target_max < v_thst_target) {
      v_thst_target = v_thst_target_max;
    }
    else if (v_thst_target < v_thst_target_min) {
      v_thst_target = v_thst_target_min;
    }
  }
  v_thst_ff = lib_map2d_u16_x8y8(0x8dde,v_rpm32,v_thst_target);
  sVar12 = lib_map2d_u16_x8y16(0x8dea,v_thst_err + 0x80,v_ect_rate_f + -0x8000);
  DAT_00d1c6 = sVar12 + 0x8000;
  cVar4 = lib_sub_u8_sat_s8(v_thst_target,DAT_00c800);
  if (cVar4 < c_thst_dtarget_dn) {
    uVar11 = lib_mul_s16_u8_shr8(v_thst_i,c_thst_i_decay_dn);
    v_thst_i = uVar11;
  }
  else if (c_thst_dtarget_up < cVar4) {
    uVar11 = lib_mul_s16_u8_shr8(v_thst_i,c_thst_i_decay_up);
    v_thst_i = uVar11;
  }
  else {
    bVar6 = v_thst_err;
    if ((char)v_thst_err < '\0') {
      bVar6 = -v_thst_err;
    }
    if (bVar6 <= c_thst_i_err_max) {
      sVar12 = lib_map1d_u16_x8(0x8df6,v_thst_err + 0x80);
      v_thst_i = lib_add_sat_s16(v_thst_i,sVar12 + -0x8000);
    }
  }
  uVar14 = v_thst_ff + v_thst_i + DAT_00d1c6;
  uVar7 = ((short)v_thst_ff >> 0xf) + ((short)v_thst_i >> 0xf) + (ushort)CARRY2(v_thst_ff,v_thst_i)
          + ((short)DAT_00d1c6 >> 0xf) + (ushort)CARRY2(v_thst_ff + v_thst_i,DAT_00d1c6);
  if ((short)uVar7 < (short)(ushort)(uVar14 < 0x333)) {
    DAT_00d1c2 = 0x666;
    v_thst_i = uVar11;
  }
  else if (uVar7 == uVar14 < 0x7ccc && uVar14 == 0x7ccc ||
           (short)uVar7 < (short)(ushort)(uVar14 < 0x7ccc)) {
    DAT_00d1c2 = uVar14 * 2;
  }
  else {
    DAT_00d1c2 = 0xf999;
    v_thst_i = uVar11;
  }
  if ((v_drv_flags2 & 0x20) == 0) {
    v_thst_state = 0;
  }
  else if ((v_mon_faults_a & 0x20) == 0) {
    if (((v_mon_faults_a & 8) == 0) || ((v_mon_faults_a & 0x20) != 0)) goto LAB_0b5c1a;
    v_thst_state = 1;
  }
  else {
    v_thst_state = 3;
  }
  DAT_00c801 = '\0';
  DAT_00c802 = '\0';
LAB_0b5c1a:
  if ((DAT_00fdaa & 0x100) == 0) {
    if ((v_diag_ign_flags & 0x10) == 0) {
      if (c_thst_force_flt_duty == '\0') {
        if ((v_pwr_flags & 0x800) == 0) {
          DAT_00c7fc = c_thst_start_delay;
          v_thst_duty = c_thst_duty_init;
        }
        else if (DAT_00c7fc == '\0') {
          v_thst_duty = DAT_00d1c2;
        }
        else {
          DAT_00c7fc = DAT_00c7fc + -1;
        }
      }
      else {
        v_thst_duty = c_thst_duty_fault;
      }
    }
    else {
      v_thst_duty = DAT_00d360;
    }
  }
  else {
    v_thst_duty = 0xb333;
  }
  if (v_thst_duty < 0x666) {
    v_thst_duty = 0x666;
  }
  else if (0xf999 < v_thst_duty) {
    v_thst_duty = 0xf999;
  }
  DAT_00f724 = (undefined2)((uint)DAT_00f722 * (uint)v_thst_duty >> 0x10);
  uVar11 = lib_sub_u8_sat_s8(v_thst_target,v_ect);
  v_thst_err = (char)uVar11;
  return uVar11;
}


/* ---- disassembly ----
0b4126  mov [-r0],r8
0b4128  movb 0xc7db,0xff1e
0b412c  movb 0xc7da,0xff1e
0b4130  mov r12,#0x2e
0b4134  mov 0xd1a6,r12
0b4138  mov 0xd1a8,r12
0b413c  movb RL1,0xc7d8
0b4140  cmpb RL1,#0x1
0b4142  jmpa cc_EQ,0x0b4402
0b4146  cmpb RL1,#0x0
0b4148  jmpa cc_EQ,0x0b4402
0b414c  mov r12,0xd19a
0b4150  mov r13,0xd19c
0b4154  calls 0x0a4e66
0b4158  mov 0xd1a4,r4
0b415c  movb RL1,0xc7d8
0b4160  subb RL1,#0x2
0b4162  cmpb RL1,#0x5
0b4164  jmpr cc_UGT,0x0b41a6
0b4166  movbz r8,RL1
0b4168  shl r8,#0x1
0b416a  add r8,#0x8d26
0b416e  mov r8,[r8]
0b4170  switchD: jmpi cc_UC,[r8]
0b4172  caseD_0: mov r8,0x4f4
0b4176  mov 0xd1a6,r8
0b417a  mov r12,0x4ee
0b417e  mov 0xd1a8,r12
0b4182  jmpr cc_UC,0x0b41a6
0b4184  caseD_1: mov r8,0x4f6
0b4188  mov 0xd1a6,r8
0b418c  mov r12,0x4f0
0b4190  mov 0xd1a8,r12
0b4194  jmpr cc_UC,0x0b41a6
0b4196  caseD_4: mov r8,0x4f8
0b419a  mov 0xd1a6,r8
0b419e  mov r12,0x4f2
0b41a2  mov 0xd1a8,r12
0b41a6  caseD_2: movb RL1,0xc7d8
0b41aa  subb RL1,#0x2
0b41ac  cmpb RL1,#0x5
0b41ae  jmpr cc_UGT,0x0b41f0
0b41b0  movbz r8,RL1
0b41b2  shl r8,#0x1
0b41b4  add r8,#0x8d32
0b41b8  mov r8,[r8]
0b41ba  switchD: jmpi cc_UC,[r8]
0b41bc  caseD_4: mov r12,#0x8cf6
0b41c0  movbz r13,0xc7d9
0b41c4  calls 0x0a349a
0b41c8  movb 0xc7db,RL4
0b41cc  jmpr cc_UC,0x0b41f0
0b41ce  caseD_0: mov r12,#0x8cfe
0b41d2  movbz r13,0xc7d9
0b41d6  calls 0x0a349a
0b41da  movb 0xc7db,RL4
0b41de  jmpr cc_UC,0x0b41f0
0b41e0  caseD_1: mov r12,#0x8d06
0b41e4  movbz r13,0xc7d9
0b41e8  calls 0x0a349a
0b41ec  movb 0xc7db,RL4
0b41f0  caseD_2: movb RL1,0xc7d8
0b41f4  cmpb RL1,#0x5
0b41f6  jmpr cc_EQ,0x0b4202
0b41f8  cmpb RL1,#0x6
0b41fa  jmpr cc_EQ,0x0b4202
0b41fc  cmpb RL1,#0x2
0b41fe  jmpa cc_NE,0x0b42c6
0b4202  LAB_0b4202: movbz r8,0x42d
0b4206  shl r8,#0x7
0b4208  cmp r8,0xd19a
0b420c  jmpr cc_NC,0x0b4266
0b420e  movbz r8,0x42c
0b4212  shl r8,#0x7
0b4214  cmp r8,0xd19a
0b4218  jmpr cc_NC,0x0b4224
0b421a  movb RL1,0xd3
0b421e  movb 0xc7da,RL1
0b4222  jmpr cc_UC,0x0b4266
0b4224  LAB_0b4224: movbz r12,0x42c
0b4228  movbz r13,0x42d
0b422c  calls 0x0a4eb2
0b4230  mov r8,r4
0b4232  movbz r12,0x42c
0b4236  mov r13,0xd19a
0b423a  shr r13,#0x7
0b423c  calls 0x0a4eb2
0b4240  mov r12,r4
0b4242  mov r13,r8
0b4244  calls 0x0a44e6
0b4248  movbz r13,RL4
0b424a  movb RL1,#0xff
0b424e  subb RL1,0xd3
0b4252  movbz r12,RL1
0b4254  calls 0x0a4ad0
0b4258  movbz r13,RL4
0b425a  movbz r12,0xd3
0b425e  calls 0x0a42ce
0b4262  movb 0xc7da,RL4
0b4266  LAB_0b4266: mov r8,0xd190
0b426a  cmp r8,#0x0
0b426c  jmpr cc_SGE,0x0b4276
0b426e  mov r8,0xd190
0b4272  neg r8
0b4274  jmpr cc_UC,0x0b427a
0b4276  LAB_0b4276: mov r8,0xd190
0b427a  LAB_0b427a: cmp r8,0x89a
0b427e  jmpr cc_NC,0x0b42c6
0b4280  movb RL1,0xc7d8
0b4284  cmpb RL1,#0x6
0b4286  jmpr cc_EQ,0x0b42a8
0b4288  mov r12,#0x8cee
0b428c  mov r13,0xd1a4
0b4290  add r13,#0x8000
0b4294  calls 0x0a3524
0b4298  movbz r13,RL4
0b429a  movbz r12,0xc7da
0b429e  calls 0x0a4ad0
0b42a2  movb 0xc7da,RL4
0b42a6  jmpr cc_UC,0x0b42c6
0b42a8  LAB_0b42a8: mov r12,#0x8ce6
0b42ac  mov r13,0xd1a4
0b42b0  add r13,#0x8000
0b42b4  calls 0x0a3524
0b42b8  movbz r13,RL4
0b42ba  movbz r12,0xc7da
0b42be  calls 0x0a4ad0
0b42c2  movb 0xc7da,RL4
0b42c6  LAB_0b42c6: mov r8,0xd19c
0b42ca  cmp r8,0xd19a
0b42ce  jmpr cc_NE,0x0b42da
0b42d0  movb RL1,#0x1
0b42d2  movb 0xc7d8,RL1
0b42d6  jmpa cc_UC,0x0b4406
0b42da  LAB_0b42da: mov r8,0xd19c
0b42de  cmp r8,0xd19a
0b42e2  jmpa cc_ULE,0x0b436e
0b42e6  mov r12,0xd1a6
0b42ea  movb RL1,0xc7db
0b42ee  cmpb RL1,0xc7da
0b42f2  jmpr cc_NC,0x0b42fa
0b42f4  movb RL1,0xc7db
0b42f8  jmpr cc_UC,0x0b42fe
0b42fa  LAB_0b42fa: movb RL1,0xc7da
0b42fe  LAB_0b42fe: movbz r13,RL1
0b4300  calls 0x0a4b1a
0b4304  cmp r4,#0x1
0b4306  jmpr cc_ULE,0x0b4328
0b4308  mov r12,0xd1a6
0b430c  movb RL1,0xc7db
0b4310  cmpb RL1,0xc7da
0b4314  jmpr cc_NC,0x0b431c
0b4316  movb RL1,0xc7db
0b431a  jmpr cc_UC,0x0b4320
0b431c  LAB_0b431c: movb RL1,0xc7da
0b4320  LAB_0b4320: movbz r13,RL1
0b4322  calls 0x0a4b1a
0b4326  jmpr cc_UC,0x0b432a
0b4328  LAB_0b4328: mov r4,#0x1
0b432a  LAB_0b432a: mov 0xd1a0,r4
0b432e  mov r12,0xd19a
0b4332  mov r13,r4
0b4334  calls 0x0a42f4
0b4338  mov 0xd1a2,r4
0b433c  mov r12,0xd1ac
0b4340  mov r13,0x892
0b4344  calls 0x0a42e6
0b4348  mov r8,r4
0b434a  cmp r8,0xd1a2
0b434e  jmpr cc_UGT,0x0b4356
0b4350  mov 0xd19a,r8
0b4354  jmpr cc_UC,0x0b435e
0b4356  LAB_0b4356: mov r8,0xd1a2
0b435a  mov 0xd19a,r8
0b435e  LAB_0b435e: mov r8,0xd19a
0b4362  cmp r8,0xd19c
0b4366  jmpa cc_C,0x0b440a
0b436a  jmpa cc_UC,0x0b43f2
0b436e  LAB_0b436e: mov r12,0xd1a8
0b4372  movb RL1,0xc7db
0b4376  cmpb RL1,0xc7da
0b437a  jmpr cc_NC,0x0b4382
0b437c  movb RL1,0xc7db
0b4380  jmpr cc_UC,0x0b4386
0b4382  LAB_0b4382: movb RL1,0xc7da
0b4386  LAB_0b4386: movbz r13,RL1
0b4388  calls 0x0a4b1a
0b438c  cmp r4,#0x1
0b438e  jmpr cc_ULE,0x0b43b0
0b4390  mov r12,0xd1a8
0b4394  movb RL1,0xc7db
0b4398  cmpb RL1,0xc7da
0b439c  jmpr cc_NC,0x0b43a4
0b439e  movb RL1,0xc7db
0b43a2  jmpr cc_UC,0x0b43a8
0b43a4  LAB_0b43a4: movb RL1,0xc7da
0b43a8  LAB_0b43a8: movbz r13,RL1
0b43aa  calls 0x0a4b1a
0b43ae  jmpr cc_UC,0x0b43b2
0b43b0  LAB_0b43b0: mov r4,#0x1
0b43b2  LAB_0b43b2: neg r4
0b43b4  mov 0xd1a0,r4
0b43b8  mov r12,0xd19a
0b43bc  mov r13,r4
0b43be  calls 0x0a42f4
0b43c2  mov 0xd1a2,r4
0b43c6  mov r12,0xd1ac
0b43ca  mov r13,0x898
0b43ce  calls 0x0a4eb2
0b43d2  mov r8,r4
0b43d4  cmp r8,0xd1a2
0b43d8  jmpr cc_C,0x0b43e0
0b43da  mov 0xd19a,r8
0b43de  jmpr cc_UC,0x0b43e8
0b43e0  LAB_0b43e0: mov r8,0xd1a2
0b43e4  mov 0xd19a,r8
0b43e8  LAB_0b43e8: mov r8,0xd19a
0b43ec  cmp r8,0xd19c
0b43f0  jmpr cc_UGT,0x0b440a
0b43f2  LAB_0b43f2: mov r8,0xd19c
0b43f6  mov 0xd19a,r8
0b43fa  movb RL1,#0x1
0b43fc  movb 0xc7d8,RL1
0b4400  jmpr cc_UC,0x0b440a
0b4402  LAB_0b4402: mov 0xd1a4,0xff1c
0b4406  LAB_0b4406: mov 0xd1a0,0xff1c
0b440a  LAB_0b440a: mov r8,[r0+]
0b440c  rets
0b57a8  caseD_76: mov r12,#0x8dba
0b57ac  movbz r13,0xcada
0b57b0  mov r14,0xcff0
0b57b4  add r14,#0x8000
0b57b8  calls 0x0a37e4
0b57bc  movb 0xc7fd,RL4
0b57c0  jmpr cc_UC,0x0b580e
0b57c2  caseD_77: mov r12,#0x8dc6
0b57c6  movbz r13,0xcada
0b57ca  mov r14,0xcff0
0b57ce  add r14,#0x8000
0b57d2  calls 0x0a37e4
0b57d6  movb 0xc7fd,RL4
0b57da  jmpr cc_UC,0x0b580e
0b57dc  caseD_78: mov r12,#0x8dd2
0b57e0  movbz r13,0xcada
0b57e4  mov r14,0xcff0
0b57e8  add r14,#0x8000
0b57ec  calls 0x0a37e4
0b57f0  movb 0xc7fd,RL4
0b57f4  jmpr cc_UC,0x0b580e
0b57f6  caseD_74: mov r12,#0x8dae
0b57fa  movbz r13,0xcada
0b57fe  mov r14,0xcff0
0b5802  add r14,#0x8000
0b5806  calls 0x0a37e4
0b580a  movb 0xc7fd,RL4
0b79cc  caseD_b0: rets
0bfffe  bset r15.0xf
*/
