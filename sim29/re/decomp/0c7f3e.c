// air_manifold_pres_step @ 0c7f3e  (508 bytes)

/* WARNING: Removing unreachable block (ram,0x0c7fa6) */
/* Segment (0c7c3e): implicit trapezoidal integration step updating modelled manifold pressure
   0xD05C and pressure ratio 0xD058=0xD05C/0xD0D6 (twin of Simtec 75 0c5480) */

void air_manifold_pres_step(void)

{
  ushort uVar1;
  ushort uVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  short sVar5;
  ushort uVar6;
  short sVar7;
  undefined2 uVar8;
  undefined2 uVar9;
  undefined2 uVar10;
  ushort uVar11;
  
  uVar3 = v_air_area_eff;
  uVar8 = v_air_thr_temp_fac;
  uVar3 = lib_mul_u16_shr16(uVar3,uVar8);
  DAT_00d076 = uVar3;
  uVar8 = v_air_psi_intercept;
  uVar4 = lib_mul_u16_shrn_sat_b(uVar3,uVar8,0xb);
  uVar3 = DAT_00d076;
  uVar8 = v_air_psi_slope;
  uVar3 = lib_mul_u16_shrn_sat_b(uVar3,uVar8,0xb);
  uVar8 = v_air_ve_slope;
  sVar5 = lib_add3_sat_u16(uVar3,0,uVar8);
  DAT_00d066 = sVar5;
  uVar3 = DAT_00d0c6;
  uVar8 = v_air_manif_vol_fac;
  uVar6 = lib_mul_u16_shrn_sat_b(uVar3,uVar8,0xb);
  DAT_00d074 = uVar6;
  uVar6 = uVar6 >> 1;
  sVar5 = sVar5 + 1;
  if (sVar5 == 0) {
    uVar3 = DAT_00d076;
    uVar8 = v_air_psi_slope;
    uVar8 = lib_mul_u16_shr16(uVar3,uVar8);
    uVar11 = v_air_ve_slope;
    uVar4 = lib_add3_sat_u16(uVar8,0,uVar11 >> 5);
    uVar3 = DAT_00d076;
    uVar8 = v_air_psi_intercept;
    uVar3 = lib_mul_u16_shr16(uVar3,uVar8);
    uVar8 = v_air_p_upstream;
    uVar3 = lib_mul_u16_shrn_sat_b(uVar8,uVar3,0xe);
    uVar8 = DAT_00c990;
    uVar11 = v_air_ve_offset;
    uVar9 = lib_add3_sat_u16(uVar8,uVar3,uVar11 >> 8);
    sVar5 = lib_mul_u16_shrn_sat_b(uVar6,uVar4,0xd);
    uVar10 = lib_muldiv_u16_rnd_sat(uVar9,uVar6 << 1,sVar5 + 0x200);
    uVar8 = v_air_map_dpdt;
    uVar3 = DAT_00d0c6;
    uVar3 = lib_mul_s16_u16_shrn_sat(uVar8,uVar3,0xe);
    uVar8 = v_air_map_model;
    uVar8 = lib_add_u16_s16_sat_s16(uVar8,uVar3);
    uVar8 = lib_muldiv_u16_s16_u16_rnd_sat(0x200,uVar8,sVar5 + 0x200);
    uVar6 = lib_add_u16_s16_sat_u16(uVar10,uVar8);
    uVar8 = v_air_p_upstream;
    uVar11 = lib_mul_u16_shr16(DAT_0f1d4e,uVar8);
    if ((uVar11 < uVar6) && (uVar11 = v_eng_state_flags, (uVar11 & 0x200) == 0)) {
      uVar6 = lib_muldiv_u16_rnd_sat(uVar9,0x4001,uVar4);
    }
  }
  else {
    uVar8 = v_air_p_upstream;
    uVar8 = lib_mul_u16_shrn_sat_b(uVar4,uVar8,0xf);
    uVar11 = DAT_00c990;
    uVar1 = v_air_ve_offset;
    uVar4 = lib_add3_sat_u16(uVar11 >> 0xc,uVar8,uVar1 >> 4);
    DAT_00d068 = uVar4;
    sVar7 = lib_mul_u16_shr16(uVar6,sVar5);
    uVar6 = lib_muldiv_u16_rnd_sat(uVar4,uVar6,sVar7 + 0x800);
    uVar8 = v_air_map_dpdt;
    uVar3 = DAT_00d0c6;
    uVar3 = lib_mul_s16_u16_shrn_sat(uVar8,uVar3,0xe);
    uVar8 = v_air_map_model;
    uVar8 = lib_add_u16_s16_sat_s16(uVar8,uVar3);
    uVar8 = lib_muldiv_u16_s16_u16_rnd_sat(0x801,uVar8,sVar7 + 0x800);
    uVar6 = lib_add_u16_s16_sat_u16(uVar6 >> 1,uVar8);
    uVar8 = v_air_p_upstream;
    uVar11 = lib_mul_u16_shr16(DAT_0f1d4e,uVar8);
    if ((uVar11 < uVar6) && (uVar11 = v_eng_state_flags, (uVar11 & 0x200) == 0)) {
      uVar6 = lib_div_shl16_rnd_sat(uVar4,sVar5);
      uVar6 = uVar6 >> 1;
    }
  }
  uVar8 = DAT_00d06c;
  uVar11 = lib_sub_sat_u16(uVar8,DAT_0f1d54);
  if (uVar6 < uVar11) {
    uVar1 = DAT_00d06e;
    uVar2 = DAT_00d06e;
    uVar11 = uVar6;
    if (uVar6 == uVar2 || uVar6 < uVar1) {
      uVar11 = DAT_00d06e;
    }
  }
  v_air_map_model = uVar11;
  uVar8 = v_air_map_model;
  uVar3 = v_air_p_upstream;
  uVar8 = lib_div_shl16_rnd_sat(uVar8,uVar3);
  v_air_pratio = uVar8;
  return;
}


