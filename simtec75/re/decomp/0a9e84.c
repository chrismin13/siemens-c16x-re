// misf_rough_blend_model @ 0a9e84  (556 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CORRECTS cool_heat_input_model in 04_0a5.tsv: called by 0d5d38 when FD42.9/.10 (NOT
   thermostat/coolant heat input); computes rpm^3 * misfire roughness 0xE3A2/0xE3A8 -> 0xCF62[cyl],
   per-cyl HPF, asymmetric gains 70169/7016a, max4 0xCF8A - 0x7AAD0(load,rpm), hold timer 0xCF90,
   PT1 -> 0xCF60; all SA58300A cals are 0 (0x7AAD0 flat 32768) */

void misf_rough_blend_model(void)

{
  short *psVar1;
  byte bVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  short sVar5;
  ushort uVar6;
  undefined4 uVar7;
  
  uVar7 = CONCAT22(DAT_00cf94,_DAT_00cf92);
  uVar6 = (ushort)v_rpm32;
  if (((v_drv_flags2 & 0x200) == 0) && ((v_drv_flags2 & 0x400) == 0)) {
    if ((v_mon_faults_b & 2) != 0) {
      v_mon_faults_a = v_mon_faults_a & 0x7fff;
      v_mon_faults_b = v_mon_faults_b & 0xfffc;
      DAT_00cf90 = 0;
      uVar7 = 0;
    }
  }
  else {
    if ((v_mon_faults_b & 2) == 0) {
      DAT_00cf94 = c_misf_rb_init;
      _DAT_00cf92 = 0;
      v_mon_faults_b = v_mon_faults_b | 2;
    }
    if (uVar6 < 0x29) {
      sVar5 = uVar6 * uVar6 * uVar6;
      uVar4 = lib_mul_s16_u16_shr16(v_misf_roughness,sVar5);
      *(undefined2 *)((uint3)v_misf_cyl_idx * 2 + 0xcf62) = uVar4;
      v_misf_accel_norm = lib_mul_s16_u16_shr16(v_misf_accel_720,sVar5);
    }
    else {
      uVar4 = lib_mul_u16_shrn_sat(uVar6 * uVar6,uVar6,8);
      uVar3 = lib_mul_s16_u16_shrn_sat(v_misf_roughness,uVar4,8);
      *(undefined2 *)((uint3)v_misf_cyl_idx * 2 + 0xcf62) = uVar3;
      v_misf_accel_norm = lib_mul_s16_u16_shrn_sat(v_misf_accel_720,uVar4,8);
    }
    uVar7 = lib_pt1_hl32(*(undefined2 *)((uint3)v_misf_cyl_idx * 4 + 0xcf6a),
                         *(undefined2 *)((uint3)v_misf_cyl_idx * 4 + 0xcf6c),
                         *(undefined2 *)((uint3)v_misf_cyl_idx * 2 + 0xcf62),
                         (ushort)c_misf_rb_cyl_k << 8);
    bVar2 = v_misf_cyl_idx;
    *(short *)((uint3)v_misf_cyl_idx * 4 + 0xcf6a) = (short)uVar7;
    *(short *)((uint3)bVar2 * 4 + 0xcf6c) = (short)((uint)uVar7 >> 0x10);
    uVar4 = lib_sub_sat_s16(*(undefined2 *)((uint3)v_misf_cyl_idx * 2 + 0xcf62),
                            *(undefined2 *)((uint3)bVar2 * 4 + 0xcf6c));
    psVar1 = (short *)((ushort)v_misf_cyl_idx * 2 + 0xcf7a);
    *(undefined2 *)((uint3)((ushort)psVar1 & 0x3fff) + 0x70000) = uVar4;
    if (*(short *)((uint3)((ushort)psVar1 & 0x3fff) + 0x70000) < 0) {
      uVar4 = lib_mul_s16_u8_shr8(-*psVar1,c_misf_rb_neg_gain);
      (&DAT_00cf82)[v_misf_cyl_idx] = uVar4;
    }
    else {
      uVar4 = lib_mul_s16_u8_shr8(*(undefined2 *)((uint3)v_misf_cyl_idx * 2 + 0xcf7a),
                                  c_misf_rb_pos_gain);
      (&DAT_00cf82)[v_misf_cyl_idx] = uVar4;
    }
    sVar5 = DAT_00cf82;
    if (DAT_00cf82 <= DAT_00cf84) {
      sVar5 = DAT_00cf84;
    }
    DAT_00cf8a = DAT_00cf86;
    if (DAT_00cf86 <= sVar5) {
      DAT_00cf8a = sVar5;
    }
    if (DAT_00cf8a <= DAT_00cf88) {
      DAT_00cf8a = DAT_00cf88;
    }
    lib_axis_set_a_u16(0x16b2,0x1c,v_air_charge_pred);
    lib_axis_set_b_u8(0xfa5,0x1c,v_rpm32);
    sVar5 = lib_split2d_u16(0x2ad0,0x1e);
    DAT_00cf8c = lib_sub_sat_s16(DAT_00cf8a,sVar5 + -0x8000);
    lib_axis_set_a_u16(0x16c4,0x1c,v_misf_accel_norm + -0x8000);
    uVar6 = lib_split1d_u16(0x978,0x1e);
    if (uVar6 <= DAT_00cf90) {
      uVar6 = lib_sub_sat_u16(DAT_00cf90,c_misf_rb_tmr_dec);
    }
    DAT_00cf90 = uVar6;
    uVar7 = CONCAT22(DAT_00cf94,_DAT_00cf92);
    if (DAT_00cf90 == 0) {
      v_mon_faults_b = v_mon_faults_b & 0xfffe;
    }
    else {
      v_mon_faults_b = v_mon_faults_b | 1;
    }
    if (((v_mon_faults_b & 1) == 0) &&
       (((v_mon_flags_1 & 0x8000) == 0 || ((v_drv_flags2 & 0x1000) != 0)))) {
      v_mon_faults_a = v_mon_faults_a & 0x7fff;
      uVar7 = lib_pt1_hl32(_DAT_00cf92,DAT_00cf94,DAT_00cf8c,(ushort)c_misf_rb_out_k << 8);
    }
    else {
      v_mon_faults_a = v_mon_faults_a | 0x8000;
    }
  }
  DAT_00cf94 = (undefined2)((uint)uVar7 >> 0x10);
  _DAT_00cf92 = (undefined2)uVar7;
  v_misf_rough_blend = DAT_00cf94;
  return;
}


