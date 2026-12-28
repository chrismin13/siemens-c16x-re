// tq_ign_path_filter @ 0d1ed4  (584 bytes)

/* E58E ~ E588 (c_ignpath_blend 0x705C8 = 65535); E594 = 2nd-order low-pass; E590 = E594 + (E55E -
   E594)*E5A4/65536. E5A4 ramps to 1 in normal driving (no spark shaping), to 0 in idle CL, flare,
   fuel cut, or active reserve (FD24.13 when 0x704D1 = 1) */

void tq_ign_path_filter(void)

{
  short sVar1;
  undefined2 uVar2;
  ushort uVar3;
  short sVar4;
  int iVar5;
  undefined4 uVar6;
  
  if ((((((c_ignpath_force_filt == '\0') && ((v_tq_flags2 & 0x4000) == 0)) &&
        (((v_eng_flags & 0x10) == 0 || (c_ignpath_ef10_filt == '\0')))) &&
       ((v_eng_flags & 0x20) == 0)) &&
      (((v_drv_flags & 0x2000) != 0 || (v_vehicle_speed <= c_ignpath_kmh_max)))) &&
     (((((v_drv_flags & 0x2000) != 0 && (c_ignpath_flare_engaged == '\0')) ||
       ((v_drv_flags2 & 1) == 0)) &&
      (((v_cam_mode_sel_c955 == '\0' || (v_cam_mode_sel_c955 == '\x02')) &&
       ((c_ignpath_reserve_retard == '\0' ||
        (((DAT_00fd24 & 0x2000) == 0 && ((v_idle_cl_flags & 4) == 0)))))))))) {
    if ((v_eng_flags & 0x10) == 0) {
      v_tq_flags = v_tq_flags & 0xfffd;
    }
  }
  else {
    v_tq_flags = v_tq_flags | 2;
  }
  DAT_00e5a8 = DAT_00e5a6;
  DAT_00e5a6 = v_tq_ind_req_b;
  uVar2 = lib_sub_sat_s16(v_tq_target,v_tq_loss);
  v_tq_target_ind = lib_s16_max0(uVar2);
  uVar2 = lib_sub_u16_s16_sat_s16(v_tq_ind_req,v_tq_target_ind);
  uVar2 = lib_mul_s16_u16_shr16(uVar2,c_ignpath_blend);
  uVar2 = lib_add_sat_s16(uVar2,v_tq_target_ind);
  v_tq_ind_req_b = lib_s16_max0(uVar2);
  iVar5 = (int)c_ignpath_lp_b0 * (int)v_tq_ind_req_b + (int)c_ignpath_lp_b1 * (int)DAT_00e5a6 +
          (int)c_ignpath_lp_b2 * (int)DAT_00e5a8;
  iVar5 = lib_shr_s32((short)iVar5,(short)((uint)iVar5 >> 0x10),6);
  iVar5 = (iVar5 - (int)c_ignpath_lp_a1 * (int)(short)v_tq_req_lp) -
          (int)c_ignpath_lp_a2 * (int)DAT_00e5aa;
  uVar6 = lib_shr_s32((short)iVar5,(short)((uint)iVar5 >> 0x10),0xe);
  sVar4 = (short)((uint)uVar6 >> 0x10);
  uVar3 = (ushort)uVar6;
  DAT_00e5aa = v_tq_req_lp;
  sVar1 = sVar4 - (ushort)(uVar3 < 0x7fff);
  if (sVar1 == 0 && uVar3 == 0x7fff || sVar4 < (short)(ushort)(uVar3 < 0x7fff)) {
    v_tq_req_lp = uVar3;
    if ((short)uVar3 < 1) {
      v_tq_req_lp = 0;
    }
  }
  else {
    v_tq_req_lp = 0x7fff;
  }
  if (((v_eng_flags & 2) == 0) &&
     ((c_ignpath_start_segs <= v_segs_since_start || (v_pedal_pos != '\0')))) {
    if ((v_tq_flags & 2) == 0) {
      v_tq_ign_blend = lib_add_sat_u16(v_tq_ign_blend,c_ignpath_blend_up);
      if (v_tq_ign_blend == -1) {
        v_tq_ign_blend = -1;
      }
      goto LAB_0d20ae;
    }
    if ((((v_drv_flags & 0x2000) == 0) || (c_ignpath_flare_engaged != '\0')) &&
       ((v_drv_flags2 & 1) != 0)) {
      v_tq_ign_blend = lib_sub_sat_u16(v_tq_ign_blend,c_ignpath_blend_dn_flare,sVar1);
    }
    else if ((v_eng_flags & 4) == 0) {
      v_tq_ign_blend = lib_sub_sat_u16(v_tq_ign_blend,c_ignpath_blend_dn,sVar1);
    }
    else {
      v_tq_ign_blend = lib_sub_sat_u16(v_tq_ign_blend,c_ignpath_blend_dn_idle,sVar1);
    }
    if (v_tq_ign_blend != 0) goto LAB_0d20ae;
  }
  v_tq_ign_blend = 0;
LAB_0d20ae:
  if ((c_ignpath_no_lp == '\0') && ((v_trans_mode != '\x02' || ((DAT_00fd2e & 0x2000) == 0)))) {
    uVar2 = lib_sub_sat_s16(v_tq_act,v_tq_req_lp);
    uVar2 = lib_mul_s16_u16_shr16(uVar2,v_tq_ign_blend);
    uVar2 = lib_add_sat_s16(uVar2,v_tq_req_lp);
    v_tq_req_ign_in = lib_s16_max0(uVar2);
  }
  else {
    uVar2 = lib_sub_sat_s16(v_tq_act,v_tq_ind_req);
    uVar2 = lib_mul_s16_u16_shr16(uVar2,v_tq_ign_blend);
    uVar2 = lib_add_sat_s16(uVar2,v_tq_ind_req);
    v_tq_req_ign_in = lib_s16_max0(uVar2);
  }
  return;
}


