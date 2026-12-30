// ign_retard_lim_calc @ 0b3404  (290 bytes)

/* 10 ms (0b30dc): max retard from opt 0xE162 = map(0x92D1C, rpm, load) - 0xE15F, cap by 0xE15A ->
   0xE15D, latest angle floor 0xE15E = 0xE174 - 0xE15D (homolog S75 0aa1c8/0aa22e) */

void ign_retard_lim_calc(void)

{
  byte bVar1;
  char cVar2;
  undefined1 uVar3;
  char cVar4;
  byte bVar5;
  undefined1 uVar6;
  ushort uVar7;
  
  uVar7 = v_ign_flags_b;
  if ((uVar7 & 0x10) == 0) {
    bVar5 = v_ign_tq_angle_cap;
    bVar1 = v_ign_min_angle;
    if (bVar5 < bVar1) {
      uVar7 = v_ign_flags_b;
      if ((uVar7 & 8) == 0) {
        uVar7 = v_ign_flags_b;
        v_ign_flags_b = uVar7 | 8;
        DAT_00e160 = DAT_0f1a88;
      }
      cVar4 = DAT_00e160;
      if (cVar4 == '\0') {
        bVar1 = DAT_00e161;
        if (DAT_0f1a86 < bVar1) {
          cVar4 = DAT_00e161;
          DAT_00e161 = cVar4 - DAT_0f1a86;
        }
        else {
          DAT_00e161 = 0;
          DAT_00e160 = DAT_0f1a87;
          uVar7 = v_ign_flags_b;
          v_ign_flags_b = uVar7 | 0x10;
        }
      }
      else {
        DAT_00e161 = 0;
      }
    }
    else {
      DAT_00e161 = 0;
      uVar7 = v_ign_flags_b;
      if (((uVar7 & 8) != 0) && (cVar4 = DAT_00e160, cVar4 == '\0')) {
        DAT_00e160 = DAT_0f1a87;
        uVar7 = v_ign_flags_b;
        v_ign_flags_b = uVar7 | 0x10;
      }
    }
  }
  else {
    DAT_00e161 = 0;
    cVar4 = DAT_00e160;
    if (cVar4 == '\0') {
      uVar7 = v_ign_flags_b;
      v_ign_flags_b = uVar7 & 0xffef;
      uVar7 = v_ign_flags_b;
      v_ign_flags_b = uVar7 & 0xfff7;
    }
  }
  uVar3 = v_rpm_u8;
  uVar6 = v_air_charge._1_1_;
  uVar7 = lib_map2d_u8_x8y8(0x6d1c,uVar3,uVar6);
  cVar4 = v_ign_coolant_ofs;
  if ((short)((uVar7 & 0xff) - (short)cVar4) < 0x100) {
    uVar3 = v_rpm_u8;
    uVar6 = v_air_charge._1_1_;
    uVar7 = lib_map2d_u8_x8y8(0x6d1c,uVar3,uVar6);
    cVar4 = v_ign_coolant_ofs;
    if ((short)(uVar7 & 0xff) < (short)cVar4) {
      cVar4 = '\0';
    }
    else {
      uVar3 = v_rpm_u8;
      uVar6 = v_air_charge._1_1_;
      cVar4 = lib_map2d_u8_x8y8(0x6d1c,uVar3,uVar6);
      cVar2 = v_ign_coolant_ofs;
      cVar4 = cVar4 - cVar2;
    }
  }
  else {
    cVar4 = -1;
  }
  DAT_00e162 = cVar4;
  uVar6 = DAT_00e161;
  bVar5 = lib_add_sat_u8(cVar4,uVar6);
  bVar1 = v_ign_knk_ret_ceil;
  if (bVar5 < bVar1) {
    uVar3 = DAT_00e162;
    uVar6 = DAT_00e161;
    uVar6 = lib_add_sat_u8(uVar3,uVar6);
  }
  else {
    uVar6 = v_ign_knk_ret_ceil;
  }
  v_ign_max_retard = uVar6;
  uVar3 = v_ign_opt_sum;
  uVar6 = lib_sub_sat_u8(uVar3,uVar6);
  v_ign_min_angle = uVar6;
  cVar4 = DAT_00e160;
  if (cVar4 != '\0') {
    DAT_00e160 = cVar4 + -1;
  }
  return;
}


