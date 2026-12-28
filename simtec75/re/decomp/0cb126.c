// misf_roughness_calc @ 0cb126  (544 bytes)

/* applies wheel correction 0xE3D0[slot], computes 2nd-order roughness 0xE3A2 = sat_s16(0xE3A6 -
   0xE3A8 + 0xE3C4) unconditionally every segment, compares < 0xE3A4 when enabled -> 0xCB00,
   0xE3F8[slot]++ */

void misf_roughness_calc(void)

{
  bool bVar1;
  short sVar2;
  undefined1 uVar3;
  short sVar4;
  undefined2 uVar5;
  ushort uVar6;
  
  sVar4 = lib_mul_s16_u16_shr16(-(&v_misf_wheel_corr)[v_misf_cyl_idx],v_tooth_period_x120);
  v_misf_seg_period_corr = lib_add_u16_s16_sat_u16(v_tooth_period_x120,sVar4 >> 6);
  uVar5 = lib_sub_u16_sat_s16(DAT_00e3b4,DAT_00e3b6);
  v_misf_dperiod_4x = lib_shl2_sat_s16(uVar5);
  v_misf_accel_720 = lib_sub_u16_sat_s16(DAT_00e3b0,DAT_00e3b8);
  lib_axis_set_a_u8(0xb7e,0x1c,v_rpm32);
  uVar6 = v_misf_period_fifo + DAT_00e3b4 * -2;
  sVar4 = uVar6 + v_misf_seg_period_corr;
  sVar2 = (-(ushort)(v_misf_period_fifo < DAT_00e3b4 * 2) - (ushort)CARRY2(DAT_00e3b4,DAT_00e3b4)) +
          (ushort)CARRY2(uVar6,v_misf_seg_period_corr);
  if (sVar2 == 0 && sVar4 == 0 || sVar2 < 0) {
    uVar6 = 0;
  }
  else {
    if ((v_start_gear_flags & 0x80) == 0) {
      uVar6 = lib_split1d_u8((short)&m_misf_d2_gain_m,0x1c,sVar2);
    }
    else {
      uVar6 = lib_split1d_u8((short)&m_misf_d2_gain_a,0x1c,sVar2);
    }
    uVar6 = lib_mul_u16_shr8_sat(sVar4,(uVar6 & 0xff) << 3);
    uVar6 = uVar6 >> 1;
  }
  if ((v_start_gear_flags & 0x80) == 0) {
    sVar4 = lib_split1d_u8((short)&m_misf_d2_pt1_m,0x1c);
    v_misf_d2_4seg_filt = lib_lerp_u16(v_misf_d2_4seg_filt,uVar6,sVar4 << 8);
  }
  else {
    sVar4 = lib_split1d_u8((short)&m_misf_d2_pt1_a,0x1c);
    v_misf_d2_4seg_filt = lib_lerp_u16(v_misf_d2_4seg_filt,uVar6,sVar4 << 8);
  }
  uVar5 = lib_sub_sat_s16(v_misf_dperiod_4x,v_misf_accel_720);
  v_misf_roughness = lib_add_sat_s16(uVar5,v_misf_d2_4seg_filt);
  misf_fifo_shift_u16(0xe3ac,7,v_misf_seg_period_corr);
  if ((v_mon_flags_1 & 0x8000) == 0) {
    lib_axis_set_a_u16(0x113c,0x1c,v_misf_rpm_seg);
    lib_axis_set_b_u16(0x1152,0x1c,v_misf_load_seg);
    if ((v_start_gear_flags & 0x80) == 0) {
      uVar5 = lib_split2d_u16((short)&m_misf_rough_thr_m,0x1c);
    }
    else {
      uVar5 = lib_split2d_u16((short)&m_misf_rough_thr_a,0x1c);
    }
    sVar4 = lib_mul_s16_u8_shr7_sat(uVar5,v_misf_temp_fac);
    if ((v_misf_ols_ped_flags & 1) == 0) {
      uVar5 = lib_mul_u16_shr16(v_misf_seg_period_corr,v_misf_adapt_rem);
      sVar4 = lib_sub_s16_u16_sat_s16(sVar4,uVar5);
    }
    if (v_misf_cyl_injected != '\x0f') {
      lib_axis_set_a_u8(0xba1,0x1c,v_misf_rpm_seg >> 5);
      lib_axis_set_b_u16(0x116a,0x1c,v_misf_load_seg);
      uVar3 = lib_split2d_u8((short)&m_misf_skipevt_thr_fac,0x1c);
      sVar4 = lib_mul_s16_u8_shr8(sVar4,uVar3);
    }
    bVar1 = v_misf_eval_seg_lo != -1;
    v_misf_eval_seg_lo = v_misf_eval_seg_lo + 1;
    v_misf_eval_seg_hi = (v_misf_eval_seg_hi + 1) - (ushort)bVar1;
    v_misf_roughness_thr = sVar4;
    if (v_misf_roughness < sVar4) {
      v_misf_cyl_mask = v_misf_cyl_mask | v_misf_cyl_bit;
      uVar6 = (ushort)v_misf_cyl_idx * 2 + 0xe3f8;
      *(short *)((uint3)(uVar6 & 0x3fff) + 0x70000) =
           *(short *)((uint3)(uVar6 & 0x3fff) + 0x70000) + 1;
      return;
    }
  }
  else {
    v_misf_roughness_thr = -0x8000;
  }
  v_misf_cyl_mask = v_misf_cyl_mask & ~v_misf_cyl_bit;
  return;
}


