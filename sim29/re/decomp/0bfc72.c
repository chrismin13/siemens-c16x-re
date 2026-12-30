// knk_ic_cfg_bank2 @ 0bfc72  (286 bytes)

/* Configures knock IC integrator time (0xFA33C), bandpass (0xF59C2), gain (0bfd90), gain adapt &
   window (bank 2, called from 0c261c) */

void knk_ic_cfg_bank2(void)

{
  short sVar1;
  byte bVar2;
  char cVar3;
  undefined1 uVar4;
  byte bVar5;
  
  sVar1 = v_knk_gain_adapt_err;
  if (sVar1 != 0) {
    if (sVar1 < 1) {
      cVar3 = lib_sub_s8_u8_sat_s8((short)(char)(&v_knk_ic_gain_adapt)[v_knk_cyl_idx],1);
    }
    else {
      cVar3 = lib_add_u8_s8_sat_s8(1,(short)(char)(&v_knk_ic_gain_adapt)[v_knk_cyl_idx]);
    }
    cVar3 = lib_clamp_s8((short)cVar3,(short)c_knk_gain_adapt_min_b2,(short)c_knk_gain_adapt_max_b2)
    ;
    sys_ram_csum_write_u8(v_knk_cyl_idx + 0xe794,(short)cVar3);
  }
  uVar4 = v_rpm_u8;
  lib_axis_set_a_u8(0x12e1,0x3d,uVar4);
  uVar4 = lib_split1d_u8(0x233c,0x3e);
  DAT_00e240 = uVar4;
  (&v_knk_ic_int_cyl)[v_knk_cyl_idx] = uVar4;
  bVar5 = DAT_00e203;
  v_knk_ic_int_active = (&v_knk_ic_int_cyl)[bVar5];
  DAT_00e241 = 0;
  (&UNK_00e236)[v_knk_cyl_idx] = 0;
  bVar5 = DAT_00e203;
  v_knk_ic_bank_sel = (&UNK_00e236)[bVar5];
  uVar4 = v_rpm_u8;
  lib_axis_idx_a_u8(0x12f7,0x3d,uVar4);
  bVar5 = lib_split1d_step_u8((short)&DAT_0f19c2,0x3d);
  if (0x3e < bVar5) {
    bVar5 = 0x3f;
  }
  (&v_knk_ic_bp_cyl)[v_knk_cyl_idx] = bVar5;
  bVar5 = DAT_00e203;
  v_knk_ic_bp_active = (&v_knk_ic_bp_cyl)[bVar5];
  knk_ic_gain_lookup();
  (&v_knk_win_start_cyl)[v_knk_cyl_idx] = c_knk_win_start;
  (&v_knk_win_len_cyl)[v_knk_cyl_idx] = c_knk_win_len;
  bVar5 = DAT_00e203;
  bVar2 = DAT_00e203;
  knk_window_angle_set((&v_knk_win_start_cyl)[bVar5],(&v_knk_win_len_cyl)[bVar2]);
  return;
}


/* ---- disassembly ----
0bfc72  mov [-r0],r7
0bfc74  mov [-r0],r6
0bfc76  mov r4,0xcdf8
0bfc7a  cmp r4,#0x0
0bfc7c  jmpr cc_EQ,0x0bfcc6
0bfc7e  cmp r4,#0x0
0bfc80  jmpr cc_SLE,0x0bfc96
0bfc82  mov r12,#0x1
0bfc84  movbz r5,0xf429
0bfc88  movb RL4,[r5+#0xe794]
0bfc8c  movbs r13,RL4
0bfc8e  calls 0x0984a0
0bfc92  movb RL7,RL4
0bfc94  jmpr cc_UC,0x0bfca8
0bfc96  LAB_0bfc96: movbz r4,0xf429
0bfc9a  movb RL5,[r4+#0xe794]
0bfc9e  movbs r12,RL5
0bfca0  mov r13,#0x1
0bfca2  calls 0x09908c
0bfca6  movb RL7,RL4
0bfca8  LAB_0bfca8: movbs r12,RL7
0bfcaa  movbs r13,0x1ab7
0bfcae  movbs r14,0x1ab5
0bfcb2  calls 0x098a60
0bfcb6  movbs r13,RL4
0bfcb8  mov r12,#0xe794
0bfcbc  movbz r4,0xf429
0bfcc0  add r12,r4
0bfcc2  calls 0x09aa26
0bfcc6  LAB_0bfcc6: mov r12,#0x12e1
0bfcca  mov r13,#0x3d
0bfcce  movbz r14,0xe2c0
0bfcd2  calls 0x0973ea
0bfcd6  mov r12,#0x233c
0bfcda  mov r13,#0x3e
0bfcde  calls 0x0975ec
0bfce2  movb 0xe240,RL4
0bfce6  movbz r5,0xf429
0bfcea  movb [r5+#0xe23a],RL4
0bfcee  movbz r4,0xe203
0bfcf2  movb RL5,[r4+#0xe23a]
0bfcf6  movb 0xf4fc,RL5
0bfcfa  movb 0xe241,0xff1c
0bfcfe  movb RL4,#0x0
0bfd00  movbz r5,0xf429
0bfd04  movb [r5+#0xe236],RL4
0bfd08  movbz r4,0xe203
0bfd0c  movb RL5,[r4+#0xe236]
0bfd10  movb 0xf4f9,RL5
0bfd14  mov r12,#0x12f7
0bfd18  mov r13,#0x3d
0bfd1c  movbz r14,0xe2c0
0bfd20  calls 0x097756
0bfd24  mov r12,#0x19c2
0bfd28  mov r13,#0x3d
0bfd2c  calls 0x097722
0bfd30  movb RL6,RL4
0bfd32  cmpb RL6,#0x3f
0bfd36  jmpr cc_NC,0x0bfd3e
0bfd38  jmpr cc_UC,0x0bfd3a
0bfd3a  LAB_0bfd3a: movb RL4,RL6
0bfd3c  jmpr cc_UC,0x0bfd42
0bfd3e  LAB_0bfd3e: movb RL4,#0x3f
0bfd42  LAB_0bfd42: movbz r5,0xf429
0bfd46  movb [r5+#0xe226],RL4
0bfd4a  movbz r4,0xe203
0bfd4e  movb RL5,[r4+#0xe226]
0bfd52  movb 0xf4fa,RL5
0bfd56  calls 0x0bfd90
0bfd5a  movb RL4,0x1af8
0bfd5e  movbz r5,0xf429
0bfd62  movb [r5+#0xe22a],RL4
0bfd66  movb RL4,0x1af9
0bfd6a  movbz r5,0xf429
0bfd6e  movb [r5+#0xe22e],RL4
0bfd72  movbz r4,0xe203
0bfd76  movb RL5,[r4+#0xe22a]
0bfd7a  movbz r12,RL5
0bfd7c  movbz r4,0xe203
0bfd80  movb RL5,[r4+#0xe22e]
0bfd84  movbz r13,RL5
0bfd86  calls 0x0e68b6
0bfd8a  mov r6,[r0+]
0bfd8c  mov r7,[r0+]
0bfd8e  rets
*/
