// knk_ic_cfg_bank1 @ 0bfb52  (288 bytes)

/* Configures knock IC integrator time (0xFA32C), bandpass (0xF59C0), gain (0bfd90), gain adapt
   (0xE794 clamped [-15,+30] Focus / [-20,+20] Caterham) & window (bank 1) */

void knk_ic_cfg_bank1(void)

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
    cVar3 = lib_clamp_s8((short)cVar3,(short)c_knk_gain_adapt_min_b1,(short)c_knk_gain_adapt_max_b1)
    ;
    sys_ram_csum_write_u8(v_knk_cyl_idx + 0xe794,(short)cVar3);
  }
  uVar4 = v_rpm_u8;
  lib_axis_set_a_u8(0x12e1,0x3d,uVar4);
  uVar4 = lib_split1d_u8(0x232c,0x3e);
  DAT_00e23e = uVar4;
  (&v_knk_ic_int_cyl)[v_knk_cyl_idx] = uVar4;
  bVar5 = DAT_00e203;
  v_knk_ic_int_active = (&v_knk_ic_int_cyl)[bVar5];
  DAT_00e23f = 1;
  (&UNK_00e236)[v_knk_cyl_idx] = 1;
  bVar5 = DAT_00e203;
  v_knk_ic_bank_sel = (&UNK_00e236)[bVar5];
  uVar4 = v_rpm_u8;
  lib_axis_idx_a_u8(0x12f7,0x3d,uVar4);
  bVar5 = lib_split1d_step_u8((short)&DAT_0f19c0,0x3d);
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
0bfb52  mov [-r0],r7
0bfb54  mov [-r0],r6
0bfb56  mov r4,0xcdf8
0bfb5a  cmp r4,#0x0
0bfb5c  jmpr cc_EQ,0x0bfba6
0bfb5e  cmp r4,#0x0
0bfb60  jmpr cc_SLE,0x0bfb76
0bfb62  mov r12,#0x1
0bfb64  movbz r5,0xf429
0bfb68  movb RL4,[r5+#0xe794]
0bfb6c  movbs r13,RL4
0bfb6e  calls 0x0984a0
0bfb72  movb RL7,RL4
0bfb74  jmpr cc_UC,0x0bfb88
0bfb76  LAB_0bfb76: movbz r4,0xf429
0bfb7a  movb RL5,[r4+#0xe794]
0bfb7e  movbs r12,RL5
0bfb80  mov r13,#0x1
0bfb82  calls 0x09908c
0bfb86  movb RL7,RL4
0bfb88  LAB_0bfb88: movbs r12,RL7
0bfb8a  movbs r13,0x1ab6
0bfb8e  movbs r14,0x1ab4
0bfb92  calls 0x098a60
0bfb96  movbs r13,RL4
0bfb98  mov r12,#0xe794
0bfb9c  movbz r4,0xf429
0bfba0  add r12,r4
0bfba2  calls 0x09aa26
0bfba6  LAB_0bfba6: mov r12,#0x12e1
0bfbaa  mov r13,#0x3d
0bfbae  movbz r14,0xe2c0
0bfbb2  calls 0x0973ea
0bfbb6  mov r12,#0x232c
0bfbba  mov r13,#0x3e
0bfbbe  calls 0x0975ec
0bfbc2  movb 0xe23e,RL4
0bfbc6  movbz r5,0xf429
0bfbca  movb [r5+#0xe23a],RL4
0bfbce  movbz r4,0xe203
0bfbd2  movb RL5,[r4+#0xe23a]
0bfbd6  movb 0xf4fc,RL5
0bfbda  movb RL4,#0x1
0bfbdc  movb 0xe23f,RL4
0bfbe0  movb RL3,#0x1
0bfbe2  movbz r4,0xf429
0bfbe6  movb [r4+#0xe236],RL3
0bfbea  movbz r4,0xe203
0bfbee  movb RL5,[r4+#0xe236]
0bfbf2  movb 0xf4f9,RL5
0bfbf6  mov r12,#0x12f7
0bfbfa  mov r13,#0x3d
0bfbfe  movbz r14,0xe2c0
0bfc02  calls 0x097756
0bfc06  mov r12,#0x19c0
0bfc0a  mov r13,#0x3d
0bfc0e  calls 0x097722
0bfc12  movb RL6,RL4
0bfc14  cmpb RL6,#0x3f
0bfc18  jmpr cc_NC,0x0bfc20
0bfc1a  jmpr cc_UC,0x0bfc1c
0bfc1c  LAB_0bfc1c: movb RL4,RL6
0bfc1e  jmpr cc_UC,0x0bfc24
0bfc20  LAB_0bfc20: movb RL4,#0x3f
0bfc24  LAB_0bfc24: movbz r5,0xf429
0bfc28  movb [r5+#0xe226],RL4
0bfc2c  movbz r4,0xe203
0bfc30  movb RL5,[r4+#0xe226]
0bfc34  movb 0xf4fa,RL5
0bfc38  calls 0x0bfd90
0bfc3c  movb RL4,0x1af8
0bfc40  movbz r5,0xf429
0bfc44  movb [r5+#0xe22a],RL4
0bfc48  movb RL4,0x1af9
0bfc4c  movbz r5,0xf429
0bfc50  movb [r5+#0xe22e],RL4
0bfc54  movbz r4,0xe203
0bfc58  movb RL5,[r4+#0xe22a]
0bfc5c  movbz r12,RL5
0bfc5e  movbz r4,0xe203
0bfc62  movb RL5,[r4+#0xe22e]
0bfc66  movbz r13,RL5
0bfc68  calls 0x0e68b6
0bfc6c  mov r6,[r0+]
0bfc6e  mov r7,[r0+]
0bfc70  rets
*/