/* ---- disassembly ----
0b3404  jb 0xfd3a.0x4,0x0b346e
0b3408  movb RL4,0xe164
0b340c  cmpb RL4,0xe15e
0b3410  jmpr cc_NC,0x0b3452
0b3412  jb 0xfd3a.0x3,0x0b3420
0b3416  bset 0xfd3a.0x3
0b3418  movb RL5,0x1a88
0b341c  movb 0xe160,RL5
0b3420  LAB_0b3420: movb RL4,0xe160
0b3424  cmpb RL4,#0x0
0b3426  jmpr cc_EQ,0x0b342e
0b3428  movb 0xe161,0xff1c
0b342c  jmpr cc_UC,0x0b347e
0b342e  LAB_0b342e: movb RL4,0xe161
0b3432  cmpb RL4,0x1a86
0b3436  jmpr cc_UGT,0x0b3448
0b3438  movb 0xe161,0xff1c
0b343c  movb RL4,0x1a87
0b3440  movb 0xe160,RL4
0b3444  bset 0xfd3a.0x4
0b3446  jmpr cc_UC,0x0b347e
0b3448  LAB_0b3448: movb RL4,0x1a86
0b344c  subb 0xe161,RL4
0b3450  jmpr cc_UC,0x0b347e
0b3452  LAB_0b3452: movb 0xe161,0xff1c
0b3456  jnb 0xfd3a.0x3,0x0b347e
0b345a  movb RL4,0xe160
0b345e  cmpb RL4,#0x0
0b3460  jmpr cc_NE,0x0b347e
0b3462  movb RL5,0x1a87
0b3466  movb 0xe160,RL5
0b346a  bset 0xfd3a.0x4
0b346c  jmpr cc_UC,0x0b347e
0b346e  LAB_0b346e: movb 0xe161,0xff1c
0b3472  movb RL4,0xe160
0b3476  cmpb RL4,#0x0
0b3478  jmpr cc_NE,0x0b347e
0b347a  bclr 0xfd3a.0x4
0b347c  bclr 0xfd3a.0x3
0b347e  LAB_0b347e: mov r12,#0x6d1c
0b3482  movbz r13,0xe2c0
0b3486  movbz r14,0xd047
0b348a  calls 0x0978a6
0b348e  movbz r4,RL4
0b3490  movbs r5,0xe15f
0b3494  sub r4,r5
0b3496  cmp r4,#0xff
0b349a  jmpr cc_SLE,0x0b34a4
0b349c  jmpr cc_UC,0x0b349e
0b349e  LAB_0b349e: mov r4,#0xff
0b34a2  jmpr cc_UC,0x0b34dc
0b34a4  LAB_0b34a4: mov r12,#0x6d1c
0b34a8  movbz r13,0xe2c0
0b34ac  movbz r14,0xd047
0b34b0  calls 0x0978a6
0b34b4  movbz r4,RL4
0b34b6  movbs r5,0xe15f
0b34ba  cmp r4,r5
0b34bc  jmpr cc_SGE,0x0b34c4
0b34be  jmpr cc_UC,0x0b34c0
0b34c0  LAB_0b34c0: mov r4,#0x0
0b34c2  jmpr cc_UC,0x0b34dc
0b34c4  LAB_0b34c4: mov r12,#0x6d1c
0b34c8  movbz r13,0xe2c0
0b34cc  movbz r14,0xd047
0b34d0  calls 0x0978a6
0b34d4  movbz r4,RL4
0b34d6  movbs r5,0xe15f
0b34da  sub r4,r5
0b34dc  LAB_0b34dc: movb 0xe162,RL4
0b34e0  movbz r12,RL4
0b34e2  movbz r13,0xe161
0b34e6  calls 0x09853e
0b34ea  cmpb RL4,0xe15a
0b34ee  jmpr cc_NC,0x0b3500
0b34f0  jmpr cc_UC,0x0b34f2
0b34f2  LAB_0b34f2: movbz r12,0xe162
0b34f6  movbz r13,0xe161
0b34fa  calls 0x09853e
0b34fe  jmpr cc_UC,0x0b3504
0b3500  LAB_0b3500: movb RL4,0xe15a
0b3504  LAB_0b3504: movb 0xe15d,RL4
0b3508  movbz r12,0xe174
0b350c  movbz r13,RL4
0b350e  calls 0x099064
0b3512  movb 0xe15e,RL4
0b3516  movb RL5,0xe160
0b351a  cmpb RL5,#0x0
0b351c  jmpr cc_EQ,0x0b3524
0b351e  subb RL5,#0x1
0b3520  movb 0xe160,RL5
0b3524  LAB_0b3524: rets
*/
