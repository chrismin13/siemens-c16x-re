// ign_tq_to_eff @ 0bac98  (426 bytes)

/* required efficiency = E508/(E55C*D37E*CFD8); latch FD4C.0/FD4A.15 below E766 - margin; only when
   latched 0xC927 = C919 - inverse curve, else 0xFF (no cap) */

void ign_tq_to_eff(void)

{
  bool bVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  undefined1 uVar4;
  undefined2 uVar5;
  ushort uVar6;
  short sVar7;
  ushort uVar8;
  
  if ((v_tq_ctrl_flags & 2) != 0) {
    if ((c_ign_postcut_en == '\0') ||
       (((0x7fff < v_tq_cyl_eff || ((v_eng_flags & 0x20) == 0)) && (v_ign_postcut_tmr == '\0')))) {
      v_ign_cyl_eff_used = v_tq_cyl_eff;
    }
    else {
      v_ign_cyl_eff_used = 0x8000;
      if ((v_eng_flags & 0x20) == 0) {
        v_ign_postcut_tmr = v_ign_postcut_tmr + -1;
      }
      else {
        v_ign_postcut_tmr = c_ign_postcut_passes;
      }
    }
    uVar5 = lib_mul_u16_shr15_sat(v_ign_cyl_eff_used,v_tq_lam_eff);
    uVar5 = lib_mul_u16_shr15_sat(v_tq_act_base,uVar5);
    v_ign_eff_req = lib_div_shl16_rnd_sat(v_tq_req_spark >> 1,uVar5);
    v_ign_eff_req_clip = v_ign_eff_req;
    if (0x7fff < v_ign_eff_req) {
      v_ign_eff_req_clip = 0x8000;
    }
    if (((v_tq_interv_flags & 0x100) == 0) && ((v_tq_interv_flags & 2) == 0)) {
      uVar6 = c_ign_eff_margin_aj;
      if ((v_tq_flags & 0x400) == 0) {
        uVar6 = c_ign_eff_margin;
      }
      if ((v_idle_cl_flags & 4) == 0) {
        uVar8 = c_ign_eff_margin;
        if (uVar6 <= c_ign_eff_margin) {
          uVar8 = uVar6;
        }
      }
      else {
        uVar8 = c_ign_eff_margin_idle;
        if (uVar6 <= c_ign_eff_margin_idle) {
          uVar8 = uVar6;
        }
      }
    }
    else {
      uVar8 = 0;
    }
    uVar6 = lib_sub_sat_u16(v_ign_eff_base,uVar8);
    if (v_ign_eff_req_clip < uVar6) {
      if (DAT_00c929 < c_ign_eff_latch_delay) {
        DAT_00c929 = DAT_00c929 + 1;
      }
      else {
        v_cyl_cut_flags = v_cyl_cut_flags | 1;
      }
    }
    else {
      DAT_00c929 = 0;
      if (v_ign_eff_base <= v_ign_eff_req_clip) {
        v_cyl_cut_flags = v_cyl_cut_flags & 0xfffe;
      }
    }
    if (((c_ign_eff_latch_off == '\0') && ((v_tq_ctrl_flags & 0x2000) != 0)) &&
       ((v_cyl_cut_flags & 1) != 0)) {
      PSW = PSW | 0x40;
    }
    else {
      PSW = PSW & 0xffbf;
    }
    bVar1 = (short)v_diag_ign_flags < 0;
    v_diag_ign_flags = v_diag_ign_flags & 0x7fff | ((PSW & 0x40) >> 6) << 0xf;
    if (bVar1) {
      uVar2 = lib_map1d_u8_x16(0x9ac8,v_ign_eff_req_clip);
      if (c_ign_eff_weight_segs < v_segs_since_start) {
        sVar7 = lib_map1d_u8_x8(0x9ad8,v_air_charge_pred._1_1_);
        uVar4 = lib_map1d_u8_x16(0x9ad0,v_ign_eff_req_clip);
        v_ign_tq_retard = lib_lerp_u16(uVar2,uVar4,sVar7 << 8);
      }
      else {
        uVar4 = lib_div_shl8_sat_u8(v_segs_since_start,c_ign_eff_weight_segs);
        uVar3 = lib_map1d_u8_x8(0x9ad8,v_air_charge_pred._1_1_);
        sVar7 = lib_mul_u8_shr8(uVar3,uVar4);
        uVar4 = lib_map1d_u8_x16(0x9ad0,v_ign_eff_req_clip);
        v_ign_tq_retard = lib_lerp_u16(uVar2,uVar4,sVar7 << 8);
      }
      v_ign_tq_angle = lib_sub_sat_u8(v_ign_opt,v_ign_tq_retard);
    }
    else {
      v_ign_tq_angle = 0xff;
    }
  }
  return;
}


