// air_pratio_psi_calc @ 0c7e2e  (272 bytes)

/* Segment (0c7c3e): bounds modelled pressure 0xD06C/0xD06E around MAF-implied MAP 0xD05E, computes
   ratio 0xD05A, looks up throttle outflow psi intercept/slope 0xD054/0xD056 (0xFAD2A/0xFAE2A) */

void air_pratio_psi_calc(void)

{
  undefined1 uVar1;
  ushort uVar2;
  ushort uVar3;
  undefined2 uVar4;
  ushort uVar5;
  undefined2 uVar6;
  ushort uVar7;
  int iVar8;
  
  uVar7 = v_air_map_maf_implied;
  uVar4 = v_air_p_upstream;
  iVar8 = lib_rt_mul_32x32();
  iVar8 = (iVar8 >> 0xf) + (uint)uVar7;
  uVar4 = lib_s32_to_u16_sat((short)iVar8,(short)((uint)iVar8 >> 0x10));
  DAT_00d06c = uVar4;
  uVar4 = lib_sub_sat_u16(uVar7,DAT_0f1bcc);
  uVar4 = lib_mul_u16_shr15_sat(uVar4,DAT_0f1bce);
  uVar5 = lib_sub_sat_u16(uVar7,uVar4);
  uVar7 = DAT_00d06c;
  if (uVar7 <= uVar5) {
    uVar5 = DAT_00d06c;
  }
  DAT_00d06e = uVar5;
  if ((DAT_0f228d == '\0') ||
     ((uVar7 = DAT_00fd74, (uVar7 & 0x200) == 0 && (uVar7 = DAT_00fd74, (uVar7 & 0x400) == 0)))) {
    uVar4 = v_air_map_dpdt;
    uVar6 = DAT_00d072;
    uVar6 = lib_add_sat_s16(uVar4,uVar6);
    uVar4 = DAT_00d0c6;
    uVar6 = lib_mul_s16_u16_shrn_sat(uVar6,uVar4,0xe);
    uVar4 = v_air_map_model;
    uVar7 = lib_add_u16_s16_sat_u16(uVar4,uVar6);
  }
  else {
    uVar7 = v_air_map_model;
  }
  uVar4 = DAT_00d06c;
  uVar5 = lib_sub_sat_u16(uVar4,DAT_0f1d54);
  if (uVar7 < uVar5) {
    uVar2 = DAT_00d06e;
    uVar3 = DAT_00d06e;
    uVar5 = uVar7;
    if (uVar7 == uVar3 || uVar7 < uVar2) {
      uVar5 = DAT_00d06e;
    }
  }
  uVar4 = v_air_p_upstream;
  uVar4 = lib_div_shl16_rnd_sat(uVar5,uVar4);
  DAT_00d05a = uVar4;
  lib_axis_set_a_u16(0x1492,0x3d,uVar4);
  uVar1 = DAT_00cc90;
  lib_axis_set_b_u8(0xf32,0x3d,uVar1);
  uVar4 = lib_split2d_u16(0x2d2a,0x3e);
  v_air_psi_intercept = uVar4;
  uVar4 = lib_split2d_u16(0x2e2a,0x3e);
  v_air_psi_slope = uVar4;
  return;
}


/* ---- disassembly ----
0c7e2e  mov [-r0],r9
0c7e30  mov [-r0],r8
0c7e32  mov r9,0xd05e
0c7e36  mov r4,0xd0d6
0c7e3a  mov r5,#0x0
0c7e3c  mov r10,r9
0c7e3e  mov r11,#0x0
0c7e40  sub r4,r10
0c7e42  subc r5,r11
0c7e44  mov r10,0x1bca
0c7e48  calls 0x0df5ea
0c7e4c  mov r2,r5
0c7e4e  shr r4,#0xf
0c7e50  ashr r5,#0xf
0c7e52  shl r2,#0x1
0c7e54  or r4,r2
0c7e56  mov r12,r9
0c7e58  mov r13,#0x0
0c7e5a  add r12,r4
0c7e5c  addc r13,r5
0c7e5e  calls 0x098f36
0c7e62  mov 0xd06c,r4
0c7e66  mov r12,r9
0c7e68  mov r13,0x1bcc
0c7e6c  calls 0x09909e
0c7e70  mov r12,r4
0c7e72  mov r13,0x1bce
0c7e76  calls 0x098c60
0c7e7a  mov r13,r4
0c7e7c  mov r12,r9
0c7e7e  calls 0x09909e
0c7e82  mov r9,r4
0c7e84  cmp r9,0xd06c
0c7e88  jmpr cc_C,0x0c7e8e
0c7e8a  mov r9,0xd06c
0c7e8e  LAB_0c7e8e: mov 0xd06e,r9
0c7e92  movb RL4,0x228d
0c7e96  cmpb RL4,#0x0
0c7e98  jmpr cc_EQ,0x0c7ea2
0c7e9a  jb 0xfd74.0x9,0x0c7ec8
0c7e9e  jb 0xfd74.0xa,0x0c7ec8
0c7ea2  LAB_0c7ea2: mov r12,0xd062
0c7ea6  mov r13,0xd072
0c7eaa  calls 0x0984b2
0c7eae  mov r12,r4
0c7eb0  mov r13,0xd0c6
0c7eb4  mov r14,#0xe
0c7eb6  calls 0x098ece
0c7eba  mov r13,r4
0c7ebc  mov r12,0xd05c
0c7ec0  calls 0x0984de
0c7ec4  mov r9,r4
0c7ec6  jmpr cc_UC,0x0c7ecc
0c7ec8  LAB_0c7ec8: mov r9,0xd05c
0c7ecc  LAB_0c7ecc: mov r12,0xd06c
0c7ed0  mov r13,0x1d54
0c7ed4  calls 0x09909e
0c7ed8  mov r8,r4
0c7eda  cmp r9,r8
0c7edc  jmpr cc_C,0x0c7ee2
0c7ede  mov r9,r8
0c7ee0  jmpr cc_UC,0x0c7eec
0c7ee2  LAB_0c7ee2: cmp r9,0xd06e
0c7ee6  jmpr cc_UGT,0x0c7eec
0c7ee8  mov r9,0xd06e
0c7eec  LAB_0c7eec: mov r12,r9
0c7eee  mov r13,0xd0d6
0c7ef2  calls 0x098770
0c7ef6  mov 0xd05a,r4
0c7efa  mov r12,#0x1492
0c7efe  mov r13,#0x3d
0c7f02  mov r14,r4
0c7f04  calls 0x09749e
0c7f08  mov r12,#0xf32
0c7f0c  mov r13,#0x3d
0c7f10  movbz r14,0xcc90
0c7f14  calls 0x09738c
0c7f18  mov r12,#0x2d2a
0c7f1c  mov r13,#0x3e
0c7f20  calls 0x0974f2
0c7f24  mov 0xd054,r4
0c7f28  mov r12,#0x2e2a
0c7f2c  mov r13,#0x3e
0c7f30  calls 0x0974f2
0c7f34  mov 0xd056,r4
0c7f38  mov r8,[r0+]
0c7f3a  mov r9,[r0+]
0c7f3c  ret
*/
