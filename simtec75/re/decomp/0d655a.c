// fuel_after_start_enrich @ 0d655a  (816 bytes)

/* per segment (from 0d5d02): after-start 0xE6EA, full-load ramp 0xE6FC, cat-heating lean 0xE6EC,
   warm-up 0xE6EE, injector pressure corr 0xE700, skipped-injection film terms 0xF6C4..CA */

void fuel_after_start_enrich(void)

{
  byte bVar1;
  ushort uVar2;
  undefined2 uVar3;
  undefined4 uVar4;
  
  if ((v_eng_flags2 & 2) != 0) {
    if ((v_start_gear_flags & 2) == 0) {
      lib_axis_set_a_u16(0x11f8,0x1c,v_segs_since_start);
      lib_axis_set_b_u8(0xc42,0x1c,v_start_coolant_ase);
      bVar1 = lib_split2d_u8((short)&m_afterstart_decay,0x1c);
    }
    else {
      lib_axis_set_a_u16(0x11ea,0x1c,v_segs_since_start);
      bVar1 = lib_split1d_u8((short)&m_afterstart_decay_restart,0x1c);
    }
    if (v_segs_since_start != -1) {
      v_segs_since_start = v_segs_since_start + 1;
    }
    if (bVar1 == 0) {
      v_eng_flags2 = v_eng_flags2 & 0xfffd;
      v_ase_enrich = 0;
      v_start_gear_flags = v_start_gear_flags & 0xfffd;
      v_eng_flags3 = v_eng_flags3 & 0xbfff;
    }
    else {
      v_ase_enrich = (ushort)v_after_start_enrich0 * (ushort)bVar1 >> 2;
      if ((v_start_gear_flags & 2) == 0) {
        uVar2 = lib_map2d_u8_x16y8(0xa63a,v_cam_in_velocity + -0x8000,v_cam_in_pos_filt);
        uVar3 = lib_mul_u16_u8_shr8(v_ase_enrich,DAT_00cbe2);
        v_ase_enrich = lib_mul_u16_shr8_sat(uVar3,(uVar2 & 0xff) << 2);
      }
      if ((v_mon_faults_b & 0x100) != 0) {
        uVar3 = lib_mul_s16_u16_sat(v_start_enrich_fac - 0x80,c_start_adapt_k_astart);
        uVar4 = lib_mul_s16_u16_s32(uVar3,v_ase_enrich);
        uVar4 = lib_shr_s32((short)uVar4,(short)((uint)uVar4 >> 0x10),0xd);
        uVar4 = lib_add_sat_s32(v_ase_enrich,0,(short)uVar4,(short)((uint)uVar4 >> 0x10));
        v_ase_enrich = lib_s32_to_u16_sat((short)uVar4,(short)((uint)uVar4 >> 0x10));
      }
      if (0x3f80 < v_ase_enrich) {
        v_ase_enrich = 0x3f80;
      }
    }
  }
  if ((v_eng_flags2 & 0x400) == 0) {
    v_fullload_enrich = 0;
    uVar2 = v_fullload_enrich;
  }
  else {
    lib_axis_set_a_u16((short)&DAT_071178,0x1c,v_rpm);
    v_fullload_enrich = lib_add_sat_u16(v_fullload_enrich,c_fullload_enrich_step);
    uVar2 = lib_split1d_u8((short)&m_fuel_fullload_enrich_data,0x1c);
    uVar2 = (uVar2 & 0xff) * 0x10;
    if (v_fullload_enrich < uVar2) {
      uVar2 = v_fullload_enrich;
    }
  }
  v_fullload_enrich = uVar2;
  if (((v_start_gear_flags & 0x1000) != 0) && ((v_eng_flags2 & 0x400) == 0)) {
    if ((v_eng_flags & 4) == 0) {
      lib_axis_set_a_u8(0xc5d,0x1c,v_rpm32);
      lib_axis_set_b_u8(0xc64,0x1c,v_air_charge_pred._1_1_);
      bVar1 = lib_split2d_u8((short)&m_catstart_lean_pl,0x1c);
    }
    else {
      lib_axis_set_a_u8(0xc6b,0x1c,v_rpm32);
      lib_axis_set_b_u8(0xc72,0x1c,v_air_charge_pred._1_1_);
      bVar1 = lib_split2d_u8((short)&m_catstart_lean_idle,0x1c);
    }
    if ((v_tq_ctrl_flags & 0x800) == 0) {
      v_catstart_lean_ofs =
           lib_mul_s16_u8_shr8((ushort)bVar1 * 0x20 + -0x1000,v_catstart_lean_weight);
      goto LAB_0d673c;
    }
  }
  v_catstart_lean_ofs = 0;
LAB_0d673c:
  if ((v_eng_flags2 & 0x200) == 0) {
    DAT_00e6ee = 0;
  }
  else {
    lib_axis_set_a_u8(0xc30,0x1c,v_rpm32);
    lib_axis_set_b_u8(0xc39,0x1c,v_air_charge_pred._1_1_);
    uVar2 = lib_split2d_u8((short)&m_warmup_enrich,0x1c);
    uVar2 = (uVar2 & 0xff) * (ushort)DAT_00cbe4 >> 3;
    uVar3 = lib_mul_s16_u16_sat(v_start_enrich_fac - 0x80,c_start_adapt_k_warmup);
    uVar4 = lib_mul_s16_u16_s32(uVar3,uVar2);
    uVar4 = lib_shr_s32((short)uVar4,(short)((uint)uVar4 >> 0x10),0xd);
    uVar4 = lib_add_sat_s32(uVar2,0,(short)uVar4,(short)((uint)uVar4 >> 0x10));
    uVar4 = lib_add_sat_s32((short)uVar4,(short)((uint)uVar4 >> 0x10),0x1000,0);
    DAT_00e6ee = lib_s32_to_u16_sat((short)uVar4,(short)((uint)uVar4 >> 0x10));
  }
  v_baro_minus_map = lib_sub_sat_u16(v_air_p_amb,v_air_p_man);
  lib_axis_set_a_u16(0x123e,0x1c,v_baro_minus_map);
  v_inj_dp_corr = lib_split1d_u16((short)&m_inj_dp_corr,0x1c);
  lib_axis_idx_a_u8(0xc4d,0x1c,v_rpm32);
  v_film_skip_step = lib_split1d_step_u16((short)&m_wf_skip_climb_data,0x1c);
  v_film_decay_step = lib_split1d_step_u16((short)&m_wf_resume_decay_data,0x1c);
  if ((v_tq_interv_flags & 2) == 0) {
    if (DAT_00cbe7 != '\0') {
      DAT_00cbe7 = DAT_00cbe7 + -1;
    }
  }
  else {
    DAT_00cbe7 = c_wf_skip_hold_after_tq;
  }
  if (DAT_00cbe7 == '\0') {
    v_film_skip_loss = lib_mul_u16_shrn_sat(v_fuel_base,v_film_skip_fac,0xe);
    v_film_resume_add = lib_mul_u16_shrn_sat(v_fuel_base,v_film_resume_fac,0xe);
  }
  else {
    v_film_skip_loss = 0;
    v_film_resume_add = 0;
  }
  if (((v_eng_flags & 2) == 0) && (DAT_00cbe0 != -1)) {
    DAT_00cbe0 = DAT_00cbe0 + '\x01';
  }
  return;
}