/* ---- disassembly ----
0c7f3e  mov [-r0],r9
0c7f40  mov [-r0],r8
0c7f42  mov [-r0],r7
0c7f44  mov [-r0],r6
0c7f46  mov r12,0xd07c
0c7f4a  mov r13,0xd04e
0c7f4e  calls 0x098c20
0c7f52  mov 0xd076,r4
0c7f56  mov r12,r4
0c7f58  mov r13,0xd054
0c7f5c  mov r14,#0xb
0c7f5e  calls 0x098e68
0c7f62  mov r6,r4
0c7f64  mov r8,#0x0
0c7f66  mov r12,0xd076
0c7f6a  mov r13,0xd056
0c7f6e  mov r14,#0xb
0c7f70  calls 0x098e68
0c7f74  mov r12,r4
0c7f76  mov r13,r8
0c7f78  mov r14,0xd0a6
0c7f7c  calls 0x09852c
0c7f80  mov r9,r4
0c7f82  mov 0xd066,r9
0c7f86  mov r12,0xd0c6
0c7f8a  mov r13,0xd070
0c7f8e  mov r14,#0xb
0c7f90  calls 0x098e68
0c7f94  mov 0xd074,r4
0c7f98  mov r8,r4
0c7f9a  shr r8,#0x1
0c7f9c  add r9,#0x1
0c7f9e  cmp r9,#0x0
0c7fa0  jmpr cc_EQ,0x0c803e
0c7fa2  cmp r6,#0xffff
0c7fa6  jmpr cc_UGT,0x0c803e
0c7fa8  mov r12,r6
0c7faa  mov r13,0xd0d6
0c7fae  mov r14,#0xf
0c7fb0  calls 0x098e68
0c7fb4  mov r6,r4
0c7fb6  mov r12,0xc990
0c7fba  shr r12,#0xc
0c7fbc  mov r13,r6
0c7fbe  mov r14,0xd0a4
0c7fc2  shr r14,#0x4
0c7fc4  calls 0x09852c
0c7fc8  mov r7,r4
0c7fca  mov 0xd068,r7
0c7fce  mov r12,r8
0c7fd0  mov r13,r9
0c7fd2  calls 0x098c20
0c7fd6  mov r6,r4
0c7fd8  add r6,#0x800
0c7fdc  mov r12,r7
0c7fde  mov r13,r8
0c7fe0  mov r14,r6
0c7fe2  calls 0x098794
0c7fe6  shr r4,#0x1
0c7fe8  mov r8,r4
0c7fea  mov r12,0xd062
0c7fee  mov r13,0xd0c6
0c7ff2  mov r14,#0xe
0c7ff4  calls 0x098ece
0c7ff8  mov r13,r4
0c7ffa  mov r12,0xd05c
0c7ffe  calls 0x098570
0c8002  mov r13,r4
0c8004  mov r12,#0x801
0c8008  mov r14,r6
0c800a  calls 0x098924
0c800e  mov r6,r4
0c8010  mov r12,r8
0c8012  mov r13,r6
0c8014  calls 0x0984de
0c8018  mov r6,r4
0c801a  mov r8,0xd0d6
0c801e  mov r12,0x1d4e
0c8022  mov r13,r8
0c8024  calls 0x098c20
0c8028  cmp r6,r4
0c802a  jmpr cc_ULE,0x0c80fc
0c802c  jb 0xfd30.0x9,0x0c80fc
0c8030  mov r12,r7
0c8032  mov r13,r9
0c8034  calls 0x098770
0c8038  mov r6,r4
0c803a  shr r6,#0x1
0c803c  jmpr cc_UC,0x0c80fc
0c803e  LAB_0c803e: mov r6,#0x0
0c8040  mov r12,0xd076
0c8044  mov r13,0xd056
0c8048  calls 0x098c20
0c804c  mov r12,r4
0c804e  mov r13,r6
0c8050  mov r14,0xd0a6
0c8054  shr r14,#0x5
0c8056  calls 0x09852c
0c805a  mov r9,r4
0c805c  mov r12,0xd076
0c8060  mov r13,0xd054
0c8064  calls 0x098c20
0c8068  mov r13,r4
0c806a  mov r12,0xd0d6
0c806e  mov r14,#0xe
0c8070  calls 0x098e68
0c8074  mov r6,r4
0c8076  mov r12,0xc990
0c807a  shr r12,#0x0
0c807c  mov r13,r6
0c807e  mov r14,0xd0a4
0c8082  shr r14,#0x8
0c8084  calls 0x09852c
0c8088  mov r7,r4
0c808a  mov r12,r8
0c808c  mov r13,r9
0c808e  mov r14,#0xd
0c8090  calls 0x098e68
0c8094  mov r6,r4
0c8096  add r6,#0x200
0c809a  mov r12,r7
0c809c  mov r13,r8
0c809e  shl r13,#0x1
0c80a0  mov r14,r6
0c80a2  calls 0x098794
0c80a6  mov r8,r4
0c80a8  mov r12,0xd062
0c80ac  mov r13,0xd0c6
0c80b0  mov r14,#0xe
0c80b2  calls 0x098ece
0c80b6  mov r13,r4
0c80b8  mov r12,0xd05c
0c80bc  calls 0x098570
0c80c0  mov r13,r4
0c80c2  mov r12,#0x200
0c80c6  mov r14,r6
0c80c8  calls 0x098924
0c80cc  mov r6,r4
0c80ce  mov r12,r8
0c80d0  mov r13,r6
0c80d2  calls 0x0984de
0c80d6  mov r6,r4
0c80d8  mov r8,0xd0d6
0c80dc  mov r12,0x1d4e
0c80e0  mov r13,r8
0c80e2  calls 0x098c20
0c80e6  cmp r6,r4
0c80e8  jmpr cc_ULE,0x0c80fc
0c80ea  jb 0xfd30.0x9,0x0c80fc
0c80ee  mov r12,r7
0c80f0  mov r13,#0x4001
0c80f4  mov r14,r9
0c80f6  calls 0x098794
0c80fa  mov r6,r4
0c80fc  LAB_0c80fc: mov r12,0xd06c
0c8100  mov r13,0x1d54
0c8104  calls 0x09909e
0c8108  mov r7,r4
0c810a  cmp r6,r7
0c810c  jmpr cc_C,0x0c8112
0c810e  mov r6,r7
0c8110  jmpr cc_UC,0x0c811c
0c8112  LAB_0c8112: cmp r6,0xd06e
0c8116  jmpr cc_UGT,0x0c811c
0c8118  mov r6,0xd06e
0c811c  LAB_0c811c: mov 0xd05c,r6
0c8120  mov r12,0xd05c
0c8124  mov r13,0xd0d6
0c8128  calls 0x098770
0c812c  mov 0xd058,r4
0c8130  mov r6,[r0+]
0c8132  mov r7,[r0+]
0c8134  mov r8,[r0+]
0c8136  mov r9,[r0+]
0c8138  ret
*/