/* ---- disassembly ----
0bac98  mov [-r0],r8
0bac9a  mov [-r0],r6
0bac9c  jb 0xfd6c.0x1,0x0baca4
0baca0  jmpa cc_UC,0x0bae3c
0baca4  LAB_0baca4: movb RL1,0x47d
0baca8  jmpr cc_EQ,0x0bacda
0bacaa  mov r12,0xe670
0bacae  cmp r12,#0x8000
0bacb2  jmpr cc_NC,0x0bacb8
0bacb4  jb 0xfdbe.0x5,0x0bacbe
0bacb8  LAB_0bacb8: movb RL6,0xc92a
0bacbc  jmpr cc_EQ,0x0bacda
0bacbe  LAB_0bacbe: mov r8,#0x8000
0bacc2  mov 0xd37e,r8
0bacc6  jb 0xfdbe.0x5,0x0bacd0
0bacca  addb 0xc92a,0xff1e
0bacce  jmpr cc_UC,0x0bace2
0bacd0  LAB_0bacd0: movb RL6,0x307
0bacd4  movb 0xc92a,RL6
0bacd8  jmpr cc_UC,0x0bace2
0bacda  LAB_0bacda: mov r8,0xe670
0bacde  mov 0xd37e,r8
0bace2  LAB_0bace2: mov r12,0xd37e
0bace6  mov r13,0xcfd8
0bacea  calls 0x0a4b7c
0bacee  mov r13,r4
0bacf0  mov r12,0xe55c
0bacf4  calls 0x0a4b7c
0bacf8  mov r8,r4
0bacfa  mov r12,0xe508
0bacfe  shr r12,#0x1
0bad00  mov r13,r8
0bad02  calls 0x0a4504
0bad06  mov 0xd37c,r4
0bad0a  cmp r4,#0x8000
0bad0e  jmpr cc_NC,0x0bad16
0bad10  mov r8,0xd37c
0bad14  jmpr cc_UC,0x0bad1a
0bad16  LAB_0bad16: mov r8,#0x8000
0bad1a  LAB_0bad1a: mov 0xd37a,r8
0bad1e  jb 0xfd72.0x8,0x0bad26
0bad22  jnb 0xfd72.0x1,0x0bad2a
0bad26  LAB_0bad26: mov r8,#0x0
0bad28  jmpr cc_UC,0x0bad52
0bad2a  LAB_0bad2a: jnb 0xfd70.0xa,0x0bad34
0bad2e  mov r8,0x58a
0bad32  jmpr cc_UC,0x0bad38
0bad34  LAB_0bad34: mov r8,0x588
0bad38  LAB_0bad38: jnb 0xfd4e.0x2,0x0bad48
0bad3c  cmp r8,0x58c
0bad40  jmpr cc_ULE,0x0bad52
0bad42  mov r8,0x58c
0bad46  jmpr cc_UC,0x0bad52
0bad48  LAB_0bad48: cmp r8,0x588
0bad4c  jmpr cc_ULE,0x0bad52
0bad4e  mov r8,0x588
0bad52  LAB_0bad52: mov r12,0xe766
0bad56  mov r13,r8
0bad58  calls 0x0a4eb2
0bad5c  mov r8,r4
0bad5e  cmp r8,0xd37a
0bad62  jmpr cc_ULE,0x0bad78
0bad64  movb RL6,0xc929
0bad68  cmpb RL6,0x155
0bad6c  jmpr cc_NC,0x0bad74
0bad6e  subb 0xc929,0xff1e
0bad72  jmpr cc_UC,0x0bad88
0bad74  LAB_0bad74: bset 0xfd4c.0x0
0bad76  jmpr cc_UC,0x0bad88
0bad78  LAB_0bad78: movb 0xc929,0xff1c
0bad7c  mov r8,0xd37a
0bad80  cmp r8,0xe766
0bad84  jmpr cc_C,0x0bad88
0bad86  bclr 0xfd4c.0x0
0bad88  LAB_0bad88: movb RL6,0x4d2
0bad8c  jmpr cc_NE,0x0bad9c
0bad8e  jb 0xfd6c.0xd,0x0bad94
0bad92  jmpr cc_UC,0x0bad9c
0bad94  LAB_0bad94: jnb 0xfd4c.0x0,0x0bad9c
0bad98  bset 0xff10.0x6
0bad9a  jmpr cc_UC,0x0bad9e
0bad9c  LAB_0bad9c: bclr 0xff10.0x6
0bad9e  LAB_0bad9e: bmov 0xfd4a.0xf,0xff10.0x6
0bada2  jmpr cc_NN,0x0badfc
0bada4  mov r12,#0x9ac8
0bada8  mov r13,0xd37a
0badac  calls 0x0a3524
0badb0  movb RL6,RL4
0badb2  mov r8,0xe73a
0badb6  cmp r8,0x562
0badba  jmpr cc_UGT,0x0bae02
0badbc  mov r12,r8
0badbe  mov r13,0x562
0badc2  calls 0x0a44e6
0badc6  movbz r8,RL4
0badc8  mov r12,#0x9ad8
0badcc  movbz r13,0xd6df
0badd0  calls 0x0a349a
0badd4  movbz r12,RL4
0badd6  mov r13,r8
0badd8  calls 0x0a4ad0
0baddc  movbz r8,RL4
0badde  shl r8,#0x8
0bade0  mov r12,#0x9ad0
0bade4  mov r13,0xd37a
0bade8  calls 0x0a3524
0badec  movbz r13,RL4
0badee  movbz r12,RL6
0badf0  mov r14,r8
0badf2  calls 0x0a438a
0badf6  movb 0xc928,RL4
0badfa  jmpr cc_UC,0x0bae2c
0badfc  LAB_0badfc: movb 0xc927,0xff1e
0bae00  jmpr cc_UC,0x0bae3c
0bae02  LAB_0bae02: mov r12,#0x9ad8
0bae06  movbz r13,0xd6df
0bae0a  calls 0x0a349a
0bae0e  movbz r8,RL4
0bae10  shl r8,#0x8
0bae12  mov r12,#0x9ad0
0bae16  mov r13,0xd37a
0bae1a  calls 0x0a3524
0bae1e  movbz r13,RL4
0bae20  movbz r12,RL6
0bae22  mov r14,r8
0bae24  calls 0x0a438a
0bae28  movb 0xc928,RL4
0bae2c  LAB_0bae2c: movbz r12,0xc919
0bae30  movbz r13,0xc928
0bae34  calls 0x0a4e94
0bae38  movb 0xc927,RL4
0bae3c  LAB_0bae3c: mov r6,[r0+]
0bae3e  mov r8,[r0+]
0bae40  rets
*/