/* ---- disassembly ----
0d655a  mov [-r0],r6
0d655c  jb 0xfdc2.0x1,0x0d6564
0d6560  jmpa cc_UC,0x0d6670
0d6564  LAB_0d6564: jb 0xfdc4.0x1,0x0d6598
0d6568  mov r12,#0x11f8
0d656c  mov r13,#0x1c
0d6570  mov r14,0xe73a
0d6574  calls 0x0a30b6
0d6578  mov r12,#0xc42
0d657c  mov r13,#0x1c
0d6580  movbz r14,0xcbe5
0d6584  calls 0x0a3058
0d6588  mov r12,#0x3509
0d658c  mov r13,#0x1c
0d6590  calls 0x0a31d8
0d6594  movb RL6,RL4
0d6596  jmpr cc_UC,0x0d65b6
0d6598  LAB_0d6598: mov r12,#0x11ea
0d659c  mov r13,#0x1c
0d65a0  mov r14,0xe73a
0d65a4  calls 0x0a30b6
0d65a8  mov r12,#0x35a5
0d65ac  mov r13,#0x1c
0d65b0  calls 0x0a3168
0d65b4  movb RL6,RL4
0d65b6  LAB_0d65b6: mov r12,0xe73a
0d65ba  cmp r12,#0xffff
0d65be  jmpr cc_EQ,0x0d65c4
0d65c0  sub 0xe73a,0xff1e
0d65c4  LAB_0d65c4: cmpb RL6,#0x0
0d65c6  jmpr cc_NE,0x0d65d6
0d65c8  bclr 0xfdc2.0x1
0d65ca  mov 0xe6ea,0xff1c
0d65ce  bclr 0xfdc4.0x1
0d65d0  bclr 0xfd7e.0xe
0d65d2  jmpa cc_UC,0x0d6670
0d65d6  LAB_0d65d6: movbz r12,0xcbe1
0d65da  movbz r6,RL6
0d65dc  mul r12,r6
0d65de  mov r6,0xfe0e
0d65e2  shr r6,#0x2
0d65e4  mov 0xe6ea,r6
0d65e8  jb 0xfdc4.0x1,0x0d661c
0d65ec  mov r12,#0xa63a
0d65f0  mov r13,0xd500
0d65f4  add r13,#0x8000
0d65f8  movbz r14,0xd41e
0d65fc  calls 0x0a390e
0d6600  movbz r6,RL4
0d6602  shl r6,#0x2
0d6604  mov r12,0xe6ea
0d6608  movbz r13,0xcbe2
0d660c  calls 0x0a4b1a
0d6610  mov r12,r4
0d6612  mov r13,r6
0d6614  calls 0x0a4b02
0d6618  mov 0xe6ea,r4
0d661c  LAB_0d661c: jnb 0xfd22.0x8,0x0d665e
0d6620  movbz r12,0xc1cc
0d6624  sub r12,#0x80
0d6628  movbz r13,0x198
0d662c  calls 0x0a49da
0d6630  mov r12,r4
0d6632  mov r13,0xe6ea
0d6636  calls 0x0a4a96
0d663a  mov r12,r4
0d663c  mov r13,r5
0d663e  mov r14,#0xd
0d6640  calls 0x0a4cbc
0d6644  mov r14,r4
0d6646  mov r15,r5
0d6648  mov r12,0xe6ea
0d664c  mov r13,#0x0
0d664e  calls 0x0a4290
0d6652  mov r12,r4
0d6654  mov r13,r5
0d6656  calls 0x0a4dc6
0d665a  mov 0xe6ea,r4
0d665e  LAB_0d665e: mov r6,0xe6ea
0d6662  cmp r6,#0x3f80
0d6666  jmpr cc_ULE,0x0d6670
0d6668  mov r12,#0x3f80
0d666c  mov 0xe6ea,r12
0d6670  LAB_0d6670: jnb 0xfdc2.0xa,0x0d66b0
0d6674  mov r12,#0x1178
0d6678  mov r13,#0x1c
0d667c  mov r14,0xe15a
0d6680  calls 0x0a30b6
0d6684  mov r12,0xe6fc
0d6688  movbz r13,0x3aa
0d668c  calls 0x0a42e6
0d6690  mov 0xe6fc,r4
0d6694  mov r12,#0x36db
0d6698  mov r13,#0x1c
0d669c  calls 0x0a3168
0d66a0  movbz r12,RL4
0d66a2  shl r12,#0x4
0d66a4  cmp r12,0xe6fc
0d66a8  jmpr cc_UGT,0x0d66b4
0d66aa  mov 0xe6fc,r12
0d66ae  jmpr cc_UC,0x0d66b4
0d66b0  LAB_0d66b0: mov 0xe6fc,0xff1c
0d66b4  LAB_0d66b4: jnb 0xfdc4.0xc,0x0d6738
0d66b8  jb 0xfdc2.0xa,0x0d6738
0d66bc  jnb 0xfdbe.0x2,0x0d66f0
0d66c0  mov r12,#0xc6b
0d66c4  mov r13,#0x1c
0d66c8  movbz r14,0xcada
0d66cc  calls 0x0a3002
0d66d0  mov r12,#0xc72
0d66d4  mov r13,#0x1c
0d66d8  movbz r14,0xd6df
0d66dc  calls 0x0a3058
0d66e0  mov r12,#0x36eb
0d66e4  mov r13,#0x1c
0d66e8  calls 0x0a31d8
0d66ec  movb RL6,RL4
0d66ee  jmpr cc_UC,0x0d671e
0d66f0  LAB_0d66f0: mov r12,#0xc5d
0d66f4  mov r13,#0x1c
0d66f8  movbz r14,0xcada
0d66fc  calls 0x0a3002
0d6700  mov r12,#0xc64
0d6704  mov r13,#0x1c
0d6708  movbz r14,0xd6df
0d670c  calls 0x0a3058
0d6710  mov r12,#0x33f5
0d6714  mov r13,#0x1c
0d6718  calls 0x0a31d8
0d671c  movb RL6,RL4
0d671e  LAB_0d671e: jb 0xfd6c.0xb,0x0d6738
0d6722  movbz r12,RL6
0d6724  shl r12,#0x5
0d6726  sub r12,#0x1000
0d672a  movbz r13,0xcbe3
0d672e  calls 0x0a4970
0d6732  mov 0xe6ec,r4
0d6736  jmpr cc_UC,0x0d673c
0d6738  LAB_0d6738: mov 0xe6ec,0xff1c
0d673c  LAB_0d673c: jnb 0xfdc2.0x9,0x0d67c6
0d6740  mov r12,#0xc30
0d6744  mov r13,#0x1c
0d6748  movbz r14,0xcada
0d674c  calls 0x0a3002
0d6750  mov r12,#0xc39
0d6754  mov r13,#0x1c
0d6758  movbz r14,0xd6df
0d675c  calls 0x0a3058
0d6760  mov r12,#0x3833
0d6764  mov r13,#0x1c
0d6768  calls 0x0a31d8
0d676c  movbz r6,RL4
0d676e  movbz r13,0xcbe4
0d6772  mul r6,r13
0d6774  mov r12,0xfe0e
0d6778  shr r12,#0x3
0d677a  mov r6,r12
0d677c  movbz r12,0xc1cc
0d6780  sub r12,#0x80
0d6784  movbz r13,0x1a7
0d6788  calls 0x0a49da
0d678c  mov r12,r4
0d678e  mov r13,r6
0d6790  calls 0x0a4a96
0d6794  mov r12,r4
0d6796  mov r13,r5
0d6798  mov r14,#0xd
0d679a  calls 0x0a4cbc
0d679e  mov r14,r4
0d67a0  mov r15,r5
0d67a2  mov r12,r6
0d67a4  mov r13,#0x0
0d67a6  calls 0x0a4290
0d67aa  mov r12,r4
0d67ac  mov r13,r5
0d67ae  mov r14,#0x1000
0d67b2  mov r15,#0x0
0d67b4  calls 0x0a4290
0d67b8  mov r12,r4
0d67ba  mov r13,r5
0d67bc  calls 0x0a4dc6
0d67c0  mov 0xe6ee,r4
0d67c4  jmpr cc_UC,0x0d67ca
0d67c6  LAB_0d67c6: mov 0xe6ee,0xff1c
0d67ca  LAB_0d67ca: mov r12,0xd706
0d67ce  mov r13,0xd702
0d67d2  calls 0x0a4eb2
0d67d6  mov 0xe6fe,r4
0d67da  mov r12,#0x123e
0d67de  mov r13,#0x1c
0d67e2  mov r14,r4
0d67e4  calls 0x0a30b6
0d67e8  mov r12,#0x1ee6
0d67ec  mov r13,#0x1c
0d67f0  calls 0x0a31a0
0d67f4  mov 0xe700,r4
0d67f8  mov r12,#0xc4d
0d67fc  mov r13,#0x1c
0d6800  movbz r14,0xcada
0d6804  calls 0x0a33a8
0d6808  mov r12,#0x19a4
0d680c  mov r13,#0x1c
0d6810  calls 0x0a3364
0d6814  mov 0xf6c8,r4
0d6818  mov r12,#0x1994
0d681c  mov r13,#0x1c
0d6820  calls 0x0a3364
0d6824  mov 0xf6ca,r4
0d6828  jnb 0xfd72.0x1,0x0d6836
0d682c  movb RL6,0x156
0d6830  movb 0xcbe7,RL6
0d6834  jmpr cc_UC,0x0d6840
0d6836  LAB_0d6836: movb RL6,0xcbe7
0d683a  jmpr cc_EQ,0x0d6840
0d683c  addb 0xcbe7,0xff1e
0d6840  LAB_0d6840: movb RL6,0xcbe7
0d6844  jmpr cc_NE,0x0d686c
0d6846  mov r12,0xcc74
0d684a  mov r13,0xe6f8
0d684e  mov r14,#0xe
0d6850  calls 0x0a4b52
0d6854  mov 0xf6c4,r4
0d6858  mov r12,0xcc74
0d685c  mov r13,0xe6fa
0d6860  mov r14,#0xe
0d6862  calls 0x0a4b52
0d6866  mov 0xf6c6,r4
0d686a  jmpr cc_UC,0x0d6874
0d686c  LAB_0d686c: mov 0xf6c4,0xff1c
0d6870  mov 0xf6c6,0xff1c
0d6874  LAB_0d6874: jb 0xfdbe.0x1,0x0d6886
0d6878  movb RL6,0xcbe0
0d687c  cmpb RL6,#0xff
0d6880  jmpr cc_NC,0x0d6886
0d6882  subb 0xcbe0,0xff1e
0d6886  LAB_0d6886: mov r6,[r0+]
0d6888  rets
*/