/* ---- disassembly ----
0d1ed4  mov [-r0],r9
0d1ed6  mov [-r0],r8
0d1ed8  movb RL1,0x4ce
0d1edc  jmpr cc_NE,0x0d1f24
0d1ede  jb 0xfd6e.0xe,0x0d1f24
0d1ee2  jnb 0xfdbe.0x4,0x0d1eec
0d1ee6  movb RL2,0x4d0
0d1eea  jmpr cc_NE,0x0d1f24
0d1eec  LAB_0d1eec: jb 0xfdbe.0x5,0x0d1f24
0d1ef0  jb 0xfd40.0xd,0x0d1efe
0d1ef4  movb RL1,0xcbc6
0d1ef8  cmpb RL1,0x44b
0d1efc  jmpr cc_UGT,0x0d1f24
0d1efe  LAB_0d1efe: jnb 0xfd40.0xd,0x0d1f08
0d1f02  movb RL1,0x4cf
0d1f06  jmpr cc_EQ,0x0d1f0c
0d1f08  LAB_0d1f08: jb 0xfd42.0x0,0x0d1f24
0d1f0c  LAB_0d1f0c: movb RL1,0xc955
0d1f10  jmpr cc_EQ,0x0d1f16
0d1f12  cmpb RL1,#0x2
0d1f14  jmpr cc_NE,0x0d1f24
0d1f16  LAB_0d1f16: movb RL1,0x4d1
0d1f1a  jmpr cc_EQ,0x0d1f28
0d1f1c  jb 0xfd24.0xd,0x0d1f24
0d1f20  jnb 0xfd4e.0x2,0x0d1f28
0d1f24  LAB_0d1f24: bset 0xfd70.0x1
0d1f26  jmpr cc_UC,0x0d1f2e
0d1f28  LAB_0d1f28: jb 0xfdbe.0x4,0x0d1f2e
0d1f2c  bclr 0xfd70.0x1
0d1f2e  LAB_0d1f2e: mov r8,0xe5a6
0d1f32  mov 0xe5a8,r8
0d1f36  mov r9,0xe58e
0d1f3a  mov 0xe5a6,r9
0d1f3e  mov r12,0xe4e6
0d1f42  mov r13,0xe646
0d1f46  calls 0x0a4e2a
0d1f4a  mov r12,r4
0d1f4c  calls 0x0a4ca2
0d1f50  mov 0xe592,r4
0d1f54  mov r12,0xe588
0d1f58  mov r13,r4
0d1f5a  calls 0x0a4e4a
0d1f5e  mov r12,r4
0d1f60  mov r13,0x5c8
0d1f64  calls 0x0a4a42
0d1f68  mov r12,r4
0d1f6a  mov r13,0xe592
0d1f6e  calls 0x0a4270
0d1f72  mov r12,r4
0d1f74  calls 0x0a4ca2
0d1f78  mov 0xe58e,r4
0d1f7c  mov r8,0x90c
0d1f80  mul r8,r4
0d1f82  mov r9,0xfe0c
0d1f86  mov r8,0xfe0e
0d1f8a  mov r12,0x90e
0d1f8e  mov r14,0xe5a6
0d1f92  mul r12,r14
0d1f94  mov r13,0xfe0c
0d1f98  mov r12,0xfe0e
0d1f9c  add r8,r12
0d1f9e  addc r9,r13
0d1fa0  mov r15,0x910
0d1fa4  mov r2,0xe5a8
0d1fa8  mul r15,r2
0d1faa  mov r1,0xfe0c
0d1fae  mov r15,0xfe0e
0d1fb2  add r8,r15
0d1fb4  addc r9,r1
0d1fb6  mov r12,r8
0d1fb8  mov r13,r9
0d1fba  mov r14,#0x6
0d1fbc  calls 0x0a4cbc
0d1fc0  mov r8,r4
0d1fc2  mov r9,r5
0d1fc4  mov r12,0x908
0d1fc8  mov r14,0xe594
0d1fcc  mul r12,r14
0d1fce  mov r13,0xfe0c
0d1fd2  mov r12,0xfe0e
0d1fd6  sub r8,r12
0d1fd8  subc r9,r13
0d1fda  mov r15,0x90a
0d1fde  mov r2,0xe5aa
0d1fe2  mul r15,r2
0d1fe4  mov r1,0xfe0c
0d1fe8  mov r15,0xfe0e
0d1fec  sub r8,r15
0d1fee  subc r9,r1
0d1ff0  mov r12,r8
0d1ff2  mov r13,r9
0d1ff4  mov r14,#0xe
0d1ff6  calls 0x0a4cbc
0d1ffa  mov r8,r4
0d1ffc  mov r9,r5
0d1ffe  mov r12,0xe594
0d2002  mov 0xe5aa,r12
0d2006  mov r13,r8
0d2008  mov r14,r9
0d200a  sub r13,#0x7fff
0d200e  subc r14,#0x0
0d2010  jmpr cc_SLE,0x0d201c
0d2012  mov r8,#0x7fff
0d2016  mov 0xe594,r8
0d201a  jmpr cc_UC,0x0d2028
0d201c  LAB_0d201c: cmp r8,#0x0
0d201e  jmpr cc_SLE,0x0d2022
0d2020  jmpr cc_UC,0x0d2024
0d2022  LAB_0d2022: mov r8,#0x0
0d2024  LAB_0d2024: mov 0xe594,r8
0d2028  LAB_0d2028: jb 0xfdbe.0x1,0x0d208e
0d202c  mov r8,0xe73a
0d2030  cmp r8,0x55a
0d2034  jmpr cc_NC,0x0d203c
0d2036  movb RL1,0xcb35
0d203a  jmpr cc_EQ,0x0d208e
0d203c  LAB_0d203c: jnb 0xfd70.0x1,0x0d2094
0d2040  jnb 0xfd40.0xd,0x0d204a
0d2044  movb RL1,0x4cf
0d2048  jmpr cc_EQ,0x0d2060
0d204a  LAB_0d204a: jnb 0xfd42.0x0,0x0d2060
0d204e  mov r12,0xe5a4
0d2052  mov r13,0x596
0d2056  calls 0x0a4eb2
0d205a  mov 0xe5a4,r4
0d205e  jmpr cc_UC,0x0d2086
0d2060  LAB_0d2060: jnb 0xfdbe.0x2,0x0d2076
0d2064  mov r12,0xe5a4
0d2068  mov r13,0x598
0d206c  calls 0x0a4eb2
0d2070  mov 0xe5a4,r4
0d2074  jmpr cc_UC,0x0d2086
0d2076  LAB_0d2076: mov r12,0xe5a4
0d207a  mov r13,0x594
0d207e  calls 0x0a4eb2
0d2082  mov 0xe5a4,r4
0d2086  LAB_0d2086: mov r8,0xe5a4
0d208a  cmp r8,#0x0
0d208c  jmpr cc_UGT,0x0d20ae
0d208e  LAB_0d208e: mov 0xe5a4,0xff1c
0d2092  jmpr cc_UC,0x0d20ae
0d2094  LAB_0d2094: mov r12,0xe5a4
0d2098  mov r13,0x59a
0d209c  calls 0x0a42e6
0d20a0  mov 0xe5a4,r4
0d20a4  cmp r4,#0xffff
0d20a8  jmpr cc_C,0x0d20ae
0d20aa  mov 0xe5a4,0xff1e
0d20ae  LAB_0d20ae: movb RL1,0x4df
0d20b2  jmpr cc_NE,0x0d20c0
0d20b4  movb RL2,0xcbba
0d20b8  cmpb RL2,#0x2
0d20ba  jmpr cc_NE,0x0d20ec
0d20bc  jnb 0xfd2e.0xd,0x0d20ec
0d20c0  LAB_0d20c0: mov r12,0xe55e
0d20c4  mov r13,0xe588
0d20c8  calls 0x0a4e2a
0d20cc  mov r12,r4
0d20ce  mov r13,0xe5a4
0d20d2  calls 0x0a4a42
0d20d6  mov r12,r4
0d20d8  mov r13,0xe588
0d20dc  calls 0x0a4270
0d20e0  mov r12,r4
0d20e2  calls 0x0a4ca2
0d20e6  mov 0xe590,r4
0d20ea  jmpr cc_UC,0x0d2116
0d20ec  LAB_0d20ec: mov r12,0xe55e
0d20f0  mov r13,0xe594
0d20f4  calls 0x0a4e2a
0d20f8  mov r12,r4
0d20fa  mov r13,0xe5a4
0d20fe  calls 0x0a4a42
0d2102  mov r12,r4
0d2104  mov r13,0xe594
0d2108  calls 0x0a4270
0d210c  mov r12,r4
0d210e  calls 0x0a4ca2
0d2112  mov 0xe590,r4
0d2116  LAB_0d2116: mov r8,[r0+]
0d2118  mov r9,[r0+]
0d211a  rets
*/
