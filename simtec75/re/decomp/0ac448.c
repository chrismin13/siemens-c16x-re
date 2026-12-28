// evap_ctrl_conditions @ 0ac448  (510 bytes)

/* purge release conditions (NOT blocked at idle; 0xFD4C.1 is cyl/inj cut 0xCD26|0xC92F!), maps
   0x71AAC/0x71CBC, dp=p_amb-p_man>=3 kPa (0x70948=362) */

void evap_ctrl_conditions(void)

{
  ushort uVar1;
  byte bVar2;
  short sVar3;
  
  v_mon_faults_c = v_mon_faults_c & 0xfffb;
  lib_axis_set_a_u8(0xa0f,0x1c,v_rpm32);
  lib_axis_set_b_u8(0xa18,0x1c,v_air_charge_pred._1_1_);
  sVar3 = lib_split2d_u16((short)&m_evap_flow_lim,0x1c);
  v_evap_flow_lim = sVar3 + -0x8000;
  v_evap_ratio_lim = lib_split2d_u16((short)&m_evap_ratio_lim,0x1c);
  v_evap_dp_man = lib_sub_u16_sat_s16(v_air_p_amb,v_air_p_man);
  lib_axis_set_a_u8(0xa08,0x1c,v_iat);
  sVar3 = lib_split1d_u16((short)&m_evap_stft_max_iat,0x1c);
  if ((sVar3 + -0x8000 < v_lam_stft) || (v_lam_stft < c_evap_stft_min)) {
    v_evap_flags = v_evap_flags & 0xfbff | 0x200;
  }
  else {
    uVar1 = v_evap_flags & 0xfdff;
    if ((((!(bool)((byte)((v_cyl_cut_flags & 2) >> 1) | (byte)((v_lam_oil_flags & 8) >> 3))) &&
         ((((v_obd_dc_flags & 0x1000) == 0 && ((v_evap_flags & 4) == 0)) &&
          (c_evap_dp_min <= v_evap_dp_man)))) &&
        (((v_evap_state != 1 || (c_evap_dp_min_s1 <= v_evap_dp_man)) && (v_evap_flow_lim != 0)))) &&
       (v_evap_ratio_lim != 0)) {
      if (((v_evap_phase != 3) || ((v_evap_state != 1 && (v_evap_state != 2)))) &&
         (((v_obd_mon_inhibit & 0x20) == 0 &&
          (((v_lam_obj & 0x10) == 0 && (((v_eng_flags & 4) == 0 || (c_evap_iat_min_b2 <= v_iat))))))
         )) {
        if (((v_obd_mon_inhibit & 0x40) != 0) ||
           ((((v_lam_obj & 1) == 0 || ((v_lam_obj & 8) != 0)) || ((v_lam_obj & 4) != 0)))) {
          v_evap_flags = v_evap_flags & 0x11ff | 0x1100;
          return;
        }
        if ((v_evap_flags & 2) != 0) {
          if ((v_evap_flags & 8) == 0) {
            v_evap_flags = v_evap_flags & 0xc1ff | 0x4100;
            return;
          }
          v_evap_flags = v_evap_flags & 0x81ff | 0x8100;
          return;
        }
        v_evap_flags = v_evap_flags & 0xe1ff | 0x100;
        lib_axis_set_a_u8(0xa21,0x1c,v_rpm32);
        if ((((v_mon_faults_c & 0x20) != 0) && (v_rpm32 < c_evap_probe_rpm32_max)) &&
           (((c_evap_probe_rpm32_min < v_rpm32 &&
             ((c_evap_dp_min_probe < v_evap_dp_man &&
              (bVar2 = lib_split1d_u8((short)&m_evap_probe_load_max,0x1c),
              v_air_charge_pred._1_1_ < bVar2)))) &&
            (bVar2 = lib_split1d_u8((short)&m_evap_probe_load_min,0x1c),
            bVar2 < v_air_charge_pred._1_1_)))) {
          if (((v_evap_flags & 0x2000) == 0) && (DAT_00d022 != 1)) {
            DAT_00d062 = v_lam_stft_avg;
            lib_axis_set_a_u8(0xa08,0x1c,v_iat);
            sVar3 = lib_split1d_u16((short)&m_evap_start_trim_max,0x1c);
            if ((sVar3 + -0x8000 <= DAT_00d062) || (DAT_00d062 <= c_evap_start_trim_min))
            goto LAB_0ac642;
          }
          v_evap_flags = v_evap_flags | 0x2000;
          return;
        }
        v_evap_flags = v_evap_flags & 0xdfff;
LAB_0ac642:
        v_evap_flags = v_evap_flags | 0x1000;
        return;
      }
      v_evap_flags = v_evap_flags & 63999 | 0x800;
      goto LAB_0ac55e;
    }
    v_evap_flags = uVar1;
    if ((((v_cyl_cut_flags & 2) != 0) && (DAT_00d022 == 2)) && (v_evap_phase == 3)) {
      DAT_00d02c = v_evap_can_load;
      v_evap_flags = uVar1 | 0x10;
    }
    v_evap_flags = v_evap_flags | 0x400;
  }
  v_evap_flags = v_evap_flags & 0xf7ff;
LAB_0ac55e:
  v_evap_flags = v_evap_flags & 0xeff;
  return;
}


