// mon_ign_ref @ 0a7398  (412 bytes)

/* WARNING: Removing unreachable block (ram,0x0a74fa) */
/* WARNING: Removing unreachable block (ram,0x0a7406) */
/* WARNING: Removing unreachable block (ram,0x0a746c) */
/* WARNING: Removing unreachable block (ram,0x0a7524) */
/* slot 3 (40 ms): copies ~0xCD2E[0..3] -> 0xCABD[0..3]; computes 0xCAC2/0xCAC1 from
   0xCC34+0xCC35-0x3F - m_mon_ign_ref(0x909BE), clamped >= 0x73A8C (16 s8), plus min(0xC1B5,
   m_mon_ign_corr_cool 0x909B6 - 128); accumulates rev counter 0xE158/0xE138 using 0x73A25/26 gated
   by 0x73A38/39 */

void mon_ign_ref(void)

{
  ushort uVar1;
  short sVar2;
  int iVar3;
  ushort uVar4;
  undefined2 uVar5;
  ushort uVar6;
  short sVar7;
  short sVar8;
  
  if ((v_mon_enable & 0x40) != 0) {
    uVar6 = 0;
    do {
      (&v_mon_ign_cyl)[uVar6] = ~(&DAT_00cd2e)[uVar6];
      uVar6 = uVar6 + 1;
    } while (uVar6 < 4);
    if (v_mon_ign_raw != (byte)~DAT_00cacb) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
    uVar6 = (ushort)DAT_00cc34;
    uVar1 = (ushort)v_ign_map_corr;
    uVar4 = lib_map2d_u8_x8y8(0x89be,v_mon_rpm,v_mon_load_main);
    v_mon_ign_raw = lib_s16_to_s8_sat((uVar6 + uVar1 + -0x3f) - (uVar4 & 0xff));
    sVar8 = (short)(char)v_mon_ign_raw;
    DAT_00cacb = ~v_mon_ign_raw;
    if (v_mon_ign_corr != (byte)~DAT_00caca) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
    sVar2 = (short)v_ign_corr_cool;
    uVar6 = lib_map1d_u8_x8(0x89b6,v_mon_coolant);
    sVar7 = (uVar6 & 0xff) - 0x80;
    if (sVar2 < sVar7) {
      sVar7 = sVar2;
    }
    if (c_mon_ign_raw_max <= sVar8) {
      sVar8 = (short)c_mon_ign_raw_max;
    }
    uVar5 = lib_add_sat_s16(sVar8,sVar7);
    v_mon_ign_corr = lib_s16_to_s8_sat(uVar5);
    DAT_00caca = ~v_mon_ign_corr;
  }
  uVar6 = v_mon_revs;
  if (DAT_00e138 != ~DAT_00e146) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  if (((v_mon_enable & 0x40) == 0) ||
     (((v_mon_rpm < c_mon_rev_cnt_rpm_off && ((v_idle_revlim_flags & 1) == 0)) ||
      (v_mon_rpm < c_mon_rev_cnt_rpm_on)))) {
    v_idle_revlim_flags = v_idle_revlim_flags & 0xfffe;
  }
  else {
    v_idle_revlim_flags = v_idle_revlim_flags | 1;
    if (v_mon_revs != ~DAT_00e148) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
    iVar3 = (uint)v_mon_rpm * 0x10 * (uint)((ushort)c_mon_rev_inc_scale * 10);
    uVar5 = lib_div_u32_u16_rnd_sat((short)iVar3,(short)((uint)iVar3 >> 0x10),0x177);
    v_mon_revs = lib_add_sat_u16(uVar5,uVar6);
    DAT_00e148 = ~v_mon_revs;
    DAT_00e138 = lib_add_sat_u16(v_mon_revs,(ushort)c_mon_rev_ofs * 10);
    DAT_00e146 = ~DAT_00e138;
  }
  return;
}


