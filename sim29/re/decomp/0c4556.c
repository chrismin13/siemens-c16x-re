// lam_cat_prot_1s_task @ 0c4556  (906 bytes)

/* 1 s (0d3c98) catalyst & exhaust over-temperature fuel enrichment: monitors 5 thermal channels
   (0xD266 cat, 0xD260 exh, 0xD26C, 0xD270) vs hysteresis & map 0x932DC -> outputs 0xD012 */

void lam_cat_prot_1s_task(void)

{
  ushort uVar1;
  ushort uVar2;
  short sVar3;
  undefined1 uVar4;
  undefined1 uVar5;
  ushort uVar6;
  short sVar7;
  undefined2 uVar8;
  undefined2 uVar9;
  ushort uVar10;
  
  uVar10 = 0;
  uVar1 = v_eng_state_flags;
  if ((uVar1 & 0x8000) != 0) {
    sVar7 = v_cat_temp_model;
    sVar3 = v_cat_temp_model;
    if (sVar3 == 0 || sVar7 != 0) {
      uVar9 = v_cat_temp_model;
    }
    else {
      uVar9 = 0;
    }
    DAT_00e46c = uVar9;
    uVar1 = v_eng_state_flags;
    if ((((uVar1 & 0x2000) == 0) && (uVar1 = v_inj_cut_flags, (uVar1 & 0x40) == 0)) &&
       (uVar1 = DAT_00fd74, (uVar1 & 0x800) == 0)) {
      uVar5 = v_rpm_u8;
      uVar4 = v_air_load_u8;
      sVar7 = lib_map2d_u16_x8y8(0x72dc,uVar5,uVar4);
      uVar1 = v_exh_manif_temp;
      if (uVar1 < DAT_0f1fa2) {
        uVar1 = v_knk_flags_b;
        v_knk_flags_b = uVar1 & 0xbfff;
      }
      else {
        uVar1 = v_exh_manif_temp;
        if (uVar1 < DAT_0f1f9e) {
          uVar6 = DAT_00e466;
          uVar1 = DAT_00d00c;
          uVar2 = DAT_00d00c;
          if (uVar6 != uVar2 && uVar1 <= uVar6) {
            uVar1 = v_knk_flags_b;
            v_knk_flags_b = uVar1 & 0xbfff;
          }
        }
        else {
          uVar1 = v_knk_flags_b;
          if ((uVar1 & 0x4000) == 0) {
            uVar1 = v_knk_flags_b;
            v_knk_flags_b = uVar1 | 0x4000;
            DAT_00e466 = sVar7;
          }
        }
      }
      uVar1 = DAT_00e46c;
      if (uVar1 < DAT_0f1f9c) {
        uVar1 = v_knk_flags_b;
        v_knk_flags_b = uVar1 & 0x7fff;
      }
      else {
        uVar1 = DAT_00e46c;
        if (uVar1 < DAT_0f1f98) {
          uVar6 = DAT_00e468;
          uVar1 = DAT_00d00c;
          uVar2 = DAT_00d00c;
          if (uVar6 != uVar2 && uVar1 <= uVar6) {
            uVar1 = v_knk_flags_b;
            v_knk_flags_b = uVar1 & 0x7fff;
          }
        }
        else {
          uVar1 = v_knk_flags_b;
          if ((uVar1 & 0x8000) == 0) {
            uVar1 = v_knk_flags_b;
            v_knk_flags_b = uVar1 | 0x8000;
            DAT_00e468 = sVar7;
          }
        }
      }
      if (DAT_0f201c == 0) {
        if (DAT_0f2018 == 0) {
          uVar1 = v_lam_flags_a;
          if ((uVar1 & 1) == 0) {
            uVar1 = v_lam_flags_a;
            v_lam_flags_a = uVar1 | 1;
            DAT_00e46a = sVar7;
          }
        }
        else {
          uVar6 = DAT_00e46a;
          uVar1 = DAT_00d00c;
          uVar2 = DAT_00d00c;
          if (uVar6 != uVar2 && uVar1 <= uVar6) {
            uVar1 = v_lam_flags_a;
            v_lam_flags_a = uVar1 & 0xfffe;
          }
        }
      }
      else {
        uVar1 = v_lam_flags_a;
        v_lam_flags_a = uVar1 & 0xfffe;
      }
      uVar1 = DAT_00d26c;
      if (uVar1 < DAT_0f1fba) {
        uVar1 = v_lam_flags_a;
        v_lam_flags_a = uVar1 & 0xfffd;
      }
      else {
        uVar1 = DAT_00d26c;
        if (uVar1 < DAT_0f1fb6) {
          uVar6 = DAT_00e46e;
          uVar1 = DAT_00d00c;
          uVar2 = DAT_00d00c;
          if (uVar6 != uVar2 && uVar1 <= uVar6) {
            uVar1 = v_lam_flags_a;
            v_lam_flags_a = uVar1 & 0xfffd;
          }
        }
        else {
          uVar1 = v_lam_flags_a;
          if ((uVar1 & 2) == 0) {
            uVar1 = v_lam_flags_a;
            v_lam_flags_a = uVar1 | 2;
            DAT_00e46e = sVar7;
          }
        }
      }
      uVar1 = DAT_00d270;
      if (uVar1 < DAT_0f1fb4) {
        uVar1 = v_lam_flags_a;
        v_lam_flags_a = uVar1 & 0xfffb;
      }
      else {
        uVar1 = DAT_00d270;
        if (uVar1 < DAT_0f1fb0) {
          uVar6 = DAT_00e470;
          uVar1 = DAT_00d00c;
          uVar2 = DAT_00d00c;
          if (uVar6 != uVar2 && uVar1 <= uVar6) {
            uVar1 = v_lam_flags_a;
            v_lam_flags_a = uVar1 & 0xfffb;
          }
        }
        else {
          uVar1 = v_lam_flags_a;
          if ((uVar1 & 4) == 0) {
            uVar1 = v_lam_flags_a;
            v_lam_flags_a = uVar1 | 4;
            DAT_00e470 = sVar7;
          }
        }
      }
      uVar1 = v_knk_flags_b;
      if ((((uVar1 & 0x4000) == 0) && (uVar1 = v_knk_flags_b, (uVar1 & 0x8000) == 0)) &&
         ((uVar1 = v_lam_flags_a, (uVar1 & 2) == 0 &&
          ((uVar1 = v_lam_flags_a, (uVar1 & 4) == 0 && (uVar1 = v_lam_flags_a, (uVar1 & 1) == 0)))))
         ) {
        uVar1 = v_knk_flags_b;
        v_knk_flags_b = uVar1 & 0xdfff;
      }
      else {
        uVar10 = v_knk_flags_b;
        v_knk_flags_b = uVar10 | 0x2000;
        DAT_00d014 = sVar7;
        uVar10 = DAT_0f1b2e + sVar7;
      }
    }
    else {
      uVar1 = v_lam_flags_a;
      v_lam_flags_a = uVar1 & 0xfffe;
      uVar1 = v_lam_flags_a;
      v_lam_flags_a = uVar1 & 0xfffb;
      uVar1 = v_lam_flags_a;
      v_lam_flags_a = uVar1 & 0xfffd;
      uVar1 = v_knk_flags_b;
      v_knk_flags_b = uVar1 & 0x7fff;
      uVar1 = v_knk_flags_b;
      v_knk_flags_b = uVar1 & 0xbfff;
      uVar1 = v_knk_flags_b;
      v_knk_flags_b = uVar1 & 0xdfff;
    }
    uVar1 = v_knk_flags_b;
    if ((uVar1 & 0x4000) == 0) {
      DAT_00e466 = DAT_0f1b30;
    }
    else {
      uVar1 = DAT_00e466;
      if (uVar10 < uVar1) {
        uVar9 = DAT_00d014;
        DAT_00e466 = uVar9;
      }
      else {
        sVar7 = v_exh_manif_temp;
        uVar8 = lib_mul_s16_u16_shr16n(DAT_0f1f9e - sVar7,DAT_0f1b3e,2);
        uVar9 = DAT_00e466;
        uVar9 = lib_add_u16_s16_sat_u16(uVar9,uVar8);
        uVar9 = lib_clamp_u16(uVar9,DAT_0f1b2c,0x7fff);
        DAT_00e466 = uVar9;
      }
    }
    uVar1 = v_knk_flags_b;
    if ((uVar1 & 0x8000) == 0) {
      DAT_00e468 = DAT_0f1b30;
    }
    else {
      uVar1 = DAT_00e468;
      if (uVar10 < uVar1) {
        uVar9 = DAT_00d014;
        DAT_00e468 = uVar9;
      }
      else {
        uVar9 = DAT_00e46c;
        uVar9 = lib_sub_u16_sat_s16(DAT_0f1f98,uVar9);
        uVar8 = lib_mul_s16_u16_shr16n(uVar9,DAT_0f1b3c,2);
        uVar9 = DAT_00e468;
        uVar9 = lib_add_u16_s16_sat_u16(uVar9,uVar8);
        uVar9 = lib_clamp_u16(uVar9,DAT_0f1b2c,0x7fff);
        DAT_00e468 = uVar9;
      }
    }
    uVar1 = v_lam_flags_a;
    if ((uVar1 & 1) == 0) {
      DAT_00e46a = DAT_0f1b30;
    }
    else {
      uVar1 = DAT_00e46a;
      if (uVar10 < uVar1) {
        uVar9 = DAT_00d014;
        DAT_00e46a = uVar9;
      }
      else {
        uVar9 = lib_sub_u16_sat_s16(DAT_0f2018,0);
        sVar7 = lib_mul_s16_u16_shr16(uVar9,DAT_0f1b44);
        uVar9 = DAT_00e46a;
        uVar9 = lib_add_u16_s16_sat_u16(uVar9,sVar7 >> 4);
        uVar9 = lib_clamp_u16(uVar9,DAT_0f1b2c,0x7fff);
        DAT_00e46a = uVar9;
      }
    }
    uVar1 = v_lam_flags_a;
    if ((uVar1 & 2) == 0) {
      DAT_00e46e = DAT_0f1b30;
    }
    else {
      uVar1 = DAT_00e46e;
      if (uVar10 < uVar1) {
        uVar9 = DAT_00d014;
        DAT_00e46e = uVar9;
      }
      else {
        sVar7 = DAT_00d26c;
        uVar8 = lib_mul_s16_u16_shr16n(DAT_0f1fb6 - sVar7,DAT_0f1b42,2);
        uVar9 = DAT_00e46e;
        uVar9 = lib_add_u16_s16_sat_u16(uVar9,uVar8);
        uVar9 = lib_clamp_u16(uVar9,DAT_0f1b2c,0x7fff);
        DAT_00e46e = uVar9;
      }
    }
    uVar1 = v_lam_flags_a;
    if ((uVar1 & 4) == 0) {
      DAT_00e470 = DAT_0f1b30;
    }
    else {
      uVar1 = DAT_00e470;
      if (uVar10 < uVar1) {
        uVar9 = DAT_00d014;
        DAT_00e470 = uVar9;
      }
      else {
        sVar7 = DAT_00d270;
        uVar8 = lib_mul_s16_u16_shr16n(DAT_0f1fb0 - sVar7,DAT_0f1b40,2);
        uVar9 = DAT_00e470;
        uVar9 = lib_add_u16_s16_sat_u16(uVar9,uVar8);
        uVar9 = lib_clamp_u16(uVar9,DAT_0f1b2c,0x7fff);
        DAT_00e470 = uVar9;
      }
    }
    uVar10 = v_exh_manif_temp;
    if ((((uVar10 < DAT_0f1fa0) && (uVar10 = DAT_00e46c, uVar10 < DAT_0f1f9a)) &&
        (uVar10 = DAT_00d26c, uVar10 < DAT_0f1fb8)) &&
       ((uVar10 = DAT_00d270, uVar10 < DAT_0f1fb2 && (DAT_0f201a != 0)))) {
      uVar10 = v_knk_flags_b;
      if ((uVar10 & 0x2000) == 0) {
        v_lam_cat_prot_tgt = DAT_0f1b30;
      }
      else {
        uVar10 = DAT_00e466;
        uVar1 = DAT_00e468;
        if (uVar10 < uVar1) {
          uVar10 = DAT_00e466;
        }
        else {
          uVar10 = DAT_00e468;
        }
        uVar1 = DAT_00e46e;
        if (uVar1 <= uVar10) {
          uVar10 = DAT_00e46e;
        }
        uVar1 = DAT_00e470;
        if (uVar1 <= uVar10) {
          uVar10 = DAT_00e470;
        }
        uVar1 = DAT_00e46a;
        if (uVar1 <= uVar10) {
          uVar10 = DAT_00e46a;
        }
        v_lam_cat_prot_tgt = uVar10;
      }
    }
    else {
      v_lam_cat_prot_tgt = DAT_0f1b2c;
    }
  }
  return;
}