/* ---- disassembly ----
0cb126  mov [-r0],r9
0cb128  mov [-r0],r8
0cb12a  mov [-r0],r6
0cb12c  movbz r12,0xcb0c
0cb130  shl r12,#0x1
0cb132  mov r13,r12
0cb134  mov r12,[r13+#0xe3d0]
0cb138  neg r12
0cb13a  mov r13,0xf744
0cb13e  calls 0x0a4a42
0cb142  mov r13,r4
0cb144  ashr r13,#0x6
0cb146  mov r12,0xf744
0cb14a  calls 0x0a42f4
0cb14e  mov 0xe3aa,r4
0cb152  mov r12,0xe3b4
0cb156  mov r13,0xe3b6
0cb15a  calls 0x0a4e66
0cb15e  mov r12,r4
0cb160  calls 0x0a4c2a
0cb164  mov 0xe3a6,r4
0cb168  mov r12,0xe3b0
0cb16c  mov r13,0xe3b8
0cb170  calls 0x0a4e66
0cb174  mov 0xe3a8,r4
0cb178  mov r12,#0xb7e
0cb17c  mov r13,#0x1c
0cb180  movbz r14,0xcada
0cb184  calls 0x0a3002
0cb188  mov r8,0xe3ac
0cb18c  mov r9,#0x0
0cb18e  mov r6,0xe3b4
0cb192  mov r12,#0x0
0cb194  add r6,r6
0cb196  addc r12,r12
0cb198  sub r8,r6
0cb19a  subc r9,r12
0cb19c  mov r6,0xe3aa
0cb1a0  mov r12,#0x0
0cb1a2  add r8,r6
0cb1a4  addc r9,r12
0cb1a6  mov r13,r8
0cb1a8  mov r14,r9
0cb1aa  sub r13,#0x0
0cb1ac  subc r14,#0x0
0cb1ae  jmpr cc_SLE,0x0cb1e2
0cb1b0  jnb 0xfdc4.0x7,0x0cb1c4
0cb1b4  mov r12,#0x317b
0cb1b8  mov r13,#0x1c
0cb1bc  calls 0x0a3168
0cb1c0  movbz r6,RL4
0cb1c2  jmpr cc_UC,0x0cb1d2
0cb1c4  LAB_0cb1c4: mov r12,#0x317f
0cb1c8  mov r13,#0x1c
0cb1cc  calls 0x0a3168
0cb1d0  movbz r6,RL4
0cb1d2  LAB_0cb1d2: mov r12,r8
0cb1d4  mov r13,r6
0cb1d6  shl r13,#0x3
0cb1d8  calls 0x0a4b02
0cb1dc  mov r6,r4
0cb1de  shr r6,#0x1
0cb1e0  jmpr cc_UC,0x0cb1e4
0cb1e2  LAB_0cb1e2: mov r6,#0x0
0cb1e4  LAB_0cb1e4: jnb 0xfdc4.0x7,0x0cb208
0cb1e8  mov r12,#0x3155
0cb1ec  mov r13,#0x1c
0cb1f0  calls 0x0a3168
0cb1f4  movbz r14,RL4
0cb1f6  shl r14,#0x8
0cb1f8  mov r12,0xe3c4
0cb1fc  mov r13,r6
0cb1fe  calls 0x0a438a
0cb202  mov 0xe3c4,r4
0cb206  jmpr cc_UC,0x0cb226
0cb208  LAB_0cb208: mov r12,#0x3159
0cb20c  mov r13,#0x1c
0cb210  calls 0x0a3168
0cb214  movbz r14,RL4
0cb216  shl r14,#0x8
0cb218  mov r12,0xe3c4
0cb21c  mov r13,r6
0cb21e  calls 0x0a438a
0cb222  mov 0xe3c4,r4
0cb226  LAB_0cb226: mov r12,0xe3a6
0cb22a  mov r13,0xe3a8
0cb22e  calls 0x0a4e2a
0cb232  mov r6,r4
0cb234  mov r12,r6
0cb236  mov r13,0xe3c4
0cb23a  calls 0x0a4270
0cb23e  mov 0xe3a2,r4
0cb242  mov r12,#0xe3ac
0cb246  mov r13,#0x7
0cb248  mov r14,0xe3aa
0cb24c  calla cc_UC,0x0cad38
0cb250  jb 0xfd62.0xf,0x0cb32c
0cb254  mov r12,#0x113c
0cb258  mov r13,#0x1c
0cb25c  mov r14,0xe39e
0cb260  calls 0x0a30b6
0cb264  mov r12,#0x1152
0cb268  mov r13,#0x1c
0cb26c  mov r14,0xe3a0
0cb270  calls 0x0a310a
0cb274  jnb 0xfdc4.0x7,0x0cb288
0cb278  mov r12,#0x38e4
0cb27c  mov r13,#0x1c
0cb280  calls 0x0a3296
0cb284  mov r6,r4
0cb286  jmpr cc_UC,0x0cb296
0cb288  LAB_0cb288: mov r12,#0x395c
0cb28c  mov r13,#0x1c
0cb290  calls 0x0a3296
0cb294  mov r6,r4
0cb296  LAB_0cb296: mov r12,r6
0cb298  movbz r13,0xcb01
0cb29c  calls 0x0a4996
0cb2a0  mov r6,r4
0cb2a2  jb 0xfd64.0x0,0x0cb2bc
0cb2a6  mov r12,0xe3aa
0cb2aa  mov r13,0xe3ce
0cb2ae  calls 0x0a4b74
0cb2b2  mov r13,r4
0cb2b4  mov r12,r6
0cb2b6  calls 0x0a4e3a
0cb2ba  mov r6,r4
0cb2bc  LAB_0cb2bc: movb RL1,0xcb0a
0cb2c0  cmpb RL1,#0xf
0cb2c4  jmpr cc_EQ,0x0cb2fe
0cb2c6  mov r12,#0xba1
0cb2ca  mov r13,#0x1c
0cb2ce  mov r14,0xe39e
0cb2d2  shr r14,#0x5
0cb2d4  calls 0x0a3002
0cb2d8  mov r12,#0x116a
0cb2dc  mov r13,#0x1c
0cb2e0  mov r14,0xe3a0
0cb2e4  calls 0x0a310a
0cb2e8  mov r12,#0x32a5
0cb2ec  mov r13,#0x1c
0cb2f0  calls 0x0a31d8
0cb2f4  movbz r13,RL4
0cb2f6  mov r12,r6
0cb2f8  calls 0x0a4970
0cb2fc  mov r6,r4
0cb2fe  LAB_0cb2fe: mov 0xe3a4,r6
0cb302  sub 0xe3c6,0xff1e
0cb306  subc 0xe3c8,0xff1e
0cb30a  cmp r6,0xe3a2
0cb30e  jmpr cc_SLE,0x0cb334
0cb310  movb RL1,0xcb0d
0cb314  orb 0xcb00,RL1
0cb318  mov r8,#0xe3f8
0cb31c  movbz r9,0xcb0c
0cb320  shl r9,#0x1
0cb322  add r8,r9
0cb324  mov r9,[r8]
0cb326  add r9,#0x1
0cb328  mov [r8],r9
0cb32a  jmpr cc_UC,0x0cb33e
0cb32c  LAB_0cb32c: mov r8,#0x8000
0cb330  mov 0xe3a4,r8
0cb334  LAB_0cb334: movb RL6,0xcb0d
0cb338  cplb RL6
0cb33a  andb 0xcb00,RL6
0cb33e  LAB_0cb33e: mov r6,[r0+]
0cb340  mov r8,[r0+]
0cb342  mov r9,[r0+]
0cb344  ret
*/
