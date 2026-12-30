// cru_pi_ctrl_100ms @ 0d1e7e  (674 bytes)

/* 100 ms (task 0x27 0d29d4) cruise PI torque/demand controller: speed error 0xE492-0xE4A2
   deadband/gain -> 0xE4AA, integral time maps 93732/9373a, upper clamp from gear x vss map 93742 &
   0xD24E -> output 0xE4A8 */

void cru_pi_ctrl_100ms(void)

{
  ushort uVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  undefined2 uVar4;
  short sVar5;
  undefined2 uVar6;
  ushort uVar7;
  
  uVar7 = DAT_00fd6e;
  if (((((uVar7 & 0x100) == 0) || (uVar7 = v_eng_state_flags, (uVar7 & 0x100) != 0)) ||
      (uVar7 = v_eng_state_flags, (uVar7 & 0x200) != 0)) &&
     ((uVar7 = DAT_00fd6e, (uVar7 & 0x100) != 0 ||
      ((uVar7 = v_eng_state_flags, (uVar7 & 0x400) == 0 &&
       (uVar7 = v_eng_state_flags, (uVar7 & 0x800) == 0)))))) {
    uVar7 = PSW;
    PSW = uVar7 & 0xffbf;
  }
  else {
    uVar7 = PSW;
    PSW = uVar7 | 0x40;
  }
  uVar1 = PSW;
  uVar7 = DAT_00fd6e;
  DAT_00fd6e = uVar7 & 0xfeff | ((uVar1 & 0x40) >> 6) << 8;
  uVar7 = DAT_00fd6e;
  if ((uVar7 & 0x100) == 0) {
    DAT_00e4ae = 0;
    DAT_00e4ac = 0;
    v_cru_tq_out = 0;
    DAT_00e4b0 = 0;
    DAT_00e4b2 = 0;
    DAT_00e4aa = 0;
  }
  else {
    if (v_brk_diag_decel < 0xb0) {
      uVar4 = v_tq_ped_demand;
      DAT_00e4ae = uVar4;
    }
    else if (v_brk_diag_decel < DAT_0f17b2) {
      uVar2 = lib_sub_sat_u8(DAT_0f17b2,0xaf);
      uVar3 = lib_sub_sat_u8(DAT_0f17b2,v_brk_diag_decel);
      uVar4 = v_tq_ped_demand;
      uVar4 = lib_muldiv_u16_rnd_sat(uVar4,uVar3,uVar2);
      DAT_00e4ae = uVar4;
    }
    else {
      DAT_00e4ae = 0;
    }
    uVar4 = DAT_00e4aa;
    DAT_00e4b6 = uVar4;
    uVar4 = v_cru_vss_target;
    uVar6 = v_cru_vss_filt;
    uVar4 = lib_sub_u16_sat_s16(uVar4,uVar6);
    sVar5 = lib_clamp_s16(uVar4,DAT_0f220a,DAT_0f2208);
    if (DAT_0f21d4 < sVar5) {
      uVar2 = lib_sub_sat_u8(0xff,DAT_0f21d6);
      uVar4 = lib_mul_s16_u8_shr8(DAT_0f21d4,uVar2);
      uVar4 = lib_sub_sat_s16(sVar5,uVar4);
      DAT_00e4aa = uVar4;
    }
    else if (sVar5 < -DAT_0f21d4) {
      uVar2 = lib_sub_sat_u8(0xff,DAT_0f21d6);
      uVar4 = lib_mul_s16_u8_shr8(DAT_0f21d4,uVar2);
      uVar4 = lib_add_sat_s16(sVar5,uVar4);
      DAT_00e4aa = uVar4;
    }
    else {
      uVar4 = lib_mul_s16_u8_shr8(sVar5,DAT_0f21d6);
      DAT_00e4aa = uVar4;
    }
    uVar7 = DAT_00fd6e;
    if (((uVar7 & 8) == 0) && (uVar7 = DAT_00fd6e, (uVar7 & 0x10) == 0)) {
      DAT_00e4b4 = 0;
      DAT_00e4ac = 0;
      DAT_00e4b0 = 0;
      DAT_00e4b2 = 0;
      uVar7 = DAT_00fd6e;
      DAT_00fd6e = uVar7 | 0x80;
    }
    else {
      uVar2 = v_tq_gear_act;
      uVar3 = v_vss_kmh;
      uVar6 = lib_map2d_u16_x8y8(0x7742,uVar2,uVar3);
      uVar4 = v_cru_tq_ceiling;
      uVar4 = lib_min_u16(uVar4,uVar6);
      DAT_00e4b8 = uVar4;
      uVar7 = DAT_00fd6e;
      if ((uVar7 & 0x80) == 0) {
        sVar5 = DAT_00e4aa;
        if (sVar5 < 1) {
          uVar4 = v_cru_vss_target;
          uVar7 = lib_map1d_u16_x16(0x7732,uVar4);
        }
        else {
          uVar4 = v_cru_vss_target;
          uVar7 = lib_map1d_u16_x16(0x773a,uVar4);
        }
        if (uVar7 < 0xb) {
          uVar4 = DAT_00e4aa;
          uVar4 = lib_muldiv_u16_s16_u16_rnd_sat(DAT_0f1afa,uVar4,100);
          DAT_00e4b2 = 0;
        }
        else {
          if (uVar7 == 0x7fff) {
            uVar4 = DAT_00e4b6;
          }
          else {
            uVar4 = DAT_00e4b6;
            uVar6 = lib_muldiv_u16_s16_u16_rnd_sat(10,uVar4,uVar7);
            uVar4 = DAT_00e4b6;
            uVar4 = lib_sub_sat_s16(uVar4,uVar6);
          }
          uVar6 = DAT_00e4aa;
          uVar4 = lib_sub_sat_s16(uVar6,uVar4);
          uVar4 = lib_muldiv_u16_s16_u16_rnd_sat(DAT_0f1afa,uVar4,100);
          uVar6 = DAT_00e4aa;
          uVar6 = lib_muldiv_u16_s16_u16_rnd_sat(DAT_0f1afa,uVar6,100);
          DAT_00e4b2 = uVar6;
        }
        uVar6 = DAT_00e4b4;
        uVar6 = lib_add_u16_s16_sat_u16(uVar6,uVar4);
        uVar4 = DAT_00e4b8;
        uVar6 = lib_clamp_u16(uVar6,0,uVar4);
        DAT_00e4b4 = uVar6;
        uVar4 = DAT_00e4b2;
        uVar4 = lib_sub_u16_s16_sat_s16(uVar6,uVar4);
        DAT_00e4b0 = uVar4;
        uVar4 = DAT_00e4b4;
        DAT_00e4ac = uVar4;
      }
      else {
        uVar6 = DAT_00e4ae;
        uVar7 = lib_clamp_u16(uVar6,0,uVar4);
        DAT_00e4b4 = uVar7;
        DAT_00e4ac = uVar7;
        if (uVar7 < 0x7fff) {
          DAT_00e4b2 = uVar7;
        }
        else {
          DAT_00e4b2 = 0x7fff;
        }
        DAT_00e4b0 = 0;
        uVar7 = DAT_00fd6e;
        DAT_00fd6e = uVar7 & 0xff7f;
      }
    }
    uVar7 = DAT_00fd6e;
    if ((uVar7 & 2) == 0) {
      uVar7 = DAT_00fd6e;
      if ((uVar7 & 4) == 0) {
        uVar4 = DAT_00e4ac;
        v_cru_tq_out = uVar4;
      }
      else {
        uVar4 = v_cru_tq_out;
        uVar4 = lib_sub_sat_u16(uVar4,DAT_0f1976);
        v_cru_tq_out = uVar4;
      }
    }
    else {
      v_cru_tq_out = 0;
    }
  }
  return;
}