/* ---- disassembly ----
0c4556  mov [-r0],r9
0c4558  mov [-r0],r8
0c455a  mov [-r0],r7
0c455c  mov r9,#0x0
0c455e  jb 0xfd30.0xf,0x0c4566
0c4562  jmpa cc_UC,0x0c48d8
0c4566  LAB_0c4566: mov r4,#0x0
0c4568  cmp r4,0xd260
0c456c  jmpr cc_ULE,0x0c4574
0c456e  jmpr cc_UC,0x0c4570
0c4570  LAB_0c4570: mov r4,#0x0
0c4572  jmpr cc_UC,0x0c4578
0c4574  LAB_0c4574: mov r4,0xd260
0c4578  LAB_0c4578: mov 0xe46c,r4
0c457c  jb 0xfd30.0xd,0x0c4588
0c4580  jb 0xfd3e.0x6,0x0c4588
0c4584  jnb 0xfd74.0xb,0x0c4598
0c4588  LAB_0c4588: bclr 0xfd4a.0x0
0c458a  bclr 0xfd4a.0x2
0c458c  bclr 0xfd4a.0x1
0c458e  bclr 0xfd48.0xf
0c4590  bclr 0xfd48.0xe
0c4592  bclr 0xfd48.0xd
0c4594  jmpa cc_UC,0x0c46ba
0c4598  LAB_0c4598: mov r12,#0x72dc
0c459c  movbz r13,0xe2c0
0c45a0  movbz r14,0xe254
0c45a4  calls 0x097e3e
0c45a8  mov r8,r4
0c45aa  mov r4,0xd266
0c45ae  cmp r4,0x1fa2
0c45b2  jmpr cc_NC,0x0c45b8
0c45b4  bclr 0xfd48.0xe
0c45b6  jmpr cc_UC,0x0c45da
0c45b8  LAB_0c45b8: mov r4,0xd266
0c45bc  cmp r4,0x1f9e
0c45c0  jmpr cc_C,0x0c45ce
0c45c2  jb 0xfd48.0xe,0x0c45da
0c45c6  bset 0xfd48.0xe
0c45c8  mov 0xe466,r8
0c45cc  jmpr cc_UC,0x0c45da
0c45ce  LAB_0c45ce: mov r4,0xe466
0c45d2  cmp r4,0xd00c
0c45d6  jmpr cc_ULE,0x0c45da
0c45d8  bclr 0xfd48.0xe
0c45da  LAB_0c45da: mov r4,0xe46c
0c45de  cmp r4,0x1f9c
0c45e2  jmpr cc_NC,0x0c45e8
0c45e4  bclr 0xfd48.0xf
0c45e6  jmpr cc_UC,0x0c460a
0c45e8  LAB_0c45e8: mov r4,0xe46c
0c45ec  cmp r4,0x1f98
0c45f0  jmpr cc_C,0x0c45fe
0c45f2  jb 0xfd48.0xf,0x0c460a
0c45f6  bset 0xfd48.0xf
0c45f8  mov 0xe468,r8
0c45fc  jmpr cc_UC,0x0c460a
0c45fe  LAB_0c45fe: mov r4,0xe468
0c4602  cmp r4,0xd00c
0c4606  jmpr cc_ULE,0x0c460a
0c4608  bclr 0xfd48.0xf
0c460a  LAB_0c460a: mov r4,#0x0
0c460c  cmp r4,0x201c
0c4610  jmpr cc_NC,0x0c4616
0c4612  bclr 0xfd4a.0x0
0c4614  jmpr cc_UC,0x0c4636
0c4616  LAB_0c4616: mov r4,#0x0
0c4618  cmp r4,0x2018
0c461c  jmpr cc_C,0x0c462a
0c461e  jb 0xfd4a.0x0,0x0c4636
0c4622  bset 0xfd4a.0x0
0c4624  mov 0xe46a,r8
0c4628  jmpr cc_UC,0x0c4636
0c462a  LAB_0c462a: mov r4,0xe46a
0c462e  cmp r4,0xd00c
0c4632  jmpr cc_ULE,0x0c4636
0c4634  bclr 0xfd4a.0x0
0c4636  LAB_0c4636: mov r4,0xd26c
0c463a  cmp r4,0x1fba
0c463e  jmpr cc_NC,0x0c4644
0c4640  bclr 0xfd4a.0x1
0c4642  jmpr cc_UC,0x0c4666
0c4644  LAB_0c4644: mov r4,0xd26c
0c4648  cmp r4,0x1fb6
0c464c  jmpr cc_C,0x0c465a
0c464e  jb 0xfd4a.0x1,0x0c4666
0c4652  bset 0xfd4a.0x1
0c4654  mov 0xe46e,r8
0c4658  jmpr cc_UC,0x0c4666
0c465a  LAB_0c465a: mov r4,0xe46e
0c465e  cmp r4,0xd00c
0c4662  jmpr cc_ULE,0x0c4666
0c4664  bclr 0xfd4a.0x1
0c4666  LAB_0c4666: mov r4,0xd270
0c466a  cmp r4,0x1fb4
0c466e  jmpr cc_NC,0x0c4674
0c4670  bclr 0xfd4a.0x2
0c4672  jmpr cc_UC,0x0c4696
0c4674  LAB_0c4674: mov r4,0xd270
0c4678  cmp r4,0x1fb0
0c467c  jmpr cc_C,0x0c468a
0c467e  jb 0xfd4a.0x2,0x0c4696
0c4682  bset 0xfd4a.0x2
0c4684  mov 0xe470,r8
0c4688  jmpr cc_UC,0x0c4696
0c468a  LAB_0c468a: mov r4,0xe470
0c468e  cmp r4,0xd00c
0c4692  jmpr cc_ULE,0x0c4696
0c4694  bclr 0xfd4a.0x2
0c4696  LAB_0c4696: jb 0xfd48.0xe,0x0c46aa
0c469a  jb 0xfd48.0xf,0x0c46aa
0c469e  jb 0xfd4a.0x1,0x0c46aa
0c46a2  jb 0xfd4a.0x2,0x0c46aa
0c46a6  jnb 0xfd4a.0x0,0x0c46b8
0c46aa  LAB_0c46aa: bset 0xfd48.0xd
0c46ac  mov 0xd014,r8
0c46b0  mov r9,0x1b2e
0c46b4  add r9,r8
0c46b6  jmpr cc_UC,0x0c46ba
0c46b8  LAB_0c46b8: bclr 0xfd48.0xd
0c46ba  LAB_0c46ba: jnb 0xfd48.0xe,0x0c4700
0c46be  cmp r9,0xe466
0c46c2  jmpr cc_NC,0x0c46ce
0c46c4  mov r4,0xd014
0c46c8  mov 0xe466,r4
0c46cc  jmpr cc_UC,0x0c4708
0c46ce  LAB_0c46ce: mov r12,0x1f9e
0c46d2  sub r12,0xd266
0c46d6  mov r13,0x1b3e
0c46da  mov r14,#0x2
0c46dc  calls 0x098c7a
0c46e0  mov r7,r4
0c46e2  mov r12,0xe466
0c46e6  mov r13,r7
0c46e8  calls 0x0984de
0c46ec  mov r12,r4
0c46ee  mov r13,0x1b2c
0c46f2  mov r14,#0x7fff
0c46f6  calls 0x098a20
0c46fa  mov 0xe466,r4
0c46fe  jmpr cc_UC,0x0c4708
0c4700  LAB_0c4700: mov r4,0x1b30
0c4704  mov 0xe466,r4
0c4708  LAB_0c4708: jnb 0xfd48.0xf,0x0c4754
0c470c  cmp r9,0xe468
0c4710  jmpr cc_NC,0x0c471c
0c4712  mov r4,0xd014
0c4716  mov 0xe468,r4
0c471a  jmpr cc_UC,0x0c475c
0c471c  LAB_0c471c: mov r12,0x1f98
0c4720  mov r13,0xe46c
0c4724  calls 0x098ffa
0c4728  mov r12,r4
0c472a  mov r13,0x1b3c
0c472e  mov r14,#0x2
0c4730  calls 0x098c7a
0c4734  mov r7,r4
0c4736  mov r12,0xe468
0c473a  mov r13,r7
0c473c  calls 0x0984de
0c4740  mov r12,r4
0c4742  mov r13,0x1b2c
0c4746  mov r14,#0x7fff
0c474a  calls 0x098a20
0c474e  mov 0xe468,r4
0c4752  jmpr cc_UC,0x0c475c
0c4754  LAB_0c4754: mov r4,0x1b30
0c4758  mov 0xe468,r4
0c475c  LAB_0c475c: jnb 0xfd4a.0x0,0x0c47a6
0c4760  cmp r9,0xe46a
0c4764  jmpr cc_NC,0x0c4770
0c4766  mov r4,0xd014
0c476a  mov 0xe46a,r4
0c476e  jmpr cc_UC,0x0c47ae
0c4770  LAB_0c4770: mov r12,0x2018
0c4774  mov r13,#0x0
0c4776  calls 0x098ffa
0c477a  mov r12,r4
0c477c  mov r13,0x1b44
0c4780  calls 0x098cfc
0c4784  mov r7,r4
0c4786  ashr r7,#0x4
0c4788  mov r12,0xe46a
0c478c  mov r13,r7
0c478e  calls 0x0984de
0c4792  mov r12,r4
0c4794  mov r13,0x1b2c
0c4798  mov r14,#0x7fff
0c479c  calls 0x098a20
0c47a0  mov 0xe46a,r4
0c47a4  jmpr cc_UC,0x0c47ae
0c47a6  LAB_0c47a6: mov r4,0x1b30
0c47aa  mov 0xe46a,r4
0c47ae  LAB_0c47ae: jnb 0xfd4a.0x1,0x0c47f4
0c47b2  cmp r9,0xe46e
0c47b6  jmpr cc_NC,0x0c47c2
0c47b8  mov r4,0xd014
0c47bc  mov 0xe46e,r4
0c47c0  jmpr cc_UC,0x0c47fc
0c47c2  LAB_0c47c2: mov r12,0x1fb6
0c47c6  sub r12,0xd26c
0c47ca  mov r13,0x1b42
0c47ce  mov r14,#0x2
0c47d0  calls 0x098c7a
0c47d4  mov r7,r4
0c47d6  mov r12,0xe46e
0c47da  mov r13,r7
0c47dc  calls 0x0984de
0c47e0  mov r12,r4
0c47e2  mov r13,0x1b2c
0c47e6  mov r14,#0x7fff
0c47ea  calls 0x098a20
0c47ee  mov 0xe46e,r4
0c47f2  jmpr cc_UC,0x0c47fc
0c47f4  LAB_0c47f4: mov r4,0x1b30
0c47f8  mov 0xe46e,r4
0c47fc  LAB_0c47fc: jnb 0xfd4a.0x2,0x0c4842
0c4800  cmp r9,0xe470
0c4804  jmpr cc_NC,0x0c4810
0c4806  mov r4,0xd014
0c480a  mov 0xe470,r4
0c480e  jmpr cc_UC,0x0c484a
0c4810  LAB_0c4810: mov r12,0x1fb0
0c4814  sub r12,0xd270
0c4818  mov r13,0x1b40
0c481c  mov r14,#0x2
0c481e  calls 0x098c7a
0c4822  mov r7,r4
0c4824  mov r12,0xe470
0c4828  mov r13,r7
0c482a  calls 0x0984de
0c482e  mov r12,r4
0c4830  mov r13,0x1b2c
0c4834  mov r14,#0x7fff
0c4838  calls 0x098a20
0c483c  mov 0xe470,r4
0c4840  jmpr cc_UC,0x0c484a
0c4842  LAB_0c4842: mov r4,0x1b30
0c4846  mov 0xe470,r4
0c484a  LAB_0c484a: mov r4,0xd266
0c484e  cmp r4,0x1fa0
0c4852  jmpr cc_NC,0x0c48d0
0c4854  mov r5,0xe46c
0c4858  cmp r5,0x1f9a
0c485c  jmpr cc_NC,0x0c48d0
0c485e  mov r2,0xd26c
0c4862  cmp r2,0x1fb8
0c4866  jmpr cc_NC,0x0c48d0
0c4868  mov r3,0xd270
0c486c  cmp r3,0x1fb2
0c4870  jmpr cc_NC,0x0c48d0
0c4872  mov r1,#0x0
0c4874  cmp r1,0x201a
0c4878  jmpr cc_NC,0x0c48d0
0c487a  jnb 0xfd48.0xd,0x0c48c6
0c487e  mov r2,0xe466
0c4882  cmp r2,0xe468
0c4886  jmpr cc_NC,0x0c4890
0c4888  jmpr cc_UC,0x0c488a
0c488a  LAB_0c488a: mov r8,0xe466
0c488e  jmpr cc_UC,0x0c4894
0c4890  LAB_0c4890: mov r8,0xe468
0c4894  LAB_0c4894: cmp r8,0xe46e
0c4898  jmpr cc_NC,0x0c489e
0c489a  jmpr cc_UC,0x0c489c
0c489c  LAB_0c489c: jmpr cc_UC,0x0c48a2
0c489e  LAB_0c489e: mov r8,0xe46e
0c48a2  LAB_0c48a2: cmp r8,0xe470
0c48a6  jmpr cc_NC,0x0c48ac
0c48a8  jmpr cc_UC,0x0c48aa
0c48aa  LAB_0c48aa: jmpr cc_UC,0x0c48b0
0c48ac  LAB_0c48ac: mov r8,0xe470
0c48b0  LAB_0c48b0: cmp r8,0xe46a
0c48b4  jmpr cc_NC,0x0c48bc
0c48b6  jmpr cc_UC,0x0c48b8
0c48b8  LAB_0c48b8: mov r4,r8
0c48ba  jmpr cc_UC,0x0c48c0
0c48bc  LAB_0c48bc: mov r4,0xe46a
0c48c0  LAB_0c48c0: mov 0xd012,r4
0c48c4  jmpr cc_UC,0x0c48d8
0c48c6  LAB_0c48c6: mov r4,0x1b30
0c48ca  mov 0xd012,r4
0c48ce  jmpr cc_UC,0x0c48d8
0c48d0  LAB_0c48d0: mov r4,0x1b2c
0c48d4  mov 0xd012,r4
0c48d8  LAB_0c48d8: mov r7,[r0+]
0c48da  mov r8,[r0+]
0c48dc  mov r9,[r0+]
0c48de  rets
*/