/* ---- disassembly ----
0ac448  bclr 0xfd28.0x2
0ac44a  mov r12,#0xa0f
0ac44e  mov r13,#0x1c
0ac452  movbz r14,0xcada
0ac456  calls 0x0a3002
0ac45a  mov r12,#0xa18
0ac45e  mov r13,#0x1c
0ac462  movbz r14,0xd6df
0ac466  calls 0x0a3058
0ac46a  mov r12,#0x1aac
0ac46e  mov r13,#0x1c
0ac472  calls 0x0a3296
0ac476  add r4,#0x8000
0ac47a  mov 0xd064,r4
0ac47e  mov r12,#0x1cbc
0ac482  mov r13,#0x1c
0ac486  calls 0x0a3296
0ac48a  mov 0xd066,r4
0ac48e  mov r12,0xd706
0ac492  mov r13,0xd702
0ac496  calls 0x0a4e66
0ac49a  mov 0xd060,r4
0ac49e  mov r12,#0xa08
0ac4a2  mov r13,#0x1c
0ac4a6  movbz r14,0xcb4f
0ac4aa  calls 0x0a3002
0ac4ae  mov r12,#0x1ed2
0ac4b2  mov r13,#0x1c
0ac4b6  calls 0x0a31a0
0ac4ba  add r4,#0x8000
0ac4be  cmp r4,0xf464
0ac4c2  jmpr cc_SLT,0x0ac4ce
0ac4c4  mov r12,0xf464
0ac4c8  cmp r12,0x966
0ac4cc  jmpr cc_SGE,0x0ac4d4
0ac4ce  LAB_0ac4ce: bset 0xfd26.0x9
0ac4d0  bclr 0xfd26.0xa
0ac4d2  jmpr cc_UC,0x0ac528
0ac4d4  LAB_0ac4d4: bclr 0xfd26.0x9
0ac4d6  bcmp 0xfd4c.0x1,0xfd52.0x3
0ac4da  jmpr cc_V,0x0ac508
0ac4dc  jb 0xfd60.0xc,0x0ac508
0ac4e0  jb 0xfd26.0x2,0x0ac508
0ac4e4  mov r12,0xd060
0ac4e8  cmp r12,0x948
0ac4ec  jmpr cc_SLT,0x0ac508
0ac4ee  mov r13,0xd01e
0ac4f2  cmp r13,#0x1
0ac4f4  jmpr cc_NE,0x0ac4fc
0ac4f6  cmp r12,0x94a
0ac4fa  jmpr cc_SLT,0x0ac508
0ac4fc  LAB_0ac4fc: mov r12,0xd064
0ac500  jmpr cc_EQ,0x0ac508
0ac502  mov r13,0xd066
0ac506  jmpr cc_NE,0x0ac52c
0ac508  LAB_0ac508: jnb 0xfd4c.0x1,0x0ac526
0ac50c  mov r12,0xd022
0ac510  cmp r12,#0x2
0ac512  jmpr cc_NE,0x0ac526
0ac514  mov r13,0xd05e
0ac518  cmp r13,#0x3
0ac51a  jmpr cc_NE,0x0ac526
0ac51c  bset 0xfd26.0x4
0ac51e  mov r14,0xd02a
0ac522  mov 0xd02c,r14
0ac526  LAB_0ac526: bset 0xfd26.0xa
0ac528  LAB_0ac528: bclr 0xfd26.0xb
0ac52a  jmpr cc_UC,0x0ac55e
0ac52c  LAB_0ac52c: bclr 0xfd26.0xa
0ac52e  mov r12,0xd05e
0ac532  cmp r12,#0x3
0ac534  jmpr cc_NE,0x0ac542
0ac536  mov r13,0xd01e
0ac53a  cmp r13,#0x1
0ac53c  jmpr cc_EQ,0x0ac55c
0ac53e  cmp r13,#0x2
0ac540  jmpr cc_EQ,0x0ac55c
0ac542  LAB_0ac542: jb 0xfd44.0x5,0x0ac55c
0ac546  mov r12,0xf460
0ac54a  jb r12.0x4,0x0ac55c
0ac54e  jnb 0xfdbe.0x2,0x0ac56a
0ac552  movb RL1,0xcb4f
0ac556  cmpb RL1,0x3b3
0ac55a  jmpr cc_NC,0x0ac56a
0ac55c  LAB_0ac55c: bset 0xfd26.0xb
0ac55e  LAB_0ac55e: bclr 0xfd26.0xc
0ac560  bclr 0xfd26.0xd
0ac562  bclr 0xfd26.0xe
0ac564  bclr 0xfd26.0xf
0ac566  bclr 0xfd26.0x8
0ac568  rets
0ac56a  LAB_0ac56a: bclr 0xfd26.0xb
0ac56c  bset 0xfd26.0x8
0ac56e  jb 0xfd44.0x6,0x0ac582
0ac572  mov r12,0xf460
0ac576  jnb r12.0x0,0x0ac582
0ac57a  jb r12.0x3,0x0ac582
0ac57e  jnb r12.0x2,0x0ac58c
0ac582  LAB_0ac582: bset 0xfd26.0xc
0ac584  bclr 0xfd26.0xd
0ac586  bclr 0xfd26.0xe
0ac588  bclr 0xfd26.0xf
0ac58a  rets
0ac58c  LAB_0ac58c: bclr 0xfd26.0xc
0ac58e  jnb 0xfd26.0x1,0x0ac5a2
0ac592  bclr 0xfd26.0xd
0ac594  jb 0xfd26.0x3,0x0ac59c
0ac598  bset 0xfd26.0xe
0ac59a  rets
0ac59c  LAB_0ac59c: bclr 0xfd26.0xe
0ac59e  bset 0xfd26.0xf
0ac5a0  rets
0ac5a2  LAB_0ac5a2: mov r12,#0xa21
0ac5a6  mov r13,#0x1c
0ac5aa  movbz r14,0xcada
0ac5ae  calls 0x0a3002
0ac5b2  jnb 0xfd28.0x5,0x0ac640
0ac5b6  movb RL1,0xcada
0ac5ba  cmpb RL1,0x257
0ac5be  jmpa cc_NC,0x0ac640
0ac5c2  cmpb RL1,0x256
0ac5c6  jmpa cc_ULE,0x0ac640
0ac5ca  mov r12,0xd060
0ac5ce  cmp r12,0x94c
0ac5d2  jmpr cc_SLE,0x0ac640
0ac5d4  mov r12,#0x3291
0ac5d8  mov r13,#0x1c
0ac5dc  calls 0x0a3168
0ac5e0  cmpb RL4,0xd6df
0ac5e4  jmpr cc_ULE,0x0ac640
0ac5e6  mov r12,#0x328b
0ac5ea  mov r13,#0x1c
0ac5ee  calls 0x0a3168
0ac5f2  cmpb RL4,0xd6df
0ac5f6  jmpr cc_NC,0x0ac640
0ac5f8  jb 0xfd26.0xd,0x0ac63c
0ac5fc  mov r12,0xd022
0ac600  cmp r12,#0x1
0ac602  jmpr cc_EQ,0x0ac63c
0ac604  mov r13,0xf468
0ac608  mov 0xd062,r13
0ac60c  mov r12,#0xa08
0ac610  mov r13,#0x1c
0ac614  movbz r14,0xcb4f
0ac618  calls 0x0a3002
0ac61c  mov r12,#0x1b2c
0ac620  mov r13,#0x1c
0ac624  calls 0x0a31a0
0ac628  add r4,#0x8000
0ac62c  cmp r4,0xd062
0ac630  jmpr cc_SLE,0x0ac642
0ac632  mov r12,0xd062
0ac636  cmp r12,0x91c
0ac63a  jmpr cc_SLE,0x0ac642
0ac63c  LAB_0ac63c: bset 0xfd26.0xd
0ac63e  rets
0ac640  LAB_0ac640: bclr 0xfd26.0xd
0ac642  LAB_0ac642: bset 0xfd26.0xc
0ac644  rets
*/
