// evap_ctrl_ramp @ 0abc5e  (1048 bytes)

/* per-state purge ratio 0xD026 ramps (0x7D234/40/4C/58, 0x7D7D2), trim dev 0xD028, purge jump
   0xD024 (cap 0x70922=5%) */

void evap_ctrl_ramp(void)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  undefined2 uVar4;
  short sVar5;
  undefined2 uVar6;
  
  switch(v_evap_state) {
  case 1:
    if (v_evap_substate != 0) {
      lib_axis_set_a_u16((short)&ax_evap_ctrl_transition_712ba,0x1c,v_air_flow_cyl);
      uVar1 = lib_split1d_u16(0x1234,0x1f);
      if (uVar1 < v_evap_purge_ratio) {
        v_evap_purge_ratio = lib_sub_sat_u16(v_evap_purge_ratio,uVar1);
        if (v_evap_substate != 3) {
          return;
        }
        goto LAB_0abdc4;
      }
      v_evap_substate = 0;
    }
    v_evap_purge_ratio = 0;
    break;
  case 2:
    lib_axis_set_a_u8(0xa0f,0x1c,v_rpm32);
    lib_axis_set_b_u8(0xa18,0x1c,v_air_charge_pred._1_1_);
    uVar1 = lib_split2d_u16(0x1258,0x1f);
    if (uVar1 == v_evap_purge_ratio) {
      v_evap_substate = 0;
      return;
    }
    lib_axis_set_a_u16((short)&ax_evap_ctrl_transition_712ba,0x1c,v_air_flow_cyl);
    if (((v_evap_substate == 1) || (v_evap_substate == 0xc)) || (v_evap_substate == 0)) {
      uVar2 = lib_split1d_u16(0x124c,0x1f);
      uVar3 = lib_sub_sat_u16(uVar1,v_evap_purge_ratio);
      if (uVar3 <= uVar2) {
        v_evap_purge_ratio = uVar1;
        return;
      }
      v_evap_purge_ratio = lib_add_sat_u16(v_evap_purge_ratio,uVar2);
      return;
    }
    uVar2 = lib_split1d_u16(0x1234,0x1f);
    uVar3 = lib_sub_sat_u16(v_evap_purge_ratio,uVar1);
    if (uVar2 < uVar3) {
      uVar1 = lib_sub_sat_u16(v_evap_purge_ratio,uVar2);
    }
    else {
      uVar2 = lib_split1d_u16(0x124c,0x1f);
      uVar3 = lib_sub_sat_u16(uVar1,v_evap_purge_ratio);
      if (uVar2 < uVar3) {
        uVar1 = lib_add_sat_u16(v_evap_purge_ratio,uVar2);
      }
    }
    v_evap_purge_ratio = uVar1;
    if (v_evap_substate != 4) {
      return;
    }
LAB_0abdc4:
    DAT_00d034 = DAT_00d048;
    if (DAT_00d078 <= DAT_00d048) {
      DAT_00d034 = DAT_00d078;
    }
    break;
  case 3:
    if ((((v_evap_flags & 0x40) == 0) && (v_evap_purge_ratio <= v_evap_ratio_lim)) &&
       (DAT_00d056 <= v_evap_flow_lim)) {
      if ((v_cam_flags & 0x4000) == 0) {
        lib_axis_set_a_u16((short)&ax_evap_ctrl_ramp_712d6,0x1c,v_evap_can_load);
        uVar6 = lib_split1d_u16(0x1240,0x1f);
        lib_axis_set_a_u16((short)&ax_evap_ctrl_transition_712ba,0x1c,v_air_flow_cyl);
        uVar4 = lib_split1d_u16(0x124c,0x1f);
        uVar6 = lib_mul_u16_shr15_sat(uVar4,uVar6);
        v_evap_purge_ratio = lib_add_sat_u16(v_evap_purge_ratio,uVar6);
      }
    }
    else {
      v_evap_flags = v_evap_flags | 0x40;
      if (DAT_00c1e4 == '\0') {
        DAT_00c1e4 = v_lam_switch_cnt;
      }
      DAT_00d034 = DAT_00d048;
      if (DAT_00d078 <= DAT_00d048) {
        DAT_00d034 = DAT_00d078;
      }
    }
    sVar5 = lib_sub_sat_s16(DAT_00d062,v_lam_stft);
    if (c_evap_dev_lo_dead < sVar5) {
      if (c_evap_dev_hi_dead < sVar5) {
        v_evap_trim_dev = lib_sub_sat_s16(sVar5,c_evap_dev_hi_dead);
      }
      else {
        v_evap_trim_dev = 0;
      }
    }
    else {
      v_evap_trim_dev = lib_sub_sat_s16(sVar5,c_evap_dev_lo_dead);
    }
    if (((v_evap_flags & 0x40) != 0) && (c_evap_s3_end_dly <= (byte)(v_lam_switch_cnt - DAT_00c1e4))
       ) {
      if (0 < v_evap_trim_dev) {
        v_evap_flags = v_evap_flags | 1;
        v_evap_purge_jump = v_evap_trim_dev;
      }
      DAT_00c1e4 = 0;
      v_evap_trim_dev = 0;
      v_evap_flags = v_evap_flags & 0xffbf | 2;
      return;
    }
    if (c_evap_purge_jump_cap < v_evap_trim_dev) {
      DAT_00d030 = v_evap_can_load;
      DAT_00d048 = DAT_00d078;
      DAT_00d034 = DAT_00d078;
      v_evap_flags = v_evap_flags | 1;
      v_evap_purge_jump = c_evap_purge_jump_cap;
    }
    else if (((v_purge_flow == 0) ||
             (-v_evap_trim_dev == c_evap_purge_jump_cap || -c_evap_purge_jump_cap < v_evap_trim_dev)
             ) || (DAT_00d030 <= v_evap_can_load)) {
      v_evap_purge_jump = 0;
      v_evap_flags = v_evap_flags & 0xfffe;
    }
    else {
      DAT_00d030 = v_evap_can_load;
    }
    evap_flow_filter();
    goto LAB_0ac014;
  case 4:
    if (v_evap_flow_lim < 1) {
      v_evap_purge_ratio = 0;
    }
    else {
      uVar6 = lib_mul_u16_shr16(v_air_flow_cyl,v_evap_can_load);
      v_evap_purge_ratio = lib_muldiv_u16_rnd_sat(v_evap_flow_lim,0x40,uVar6);
    }
    goto LAB_0abfa4;
  case 5:
    if (v_evap_purge_ratio == 0) {
      v_evap_flags = v_evap_flags | 4;
      return;
    }
    lib_axis_set_a_u16((short)&ax_evap_ctrl_transition_712ba,0x1c,v_air_flow_cyl);
    uVar6 = lib_split1d_u16(0x1234,0x1f);
    v_evap_purge_ratio = lib_sub_sat_u16(v_evap_purge_ratio,uVar6);
LAB_0abfa4:
    evap_flow_filter();
    lib_axis_set_a_u16((short)&ax_evap_ctrl_ramp_712c8,0x1c,v_evap_air_flow_dly);
    uVar6 = lib_split1d_u16(0x17d2,0x1f);
    DAT_00d04a = lib_lerp_s16(DAT_00d04a,v_lam_stft,uVar6);
    sVar5 = lib_sub_sat_s16(DAT_00d062,DAT_00d04a);
    if (c_evap_dev_lo_dead < sVar5) {
      if (c_evap_dev_hi_dead < sVar5) {
        v_evap_trim_dev = lib_sub_sat_s16(sVar5,c_evap_dev_hi_dead);
      }
      else {
        v_evap_trim_dev = 0;
      }
    }
    else {
      v_evap_trim_dev = lib_sub_sat_s16(sVar5,c_evap_dev_lo_dead);
    }
LAB_0ac014:
    evap_canister_load_est();
    break;
  case 6:
    DAT_00d03c = DAT_00d03c + 1;
    if (DAT_00d03c < c_evap_s6_abort_cnt) {
      v_evap_flags = v_evap_flags | 0x20;
      if (v_evap_purge_ratio != 0) {
        lib_axis_set_a_u16((short)&ax_evap_ctrl_transition_712ba,0x1c,v_air_flow_cyl);
        uVar6 = lib_split1d_u16(0x1234,0x1f);
        v_evap_purge_ratio = lib_sub_sat_u16(v_evap_purge_ratio,uVar6);
      }
    }
    else {
      v_evap_flags = v_evap_flags & 0xffdf;
      DAT_00d03c = 0;
    }
    break;
  default:
    v_evap_state = 1;
  }
  return;
}


