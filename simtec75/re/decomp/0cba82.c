// sys_ols_task_1s @ 0cba82  (1166 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* task 0x6D (1 s, gated by 0xFD74.14): GM/Opel Oil Life System (flexible service interval) updating
   days, revs, distance, fuel and temp penalties */

void sys_ols_task_1s(void)

{
  bool bVar1;
  bool bVar2;
  ushort uVar3;
  byte bVar4;
  ushort uVar5;
  undefined2 uVar6;
  
  if (v_ols_cmd == -2) {
    v_diag_ign_flags = v_diag_ign_flags & 0xffbf;
    v_ols_limit_mask = 0;
    DAT_00cb2d = '\0';
    DAT_00e418 = 0;
    v_ols_life_pct = 0;
    DAT_00cb2e = 0;
    v_ols_rem_fuel2 = 0;
    v_ols_rem_fuel1 = 0;
    _DAT_00e69c = 0;
    _DAT_00e69e = 0;
    _DAT_00e698 = 0;
    _DAT_00e69a = 0;
    v_ols_rem_days = 0;
    v_ols_rem_dist = 0;
    v_misf_ols_ped_flags = v_misf_ols_ped_flags & 0xfe7f;
    bVar4 = 0;
    do {
      (&v_ols_diag_pcts)[bVar4] = 0;
      bVar4 = bVar4 + 1;
    } while (bVar4 < 8);
    DAT_00cb1c = (byte)(v_odometer_lo >> 0xb) | (byte)((v_odometer_hi << 0xd) >> 8);
    v_ols_hist_bytes = (undefined1)(v_odometer_hi >> 3);
    DAT_00cb1d = (undefined1)(v_odometer_lo >> 3);
    bVar4 = 3;
    do {
      (&v_ols_hist_bytes)[bVar4] = 0xff;
      bVar4 = bVar4 + 1;
    } while (bVar4 < 6);
    goto LAB_0cbf08;
  }
  if ((v_pwr_flags & 0x800) == 0) {
    if ((((((v_misf_ols_ped_flags & 0x200) != 0) && ((v_misf_ols_ped_flags & 0x800) == 0)) &&
         (DAT_00cb31 = v_ect, v_ect_start_copy <= c_ols_coldstart_tstart)) &&
        ((v_ect <= c_ols_coldstart_ect && (DAT_00e42a != 0 || 1 < DAT_00e428)))) &&
       (v_ols_rem_fuel2 != 0)) {
      v_ols_rem_fuel2 = v_ols_rem_fuel2 + -1;
      v_misf_ols_ped_flags = v_misf_ols_ped_flags | 0x800;
    }
    goto LAB_0cbf08;
  }
  bVar2 = false;
  if (((v_diag_ign_flags & 0x40) != 0) ||
     ((((DAT_00fd32 & 0x8000) != 0 && ((v_misf_ols_ped_flags & 0x400) == 0)) &&
      ((c_ols_can_reset_en != '\0' && ((v_rpm == 0 && ((v_drv_flags & 0x100) != 0)))))))) {
    if (v_ols_cmd == -1) {
      sys_ols_reset_pct(100);
      v_ols_cmd = 'd';
    }
    else {
      sys_ols_reset_pct(v_ols_cmd);
    }
    bVar2 = true;
    sys_ols_calc_remaining();
    DAT_00cb1c = (byte)(v_odometer_lo >> 0xb) | (byte)((v_odometer_hi << 0xd) >> 8);
    v_ols_hist_bytes = (undefined1)(v_odometer_hi >> 3);
    DAT_00cb1d = (undefined1)(v_odometer_lo >> 3);
    v_nvm_reset_mask_a = v_nvm_reset_mask_a | 0x2000;
    sens_oil_lvl_nvm_load(v_odometer_hi >> 0xb);
    v_nvm_reset_mask_a = v_nvm_reset_mask_a & 0xdfff;
    v_diag_ign_flags = v_diag_ign_flags & 0xffbf;
  }
  uVar5 = v_misf_ols_ped_flags & 0xfbff | (DAT_00fd32 >> 0xf) << 10;
  uVar3 = v_misf_ols_ped_flags & 0x2000;
  v_misf_ols_ped_flags = uVar5;
  if (((uVar3 == 0) && ((v_can_flags & 0x2000) != 0)) &&
     (v_misf_ols_ped_flags = uVar5 | 0x2000, DAT_00e420 < DAT_00d14c)) {
    DAT_00e420 = DAT_00d14c;
  }
  v_ols_rem_dist = lib_sub_sat_u16(DAT_00e420);
  if ((v_eng_flags & 1) == 0) {
    uVar5 = lib_map1d_u8_x8(0xa040,v_oil_temp);
    uVar6 = lib_mul_u16_shr8_sat(v_ols_rev_cnt_lo - DAT_00e430,(uVar5 & 0xff) << 4);
    DAT_00e42c = lib_add_sat_u16(DAT_00e42c,uVar6);
    DAT_00e430 = v_ols_rev_cnt_lo;
    DAT_00e432 = DAT_00e6e6;
    if (c_ols_rev_block <= DAT_00e42c) {
      if (v_ols_rem_days != 0) {
        v_ols_rem_days = v_ols_rem_days + -1;
      }
      DAT_00e42c = DAT_00e42c - c_ols_rev_block;
    }
    DAT_00e428 = v_odometer_lo - DAT_00e422;
    DAT_00e42a = (v_odometer_hi - DAT_00e424) - (ushort)(v_odometer_lo < DAT_00e422);
    if ((((v_misf_ols_ped_flags & 0x1000) == 0) && (v_ect_start_copy <= c_ols_shorttrip_tstart)) &&
       ((DAT_00e42a != 0 || 1 < DAT_00e428 && (v_ols_rem_fuel1 != 0)))) {
      v_ols_rem_fuel1 = v_ols_rem_fuel1 + -1;
      v_misf_ols_ped_flags = v_misf_ols_ped_flags | 0x1000;
    }
    if (((c_ols_overheat_en != '\0') && (c_ols_overheat_ect <= v_ect)) &&
       ((v_flt_present_bits & 0x80) == 0)) {
      if (DAT_00cb33 < c_ols_overheat_tmr) {
        DAT_00cb33 = DAT_00cb33 + 1;
        goto LAB_0cbc22;
      }
      v_ols_rem_fuel2 = 0;
      v_ols_limit_mask = v_ols_limit_mask | 0x40;
    }
    DAT_00cb33 = 0;
  }
LAB_0cbc22:
  if (((v_misf_ols_ped_flags & 0x2000) != 0) &&
     (((c_ols_days_cb2e_zero <= DAT_00e420 &&
       (c_ols_dist_aged_km >> 0xd < _DAT_00e69a ||
        c_ols_dist_aged_km >> 0xd == _DAT_00e69a && c_ols_dist_aged_km * 8 < _DAT_00e698)) ||
      ((v_ols_limit_mask & 0x80) != 0)))) {
    DAT_00cb2e = 0;
  }
  sys_ols_calc_remaining();
  bVar1 = false;
  if (DAT_00e420 < c_ols_min_days_warn) {
    if (((v_ols_limit_mask & 0x40) != 0) || (DAT_00cb2d == '\0')) {
LAB_0cbc92:
      bVar1 = true;
    }
  }
  else {
    if ((v_ols_life_pct <= c_ols_warn_thr_b) && (c_ols_low_warn_en != '\0')) {
      v_misf_ols_ped_flags = v_misf_ols_ped_flags | 0x100;
    }
    if (v_ols_life_pct <= c_ols_warn_thr_a) goto LAB_0cbc92;
  }
  if ((bVar1) && ((v_misf_ols_ped_flags & 0x80) == 0)) {
    bVar4 = 1;
    do {
      if (((ushort)v_ols_limit_mask & 0x40 >> (ushort)bVar4) != 0) {
        *(byte *)((uint3)(bVar4 + 0xcb22 & 0x3fff) + 0x70000) =
             *(byte *)((uint3)(bVar4 + 0xcb22 & 0x3fff) + 0x70000) | 0x80;
      }
      bVar4 = bVar4 + 1;
    } while (bVar4 < 6);
    DAT_00cb28 = DAT_00cb28 | 0x80;
    DAT_00cb1f = (byte)(v_odometer_lo >> 0xb) | (byte)((v_odometer_hi << 0xd) >> 8);
    DAT_00cb1e = (undefined1)(v_odometer_hi >> 3);
    DAT_00cb20 = (undefined1)(v_odometer_lo >> 3);
    v_misf_ols_ped_flags = v_misf_ols_ped_flags | 0x180;
  }
  if (bVar2) {
    bVar4 = 0;
    do {
      (&v_ols_diag_pcts)[bVar4] = 0;
      bVar4 = bVar4 + 1;
    } while (bVar4 < 8);
  }
  else {
    v_ols_diag_pcts = 5;
    bVar4 = 1;
    do {
      *(byte *)((uint3)(bVar4 + 0xcb22 & 0x3fff) + 0x70000) =
           *(byte *)((uint3)(bVar4 + 0xcb22 & 0x3fff) + 0x70000) & 0x80;
      bVar4 = bVar4 + 1;
    } while (bVar4 < 7);
    if (DAT_00cb2c == -1) {
      DAT_00cb23 = DAT_00cb23 | 100;
    }
    else {
      bVar4 = lib_mul_u8_shr8(100,DAT_00cb2c + '\x01');
      DAT_00cb23 = DAT_00cb23 | bVar4;
    }
    if (DAT_00cb2b == -1) {
      DAT_00cb24 = DAT_00cb24 | 100;
    }
    else {
      bVar4 = lib_mul_u8_shr8(100,DAT_00cb2b + '\x01');
      DAT_00cb24 = DAT_00cb24 | bVar4;
    }
    if (DAT_00cb2a == -1) {
      DAT_00cb25 = DAT_00cb25 | 100;
    }
    else {
      bVar4 = lib_mul_u8_shr8(100,DAT_00cb2a + '\x01');
      DAT_00cb25 = DAT_00cb25 | bVar4;
    }
    if (DAT_00cb2d == -1) {
      DAT_00cb26 = DAT_00cb26 | 100;
    }
    else {
      bVar4 = lib_mul_u8_shr8(100,DAT_00cb2d + '\x01');
      DAT_00cb26 = DAT_00cb26 | bVar4;
    }
    if (DAT_00cb2f == -1) {
      DAT_00cb27 = DAT_00cb27 | 100;
    }
    else {
      bVar4 = lib_mul_u8_shr8(100,DAT_00cb2f + '\x01');
      DAT_00cb27 = DAT_00cb27 | bVar4;
    }
    if (v_ols_life_pct == 0xff) {
      DAT_00cb28 = DAT_00cb28 | 100;
    }
    else {
      bVar4 = lib_mul_u8_shr8(100,v_ols_life_pct + 1);
      DAT_00cb28 = DAT_00cb28 | bVar4;
    }
    DAT_00cb29 = 0x7f;
  }
LAB_0cbf08:
  v_misf_ols_ped_flags = v_misf_ols_ped_flags & 0xfdff | ((v_pwr_flags & 0x800) >> 0xb) << 9;
  return;
}