/* ---- disassembly ----
0a9e84  mov [-r0],r8
0a9e86  movbz r8,0xcada
0a9e8a  jb 0xfd42.0x9,0x0a9e96
0a9e8e  jb 0xfd42.0xa,0x0a9e96
0a9e92  jmpa cc_UC,0x0aa08e
0a9e96  LAB_0a9e96: jb 0xfd22.0x1,0x0a9ea8
0a9e9a  mov r12,0x8fc
0a9e9e  mov 0xcf94,r12
0a9ea2  mov 0xcf92,0xff1c
0a9ea6  bset 0xfd22.0x1
0a9ea8  LAB_0a9ea8: cmp r8,#0x28
0a9eac  jmpr cc_ULE,0x0a9ee6
0a9eae  mulu r8,r8
0a9eb0  mov r12,0xfe0e
0a9eb4  mov r13,r8
0a9eb6  mov r14,#0x8
0a9eb8  calls 0x0a4b52
0a9ebc  mov r8,r4
0a9ebe  mov r12,0xe3a2
0a9ec2  mov r13,r8
0a9ec4  mov r14,#0x8
0a9ec6  calls 0x0a4d58
0a9eca  movbz r12,0xcb0c
0a9ece  shl r12,#0x1
0a9ed0  mov [r12+#0xcf62],r4
0a9ed4  mov r12,0xe3a8
0a9ed8  mov r13,r8
0a9eda  mov r14,#0x8
0a9edc  calls 0x0a4d58
0a9ee0  mov 0xcf8e,r4
0a9ee4  jmpr cc_UC,0x0a9f16
0a9ee6  LAB_0a9ee6: mulu r8,r8
0a9ee8  mov r12,0xfe0e
0a9eec  mulu r12,r8
0a9eee  mov r12,0xfe0e
0a9ef2  mov r8,r12
0a9ef4  mov r12,0xe3a2
0a9ef8  mov r13,r8
0a9efa  calls 0x0a4a42
0a9efe  movbz r12,0xcb0c
0a9f02  shl r12,#0x1
0a9f04  mov [r12+#0xcf62],r4
0a9f08  mov r12,0xe3a8
0a9f0c  mov r13,r8
0a9f0e  calls 0x0a4a42
0a9f12  mov 0xcf8e,r4
0a9f16  LAB_0a9f16: movbz r8,0xcb0c
0a9f1a  shl r8,#0x2
0a9f1c  mov r12,[r8+#0xcf6a]
0a9f20  mov r13,[r8+#0xcf6c]
0a9f24  movbz r8,0xcb0c
0a9f28  shl r8,#0x1
0a9f2a  mov r14,[r8+#0xcf62]
0a9f2e  movbz r15,0x16b
0a9f32  shl r15,#0x8
0a9f34  calls 0x0a43d6
0a9f38  movbz r13,0xcb0c
0a9f3c  shl r13,#0x2
0a9f3e  mov [r13+#0xcf6a],r4
0a9f42  mov [r13+#0xcf6c],r5
0a9f46  movbz r8,0xcb0c
0a9f4a  shl r8,#0x1
0a9f4c  mov r12,[r8+#0xcf62]
0a9f50  mov r8,r13
0a9f52  mov r13,[r8+#0xcf6c]
0a9f56  calls 0x0a4e2a
0a9f5a  mov r12,#0xcf7a
0a9f5e  movbz r8,0xcb0c
0a9f62  shl r8,#0x1
0a9f64  add r12,r8
0a9f66  mov [r12],r4
0a9f68  mov r8,[r12]
0a9f6a  cmp r8,#0x0
0a9f6c  jmpr cc_SGE,0x0a9f86
0a9f6e  mov r12,[r12]
0a9f70  neg r12
0a9f72  movbz r13,0x169
0a9f76  calls 0x0a4970
0a9f7a  movbz r8,0xcb0c
0a9f7e  shl r8,#0x1
0a9f80  mov [r8+#0xcf82],r4
0a9f84  jmpr cc_UC,0x0a9fa2
0a9f86  LAB_0a9f86: movbz r8,0xcb0c
0a9f8a  shl r8,#0x1
0a9f8c  mov r12,[r8+#0xcf7a]
0a9f90  movbz r13,0x16a
0a9f94  calls 0x0a4970
0a9f98  movbz r8,0xcb0c
0a9f9c  shl r8,#0x1
0a9f9e  mov [r8+#0xcf82],r4
0a9fa2  LAB_0a9fa2: mov r8,0xcf82
0a9fa6  cmp r8,0xcf84
0a9faa  jmpr cc_SLE,0x0a9fb2
0a9fac  mov r8,0xcf82
0a9fb0  jmpr cc_UC,0x0a9fb6
0a9fb2  LAB_0a9fb2: mov r8,0xcf84
0a9fb6  LAB_0a9fb6: mov r12,r8
0a9fb8  cmp r12,0xcf86
0a9fbc  jmpr cc_SGE,0x0a9fc2
0a9fbe  mov r12,0xcf86
0a9fc2  LAB_0a9fc2: cmp r12,0xcf88
0a9fc6  jmpr cc_SLE,0x0a9fca
0a9fc8  jmpr cc_UC,0x0a9fce
0a9fca  LAB_0a9fca: mov r12,0xcf88
0a9fce  LAB_0a9fce: mov 0xcf8a,r12
0a9fd2  mov r12,#0x16b2
0a9fd6  mov r13,#0x1c
0a9fda  mov r14,0xd6de
0a9fde  calls 0x0a30b6
0a9fe2  mov r12,#0xfa5
0a9fe6  mov r13,#0x1c
0a9fea  movbz r14,0xcada
0a9fee  calls 0x0a3058
0a9ff2  mov r12,#0x2ad0
0a9ff6  mov r13,#0x1e
0a9ffa  calls 0x0a3296
0a9ffe  mov r13,r4
0aa000  add r13,#0x8000
0aa004  mov r12,0xcf8a
0aa008  calls 0x0a4e2a
0aa00c  mov 0xcf8c,r4
0aa010  mov r12,#0x16c4
0aa014  mov r13,#0x1c
0aa018  mov r14,0xcf8e
0aa01c  caseD_5d: add r14,#0x8000
0aa020  calls 0x0a30b6
0aa024  mov r12,#0x978
0aa028  mov r13,#0x1e
0aa02c  calls 0x0a31a0
0aa030  mov r8,r4
0aa032  cmp r8,0xcf90
0aa036  jmpr cc_ULE,0x0aa03e
0aa038  mov 0xcf90,r8
0aa03c  jmpr cc_UC,0x0aa04e
0aa03e  LAB_0aa03e: mov r12,0xcf90
0aa042  movbz r13,0x15f
0aa046  calls 0x0a4eb2
0aa04a  mov 0xcf90,r4
0aa04e  LAB_0aa04e: mov r8,0xcf90
0aa052  cmp r8,#0x0
0aa054  jmpr cc_ULE,0x0aa05a
0aa056  bset 0xfd22.0x0
0aa058  jmpr cc_UC,0x0aa05c
0aa05a  LAB_0aa05a: bclr 0xfd22.0x0
0aa05c  LAB_0aa05c: jb 0xfd22.0x0,0x0aa068
0aa060  jnb 0xfd62.0xf,0x0aa06c
0aa064  jb 0xfd42.0xc,0x0aa06c
0aa068  LAB_0aa068: bset 0xfd20.0xf
0aa06a  jmpr cc_UC,0x0aa0a4
0aa06c  LAB_0aa06c: bclr 0xfd20.0xf
0aa06e  mov r12,0xcf92
0aa072  mov r13,0xcf94
0aa076  mov r14,0xcf8c
0aa07a  movbz r15,0x168
0aa07e  shl r15,#0x8
0aa080  calls 0x0a43d6
0aa084  mov 0xcf92,r4
0aa088  mov 0xcf94,r5
0aa08c  jmpr cc_UC,0x0aa0a4
0aa08e  LAB_0aa08e: jnb 0xfd22.0x1,0x0aa0a4
0aa092  bclr 0xfd20.0xf
0aa094  bclr 0xfd22.0x0
0aa096  bclr 0xfd22.0x1
0aa098  mov 0xcf90,0xff1c
0aa09c  mov 0xcf92,0xff1c
0aa0a0  mov 0xcf94,0xff1c
0aa0a4  LAB_0aa0a4: mov r8,0xcf94
0aa0a8  mov 0xcf60,r8
0aa0ac  mov r8,[r0+]
0aa0ae  rets
*/
