// cool_thst_ctrl_1s @ 0ab932  (1844 bytes)

/* 1 s thermal task (0x33): 6-state map-controlled thermostat heater controller (0xE106), ECT
   derivative 0xCA5A, maps 91f22/91f2e/91f3a/91f46/91f4e/91f56 -> PWM 0xCA50/52 */

void cool_thst_ctrl_1s(void)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  undefined1 uVar5;
  byte bVar6;
  byte bVar7;
  byte bVar8;
  char cVar9;
  undefined1 uVar10;
  undefined2 uVar11;
  undefined2 uVar12;
  short sVar13;
  
  uVar1 = v_thst_fpump_flags;
  if ((((((uVar1 & 4) == 0) && (uVar1 = v_thst_fpump_flags, (uVar1 & 0x40) == 0)) &&
       (uVar1 = DAT_00fdaa, (uVar1 & 0x1000) != 0)) &&
      ((uVar1 = v_eng_state_flags, (uVar1 & 0x100) == 0 &&
       (uVar1 = v_eng_state_flags, (uVar1 & 0x200) == 0)))) &&
     ((uVar1 = v_thst_fpump_flags, (uVar1 & 8) != 0 ||
      ((uVar1 = v_thst_fpump_flags, (uVar1 & 0x20) != 0 ||
       (uVar1 = v_thst_fpump_flags, (uVar1 & 0x10) != 0)))))) {
    uVar1 = v_mon_flags_fd2c;
    v_mon_flags_fd2c = uVar1 | 0x8000;
  }
  else {
    uVar1 = v_mon_flags_fd2c;
    v_mon_flags_fd2c = uVar1 & 0x7fff;
  }
  uVar12 = v_cool_thst_ect_filt;
  DAT_00ca5e = uVar12;
  bVar7 = v_ect;
  uVar11 = lib_lerp_u16(uVar12,(ushort)bVar7 << 8,(ushort)DAT_0f19ed << 8);
  v_cool_thst_ect_filt = uVar11;
  uVar12 = DAT_00ca5e;
  uVar11 = lib_sub_u16_sat_s16(uVar11,uVar12);
  DAT_00ca60 = uVar11;
  uVar12 = DAT_00ca62;
  uVar12 = lib_lerp_s16(uVar12,uVar11,(ushort)DAT_0f19ec << 8);
  DAT_00ca62 = uVar12;
  uVar12 = lib_mul_s16_u16_sat(uVar12,DAT_0f19eb);
  v_cool_thst_dect = uVar12;
  uVar10 = v_cool_thst_state;
  switch(uVar10) {
  case 0:
    uVar1 = v_thst_fpump_flags;
    if (((uVar1 & 0x10) == 0) && (uVar1 = v_thst_fpump_flags, (uVar1 & 0x40) == 0)) {
      DAT_00e105 = DAT_0f1f63;
      v_cool_thst_pwm_cmd = 0;
    }
    else {
      DAT_00e105 = DAT_0f1f5f;
      v_cool_thst_pwm_cmd = 0xffff;
    }
    DAT_00ca58 = 0;
    DAT_00ca56 = 0;
    DAT_00ca54 = 0;
    uVar1 = DAT_00fdaa;
    if (((uVar1 & 0x1000) == 0) && (uVar1 = v_eng_state_flags, (uVar1 & 0x100) != 0)) {
      v_cool_thst_state = 4;
    }
    else {
      uVar1 = v_thst_fpump_flags;
      if ((uVar1 & 4) == 0) {
        uVar1 = v_thst_fpump_flags;
        if (((uVar1 & 0x10) == 0) || (uVar1 = v_mon_flags_fd2c, (uVar1 & 0x8000) == 0)) {
          uVar1 = v_thst_fpump_flags;
          if (((uVar1 & 8) == 0) || (uVar1 = v_mon_flags_fd2c, (uVar1 & 0x8000) == 0)) {
            uVar1 = v_thst_fpump_flags;
            if (((uVar1 & 0x20) != 0) && (uVar1 = v_mon_flags_fd2c, (uVar1 & 0x8000) != 0)) {
              v_cool_thst_state = 2;
            }
          }
          else {
            v_cool_thst_state = 1;
          }
        }
        else {
          v_cool_thst_state = 3;
        }
      }
      else {
        v_cool_thst_state = 5;
      }
    }
    break;
  case 1:
    DAT_00e105 = DAT_0f1f63;
    uVar12 = DAT_00ca54;
    uVar10 = v_rpm_u8;
    uVar11 = lib_map2d_u16_x8y8(0x5f2e,uVar10,DAT_0f1f63);
    DAT_00ca58 = uVar11;
    cVar9 = DAT_00e104;
    sVar13 = v_cool_thst_dect;
    sVar13 = lib_map2d_u16_x8y16(0x5f3a,cVar9 + -0x80,sVar13 + -0x8000);
    DAT_00ca56 = sVar13 + -0x8000;
    cVar9 = DAT_00e104;
    if (cVar9 < '\0') {
      cVar9 = DAT_00e104;
      bVar7 = -cVar9;
    }
    else {
      bVar7 = DAT_00e104;
    }
    if (bVar7 <= DAT_0f1f3a) {
      cVar9 = DAT_00e104;
      sVar13 = lib_map1d_u16_x8(0x5f46,cVar9 + -0x80);
      uVar11 = DAT_00ca54;
      uVar11 = lib_add_sat_s16(uVar11,sVar13 + -0x8000);
      DAT_00ca54 = uVar11;
    }
    uVar4 = DAT_00ca58;
    uVar2 = DAT_00ca54;
    uVar3 = DAT_00ca56;
    uVar1 = uVar4 + uVar2 + uVar3;
    sVar13 = ((short)uVar4 >> 0xf) + ((short)uVar2 >> 0xf) + (ushort)CARRY2(uVar4,uVar2) +
             ((short)uVar3 >> 0xf) + (ushort)CARRY2(uVar4 + uVar2,uVar3);
    if ((sVar13 < 1) && ((sVar13 < 0 || (uVar1 < 0x333)))) {
      v_cool_thst_pwm_cmd = 0x666;
      DAT_00ca54 = uVar12;
    }
    else if ((sVar13 < 0) || ((sVar13 < 1 && (uVar1 < 0x7ccd)))) {
      v_cool_thst_pwm_cmd = uVar1 * 2;
    }
    else {
      v_cool_thst_pwm_cmd = 0xf999;
      DAT_00ca54 = uVar12;
    }
    uVar1 = v_mon_flags_fd2c;
    if ((uVar1 & 0x8000) == 0) {
      v_cool_thst_state = 0;
    }
    else {
      uVar1 = v_thst_fpump_flags;
      if ((uVar1 & 0x10) == 0) {
        uVar1 = v_thst_fpump_flags;
        if ((((uVar1 & 0x20) != 0) && (uVar1 = v_thst_fpump_flags, (uVar1 & 0x10) == 0)) &&
           (uVar1 = v_thst_fpump_flags, (uVar1 & 8) == 0)) {
          v_cool_thst_state = 2;
        }
      }
      else {
        v_cool_thst_state = 3;
      }
    }
    break;
  case 2:
    uVar10 = v_rpm_u8;
    sVar13 = v_tq_ind_act;
    uVar10 = lib_map2d_u8_x8y16(0x5f22,uVar10,sVar13 + -0x8000);
    DAT_00e107 = uVar10;
    bVar7 = v_vss_kmh;
    if (DAT_0f21ea < bVar7) {
      DAT_00e108 = DAT_0f1f65;
    }
    else {
      bVar8 = lib_sub_sat_u8(DAT_0f21ea,DAT_0f21e8);
      bVar7 = v_vss_kmh;
      if ((bVar8 < bVar7) && (cVar9 = DAT_00e108, cVar9 == DAT_0f1f65)) {
        DAT_00e108 = DAT_0f1f65;
      }
      else {
        DAT_00e108 = DAT_0f1f66;
      }
    }
    bVar7 = DAT_00e107;
    bVar8 = DAT_00e108;
    if (bVar7 < bVar8) {
      bVar7 = DAT_00e107;
    }
    else {
      bVar7 = DAT_00e108;
    }
    bVar8 = DAT_00e10e;
    bVar6 = DAT_00e10e;
    if (bVar7 == bVar6 || bVar7 < bVar8) {
      bVar8 = DAT_00e10d;
      if (bVar7 < bVar8) {
        uVar5 = DAT_00e10d;
        uVar10 = DAT_00e105;
        uVar10 = lib_sub_u8_sat_s8(uVar5,uVar10);
        DAT_00e109 = uVar10;
      }
      else {
        uVar10 = DAT_00e105;
        uVar10 = lib_sub_u8_sat_s8(bVar7,uVar10);
        DAT_00e109 = uVar10;
      }
    }
    else {
      uVar5 = DAT_00e10e;
      uVar10 = DAT_00e105;
      uVar10 = lib_sub_u8_sat_s8(uVar5,uVar10);
      DAT_00e109 = uVar10;
    }
    uVar10 = DAT_00e105;
    DAT_00e10a = uVar10;
    cVar9 = DAT_00e10b;
    if (cVar9 == '\0') {
      cVar9 = DAT_00e109;
      if (cVar9 < DAT_0f1f60) {
        uVar10 = lib_step1d_u8_x8(0x5f4e,cVar9 + -0x80);
        DAT_00e10b = uVar10;
      }
    }
    else {
      bVar8 = v_pedal_u8;
      if ((DAT_0f1d5e < bVar8) || (cVar9 = DAT_00e109, DAT_0f1f60 < cVar9)) {
        DAT_00e10b = 0;
      }
      else {
        cVar9 = DAT_00e10b;
        DAT_00e10b = cVar9 + -1;
      }
    }
    cVar9 = DAT_00e10c;
    if (cVar9 == '\0') {
      cVar9 = DAT_00e109;
      if (DAT_0f1f61 < cVar9) {
        uVar10 = lib_step1d_u8_x8(0x5f56,cVar9 + -0x80);
        DAT_00e10c = uVar10;
      }
    }
    else {
      cVar9 = DAT_00e109;
      if (cVar9 < DAT_0f1f61) {
        DAT_00e10c = 0;
      }
      else {
        cVar9 = DAT_00e10c;
        DAT_00e10c = cVar9 + -1;
      }
    }
    cVar9 = DAT_00e10b;
    if ((cVar9 == '\0') && (cVar9 = DAT_00e10c, cVar9 == '\0')) {
      bVar7 = DAT_00e107;
      bVar8 = DAT_00e108;
      if (bVar7 < bVar8) {
        bVar7 = DAT_00e107;
      }
      else {
        bVar7 = DAT_00e108;
      }
      bVar8 = DAT_00e10e;
      bVar6 = DAT_00e10e;
      if (bVar7 == bVar6 || bVar7 < bVar8) {
        bVar8 = DAT_00e10d;
        if (bVar7 < bVar8) {
          uVar10 = DAT_00e10d;
          DAT_00e105 = uVar10;
        }
        else {
          DAT_00e105 = bVar7;
        }
      }
      else {
        uVar10 = DAT_00e10e;
        DAT_00e105 = uVar10;
      }
    }
    uVar12 = DAT_00ca54;
    uVar5 = v_rpm_u8;
    uVar10 = DAT_00e105;
    uVar11 = lib_map2d_u16_x8y8(0x5f2e,uVar5,uVar10,bVar7);
    DAT_00ca58 = uVar11;
    cVar9 = DAT_00e104;
    sVar13 = v_cool_thst_dect;
    sVar13 = lib_map2d_u16_x8y16(0x5f3a,cVar9 + -0x80,sVar13 + -0x8000);
    DAT_00ca56 = sVar13 + -0x8000;
    uVar10 = DAT_00e105;
    uVar5 = DAT_00e10a;
    cVar9 = lib_sub_u8_sat_s8(uVar10,uVar5);
    if (cVar9 < DAT_0f1f60) {
      uVar11 = DAT_00ca54;
      uVar11 = lib_mul_s16_u8_shr8(uVar11,DAT_0f19ee);
      DAT_00ca54 = uVar11;
    }
    else if (DAT_0f1f61 < cVar9) {
      uVar11 = DAT_00ca54;
      uVar11 = lib_mul_s16_u8_shr8(uVar11,DAT_0f19ef);
      DAT_00ca54 = uVar11;
    }
    else {
      cVar9 = DAT_00e104;
      if (cVar9 < '\0') {
        cVar9 = DAT_00e104;
        bVar7 = -cVar9;
      }
      else {
        bVar7 = DAT_00e104;
      }
      if (bVar7 <= DAT_0f1f3a) {
        cVar9 = DAT_00e104;
        sVar13 = lib_map1d_u16_x8(0x5f46,cVar9 + -0x80);
        uVar11 = DAT_00ca54;
        uVar11 = lib_add_sat_s16(uVar11,sVar13 + -0x8000);
        DAT_00ca54 = uVar11;
      }
    }
    uVar4 = DAT_00ca58;
    uVar2 = DAT_00ca54;
    uVar3 = DAT_00ca56;
    uVar1 = uVar4 + uVar2 + uVar3;
    sVar13 = ((short)uVar4 >> 0xf) + ((short)uVar2 >> 0xf) + (ushort)CARRY2(uVar4,uVar2) +
             ((short)uVar3 >> 0xf) + (ushort)CARRY2(uVar4 + uVar2,uVar3);
    if ((sVar13 < 1) && ((sVar13 < 0 || (uVar1 < 0x333)))) {
      v_cool_thst_pwm_cmd = 0x666;
      DAT_00ca54 = uVar12;
    }
    else if ((sVar13 < 0) || ((sVar13 < 1 && (uVar1 < 0x7ccd)))) {
      v_cool_thst_pwm_cmd = uVar1 * 2;
    }
    else {
      v_cool_thst_pwm_cmd = 0xf999;
      DAT_00ca54 = uVar12;
    }
    uVar1 = v_mon_flags_fd2c;
    if ((uVar1 & 0x8000) == 0) {
      v_cool_thst_state = 0;
      DAT_00e10b = 0;
      DAT_00e10c = 0;
    }
    else {
      uVar1 = v_thst_fpump_flags;
      if ((uVar1 & 0x10) == 0) {
        uVar1 = v_thst_fpump_flags;
        if (((uVar1 & 8) != 0) && (uVar1 = v_thst_fpump_flags, (uVar1 & 0x10) == 0)) {
          v_cool_thst_state = 1;
          DAT_00e10b = 0;
          DAT_00e10c = 0;
        }
      }
      else {
        v_cool_thst_state = 3;
        DAT_00e10b = 0;
        DAT_00e10c = 0;
      }
    }
    break;
  case 3:
    DAT_00e105 = DAT_0f1f5f;
    uVar12 = DAT_00ca54;
    uVar10 = v_rpm_u8;
    uVar11 = lib_map2d_u16_x8y8(0x5f2e,uVar10,DAT_0f1f5f);
    DAT_00ca58 = uVar11;
    cVar9 = DAT_00e104;
    sVar13 = v_cool_thst_dect;
    sVar13 = lib_map2d_u16_x8y16(0x5f3a,cVar9 + -0x80,sVar13 + -0x8000);
    DAT_00ca56 = sVar13 + -0x8000;
    cVar9 = DAT_00e104;
    if (cVar9 < '\0') {
      cVar9 = DAT_00e104;
      bVar7 = -cVar9;
    }
    else {
      bVar7 = DAT_00e104;
    }
    if (bVar7 <= DAT_0f1f3a) {
      cVar9 = DAT_00e104;
      sVar13 = lib_map1d_u16_x8(0x5f46,cVar9 + -0x80);
      uVar11 = DAT_00ca54;
      uVar11 = lib_add_sat_s16(uVar11,sVar13 + -0x8000);
      DAT_00ca54 = uVar11;
    }
    uVar4 = DAT_00ca58;
    uVar2 = DAT_00ca54;
    uVar3 = DAT_00ca56;
    uVar1 = uVar4 + uVar2 + uVar3;
    sVar13 = ((short)uVar4 >> 0xf) + ((short)uVar2 >> 0xf) + (ushort)CARRY2(uVar4,uVar2) +
             ((short)uVar3 >> 0xf) + (ushort)CARRY2(uVar4 + uVar2,uVar3);
    if ((sVar13 < 1) && ((sVar13 < 0 || (uVar1 < 0x333)))) {
      v_cool_thst_pwm_cmd = 0x666;
      DAT_00ca54 = uVar12;
    }
    else if ((sVar13 < 0) || ((sVar13 < 1 && (uVar1 < 0x7ccd)))) {
      v_cool_thst_pwm_cmd = uVar1 * 2;
    }
    else {
      v_cool_thst_pwm_cmd = 0xf999;
      DAT_00ca54 = uVar12;
    }
    uVar1 = v_mon_flags_fd2c;
    if ((uVar1 & 0x8000) == 0) {
      v_cool_thst_state = 0;
    }
    else {
      uVar1 = v_thst_fpump_flags;
      if (((uVar1 & 8) == 0) || (uVar1 = v_thst_fpump_flags, (uVar1 & 0x10) != 0)) {
        uVar1 = v_thst_fpump_flags;
        if ((((uVar1 & 0x20) != 0) && (uVar1 = v_thst_fpump_flags, (uVar1 & 0x10) == 0)) &&
           (uVar1 = v_thst_fpump_flags, (uVar1 & 8) == 0)) {
          v_cool_thst_state = 2;
        }
      }
      else {
        v_cool_thst_state = 1;
      }
    }
    break;
  case 4:
    uVar1 = v_thst_fpump_flags;
    if ((((uVar1 & 0x10) == 0) && (uVar1 = v_thst_fpump_flags, (uVar1 & 0x40) == 0)) &&
       (uVar1 = v_thst_fpump_flags, (uVar1 & 4) == 0)) {
      DAT_00e105 = DAT_0f1f63;
      v_cool_thst_pwm_cmd = 0;
    }
    else {
      DAT_00e105 = DAT_0f1f5f;
      v_cool_thst_pwm_cmd = 0xffff;
    }
    DAT_00ca58 = 0;
    DAT_00ca56 = 0;
    DAT_00ca54 = 0;
    uVar1 = DAT_00fdaa;
    if ((uVar1 & 0x1000) != 0) {
      v_cool_thst_state = 0;
    }
    break;
  case 5:
    DAT_00e105 = DAT_0f1f64;
    uVar10 = v_rpm_u8;
    sVar13 = lib_map2d_u16_x8y8(0x5f2e,uVar10,DAT_0f1f64);
    DAT_00ca58 = sVar13;
    v_cool_thst_pwm_cmd = sVar13 << 1;
    DAT_00ca56 = 0;
    DAT_00ca54 = 0;
    uVar1 = v_eng_state_flags;
    if ((((uVar1 & 0x100) != 0) && (uVar1 = DAT_00fdaa, (uVar1 & 0x1000) == 0)) ||
       (uVar1 = v_thst_fpump_flags, (uVar1 & 4) == 0)) {
      v_cool_thst_state = 0;
    }
    break;
  default:
    v_cool_thst_state = 0;
  }
  uVar1 = v_thst_fpump_flags;
  if ((uVar1 & 2) == 0) {
    uVar1 = DAT_00caa6;
    if ((uVar1 & 0x80) == 0) {
      if (DAT_0f224e == '\0') {
        uVar12 = v_cool_thst_pwm_cmd;
        v_cool_thst_pwm_out = uVar12;
      }
      else {
        v_cool_thst_pwm_out = DAT_0f19a4;
      }
    }
    else {
      uVar12 = DAT_00cada;
      v_cool_thst_pwm_out = uVar12;
    }
  }
  else {
    v_cool_thst_pwm_out = 0xb333;
  }
  uVar1 = v_cool_thst_pwm_out;
  if (uVar1 < 0x666) {
    v_cool_thst_pwm_out = 0x666;
  }
  else {
    uVar1 = v_cool_thst_pwm_out;
    if (0xf999 < uVar1) {
      v_cool_thst_pwm_out = 0xf999;
    }
  }
  uVar1 = v_cool_thst_pwm_out;
  v_cool_fan_duty = (short)((uint)uVar1 * 0xea6 >> 0x10);
  uVar10 = DAT_00e105;
  uVar5 = v_ect;
  uVar10 = lib_sub_u8_sat_s8(uVar10,uVar5);
  DAT_00e104 = uVar10;
  return;
}