/* ---- disassembly ----
0cba82  mov [-r0],r8
0cba84  movb RL1,0xc901
0cba88  cmpb RL1,#0xfe
0cba8c  jmpa cc_EQ,0x0cbe6e
0cba90  jb 0xfd8a.0xb,0x0cba98
0cba94  jmpa cc_UC,0x0cbe28
0cba98  LAB_0cba98: bclr r8.0xf
0cba9a  jb 0xfd4a.0x6,0x0cbaba
0cba9e  jnb 0xfd32.0xf,0x0cbb34
0cbaa2  jb 0xfd64.0xa,0x0cbb34
0cbaa6  movb RL2,0x488
0cbaaa  jmpa cc_EQ,0x0cbb34
0cbaae  mov r12,0xe15a
0cbab2  jmpa cc_NE,0x0cbb34
0cbab6  jnb 0xfd40.0x8,0x0cbb34
0cbaba  LAB_0cbaba: movb RL1,0xc901
0cbabe  cmpb RL1,#0xff
0cbac2  jmpr cc_NE,0x0cbad6
0cbac4  mov r12,#0x64
0cbac8  calls 0x0cc30e
0cbacc  movb RL1,#0x64
0cbad0  movb 0xc901,RL1
0cbad4  jmpr cc_UC,0x0cbade
0cbad6  LAB_0cbad6: movbz r12,0xc901
0cbada  calls 0x0cc30e
0cbade  LAB_0cbade: bset r8.0xf
0cbae0  calls 0x0cc3be
0cbae4  mov r12,0xe6a6
0cbae8  mov r13,0xe6a8
0cbaec  mov r14,r13
0cbaee  shr r12,#0x3
0cbaf0  shr r13,#0x3
0cbaf2  shl r14,#0xd
0cbaf4  or r12,r14
0cbaf6  mov r14,r12
0cbaf8  mov r14,r13
0cbafa  mov r15,0xff1c
0cbafe  mov r1,r14
0cbb00  movb 0xcb1b,RL1
0cbb04  mov r14,r12
0cbb06  mov r15,r13
0cbb08  mov r2,r15
0cbb0a  shr r14,#0x8
0cbb0c  shr r15,#0x8
0cbb0e  shl r2,#0x8
0cbb10  or r14,r2
0cbb12  mov r2,r14
0cbb14  movb 0xcb1c,RL2
0cbb18  mov r3,r12
0cbb1a  movb 0xcb1d,RL3
0cbb1e  mov r12,#0x2000
0cbb22  or 0xe776,r12
0cbb26  calls 0x0c3b70
0cbb2a  mov r12,#0xdfff
0cbb2e  and 0xe776,r12
0cbb32  bclr 0xfd4a.0x6
0cbb34  LAB_0cbb34: bmov 0xfd64.0xa,0xfd32.0xf
0cbb38  jb 0xfd64.0xd,0x0cbb50
0cbb3c  jnb 0xfd36.0xd,0x0cbb50
0cbb40  bset 0xfd64.0xd
0cbb42  mov r12,0xd14c
0cbb46  cmp r12,0xe420
0cbb4a  jmpr cc_ULE,0x0cbb50
0cbb4c  mov 0xe420,r12
0cbb50  LAB_0cbb50: mov r12,0xe434
0cbb54  mov r13,0xe420
0cbb58  calls 0x0a4eb2
0cbb5c  mov 0xe426,r4
0cbb60  jb 0xfdbe.0x0,0x0cbc22
0cbb64  mov r12,#0xa040
0cbb68  movbz r13,0xcb19
0cbb6c  calls 0x0a349a
0cbb70  movbz r13,RL4
0cbb72  shl r13,#0x4
0cbb74  mov r12,0xe6e4
0cbb78  sub r12,0xe430
0cbb7c  calls 0x0a4b02
0cbb80  mov r13,r4
0cbb82  mov r12,0xe42c
0cbb86  calls 0x0a42e6
0cbb8a  mov 0xe42c,r4
0cbb8e  mov r12,0xe6e4
0cbb92  mov r13,0xe6e6
0cbb96  mov 0xe430,r12
0cbb9a  mov 0xe432,r13
0cbb9e  cmp r4,0x6cc
0cbba2  jmpr cc_C,0x0cbbb6
0cbba4  mov r14,0xe42e
0cbba8  jmpr cc_EQ,0x0cbbae
0cbbaa  add 0xe42e,0xff1e
0cbbae  LAB_0cbbae: mov r12,0x6cc
0cbbb2  sub 0xe42c,r12
0cbbb6  LAB_0cbbb6: mov r12,0xe6a6
0cbbba  mov r13,0xe6a8
0cbbbe  sub r12,0xe422
0cbbc2  subc r13,0xe424
0cbbc6  mov 0xe428,r12
0cbbca  mov 0xe42a,r13
0cbbce  jb 0xfd64.0xc,0x0cbbee
0cbbd2  movb RL1,0xcb32
0cbbd6  cmpb RL1,0x365
0cbbda  jmpr cc_UGT,0x0cbbee
0cbbdc  sub r12,#0x2
0cbbde  subc r13,#0x0
0cbbe0  jmpr cc_C,0x0cbbee
0cbbe2  mov r12,0xe41c
0cbbe6  jmpr cc_EQ,0x0cbbee
0cbbe8  add 0xe41c,0xff1e
0cbbec  bset 0xfd64.0xc
0cbbee  LAB_0cbbee: movb RL1,0x4b4
0cbbf2  jmpr cc_EQ,0x0cbc1e
0cbbf4  movb RL2,0xcb55
0cbbf8  cmpb RL2,0x2a8
0cbbfc  jmpr cc_C,0x0cbc1e
0cbbfe  jb 0xfd9e.0x7,0x0cbc1e
0cbc02  movb RL3,0xcb33
0cbc06  cmpb RL3,0x343
0cbc0a  jmpr cc_NC,0x0cbc12
0cbc0c  subb 0xcb33,0xff1e
0cbc10  jmpr cc_UC,0x0cbc22
0cbc12  LAB_0cbc12: mov 0xe41a,0xff1c
0cbc16  movb RL1,#0x40
0cbc1a  orb 0xcb30,RL1
0cbc1e  LAB_0cbc1e: movb 0xcb33,0xff1c
0cbc22  LAB_0cbc22: jnb 0xfd64.0xd,0x0cbc56
0cbc26  mov r12,0xe420
0cbc2a  cmp r12,0x774
0cbc2e  jmpr cc_C,0x0cbc4a
0cbc30  mov r13,0x56c
0cbc34  mov r14,#0x0
0cbc36  mov r15,r13
0cbc38  shl r13,#0x3
0cbc3a  shl r14,#0x3
0cbc3c  shr r15,#0xd
0cbc3e  or r14,r15
0cbc40  sub r13,0xe698
0cbc44  subc r14,0xe69a
0cbc48  jmpr cc_C,0x0cbc52
0cbc4a  LAB_0cbc4a: movb RL1,0xcb30
0cbc4e  jnb r1.0x7,0x0cbc56
0cbc52  LAB_0cbc52: movb 0xcb2e,0xff1c
0cbc56  LAB_0cbc56: calls 0x0cc3be
0cbc5a  bclr r12.0xf
0cbc5c  mov r13,0xe420
0cbc60  cmp r13,0x772
0cbc64  jmpr cc_C,0x0cbc84
0cbc66  movb RL1,0xcb21
0cbc6a  cmpb RL1,0x2ab
0cbc6e  jmpr cc_UGT,0x0cbc78
0cbc70  movb RL2,0x4b5
0cbc74  jmpr cc_EQ,0x0cbc78
0cbc76  bset 0xfd64.0x8
0cbc78  LAB_0cbc78: movb RL1,0xcb21
0cbc7c  cmpb RL1,0x2aa
0cbc80  jmpr cc_UGT,0x0cbc94
0cbc82  jmpr cc_UC,0x0cbc92
0cbc84  LAB_0cbc84: movb RL1,0xcb30
0cbc88  jb r1.0x6,0x0cbc92
0cbc8c  movb RL2,0xcb2d
0cbc90  jmpr cc_NE,0x0cbc94
0cbc92  LAB_0cbc92: bset r12.0xf
0cbc94  LAB_0cbc94: jnb r12.0xf,0x0cbd08
0cbc98  jb 0xfd64.0x7,0x0cbd08
0cbc9c  movb RL1,#0x1
0cbc9e  LAB_0cbc9e: movbz r12,RL1
0cbca0  mov r2,#0x40
0cbca4  ashr r2,r12
0cbca6  movbz r12,0xcb30
0cbcaa  and r12,r2
0cbcac  jmpr cc_EQ,0x0cbcbc
0cbcae  mov r12,#0xcb22
0cbcb2  movbz r13,RL1
0cbcb4  add r12,r13
0cbcb6  movb RL2,[r12]
0cbcb8  bset r2.0x7
0cbcba  movb [r12],RL2
0cbcbc  LAB_0cbcbc: addb RL1,#0x1
0cbcbe  cmpb RL1,#0x6
0cbcc0  jmpr cc_C,0x0cbc9e
0cbcc2  movb RL1,#0x80
0cbcc6  orb 0xcb28,RL1
0cbcca  mov r12,0xe6a6
0cbcce  mov r13,0xe6a8
0cbcd2  mov r14,r13
0cbcd4  shr r12,#0x3
0cbcd6  shr r13,#0x3
0cbcd8  shl r14,#0xd
0cbcda  or r12,r14
0cbcdc  mov r14,r12
0cbcde  mov r14,r13
0cbce0  mov r15,0xff1c
0cbce4  mov r2,r14
0cbce6  movb 0xcb1e,RL2
0cbcea  mov r14,r12
0cbcec  mov r15,r13
0cbcee  mov r3,r15
0cbcf0  shr r14,#0x8
0cbcf2  shr r15,#0x8
0cbcf4  shl r3,#0x8
0cbcf6  or r14,r3
0cbcf8  mov r3,r14
0cbcfa  movb 0xcb1f,RL3
0cbcfe  mov r4,r12
0cbd00  movb 0xcb20,RL4
0cbd04  bset 0xfd64.0x8
0cbd06  bset 0xfd64.0x7
0cbd08  LAB_0cbd08: jnb r8.0xf,0x0cbd10
0cbd0c  jmpa cc_UC,0x0cbe12
0cbd10  LAB_0cbd10: movb RL1,#0x5
0cbd12  movb 0xcb22,RL1
0cbd16  movb RL1,#0x1
0cbd18  LAB_0cbd18: mov r8,#0xcb22
0cbd1c  movbz r12,RL1
0cbd1e  add r8,r12
0cbd20  movb RL2,[r8]
0cbd22  andb RL2,#0x80
0cbd26  movb [r8],RL2
0cbd28  addb RL1,#0x1
0cbd2a  cmpb RL1,#0x7
0cbd2c  jmpr cc_C,0x0cbd18
0cbd2e  movb RL1,0xcb2c
0cbd32  cmpb RL1,#0xff
0cbd36  jmpr cc_EQ,0x0cbd4a
0cbd38  mov r12,#0x64
0cbd3c  addb RL1,#0x1
0cbd3e  movbz r13,RL1
0cbd40  calls 0x0a4ad0
0cbd44  orb 0xcb23,RL4
0cbd48  jmpr cc_UC,0x0cbd52
0cbd4a  LAB_0cbd4a: movb RL1,#0x64
0cbd4e  orb 0xcb23,RL1
0cbd52  LAB_0cbd52: movb RL1,0xcb2b
0cbd56  cmpb RL1,#0xff
0cbd5a  jmpr cc_EQ,0x0cbd6e
0cbd5c  mov r12,#0x64
0cbd60  addb RL1,#0x1
0cbd62  movbz r13,RL1
0cbd64  calls 0x0a4ad0
0cbd68  orb 0xcb24,RL4
0cbd6c  jmpr cc_UC,0x0cbd76
0cbd6e  LAB_0cbd6e: movb RL1,#0x64
0cbd72  orb 0xcb24,RL1
0cbd76  LAB_0cbd76: movb RL1,0xcb2a
0cbd7a  cmpb RL1,#0xff
0cbd7e  jmpr cc_EQ,0x0cbd92
0cbd80  mov r12,#0x64
0cbd84  addb RL1,#0x1
0cbd86  movbz r13,RL1
0cbd88  calls 0x0a4ad0
0cbd8c  orb 0xcb25,RL4
0cbd90  jmpr cc_UC,0x0cbd9a
0cbd92  LAB_0cbd92: movb RL1,#0x64
0cbd96  orb 0xcb25,RL1
0cbd9a  LAB_0cbd9a: movb RL1,0xcb2d
0cbd9e  cmpb RL1,#0xff
0cbda2  jmpr cc_EQ,0x0cbdb6
0cbda4  mov r12,#0x64
0cbda8  addb RL1,#0x1
0cbdaa  movbz r13,RL1
0cbdac  calls 0x0a4ad0
0cbdb0  orb 0xcb26,RL4
0cbdb4  jmpr cc_UC,0x0cbdbe
0cbdb6  LAB_0cbdb6: movb RL1,#0x64
0cbdba  orb 0xcb26,RL1
0cbdbe  LAB_0cbdbe: movb RL1,0xcb2f
0cbdc2  cmpb RL1,#0xff
0cbdc6  jmpr cc_EQ,0x0cbdda
0cbdc8  mov r12,#0x64
0cbdcc  addb RL1,#0x1
0cbdce  movbz r13,RL1
0cbdd0  calls 0x0a4ad0
0cbdd4  orb 0xcb27,RL4
0cbdd8  jmpr cc_UC,0x0cbde2
0cbdda  LAB_0cbdda: movb RL1,#0x64
0cbdde  orb 0xcb27,RL1
0cbde2  LAB_0cbde2: movb RL1,0xcb21
0cbde6  cmpb RL1,#0xff
0cbdea  jmpr cc_EQ,0x0cbdfe
0cbdec  mov r12,#0x64
0cbdf0  addb RL1,#0x1
0cbdf2  movbz r13,RL1
0cbdf4  calls 0x0a4ad0
0cbdf8  orb 0xcb28,RL4
0cbdfc  jmpr cc_UC,0x0cbe06
0cbdfe  LAB_0cbdfe: movb RL1,#0x64
0cbe02  orb 0xcb28,RL1
0cbe06  LAB_0cbe06: movb RL1,#0x7f
0cbe0a  movb 0xcb29,RL1
0cbe0e  jmpa cc_UC,0x0cbf08
0cbe12  LAB_0cbe12: movb RL1,#0x0
0cbe14  LAB_0cbe14: movb RL2,#0x0
0cbe16  movbz r8,RL1
0cbe18  movb [r8+#0xcb22],RL2
0cbe1c  addb RL1,#0x1
0cbe1e  cmpb RL1,#0x8
0cbe22  jmpr cc_C,0x0cbe14
0cbe24  jmpa cc_UC,0x0cbf08
0cbe28  LAB_0cbe28: jnb 0xfd64.0x9,0x0cbf08
0cbe2c  jb 0xfd64.0xb,0x0cbf08
0cbe30  movb RL1,0xcb55
0cbe34  movb 0xcb31,RL1
0cbe38  movb RL2,0xcb32
0cbe3c  cmpb RL2,0x364
0cbe40  jmpa cc_UGT,0x0cbf08
0cbe44  cmpb RL1,0x363
0cbe48  jmpa cc_UGT,0x0cbf08
0cbe4c  mov r8,0xe428
0cbe50  mov r12,0xe42a
0cbe54  sub r8,#0x2
0cbe56  subc r12,#0x0
0cbe58  jmpa cc_C,0x0cbf08
0cbe5c  mov r8,0xe41a
0cbe60  jmpa cc_EQ,0x0cbf08
0cbe64  add 0xe41a,0xff1e
0cbe68  bset 0xfd64.0xb
0cbe6a  jmpa cc_UC,0x0cbf08
0cbe6e  LAB_0cbe6e: bclr 0xfd4a.0x6
0cbe70  movb 0xcb30,0xff1c
0cbe74  movb 0xcb2d,0xff1c
0cbe78  mov 0xe418,0xff1c
0cbe7c  movb 0xcb21,0xff1c
0cbe80  movb 0xcb2e,0xff1c
0cbe84  mov 0xe41a,0xff1c
0cbe88  mov 0xe41c,0xff1c
0cbe8c  mov 0xe69c,0xff1c
0cbe90  mov 0xe69e,0xff1c
0cbe94  mov 0xe698,0xff1c
0cbe98  mov 0xe69a,0xff1c
0cbe9c  mov 0xe42e,0xff1c
0cbea0  mov 0xe426,0xff1c
0cbea4  bclr 0xfd64.0x8
0cbea6  bclr 0xfd64.0x7
0cbea8  movb RL1,#0x0
0cbeaa  LAB_0cbeaa: movb RL2,#0x0
0cbeac  movbz r8,RL1
0cbeae  movb [r8+#0xcb22],RL2
0cbeb2  addb RL1,#0x1
0cbeb4  cmpb RL1,#0x8
0cbeb8  jmpr cc_C,0x0cbeaa
0cbeba  mov r12,0xe6a6
0cbebe  mov r13,0xe6a8
0cbec2  mov r8,r13
0cbec4  shr r12,#0x3
0cbec6  shr r13,#0x3
0cbec8  shl r8,#0xd
0cbeca  or r12,r8
0cbecc  mov r8,r12
0cbece  mov r14,r13
0cbed0  mov r8,r14
0cbed2  mov r14,0xff1c
0cbed6  mov r1,r8
0cbed8  movb 0xcb1b,RL1
0cbedc  mov r8,r12
0cbede  mov r14,r13
0cbee0  mov r15,r14
0cbee2  shr r8,#0x8
0cbee4  shr r14,#0x8
0cbee6  shl r15,#0x8
0cbee8  or r8,r15
0cbeea  mov r3,r8
0cbeec  movb 0xcb1c,RL3
0cbef0  mov r4,r12
0cbef2  movb 0xcb1d,RL4
0cbef6  movb RL1,#0x3
0cbef8  LAB_0cbef8: movb RL2,#0xff
0cbefc  movbz r8,RL1
0cbefe  movb [r8+#0xcb1b],RL2
0cbf02  addb RL1,#0x1
0cbf04  cmpb RL1,#0x6
0cbf06  jmpr cc_C,0x0cbef8
0cbf08  LAB_0cbf08: bmov 0xfd64.0x9,0xfd8a.0xb
0cbf0c  mov r8,[r0+]
0cbf0e  rets
*/