/* ---- disassembly ----
0a7398  mov [-r0],r9
0a739a  mov [-r0],r8
0a739c  mov [-r0],r6
0a739e  jnb 0xfd5c.0x6,0x0a7470
0a73a2  mov r8,#0x0
0a73a4  LAB_0a73a4: movb RL6,[r8+#0xcd2e]
0a73a8  cplb RL6
0a73aa  movb [r8+#0xcabd],RL6
0a73ae  add r8,#0x1
0a73b0  cmp r8,#0x4
0a73b2  jmpr cc_C,0x0a73a4
0a73b4  movb RL6,0xcac2
0a73b8  movb RL1,0xcacb
0a73bc  cplb RL1
0a73be  cmpb RL6,RL1
0a73c0  jmpr cc_EQ,0x0a73c6
0a73c2  bset 0xfd94.0x7
0a73c4  bclr 0xfdfe.0xb
0a73c6  LAB_0a73c6: movbz r9,0xcc34
0a73ca  movbz r8,0xcc35
0a73ce  add r9,r8
0a73d0  sub r9,#0x3f
0a73d4  mov r12,#0x89be
0a73d8  movbz r13,0xc1e6
0a73dc  movbz r14,0xc1c2
0a73e0  calls 0x0a36bc
0a73e4  movbz r8,RL4
0a73e6  sub r9,r8
0a73e8  mov r12,r9
0a73ea  calls 0x0a4d0e
0a73ee  movbs r9,RL4
0a73f0  mov r6,r9
0a73f2  movb 0xcac2,RL6
0a73f6  mov r1,r9
0a73f8  movb RL6,RL1
0a73fa  cplb RL6
0a73fc  movb 0xcacb,RL6
0a7400  cmpb RL1,0xcac2
0a7404  jmpr cc_EQ,0x0a740a
0a7406  bset 0xfd94.0x7
0a7408  bclr 0xfdfe.0xb
0a740a  LAB_0a740a: movb RL6,0xcac1
0a740e  movb RL1,0xcaca
0a7412  cplb RL1
0a7414  cmpb RL6,RL1
0a7416  jmpr cc_EQ,0x0a741c
0a7418  bset 0xfd94.0x7
0a741a  bclr 0xfdfe.0xb
0a741c  LAB_0a741c: movbs r8,0xc1b5
0a7420  mov r12,#0x89b6
0a7424  movbz r13,0xc1f1
0a7428  calls 0x0a349a
0a742c  movbz r6,RL4
0a742e  sub r6,#0x80
0a7432  cmp r8,r6
0a7434  jmpr cc_SLT,0x0a7438
0a7436  mov r8,r6
0a7438  LAB_0a7438: movbs r12,0x3a8c
0a743c  cmp r12,r9
0a743e  jmpr cc_SLE,0x0a7442
0a7440  jmpr cc_UC,0x0a7446
0a7442  LAB_0a7442: movbs r9,0x3a8c
0a7446  LAB_0a7446: mov r6,r9
0a7448  mov r12,r6
0a744a  mov r13,r8
0a744c  calls 0x0a4270
0a7450  mov r12,r4
0a7452  calls 0x0a4d0e
0a7456  movbs r6,RL4
0a7458  movb 0xcac1,RL6
0a745c  movb RL1,RL6
0a745e  movb RL6,RL1
0a7460  cplb RL6
0a7462  movb 0xcaca,RL6
0a7466  cmpb RL1,0xcac1
0a746a  jmpr cc_EQ,0x0a7470
0a746c  bset 0xfd94.0x7
0a746e  bclr 0xfdfe.0xb
0a7470  LAB_0a7470: mov r8,0xe138
0a7474  mov r9,0xe146
0a7478  cpl r9
0a747a  cmp r8,r9
0a747c  jmpr cc_EQ,0x0a7482
0a747e  bset 0xfd94.0x7
0a7480  bclr 0xfdfe.0xb
0a7482  LAB_0a7482: jnb 0xfd5c.0x6,0x0a752a
0a7486  movb RL6,0xc1e6
0a748a  cmpb RL6,0x3a39
0a748e  jmpr cc_NC,0x0a7494
0a7490  jnb 0xfd5e.0x0,0x0a752a
0a7494  LAB_0a7494: movb RL6,0xc1e6
0a7498  cmpb RL6,0x3a38
0a749c  jmpa cc_C,0x0a752a
0a74a0  bset 0xfd5e.0x0
0a74a2  mov r8,0xe158
0a74a6  mov r9,0xe158
0a74aa  mov r6,0xe148
0a74ae  cpl r6
0a74b0  cmp r9,r6
0a74b2  jmpr cc_EQ,0x0a74b8
0a74b4  bset 0xfd94.0x7
0a74b6  bclr 0xfdfe.0xb
0a74b8  LAB_0a74b8: movbz r12,0xc1e6
0a74bc  shl r12,#0x2
0a74be  shl r12,#0x2
0a74c0  movbz r9,0x3a25
0a74c4  mov r6,r9
0a74c6  shl r6,#0x2
0a74c8  add r6,r9
0a74ca  shl r6,#0x1
0a74cc  mulu r12,r6
0a74ce  mov r13,0xfe0c
0a74d2  mov r12,0xfe0e
0a74d6  mov r14,#0x177
0a74da  calls 0x0a4528
0a74de  mov r12,r4
0a74e0  mov r13,r8
0a74e2  calls 0x0a42e6
0a74e6  mov r8,r4
0a74e8  mov 0xe158,r8
0a74ec  mov r9,r8
0a74ee  cpl r9
0a74f0  mov 0xe148,r9
0a74f4  cmp r8,0xe158
0a74f8  jmpr cc_EQ,0x0a74fe
0a74fa  bset 0xfd94.0x7
0a74fc  bclr 0xfdfe.0xb
0a74fe  LAB_0a74fe: mov r12,r8
0a7500  movbz r9,0x3a26
0a7504  mov r13,r9
0a7506  shl r13,#0x2
0a7508  add r13,r9
0a750a  shl r13,#0x1
0a750c  calls 0x0a42e6
0a7510  mov r8,r4
0a7512  mov 0xe138,r8
0a7516  mov r9,r8
0a7518  cpl r9
0a751a  mov 0xe146,r9
0a751e  cmp r8,0xe138
0a7522  jmpr cc_EQ,0x0a752c
0a7524  bset 0xfd94.0x7
0a7526  bclr 0xfdfe.0xb
0a7528  jmpr cc_UC,0x0a752c
0a752a  LAB_0a752a: bclr 0xfd5e.0x0
0a752c  LAB_0a752c: mov r6,[r0+]
0a752e  mov r8,[r0+]
0a7530  mov r9,[r0+]
0a7532  rets
*/