/* ---- disassembly ----
0ab932  mov [-r0],r9
0ab934  mov [-r0],r8
0ab936  mov [-r0],r7
0ab938  mov [-r0],r6
0ab93a  sub r0,#0x2
0ab93c  jb 0xfd2e.0x2,0x0ab960
0ab940  jb 0xfd2e.0x6,0x0ab960
0ab944  jnb 0xfdaa.0xc,0x0ab960
0ab948  jb 0xfd30.0x8,0x0ab960
0ab94c  jb 0xfd30.0x9,0x0ab960
0ab950  jb 0xfd2e.0x3,0x0ab95c
0ab954  jb 0xfd2e.0x5,0x0ab95c
0ab958  jnb 0xfd2e.0x4,0x0ab960
0ab95c  LAB_0ab95c: bset 0xfd2c.0xf
0ab95e  jmpr cc_UC,0x0ab962
0ab960  LAB_0ab960: bclr 0xfd2c.0xf
0ab962  LAB_0ab962: mov r4,0xca5c
0ab966  mov 0xca5e,r4
0ab96a  mov r12,r4
0ab96c  movbz r13,0xe30e
0ab970  shl r13,#0x8
0ab972  movbz r14,0x19ed
0ab976  shl r14,#0x8
0ab978  calls 0x098580
0ab97c  mov 0xca5c,r4
0ab980  mov r12,r4
0ab982  mov r13,0xca5e
0ab986  calls 0x098ffa
0ab98a  mov 0xca60,r4
0ab98e  mov r12,0xca62
0ab992  mov r13,r4
0ab994  movbz r14,0x19ec
0ab998  shl r14,#0x8
0ab99a  calls 0x0985e2
0ab99e  mov 0xca62,r4
0ab9a2  mov r12,r4
0ab9a4  movbz r13,0x19eb
0ab9a8  calls 0x098c28
0ab9ac  mov 0xca5a,r4
0ab9b0  movb RL4,0xe106
0ab9b4  cmpb RL4,#0x5
0ab9b6  default: jmpa cc_UGT,0x0abfd0
0ab9ba  movbz r4,RL4
0ab9bc  shl r4,#0x1
0ab9be  add r4,#0x5f5e
0ab9c2  mov r4,[r4]
0ab9c4  switchD: jmpi cc_UC,[r4]
0ab9c6  caseD_0: jb 0xfd2e.0x4,0x0ab9ce
0ab9ca  jnb 0xfd2e.0x6,0x0ab9dc
0ab9ce  LAB_0ab9ce: movb RL4,0x1f5f
0ab9d2  movb 0xe105,RL4
0ab9d6  mov 0xca52,0xff1e
0ab9da  jmpr cc_UC,0x0ab9e8
0ab9dc  LAB_0ab9dc: movb RL4,0x1f63
0ab9e0  movb 0xe105,RL4
0ab9e4  mov 0xca52,0xff1c
0ab9e8  LAB_0ab9e8: mov 0xca58,0xff1c
0ab9ec  mov 0xca56,0xff1c
0ab9f0  mov 0xca54,0xff1c
0ab9f4  jb 0xfdaa.0xc,0x0aba06
0ab9f8  jnb 0xfd30.0x8,0x0aba06
0ab9fc  movb RL4,#0x4
0ab9fe  movb 0xe106,RL4
0aba02  jmpa cc_UC,0x0abfd4
0aba06  LAB_0aba06: jnb 0xfd2e.0x2,0x0aba14
0aba0a  movb RL4,#0x5
0aba0c  movb 0xe106,RL4
0aba10  jmpa cc_UC,0x0abfd4
0aba14  LAB_0aba14: jnb 0xfd2e.0x4,0x0aba26
0aba18  jnb 0xfd2c.0xf,0x0aba26
0aba1c  movb RL4,#0x3
0aba1e  movb 0xe106,RL4
0aba22  jmpa cc_UC,0x0abfd4
0aba26  LAB_0aba26: jnb 0xfd2e.0x3,0x0aba38
0aba2a  jnb 0xfd2c.0xf,0x0aba38
0aba2e  movb RL4,#0x1
0aba30  movb 0xe106,RL4
0aba34  jmpa cc_UC,0x0abfd4
0aba38  LAB_0aba38: jb 0xfd2e.0x5,0x0aba40
0aba3c  jmpa cc_UC,0x0abfd4
0aba40  LAB_0aba40: jb 0xfd2c.0xf,0x0aba48
0aba44  jmpa cc_UC,0x0abfd4
0aba48  LAB_0aba48: movb RL4,#0x2
0aba4a  movb 0xe106,RL4
0aba4e  jmpa cc_UC,0x0abfd4
0aba52  caseD_1: movb RL4,0x1f63
0aba56  movb 0xe105,RL4
0aba5a  mov r9,0xca54
0aba5e  mov r12,#0x5f2e
0aba62  movbz r13,0xe2c0
0aba66  movbz r14,RL4
0aba68  calls 0x097e3e
0aba6c  mov 0xca58,r4
0aba70  mov r12,#0x5f3a
0aba74  movb RL4,0xe104
0aba78  addb RL4,#0x80
0aba7c  movbz r13,RL4
0aba7e  mov r14,0xca5a
0aba82  add r14,#0x8000
0aba86  calls 0x097b7c
0aba8a  add r4,#0x8000
0aba8e  mov 0xca56,r4
0aba92  movb RL4,0xe104
0aba96  cmpb RL4,#0x0
0aba98  jmpr cc_SGE,0x0abaa4
0aba9a  jmpr cc_UC,0x0aba9c
0aba9c  LAB_0aba9c: movb RL4,0xe104
0abaa0  negb RL4
0abaa2  jmpr cc_UC,0x0abaa8
0abaa4  LAB_0abaa4: movb RL4,0xe104
0abaa8  LAB_0abaa8: cmpb RL4,0x1f3a
0abaac  jmpr cc_UGT,0x0abad2
0abaae  mov r12,#0x5f46
0abab2  movb RL4,0xe104
0abab6  addb RL4,#0x80
0ababa  movbz r13,RL4
0ababc  calls 0x09808a
0abac0  mov r13,r4
0abac2  add r13,#0x8000
0abac6  mov r12,0xca54
0abaca  calls 0x0984b2
0abace  mov 0xca54,r4
0abad2  LAB_0abad2: mov r7,0xca58
0abad6  mov r8,r7
0abad8  ashr r8,#0xf
0abada  mov r4,0xca54
0abade  mov r5,r4
0abae0  ashr r5,#0xf
0abae2  add r7,r4
0abae4  addc r8,r5
0abae6  mov r4,0xca56
0abaea  mov r5,r4
0abaec  ashr r5,#0xf
0abaee  add r7,r4
0abaf0  addc r8,r5
0abaf2  cmp r8,#0x0
0abaf4  jmpr cc_SGT,0x0abb0c
0abaf6  jmpr cc_SLT,0x0abafe
0abaf8  cmp r7,#0x333
0abafc  jmpr cc_NC,0x0abb0c
0abafe  LAB_0abafe: mov r5,#0x666
0abb02  mov 0xca52,r5
0abb06  mov 0xca54,r9
0abb0a  jmpr cc_UC,0x0abb2e
0abb0c  LAB_0abb0c: cmp r8,#0x0
0abb0e  jmpr cc_SLT,0x0abb26
0abb10  jmpr cc_SGT,0x0abb18
0abb12  cmp r7,#0x7ccc
0abb16  jmpr cc_ULE,0x0abb26
0abb18  LAB_0abb18: mov r4,#0xf999
0abb1c  mov 0xca52,r4
0abb20  mov 0xca54,r9
0abb24  jmpr cc_UC,0x0abb2e
0abb26  LAB_0abb26: mov r4,r7
0abb28  shl r4,#0x1
0abb2a  mov 0xca52,r4
0abb2e  LAB_0abb2e: jb 0xfd2c.0xf,0x0abb3a
0abb32  movb 0xe106,0xff1c
0abb36  jmpa cc_UC,0x0abfd4
0abb3a  LAB_0abb3a: jnb 0xfd2e.0x4,0x0abb48
0abb3e  movb RL4,#0x3
0abb40  movb 0xe106,RL4
0abb44  jmpa cc_UC,0x0abfd4
0abb48  LAB_0abb48: jb 0xfd2e.0x5,0x0abb50
0abb4c  jmpa cc_UC,0x0abfd4
0abb50  LAB_0abb50: jnb 0xfd2e.0x4,0x0abb58
0abb54  jmpa cc_UC,0x0abfd4
0abb58  LAB_0abb58: jnb 0xfd2e.0x3,0x0abb60
0abb5c  jmpa cc_UC,0x0abfd4
0abb60  LAB_0abb60: movb RL4,#0x2
0abb62  movb 0xe106,RL4
0abb66  jmpa cc_UC,0x0abfd4
0abb6a  caseD_2: mov r12,#0x5f22
0abb6e  movbz r13,0xe2c0
0abb72  mov r14,0xc8d2
0abb76  add r14,#0x8000
0abb7a  calls 0x097a54
0abb7e  movb 0xe107,RL4
0abb82  movb RL5,0xe39e
0abb86  cmpb RL5,0x21ea
0abb8a  jmpr cc_ULE,0x0abb96
0abb8c  movb RL3,0x1f65
0abb90  movb 0xe108,RL3
0abb94  jmpr cc_UC,0x0abbc4
0abb96  LAB_0abb96: movbz r12,0x21ea
0abb9a  movbz r13,0x21e8
0abb9e  calls 0x099064
0abba2  cmpb RL4,0xe39e
0abba6  jmpr cc_NC,0x0abbbc
0abba8  movb RL4,0xe108
0abbac  cmpb RL4,0x1f65
0abbb0  jmpr cc_NE,0x0abbbc
0abbb2  movb RL5,0x1f65
0abbb6  movb 0xe108,RL5
0abbba  jmpr cc_UC,0x0abbc4
0abbbc  LAB_0abbbc: movb RL4,0x1f66
0abbc0  movb 0xe108,RL4
0abbc4  LAB_0abbc4: movb RL4,0xe107
0abbc8  cmpb RL4,0xe108
0abbcc  jmpr cc_NC,0x0abbd6
0abbce  jmpr cc_UC,0x0abbd0
0abbd0  LAB_0abbd0: movb RL4,0xe107
0abbd4  jmpr cc_UC,0x0abbda
0abbd6  LAB_0abbd6: movb RL4,0xe108
0abbda  LAB_0abbda: movb [r0],RL4
0abbdc  cmpb RL4,0xe10e
0abbe0  jmpr cc_ULE,0x0abbf4
0abbe2  movbz r12,0xe10e
0abbe6  movbz r13,0xe105
0abbea  calls 0x0990aa
0abbee  movb 0xe109,RL4
0abbf2  jmpr cc_UC,0x0abc1e
0abbf4  LAB_0abbf4: movb RL4,[r0]
0abbf6  cmpb RL4,0xe10d
0abbfa  jmpr cc_NC,0x0abc0e
0abbfc  movbz r12,0xe10d
0abc00  movbz r13,0xe105
0abc04  calls 0x0990aa
0abc08  movb 0xe109,RL4
0abc0c  jmpr cc_UC,0x0abc1e
0abc0e  LAB_0abc0e: movb RL4,[r0]
0abc10  movbz r12,RL4
0abc12  movbz r13,0xe105
0abc16  calls 0x0990aa
0abc1a  movb 0xe109,RL4
0abc1e  LAB_0abc1e: movb RL4,0xe105
0abc22  movb 0xe10a,RL4
0abc26  movb RL5,0xe10b
0abc2a  cmpb RL5,#0x0
0abc2c  jmpr cc_NE,0x0abc4c
0abc2e  movb RL3,0xe109
0abc32  cmpb RL3,0x1f60
0abc36  jmpr cc_SGE,0x0abc6a
0abc38  mov r12,#0x5f4e
0abc3c  addb RL3,#0x80
0abc40  movbz r13,RL3
0abc42  calls 0x09836c
0abc46  movb 0xe10b,RL4
0abc4a  jmpr cc_UC,0x0abc6a
0abc4c  LAB_0abc4c: movb RL4,0xe2d7
0abc50  cmpb RL4,0x1d5e
0abc54  jmpr cc_UGT,0x0abc60
0abc56  movb RL5,0xe109
0abc5a  cmpb RL5,0x1f60
0abc5e  jmpr cc_SLE,0x0abc66
0abc60  LAB_0abc60: movb 0xe10b,0xff1c
0abc64  jmpr cc_UC,0x0abc6a
0abc66  LAB_0abc66: addb 0xe10b,0xff1e
0abc6a  LAB_0abc6a: movb RL4,0xe10c
0abc6e  cmpb RL4,#0x0
0abc70  jmpr cc_NE,0x0abc90
0abc72  movb RL5,0xe109
0abc76  cmpb RL5,0x1f61
0abc7a  jmpr cc_SLE,0x0abca4
0abc7c  mov r12,#0x5f56
0abc80  addb RL5,#0x80
0abc84  movbz r13,RL5
0abc86  calls 0x09836c
0abc8a  movb 0xe10c,RL4
0abc8e  jmpr cc_UC,0x0abca4
0abc90  LAB_0abc90: movb RL4,0xe109
0abc94  cmpb RL4,0x1f61
0abc98  jmpr cc_SGE,0x0abca0
0abc9a  movb 0xe10c,0xff1c
0abc9e  jmpr cc_UC,0x0abca4
0abca0  LAB_0abca0: addb 0xe10c,0xff1e
0abca4  LAB_0abca4: movb RL4,0xe10b
0abca8  cmpb RL4,#0x0
0abcaa  jmpr cc_NE,0x0abcf0
0abcac  movb RL5,0xe10c
0abcb0  cmpb RL5,#0x0
0abcb2  jmpr cc_NE,0x0abcf0
0abcb4  movb RL3,0xe107
0abcb8  cmpb RL3,0xe108
0abcbc  jmpr cc_NC,0x0abcc6
0abcbe  jmpr cc_UC,0x0abcc0
0abcc0  LAB_0abcc0: movb RL4,0xe107
0abcc4  jmpr cc_UC,0x0abcca
0abcc6  LAB_0abcc6: movb RL4,0xe108
0abcca  LAB_0abcca: movb [r0],RL4
0abccc  cmpb RL4,0xe10e
0abcd0  jmpr cc_UGT,0x0abce8
0abcd2  cmpb RL4,0xe10d
0abcd6  jmpr cc_NC,0x0abce2
0abcd8  movb RL5,0xe10d
0abcdc  movb 0xe105,RL5
0abce0  jmpr cc_UC,0x0abcf0
0abce2  LAB_0abce2: movb 0xe105,[r0]
0abce6  jmpr cc_UC,0x0abcf0
0abce8  LAB_0abce8: movb RL4,0xe10e
0abcec  movb 0xe105,RL4
0abcf0  LAB_0abcf0: mov r9,0xca54
0abcf4  mov r12,#0x5f2e
0abcf8  movbz r13,0xe2c0
0abcfc  movbz r14,0xe105
0abd00  calls 0x097e3e
0abd04  mov 0xca58,r4
0abd08  mov r12,#0x5f3a
0abd0c  movb RL4,0xe104
0abd10  addb RL4,#0x80
0abd14  movbz r13,RL4
0abd16  mov r14,0xca5a
0abd1a  add r14,#0x8000
0abd1e  calls 0x097b7c
0abd22  add r4,#0x8000
0abd26  mov 0xca56,r4
0abd2a  movbz r12,0xe105
0abd2e  movbz r13,0xe10a
0abd32  calls 0x0990aa
0abd36  movb RL6,RL4
0abd38  cmpb RL6,0x1f60
0abd3c  jmpr cc_SGE,0x0abd50
0abd3e  mov r12,0xca54
0abd42  movbz r13,0x19ee
0abd46  calls 0x098e22
0abd4a  mov 0xca54,r4
0abd4e  jmpr cc_UC,0x0abda8
0abd50  LAB_0abd50: cmpb RL6,0x1f61
0abd54  jmpr cc_SLE,0x0abd68
0abd56  mov r12,0xca54
0abd5a  movbz r13,0x19ef
0abd5e  calls 0x098e22
0abd62  mov 0xca54,r4
0abd66  jmpr cc_UC,0x0abda8
0abd68  LAB_0abd68: movb RL4,0xe104
0abd6c  cmpb RL4,#0x0
0abd6e  jmpr cc_SGE,0x0abd7a
0abd70  jmpr cc_UC,0x0abd72
0abd72  LAB_0abd72: movb RL4,0xe104
0abd76  negb RL4
0abd78  jmpr cc_UC,0x0abd7e
0abd7a  LAB_0abd7a: movb RL4,0xe104
0abd7e  LAB_0abd7e: cmpb RL4,0x1f3a
0abd82  jmpr cc_UGT,0x0abda8
0abd84  mov r12,#0x5f46
0abd88  movb RL4,0xe104
0abd8c  addb RL4,#0x80
0abd90  movbz r13,RL4
0abd92  calls 0x09808a
0abd96  mov r13,r4
0abd98  add r13,#0x8000
0abd9c  mov r12,0xca54
0abda0  calls 0x0984b2
0abda4  mov 0xca54,r4
0abda8  LAB_0abda8: mov r7,0xca58
0abdac  mov r8,r7
0abdae  ashr r8,#0xf
0abdb0  mov r4,0xca54
0abdb4  mov r5,r4
0abdb6  ashr r5,#0xf
0abdb8  add r7,r4
0abdba  addc r8,r5
0abdbc  mov r4,0xca56
0abdc0  mov r5,r4
0abdc2  ashr r5,#0xf
0abdc4  add r7,r4
0abdc6  addc r8,r5
0abdc8  cmp r8,#0x0
0abdca  jmpr cc_SGT,0x0abde2
0abdcc  jmpr cc_SLT,0x0abdd4
0abdce  cmp r7,#0x333
0abdd2  jmpr cc_NC,0x0abde2
0abdd4  LAB_0abdd4: mov r5,#0x666
0abdd8  mov 0xca52,r5
0abddc  mov 0xca54,r9
0abde0  jmpr cc_UC,0x0abe04
0abde2  LAB_0abde2: cmp r8,#0x0
0abde4  jmpr cc_SLT,0x0abdfc
0abde6  jmpr cc_SGT,0x0abdee
0abde8  cmp r7,#0x7ccc
0abdec  jmpr cc_ULE,0x0abdfc
0abdee  LAB_0abdee: mov r4,#0xf999
0abdf2  mov 0xca52,r4
0abdf6  mov 0xca54,r9
0abdfa  jmpr cc_UC,0x0abe04
0abdfc  LAB_0abdfc: mov r4,r7
0abdfe  shl r4,#0x1
0abe00  mov 0xca52,r4
0abe04  LAB_0abe04: jb 0xfd2c.0xf,0x0abe18
0abe08  movb 0xe106,0xff1c
0abe0c  movb 0xe10b,0xff1c
0abe10  movb 0xe10c,0xff1c
0abe14  jmpa cc_UC,0x0abfd4
0abe18  LAB_0abe18: jnb 0xfd2e.0x4,0x0abe2e
0abe1c  movb RL4,#0x3
0abe1e  movb 0xe106,RL4
0abe22  movb 0xe10b,0xff1c
0abe26  movb 0xe10c,0xff1c
0abe2a  jmpa cc_UC,0x0abfd4
0abe2e  LAB_0abe2e: jb 0xfd2e.0x3,0x0abe36
0abe32  jmpa cc_UC,0x0abfd4
0abe36  LAB_0abe36: jnb 0xfd2e.0x4,0x0abe3e
0abe3a  jmpa cc_UC,0x0abfd4
0abe3e  LAB_0abe3e: movb RL4,#0x1
0abe40  movb 0xe106,RL4
0abe44  movb 0xe10b,0xff1c
0abe48  movb 0xe10c,0xff1c
0abe4c  jmpa cc_UC,0x0abfd4
0abe50  caseD_3: movb RL4,0x1f5f
0abe54  movb 0xe105,RL4
0abe58  mov r9,0xca54
0abe5c  mov r12,#0x5f2e
0abe60  movbz r13,0xe2c0
0abe64  movbz r14,RL4
0abe66  calls 0x097e3e
0abe6a  mov 0xca58,r4
0abe6e  mov r12,#0x5f3a
0abe72  movb RL4,0xe104
0abe76  addb RL4,#0x80
0abe7a  movbz r13,RL4
0abe7c  mov r14,0xca5a
0abe80  add r14,#0x8000
0abe84  calls 0x097b7c
0abe88  add r4,#0x8000
0abe8c  mov 0xca56,r4
0abe90  movb RL4,0xe104
0abe94  cmpb RL4,#0x0
0abe96  jmpr cc_SGE,0x0abea2
0abe98  jmpr cc_UC,0x0abe9a
0abe9a  LAB_0abe9a: movb RL4,0xe104
0abe9e  negb RL4
0abea0  jmpr cc_UC,0x0abea6
0abea2  LAB_0abea2: movb RL4,0xe104
0abea6  LAB_0abea6: cmpb RL4,0x1f3a
0abeaa  jmpr cc_UGT,0x0abed0
0abeac  mov r12,#0x5f46
0abeb0  movb RL4,0xe104
0abeb4  addb RL4,#0x80
0abeb8  movbz r13,RL4
0abeba  calls 0x09808a
0abebe  mov r13,r4
0abec0  add r13,#0x8000
0abec4  mov r12,0xca54
0abec8  calls 0x0984b2
0abecc  mov 0xca54,r4
0abed0  LAB_0abed0: mov r7,0xca58
0abed4  mov r8,r7
0abed6  ashr r8,#0xf
0abed8  mov r4,0xca54
0abedc  mov r5,r4
0abede  ashr r5,#0xf
0abee0  add r7,r4
0abee2  addc r8,r5
0abee4  mov r4,0xca56
0abee8  mov r5,r4
0abeea  ashr r5,#0xf
0abeec  add r7,r4
0abeee  addc r8,r5
0abef0  cmp r8,#0x0
0abef2  jmpr cc_SGT,0x0abf0a
0abef4  jmpr cc_SLT,0x0abefc
0abef6  cmp r7,#0x333
0abefa  jmpr cc_NC,0x0abf0a
0abefc  LAB_0abefc: mov r5,#0x666
0abf00  mov 0xca52,r5
0abf04  mov 0xca54,r9
0abf08  jmpr cc_UC,0x0abf2c
0abf0a  LAB_0abf0a: cmp r8,#0x0
0abf0c  jmpr cc_SLT,0x0abf24
0abf0e  jmpr cc_SGT,0x0abf16
0abf10  cmp r7,#0x7ccc
0abf14  jmpr cc_ULE,0x0abf24
0abf16  LAB_0abf16: mov r4,#0xf999
0abf1a  mov 0xca52,r4
0abf1e  mov 0xca54,r9
0abf22  jmpr cc_UC,0x0abf2c
0abf24  LAB_0abf24: mov r4,r7
0abf26  shl r4,#0x1
0abf28  mov 0xca52,r4
0abf2c  LAB_0abf2c: jb 0xfd2c.0xf,0x0abf36
0abf30  movb 0xe106,0xff1c
0abf34  jmpr cc_UC,0x0abfd4
0abf36  LAB_0abf36: jnb 0xfd2e.0x3,0x0abf46
0abf3a  jb 0xfd2e.0x4,0x0abf46
0abf3e  movb RL4,#0x1
0abf40  movb 0xe106,RL4
0abf44  jmpr cc_UC,0x0abfd4
0abf46  LAB_0abf46: jnb 0xfd2e.0x5,0x0abfd4
0abf4a  jb 0xfd2e.0x4,0x0abfd4
0abf4e  jb 0xfd2e.0x3,0x0abfd4
0abf52  movb RL4,#0x2
0abf54  movb 0xe106,RL4
0abf58  jmpr cc_UC,0x0abfd4
0abf5a  caseD_4: jb 0xfd2e.0x4,0x0abf66
0abf5e  jb 0xfd2e.0x6,0x0abf66
0abf62  jnb 0xfd2e.0x2,0x0abf74
0abf66  LAB_0abf66: movb RL4,0x1f5f
0abf6a  movb 0xe105,RL4
0abf6e  mov 0xca52,0xff1e
0abf72  jmpr cc_UC,0x0abf80
0abf74  LAB_0abf74: movb RL4,0x1f63
0abf78  movb 0xe105,RL4
0abf7c  mov 0xca52,0xff1c
0abf80  LAB_0abf80: mov 0xca58,0xff1c
0abf84  mov 0xca56,0xff1c
0abf88  mov 0xca54,0xff1c
0abf8c  jnb 0xfdaa.0xc,0x0abfd4
0abf90  movb 0xe106,0xff1c
0abf94  jmpr cc_UC,0x0abfd4
0abf96  caseD_5: movb RL4,0x1f64
0abf9a  movb 0xe105,RL4
0abf9e  mov r12,#0x5f2e
0abfa2  movbz r13,0xe2c0
0abfa6  movbz r14,RL4
0abfa8  calls 0x097e3e
0abfac  mov 0xca58,r4
0abfb0  shl r4,#0x1
0abfb2  mov 0xca52,r4
0abfb6  mov 0xca56,0xff1c
0abfba  mov 0xca54,0xff1c
0abfbe  jnb 0xfd30.0x8,0x0abfc6
0abfc2  jnb 0xfdaa.0xc,0x0abfca
0abfc6  LAB_0abfc6: jb 0xfd2e.0x2,0x0abfd4
0abfca  LAB_0abfca: movb 0xe106,0xff1c
0abfce  jmpr cc_UC,0x0abfd4
0abfd0  LAB_0abfd0: movb 0xe106,0xff1c
0abfd4  LAB_0abfd4: jnb 0xfd2e.0x1,0x0abfe2
0abfd8  mov r4,#0xb333
0abfdc  mov 0xca50,r4
0abfe0  jmpr cc_UC,0x0ac00e
0abfe2  LAB_0abfe2: mov r4,0xcaa6
0abfe6  jnb r4.0x7,0x0abff4
0abfea  mov r5,0xcada
0abfee  mov 0xca50,r5
0abff2  jmpr cc_UC,0x0ac00e
0abff4  LAB_0abff4: movb RL4,0x224e
0abff8  cmpb RL4,#0x0
0abffa  jmpr cc_EQ,0x0ac006
0abffc  mov r4,0x19a4
0ac000  mov 0xca50,r4
0ac004  jmpr cc_UC,0x0ac00e
0ac006  LAB_0ac006: mov r4,0xca52
0ac00a  mov 0xca50,r4
0ac00e  LAB_0ac00e: mov r4,0xca50
0ac012  cmp r4,#0x666
0ac016  jmpr cc_NC,0x0ac022
0ac018  mov r5,#0x666
0ac01c  mov 0xca50,r5
0ac020  jmpr cc_UC,0x0ac034
0ac022  LAB_0ac022: mov r4,0xca50
0ac026  cmp r4,#0xf999
0ac02a  jmpr cc_ULE,0x0ac034
0ac02c  mov r5,#0xf999
0ac030  mov 0xca50,r5
0ac034  LAB_0ac034: mov r4,0xca50
0ac038  mov r2,#0xea6
0ac03c  mulu r4,r2
0ac03e  mov r5,0xfe0c
0ac042  mov r4,0xfe0e
0ac046  mov 0xf7c4,0xfe0c
0ac04a  movbz r12,0xe105
0ac04e  movbz r13,0xe30e
0ac052  calls 0x0990aa
0ac056  movb 0xe104,RL4
0ac05a  add r0,#0x2
0ac05c  mov r6,[r0+]
0ac05e  mov r7,[r0+]
0ac060  mov r8,[r0+]
0ac062  mov r9,[r0+]
0ac064  rets
*/