/* ---- disassembly ----
0d1e7e  mov [-r0],r9
0d1e80  mov [-r0],r8
0d1e82  mov [-r0],r7
0d1e84  jnb 0xfd6e.0x8,0x0d1e96
0d1e88  jmpr cc_UC,0x0d1e8a
0d1e8a  LAB_0d1e8a: jb 0xfd30.0x8,0x0d1e96
0d1e8e  jmpr cc_UC,0x0d1e90
0d1e90  LAB_0d1e90: jb 0xfd30.0x9,0x0d1e96
0d1e94  jmpr cc_UC,0x0d1ea8
0d1e96  LAB_0d1e96: jnb 0xfd6e.0x8,0x0d1e9c
0d1e9a  jmpr cc_UC,0x0d1eac
0d1e9c  LAB_0d1e9c: jb 0xfd30.0xa,0x0d1ea8
0d1ea0  jmpr cc_UC,0x0d1ea2
0d1ea2  LAB_0d1ea2: jb 0xfd30.0xb,0x0d1ea8
0d1ea6  jmpr cc_UC,0x0d1eac
0d1ea8  LAB_0d1ea8: bset 0xff10.0x6
0d1eaa  jmpr cc_UC,0x0d1eae
0d1eac  LAB_0d1eac: bclr 0xff10.0x6
0d1eae  LAB_0d1eae: bmov 0xfd6e.0x8,0xff10.0x6
0d1eb2  jb 0xfd6e.0x8,0x0d1eba
0d1eb6  jmpa cc_UC,0x0d2100
0d1eba  LAB_0d1eba: movb RL4,0xf3cc
0d1ebe  cmpb RL4,#0xaf
0d1ec2  jmpr cc_UGT,0x0d1ece
0d1ec4  mov r4,0xd392
0d1ec8  mov 0xe4ae,r4
0d1ecc  jmpr cc_UC,0x0d1f0a
0d1ece  LAB_0d1ece: movb RL4,0xf3cc
0d1ed2  cmpb RL4,0x17b2
0d1ed6  jmpr cc_C,0x0d1ede
0d1ed8  mov 0xe4ae,0xff1c
0d1edc  jmpr cc_UC,0x0d1f0a
0d1ede  LAB_0d1ede: movbz r12,0x17b2
0d1ee2  mov r13,#0xaf
0d1ee6  calls 0x099064
0d1eea  movbz r4,RL4
0d1eec  mov [-r0],r4
0d1eee  movbz r12,0x17b2
0d1ef2  movbz r13,0xf3cc
0d1ef6  calls 0x099064
0d1efa  movbz r13,RL4
0d1efc  mov r12,0xd392
0d1f00  mov r14,[r0+]
0d1f02  calls 0x098794
0d1f06  mov 0xe4ae,r4
0d1f0a  LAB_0d1f0a: mov r4,0xe4aa
0d1f0e  mov 0xe4b6,r4
0d1f12  mov r12,0xe492
0d1f16  mov r13,0xe4a2
0d1f1a  calls 0x098ffa
0d1f1e  mov r12,r4
0d1f20  mov r13,0x220a
0d1f24  mov r14,0x2208
0d1f28  calls 0x0989e8
0d1f2c  mov r8,r4
0d1f2e  cmp r8,0x21d4
0d1f32  jmpr cc_SLE,0x0d1f5a
0d1f34  mov r12,#0xff
0d1f38  movbz r13,0x21d6
0d1f3c  calls 0x099064
0d1f40  movbz r13,RL4
0d1f42  mov r12,0x21d4
0d1f46  calls 0x098e22
0d1f4a  mov r7,r4
0d1f4c  mov r12,r8
0d1f4e  mov r13,r7
0d1f50  calls 0x09904a
0d1f54  mov 0xe4aa,r4
0d1f58  jmpr cc_UC,0x0d1f98
0d1f5a  LAB_0d1f5a: mov r4,0x21d4
0d1f5e  neg r4
0d1f60  cmp r8,r4
0d1f62  jmpr cc_SGE,0x0d1f8a
0d1f64  mov r12,#0xff
0d1f68  movbz r13,0x21d6
0d1f6c  calls 0x099064
0d1f70  movbz r13,RL4
0d1f72  mov r12,0x21d4
0d1f76  calls 0x098e22
0d1f7a  mov r7,r4
0d1f7c  mov r12,r8
0d1f7e  mov r13,r7
0d1f80  calls 0x0984b2
0d1f84  mov 0xe4aa,r4
0d1f88  jmpr cc_UC,0x0d1f98
0d1f8a  LAB_0d1f8a: mov r12,r8
0d1f8c  movbz r13,0x21d6
0d1f90  calls 0x098e22
0d1f94  mov 0xe4aa,r4
0d1f98  LAB_0d1f98: jb 0xfd6e.0x3,0x0d1fa4
0d1f9c  jb 0xfd6e.0x4,0x0d1fa4
0d1fa0  jmpa cc_UC,0x0d20c4
0d1fa4  LAB_0d1fa4: mov r12,#0x7742
0d1fa8  movbz r13,0xe013
0d1fac  movbz r14,0xe39e
0d1fb0  calls 0x097e3e
0d1fb4  mov r13,r4
0d1fb6  mov r12,0xd24e
0d1fba  calls 0x0989c6
0d1fbe  mov 0xe4b8,r4
0d1fc2  jnb 0xfd6e.0x7,0x0d1ff6
0d1fc6  mov r12,0xe4ae
0d1fca  mov r13,#0x0
0d1fcc  mov r14,r4
0d1fce  calls 0x098a20
0d1fd2  mov 0xe4b4,r4
0d1fd6  mov 0xe4ac,r4
0d1fda  cmp r4,#0x7fff
0d1fde  jmpr cc_NC,0x0d1fe6
0d1fe0  mov 0xe4b2,r4
0d1fe4  jmpr cc_UC,0x0d1fee
0d1fe6  LAB_0d1fe6: mov r4,#0x7fff
0d1fea  mov 0xe4b2,r4
0d1fee  LAB_0d1fee: mov 0xe4b0,0xff1c
0d1ff2  bclr 0xfd6e.0x7
0d1ff4  jmpr cc_UC,0x0d20d6
0d1ff6  LAB_0d1ff6: mov r4,0xe4aa
0d1ffa  cmp r4,#0x0
0d1ffc  jmpr cc_SLE,0x0d200e
0d1ffe  mov r12,#0x773a
0d2002  mov r13,0xe492
0d2006  calls 0x097dbc
0d200a  mov r9,r4
0d200c  jmpr cc_UC,0x0d201c
0d200e  LAB_0d200e: mov r12,#0x7732
0d2012  mov r13,0xe492
0d2016  calls 0x097dbc
0d201a  mov r9,r4
0d201c  LAB_0d201c: cmp r9,#0xa
0d2020  jmpr cc_UGT,0x0d203a
0d2022  mov r12,0x1afa
0d2026  mov r13,0xe4aa
0d202a  mov r14,#0x64
0d202e  calls 0x098924
0d2032  mov r8,r4
0d2034  mov 0xe4b2,0xff1c
0d2038  jmpr cc_UC,0x0d2090
0d203a  LAB_0d203a: cmp r9,#0x7fff
0d203e  jmpr cc_NE,0x0d2046
0d2040  mov r8,0xe4b6
0d2044  jmpr cc_UC,0x0d2060
0d2046  LAB_0d2046: mov r12,#0xa
0d2048  mov r13,0xe4b6
0d204c  mov r14,r9
0d204e  calls 0x098924
0d2052  mov r8,r4
0d2054  mov r12,0xe4b6
0d2058  mov r13,r8
0d205a  calls 0x09904a
0d205e  mov r8,r4
0d2060  LAB_0d2060: mov r12,0xe4aa
0d2064  mov r13,r8
0d2066  calls 0x09904a
0d206a  mov r8,r4
0d206c  mov r12,0x1afa
0d2070  mov r13,r8
0d2072  mov r14,#0x64
0d2076  calls 0x098924
0d207a  mov r8,r4
0d207c  mov r12,0x1afa
0d2080  mov r13,0xe4aa
0d2084  mov r14,#0x64
0d2088  calls 0x098924
0d208c  mov 0xe4b2,r4
0d2090  LAB_0d2090: mov r12,0xe4b4
0d2094  mov r13,r8
0d2096  calls 0x0984de
0d209a  mov r9,r4
0d209c  mov r12,r9
0d209e  mov r13,#0x0
0d20a0  mov r14,0xe4b8
0d20a4  calls 0x098a20
0d20a8  mov 0xe4b4,r4
0d20ac  mov r12,r4
0d20ae  mov r13,0xe4b2
0d20b2  calls 0x0990c6
0d20b6  mov 0xe4b0,r4
0d20ba  mov r5,0xe4b4
0d20be  mov 0xe4ac,r5
0d20c2  jmpr cc_UC,0x0d20d6
0d20c4  LAB_0d20c4: mov 0xe4b4,0xff1c
0d20c8  mov 0xe4ac,0xff1c
0d20cc  mov 0xe4b0,0xff1c
0d20d0  mov 0xe4b2,0xff1c
0d20d4  bset 0xfd6e.0x7
0d20d6  LAB_0d20d6: jnb 0xfd6e.0x1,0x0d20e0
0d20da  mov 0xe4a8,0xff1c
0d20de  jmpr cc_UC,0x0d2118
0d20e0  LAB_0d20e0: jnb 0xfd6e.0x2,0x0d20f6
0d20e4  mov r12,0xe4a8
0d20e8  mov r13,0x1976
0d20ec  calls 0x09909e
0d20f0  mov 0xe4a8,r4
0d20f4  jmpr cc_UC,0x0d2118
0d20f6  LAB_0d20f6: mov r4,0xe4ac
0d20fa  mov 0xe4a8,r4
0d20fe  jmpr cc_UC,0x0d2118
0d2100  LAB_0d2100: mov 0xe4ae,0xff1c
0d2104  mov 0xe4ac,0xff1c
0d2108  mov 0xe4a8,0xff1c
0d210c  mov 0xe4b0,0xff1c
0d2110  mov 0xe4b2,0xff1c
0d2114  mov 0xe4aa,0xff1c
0d2118  LAB_0d2118: mov r7,[r0+]
0d211a  mov r8,[r0+]
0d211c  mov r9,[r0+]
0d211e  rets
*/
