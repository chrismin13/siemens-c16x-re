// tq_lam_eff_calc @ 0aab24  (276 bytes)

/* CORRECTS tq_ign_eff_calc in 11_tq.tsv: efficiency of mixture, not spark: inputs are lambda words
   (1024 = 1.0) E4FA/E74E/E4FC/E4FE against optimum lambda 0xCFDC (870); curve 0x78A98 */

void tq_lam_eff_calc(void)

{
  ushort uVar1;
  
  lib_axis_set_a_u8(0x526,0x1d,v_rpm32);
  lib_axis_set_b_u8(0x52d,0x1d,v_air_charge_pred._1_1_);
  DAT_00cfe0 = lib_split2d_u16(0xa34,0x1f);
  uVar1 = lib_add_u16_s16_sat_u16(DAT_00cfe0,DAT_00cfe2);
  v_tq_lam_opt = uVar1;
  if (0x7ffe < uVar1) {
    v_tq_lam_opt = 0x7fff;
  }
  DAT_00cfe4 = lib_sub_u16_sat_s16(DAT_00e4fa,uVar1);
  lib_axis_set_a_u16(0xa9c,0x1d,DAT_00cfe4 + -0x8000);
  v_tq_lam_eff_base = lib_split1d_u16(0xa98,0x1e);
  DAT_00cfe6 = lib_sub_u16_sat_s16(v_lam_w,uVar1);
  lib_axis_set_a_u16(0xa9c,0x1d,DAT_00cfe6 + -0x8000);
  v_tq_lam_eff = lib_split1d_u16(0xa98,0x1e);
  DAT_00cfe8 = lib_sub_u16_sat_s16(DAT_00e4fc,uVar1);
  lib_axis_set_a_u16(0xa9c,0x1d,DAT_00cfe8 + -0x8000);
  DAT_00cfda = lib_split1d_u16(0xa98,0x1e);
  DAT_00cfea = lib_sub_u16_sat_s16(DAT_00e4fe,uVar1);
  lib_axis_set_a_u16(0xa9c,0x1d,DAT_00cfea + -0x8000);
  DAT_00cfde = lib_split1d_u16(0xa98,0x1e);
  return;
}


/* ---- disassembly ----
0aab24  mov [-r0],r8
0aab26  mov r12,#0x526
0aab2a  mov r13,#0x1d
0aab2e  movbz r14,0xcada
0aab32  calls 0x0a3002
0aab36  mov r12,#0x52d
0aab3a  mov r13,#0x1d
0aab3e  movbz r14,0xd6df
0aab42  calls 0x0a3058
0aab46  mov r12,#0xa34
0aab4a  mov r13,#0x1f
0aab4e  calls 0x0a3296
0aab52  mov 0xcfe0,r4
0aab56  mov r12,r4
0aab58  mov r13,0xcfe2
0aab5c  calls 0x0a42f4
0aab60  mov r8,r4
0aab62  cmp r8,#0x7fff
0aab66  jmpr cc_NC,0x0aab6c
0aab68  mov r12,r8
0aab6a  jmpr cc_UC,0x0aab70
0aab6c  LAB_0aab6c: mov r12,#0x7fff
0aab70  LAB_0aab70: mov 0xcfdc,r12
0aab74  mov r12,0xe4fa
0aab78  mov r13,r8
0aab7a  calls 0x0a4e66
0aab7e  mov 0xcfe4,r4
0aab82  mov r12,#0xa9c
0aab86  mov r13,#0x1d
0aab8a  mov r14,r4
0aab8c  add r14,#0x8000
0aab90  calls 0x0a30b6
0aab94  mov r12,#0xa98
0aab98  mov r13,#0x1e
0aab9c  calls 0x0a31a0
0aaba0  mov 0xcfd6,r4
0aaba4  mov r12,0xe74e
0aaba8  mov r13,r8
0aabaa  calls 0x0a4e66
0aabae  mov 0xcfe6,r4
0aabb2  mov r12,#0xa9c
0aabb6  mov r13,#0x1d
0aabba  mov r14,r4
0aabbc  add r14,#0x8000
0aabc0  calls 0x0a30b6
0aabc4  mov r12,#0xa98
0aabc8  mov r13,#0x1e
0aabcc  calls 0x0a31a0
0aabd0  mov 0xcfd8,r4
0aabd4  mov r12,0xe4fc
0aabd8  mov r13,r8
0aabda  calls 0x0a4e66
0aabde  mov 0xcfe8,r4
0aabe2  mov r12,#0xa9c
0aabe6  mov r13,#0x1d
0aabea  mov r14,r4
0aabec  add r14,#0x8000
0aabf0  calls 0x0a30b6
0aabf4  mov r12,#0xa98
0aabf8  mov r13,#0x1e
0aabfc  calls 0x0a31a0
0aac00  mov 0xcfda,r4
0aac04  mov r12,0xe4fe
0aac08  mov r13,r8
0aac0a  calls 0x0a4e66
0aac0e  mov 0xcfea,r4
0aac12  mov r12,#0xa9c
0aac16  mov r13,#0x1d
0aac1a  mov r14,r4
0aac1c  add r14,#0x8000
0aac20  calls 0x0a30b6
0aac24  mov r12,#0xa98
0aac28  mov r13,#0x1e
0aac2c  calls 0x0a31a0
0aac30  mov 0xcfde,r4
0aac34  mov r8,[r0+]
0aac36  rets
*/