/* ---- disassembly ----
0abc5e  mov [-r0],r9
0abc60  mov [-r0],r8
0abc62  mov r12,0xd01e
0abc66  sub r12,#0x1
0abc68  cmp r12,#0x5
0abc6a  default: jmpa cc_UGT,0x0ac06a
0abc6e  shl r12,#0x1
0abc70  add r12,#0x8b06
0abc74  mov r12,[r12]
0abc76  switchD: jmpi cc_UC,[r12]
0abc78  caseD_1: mov r8,0xd020
0abc7c  jmpr cc_EQ,0x0abcc2
0abc7e  mov r12,#0x12ba
0abc82  mov r13,#0x1c
0abc86  mov r14,0xd6e8
0abc8a  calls 0x0a30b6
0abc8e  mov r12,#0x1234
0abc92  mov r13,#0x1f
0abc96  calls 0x0a31a0
0abc9a  mov r9,r4
0abc9c  cmp r9,0xd026
0abca0  jmpr cc_NC,0x0abcbe
0abca2  mov r12,0xd026
0abca6  mov r13,r9
0abca8  calls 0x0a4eb2
0abcac  mov 0xd026,r4
0abcb0  mov r8,0xd020
0abcb4  cmp r8,#0x3
0abcb6  jmpa cc_NE,0x0ac070
0abcba  jmpa cc_UC,0x0abdc4
0abcbe  LAB_0abcbe: mov 0xd020,0xff1c
0abcc2  LAB_0abcc2: mov 0xd026,0xff1c
0abcc6  jmpa cc_UC,0x0ac070
0abcca  caseD_2: mov r12,#0xa0f
0abcce  mov r13,#0x1c
0abcd2  movbz r14,0xcada
0abcd6  calls 0x0a3002
0abcda  mov r12,#0xa18
0abcde  mov r13,#0x1c
0abce2  movbz r14,0xd6df
0abce6  calls 0x0a3058
0abcea  mov r12,#0x1258
0abcee  mov r13,#0x1f
0abcf2  calls 0x0a3296
0abcf6  mov r9,r4
0abcf8  cmp r9,0xd026
0abcfc  jmpr cc_NE,0x0abd06
0abcfe  mov 0xd020,0xff1c
0abd02  jmpa cc_UC,0x0ac070
0abd06  LAB_0abd06: mov r12,#0x12ba
0abd0a  mov r13,#0x1c
0abd0e  mov r14,0xd6e8
0abd12  calls 0x0a30b6
0abd16  mov r8,0xd020
0abd1a  cmp r8,#0x1
0abd1c  jmpr cc_EQ,0x0abd28
0abd1e  cmp r8,#0xc
0abd22  jmpr cc_EQ,0x0abd28
0abd24  cmp r8,#0x0
0abd26  jmpr cc_NE,0x0abd5e
0abd28  LAB_0abd28: mov r12,#0x124c
0abd2c  mov r13,#0x1f
0abd30  calls 0x0a31a0
0abd34  mov r8,r4
0abd36  mov r12,r9
0abd38  mov r13,0xd026
0abd3c  calls 0x0a4eb2
0abd40  cmp r4,r8
0abd42  jmpr cc_ULE,0x0abd56
0abd44  mov r12,0xd026
0abd48  mov r13,r8
0abd4a  calls 0x0a42e6
0abd4e  mov 0xd026,r4
0abd52  jmpa cc_UC,0x0ac070
0abd56  LAB_0abd56: mov 0xd026,r9
0abd5a  jmpa cc_UC,0x0ac070
0abd5e  LAB_0abd5e: mov r12,#0x1234
0abd62  mov r13,#0x1f
0abd66  calls 0x0a31a0
0abd6a  mov r8,r4
0abd6c  mov r12,0xd026
0abd70  mov r13,r9
0abd72  calls 0x0a4eb2
0abd76  cmp r4,r8
0abd78  jmpr cc_ULE,0x0abd8a
0abd7a  mov r12,0xd026
0abd7e  mov r13,r8
0abd80  calls 0x0a4eb2
0abd84  mov 0xd026,r4
0abd88  jmpr cc_UC,0x0abdba
0abd8a  LAB_0abd8a: mov r12,#0x124c
0abd8e  mov r13,#0x1f
0abd92  calls 0x0a31a0
0abd96  mov r8,r4
0abd98  mov r12,r9
0abd9a  mov r13,0xd026
0abd9e  calls 0x0a4eb2
0abda2  cmp r4,r8
0abda4  jmpr cc_ULE,0x0abdb6
0abda6  mov r12,0xd026
0abdaa  mov r13,r8
0abdac  calls 0x0a42e6
0abdb0  mov 0xd026,r4
0abdb4  jmpr cc_UC,0x0abdba
0abdb6  LAB_0abdb6: mov 0xd026,r9
0abdba  LAB_0abdba: mov r8,0xd020
0abdbe  cmp r8,#0x4
0abdc0  jmpa cc_NE,0x0ac070
0abdc4  LAB_0abdc4: mov r8,0xd048
0abdc8  cmp r8,0xd078
0abdcc  jmpr cc_NC,0x0abdd4
0abdce  mov r8,0xd048
0abdd2  jmpr cc_UC,0x0abdd8
0abdd4  LAB_0abdd4: mov r8,0xd078
0abdd8  LAB_0abdd8: mov 0xd034,r8
0abddc  jmpa cc_UC,0x0ac070
0abde0  caseD_3: jb 0xfd26.0x6,0x0abe4e
0abde4  mov r8,0xd026
0abde8  cmp r8,0xd066
0abdec  jmpr cc_UGT,0x0abe4e
0abdee  mov r9,0xd056
0abdf2  cmp r9,0xd064
0abdf6  jmpr cc_SGT,0x0abe4e
0abdf8  jb 0xfd50.0xe,0x0abe76
0abdfc  mov r12,#0x12d6
0abe00  mov r13,#0x1c
0abe04  mov r14,0xd02a
0abe08  calls 0x0a30b6
0abe0c  mov r12,#0x1240
0abe10  mov r13,#0x1f
0abe14  calls 0x0a31a0
0abe18  mov r9,r4
0abe1a  mov r12,#0x12ba
0abe1e  mov r13,#0x1c
0abe22  mov r14,0xd6e8
0abe26  calls 0x0a30b6
0abe2a  mov r12,#0x124c
0abe2e  mov r13,#0x1f
0abe32  calls 0x0a31a0
0abe36  mov r12,r4
0abe38  mov r13,r9
0abe3a  calls 0x0a4b7c
0abe3e  mov r13,r4
0abe40  mov r12,0xd026
0abe44  calls 0x0a42e6
0abe48  mov 0xd026,r4
0abe4c  jmpr cc_UC,0x0abe76
0abe4e  LAB_0abe4e: bset 0xfd26.0x6
0abe50  movb RL1,0xc1e4
0abe54  jmpr cc_NE,0x0abe5e
0abe56  movb RL2,0xf484
0abe5a  movb 0xc1e4,RL2
0abe5e  LAB_0abe5e: mov r8,0xd048
0abe62  cmp r8,0xd078
0abe66  jmpr cc_NC,0x0abe6e
0abe68  mov r8,0xd048
0abe6c  jmpr cc_UC,0x0abe72
0abe6e  LAB_0abe6e: mov r8,0xd078
0abe72  LAB_0abe72: mov 0xd034,r8
0abe76  LAB_0abe76: mov r12,0xd062
0abe7a  mov r13,0xf464
0abe7e  calls 0x0a4e2a
0abe82  mov r9,r4
0abe84  mov r12,r9
0abe86  cmp r12,0x920
0abe8a  jmpr cc_SGT,0x0abe9c
0abe8c  mov r12,r9
0abe8e  mov r13,0x920
0abe92  calls 0x0a4e2a
0abe96  mov 0xd028,r4
0abe9a  jmpr cc_UC,0x0abeb6
0abe9c  LAB_0abe9c: cmp r12,0x91e
0abea0  jmpr cc_SLE,0x0abeb2
0abea2  mov r12,r9
0abea4  mov r13,0x91e
0abea8  calls 0x0a4e2a
0abeac  mov 0xd028,r4
0abeb0  jmpr cc_UC,0x0abeb6
0abeb2  LAB_0abeb2: mov 0xd028,0xff1c
0abeb6  LAB_0abeb6: jnb 0xfd26.0x6,0x0abee6
0abeba  movb RL1,0xf484
0abebe  subb RL1,0xc1e4
0abec2  cmpb RL1,0x1ed
0abec6  jmpr cc_C,0x0abee6
0abec8  mov r8,0xd028
0abecc  cmp r8,#0x0
0abece  jmpr cc_SLE,0x0abed6
0abed0  bset 0xfd26.0x0
0abed2  mov 0xd024,r8
0abed6  LAB_0abed6: mov 0xd028,0xff1c
0abeda  movb 0xc1e4,0xff1c
0abede  bclr 0xfd26.0x6
0abee0  bset 0xfd26.0x1
0abee2  jmpa cc_UC,0x0ac070
0abee6  LAB_0abee6: mov r8,0xd028
0abeea  cmp r8,0x922
0abeee  jmpr cc_SLE,0x0abf10
0abef0  mov r9,0xd02a
0abef4  mov 0xd030,r9
0abef8  mov r12,0xd078
0abefc  mov 0xd048,r12
0abf00  mov 0xd034,r12
0abf04  bset 0xfd26.0x0
0abf06  mov r13,0x922
0abf0a  mov 0xd024,r13
0abf0e  jmpr cc_UC,0x0abf3a
0abf10  LAB_0abf10: mov r8,0xd178
0abf14  cmp r8,#0x0
0abf16  jmpr cc_ULE,0x0abf34
0abf18  mov r9,0x922
0abf1c  neg r9
0abf1e  cmp r9,0xd028
0abf22  jmpr cc_SLE,0x0abf34
0abf24  mov r9,0xd02a
0abf28  cmp r9,0xd030
0abf2c  jmpr cc_NC,0x0abf34
0abf2e  mov 0xd030,r9
0abf32  jmpr cc_UC,0x0abf3a
0abf34  LAB_0abf34: mov 0xd024,0xff1c
0abf38  bclr 0xfd26.0x0
0abf3a  LAB_0abf3a: calls 0x0ac076
0abf3e  jmpa cc_UC,0x0ac014
0abf42  caseD_4: mov r8,0xd064
0abf46  cmp r8,#0x0
0abf48  jmpr cc_SLE,0x0abf6a
0abf4a  mov r12,0xd6e8
0abf4e  mov r13,0xd02a
0abf52  calls 0x0a4b74
0abf56  mov r14,r4
0abf58  mov r12,0xd064
0abf5c  mov r13,#0x40
0abf60  calls 0x0a461a
0abf64  mov 0xd026,r4
0abf68  jmpr cc_UC,0x0abfa4
0abf6a  LAB_0abf6a: mov 0xd026,0xff1c
0abf6e  jmpr cc_UC,0x0abfa4
0abf70  caseD_5: mov r8,0xd026
0abf74  cmp r8,#0x0
0abf76  jmpa cc_ULE,0x0ac01a
0abf7a  mov r12,#0x12ba
0abf7e  mov r13,#0x1c
0abf82  mov r14,0xd6e8
0abf86  calls 0x0a30b6
0abf8a  mov r12,#0x1234
0abf8e  mov r13,#0x1f
0abf92  calls 0x0a31a0
0abf96  mov r13,r4
0abf98  mov r12,0xd026
0abf9c  calls 0x0a4eb2
0abfa0  mov 0xd026,r4
0abfa4  LAB_0abfa4: calls 0x0ac076
0abfa8  mov r12,#0x12c8
0abfac  mov r13,#0x1c
0abfb0  mov r14,0xd032
0abfb4  calls 0x0a30b6
0abfb8  mov r12,#0x17d2
0abfbc  mov r13,#0x1f
0abfc0  calls 0x0a31a0
0abfc4  mov r14,r4
0abfc6  mov r12,0xd04a
0abfca  mov r13,0xf464
0abfce  calls 0x0a4352
0abfd2  mov 0xd04a,r4
0abfd6  mov r12,0xd062
0abfda  mov r13,r4
0abfdc  calls 0x0a4e2a
0abfe0  mov r9,r4
0abfe2  mov r12,r9
0abfe4  cmp r12,0x920
0abfe8  jmpr cc_SGT,0x0abffa
0abfea  mov r12,r9
0abfec  mov r13,0x920
0abff0  calls 0x0a4e2a
0abff4  mov 0xd028,r4
0abff8  jmpr cc_UC,0x0ac014
0abffa  LAB_0abffa: cmp r12,0x91e
0abffe  jmpr cc_SLE,0x0ac010
0ac000  mov r12,r9
0ac002  mov r13,0x91e
0ac006  calls 0x0a4e2a
0ac00a  mov 0xd028,r4
0ac00e  jmpr cc_UC,0x0ac014
0ac010  LAB_0ac010: mov 0xd028,0xff1c
0ac014  LAB_0ac014: calls 0x0ac172
0ac018  jmpr cc_UC,0x0ac070
0ac01a  LAB_0ac01a: bset 0xfd26.0x2
0ac01c  jmpr cc_UC,0x0ac070
0ac01e  caseD_6: sub 0xd03c,0xff1e
0ac022  mov r8,0xd03c
0ac026  cmp r8,0x77e
0ac02a  jmpr cc_NC,0x0ac062
0ac02c  bset 0xfd26.0x5
0ac02e  mov r9,0xd026
0ac032  cmp r9,#0x0
0ac034  jmpr cc_ULE,0x0ac070
0ac036  mov r12,#0x12ba
0ac03a  mov r13,#0x1c
0ac03e  mov r14,0xd6e8
0ac042  calls 0x0a30b6
0ac046  mov r12,#0x1234
0ac04a  mov r13,#0x1f
0ac04e  calls 0x0a31a0
0ac052  mov r13,r4
0ac054  mov r12,0xd026
0ac058  calls 0x0a4eb2
0ac05c  mov 0xd026,r4
0ac060  jmpr cc_UC,0x0ac070
0ac062  LAB_0ac062: bclr 0xfd26.0x5
0ac064  mov 0xd03c,0xff1c
0ac068  jmpr cc_UC,0x0ac070
0ac06a  LAB_0ac06a: mov r8,#0x1
0ac06c  mov 0xd01e,r8
0ac070  LAB_0ac070: mov r8,[r0+]
0ac072  mov r9,[r0+]
0ac074  rets
*/
