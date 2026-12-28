// ign_isr_cc4 @ 09f8c0  (4750 bytes)

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Instruction at (ram,0x0981cf) overlaps instruction at (ram,0x0981cc)
    */
/* WARNING: This function may have set the stack pointer */
/* WARNING: Removing unreachable block (ram,0x09861c) */
/* WARNING: Removing unreachable block (ram,0x098636) */
/* WARNING: Removing unreachable block (ram,0x095c0e) */
/* WARNING: Removing unreachable block (ram,0x094bb2) */
/* WARNING: Removing unreachable block (ram,0x091cb2) */
/* WARNING: Removing unreachable block (ram,0x094c16) */
/* WARNING: Removing unreachable block (ram,0x090e62) */
/* WARNING: Removing unreachable block (ram,0x090e6e) */
/* WARNING: Removing unreachable block (ram,0x090e56) */
/* WARNING: Removing unreachable block (ram,0x091ca8) */
/* WARNING: Removing unreachable block (ram,0x091caa) */
/* WARNING: Removing unreachable block (ram,0x09fd88) */
/* WARNING: Removing unreachable block (ram,0x092098) */
/* WARNING: Removing unreachable block (ram,0x092506) */
/* WARNING: Removing unreachable block (ram,0x090e6a) */
/* WARNING: Removing unreachable block (ram,0x09faa8) */
/* WARNING: Removing unreachable block (ram,0x0940e8) */
/* WARNING: Removing unreachable block (ram,0x0940f4) */
/* WARNING: Removing unreachable block (ram,0x0940fe) */
/* WARNING: Removing unreachable block (ram,0x096702) */
/* WARNING: Removing unreachable block (ram,0x09407c) */
/* WARNING: Removing unreachable block (ram,0x094090) */
/* WARNING: Removing unreachable block (ram,0x09408c) */
/* WARNING: Removing unreachable block (ram,0x094096) */
/* WARNING: Removing unreachable block (ram,0x0940ac) */
/* WARNING: Removing unreachable block (ram,0x0940a8) */
/* WARNING: Removing unreachable block (ram,0x0940b2) */
/* WARNING: Removing unreachable block (ram,0x098d14) */
/* WARNING: Switch with 1 destination removed at 0x09ec88 : 256 cases all go to same destination */
/* WARNING: Switch with 1 destination removed at 0x09edfa : 256 cases all go to same destination */
/* WARNING: Type propagation algorithm not settling */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Makes the sparks of coil index 0 (cylinder 1, pin P2.4, high = charging). State byte 0xCD2A picks
   the step from table 0x9365A: plan the charging start from the spark angle 0xCD2E and the charging
   time 0xF6EC counted in teeth, at most 30 teeth (09f8e4); count teeth (09f9d6), then exact time
   (09fa9c); pin high (09fb7c); wait for the spark tooth and time (09fc7c, 09fcda); pin low = spark
   (09fde2); then ready for the next one (09fe9c), or repeat sparks while cranking with coolant
   below 60 °C (FD8A.9, cal 0x7036E, 0d50e6: 09febe, 09ff4e, pause 0xF6EE, charge 0xF6F0, for at
   most 60 ms). While coil-cut bit FD88.0 is set the pin stays untouched. If the spark is due before
   the full charge the charge is cut short, the spark is not delayed (09fb48). A second timer ends a
   charge that lasts too long (queue 0xF6FC, 0xF704, interrupt 0a15c2) */

ushort ign_isr_cc4(ushort param_1,ushort param_2,ushort param_3,ushort param_4)

{
  bool bVar1;
  bool bVar2;
  undefined4 uVar3;
  short sVar4;
  undefined1 uVar5;
  ushort uVar6;
  ushort uVar7;
  undefined3 uVar8;
  ushort uVar9;
  byte bVar10;
  ushort *puVar11;
  ushort *puVar12;
  short sVar13;
  undefined1 *puVar14;
  undefined1 uVar15;
  byte bVar16;
  undefined1 *in_r1;
  byte bVar19;
  ushort uVar17;
  undefined1 *puVar18;
  byte bVar20;
  ushort in_r2;
  undefined1 *in_r3;
  char cVar21;
  byte bVar22;
  undefined1 uVar23;
  byte bVar24;
  undefined2 uVar25;
  ushort uVar26;
  ushort in_r4;
  byte bVar27;
  char cVar28;
  ushort unaff_r6;
  byte bVar29;
  ushort unaff_r7;
  byte bVar31;
  undefined1 *puVar30;
  short sVar32;
  ushort unaff_r9;
  ushort in_r11;
  ushort uVar33;
  ushort in_MDL;
  undefined4 uVar34;
  undefined1 auStack_80 [120];
  ushort local_8;
  undefined1 auStack_6 [4];
  
  uVar17 = PSW;
  sVar32 = CC15;
  uVar33 = DAT_00fd00;
  __atomic(1);
  PSW = PSW & 0xfff | 0x9000;
  CCM1 = CCM1 | 0xf;
  puVar11 = &local_8;
  puVar12 = &local_8;
  uVar23 = SUB21(&local_8,0);
  bVar22 = (byte)&local_8;
  uVar26 = *(ushort *)((uint3)v_ign_state + 0x9365a);
  bVar2 = uVar26 == 0;
  bVar20 = (byte)in_r2;
  bVar29 = (byte)unaff_r7;
  bVar16 = (byte)in_r1;
  bVar24 = (byte)in_r4;
  bVar27 = (byte)(in_r4 >> 8);
  bVar10 = (byte)&local_8;
  uVar15 = (undefined1)((ushort)&local_8 >> 8);
  cVar21 = (char)in_r3;
  bVar19 = (byte)((ushort)in_r1 >> 8);
  sVar4 = _c_hdr_cal_id;
  uVar5 = DAT_070002;
  uVar6 = DAT_07001c;
  uVar7 = ram0x07001d;
  bVar31 = (byte)(unaff_r7 >> 8);
  uVar9 = CC3IC;
  switch(v_ign_state) {
  case 0:
    if (0x15 < (ushort)(*(short *)(DAT_00fcfe + -2) - *(short *)(DAT_00fcfe + -4))) {
      v_tooth_period = *(short *)(DAT_00fcfe + -2) - *(short *)(DAT_00fcfe + -4);
    }
    uVar33 = (ushort)v_coil_dwell._1_1_;
    uVar26 = (short)v_coil_dwell * 0x100;
    if ((0x48 < uVar33) && ((0x49 < uVar33 || (0x3dff < uVar26)))) {
      uVar33 = 0x49;
      uVar26 = 0x3e00;
    }
    uVar26 = (ushort)(CONCAT22(uVar33,uVar26) / (uint)v_tooth_period);
    if (((uVar17 & 4) != 0) || (0x1dff < uVar26)) {
      uVar26 = 0x1e00;
    }
    uVar33 = (ushort)DAT_070d2e * 0x10 + 0x2000;
    bVar22 = (byte)(uVar33 - uVar26 >> 8);
    if (uVar33 < uVar26) {
      bVar22 = 0;
    }
    if ((v_pwr_flags & 1) == 0) {
      puVar14 = (undefined1 *)((short)CC4 + -0x5c);
    }
    else {
      puVar14 = (undefined1 *)((short)CC4 + -0x20);
    }
    if ((short)puVar14 < 0) {
      puVar14 = puVar14 + 0x78;
    }
    if ((byte)puVar14 < bVar22) {
      bVar22 = bVar22 - (byte)puVar14;
      if (bVar22 < 0x10) {
        if ((v_crk_flags2 & 0x100) == 0) {
          uVar33 = (ushort)bVar22;
          uVar26 = (short)CC4 + uVar33;
          v_ign_state = 2;
        }
        else {
          uVar33 = 1;
          uVar26 = (short)CC4 + 1;
          v_ign_state = 0x12;
        }
      }
      else {
        uVar33 = 0x10;
        uVar26 = (short)CC4 + 0x10;
      }
      if (0x78 < uVar26) {
        uVar26 = uVar26 - 0x78;
      }
      CCM1 = CCM1 & 0xfff9 | 0xf;
      uVar17 = -((short)CC4 - T0);
      if ((short)uVar17 < 0) {
        uVar17 = uVar17 + 0x78;
      }
      if (uVar33 <= uVar17) {
        CC4IC = CC4IC | 0x80;
      }
      CC4 = (undefined1 *)uVar26;
      uVar26 = ign_isr_epilogue();
      return uVar26;
    }
    break;
  case 1:
    v_wdm_seed = uRam09343a;
    goto code_r0x099d00;
  case 2:
    break;
  case 3:
    DAT_00f948 = 0xcd2e;
    DAT_00f946 = DAT_00fe38;
    PW0 = (short)((uint)(param_3 + 1) * (uint)param_1 >> 0x10);
    DAT_00cdde = 0;
    DAT_00f71e = 0x249f;
    DAT_00f720 = 0;
    CC29 = T8 + 0x249f;
    __atomic(1);
    CCM7 = CCM7 & 0xff2f | 0xf0;
    CC29IC = 0x50;
    CC16IC = 0;
    DAT_00f722 = 0x753;
    DAT_00f724 = 0;
    CC16 = T8 + 0x753;
    __atomic(1);
    T2IC = 0x47;
    v_sched_evt_enable = v_sched_evt_enable | 0x8000;
    P7 = P7 & 0xfff7 | 0x20;
    DP7 = DP7 & 0xffd7 | 0x28;
    PT3 = 0;
    DAT_00fe3e = PP3;
    DAT_00cd3e = bVar16;
    __atomic(3);
    PW3 = 0;
    PWMCON0 = PWMCON0 & 0xff7f | 0x909;
    PWMCON1 = PWMCON1 | 9;
    __atomic(3);
    DAT_00fdc8 = DAT_00fdc8 & 0xfaff | 0x1000;
    v_ext_latch = v_ext_latch | 0x1500;
    __atomic(3);
    DAT_00a000 = v_ext_latch;
    CC8IC = 0x4d;
    __atomic(1);
    CCM2 = CCM2 & 0xfff1 | 0xf;
    uVar26 = CCM4 & 0xfff2 | 0xf;
    uVar33 = P8 | 1;
    uVar17 = DP8 & 0xfffe | 1;
    if ((DAT_00fd76 & 0x200) != 0) {
      CC17IC = 0;
      DAT_00f726 = 0x493e;
      DAT_00f728 = 0;
      CC17 = T8 + 0x493e;
      __atomic(1);
      T3IC = 0x51;
      uVar26 = CCM4 & 0xff22 | 0xff;
      uVar33 = P8 | 3;
      uVar17 = DP8 & 0xfffc | 3;
    }
    DP8 = uVar17;
    P8 = uVar33;
    CCM4 = uVar26;
    return 0;
  case 4:
    if ((DAT_00fd88 & 0x100) == 0) {
      P2 = P2 | 0x10;
      DAT_00fd88 = DAT_00fd88 | 0x1000;
      if (v_coil_on_bits == 0) {
        T2 = 0x2e;
        T2CON = 0xdc;
        v_coil_on_stamp = T1;
      }
      v_coil_on_bits = v_coil_on_bits | 1;
    }
    uVar26 = (short)((uint)v_ign_dwell_factor * ZEXT24(in_r1) >> 0x10) * 2;
    if (0x493e < uVar26) {
      uVar26 = 0x493e;
    }
    sVar32 = uVar26 + T8;
    uVar26 = (ushort)v_spark_q_wr;
    *(undefined2 *)(&v_spark_q_id + uVar26) = 0;
    *(short *)(&v_spark_q_time + uVar26) = sVar32;
    while ((byte)uVar26 != v_spark_q_rd) {
      uVar33 = uVar26 - 2 & 7;
      if (*(short *)(&v_spark_q_time + uVar33) - sVar32 < 0) goto LAB_09fc12;
      uVar25 = *(undefined2 *)(&v_spark_q_time + uVar33);
      *(short *)(&v_spark_q_time + uVar33) = sVar32;
      *(undefined2 *)(&v_spark_q_time + uVar26) = uVar25;
      uVar25 = *(undefined2 *)(&v_spark_q_id + uVar33);
      *(undefined2 *)(&v_spark_q_id + uVar33) = *(undefined2 *)(&v_spark_q_id + uVar26);
      *(undefined2 *)(&v_spark_q_id + uVar26) = uVar25;
      sVar32 = *(short *)(&v_spark_q_time + uVar33);
      uVar26 = uVar33;
    }
    CCM6 = CCM6 & 0xfff | 0xe000;
    CC27 = sVar32;
    if ((sVar32 == T8) || (sVar32 - T8 < 0)) {
      SSCEIC = SSCEIC | 0x80;
    }
LAB_09fc12:
    v_spark_q_wr = v_spark_q_wr + 2 & 7;
    cVar21 = (char)T0;
    if ((v_pwr_flags & 1) == 0) {
      bVar22 = cVar21 + 0xa4;
    }
    else {
      bVar22 = cVar21 - 0x20;
    }
    if ((char)bVar22 < '\0') {
      bVar22 = bVar22 + 0x78;
    }
    if (bVar22 < 0x20) {
      v_ign_state = 6;
      if ((v_pwr_flags & 1) == 0) {
        CC4 = (undefined1 *)0x4;
        cVar28 = '\\';
      }
      else {
        CC4 = (undefined1 *)0x40;
        cVar28 = ' ';
      }
      CCM1 = CCM1 & 0xfff9 | 0xf;
      bVar22 = -(cVar28 - cVar21);
      if ((char)bVar22 < '\0') {
        bVar22 = bVar22 + 0x78;
      }
      if (0x1f < bVar22) {
        CC4IC = CC4IC | 0x80;
      }
      uVar26 = ign_isr_epilogue();
      return uVar26;
    }
  case 6:
    if ((v_pwr_flags & 1) == 0) {
      cVar21 = (char)(((ushort)DAT_070d2e << 4) >> 8);
      bVar22 = cVar21 + 0x7c;
      cVar28 = '\\';
    }
    else {
      cVar21 = (char)(((ushort)DAT_070d2e << 4) >> 8);
      bVar22 = cVar21 + 0x40;
      cVar28 = ' ';
    }
    if (0x78 < bVar22) {
      bVar22 = bVar22 + 0x88;
    }
    CC4 = (undefined1 *)(ushort)bVar22;
    CCM1 = CCM1 & 0xfff9 | 0xf;
    bVar22 = -(cVar28 - (char)T0);
    if ((char)bVar22 < '\0') {
      bVar22 = bVar22 + 0x78;
    }
    if ((byte)(cVar21 + 0x20U) <= bVar22) {
      CC4IC = CC4IC | 0x80;
    }
    v_ign_state = 8;
    uVar26 = ign_isr_epilogue();
    return uVar26;
  case 5:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 7:
    goto switchD_09f8e2_caseD_7;
  case 8:
    if (0x15 < (ushort)(*(short *)(DAT_00fcfe + -2) - *(short *)(DAT_00fcfe + -4))) {
      v_tooth_period = *(short *)(DAT_00fcfe + -2) - *(short *)(DAT_00fcfe + -4);
    }
    uVar26 = DAT_00f6f6;
    if ((v_pwr_flags & 0x80) != 0) {
      T3CON = T3CON & 0xffbf;
      puVar14 = v_t1_ovf;
      if ((short)T1 < 0) {
        if ((-1 - (short)T1 < 0) && (__atomic(2), (T1IC & 0x80) == 0)) {
          puVar14 = v_t1_ovf + -1;
        }
      }
      else {
        __atomic(2);
        if ((T1IC & 0x80) != 0) {
          puVar14 = v_t1_ovf + 1;
        }
      }
      uVar26 = (short)T1 - (short)DAT_00f70c;
      puVar14 = puVar14 + (-(ushort)(T1 < DAT_00f70c) - (short)DAT_00f70e);
      if ((puVar14 < DAT_00f710 || puVar14 == DAT_00f710 && uVar26 < T3) ||
         (((short)puVar14 - (short)DAT_00f710 == (ushort)(uVar26 < T3) && (uVar26 - T3 < 0x38)))) {
        v_pwr_flags = v_pwr_flags & 0xfbff;
        uVar33 = 0x8000;
      }
      else {
        uVar33 = ((v_pwr_flags & 0x400) >> 10 ^ 1) << 0xf;
        v_pwr_flags = v_pwr_flags | 0x400;
      }
      if ((DAT_00f710 == (undefined1 *)0x0) && ((T3 & 0x8000) == 0)) {
        uVar33 = uVar33 | T3;
      }
      else {
        uVar33 = uVar33 | 0x7fff;
      }
      uVar26 = uVar33;
      if ((v_pwr_flags & 1) == 0) {
        uVar26 = DAT_00f6f6;
        DAT_00f6fa = uVar33;
      }
    }
    DAT_00f6f6 = uVar26;
    uVar26 = T0;
    if (T0 == 0) {
      uVar26 = 0x78;
    }
    sVar32 = uVar26 - (short)CC4;
    if (sVar32 == 0) {
      puVar14 = (undefined1 *)
                (v_tooth_period +
                (short)((uint)(ushort)((short)in_r1 << 8) * (uint)v_tooth_period >> 0x10));
    }
    else {
      if (sVar32 < 0) {
        sVar32 = sVar32 + 0x78;
      }
      if (sVar32 == 1) {
        puVar14 = (undefined1 *)((uint)(ushort)((short)in_r1 << 8) * (uint)v_tooth_period >> 0x10);
      }
      else {
        puVar14 = (undefined1 *)0x0;
      }
    }
    CC4 = puVar14 + CC15;
    if ((DAT_00fd88 & 0x100) == 0) {
      uVar26 = CCM1 & 0xfff2;
    }
    else {
      uVar26 = CCM1 & 0xfff1;
    }
    CCM1 = uVar26 | 0xf;
    if ((CC4 == T1) || ((short)CC4 - (short)T1 < 0)) {
      CC4IC = CC4IC | 0x80;
    }
    v_ign_state = 10;
    uVar26 = ign_isr_epilogue();
    return uVar26;
  case 9:
    P2 = P2 | 4;
    return in_r4;
  case 10:
    P2 = P2 & 0xffef;
    bVar22 = v_coil_on_bits & 0xfe;
    v_coil_on_bits = v_coil_on_bits & 0xfe;
    if (bVar22 == 0) {
      T2CON = 0;
    }
    v_pwr_flags = v_pwr_flags & 0xffef;
    if ((DAT_00fd88 & 0x1000) != 0) {
      DAT_00fd88 = DAT_00fd88 & 0xefff;
      uVar33 = (ushort)v_spark_q_rd;
      sVar32 = *(short *)(&v_spark_q_id + uVar33);
      uVar26 = uVar33;
      while (sVar32 != 0) {
        uVar26 = uVar26 + 2 & 7;
        uVar25 = *(undefined2 *)(&v_spark_q_time + uVar26);
        *(undefined2 *)(&v_spark_q_time + uVar26) = *(undefined2 *)(&v_spark_q_time + uVar33);
        *(undefined2 *)(&v_spark_q_time + uVar33) = uVar25;
        sVar32 = *(short *)(&v_spark_q_id + uVar26);
        *(undefined2 *)(&v_spark_q_id + uVar26) = *(undefined2 *)(&v_spark_q_id + uVar33);
        *(short *)(&v_spark_q_id + uVar33) = sVar32;
      }
      *(short *)(&v_spark_q_time + uVar33) = T8;
      SSCEIC = SSCEIC | 0x80;
    }
    if (((DAT_00fd88 & 0x100) != 0) || ((v_pwr_flags & 0x200) == 0)) {
      if ((DAT_00fd88 & 0x100) == 0) {
        T3 = 0;
        DAT_00f710 = (undefined1 *)0x0;
        v_pwr_flags = v_pwr_flags | 0x10;
        DAT_00f70e = v_t1_ovf;
        if ((short)T1 < 0) {
          if ((-1 - (short)T1 < 0) && (__atomic(2), (T1IC & 0x80) == 0)) {
            DAT_00f70e = v_t1_ovf + -1;
          }
        }
        else {
          __atomic(2);
          if ((T1IC & 0x80) != 0) {
            DAT_00f70e = v_t1_ovf + 1;
          }
        }
        DAT_00f70c = T1;
        __atomic(1);
        T3CON = T3CON & 0xffab | 0xff;
      }
      goto switchD_09f8e2_caseD_e;
    }
    DAT_00cd35 = 0;
    in_r1 = T1;
  case 0xc:
    P2 = P2 & 0xffef;
    DAT_00fd88 = DAT_00fd88 & 0xefff;
    bVar22 = v_coil_on_bits & 0xfe;
    v_coil_on_bits = v_coil_on_bits & 0xfe;
    if (bVar22 == 0) {
      T2CON = 0;
    }
    if ((((v_pwr_flags & 0x200) != 0) &&
        (DAT_00cd35 = DAT_00cd35 + 1, DAT_00cd35 <= (byte)USHORT_09370e)) &&
       ((ushort)((short)T1 - (short)in_r1) < 0x2bf2)) {
      bVar22 = prog_crk_cfg._1_1_ + 0x2d;
      if ((v_pwr_flags & 1) == 0) {
        uVar26 = 0x5c00;
switchD_09f8e2_caseD_b3:
        bVar10 = -((char)(uVar26 >> 8) - (char)T0);
        if ((char)bVar10 < '\0') {
          bVar10 = bVar10 + 0x78;
        }
        if (bVar10 < bVar22) goto LAB_09ff2e;
      }
      else {
        bVar10 = -(' ' - (char)T0);
        if ((char)bVar10 < '\0') {
          bVar10 = bVar10 + 0x78;
        }
        if (bVar10 < bVar22) {
LAB_09ff2e:
          v_ign_state = 0x10;
          CC4 = T1 + DAT_00f6ee;
          CCM1 = CCM1 & 0xfff1 | 0xf;
          if ((CC4 == T1) || ((short)CC4 - (short)T1 < 0)) {
            CC4IC = CC4IC | 0x80;
          }
          uVar26 = ign_isr_epilogue();
          return uVar26;
        }
      }
    }
switchD_09f8e2_caseD_e:
    uVar26 = v_pwr_flags & 1 ^ (v_pwr_flags & 0x100) >> 8;
    v_pwr_flags = v_pwr_flags & 0xfffe | uVar26;
    DAT_00fd88 = DAT_00fd88 & 0xfeff;
    if (uVar26 == 0) {
      CC4 = (undefined1 *)0x5c;
    }
    else {
      CC4 = (undefined1 *)0x20;
    }
    CCM1 = CCM1 & 0xfff9 | 0xf;
    v_ign_state = 0;
    uVar26 = ign_isr_epilogue();
    return uVar26;
  case 0xb:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xd:
    *(undefined2 *)((uint3)(param_3 & 0x3fff) + 0x70000) =
         *(undefined2 *)((uint3)(unaff_r7 & 0x3fff) + 0x70000);
code_r0x099d00:
    uVar25 = sys_wdm_answer_0();
    v_wdm_seed._1_1_ = (undefined1)((ushort)uVar25 >> 8);
    DAT_00cd87 = v_wdm_seed._1_1_;
    v_wdm_seed._0_1_ = (byte)uVar25;
    DAT_00cd88 = (byte)v_wdm_seed;
    DAT_00cf1f = 1;
    v_wdm_seed = CONCAT11(DAT_00cd7f,DAT_00cd7f);
    v_mon_alive_bits = v_wdm_seed;
    DAT_00cd89 = DAT_00cd7f;
    DAT_00cf20 = DAT_00cd7f;
    DAT_00cd8a = (undefined1)DAT_00fdd8;
    DAT_00cd8b = (undefined1)((ushort)DAT_00fdd8 >> 8);
    DAT_00cd8c = DAT_00cf0c;
    v_wdm_state = -0x53;
LAB_09a058:
    DAT_00cf0c = 0;
    v_wdm_tx_frame = 0xad;
    DAT_00cd8d = DAT_00cf0d;
    if ((v_rstcnt_mon != 0) && (v_rstcnt_mon < 8)) {
      if (DAT_00e7ce == 0xff) {
        if ((((v_crc_status & 0x20) != 0) && ((v_crc_status & 1) != 0)) &&
           ((v_crc_status & 0x400) != 0)) {
          DAT_00e7ce = 0;
          v_rstcnt_mon = v_rstcnt_mon - 1;
          sys_pair8_write(0xe7e2,0xe7e6,v_rstcnt_mon);
        }
      }
      else {
        DAT_00e7ce = DAT_00e7ce + 1;
      }
    }
    if (v_wdm_state == ';') {
      v_mon_status = v_mon_status & 0xfffb;
      v_wdm_tx_frame = 0x3b;
      DAT_00cd87 = v_rstcnt_a;
      DAT_00cd88 = v_rstcnt_mon;
      if (DAT_00cf28 != -1) {
        DAT_00cf28 = DAT_00cf28 + '\x01';
      }
LAB_09a20e:
      if ((v_mon_status & 0x1000) == 0) {
        DAT_00cd8a = (undefined1)DAT_00fdd8;
        DAT_00cd8b = (undefined1)((ushort)DAT_00fdd8 >> 8);
        DAT_00cd8c = DAT_00cf0c;
        DAT_00cf0c = 0;
        DAT_00cd8d = DAT_00cf0d;
      }
      else {
        DAT_00cd8a = 0;
        DAT_00cd8b = 0;
        DAT_00cd8c = 0;
        DAT_00cd8d = 0;
      }
    }
    if (((DAT_00f3a0 & 0x3e) != 0) || (sys_pair16_check(0xf3a0,0xf3b4), (PSW & 0x40) != 0)) {
      sys_wdm_error_reset(0xb);
    }
    if ((v_mon_status & 0x20) != 0) {
      sys_wdm_error_reset(10);
    }
    if (((v_mon_status & 0x80) != 0) || ((DAT_00fdfe & 0x800) == 0)) {
      sys_wdm_error_reset(9);
    }
    if (1 < v_rstcnt_mon) {
      if (7 < v_rstcnt_mon) {
        v_mon_status = v_mon_status | 8;
        goto LAB_09a2aa;
      }
      if (DAT_00cf26 < 0x33) {
        DAT_00cf26 = DAT_00cf26 + 1;
        v_mon_status = v_mon_status | 0x10;
        goto LAB_09a2aa;
      }
    }
    if ((v_mon_status & 1) == 0) {
      v_mon_status = v_mon_status & 0xffef;
    }
LAB_09a2aa:
    DAT_00cd8e = sys_xor8(0xcd86);
    uVar26 = sys_wdm_ssc_start();
    return uVar26;
  case 0xe:
    goto switchD_09f8e2_caseD_e;
  case 0xf:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x10:
    if (((v_pwr_flags & 0x200) != 0) && ((ushort)((short)T1 - (short)in_r1) < 0x2bf2)) {
      if ((v_pwr_flags & 1) == 0) {
        bVar22 = -('\\' - (char)T0);
        if ((char)bVar22 < '\0') {
          bVar22 = bVar22 + 0x78;
        }
      }
      else {
        bVar22 = -(' ' - (char)T0);
        if ((char)bVar22 < '\0') {
          bVar22 = bVar22 + 0x78;
        }
      }
      if (bVar22 < (byte)(prog_crk_cfg._1_1_ + 0x2dU)) {
        P2 = P2 | 0x10;
        DAT_00fd88 = DAT_00fd88 | 0x1000;
        if (v_coil_on_bits == 0) {
          T2 = 0x2e;
          T2CON = 0xdc;
          v_coil_on_stamp = T1;
        }
        v_coil_on_bits = v_coil_on_bits | 1;
        v_ign_state = 0xc;
        CC4 = (undefined1 *)((short)CC4 + v_coil_dwell_cold);
        CCM1 = CCM1 & 0xfff2 | 0xf;
        if ((CC4 == T1) || ((short)CC4 - (short)T1 < 0)) {
          CC4IC = CC4IC | 0x80;
        }
        uVar26 = ign_isr_epilogue();
        return uVar26;
      }
    }
    P2 = P2 & 0xffef;
    goto switchD_09f8e2_caseD_e;
  case 0x11:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x12:
    if (0x15 < (ushort)(*(short *)(DAT_00fcfe + -2) - *(short *)(DAT_00fcfe + -4))) {
      v_tooth_period = *(short *)(DAT_00fcfe + -2) - *(short *)(DAT_00fcfe + -4);
    }
    uVar33 = (ushort)v_coil_dwell._1_1_;
    uVar26 = (short)v_coil_dwell * 0x100;
    if ((0x48 < uVar33) && ((0x49 < uVar33 || (0x3dff < uVar26)))) {
      uVar33 = 0x49;
      uVar26 = 0x3e00;
    }
    uVar26 = (ushort)(CONCAT22(uVar33,uVar26) / (uint)v_tooth_period);
    if (((uVar17 & 4) != 0) || (0x1dff < uVar26)) {
      uVar26 = 0x1e00;
    }
    if ((v_pwr_flags & 1) == 0) {
      puVar14 = (undefined1 *)((short)CC4 + -0x5c);
    }
    else {
      puVar14 = (undefined1 *)((short)CC4 + -0x20);
    }
    if ((short)puVar14 < 0) {
      puVar14 = puVar14 + 0x78;
    }
    uVar33 = (ushort)DAT_070d2e * 0x10 + 0x2000;
    bVar22 = (byte)(uVar33 - uVar26 >> 8);
    if (uVar33 < uVar26) {
      bVar22 = 0;
    }
    if ((byte)puVar14 < bVar22) {
      uVar26 = (short)CC4 + 1;
      if (0x78 < uVar26) {
        uVar26 = (short)CC4 - 0x77;
      }
      CCM1 = CCM1 & 0xfff9 | 0xf;
      sVar32 = -((short)CC4 - T0);
      if (sVar32 < 0) {
        sVar32 = sVar32 + 0x78;
      }
      if (sVar32 != 0) {
        CC4IC = CC4IC | 0x80;
      }
      CC4 = (undefined1 *)uVar26;
      uVar26 = ign_isr_epilogue();
      return uVar26;
    }
    break;
  case 0x13:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x14:
    P2 = P2 & 0xffef;
    uVar26 = ign_isr_epilogue();
    return uVar26;
  case 0x15:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x16:
    do {
    } while ((int)((short)&local_8 * 2) * (int)((short)&local_8 * 2) == 0);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  case 0x17:
    T78CON = T78CON | 0x40;
    if ((v_crk_flags2 & 0x100) == 0) {
      CRIC = 0;
    }
    T6IC = T6IC & 0xff7f;
    v_crk_flags2 = v_crk_flags2 & 0xf7ff;
    uVar26 = FUN_09daf2();
    return uVar26;
  case 0x18:
    goto switchD_09f8e2_caseD_18;
  case 0x19:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x1a:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x1b:
    v_nvm_flags = v_nvm_flags & 0xfffb;
    return in_r4;
  case 0x1c:
    uVar26 = ign_trap69_reset();
    return uVar26;
  case 0x1d:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x1e:
                    /* far ptrs for the boot block: [0] 0x9796C sys_main, [1] 0xDFA10, [2] 0xDFA82,
                       [3] 0xDFA84, [4] 0x94166 io_adc_stop, [5] 0x94000 io_adc_init, [6] 0xE0514,
                       [7] 0x97ADA sys_hw_resume, [8] 0x97AEA sys_hw_shutdown, [9] 0x9A2BE, [10,11]
                       0xAFFFC, [12] 0x90052 prog id, [13] 0x90068; 0x9045C: cal 0x70000, 0x7004C,
                       0x7000C (cal CRC seed), 0x70010 */
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x1f:
    goto switchD_09f8e2_caseD_1f;
  case 0x20:
    if (bVar2) {
      *(byte *)((uint3)(unaff_r6 & 0x3fff) + 0x70000) = bVar29 + 4;
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x21:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x22:
    _PECC3 = CONCAT11(PECC3_1,PECC3 & DAT_005a45);
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x23:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x24:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x25:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x26:
                    /* CRC-16 table, 256 words, polynomial 1021, highest bit first (all 256 values
                       recalculated and equal). Only reader ccp_crc16 (0a9a7e, start value FFFF),
                       the checksum of a memory block for the CCP command BUILD_CHKSUM */
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x27:
    puVar11 = (ushort *)CONCAT11(uVar15,bVar10 * '\x02');
  case 0x50:
    DAT_00fd18 = DAT_00fd18 & 0xfffe | S0EIC & 1 ^ 1;
    _c_hdr_cal_id =
         CONCAT21(_DAT_070001,
                  c_hdr_cal_id + (char)CC29 + CARRY2((short)puVar11 * 4,(short)puVar11 * 4));
    uVar23 = 0;
switchD_09f8e2_caseD_91:
    *(undefined1 *)((uint3)(in_r2 & 0x3fff) + 0x70000) = uVar23;
    if ((DAT_00fd0e & 1) == 0) {
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
    DAT_00fd0e = DAT_00fd0e & 0xfffe;
switchD_09f8e2_caseD_4e:
    ADDRSEL1 = (ushort)c_hdr_cal_id;
    func_0x3f0000();
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x28:
    goto switchD_09f8e2_caseD_28;
  case 0x29:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x2a:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x2b:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x2c:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x2d:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x2e:
    DAT_00fd24 = DAT_00fd24 & 0xffef | ((DAT_00fd24 & 0x10) >> 4 & (CCM6 & 0x200) >> 9) << 4;
    CCM7 = CCM7 & 0xfeff;
    uRam00ff2c = uRam00ff2c & 0xffdf;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x2f:
    uVar26 = v_sched_evt_enable & 0x400;
    uVar33 = v_sched_evt_pend & 0xfbff | uVar26;
    if ((v_crk_flags2 & 4) != 0) {
      v_sched_evt_enable = v_sched_evt_enable | 0x200;
      v_sched_evt_overrun =
           v_sched_evt_overrun & 0xfdff | v_sched_evt_overrun & 0x200 | v_sched_evt_pend & 0x200;
      uVar33 = v_sched_evt_pend & 63999 | uVar26 | 0x200;
    }
    v_sched_evt_pend = uVar33;
    CC15IC = CC15IC | 0x80;
switchD_09f8e2_caseD_7:
    if (CC24 <= T0) {
      S0EIC = S0EIC | 0x80;
    }
    return in_r4;
  case 0x30:
    DAT_00fd00 = DAT_00fd00 | 2;
                    /* PT1 coefficient on v_mon_idle_err_f 0xCAC6 vs idle error (flat 255 = instant
                       tracking in stock) */
    *(byte *)((uint3)(unaff_r6 + 0x1f & 0x3fff) + 0x70000) = bVar16;
    if (bVar16 != 0) {
                    /* loss-torque negative bound vs coolant ([29,16,11,7,5] mon units = x64 main)
                        */
                    /* monitor max gross indicated torque curve vs rpm (105..139 mon units = x64
                       main) */
      v_lam_oil_flags = v_lam_oil_flags | 1;
      DAT_00fd00 = DAT_00fd00 | 2;
                    /* monitor anti-stall gain vs mon rpm/idle-target ratio (8192=1.0), offset
                       0x8000, MIRROR of main 0x92274 (0x7AB6C) resampled with +0..+517 margin */
      T1 = (undefined1 *)((ushort)T1 ^ ram0x07001f);
      *(undefined2 *)((uint3)(in_r2 & 0x3fff) + 0x70000) =
           *(undefined2 *)((uint3)((short)(char)bVar24 & 0x3fff) + 0x70000);
      DAT_00fd00 = DAT_00fd00 | 2;
                    /* 1D u16 (x 6-pt temp 0x7E6C9): L2 mirror of Easytronic creep temp gain
                       (0a82d2, when CABC==1/3) */
      *(undefined1 *)((uint3)(in_r2 + 2 & 0x3fff) + 0x70000) =
           *(undefined1 *)((uint3)((short)(char)bVar24 & 0x3fff) + 0x70000);
      DAT_00fd00 = DAT_00fd00 | 2;
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
                    /* actual torque from rpm x load (1..118 mon units = x64 main units) */
    T1 = T1 + 0x1f;
    DAT_00fe4c = DAT_00fe4c & 0x1f;
                    /* Level-2 monitor: best spark angle by rpm and air charge. The actual spark is
                       compared with it to work out how much torque is lost. Earlier best angle =
                       more loss = less torque calculated (0a755e, result 0xCB76) */
    ram0x07001f = CONCAT11(DAT_070020,DAT_07001e._1_1_ ^ DAT_00fe4c);
    v_cyl_cut_flags = v_cyl_cut_flags & 0xff9f;
                    /* Level-2 monitor: share of the torque that is left when the spark is later
                       than the best angle, first curve (just after the start and at high load).
                       Columns = spark angle lost. 128 = 100 %: 130 at no loss down to 2. Bigger =
                       the monitor calculates more torque (0a755e) */
    DAT_00fd00 = DAT_00fd00 | 2;
                    /* Level-2 monitor: share of the torque that is left when the spark is later
                       than the best angle, second curve (engine running for longer than 0x73A5E
                       ignitions, light load). Columns = spark angle lost. 128 = 100 %: 130 at no
                       loss down to 2. Bigger = the monitor calculates more torque. Same as the
                       first curve in stock (0a755e) */
    *(undefined1 *)((uint3)(in_r2 & 0x3fff) + 0x70000) =
         *(undefined1 *)((uint3)(unaff_r6 + 1 & 0x3fff) + 0x70000);
    DAT_00fe4c = DAT_00fe4c | 0x1f;
    goto m_mon_ign_eff_blend;
  case 0x31:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x32:
    sVar32 = *(short *)((uint3)(in_r4 & 0x3fff) + 0x70000);
    _DAT_07001c = CONCAT21(sVar32,(byte)DAT_07001c);
                    /* factor vs rpm x ambient pressure, /128 (throttle, not fuel) */
    v_can_flags = v_can_flags & 0xfffe;
                    /* throttle setpoint (x4) vs rpm x crank air fraction (throttle, not fuel) */
    PW1 = PW1 | ram0x07001f;
    STKOV = STKOV - sVar32;
    DAT_00fd00 = DAT_00fd00 | 2;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x33:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x34:
    DPP0 = DPP0 + DAT_006e72;
    if ((v_inj_evt_flags & 1) == 0) {
      halt_baddata();
    }
    DAT_00fde4 = DAT_00fde4 & 0xfff7;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x35:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x36:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x37:
    v_idle_revlim_flags = v_idle_revlim_flags & 0xffef;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x38:
    goto switchD_09f8e2_caseD_38;
  case 0x39:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x3a:
                    /* 1D u8 (1x5, time_in_state [0,5,12,21,50] *100 ms): resume ramp time scale
                       (SA: 180,154,159,141,130; WA differs) */
                    /* 1D u8 (1x5, time_in_state [0,5,12,21,50] *100 ms): tap+/accel ramp time scale
                       (SA: 128,175,213,233,255; WA differs) */
    ADDRSEL2 = ADDRSEL2 + CARRY2((ushort)in_r3,in_r2) + 0x38 +
               (ushort)(CARRY2((short)in_r1 - (short)in_r3,in_r2) ||
                       CARRY2(((short)in_r1 - (short)in_r3) + in_r2,
                              (ushort)(0xffe3 < ADDRSEL2 ||
                                      CARRY2(ADDRSEL2 + 0x1c,(ushort)CARRY2((ushort)in_r3,in_r2)))))
    ;
    goto m_cru_ramp_tapdn_t;
  case 0x3b:
    goto LAB_09a20e;
  case 0x3c:
    goto switchD_09f8e2_caseD_3c;
  case 0x3d:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x3e:
    *(undefined2 *)((uint3)(unaff_r9 & 0x3fff) + 0x70000) =
         *(undefined2 *)((uint3)(in_r11 & 0x3fff) + 0x70000);
    FUN_090784();
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x3f:
    v_flt_present_bits =
         v_flt_present_bits & 0xff7f |
         ((v_flt_present_bits & 0x80) >> 7 | (uRam00fd0a & 8) >> 3) << 7;
    *(undefined2 *)((uint3)(unaff_r9 & 0x3fff) + 0x70000) =
         *(undefined2 *)
          ((uint3)((ushort)(in_r3 + (((short)&local_8 * -2 - (ushort)(bVar19 < bVar24)) -
                                    (ushort)(bVar20 < bVar19 ||
                                            bVar20 == bVar19 &&
                                            (in_r3 < &local_8 ||
                                            (ushort *)in_r3 == &local_8 && bVar19 < bVar24)))) &
                  0x3fff) + 0x70000);
    func_0x4d000d(param_4 | 0x8000);
    DAT_00fd00 = DAT_00fd00 & 0xffac | 0xa2;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x40:
    uRam070d89 = _WDT;
    *(ushort *)((uint3)(param_2 & 0x3fff) + 0x70000) = uVar7;
    DAT_00fd1a = DAT_00fd1a | 0x80;
  case 0xf6:
    v_drv_misc_flags = v_drv_misc_flags & 0xfffe | v_drv_misc_flags & 1 ^ DAT_00fd1a & 1;
    DAT_00fd00 = DAT_00fd00 & 0xfffd;
    ADDRSEL2 = CONCAT11(ADDRSEL2._1_1_,(byte)ADDRSEL2 & (byte)DAT_07001c) ^ 0x1c;
USHORT_090e70:
    _DAT_07000f = _DAT_07000f + DPP0;
    DAT_00fd02 = DAT_00fd02 & 0xff00 | 0xff;
    CSP = CONCAT11(CSP._1_1_,(char)CSP + (char)DAT_00ffff);
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x41:
    __atomic(1);
    T2CON = T2CON | 0xff;
    T2IC = 99;
    v_spark_q_rd = 0;
    v_spark_q_wr = 0;
    v_pwr_flags = v_pwr_flags & 0xfeff;
    __atomic(1);
    CC4 = (undefined1 *)0xfff;
    CC4IC = 100;
    __atomic(1);
    CC6 = 0xfff;
    CC6IC = 0x65;
    __atomic(1);
    CC7 = 0xfff;
    CC7IC = 0x66;
    __atomic(1);
    CCM1 = 0xff;
    CC5 = 0xfff;
    CC5IC = 0x67;
    SSCEIC = 0;
    __atomic(1);
    CCM6 = CCM6 & 0xfff;
    CC27IC = 0x62;
    __atomic(1);
    CCM7 = CCM7 & 0xfff;
    CC14IC = 0x61;
    return in_r4;
  case 0x42:
    DAT_00fd00 = DAT_00fd00 | 0x20;
    DAT_00fd1a = DAT_00fd1a & 0xfeff;
    goto USHORT_090e70;
  case 0x43:
    DPP0 = CONCAT11(DPP0._1_1_,(byte)DPP0 + (char)c_flt_rec_p0645_2c06);
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x44:
    sRam00fe58 = sRam00fe58 + 0x79cc;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x45:
    if (0x28 < bVar10) {
      DAT_00fd86 = DAT_00fd86 & 0xdfff;
      in_r4 = CONCAT11(bVar27,2);
      bVar22 = (char)T0 - 0x2f;
      if ((char)bVar22 < '\0') {
        bVar22 = (char)T0 + 0x49;
      }
      if (bVar22 < 0x65) {
        bVar22 = v_inj_start_tooth + 0x2f;
        if (0x78 < bVar22) {
          bVar22 = v_inj_start_tooth + 0xb7;
        }
        CC3 = (undefined1 *)(ushort)bVar22;
        __atomic(1);
        CCM0 = CCM0 & 0xfff | 0x6000;
        bVar22 = -('/' - (char)T0);
        if ((char)bVar22 < '\0') {
          bVar22 = bVar22 + 0x78;
        }
        uVar9 = CC3IC | 0x80;
        if (v_inj_start_tooth <= bVar22) {
          __atomic(1);
          uVar9 = CC3IC & 0xff7f | 0x80;
        }
      }
      else {
        in_r4 = (ushort)bVar27 << 8;
      }
    }
    goto LAB_09ef58;
  case 0x46:
    DPP0 = DPP0 + (short)c_flt_rec_p1610_2846;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x47:
    param_3 = param_3 + 1;
    if ((((ushort)in_r1 & 0x8000) == 0) && ((CC0 == T1 || ((short)CC0 - (short)T1 < 0)))) {
      P2 = P2 | 1;
      __atomic(1);
      CC0IC = CC0IC & 0xff7f | 0x80;
    }
    CCM0 = CCM0 & 0xfff2 | 0xf;
    if (((v_inj_disable_mask & 2) == 0) || ((v_inj_disable_mask & 4) == 0)) {
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
LAB_09ef58:
    CC3IC = uVar9;
    if ((v_inj_disable_mask & 8) == 0) {
                    /* WARNING: Could not recover jumptable at 0x09ef6a. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      uVar26 = (*(code *)((uint3)*(ushort *)((in_r4 >> 8) + 0xb646) | 0x90000))(param_3);
      return uVar26;
    }
    return in_r4;
  case 0x48:
    DAT_00fe5e = DAT_00fe5e | 0x79cc;
    CC16 = CC16 + 0x79cc + (ushort)CARRY2((short)&local_8 * 2,(short)&local_8 * 2);
    v_lam_oil_flags = v_lam_oil_flags & 0xfffe;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x49:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x4a:
    DAT_00fef8 = DAT_00fef8 + (char)c_thst_baro_hys;
    DAT_00fd16 = DAT_00fd16 & 0xfff2 | 0xc;
    DAT_00fd1e = DAT_00fd1e & 0xfffe;
    bVar2 = CARRY1((byte)((ushort)((short)&local_8 * 2) >> 8),bVar16);
    bVar22 = DAT_00fe28 + DAT_071615;
    bVar1 = CARRY1(DAT_00fe28,DAT_071615);
    DAT_00fe28 = DAT_00fe28 + DAT_071615 + bVar2;
    PW0 = CONCAT11(PW0._1_1_,(char)PW0 + '\x19' + (bVar1 || CARRY1(bVar22,bVar2)));
    if (ZEXT24(in_r1) * (uint)param_1 != 0) {
      v_eng_flags = v_eng_flags & 0xffdf;
      _PECC3 = _PECC3 & DAT_006564;
      DAT_00fed0 = DAT_00fed0 & 0x6a69;
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
    v_drv_flags = v_drv_flags | 2;
    T6 = CONCAT11(T6._1_1_,(char)T6 - DAT_072625);
    T0 = CONCAT11(T0._1_1_,(char)T0 + -0x29);
    if (param_1 == 0) {
      DAT_00fe26 = DAT_00fe26 & uVar6;
                    /* Identification table for GMLAN $1A, 12-byte entries: number, length in bytes,
                       kind (0 = copy, 1 = call), an unused byte, far pointer to the data, far
                       pointer to a function. Read by 0ad868 to 0ad8ce. Only A8 uses a function
                       (0cb83a, 40 bytes). Number FF ends it (91464). A request sent to all modules
                       is only answered for entries up to 5 bytes long */
      _c_hdr_cal_id = CONCAT12(DAT_070002,sVar4 - CC29);
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
    v_obd_dc_flags = v_obd_dc_flags | 4;
    CC19 = CC19 - s_hTaaaaaaSI2__07352f._5_2_;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x4b:
    if (((ushort)in_r1 & 1) != 0) {
      param_1 = 2;
    }
    if (((DAT_00f924 & 0x200) != 0) && ((in_MDL & 2) != 0)) {
      param_1 = param_1 | 8;
    }
    DAT_00f916 = param_4 & param_2 | param_1;
    v_odrvA_diag01 = v_odrvA_diag01 | DAT_00f916 & v_odrvA_diag_ok & DAT_00f926;
    v_odrvA_diag00 = v_odrvA_diag00 | ~(param_3 | param_2) & v_odrvA_diag_ok & DAT_00f926;
    DAT_00f91a = ~(param_3 | param_2);
    v_odrvA_diag10 = v_odrvA_diag10 | param_4 & param_3 & v_odrvA_diag_ok & DAT_00f926;
    DAT_00f91e = param_4 & param_3;
    v_odrvA_fault = v_odrvA_diag01 | v_odrvA_diag00 | v_odrvA_diag10;
    DAT_00f928 = DAT_00f926;
    DAT_00f926 = v_odrvA_diag_ok;
    return in_r4;
  case 0x4c:
    CP = CP | c_hdr_cal_id;
    DAT_00fd00 = DAT_00fd00 & 0xffef;
    c_hdr_cal_id = (byte)(sVar4 - DPP0) | 4;
    _c_hdr_cal_id =
         CONCAT21((short)(CONCAT12(DAT_070002,sVar4 - DPP0) >> 8),c_hdr_cal_id | (byte)STKOV) |
         0xf300;
    if ((uVar33 & 1) == 0) {
      DAT_00fd02 = DAT_00fd02 | 2;
      _c_hdr_cal_id = CONCAT12(uVar5,_c_hdr_cal_id - DPP0);
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x4d:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x4e:
    goto switchD_09f8e2_caseD_4e;
  case 0x4f:
    DAT_00fef0 = DAT_00fef0 + 0x6827;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x51:
    DAT_00fc18 = bVar16;
    uVar26 = can2_hw_request(0xfc18);
    *(undefined1 *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) = DAT_00fc1a;
    return uVar26;
  case 0x52:
    DPP0 = CONCAT11(DPP0._1_1_,(byte)DPP0 + 5);
    DAT_00fd00 = DAT_00fd00 & 0xfffe;
    _DAT_073fff = _DAT_073fff + DPP0;
    ram0x070807 = ram0x070807 + DPP0;
    _c_hdr_cal_id = CONCAT12(DAT_070002,sVar4 - CC29);
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x53:
    (&DAT_00cd9d)[(ushort)in_r1 & 0xff] = cVar21;
    bVar22 = bVar16 + 2;
    (&DAT_00cd9d)[(byte)(bVar16 + 1)] = (byte)((ushort)v_odrvA_out >> 8) & 0xf | 0x40;
    uVar26 = CONCAT11(bVar27,bVar16 + 1);
    v_odrvA_toggle = v_odrvA_toggle & ~param_2;
    if (DAT_00cdca == '\x10') {
      DAT_00cdce = 2;
      DAT_00cdca = '@';
      DAT_00cd9d = 1;
      bVar22 = 2;
      DAT_00cd9e = 2;
    }
    else if (DAT_00cdca == ' ') {
      DAT_00cdce = 3;
      DAT_00cdca = '@';
      (&DAT_00cd9d)[bVar22] = DAT_00cdd0 | 0xd0;
      (&DAT_00cd9d)[(byte)(bVar16 + 3)] = DAT_00cdcf | 0xb0;
      (&DAT_00cd9d)[(byte)(bVar16 + 4)] = DAT_00cdd2 | 0xe0;
      (&DAT_00cd9d)[(byte)(bVar16 + 5)] = DAT_00cdd1 | 0xc0;
      uVar26 = (ushort)(byte)(bVar16 + 6);
      bVar22 = bVar16 + 7;
      (&DAT_00cd9d)[(byte)(bVar16 + 6)] = DAT_00cdd3 | 0xf0;
    }
    else if (DAT_00cdca == '0') {
      DAT_00cdce = 4;
      DAT_00cdca = '@';
      (&DAT_00cd9d)[bVar22] = DAT_00cdd5 | 0xa0;
      (&DAT_00cd9d)[(byte)(bVar16 + 3)] = DAT_00cdd4 | 0x10;
      uVar26 = (ushort)(byte)(bVar16 + 4);
      bVar22 = bVar16 + 5;
      (&DAT_00cd9d)[(byte)(bVar16 + 4)] = DAT_00cdd6 | 0x70;
    }
    if ((DAT_00cdca != '0') && (DAT_00cdca != '\x10')) {
      (&DAT_00cd9d)[bVar22] = DAT_00cdd5 | 0xa0;
      bVar22 = bVar22 + 1;
    }
    (&DAT_00cd9d)[bVar22] = 1;
    DAT_00cdcd = bVar22 + 1;
    v_odrvA_diag_ok = 0xffff;
    v_spi_req = v_spi_req | 0x2000;
    T6IC = T6IC & 0xff7f | 0x80;
    return uVar26;
  case 0x54:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x55:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x56:
    DPP0 = CONCAT11(DPP0._1_1_,(byte)DPP0 & DAT_07222e);
    P1H = P1H | 0xb00;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x57:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x58:
    v_drv_flags2 = v_drv_flags2 | 1;
    _c_hdr_cal_id = CONCAT12(DAT_070002,sVar4 - DPP0);
    c_hdr_cal_id = (byte)(sVar4 - DPP0);
    _c_hdr_cal_id = CONCAT21(_DAT_070001 + T3,c_hdr_cal_id);
    goto code_r0x09157e;
  case 0x59:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x5a:
code_r0x09157e:
    DAT_070024 = DAT_070024 - (char)DPP1;
    DAT_00fd00 = DAT_00fd00 | 0x8000;
switchD_09f8e2_caseD_5c:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x5b:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x5c:
    goto switchD_09f8e2_caseD_5c;
  case 0x5d:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x5e:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x5f:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x60:
  case 0x66:
  case 0xe7:
                    /* "SIMTEC75", 0x90120 word 0x0300 = SW 768, 0x90139 "20.05.2008" build date */
    DAT_00fda6 = DAT_00fda6 | 0x8000;
switchD_09f8e2_caseD_28:
    DAT_073743 = DAT_073743 ^ CC5;
    T78CON = CONCAT11(T78CON._1_1_,(char)T78CON - (char)T2);
    DAT_00fd00 = DAT_00fd00 | 0x8000;
    DPP0 = CONCAT11(DPP0._1_1_,(byte)DPP0 - c_hdr_cal_id);
    v_misf_ols_ped_flags = v_misf_ols_ped_flags & 0xfffb | 0x8000;
switchD_09f8e2_caseD_ce:
switchD_09f8e2_caseD_d7:
switchD_09f8e2_caseD_18:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x61:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x62:
  case 100:
    DAT_00fe3c = DAT_00fe3c + DAT_0709fa;
    DAT_0709fa = DAT_0709fa + DPP3;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 99:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x65:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x67:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x68:
    DAT_00fd00 = DAT_00fd00 | 0x8000;
  case 0x6a:
    DAT_071906 = DAT_071906 + (byte)PW1;
    DP2 = DP2 | 0x8000;
    DAT_00fd32 = DAT_00fd32 & 0xff1e | 0xff;
switchD_09f8e2_caseD_1f:
    DP2 = DP2 | 0x8000;
switchD_09f8e2_caseD_6c:
    DAT_00fd32 = DAT_00fd32 & 0xfff7 | 8;
    DP2 = DP2 | 0x8000;
    PTR_DAT_072021._0_1_ = (char)PTR_DAT_072021 + (byte)PW1;
    bVar2 = CARRY1(MDL,DAT_07190b);
    MDL = MDL + DAT_07190b;
    bVar22 = DAT_071913 + (byte)PW1;
    bVar1 = CARRY1(DAT_071913,(byte)PW1);
    DAT_071913 = DAT_071913 + (byte)PW1 + bVar2;
    DAT_07193a = DAT_07193a + PW1 + (ushort)(bVar1 || CARRY1(bVar22,bVar2));
switchD_09f8e2_caseD_6e:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x69:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x6b:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x6c:
    goto switchD_09f8e2_caseD_6c;
  case 0x6d:
    DAT_00fd00 = DAT_00fd00 & 0xfffd;
    *(ushort *)((uint3)(unaff_r7 & 0x3fff) + 0x70000) = uVar7;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x6e:
    goto switchD_09f8e2_caseD_6e;
  case 0x6f:
    do {
      if (0xba < (short)T1 - param_1) break;
    } while ((DAT_00fd92 & 0x2000) != 0);
    if (((v_spi_req & 0x20) == 0) && ((DAT_00fd92 & 0x2000) == 0)) {
      DAT_00f90e = CONCAT11(DAT_00cd90,DAT_00cd91);
      uVar26 = io_odrvA_cfg_check1(DAT_00cd93,DAT_00cd95,DAT_00cd96);
      DAT_00f910 = DAT_00f910 | uVar26;
      uVar26 = io_odrvA_cfg_check2(DAT_00cd98,DAT_00cd99);
      DAT_00f912 = DAT_00f912 | uVar26;
      return uVar26;
    }
    DAT_00cdc8 = 1;
    v_spi_req = v_spi_req & 0xffdf;
    DAT_00fd92 = DAT_00fd92 & 0xdfff;
    return in_r4;
  case 0x70:
    DAT_072266 = DAT_072266 - (byte)DPP2;
    sVar32 = _DAT_00fee4 + DAT_007203;
    unaff_r7 = unaff_r7 + 2;
    in_r3 = (undefined1 *)((ushort)(byte)((char)((ushort)in_r3 >> 8) + bVar16 + 2) << 8);
    MDL = MDL - 6;
    DAT_00fee4 = (char)sVar32;
    cVar21 = DAT_00fee4 + '\x04';
    _DAT_00fee4 = CONCAT11((char)((ushort)sVar32 >> 8),cVar21);
    DAT_007303 = DAT_007303 + cVar21;
    DAT_00fd00 = DAT_00fd00 | 0x8000;
    DP2 = DP2 | 0x8000;
  case 0x72:
    T78CON = T78CON & 0x7fff;
    DPP1 = DPP1 + ram0x070703;
    cRam0912b0 = cRam0912b0 + (char)CC0 * '\x04';
    DPP2 = DPP2 + c_brake_decel_tmr_light;
    CSP = CSP + ram0x070705;
    DAT_00fe20 = CONCAT11(DAT_00fe20._1_1_,(char)DAT_00fe20 + c_brake_pair_tmr_b._1_1_);
    DAT_0910fe = DAT_0910fe + (char)CC1 * '\x04' + (char)DPP1 * '\x02';
    sVar32 = c_brake_recheck_tmr_test + DPP1;
    _c_brake_recheck_tmr_test = CONCAT12((char)c_brake_decel_tmr_test,sVar32);
    DAT_091160 = DAT_091160 + (char)DPP1 * '\x02';
    unique0x00020200 = ram0x070709 + DPP2;
    c_brake_recheck_tmr_test._0_1_ = (undefined1)sVar32;
    uVar8 = _c_brake_recheck_tmr_test;
    c_brake_decel_tmr_test._0_1_ = (char)((ushort)unique0x00020200 >> 8);
    c_brake_recheck_tmr_test = (short)uVar8;
    _c_brake_recheck_tmr_test =
         CONCAT12((char)c_brake_decel_tmr_test + (byte)DPP2,c_brake_recheck_tmr_test);
    c_brake_decel_tmr_test._1_1_ = c_brake_decel_tmr_test._1_1_ + CP;
    DAT_0911c6 = DAT_0911c6 + (char)DPP1;
    DAT_00fe20 = DAT_00fe20 + 0x70c;
    DPP0 = CONCAT11(DPP0._1_1_,(byte)DPP0 + 0xd);
    DAT_00fd0e = DAT_00fd0e & 0xfffe;
    DAT_0913d0 = DAT_0913d0 + (char)CC0;
    puVar12 = (ushort *)0x0;
switchD_09f8e2_caseD_74:
    PTR_DAT_09149e._0_2_ = CONCAT11(PTR_DAT_09149e._1_1_,(char)PTR_DAT_09149e + (char)CC1);
    cVar21 = (char)((short)puVar12 + unaff_r7 >> 8);
    sRam091570 = sRam091570 + DPP1;
    sVar13 = CONCAT11(cVar21,((((char)(undefined1 *)((short)puVar12 + unaff_r7) - cVar21) +
                              (char)((ushort)in_r3 >> 8)) - bVar16) - bVar20);
    MDL = MDL + c_cam_in_park;
    DAT_004009 = DAT_004009 + sVar13 * sVar13;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x71:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x73:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x74:
    goto switchD_09f8e2_caseD_74;
  case 0x75:
    uVar34 = can_arb_to_id(*(undefined2 *)((uint3)(param_4 + 2 & 0x3fff) + 0x70000),
                           *(undefined2 *)
                            ((uint3)(*(short *)((uint3)(*(short *)((uint3)(unaff_r7 & 0x3fff) +
                                                                  0x70000) + 2U & 0x3fff) + 0x70000)
                                     + 4U & 0x3fff) + 0x70000),
                           *(undefined2 *)
                            ((uint3)(*(ushort *)
                                      ((uint3)(*(short *)((uint3)(unaff_r7 & 0x3fff) + 0x70000) + 2U
                                              & 0x3fff) + 0x70000) & 0x3fff) + 0x70000));
    uVar3 = CONCAT22(DAT_00f400,DAT_00f3fe);
    sVar32 = (short)((uint)uVar34 >> 0x10);
    uVar26 = (ushort)uVar34;
    bVar22 = *(byte *)((uint3)(*(short *)((uint3)(*(short *)((uint3)(unaff_r7 & 0x3fff) + 0x70000) +
                                                  4U & 0x3fff) + 0x70000) + 1U & 0x3fff) + 0x70000);
    bVar2 = false;
    bVar1 = true;
    if ((bVar22 & 0x10) != 0) {
      bVar2 = DAT_00f416 < 1;
      bVar1 = false;
      if ((v_isotp_txstate == 0) ||
         ((sVar32 - DAT_00f400 == (ushort)(uVar26 < DAT_00f3fe) && uVar26 == DAT_00f3fe &&
          (((bVar22 & 8) == 0 || (DAT_00f3fd == 0)))))) {
        bVar1 = true;
      }
    }
    local_8 = in_MDL;
    if ((((v_isotp_txstate == 0) || (v_isotp_txstate == 1)) || (v_isotp_txstate == 2)) && (bVar1)) {
      bVar2 = true;
      if ((bVar22 & 8) == 0) {
        bVar10 = 0;
        bVar16 = 0;
        unaff_r6 = (short)(DAT_00f7f9 & 0xf0) >> 4;
        bVar22 = bVar10;
        if (((sVar32 - DAT_00f400 == (ushort)(uVar26 < DAT_00f3fe) && uVar26 == DAT_00f3fe) ||
            (cVar21 = (char)unaff_r6, bVar22 = bVar16, cVar21 == '\0')) ||
           ((cVar21 == '\x01' || ((cVar21 == '\x03' && (bVar10 = bVar16, (DAT_00fd00 & 8) != 0))))))
        {
LAB_09891a:
          bVar2 = false;
          bVar10 = bVar22;
        }
      }
      else {
        bVar10 = 1;
        bVar22 = 0;
        do {
          if (*(byte *)((uint3)bVar22 + 0x93430) == DAT_00f7f9) {
            unaff_r6 = (short)(DAT_00f7fa & 0xf0) >> 4;
            if ((((DAT_00f7f9 == DAT_00f3fd) || (cVar21 = (char)unaff_r6, cVar21 == '\0')) ||
                (cVar21 == '\x01')) || ((cVar21 == '\x03' && ((DAT_00fd00 & 8) != 0)))) {
              DAT_00f3fd = DAT_00f7f9;
              bVar22 = bVar10;
              goto LAB_09891a;
            }
            break;
          }
          bVar22 = bVar22 + 1;
        } while (bVar22 < 2);
      }
      if (bVar2) goto LAB_098d1c;
      cVar21 = (char)unaff_r6;
      if (cVar21 != '\0') {
        if (cVar21 == '\x01') {
          if ((v_isotp_txstate != 2) &&
             (uVar33 = ((&DAT_00f7f9)[(ushort)bVar10] & 0xf) << 8 |
                       (ushort)(&DAT_00f7fa)[(ushort)bVar10], 7 - bVar10 < uVar33)) {
            DAT_00f40a = v_isotp_buf_ptr;
            bVar22 = bVar10 + 2;
            v_isotp_remain = uVar33;
            DAT_00f410 = uVar33;
            if ((bVar22 < 8) && ((ushort)bVar22 - (bVar10 + 2) < DAT_00f40e)) {
              do {
                uVar33 = DAT_00f40a & 0x3fff;
                DAT_00f40a = DAT_00f40a + 1;
                *(byte *)((uint3)uVar33 + 0x70000) = (&DAT_00f7f9)[bVar22];
                bVar22 = bVar22 + 1;
                if (7 < bVar22) break;
              } while ((ushort)bVar22 - (bVar10 + 2) < DAT_00f40e);
            }
            if (DAT_00f40e < DAT_00f410) {
              DAT_00fd00 = DAT_00fd00 | 2;
            }
            else {
              DAT_00fd00 = DAT_00fd00 & 0xfffd;
            }
            v_isotp_remain = v_isotp_remain - (6 - (ushort)bVar10);
            v_isotp_txstate = 1;
            DAT_00f402 = 1;
            DAT_00f403 = '\0';
            DAT_00f7f4 = 0x24;
            DAT_00f3fe = uVar26;
            DAT_00f400 = sVar32;
            bVar22 = can_api_request(0xf7f4);
            local_8 = (ushort)bVar22;
            can_isotp_send_fc();
            uVar3 = CONCAT22(DAT_00f400,DAT_00f3fe);
          }
          goto LAB_098d1c;
        }
        if (cVar21 == '\x02') {
          if (v_isotp_txstate != 1) goto LAB_098d1c;
          if (DAT_00f414 < 0x3e9) {
            DAT_00f414 = 0;
            v_isotp_timer = 0x65;
            if (((&DAT_00f7f9)[bVar10] & 0xf) == DAT_00f402) {
              bVar22 = 1;
              uVar26 = v_isotp_remain;
              if (7 - bVar10 < v_isotp_remain) {
                uVar26 = 7 - bVar10;
              }
              if (uVar26 != 0) {
                do {
                  if (((DAT_00fd00 & 2) == 0) ||
                     (bVar22 + DAT_00f410 <= DAT_00f40e + v_isotp_remain)) {
                    uVar26 = DAT_00f40a & 0x3fff;
                    DAT_00f40a = DAT_00f40a + 1;
                    *(byte *)((uint3)uVar26 + 0x70000) =
                         (&DAT_00f7f9)[(ushort)bVar22 + (ushort)bVar10];
                  }
                  bVar22 = bVar22 + 1;
                  uVar26 = 7 - bVar10;
                  if (v_isotp_remain <= uVar26) {
                    uVar26 = v_isotp_remain;
                  }
                } while (bVar22 <= uVar26);
              }
              uVar3 = CONCAT22(DAT_00f400,DAT_00f3fe);
              uVar26 = 7 - bVar10;
              if (v_isotp_remain <= uVar26) {
                uVar26 = v_isotp_remain;
              }
              v_isotp_remain = v_isotp_remain - uVar26;
              if (v_isotp_remain != 0) {
                DAT_00f402 = DAT_00f402 + 1 & 0xf;
                DAT_00f403 = DAT_00f403 + '\x01';
                if (DAT_00f403 == '\0') {
                  can_isotp_send_fc();
                  uVar3 = CONCAT22(DAT_00f400,DAT_00f3fe);
                  DAT_00f403 = '\0';
                }
                goto LAB_098d1c;
              }
              v_isotp_timer = 0;
              uVar34 = uVar3;
              goto LAB_098c4a;
            }
          }
        }
        else {
          if ((cVar21 != '\x03') || (v_isotp_txstate != 2)) goto LAB_098d1c;
          if ((&DAT_00f7f9)[bVar10] == '0') {
            if (DAT_00f414 < 0x3e9) {
              if ((DAT_00fd00 & 8) != 0) {
                DAT_00fd00 = DAT_00fd00 & 0xfff7;
                uVar3 = uVar34;
              }
              DAT_00f400 = (short)((uint)uVar3 >> 0x10);
              DAT_00f3fe = (ushort)uVar3;
              v_isotp_timer = 0;
              if ((DAT_00fd00 & 4) != 0) {
                DAT_00f406 = (&DAT_00f7f4)[bVar10 + 6];
                DAT_00f404 = (&DAT_00f7f4)[bVar10 + 7];
                DAT_00f405 = (undefined1)((DAT_00f404 + 4) / 5);
                DAT_00fd00 = DAT_00fd00 & 0xfffb;
              }
              DAT_00f408 = '\0';
              v_isotp_txstate = 6;
              DAT_00f414 = (ushort)DAT_00f404;
              can_isotp_send_cf();
              uVar3 = CONCAT22(DAT_00f400,DAT_00f3fe);
              goto LAB_098d1c;
            }
          }
          else {
            if ((&DAT_00f7f9)[bVar10] != '1') goto LAB_098d1c;
            if (DAT_00f414 < 0x3e9) {
              if ((DAT_00fd00 & 8) != 0) {
                DAT_00fd00 = DAT_00fd00 & 0xfff7;
                uVar3 = uVar34;
              }
              DAT_00f414 = 0;
              v_isotp_timer = 0x65;
              goto LAB_098d1c;
            }
          }
        }
        can_isotp_reset();
        uVar3 = CONCAT22(DAT_00f400,DAT_00f3fe);
        goto LAB_098d1c;
      }
      if (v_isotp_txstate == 2) goto LAB_098d1c;
      bVar22 = (&DAT_00f7f9)[bVar10];
      uVar26 = bVar22 & 0xf;
      if (((bVar22 & 0xf) == 0) || (7 - bVar10 < uVar26)) goto LAB_098d1c;
      DAT_00f40a = v_isotp_buf_ptr;
      bVar16 = 1;
      DAT_00f410 = uVar26;
      if (((bVar22 & 0xf) != 0) && (DAT_00f40e != 0)) {
        do {
          uVar26 = DAT_00f40a & 0x3fff;
          DAT_00f40a = DAT_00f40a + 1;
          *(byte *)((uint3)uVar26 + 0x70000) = (&DAT_00f7f9)[(ushort)bVar16 + (ushort)bVar10];
          bVar16 = bVar16 + 1;
          if (DAT_00f410 < bVar16) break;
        } while (bVar16 <= DAT_00f40e);
      }
      if (DAT_00f40e < DAT_00f410) {
        DAT_00fd00 = DAT_00fd00 | 2;
      }
      else {
        DAT_00fd00 = DAT_00fd00 & 0xfffd;
      }
LAB_098c4a:
      DAT_00f3fd = 0;
      v_isotp_txstate = 3;
      uVar3 = uVar34;
    }
    else {
      if (!bVar2) goto LAB_098d1c;
      bVar10 = 0;
      bVar2 = false;
      if ((bVar22 & 8) != 0) {
        bVar2 = true;
        bVar22 = 0;
        do {
          if (*(byte *)((uint3)bVar22 + 0x93430) == DAT_00f7f9) {
            bVar2 = false;
            bVar10 = 1;
            break;
          }
          bVar22 = bVar22 + 1;
          bVar10 = 1;
        } while (bVar22 < 2);
      }
      if (((bVar2) ||
          ((char)((short)(*(byte *)((uint3)(bVar10 - 0x807 & 0x3fff) + 0x70000) & 0xf0) >> 4) !=
           '\0')) ||
         ((bVar22 = *(byte *)((uint3)(bVar10 - 0x807 & 0x3fff) + 0x70000), uVar26 = bVar22 & 0xf,
          (bVar22 & 0xf) == 0 || ((7 - bVar10 < uVar26 || (DAT_073420 != '\0')))))) goto LAB_098d1c;
      DAT_073420 = '\x01';
      DAT_00f416 = DAT_00f416 + 1;
      DAT_00f418 = (undefined1)uVar26;
      if (7 < uVar26) {
        uVar26 = 7;
      }
      uVar33 = 0;
      if (uVar26 != 0) {
        do {
          *(undefined1 *)((uint3)uVar33 + 0xf419) = (&DAT_00f7f4)[uVar33 + bVar10 + 6];
          uVar3 = CONCAT22(DAT_00f400,DAT_00f3fe);
          uVar33 = uVar33 + 1;
        } while (uVar33 < uVar26);
      }
    }
    DAT_00f400 = (short)((uint)uVar3 >> 0x10);
    DAT_00f3fe = (ushort)uVar3;
    DAT_00f7f4 = 0x25;
    bVar22 = can_api_request(0xf7f4);
    uVar3 = CONCAT22(DAT_00f400,DAT_00f3fe);
    local_8 = (ushort)bVar22;
LAB_098d1c:
    DAT_00f400 = (short)((uint)uVar3 >> 0x10);
    DAT_00f3fe = (ushort)uVar3;
    return local_8 & 0xff;
  case 0x76:
    sVar32 = (short)PTR_DAT_09149e + CSP * 2;
    DPP0 = CONCAT11(DPP0._1_1_,(byte)DPP0 - (char)c_brake_decel_tmr_test);
    DAT_09151c = DAT_09151c + param_4 * 5;
    DPP1 = CONCAT11(DPP1._1_1_,(char)DPP1 - (char)c_brake_decel_tmr_test);
    DPP2 = CONCAT11(DPP2._1_1_,(byte)DPP2 - (char)c_brake_decel_tmr_test);
    DPP3 = CONCAT11(DPP3._1_1_,(char)DPP3 - (char)c_brake_decel_tmr_test);
    cVar21 = (char)CSP - (char)c_brake_decel_tmr_test;
    CSP = CONCAT11(CSP._1_1_,cVar21);
    DAT_00fe20 = DAT_00fe20 + -0x70f;
    PTR_DAT_09149e._0_1_ = (char)sVar32;
    PTR_DAT_09149e._1_1_ = (undefined1)((ushort)sVar32 >> 8);
    PTR_DAT_09149e._0_2_ = CONCAT11(PTR_DAT_09149e._1_1_,(char)PTR_DAT_09149e + (char)CC4);
    CC0 = CC0 + -0x6c30;
    DAT_09163c = DAT_09163c + cVar21;
  case 0x78:
    DAT_09166c = DAT_09166c + (char)DPP1;
    sVar32 = DPP1 - c_brake_pair_tmr_a;
    DPP1._0_1_ = (char)sVar32;
    DAT_0916d8 = DAT_0916d8 + (char)DPP1;
    cVar21 = (char)DPP1 - (char)c_brake_pair_tmr_a;
    DPP1._1_1_ = (undefined1)((ushort)sVar32 >> 8);
    DPP1 = CONCAT11(DPP1._1_1_,cVar21);
    cRam09175a = cRam09175a + (char)CSP;
    c_brake_pair_tmr_a = CONCAT11(c_brake_pair_tmr_a._1_1_,(char)c_brake_pair_tmr_a - cVar21);
    cRam091766 = cRam091766 + (char)CSP;
    DAT_00fd00 = DAT_00fd00 & 0xff7f | (DAT_00fd02 & 1 ^ 1) << 7;
    sRam091792 = sRam091792 + DPP1;
    unaff_r7 = (ushort)(byte)(bVar31 + 0xb6) << 8;
    sRam091862 = sRam091862 + param_4;
switchD_09f8e2_caseD_7a:
    sRam0918a4 = sRam0918a4 + DPP1;
    sRam0918fc = sRam0918fc + DPP1;
    DPP1 = CONCAT11(DPP1._1_1_,(char)DPP1 + '\x06');
    _P0L = CONCAT11(P0L_1,P0L & (byte)(unaff_r7 >> 8));
    sVar32 = DPP1 + sRam09193c;
    DPP1._0_1_ = (char)sVar32;
    DPP1._1_1_ = (undefined1)((ushort)sVar32 >> 8);
    DPP1 = CONCAT11(DPP1._1_1_,(char)DPP1 + -0x7a);
    sVar32 = DPP1 + sRam0919f6 + (short)PTR_DAT_091a06;
    DPP1._0_1_ = (char)sVar32;
    DPP1._1_1_ = (undefined1)((ushort)sVar32 >> 8);
    DPP1 = CONCAT11(DPP1._1_1_,(char)DPP1 + DAT_091a10);
switchD_09f8e2_caseD_7c:
    DPP1 = CONCAT11(DPP1._1_1_,(char)DPP1 + cRam0912b0 * '\x04');
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x77:
    if (cVar21 == '\x06') {
      if ((DAT_00fd86 & 0x200) == 0x200) {
        CCM0 = CCM0 | 0xf;
        P2 = P2 | 1;
        __atomic(1);
        uVar26 = CC0IC & 0xff7f | 0x80;
      }
      else {
        DAT_00fd86 = DAT_00fd86 | 0x200;
        uVar26 = CC0IC;
      }
    }
    else {
      P2 = P2 | 1;
      __atomic(1);
      CC0 = (undefined1 *)&c_hdr_did_95;
      CCM0 = (CCM0 | 0xf) & 0xfff9 | 0xf;
      bVar22 = -('C' - (char)T0);
      if ((char)bVar22 < '\0') {
        bVar22 = bVar22 + 0x78;
      }
      uVar26 = CC0IC | 0x80;
      if (0x27 < bVar22) {
        __atomic(1);
        uVar26 = CC0IC & 0xff7f | 0x80;
      }
    }
    CC0IC = uVar26;
    if ((v_inj_evt_flags & 0x40) == 0) {
      if ((v_inj_evt_flags & 1) == 0) {
        bVar2 = SCARRY2((short)v_film_state,v_film_skip_step);
        v_film_state = v_film_state + v_film_skip_step;
        uVar26 = (ushort)bVar2 << 2 | (ushort)((short)v_film_state < 0) |
                 (ushort)(v_film_state == (undefined1 *)0x0) << 3;
      }
      else {
        bVar2 = SBORROW2((short)v_film_state,v_film_skip_loss);
        v_film_state = v_film_state + -v_film_skip_loss;
        uVar26 = (ushort)bVar2 << 2 | (ushort)((short)v_film_state < 0) |
                 (ushort)(v_film_state == (undefined1 *)0x0) << 3;
      }
      puVar14 = v_film_state;
      if (!(bool)((byte)(uVar26 >> 3) | (byte)uVar26 & 1 ^ (byte)(uVar26 >> 2) & 1)) {
        v_film_state = (undefined1 *)0x0;
        puVar14 = v_film_state;
      }
    }
    else {
      puVar14 = v_film_state;
      if (((v_inj_evt_flags & 1) == 0) &&
         (puVar14 = v_film_state + v_film_resume_ofs, (short)(v_film_state + v_film_resume_ofs) < 0)
         ) {
        puVar14 = (undefined1 *)0x7fff;
      }
    }
    v_inj_film_extra = puVar14;
    v_inj_evt_flags = v_inj_evt_flags & 0xffbe | (v_inj_evt_flags & 0x40) >> 6;
    return in_r4;
  case 0x79:
    DAT_00fffb._0_1_ = bVar31 | 0x80;
    do {
    } while ((byte)DAT_00fffb == 0);
    v_mon_faults_b = v_mon_faults_b & 0x7fff;
                    /* 10 seed words, one per question group of the monitoring chip (0x3E80 0xFFFF
                       0x2839 0x8000 0x155C 0xCBA5 0x0000 0x9376 0x4791 0xDFDB): start values for
                       the four processor self-tests 09a3fe, 09a586, 09a676 and 09a82a (099b88) */
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x7a:
    goto switchD_09f8e2_caseD_7a;
  case 0x7b:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x7c:
    goto switchD_09f8e2_caseD_7c;
  case 0x7d:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x7e:
    DAT_00fd00 = DAT_00fd00 & 0xff00 | 0x1a;
    DPP0 = CONCAT11(DPP0._1_1_,(byte)DPP0 + 0x22);
    DAT_00feaa = DAT_00feaa + DAT_070007;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x7f:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x80:
    DAT_00fd00 = DAT_00fd00 & 0xffaa | 0xaa;
    DPP0 = CONCAT11(DPP0._1_1_,(byte)DPP0 + 0xb2);
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x81:
    bVar22 = bVar16 + 1;
    (&DAT_00cdb9)[in_r4 & 0xff] = cVar21;
    v_odrvB_toggle = v_odrvB_toggle & ~param_2;
    if (DAT_00cdff == '\x10') {
      DAT_00ce03 = 2;
      DAT_00cdff = '@';
      DAT_00cdb9 = 1;
      bVar22 = 2;
      DAT_00cdba = 2;
    }
    else if (DAT_00cdff == ' ') {
      DAT_00ce03 = 3;
      DAT_00cdff = '@';
      (&DAT_00cdb9)[bVar22] = DAT_00ce05 | 0xd0;
      (&DAT_00cdb9)[(byte)(bVar16 + 2)] = DAT_00ce04 | 0xb0;
      (&DAT_00cdb9)[(byte)(bVar16 + 3)] = DAT_00ce07 | 0xe0;
      (&DAT_00cdb9)[(byte)(bVar16 + 4)] = DAT_00ce06 | 0xc0;
      in_r4 = CONCAT11(bVar27,bVar16 + 5);
      bVar22 = bVar16 + 6;
      (&DAT_00cdb9)[(byte)(bVar16 + 5)] = DAT_00ce08 | 0xf0;
    }
    else if (DAT_00cdff == '0') {
      DAT_00ce03 = 4;
      DAT_00cdff = '@';
      (&DAT_00cdb9)[bVar22] = DAT_00ce0a | 0xa0;
      (&DAT_00cdb9)[(byte)(bVar16 + 2)] = DAT_00ce09 | 0x10;
      in_r4 = CONCAT11(bVar27,bVar16 + 3);
      bVar22 = bVar16 + 4;
      (&DAT_00cdb9)[(byte)(bVar16 + 3)] = DAT_00ce0b | 0x70;
    }
    if ((DAT_00cdff != '0') && (DAT_00cdff != '\x10')) {
      (&DAT_00cdb9)[bVar22] = DAT_00ce0a | 0xa0;
      bVar22 = bVar22 + 1;
    }
    (&DAT_00cdb9)[bVar22] = 1;
    DAT_00ce02 = bVar22 + 1;
    DAT_00fdf2 = 0xffff;
    v_spi_req = v_spi_req | 0x1000;
    T6IC = T6IC & 0xff7f | 0x80;
    return in_r4;
  case 0x82:
    if ((DAT_00fdaa & 1) == 0) {
      DAT_00ffbc = DAT_00ffbc & 0xfdff;
      DPP0 = CONCAT11(DPP0._1_1_,(byte)DPP0 - 0x38);
      DAT_00fd00 = DAT_00fd00 & 0xffaa | 0xaa;
    }
    else {
      DAT_00fdaa = DAT_00fdaa & 0xfffe;
    }
    DPP0 = CONCAT11(DPP0._1_1_,(byte)DPP0 + -0x56);
    DAT_00fd00 = DAT_00fd00 & 0xffaa | 2;
  case 0x84:
    DAT_00fd00 = DAT_00fd00 & 0xffaa | 10;
    DPP0 = CONCAT11(DPP0._1_1_,(byte)DPP0 + -0x1a);
switchD_09f8e2_caseD_86:
    DPP0 = CONCAT11(DPP0._1_1_,(byte)DPP0 + -0x4a);
    DAT_00fd00 = DAT_00fd00 & 0xffaa | 0x3d;
    DPP0 = DPP0 + DAT_00d2a4 + DAT_07001a;
                    /* u8(rpm/32, u16 load step + 0x8000): 128 = none; retard counts =
                       f(IAT)*(128-v)/256 */
    DAT_00fd08 = DAT_00fd08 | 0x1d00;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x83:
    do {
      if ((byte)in_r1 == v_sched_q3_rd) {
        v_sys_flags = v_sys_flags | 0x1000;
        v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
      }
      if ((v_app_flags & 8) != 0) {
        if ((((v_eng_flags & 2) == 0) && ((v_eng_flags & 1) == 0)) && (v_run_time_100ms != -1)) {
          v_run_time_100ms = v_run_time_100ms + 1;
        }
        (&v_sched_q1)[v_sched_q1_wr] = 0x1a;
        v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
        if (v_sched_q1_wr == v_sched_q1_rd) {
          v_sys_flags = v_sys_flags | 0x400;
          v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
        }
        (&v_sched_q2)[v_sched_q2_wr] = 0x19;
        v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
        if (v_sched_q2_wr == v_sched_q2_rd) {
          v_sys_flags = v_sys_flags | 0x800;
          v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
        }
        (&v_sched_q2)[v_sched_q2_wr] = 0x11;
        v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
        if (v_sched_q2_wr == v_sched_q2_rd) {
          v_sys_flags = v_sys_flags | 0x800;
          v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
        }
        (&v_sched_q2)[v_sched_q2_wr] = 0x12;
        v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
        if (v_sched_q2_wr == v_sched_q2_rd) {
          v_sys_flags = v_sys_flags | 0x800;
          v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
        }
        (&v_sched_q2)[v_sched_q2_wr] = 0x14;
        v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
        if (v_sched_q2_wr == v_sched_q2_rd) {
          v_sys_flags = v_sys_flags | 0x800;
          v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
        }
        (&v_sched_q2)[v_sched_q2_wr] = 0x41;
        v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
        if (v_sched_q2_wr == v_sched_q2_rd) {
          v_sys_flags = v_sys_flags | 0x800;
          v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
        }
        (&v_sched_q2)[v_sched_q2_wr] = 0x2d;
        v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
        if (v_sched_q2_wr == v_sched_q2_rd) {
          v_sys_flags = v_sys_flags | 0x800;
          v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
        }
        (&v_sched_q2)[v_sched_q2_wr] = 0x2e;
        v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
        if (v_sched_q2_wr == v_sched_q2_rd) {
          v_sys_flags = v_sys_flags | 0x800;
          v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
        }
        (&v_sched_q3)[v_sched_q3_wr] = 100;
        v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
        if (v_sched_q3_wr == v_sched_q3_rd) {
          v_sys_flags = v_sys_flags | 0x1000;
          v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
        }
        (&v_sched_q3)[v_sched_q3_wr] = 0x1c;
        v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
        if (v_sched_q3_wr == v_sched_q3_rd) {
          v_sys_flags = v_sys_flags | 0x1000;
          v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
        }
        (&v_sched_q3)[v_sched_q3_wr] = 0xc;
        v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
        if (v_sched_q3_wr == v_sched_q3_rd) {
          v_sys_flags = v_sys_flags | 0x1000;
          v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
        }
        (&v_sched_q3)[v_sched_q3_wr] = 0x20;
        v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
        if (v_sched_q3_wr == v_sched_q3_rd) {
          v_sys_flags = v_sys_flags | 0x1000;
          v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
        }
        (&v_sched_q3)[v_sched_q3_wr] = 0x89;
        v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
        if (v_sched_q3_wr == v_sched_q3_rd) {
          v_sys_flags = v_sys_flags | 0x1000;
          v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
        }
        (&v_sched_q3)[v_sched_q3_wr] = 0x8a;
        v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
        if (v_sched_q3_wr == v_sched_q3_rd) {
          v_sys_flags = v_sys_flags | 0x1000;
          v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
        }
        (&v_sched_q3)[v_sched_q3_wr] = 0x8b;
        v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
        if (v_sched_q3_wr == v_sched_q3_rd) {
          v_sys_flags = v_sys_flags | 0x1000;
          v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
        }
        (&v_sched_q3)[v_sched_q3_wr] = 0x4d;
        v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
        if (v_sched_q3_wr == v_sched_q3_rd) {
          v_sys_flags = v_sys_flags | 0x1000;
          v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
        }
        (&v_sched_q3)[v_sched_q3_wr] = 0x46;
        v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
        if (v_sched_q3_wr == v_sched_q3_rd) {
          v_sys_flags = v_sys_flags | 0x1000;
          v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
        }
        (&v_sched_q3)[v_sched_q3_wr] = 0x51;
        v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
        if (v_sched_q3_wr == v_sched_q3_rd) {
          v_sys_flags = v_sys_flags | 0x1000;
          v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
        }
        (&v_sched_q3)[v_sched_q3_wr] = 0x10;
        v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
        if (v_sched_q3_wr == v_sched_q3_rd) {
          v_sys_flags = v_sys_flags | 0x1000;
          v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
        }
        (&v_sched_q3)[v_sched_q3_wr] = 0x6b;
        v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
        if (v_sched_q3_wr == v_sched_q3_rd) {
          v_sys_flags = v_sys_flags | 0x1000;
          v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
        }
        (&v_sched_q1)[v_sched_q1_wr] = 0x5a;
        v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
        if (v_sched_q1_wr == v_sched_q1_rd) {
          v_sys_flags = v_sys_flags | 0x400;
          v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
        }
        if ((DAT_00fd74 & 0x2000) != 0) {
          (&v_sched_q3)[v_sched_q3_wr] = 0x6e;
          v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
          if (v_sched_q3_wr == v_sched_q3_rd) {
            v_sys_flags = v_sys_flags | 0x1000;
            v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
          }
        }
        (&v_sched_q2)[v_sched_q2_wr] = 4;
        v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
        if (v_sched_q2_wr == v_sched_q2_rd) {
          v_sys_flags = v_sys_flags | 0x800;
          v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
        }
        (&v_sched_q1)[v_sched_q1_wr] = 0x28;
        v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
        if (v_sched_q1_wr == v_sched_q1_rd) {
          v_sys_flags = v_sys_flags | 0x400;
          v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
        }
        (&v_sched_q3)[v_sched_q3_wr] = 0x47;
        v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
        if (v_sched_q3_wr == v_sched_q3_rd) {
          v_sys_flags = v_sys_flags | 0x1000;
          v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
        }
        (&v_sched_q2)[v_sched_q2_wr] = 0x49;
        v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
        if (v_sched_q2_wr == v_sched_q2_rd) {
          v_sys_flags = v_sys_flags | 0x800;
          v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
        }
        (&v_sched_q2)[v_sched_q2_wr] = 0x50;
        v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
        if (v_sched_q2_wr == v_sched_q2_rd) {
          v_sys_flags = v_sys_flags | 0x800;
          v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
        }
        (&v_sched_q2)[v_sched_q2_wr] = 0x78;
        v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
        if (v_sched_q2_wr == v_sched_q2_rd) {
          v_sys_flags = v_sys_flags | 0x800;
          v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
        }
        (&v_sched_q2)[v_sched_q2_wr] = 0x79;
        v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
        if (v_sched_q2_wr == v_sched_q2_rd) {
          v_sys_flags = v_sys_flags | 0x800;
          v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
        }
        (&v_sched_q3)[v_sched_q3_wr] = 0x76;
        v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
        if (v_sched_q3_wr == v_sched_q3_rd) {
          v_sys_flags = v_sys_flags | 0x1000;
          v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
        }
        (&v_sched_q3)[v_sched_q3_wr] = 0x34;
        v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
        if (v_sched_q3_wr == v_sched_q3_rd) {
          v_sys_flags = v_sys_flags | 0x1000;
          v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
        }
      }
      bVar22 = 0;
      do {
        uVar26 = (ushort)bVar22 * 2 - 0x9dc;
        sVar32 = *(short *)((uint3)(uVar26 & 0x3fff) + 0x70000);
        if (sVar32 != 0) {
          sVar32 = sVar32 + -1;
          if (sVar32 == 0) {
            *(undefined2 *)((uint3)(uVar26 & 0x3fff) + 0x70000) = 0;
            sys_call_far_r4r5();
          }
          else {
            *(short *)((uint3)(uVar26 & 0x3fff) + 0x70000) = sVar32;
          }
        }
        bVar22 = bVar22 + 1;
      } while (bVar22 < 0x23);
      do {
        v_sched_div1s = v_sched_div1s + -1;
        if (v_sched_div1s == 0) {
          v_sched_div1s = 200;
          (&v_sched_q3)[v_sched_q3_wr] = 0x4c;
          v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
          if (v_sched_q3_wr == v_sched_q3_rd) {
            v_sys_flags = v_sys_flags | 0x1000;
            v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
          }
          (&v_sched_q1)[v_sched_q1_wr] = 0x44;
          v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
          if (v_sched_q1_wr == v_sched_q1_rd) {
            v_sys_flags = v_sys_flags | 0x400;
            v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
          }
          (&v_sched_q3)[v_sched_q3_wr] = 0x8f;
          v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
          if (v_sched_q3_wr == v_sched_q3_rd) {
            v_sys_flags = v_sys_flags | 0x1000;
            v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
          }
          if ((v_app_flags & 8) != 0) {
            (&v_sched_q2)[v_sched_q2_wr] = 7;
            v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
            if (v_sched_q2_wr == v_sched_q2_rd) {
              v_sys_flags = v_sys_flags | 0x800;
              v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
            }
            (&v_sched_q3)[v_sched_q3_wr] = 0x21;
            v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
            if (v_sched_q3_wr == v_sched_q3_rd) {
              v_sys_flags = v_sys_flags | 0x1000;
              v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
            }
            (&v_sched_q3)[v_sched_q3_wr] = 0x2f;
            v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
            if (v_sched_q3_wr == v_sched_q3_rd) {
              v_sys_flags = v_sys_flags | 0x1000;
              v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
            }
            (&v_sched_q3)[v_sched_q3_wr] = 0x6c;
            v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
            if (v_sched_q3_wr == v_sched_q3_rd) {
              v_sys_flags = v_sys_flags | 0x1000;
              v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
            }
            (&v_sched_q3)[v_sched_q3_wr] = 0x2c;
            v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
            if (v_sched_q3_wr == v_sched_q3_rd) {
              v_sys_flags = v_sys_flags | 0x1000;
              v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
            }
            (&v_sched_q3)[v_sched_q3_wr] = 9;
            v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
            if (v_sched_q3_wr == v_sched_q3_rd) {
              v_sys_flags = v_sys_flags | 0x1000;
              v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
            }
            if ((DAT_00fd74 & 0x4000) != 0) {
              (&v_sched_q3)[v_sched_q3_wr] = 0x6d;
              v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
              if (v_sched_q3_wr == v_sched_q3_rd) {
                v_sys_flags = v_sys_flags | 0x1000;
                v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
              }
            }
            (&v_sched_q3)[v_sched_q3_wr] = 0x7a;
            v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
            if (v_sched_q3_wr == v_sched_q3_rd) {
              v_sys_flags = v_sys_flags | 0x1000;
              v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
            }
          }
          bVar22 = 0;
          do {
            uVar26 = (ushort)bVar22 * 2 - 0x996;
            sVar32 = *(short *)((uint3)(uVar26 & 0x3fff) + 0x70000);
            if (sVar32 != 0) {
              sVar32 = sVar32 + -1;
              if (sVar32 == 0) {
                *(undefined2 *)((uint3)(uVar26 & 0x3fff) + 0x70000) = 0;
                sys_call_far_r4r5();
              }
              else {
                *(short *)((uint3)(uVar26 & 0x3fff) + 0x70000) = sVar32;
              }
            }
            bVar22 = bVar22 + 1;
          } while (bVar22 < 10);
        }
        do {
          while (v_sched_evt_pend != 0) {
            sVar32 = 0;
            if (v_sched_evt_pend != 0) {
              sVar32 = LZCOUNT(v_sched_evt_pend);
            }
            v_sched_evt_pend = v_sched_evt_pend & (0x7fffU >> sVar32 | 0x7fff << 0x10 - sVar32);
            sys_call_far_r4r5();
          }
          if (v_sched_q1_rd == v_sched_q1_wr) {
            if (v_sched_q2_rd == v_sched_q2_wr) {
              if (v_sched_q3_rd == v_sched_q3_wr) {
                v_sched_idle_cnt = v_sched_idle_cnt + 1;
                sys_idle_crc_hook();
              }
              else {
                v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
                sys_call_far_r4r5();
              }
            }
            else {
              v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
              sys_call_far_r4r5();
            }
          }
          else {
            v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
            sys_call_far_r4r5();
          }
        } while ((v_sys_flags & 0x2000) == 0);
        v_sys_flags = v_sys_flags & 0xdfff;
        (&v_sched_q1)[v_sched_q1_wr] = 0x42;
        v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
        if (v_sched_q1_wr == v_sched_q1_rd) {
          v_sys_flags = v_sys_flags | 0x400;
          v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
        }
        (&v_sched_q2)[v_sched_q2_wr] = 6;
        v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
        if (v_sched_q2_wr == v_sched_q2_rd) {
          v_sys_flags = v_sys_flags | 0x800;
          v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
        }
        if ((DAT_0735ee != 0) && (DAT_0735ee = DAT_0735ee + -1, DAT_0735ee == 0)) {
          DAT_0735ee = 0;
          sys_call_far_r4r5();
        }
        v_sched_div10ms = v_sched_div10ms + -1;
        if (v_sched_div10ms == '\0') {
          v_sched_div10ms = '\x02';
          WDTCON = 0xea01;
          __service_watchdog();
          io_adc_mux_step();
          obd_p0606_check();
          v_sys_flags = v_sys_flags | 0x80;
          (&v_sched_q1)[v_sched_q1_wr] = 0x22;
          v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
          if (v_sched_q1_wr == v_sched_q1_rd) {
            v_sys_flags = v_sys_flags | 0x400;
            v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
          }
          if (v_startup_cnt == '\0') {
            (&v_sched_q1)[v_sched_q1_wr] = 0x32;
            v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
            if (v_sched_q1_wr == v_sched_q1_rd) {
              v_sys_flags = v_sys_flags | 0x400;
              v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
            }
            (&v_sched_q2)[v_sched_q2_wr] = 0x57;
            v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
            if (v_sched_q2_wr == v_sched_q2_rd) {
              v_sys_flags = v_sys_flags | 0x800;
              v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
            }
            (&v_sched_q1)[v_sched_q1_wr] = 0x58;
            v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
            if (v_sched_q1_wr == v_sched_q1_rd) {
              v_sys_flags = v_sys_flags | 0x400;
              v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
            }
          }
          else {
            if ((v_pwr_flags & 0x800) != 0) {
              v_startup_cnt = v_startup_cnt + -1;
            }
            cVar21 = sys_kl15_on_check();
            if ((cVar21 != '\0') || (v_startup_cnt == '\0')) {
              v_startup_cnt = '\0';
              v_sys_mode = v_sys_mode & 0xf7;
              v_swtmr_10ms_20 = 4;
              sys_l2_mon_arm();
            }
          }
          (&v_sched_q1)[v_sched_q1_wr] = 0x1f;
          v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
          if (v_sched_q1_wr == v_sched_q1_rd) {
            v_sys_flags = v_sys_flags | 0x400;
            v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
          }
          (&v_sched_q1)[v_sched_q1_wr] = 0x3d;
          v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
          if (v_sched_q1_wr == v_sched_q1_rd) {
            v_sys_flags = v_sys_flags | 0x400;
            v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
          }
          (&v_sched_q1)[v_sched_q1_wr] = 0x43;
          v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
          if (v_sched_q1_wr == v_sched_q1_rd) {
            v_sys_flags = v_sys_flags | 0x400;
            v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
          }
          (&v_sched_q1)[v_sched_q1_wr] = 0x3e;
          v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
          if (v_sched_q1_wr == v_sched_q1_rd) {
            v_sys_flags = v_sys_flags | 0x400;
            v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
          }
          if ((v_app_flags & 8) != 0) {
            (&v_sched_q2)[v_sched_q2_wr] = 0x80;
            v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
            if (v_sched_q2_wr == v_sched_q2_rd) {
              v_sys_flags = v_sys_flags | 0x800;
              v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
            }
            (&v_sched_q2)[v_sched_q2_wr] = 0x81;
            v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
            if (v_sched_q2_wr == v_sched_q2_rd) {
              v_sys_flags = v_sys_flags | 0x800;
              v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
            }
            (&v_sched_q2)[v_sched_q2_wr] = 0x82;
            v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
            if (v_sched_q2_wr == v_sched_q2_rd) {
              v_sys_flags = v_sys_flags | 0x800;
              v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
            }
            (&v_sched_q2)[v_sched_q2_wr] = 0x83;
            v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
            if (v_sched_q2_wr == v_sched_q2_rd) {
              v_sys_flags = v_sys_flags | 0x800;
              v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
            }
            (&v_sched_q2)[v_sched_q2_wr] = 0x84;
            v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
            if (v_sched_q2_wr == v_sched_q2_rd) {
              v_sys_flags = v_sys_flags | 0x800;
              v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
            }
            (&v_sched_q2)[v_sched_q2_wr] = 0x85;
            v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
            if (v_sched_q2_wr == v_sched_q2_rd) {
              v_sys_flags = v_sys_flags | 0x800;
              v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
            }
            (&v_sched_q2)[v_sched_q2_wr] = 0x86;
            v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
            if (v_sched_q2_wr == v_sched_q2_rd) {
              v_sys_flags = v_sys_flags | 0x800;
              v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
            }
            (&v_sched_q2)[v_sched_q2_wr] = 0x87;
            v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
            if (v_sched_q2_wr == v_sched_q2_rd) {
              v_sys_flags = v_sys_flags | 0x800;
              v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
            }
            (&v_sched_q2)[v_sched_q2_wr] = 0x88;
            v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
            if (v_sched_q2_wr == v_sched_q2_rd) {
              v_sys_flags = v_sys_flags | 0x800;
              v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
            }
            (&v_sched_q1)[v_sched_q1_wr] = 0xf;
            v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
            if (v_sched_q1_wr == v_sched_q1_rd) {
              v_sys_flags = v_sys_flags | 0x400;
              v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
            }
            (&v_sched_q2)[v_sched_q2_wr] = 0x31;
            v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
            if (v_sched_q2_wr == v_sched_q2_rd) {
              v_sys_flags = v_sys_flags | 0x800;
              v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
            }
            (&v_sched_q1)[v_sched_q1_wr] = 0x70;
            v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
            if (v_sched_q1_wr == v_sched_q1_rd) {
              v_sys_flags = v_sys_flags | 0x400;
              v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
            }
            (&v_sched_q1)[v_sched_q1_wr] = 0x2b;
            v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
            if (v_sched_q1_wr == v_sched_q1_rd) {
              v_sys_flags = v_sys_flags | 0x400;
              v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
            }
            (&v_sched_q1)[v_sched_q1_wr] = 0x62;
            v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
            if (v_sched_q1_wr == v_sched_q1_rd) {
              v_sys_flags = v_sys_flags | 0x400;
              v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
            }
            (&v_sched_q1)[v_sched_q1_wr] = 0x2a;
            v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
            if (v_sched_q1_wr == v_sched_q1_rd) {
              v_sys_flags = v_sys_flags | 0x400;
              v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
            }
            (&v_sched_q1)[v_sched_q1_wr] = 0x33;
            v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
            if (v_sched_q1_wr == v_sched_q1_rd) {
              v_sys_flags = v_sys_flags | 0x400;
              v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
            }
            (&v_sched_q2)[v_sched_q2_wr] = 0x30;
            v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
            if (v_sched_q2_wr == v_sched_q2_rd) {
              v_sys_flags = v_sys_flags | 0x800;
              v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
            }
            (&v_sched_q2)[v_sched_q2_wr] = 0x4e;
            v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
            if (v_sched_q2_wr == v_sched_q2_rd) {
              v_sys_flags = v_sys_flags | 0x800;
              v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
            }
            (&v_sched_q2)[v_sched_q2_wr] = 0x4f;
            v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
            if (v_sched_q2_wr == v_sched_q2_rd) {
              v_sys_flags = v_sys_flags | 0x800;
              v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
            }
            (&v_sched_q2)[v_sched_q2_wr] = 0x13;
            v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
            if (v_sched_q2_wr == v_sched_q2_rd) {
              v_sys_flags = v_sys_flags | 0x800;
              v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
            }
            (&v_sched_q1)[v_sched_q1_wr] = 0x45;
            v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
            if (v_sched_q1_wr == v_sched_q1_rd) {
              v_sys_flags = v_sys_flags | 0x400;
              v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
            }
            if ((v_crk_flags & 0x40) == 0) {
              (&v_sched_q2)[v_sched_q2_wr] = 0x23;
              v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
              if (v_sched_q2_wr == v_sched_q2_rd) {
                v_sys_flags = v_sys_flags | 0x800;
                v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
              }
              v_seg_cyl = (v_seg_cyl + 1U) - (v_seg_cyl + 1U & 0xfc);
              ccp_daq_send_list(v_seg_cyl);
            }
            (&v_sched_q2)[v_sched_q2_wr] = 0x24;
            v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
            if (v_sched_q2_wr == v_sched_q2_rd) {
              v_sys_flags = v_sys_flags | 0x800;
              v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
            }
            (&v_sched_q2)[v_sched_q2_wr] = 99;
            v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
            if (v_sched_q2_wr == v_sched_q2_rd) {
              v_sys_flags = v_sys_flags | 0x800;
              v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
            }
            (&v_sched_q2)[v_sched_q2_wr] = 0x77;
            v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
            if (v_sched_q2_wr == v_sched_q2_rd) {
              v_sys_flags = v_sys_flags | 0x800;
              in_r2 = (ushort)(v_sched_q2_rd + 1 & 0x3f);
code_r0x096dbe:
              v_sched_q2_rd = (byte)in_r2;
            }
          }
          (&v_sched_q1)[v_sched_q1_wr] = 0x5f;
          v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
          if (v_sched_q1_wr == v_sched_q1_rd) {
            v_sys_flags = v_sys_flags | 0x400;
            v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
          }
          (&v_sched_q1)[v_sched_q1_wr] = 0x5e;
          v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
          if (v_sched_q1_wr == v_sched_q1_rd) {
            v_sys_flags = v_sys_flags | 0x400;
            v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
          }
          (&v_sched_q1)[v_sched_q1_wr] = 0x5d;
          v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
          if (v_sched_q1_wr == v_sched_q1_rd) {
            v_sys_flags = v_sys_flags | 0x400;
            v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
          }
          (&v_sched_q2)[v_sched_q2_wr] = 0x60;
          v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
          if (v_sched_q2_wr == v_sched_q2_rd) {
            v_sys_flags = v_sys_flags | 0x800;
            v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
          }
          (&v_sched_q2)[v_sched_q2_wr] = 0x72;
          v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
          if (v_sched_q2_wr == v_sched_q2_rd) {
            v_sys_flags = v_sys_flags | 0x800;
            v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
          }
          (&v_sched_q2)[v_sched_q2_wr] = 0x73;
          v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
          if (v_sched_q2_wr == v_sched_q2_rd) {
            v_sys_flags = v_sys_flags | 0x800;
            v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
          }
          (&v_sched_q3)[v_sched_q3_wr] = 0x68;
          v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
          if (v_sched_q3_wr == v_sched_q3_rd) {
            v_sys_flags = v_sys_flags | 0x1000;
            v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
          }
          (&v_sched_q3)[v_sched_q3_wr] = 0x69;
          v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
          if (v_sched_q3_wr == v_sched_q3_rd) {
            v_sys_flags = v_sys_flags | 0x1000;
            v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
          }
          bVar22 = 0;
          do {
            uVar26 = (ushort)bVar22 * 2 - 0xa10;
            sVar32 = *(short *)((uint3)(uVar26 & 0x3fff) + 0x70000);
            if (sVar32 != 0) {
              sVar32 = sVar32 + -1;
              if (sVar32 == 0) {
                *(undefined2 *)((uint3)(uVar26 & 0x3fff) + 0x70000) = 0;
                sys_call_far_r4r5();
              }
              else {
                *(short *)((uint3)(uVar26 & 0x3fff) + 0x70000) = sVar32;
              }
            }
            bVar22 = bVar22 + 1;
          } while (bVar22 < 0x1a);
        }
        v_sched_div100ms = v_sched_div100ms + -1;
      } while (v_sched_div100ms != '\0');
      v_sched_div100ms = '\x14';
      sVar32 = lib_div_shl16_rnd_sat(v_sched_idle_cnt,0x52ef);
      v_cpu_load = -sVar32;
      v_sched_idle_cnt = 0;
      (&v_sched_q3)[v_sched_q3_wr] = 0x8e;
      v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
      in_r1 = (undefined1 *)(ushort)v_sched_q3_wr;
    } while( true );
  case 0x85:
    while (bVar22 = (char)in_r1 + 1, in_r1 = (undefined1 *)(ushort)bVar22, bVar22 < 8) {
      (&DAT_00f8f3)[ZEXT23(in_r1)] = 0x55;
    }
    DAT_00f8f2 = 8;
    DAT_00f8f3 = v_isotp_sn | 0x20;
    bVar22 = 1;
    do {
      if (v_isotp_remain == 0) break;
      uVar26 = v_isotp_buf_ptr & 0x3fff;
      v_isotp_buf_ptr = v_isotp_buf_ptr + 1;
      (&DAT_00f8f3)[bVar22] = *(undefined1 *)((uint3)uVar26 + 0x70000);
      v_isotp_remain = v_isotp_remain - 1;
      bVar22 = bVar22 + 1;
    } while (bVar22 < 8);
    v_isotp_sn = v_isotp_sn + 1 & 0xf;
    DAT_00f408 = DAT_00f408 + '\x01';
    DAT_00f414 = 0;
    v_isotp_timer = 0x65;
    DAT_00f8ee = 0x2a;
    DAT_00f8f0 = *(undefined2 *)((uint3)DAT_00f44a * 0x10 + 0x93282);
    uVar26 = can_drv_process(0xf8ee);
    return uVar26;
  case 0x86:
    goto switchD_09f8e2_caseD_86;
  case 0x87:
    bVar22 = (byte)DAT_00f410;
    if ((DAT_00f410 & 0xff) < 7) {
      do {
        (&DAT_00f8ee)[bVar22 + 6] = 0x55;
        bVar22 = bVar22 + 1;
      } while (bVar22 < 7);
    }
    DAT_00f8f2 = 8;
    DAT_00f8f0 = *(undefined2 *)((uint3)DAT_00f44a * 0x10 + 0x93282);
    v_isotp_txstate = 4;
    DAT_00f8ee = 0x2a;
    DAT_00f414 = 0;
    v_isotp_timer = 0x65;
    bVar22 = can_drv_process(0xf8ee);
    uVar3 = CONCAT22(DAT_00f400,DAT_00f3fe);
    local_8 = (ushort)bVar22;
    goto LAB_098d1c;
  case 0x88:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x89:
    sys_wdm_errcnt_inc(0xc,7);
    DAT_00cf21 = 0;
    DAT_00cd8a = (undefined1)DAT_00fdd8;
    DAT_00cd8b = (undefined1)((ushort)DAT_00fdd8 >> 8);
    DAT_00cd8c = DAT_00cf0c;
    DAT_00cf20 = (char)unaff_r6;
    goto LAB_09a058;
  case 0x8a:
                    /* step1d_u8_x8 cam solenoid dither amplitude (2..12) */
    SP._0_1_ = 0xc9;
    *(ushort **)((uint3)((ushort)(in_r1 + -2) & 0x3fff) + 0x70000) = &local_8;
                    /* map1d_u8_x8 intake cam edge angle coolant compensation (118..128) */
  case 0x8c:
                    /* map1d_u8_x8 exhaust cam edge angle coolant compensation (116..128) */
    DAT_07001c = CONCAT11(DAT_07001c._1_1_ + DAT_00fe24 + ((byte)DPP2 < DAT_07001c._1_1_),
                          (byte)DAT_07001c);
                    /* step1d_u8_x8 cam task 0x7B segment divider vs rpm (1 up to 4500, 4 above
                       5792) */
    v_mon_faults_b = v_mon_faults_b | 0x10;
                    /* step1d_u8_x8 cam park-unstick pulse duration vs rpm (20..30) */
switchD_09f8e2_caseD_8e:
                    /* map2d_u8_x16y16 cam cat-heat part-load offset scale (all 0) */
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x8b:
    if (param_1 != 0 || *(short *)((uint3)(param_3 & 0x3fff) + 0x70000) != 0) {
      DAT_00fbe0 = 0x14;
      DAT_00fbe2 = (undefined1)param_2;
      can2_mode_sm_b(0xfbe0);
    }
    return unaff_r6 & 0xff;
  case 0x8d:
    v_sched_evt_overrun =
         v_sched_evt_overrun & 0xbfff | v_sched_evt_overrun & 0x4000 | v_sched_evt_pend & 0x4000;
    v_sched_evt_pend = v_sched_evt_pend & 0xbfff | v_sched_evt_enable & 0x4000;
    v_tooth_period_x120 = v_seg_period_t5;
    v_seg_cyl_isr = bVar10;
    uVar26 = FUN_09daf2();
    return uVar26;
  case 0x8e:
    goto switchD_09f8e2_caseD_8e;
  case 0x8f:
    CC2 = auStack_80;
    if ((undefined1 *)(ushort)v_crk_tooth_no == auStack_80) {
      CC2IC = CC2IC | 0x80;
    }
    if ((DAT_00e7e0 & 4) == 0) {
      uVar23 = 0x12;
    }
    else {
      uVar23 = 10;
      if ((DAT_00fd86 & 8) == 0) {
        uVar26 = (ushort)in_r1 & 1;
        in_r1 = (undefined1 *)((ushort)in_r1 & 0xfffd);
        if (uVar26 == 0) {
          if ((v_crk_flags & 0x200) == 0) {
            puVar14 = (undefined1 *)(undefined2 *)((int3)(BADSPACEBASE *)0x0 + 0x1c001e);
          }
          else {
            puVar14 = (undefined1 *)(ushort)DAT_00cd24;
          }
          CC3 = puVar14 + 0x2f;
          if (0x78 < CC3) {
            CC3 = puVar14 + -0x49;
          }
          if ((undefined1 *)(ushort)v_crk_tooth_no == CC3) {
            CC3IC = CC3IC | 0x80;
          }
        }
        else {
          CC3IC = CC3IC | 0x80;
        }
      }
      else {
        CC3 = (undefined1 *)(DAT_00cd24 + 0x2f);
        if ((undefined1 *)((short)&DAT_070077 + 1) < CC3) {
          CC3 = (undefined1 *)(DAT_00cd24 - 0x49);
        }
      }
    }
    if ((DAT_00e7e0 & 8) == 0) {
      uVar26 = CONCAT11(0x12,uVar23);
    }
    else {
      uVar26 = CONCAT11(10,uVar23);
      if ((DAT_00fd86 & 8) == 0) {
        if (((ushort)in_r1 & 1) == 1) {
          if ((v_crk_flags & 0x200) == 0) {
            puVar14 = (undefined1 *)(undefined2 *)((int3)(BADSPACEBASE *)0x0 + 0x1c001e);
          }
          else {
            puVar14 = (undefined1 *)(ushort)DAT_00cd24;
          }
          CC1 = puVar14 + 0x4d;
          if (0x78 < CC1) {
            CC1 = puVar14 + -0x2b;
          }
          if ((undefined1 *)(ushort)v_crk_tooth_no == CC1) {
            CC1IC = CC1IC | 0x80;
          }
        }
        else {
          CC1IC = CC1IC | 0x80;
        }
      }
      else {
        CC1 = (undefined1 *)(DAT_00cd24 + 0x4d);
        if ((undefined1 *)((short)&DAT_070077 + 1) < CC1) {
          CC1 = (undefined1 *)(DAT_00cd24 - 0x2b);
        }
      }
    }
    return uVar26;
  case 0x90:
    DPP2 = DPP2 ^ uVar7;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x91:
    goto switchD_09f8e2_caseD_91;
  case 0x92:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x93:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x94:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x95:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x96:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x97:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x98:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x99:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x9a:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x9b:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x9c:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x9d:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x9e:
                    /* step1d_u8_x8 spark-torque-grad knock boost threshold vs rpm (2..3) */
    *(undefined1 *)((uint3)((ushort)in_r1 & 0x3fff) + 0x70000) = uVar15;
                    /* Waiting time before the oil-level check starts, by coolant temperature at
                       engine start (CB32, a copy of the start value CB55; X*0.75-48 C). All 0 = no
                       wait. Counts in 1 s steps in CA7C. Data 0x75153, 0c3f88 */
    DAT_00fe22 = DAT_00fe22 ^ DAT_07001c._1_1_;
    ADDRSEL2 = (ushort)(byte)DAT_07001c;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x9f:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xa0:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xa1:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xa2:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xa3:
    goto switchD_09f8e2_caseD_a3;
  case 0xa4:
    DAT_00fd2a = DAT_00fd2a & 0xffdf;
                    /* 2D u16(u8 start_ect, u8 iat): front O2 dew-point energy threshold (data
                       0x7C8FC, 0ce92a) */
    uVar26 = DAT_00fd1c & 0xffef;
                    /* 1D step u8(u8 coldstarts): cold-start count multiplier for O2 dew-point (data
                       0x74C3D, 0ce92a) */
    if ((undefined1 *)CONCAT11((char)((ushort)auStack_6 >> 8),(byte)auStack_6 & bVar29) ==
        (undefined1 *)0x0) {
                    /* Exhaust temperature model: exhaust gas temperature in steady driving with
                       normal ignition, against rpm and air charge. 360-990 C. cat_temp_model_task
                       (0ce92a) (data 0x7D724) */
      unique0x00021100 = ram0x07001f - DAT_00fe2e;
      _DAT_07001c = CONCAT21(uVar7,(byte)DAT_07001c - ADDRSEL3);
                    /* Exhaust temperature model: how much hotter the exhaust gets from late
                       ignition, against the engine power given up by it. 0-250 K. The power is lost
                       torque x rpm (64 counts = 1 Nm x rpm; 149 = 1 kW). cat_temp_model_task
                       (0ce92a) (data 0x78538) */
      DAT_00fd00 = DAT_00fd00 & 0xfffd;
      DAT_00fe2a = DAT_00fe2a + -0x1c;
      uVar26 = DAT_00fd1c & 0xffe7;
    }
                    /* 1D u16(u16 lam): exhaust temp lambda correction factor (data 0x7AB60, 0ce92a)
                        */
    DAT_00fd1c = uVar26;
    DAT_00fd00 = DAT_00fd00 & 0xfffd;
                    /* 1D step u8(u8 cuts): exhaust temp weighting by cut cylinders (data 0x74C57,
                       0ce92a) */
    ADDRSEL1 = ADDRSEL1 ^ 0x1d;
    ADDRSEL3 = ADDRSEL3 ^ 0x1c;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xa5:
    goto code_r0x096dbe;
  case 0xa6:
                    /* Lifting off: how long the torque takes through the middle zone where the
                       driveline play is taken up (boundary map 0x7DF5A to 0x7DF4A, about -35 to -40
                       Nm), manual gearbox (Normal). By rpm (rows) and gear 0xCBC2 (columns, 0 = no
                       gear seen). X*10 ms for the whole zone; bigger = gentler and slower, 0 = no
                       ramp. The real time is longer: it is stretched by how quickly the target
                       changes and how far away it is. Stock: 0 without a gear, 300 ms in 1st (150
                       to 200 from 3000 rpm), 200 to 270 ms in the others (descriptor 0x92374,
                       0d1538) [data 0x7755A] */
    v_drv_misc_flags = v_drv_misc_flags & 0xfffe | v_drv_misc_flags & 1 | v_tps_start_flags & 1;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xa7:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xa8:
                    /* Dormant here: only an ECU coded for the automatic gearbox uses it, and this
                       car is coded manual (0xCBBA = 0). Lifting off: how long the torque takes
                       through the middle zone where the driveline play is taken up (boundary map
                       0x7DF5A to 0x7DF4A, about -35 to -40 Nm). By rpm (rows) and gear 0xCBC2
                       (columns, 0 = no gear seen). X*10 ms for the whole zone; bigger = gentler and
                       slower, 0 = no ramp. The real time is longer: it is stretched by how quickly
                       the target changes and how far away it is. Stock: 0 without a gear, 300 ms in
                       1st (150 to 200 from 3000 rpm), 200 to 270 ms in the others (descriptor
                       0x923BC, 0d1538) [data 0x7751A] */
    v_tps_start_flags = v_tps_start_flags | 0x1d00;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xa9:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xaa:
                    /* tip-out zone threshold 0xE5B2 vs rpm/32 */
                    /* tip-out zone threshold 0xE5B4 vs rpm/32 (lift-off drops to here in one pass)
                        */
    ADDRSEL4 = (ADDRSEL4 + uVar6 * -3) - (ushort)((byte)v_cru_flags2 & 1);
                    /* deadband (0) */
                    /* damping step factor vs target rate 0xCB90 (/255) */
    v_drv_misc_flags = v_drv_misc_flags & 0xfffe | v_drv_flags & 1;
    DAT_00fd2a = DAT_00fd2a & 0x7fff;
                    /* damping step factor vs gap target-filtered (/255) */
    v_drv_flags = v_drv_flags & 0xfff7;
    *(undefined1 *)((uint3)(uVar26 + 0x1c & 0x3fff) + 0x70000) = uVar15;
                    /* Pressing the pedal: how long the torque takes through overrun up to about -6
                       Nm (from the engine's drag to boundary map 0x7DF6A), manual gearbox in Sport.
                       By rpm (rows) and gear 0xCBC2 (columns, 0 = no gear seen). X*10 ms for the
                       whole zone; bigger = gentler and slower, 0 = no ramp. The real time is
                       longer: it is stretched by how quickly the target changes and how far away it
                       is. Stock: 10 ms without a gear, 0 in gear (descriptor 0x92454, 0d1538) [data
                       0x7788A] */
    if ((v_tq_flags & 1) == 0) {
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xab:
    if ((ushort)&stack0x32ca >> 1 < unaff_r7) {
      S0EIC = S0EIC | 0xff;
      T6IC = T6IC | 0xff;
      __atomic(1);
      CC13IC = CC13IC | 0xff;
      __atomic(1);
      CC15IC = CC15IC | 0xff;
      T5IC = T5IC | 0xff;
      CRIC = CRIC | 0xff;
      T6CON = T6CON & 0xffbf;
      T5CON = T5CON & 0xffbf;
      T01CON = T01CON & 0xffbf;
      T78CON = T78CON & 0xffbf;
      v_crk_flags = v_crk_flags & 0xffbf | 8;
      v_crk_flags3 = v_crk_flags3 & 0xfffe;
      v_seg_time_t1 = 0xffff;
      DAT_00f732 = 0xffff;
      v_crk_flags2 = v_crk_flags2 & 0xffef;
      v_seg_period_t5 = 0xffff;
      v_tooth_period_x120 = 0xffff;
    }
    else {
      if ((byte)PECC7 < 3) {
        PECC7 = 0x212;
        puVar14 = (undefined1 *)0xf758;
      }
      else {
        PECC7 = PECC7 + -2;
        puVar14 = DAT_00fcfe + 4;
      }
      DAT_00fcfe = puVar14;
      *(short *)(puVar14 + -2) = CC15;
      *(short *)(puVar14 + -4) = sVar32;
      CC15IC = 0x7f;
      v_crk_flags2 = v_crk_flags2 | 0x1000;
    }
    uVar26 = FUN_09daf2();
    return uVar26;
  case 0xac:
                    /* Same as m_ac_switch_reserve for a compressor run over CAN, used at any engine
                       state (0d237c). Stock 9 Nm at 864 rpm falling to 2 Nm at 2496. dormant here:
                       only used when the climate unit drives the compressor over CAN (0xFD74.12);
                       this car's ECU switches the relay itself */
    v_cru_flags2 = v_cru_flags2 & 0xfffe | DAT_00fd34 & 1 ^ 1;
    if (bVar10 == 0) {
                    /* WARNING: Could not recover jumptable at 0x0924e0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
                    /* Strength of the anti-jerk correction in Normal, by rpm (rows) and gear
                       (columns, 0xCBC2). (X-32768)/512 in 1/32 Nm per rpm of rocking, so divide the
                       shown number by 32 for Nm per rpm. Bigger = stronger. 0 without a gear = no
                       anti-jerk there. Stock 2.9 to 6.5 in 1st, 8 to 9.6 in 2nd, 10 to 12.3 from
                       3rd (descriptor 0x924E0, 0d23ee) [data 0x7AB9C] */
      uVar26 = (*(code *)((uint3)in_r11 | 0x90000))();
      return uVar26;
    }
                    /* Turns anti-jerk down at low torque in Normal, by the wanted torque in the
                       cylinders 0xE592 (1/32 Nm), (X-32768)/16384. Stock 0.01 up to 10 Nm, 0.36 at
                       80 Nm, 0.60 at 100 Nm, 0.93 at 180 Nm, 1.0 from 300 Nm, so it is nearly off
                       in normal pickups (custom/v6_study; descriptor 0x924EC, 0d23ee) [data
                       0x7AC1C] */
                    /* Strength of the anti-jerk correction in Sport, by rpm (rows) and gear
                       (columns, 0xCBC2). (X-32768)/512 in 1/32 Nm per rpm of rocking, so divide the
                       shown number by 32 for Nm per rpm. Bigger = stronger. 0 without a gear = no
                       anti-jerk there. Stock 2.6 to 10.9 in 1st, 6.7 to 8.6 in 2nd, 10.2 from 3rd
                       (descriptor 0x924F4, 0d23ee) [data 0x7AC3C] */
    v_ext_latch = v_ext_latch | 4;
    DPP3 = CONCAT11(DPP3._1_1_,(char)DPP3 + ':');
                    /* Turns anti-jerk down at low torque in Sport, by the wanted torque in the
                       cylinders 0xE592 (1/32 Nm), (X-32768)/16384. Stock 0 up to 80 Nm, 0.60 at 100
                       Nm, 0.93 at 180 Nm, 1.0 from 300 Nm (descriptor 0x92500, 0d23ee) [data
                       0x7AC2C] */
    DAT_00fd00 = DAT_00fd00 & 0xfffd;
    DAT_00fd10 = DAT_00fd10 & 0xfff7;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xad:
                    /* Injection timing: when the injector OPENS with the engine running, by revs
                       and total pulse length (0xE718), in teeth of 6° crank. Bigger = later. 0 =
                       174° before the firing top dead centre of that cylinder: injector start
                       tooth is value + 107 (09df7a), the spark for 0° falls on tooth 136 of the
                       same counter (09fc9c). The end follows after the pulse. Stock 44 to 75, that
                       is 90° to 276° after firing top dead centre. Reader fuel_inj_angle_calc
                       0d696e, which adds corrections for cam, coolant and flap */
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xae:
                    /* Catalyst heating after a cold start, at idle: torque kept in reserve by
                       opening the throttle further and retarding the ignition, against rpm and
                       torque request. Up to 25 Nm. Multiplied by the time map and the mileage map,
                       limited by 0xD002. cat_heat_torque_reserve (0d2ae2) (data 0x7DAC2) */
    PW2 = ram0x07001f & 0xff;
    v_ext_latch = v_ext_latch | 8;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xaf:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xb0:
                    /* Which injection-skip pattern is used when spark retard alone cannot bring the
                       torque down (where 0xFD74.4 allows it, for example in the soft rev limiter),
                       by the share of torque still wanted 0xE666: 1.0 = none, from 0.75 pattern 2,
                       from 0.5 pattern 4, from 0.25 pattern 6, below that pattern 8. The number is
                       a place in table 0x7194A, not a count: in the Z16XER files pattern 2 skips 4
                       of 8 injections, pattern 4 skips 1, pattern 6 skips 3 and pattern 8 all 8, so
                       the cut does not grow evenly. Descriptor 0x92594 (0d3a22, 0bb0dc) [data
                       0x750CE] */
    v_mon_faults_a = v_mon_faults_a & 0xefff;
                    /* 1D u16 (x 8-pt rpm/32 0x70F49 [800..6496]): torque threshold (+0x8000) for
                       TCU cyl cut (data 0x7DF3A = flat 32000) (0d3a22) */
    v_cru_flags2 = v_cru_flags2 & 0xfffe | v_cru_flags2 & 1 ^ 1;
                    /* manual gear from rpm/speed ratio 0xE690 (step: 25.1-34.3->5, 34.3-42.7->4,
                       42.7-56.9->3, 56.9-105.4->2, 105.4-256->1, else 0; axis 0x715B8) */
    DAT_00fd1a = DAT_00fd1a | 0x4000;
    *(undefined1 **)((uint3)(uVar26 & 0x3fff) + 0x70000) = in_r1;
                    /* manual gear table when 0xFD74.10 (identical to 0x925A4; data
                       [0,5,4,3,2,1,0,0], axis 0x715A6) */
    ADDRSEL2 = CONCAT11(ADDRSEL2._1_1_,0x1d);
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xb1:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xb2:
    uVar26 = crk_isr_angle();
    return uVar26;
  case 0xb3:
    goto switchD_09f8e2_caseD_b3;
  case 0xb4:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xb5:
    goto switchD_09f8e2_caseD_b5;
  case 0xb6:
  case 200:
switchD_09f8e2_caseD_b5:
switchD_09f8e2_caseD_f7:
                    /* program CRC record: crc16 0xC160, n=6, ranges 0x90210-0x9FFF9,
                       0xA0000-0xAFFFD, 0xB0000-0xBFFFD, 0xC0000-0xCFFFF, 0xD0000-0xDFF0D,
                       0xE0000-0xE8001; marker 0x5AA5 at 0x90044 */
    DPP0 = DPP0 + 0x210;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xb7:
  case 0xe0:
    DAT_00febc = DAT_00febc + (char)v_tq_damped_prev + CARRY1(bVar20,bVar29);
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xb8:
  case 0xc0:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  default:
                    /* Level-2 monitor: how much torque the fast part (P and D) of the idle control
                       may add, by how far the rpm is below the idle target (0xCAC6: 128 = on
                       target, one step = 32 rpm, higher = rpm too low). Stock 8, 43, 54, 66 = 16 to
                       132 Nm (0a78ca) */
    if (bVar2) {
      v_cyl_cut_flags = v_cyl_cut_flags | 0x100;
      DAT_00fd00 = DAT_00fd00 | 2;
                    /* idle P/D allowance coolant multiplier /2 ([54,63,75,93,156]) */
      DAT_00fe4e = DAT_00fe4e + '\x1f';
      *(byte *)((uint3)(unaff_r6 - 1 & 0x3fff) + 0x70000) = bVar16;
      DAT_00fd00 = DAT_00fd00 | 2;
      ram0x07001f = T0;
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
                    /* Ordinary map descriptors (pointers to axes and data) from 0x90A60, each read
                       by its own function: 0aacec start fuel learning, 0ab43a cam solenoid
                       temperature, 0ab492 and 0ab596 throttle target, 0ab854 and 0abc5e tank
                       venting, 0ae5f2 A/C; in between the throttle controller gains 0x90B12 to
                       0x90B26 (0acb62) and the tables of OBD services 06, 08 and 09 (0x90B28,
                       0x90B8A, 0x90B92). Not one table */
    sVar32 = (short)&local_8 * 2;
                    /* Start learning: ignition events to wait before the learning starts, by
                       coolant temperature (compared with 0xE484). Stock 4 to 6, read in steps. The
                       learned result changes no fuel in this calibration (weights 0x70198, 0x70199,
                       0x701A6, 0x701A7 and map 0x73225 are all 0). Reader fuel_start_adapt 0aacec
                        */
    v_mon_flags_1 = v_mon_flags_1 & 0xfffd;
    DAT_00fd18 = DAT_00fd18 & 0xefff;
                    /* Start learning: highest normal rise in revs from one ignition event to the
                       next during the run-up, by the revs at the previous event (0xCC7A) and
                       coolant temperature; for cars without Easytronic, this car included. A bigger
                       rise counts as "too rich", 2 of those change the learned factor. Value - 8160
                       = rpm, scaled with air pressure. The learned result changes no fuel in this
                       calibration (weights 0x70198, 0x70199, 0x701A6, 0x701A7 and map 0x73225 are
                       all 0). Reader fuel_start_adapt 0aacec */
    *(undefined2 *)(sVar32 + -2) = DAT_00fe2c;
    DAT_00fe2c = DAT_07001c;
    DAT_00fd1e = DAT_00fd1e & 0xfbff;
                    /* Start learning: lowest normal rise in revs from one ignition event to the
                       next during the run-up, by the revs at the previous event (0xCC7A) and
                       coolant temperature; for cars without Easytronic, this car included. A
                       smaller rise counts as "too lean", 2 of those change the learned factor.
                       Value - 8160 = rpm, scaled with air pressure. The learned result changes no
                       fuel in this calibration (weights 0x70198, 0x70199, 0x701A6, 0x701A7 and map
                       0x73225 are all 0). Reader fuel_start_adapt 0aacec */
    *(undefined2 *)(sVar32 + -2) = *(undefined2 *)((uint3)(param_2 & 0x3fff) + 0x70000);
    *(undefined2 *)(sVar32 + -4) = DAT_00fe2c;
    DAT_00fd1e = DAT_00fd1e & 0xfbff;
                    /* Start learning: highest normal rise in revs from one ignition event to the
                       next during the run-up, by the revs at the previous event (0xCC7A) and
                       coolant temperature; for Easytronic cars (FDC4.7). A bigger rise counts as
                       "too rich", 2 of those change the learned factor. Value - 8160 = rpm, scaled
                       with air pressure. dormant here: the car is manual. The learned result
                       changes no fuel in this calibration (weights 0x70198, 0x70199, 0x701A6,
                       0x701A7 and map 0x73225 are all 0). Reader fuel_start_adapt 0aacec */
    *(undefined2 *)(sVar32 + -6) = DAT_07001c;
    DAT_00fd1e = DAT_00fd1e & 0xfbff;
                    /* Start learning: lowest normal rise in revs from one ignition event to the
                       next during the run-up, by the revs at the previous event (0xCC7A) and
                       coolant temperature; for Easytronic cars (FDC4.7). A smaller rise counts as
                       "too lean", 2 of those change the learned factor. Value - 8160 = rpm, scaled
                       with air pressure. dormant here: the car is manual. The learned result
                       changes no fuel in this calibration (weights 0x70198, 0x70199, 0x701A6,
                       0x701A7 and map 0x73225 are all 0). Reader fuel_start_adapt 0aacec */
    *(undefined2 *)(sVar32 + -8) = DAT_07001c;
    DAT_00fe2c = DAT_07001c;
                    /* Start learning: how much of the learned value is forgotten after filling up
                       (0xC1CD), by the share of new petrol in the tank; 1.0 = all of it. The
                       learned result changes no fuel in this calibration (weights 0x70198, 0x70199,
                       0x701A6, 0x701A7 and map 0x73225 are all 0). Reader fuel_start_adapt 0aacec
                       (0aad2c) */
                    /* Estimated temperature of the cam valve coils from oil temperature (rows) and
                       coolant temperature (columns), raw - 40 degC (the coolant scale itself is
                       X*0.75-48). It picks the hold drive level (0x7C95C) and the learning bin, and
                       gates the wiring check (0ab450 -> 0xC1E1) */
    ADDRSEL4 = CONCAT11(ADDRSEL4._1_1_,(char)ADDRSEL4 + (byte)DAT_07001c);
    DAT_00fd1e = DAT_00fd1e & 0xf3fd;
                    /* crank air fraction vs rpm x coolant, FDC4.7 (auto/Easytronic) (throttle, not
                       fuel) */
    DAT_00fd2e = DAT_00fd2e & 0xdfff;
    DAT_00fd00 = DAT_00fd00 & 0xfffd | 2;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xba:
    _P0L = _P0L ^ 6;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xbb:
    DPP0 = CONCAT11(DPP0._1_1_,(byte)DPP0 + (char)c_flt_rec_p0565_25ee);
    halt_baddata();
  case 0xbc:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xbd:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xbe:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xbf:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xc3:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xc4:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xc5:
  case 199:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xc6:
  case 0xf0:
    v_diag_ign_flags = v_diag_ign_flags & 0xbfff;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xc9:
    goto switchD_09f8e2_caseD_c9;
  case 0xca:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xcb:
    do {
      param_1 = (unaff_r6 & 0xff) + 0xcd74;
      bVar2 = *(char *)((uint3)(param_1 & 0x3fff) + 0x70000) == '\0';
switchD_09f8e2_caseD_fb:
      if (bVar2) {
        DAT_00f900 = 0x31;
        DAT_00f902 = (char)unaff_r6;
        in_r4 = can_api_request(0xf900);
      }
      else {
        *(char *)((uint3)(param_1 & 0x3fff) + 0x70000) =
             *(char *)((uint3)(param_1 & 0x3fff) + 0x70000) + -1;
      }
      bVar22 = (char)unaff_r6 + 1;
      unaff_r6 = (ushort)bVar22;
    } while (bVar22 < 2);
    return in_r4;
  case 0xcc:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xcd:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xce:
    goto switchD_09f8e2_caseD_ce;
  case 0xcf:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xd0:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xd1:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xd2:
    do {
    } while( true );
  case 0xd3:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xd4:
    uVar26 = knk_isr_cc12_window();
    return uVar26;
  case 0xd5:
    do {
      if (0x2d < (short)T1 - param_1) break;
    } while ((ADCON & 0x100) != 0);
    DAT_00f9ca = ADDAT;
    (&v_adc_mux)[v_adc_mux_idx] = ADDAT & 0x3ff;
    ADDAT = 0;
    DAT_00fcea = 0xf9ac;
    DAT_00fce8 = 0xfea0;
    PECC2 = 0x2ff;
    ADCIC = 0x7a;
    ADEIC = 0x77;
    return in_r4;
  case 0xd6:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xd7:
    goto switchD_09f8e2_caseD_d7;
  case 0xd8:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xd9:
    if (param_2 != 0x20) goto switchD_09f8e2_caseD_e9;
    bVar22 = *(byte *)((uint3)(param_1 & 0x3fff) + 0x70000);
    in_r1 = (undefined1 *)(ushort)bVar22;
    if (bVar22 == 0x22) {
      if (*(char *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) == 'n') {
        DAT_00fb72 = 0;
        DAT_00fd92 = DAT_00fd92 & 0xfdff;
        return in_r4;
      }
      if (*(char *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) == 'p') {
        DAT_00fd92 = DAT_00fd92 & 0xfdff;
        DAT_00fb72 = 0x30;
        return in_r4;
      }
      goto LAB_09c19c;
    }
    bVar2 = bVar22 == 0x15;
switchD_09f8e2_caseD_c9:
    if ((bVar2) || ((char)in_r1 == '\x14')) {
      uVar26 = sys_call_far_r4r5();
      return uVar26;
    }
    bVar2 = (char)in_r1 == '0';
code_r0x09c10c:
    if ((bVar2) && (*(char *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) == -0x74)) {
      ccp_crm_build();
      uVar26 = can2_drv_api(0xfb60);
      return uVar26;
    }
LAB_09c19c:
    DAT_00cc54 = DAT_00cc54 + '\x01';
    return in_r4;
  case 0xda:
    T6 = T6 & DAT_073443;
    PECC4 = 0x74c7;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xdb:
    in_r4 = sys_pwr_hook_stopped_cyclic();
  case 0xeb:
    if ((v_pwr_flags & 0x800) == 0) {
      crk_capture_stop();
      inj_hw_off();
      ign_hw_off();
      in_r4 = sys_pwr_hook_stop_kl15off();
switchD_09f8e2_caseD_a3:
      v_crk_sync_state = 4;
    }
    else if (v_sys_mode == 0) {
      if ((v_crk_flags & 8) == 0) {
        if ((v_crk_flags & 0x10) != 0) {
          in_r4 = sys_pwr_hook_first_tooth();
          if ((v_crk_flags & 0x20) == 0) {
            v_crk_sync_state = 1;
          }
          else {
            in_r4 = sys_pwr_hook_synced();
            v_crk_sync_state = 2;
          }
        }
      }
      else {
        crk_capture_stop();
        inj_hw_off();
        ign_hw_off();
        sys_pwr_hook_resync0();
        inj_hw_init();
        ign_hw_init();
        in_r4 = crk_capture_init();
      }
    }
    else {
      crk_capture_stop();
      inj_hw_off();
      ign_hw_off();
      sys_pwr_hook_0to5();
      sys_trapvec_68();
      in_r4 = sys_trapvec_69();
      v_crk_sync_state = 5;
    }
    v_sys_flags = v_sys_flags & 0xff7f;
    return in_r4;
  case 0xdc:
    *(ushort *)((uint3)((ushort)(in_r1 + -2) & 0x3fff) + 0x70000) = unaff_r9;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xdd:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xde:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xdf:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xe1:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xe2:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xe3:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xe4:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xe5:
  case 0xf5:
    __atomic(3);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  case 0xe6:
    uVar26 = DPP0 ^ _DAT_070009;
    DPP0._0_1_ = (byte)uVar26;
    DPP0._1_1_ = (undefined1)(uVar26 >> 8);
    DPP0 = CONCAT11(DPP0._1_1_,(byte)DPP0 + 'g');
    DP6 = DP6 & 0xdfff;
    WDTCON = WDTCON & 0xff7f;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xe8:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xe9:
switchD_09f8e2_caseD_e9:
    if ((param_2 == 0x30) && (*(char *)((uint3)(param_1 & 0x3fff) + 0x70000) == '\"')) {
      if (*(char *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) == 'n') {
        DAT_00fb72 = 0;
        return in_r4;
      }
      if (*(char *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) == 'o') {
        DAT_00fd92 = DAT_00fd92 | 0x200;
        uVar26 = can2_buf_reset();
        DAT_00fb72 = 0x20;
        return uVar26;
      }
    }
    goto LAB_09c19c;
  case 0xea:
    cVar21 = (byte)DPP0 - DAT_07001c._1_1_;
    DPP0 = CONCAT11(DPP0._1_1_,cVar21);
                    /* 2D u8 (10x4, rpm32 [32..188] x gear [2..5]): manual initial I term <<8 (SA:
                       19..98; WA differs); NOTE NOT Level-3 Q/A (build.py 0x75F22 range overrun) */
    if ((v_cru_flags2 & 1) == 0) {
      DPP0 = CONCAT11(DPP0._1_1_,cVar21 - DAT_07001c._1_1_);
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
m_cru_ramp_tapdn_t:
                    /* 1D u8 (1x5, time_in_state [0,5,12,21,50] *100 ms): tap-/decel ramp time scale
                       (SA: 72,131,181,218,255; WA differs) */
    DAT_07001c = CONCAT11(DAT_07001c._1_1_ ^ (byte)PW1,(byte)DAT_07001c);
    ADDRSEL2 = ADDRSEL2 + 0x1c;
                    /* 1D u16 (1x10, accel+0x8000 [32731..32805]): optional set-speed offset +0x8000
                       (unused since cal 0x704E6=0) (SA: 32730..32806) */
    *(ushort *)((uint3)(in_r4 - 2 & 0x3fff) + 0x70000) = in_r2;
    DAT_00fd00 = DAT_00fd00 | 2;
switchD_09f8e2_caseD_38:
    DAT_00fe0a = (ushort)DAT_07001c._1_1_;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xec:
    DAT_00fd00 = DAT_00fd00 | 2;
    DAT_07001c = CONCAT11(DAT_07001c._1_1_ ^ (byte)DAT_00fe0a,(byte)DAT_07001c);
    unique0x00020900 = ram0x07001f & ADDRSEL4;
    v_drv_misc_flags = v_drv_misc_flags & 0xfffe | v_drv_misc_flags & 1 | v_obd_dc_flags & 1;
    _DAT_07001c = CONCAT21(ram0x07001d & DAT_00fe0a,(byte)DAT_07001c);
    v_mon_flags_1 = v_mon_flags_1 | 0x100;
switchD_09f8e2_caseD_3c:
    uRam00fd0a = uRam00fd0a | 0x20;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xed:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xee:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xef:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xf1:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xf2:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xf3:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xf4:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xf7:
    goto switchD_09f8e2_caseD_f7;
  case 0xf8:
m_mon_ign_eff_blend:
    DAT_00fd00 = DAT_00fd00 | 2;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xf9:
    goto code_r0x09c10c;
  case 0xfa:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xfb:
    goto switchD_09f8e2_caseD_fb;
  case 0xfc:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xfd:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xfe:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xff:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  if ((v_pwr_flags & 1) == 0) {
    puVar14 = (undefined1 *)(T0 - 0x5c);
  }
  else {
    puVar14 = (undefined1 *)(T0 - 0x20);
  }
  if ((short)puVar14 < 0) {
    puVar14 = puVar14 + 0x78;
  }
  uVar26 = (ushort)DAT_070d2e << 4;
  bVar22 = (char)(uVar26 >> 8) + 0x21;
  uVar33 = CONCAT11(bVar22 - (byte)puVar14,(char)uVar26);
  if (bVar22 < (byte)puVar14) {
    uVar33 = uVar26 & 0xff;
  }
  uVar26 = *(short *)(ZEXT23(DAT_00fcfe) + 0xfffe) - *(short *)(ZEXT23(DAT_00fcfe) + 0xfffc);
  if (0x15 < uVar26) {
    v_tooth_period = uVar26;
  }
  if ((ushort)((uint)uVar33 * (uint)v_tooth_period >> 0x10) < 0x100) {
    puVar14 = (undefined1 *)CONCAT11(MDH,DAT_00fe0f);
  }
  else {
    puVar14 = (undefined1 *)0xffff;
  }
  if ((ushort)((uint)v_tooth_period * 0x1e00 >> 0x10) < 0x100) {
    puVar30 = (undefined1 *)CONCAT11(MDH,DAT_00fe0f);
  }
  else {
    puVar30 = (undefined1 *)0xffff;
  }
  if (((v_crk_flags2 & 0x100) != 0) && ((undefined1 *)0x493d < puVar30)) {
    puVar30 = (undefined1 *)0x493e;
  }
  if (v_coil_dwell <= puVar30) {
    puVar30 = v_coil_dwell;
  }
  puVar18 = puVar14;
  if (puVar30 <= puVar14) {
    puVar18 = puVar30;
  }
  CC4 = puVar14 + (CC15 - (short)puVar18);
  v_ign_state = 4;
  if ((DAT_00fd88 & 1) == 0) {
    uVar26 = CCM1 & 0xfff2;
  }
  else {
    uVar26 = CCM1 & 0xfff1;
    DAT_00fd88 = DAT_00fd88 | 0x100;
  }
  CCM1 = uVar26 | 0xf;
  if ((CC4 != T1) && (-1 < (short)CC4 - (short)T1)) {
    return in_r4;
  }
  CC4IC = CC4IC | 0x80;
  uVar26 = ign_isr_epilogue();
  return uVar26;
}


/* ---- disassembly ----
090000  caseD_b6: bset r15.0xf
090002  bset r15.0xf
090004  bset r15.0xf
090006  bset r15.0xf
090008  caseD_b5: bset r15.0xf
09000a  bset r15.0xf
09000c  bset r15.0xf
09000e  caseD_f7: bset r15.0xf
090010  prog_crc_record: and r12,r1
090012  LAB_090012: add 0xfe00,#0x210
090016  LAB_090016: addb RL0,#0x0
090022  bfldl 0xfd00,#0x0,#0x0
090026  mul r0,r0
090028  LAB_090028: jmpr cc_ULE,0x090028
09002a  mul r0,r0
09002c  add r0,r0
09002e  rol r0,r0
090030  bset r15.0xf
090032  rol r0,r0
090034  add r0,r0
090036  jmpr cc_UC,0x090038
090038  LAB_090038: jmpr cc_UC,0x090038
0900c6  bset r15.0xf
0900c8  bset r15.0xf
0900ca  bset r15.0xf
0900cc  bset r15.0xf
0900ce  bset r15.0xf
0900d0  bset r15.0xf
0900d2  bset r15.0xf
0900d4  bset r15.0xf
0900d6  bset r15.0xf
0900d8  bset r15.0xf
0900da  bset r15.0xf
0900dc  bset r15.0xf
0900de  bset r15.0xf
0900e0  bset r15.0xf
0900e2  bset r15.0xf
0900e4  bset r15.0xf
0900e6  bset r15.0xf
090100  caseD_60: bset r15.0xf
090102  bset r15.0xf
090104  caseD_e7: bset r15.0xf
090106  bset r15.0xf
090108  bset r15.0xf
09010a  bset r15.0xf
09010c  bset r15.0xf
09010e  bset r15.0xf
090110  LAB_090110: bset r15.0xf
090112  bset 0xfda6.0xf
090114  caseD_28: cmpb RL2,[r1+]
090116  xor 0x3743,0xfe8a
09011a  subcb 0xff20,0xfe40
09011e  bset 0xfd00.0xf
090120  add r0,r3
090122  add r0,r0
090124  add r8,r2
090126  subb 0xfe00,0x0
09012a  add r15,r15
09012c  bset r15.0xf
09012e  bset r15.0xf
090130  bset r15.0xf
090132  bset r15.0xf
090134  bset r15.0xf
090136  bset r15.0xf
090138  bset 0xfd64.0xf
09013a  subc r2,r14
09013c  subc r3,r5
09013e  bclr 0xfd64.0x2
090140  caseD_ce: subc r3,r0
090142  subc r2,#0x0
090144  sub r15,r15
090146  bset r15.0xf
090148  bset r15.0xf
09014a  bset r15.0xf
09014c  bset r15.0xf
09014e  bset r15.0xf
090150  bset r15.0xf
090152  bset r15.0xf
090154  bset r15.0xf
090156  bset r15.0xf
090158  bset r15.0xf
09015a  bset r15.0xf
09015c  bset r15.0xf
09015e  bset r15.0xf
090160  bset r15.0xf
090162  bset r15.0xf
090164  bset r15.0xf
090166  bset r15.0xf
0901c2  caseD_d7: bset r15.0xf
0901c4  bset r15.0xf
0901c6  bset r15.0xf
0901c8  bset r15.0xf
0901ca  bset r15.0xf
0901cc  bset r15.0xf
0901ce  bset r15.0xf
0901d0  bset r15.0xf
0901d2  bset r15.0xf
0901d4  bset r15.0xf
0901d6  bset r15.0xf
0901d8  caseD_18: bset r15.0xf
0901da  bset r15.0xf
0901dc  bset r15.0xf
0901de  bset r15.0xf
090200  LAB_090200: add r3,r10
090202  LAB_090202: addb 0xfe00,#0xde
090206  LAB_090206: addb 0xfe00,#0xee
09020a  LAB_09020a: addb 0xfe00,#0xbc
09020e  LAB_09020e: addb 0xfe00,#0xfa
090212  xor r8,r0
090214  LAB_090214: jmps 0x090214
090280  caseD_d4: jmps 0x0a1e7e
0902b6  caseD_1a: jmps 0xdd09fa
0902f0  caseD_b2: jmps 0x09cb2c
090302  caseD_62: add 0xfe3c,0x9fa
090306  add 0x9fa,0xfe06
09030e  mov [r2],[r0+]
090310  jmps 0x09de58
0903b4  caseD_1c: jmps 0x0a1668
0903c0  caseD_d2: jmps 0x0903c0
09040e  caseD_1e: rol r0,r4
090410  prog_entry_table: shr r7,r9
090412  addb RL0,#0x0
090414  addc r15,r10
090416  jmpr cc_UC,0x090418
090418  LAB_090418: cmpi1 r10,0xd
090440  caseD_e6: xor 0xfe00,0x9
090444  and r0,#0x0
090446  addb RL0,#0x0
090448  bset r15.0xf
09044a  bset r15.0xf
09044c  bset r15.0xf
09044e  bset r15.0xf
090450  bset r15.0xf
090452  bset r15.0xf
090454  bset r15.0xf
090456  bset r15.0xf
090458  bset r15.0xf
09045a  bset r15.0xf
09045c  add r0,r0
09045e  addb 0xfe00,#0x4c
090462  addb 0xfe00,#0xc
090466  LAB_090466: addb 0xfe00,#0x10
09046a  addb 0xfe00,#0xff
09046e  bset r15.0xf
090470  bset r15.0xf
090472  bset r15.0xf
090474  bset r15.0xf
090476  bset r15.0xf
090478  bset r15.0xf
09047a  bset r15.0xf
09047c  bset r15.0xf
09047e  bset r15.0xf
090480  bset r15.0xf
090482  bset r15.0xf
090484  bset r15.0xf
090486  bset r15.0xf
090488  bset r15.0xf
09048a  bset r15.0xf
09048c  bset r15.0xf
09048e  bset r15.0xf
090500  caseD_b7: addcb RL2,RL7
090502  addcb 0xfebc,0xe5ba
090516  caseD_20: jmpr cc_UGT,0x09053c
090518  addb RL7,#0x4
09051a  movb [r6],RL7
09051c  movb RH5,[r9+#0x1902]
0905f2  caseD_22: andb 0xfec6,0x5a45
0905f6  addb RH2,RL6
090600  add 0xfe2e,0x85ff
090604  addb RL0,RL0
090606  add r0,#0x0
090608  add 0xfe00,#0x8056
09060c  add 0xfe00,#0xc1a7
090610  addb RL0,RL0
090612  add r12,r3
090614  add 0x0,0xfe00
090618  add r0,#0x0
09061a  bclr 0xff00.0x4
09061c  add r0,#0x0
09061e  add r8,r6
090620  add 0xfe00,0x0
090624  add r0,r0
090626  t_ccp_write_windows: cmp r12,r15
090628  add r0,r0
09062a  cmpb 0xff9e,0x0
09062e  addb 0xfe00,0x0
090632  addb 0xfe00,#0xf
090636  addb 0xfe00,#0x3
09063a  add r0,r0
09063c  addb 0xfe00,#0xef
090640  addb 0xfe00,#0x1
090644  t_ccp_read_windows: subc 0xff9e,0x0
090648  xorb 0x0,0xff9e
09064c  add r0,r0
09064e  add r12,r0
090650  add r0,r0
090652  bset 0xffae.0xf
090654  add r0,r0
090656  addb 0xfe00,0xe000
09065a  add r0,r0
09065c  bset 0xffce.0xf
09065e  add r0,r0
090660  addb 0xfe00,0xf600
090664  add r0,r0
090666  bset r13.0xf
090668  add r0,r0
09066a  addb 0xfe00,0x0
09066e  add 0x3fff,0xfe00
090672  add 0x3,0xfe00
090676  add r0,r0
090678  addb 0xfe00,#0xef
09067c  addb 0xfe00,#0x3
090680  t_ccp_crc16: add r0,r0
090682  subb RH0,RL0
090684  cmp 0xfe40,0x3063
0906c0  caseD_da: and 0xfe48,0x3443
0906c4  sub r0,r4
0906c6  addb RH0,RL2
0906c8  mov 0xfec8,#0x74c7
090738  caseD_2c: orb RH4,[r3]
09073a  xor r8,[r3]
090780  caseD_dc: mov [-r1],r9
090782  movb RL4,[r1]
090814  caseD_4f: add 0xfef0,#0x6827
090818  movbz r8,RH0
09081a  movb RL4,#0x0
09082a  caseD_3e: mov [r9+],[r11]
09082c  callr 0x090784
0909d0  caseD_30: bset 0xfd00.0x1
0909d2  m_mon_idle_err_f_k: movb [r6+#0x1f],RL1
0909d6  jmpr cc_NE,0x090a24
0909d8  bset 0xfd00.0x1
0909da  m_mon_tq_from_load: addc 0xfe52,#0x1f
0909de  andb 0xfe4c,#0x1f
0909e2  bclr 0xfd4c.0x6
0909e4  bset 0xfd00.0x1
0909e6  m_mon_ign_opt: shl r8,#0x2
0909e8  bset 0xfd00.0x1
0909ea  xorb 0x1f,0xfe4c
0909ee  LAB_0909ee: bclr 0xfd4c.0x5
0909f0  bset 0xfd00.0x1
0909f2  m_mon_ign_eff_a: movb RL1,RL3
0909f4  bset 0xfd00.0x1
0909f6  cmpi1 r6,#0x2
0909f8  bset 0xfd00.0x1
0909fa  m_mon_ign_eff_b: movb [r2],[r6+]
0909fc  LAB_0909fc: bset 0xfd00.0x1
0909fe  LAB_0909fe: orb 0xfe4c,#0x1f
090a04  bset 0xfd00.0x1
090a06  jmpr cc_SLE,0x090a7c
090a08  rol r0,#0x0
090a0a  m_mon_idle_p_allow: jmpr cc_UGT,0x090a5c
090a0c  bset 0xfd00.0x1
090a0e  bset 0xfd4c.0x8
090a10  bset 0xfd00.0x1
090a12  m_mon_idle_p_coolant: addcb 0xfe4e,#0x1f
090a16  movb [-r6],RL1
090a24  LAB_090a24: bset 0xfd00.0x1
090a26  m_mon_loss_coolant: movb RL1,RL4
090a28  bset 0xfd00.0x1
090a2a  cmpd1 r6,#0x2
090a2c  bset 0xfd00.0x1
090a2e  m_mon_tq_max_curve: bset 0xfd52.0x0
090a30  bset 0xfd00.0x1
090a32  movbs r6,RL1
090a34  bset 0xfd00.0x1
090a36  m_mon_antistall_ratio: xor 0xfe52,0x1f
090a3a  mov [r2+],[r6]
090a3c  bset 0xfd00.0x1
090a3e  m_mon_ezt_creep_temp: cmp 0xfe52,#0x1f
090a42  movb [r2],[r6]
090a44  bset 0xfd00.0x1
090a5c  LAB_090a5c: bset 0xfd00.0x1
090a5e  prog_cal_ptr_tables: add r0,r0
090a60  m_start_adapt_delay: bclr 0xfd62.0x1
090a62  rol r0,#0x0
090a64  bclr 0xfd18.0xc
090a66  rol r0,#0x0
090a68  m_start_rise_max_man: exts r12, #0x1
090a6a  bset 0xfd00.0x1
090a6c  scxt 0xfe2c,0x1c
090a70  bclr 0xfd1e.0xa
090a72  rol r0,#0x0
090a74  m_start_rise_min_man: mov [r0],[r13+]
090a76  bset 0xfd00.0x1
090a78  scxt 0xfe2c,0x1c
090a7c  LAB_090a7c: bclr 0xfd1e.0xa
090a7e  rol r0,#0x0
090a80  m_start_rise_max_ezt: shl r12,#0x0
090a82  bset 0xfd00.0x1
090a84  scxt 0xfe2c,0x1c
090a88  bclr 0xfd1e.0xa
090a8a  rol r0,#0x0
090a8c  m_start_rise_min_ezt: shl r13,#0x0
090a8e  bset 0xfd00.0x1
090a90  scxt 0xfe2c,0x1c
090a94  bclr 0xfd1e.0xa
090a96  rol r0,#0x0
090a98  m_start_refuel_weight: shl r0,#0x2
090a9a  jmpr cc_NET,0x090a9c
090a9c  LAB_090a9c: bclr 0xfd1e.0xb
090a9e  rol r0,#0x0
090aa0  m_cam_sol_temp: cmpi2 r0,#0x0
090aa2  bclr 0xfd00.0x1
090aa4  addcb 0xfe1e,0x1c
090aa8  bclr 0xfd1e.0x1
090aaa  rol r0,#0x0
090aac  m_crank_air_auto: bclr 0xfd2e.0xd
090aae  bset 0xfd00.0x1
090ab0  addc r0,r10
090ab2  jmpr cc_NET,0x090ab4
090ad0  caseD_32: mov 0x1d,[r4]
090ad4  m_crank_air_baro: bclr 0xfd36.0x0
090ad6  jmpr cc_NET,0x090ad8
090ad8  LAB_090ad8: addc r0,r10
090ada  jmpr cc_NET,0x090adc
090adc  LAB_090adc: ror r10,#0x0
090ade  jmpr cc_NET,0x090ae0
090ae0  m_crank_thr_from_air: or 0xfe32,0x1f
090ae4  addc r0,r10
090ae6  jmpr cc_NET,0x090ae8
090ae8  LAB_090ae8: sub 0xfe14,0x1d
090aec  mov r0,[r10]
090aee  bset 0xfd00.0x1
090b2e  caseD_34: addb RL0,RL0
090b30  LAB_090b30: or r6,[r3]
090b32  LAB_090b32: jmpr cc_UC,0x090b34
090b34  LAB_090b34: add 0xfe00,0x6e72
090b38  jmpr cc_UC,0x090b3a
090b3a  LAB_090b3a: sub r0,r0
090b3c  jb 0xfdde.0x0,0x090b5a
090b40  caseD_fe: subb RL0,RL0
090b42  ashr r15,#0x6
090b44  jmpr cc_UC,0x090b46
090b46  LAB_090b46: cmp r0,r0
090b48  and r7,r0
090b4a  jmpr cc_UC,0x090b4c
090b4c  LAB_090b4c: cmpb RL0,RL0
090b5a  LAB_090b5a: bclr 0xfde4.0x3
090b5c  jmpr cc_UC,0x090b5e
090b5e  LAB_090b5e: cmpi1 r0,#0x0
090b60  and r7,#0x2
090b62  jmpr cc_UC,0x090b64
090b64  LAB_090b64: cmpd1 r0,#0x0
090c14  and r0,r9
090c16  cmpd2 r4,#0x0
090c18  xor r0,#0x2
090c1a  ror r0,r1
090c1c  bset 0xfd00.0x0
090c1e  bset 0xfd00.0x0
090c20  bset 0xfd00.0x0
090c22  LAB_090c22: addc r0,r1
090cc0  caseD_ea: jmpr cc_NET,0x090cc2
090cc2  LAB_090cc2: subcb 0xfe00,0x1d
090cc6  m_cru_i_init_man: jb 0xfd3e.0x0,0x090d04
090cca  sub r0,#0x0
090ccc  jmpr cc_NET,0x090cce
090cce  LAB_090cce: subcb 0xfe00,0x1d
090cf0  caseD_3a: jmpr cc_NET,0x090cf2
090cf2  LAB_090cf2: sub r1,r3
090cf4  rol r0,#0x0
090cf6  m_cru_ramp_resume_t: add r3,r2
090cf8  jmpr cc_NET,0x090cfa
090cfa  LAB_090cfa: addc 0xfe1a,#0x1c
090cfe  m_cru_ramp_tapup_t: addc r1,r2
090d00  jmpr cc_NET,0x090d02
090d04  LAB_090d04: rol r0,#0x0
090d06  m_cru_ramp_tapdn_t: xorb 0x1d,0xfe32
090d0a  addc 0xfe1a,#0x1c
090d0e  m_cru_set_offset: mov [-r4],r2
090d10  bset 0xfd00.0x1
090d12  caseD_38: movbz 0xfe0a,0x1d
090f4c  caseD_54: rol r0,r0
090f4e  add r0,r0
09100e  caseD_43: addb 0xfe00,0x2c06
0910ee  caseD_46: add 0xfe00,0x2846
0911ec  caseD_48: mul r0,r0
0911ee  add r0,r0
0911f0  or 0xfe5e,#0x79cc
0911f4  mul r0,r0
0911f6  add r0,r0
0911f8  addc 0xfe60,#0x79cc
0911fc  mul r0,r0
0911fe  add r0,r0
091200  bclr 0xfd52.0x0
09120c  caseD_37: mul r0,r0
09120e  add r0,r0
091210  bclr 0xfd5e.0x4
091246  caseD_4a: add r0,r0
091248  add r7,r8
09124a  addb RL0,RL1
09124c  addb 0xfef8,0x504
091250  add 0xfe0e,#0x908
091254  bfldl 0xfd16,#0xd,#0xc
091258  bclr 0xfd1e.0x0
09125a  addcb RH0,RL1
09125c  addcb 0xfe28,0x1615
091260  addcb 0xfe30,#0x19
091264  mulu r1,r12
091266  jmpr cc_NET,0x0912a4
091268  bset 0xfd40.0x1
09126a  subb RL1,RL1
09126c  subb 0xfe48,0x2625
091270  subb 0xfe50,#0x29
091274  prior r2,r12
091276  jmpr cc_EQ,0x0912d4
091278  bset 0xfd60.0x2
09127a  subc 0xfe66,0x3534
09127e  orb RH3,[r2]
0912a4  LAB_0912a4: shl r13,#0x5
0912a6  bclr 0xfdbe.0x5
0912a8  and r6,r1
0912aa  and 0xfec6,0x6564
0912ae  and 0xfed0,#0x6a69
0912d4  LAB_0912d4: and 0xfe26,0x1c
0912d8  t_did_table: addc r1,r0
0912da  add r0,r0
0912dc  sub 0x0,0xfe7a
0912e0  add r0,r0
0912e2  add r0,r0
0912e4  addcb RL0,RH0
0912e6  add r0,r0
09134e  caseD_4c: add r0,r0
091350  orb 0xfe10,0x0
091354  bclr 0xfd00.0x4
091356  sub 0x0,0xfe00
09135a  add r0,r0
09135c  or 0x0,0xfe10
091360  add r0,r0
091362  rol r0,#0x0
091364  add r0,r0
091366  add r0,r0
091368  orb 0x0,0xfe14
09136c  jb 0xfd00.0x0,0x0913a8
091370  add r0,r0
091372  add r0,r0
091374  or 0xfe10,#0x0
091378  bset 0xfd02.0x1
09137a  sub 0x0,0xfe00
09137e  add r0,r0
0913a8  LAB_0913a8: add 0xfe7a,#0x0
0913ac  add r0,r0
0913ae  add r0,r0
091406  caseD_27: addb RL0,RL0
091408  caseD_50: add r0,r0
09140a  add r0,r0
09140c  bmovn 0xfd18.0x0,0xff70.0x0
091410  cmpd2 r1,#0x0
091412  add r0,r0
091414  addcb 0x0,0xfe7a
091418  add r0,r0
09141a  add r0,r0
09141c  caseD_91: movb [r2],RL0
09141e  add r0,r0
091420  jbc 0xfd0e.0x0,0x09142a
091424  add r0,r0
091426  add r0,r0
09142a  caseD_4e: add r0,r0
09142c  xor r0,r0
09142e  rol r0,#0x0
091430  add r0,r0
091432  add r0,r0
091434  movbz 0xfe18,0x0
091438  calls 0x3f0000
09143c  add r0,r0
09143e  add r0,r0
0914b8  caseD_52: add r0,r0
0914ba  bset r15.0xf
0914bc  add r0,r0
0914be  addb 0xfe0a,#0x0
0914c2  addb 0xfe00,#0xff
0914c6  addb 0xfe00,#0x6
0914ca  add r0,r0
0914cc  addb RL0,#0x0
0914ce  bset r15.0xf
0914d0  bclr 0xfd00.0x0
0914d2  add 0xfe0e,#0x0
0914d6  add 0x3fff,0xfe00
0914da  add 0x807,0xfe00
0914de  add r0,r0
0914e0  add r0,r0
0914e2  bset r15.0xf
0914e4  bset r15.0xf
0914e6  add r15,r15
0914e8  LAB_0914e8: addc r0,r0
0914ea  addc r1,r4
0914ec  addb RL0,RL0
0914ee  add r0,r0
0914f0  add r0,r0
0914f2  sub 0x0,0xfe7a
0914f6  add r0,r0
0914f8  add r0,r0
0914fa  addcb RL0,RL0
0914fc  addb RH0,RL1
0914fe  addb RL0,RL0
091500  add r0,r0
091502  add r0,r0
09153e  caseD_56: add r0,r0
091540  add r0,r0
091542  andb 0xfe00,0x222e
091546  addb RL0,RL0
091548  bfldh 0xff06,#0x0,#0xb
09154c  add r0,r0
09154e  add r0,r0
091550  add r0,r0
091552  add r0,r0
091554  cmpi2 r0,#0x0
091556  addcb RH0,RH0
091558  addb RL0,RL0
09155a  add r0,r0
09155c  add r0,r0
091566  caseD_58: mov r0,[r0+]
091568  bfldl 0xfd42,#0x0,#0x1
09156c  subc r8,r7
09156e  mul r0,r0
091570  LAB_091570: prior r0,r1
091572  sub 0x0,0xfe00
091576  add r0,r0
091578  movb RL0,[r0+]
09157a  add 0x1,0xfe42
09157e  subc r8,r7
091580  mul r0,r0
091582  subcb 0x24,0xfe02
091586  add r0,r0
091588  add r0,r0
09158a  cmpd1 r0,#0x0
09158c  addb RH0,RH0
09158e  bset 0xfd00.0xf
091590  add r0,r0
091592  caseD_5c: add r0,r0
0915a8  caseD_5e: add r0,r0
0915aa  add r0,r0
0915ac  add r0,r0
0915e0  caseD_68: add r0,r0
0915e2  add r0,r0
0915e4  bset 0xfd00.0xf
0915e6  add r0,r0
0915e8  add r0,r0
0915ea  add r0,r0
0915ec  add r0,r0
0915ee  add r0,r0
0915f0  add r0,r0
0915f2  add r0,r0
0915f4  add r0,r0
0915f6  caseD_6a: addb RL0,RH3
0915f8  LAB_0915f8: addb 0x1906,0xfe32
0915fc  bset 0xffc2.0xf
0915fe  cmp r1,r9
091600  bfldl 0xfd32,#0xe1,#0xff
091604  caseD_1f: bset 0xffc2.0xf
091606  LAB_091606: add 0xfe0e,0x1907
09160a  add r1,[r1]
09160c  caseD_6c: bclr 0xfd32.0x3
09160e  bset 0xfd32.0x3
091610  bset 0xffc2.0xf
091612  addcb 0x2021,0xfe32
091616  LAB_091616: addb 0xfe0e,0x190b
09161a  addcb 0x1913,0xfe32
09161e  addc 0x193a,0xfe32
091746  caseD_70: subcb 0x2266,0xfe04
09174a  andb 0xfe44,#0xff
09174e  bset 0xffc2.0xf
091750  bset 0xffc2.0xf
091752  bset 0xffc2.0xf
091754  bset 0xffc2.0xf
091756  subc 0xfe0e,#0x7200
09175a  LAB_09175a: addb RH3,RL1
09175c  add 0xfee4,0x7203
091760  add r7,#0x2
091762  addb RH3,#0x2
091764  bset 0xffc2.0xf
091766  LAB_091766: subcb 0xfe0e,#0x6
09176a  addb 0xfee4,#0x4
09176e  addb 0x7303,0xfee4
091772  bset 0xffc2.0xf
091774  bset 0xffc2.0xf
091776  subc r0,#0x1
091778  sub r15,r1
09177a  bset 0xffc2.0xf
09177c  bset 0xffc2.0xf
09177e  bset 0xffc2.0xf
091780  bset 0xffc2.0xf
091782  bset 0xffc2.0xf
091784  bset 0xffc2.0xf
091786  bset 0xfd00.0xf
091788  bset 0xffc2.0xf
09178a  bset 0xffc2.0xf
09178c  bset 0xffc2.0xf
09178e  bset 0xffc2.0xf
091790  bset 0xffc2.0xf
091792  LAB_091792: bset 0xffc2.0xf
091794  bset 0xffc2.0xf
091796  LAB_091796: add r15,r15
091798  caseD_72: bset r15.0xf
09179a  LAB_09179a: add r15,0x908a
09179e  LAB_09179e: mul r0,r0
0917a0  LAB_0917a0: addc r0,r2
0917a2  LAB_0917a2: add r0,r7
0917a4  addb 0x90fe,0xfe82
0917a8  mul r0,r0
0917aa  addc r0,r1
0917ac  addb RL0,RH3
0917ae  addb 0x90fe,0xfe82
0917b2  mul r0,r0
0917b4  addc r0,r4
0917b6  add 0xfe0e,0x105
0917ba  bclr 0xff20.0xf
0917bc  mul r0,r0
0917be  addc 0xfe02,0x703
0917c2  addb 0x92b0,0xfe80
0917c6  mul r0,r0
0917c8  addc 0xfe04,0x704
0917cc  addb 0x92b0,0xfe80
0917d0  mul r0,r0
0917d2  addc 0xfe08,0x705
0917d6  addb 0x92b0,0xfe80
0917da  mul r0,r0
0917dc  addc 0xfe10,0x706
0917e0  addb 0x92b0,0xfe80
0917e4  mul r0,r0
0917e6  addcb 0xfe20,0x707
0917ea  addb 0x90fe,0xfe02
0917ee  mul r0,r0
0917f0  addc 0x708,0xfe02
0917f4  addb 0x9160,0xfe02
0917f8  mul r0,r0
0917fa  addc 0x709,0xfe04
0917fe  addb 0x9160,0xfe02
091802  mul r0,r0
091804  addcb 0x70a,0xfe04
091808  addb 0x90fe,0xfe02
09180c  mul r0,r0
09180e  addcb 0x70b,0xfe10
091812  addb 0x91c6,0xfe02
091816  mul r0,r0
091818  addc 0xfe20,#0x70c
09181c  addb 0x90fe,0xfe82
091820  mul r0,r0
091822  addcb 0xfe00,#0xd
091826  addb 0x90fe,0xfe82
09182a  mul r0,r0
09182c  addc r0,#0x1
09182e  bclr 0xfd0e.0x0
091830  addb 0x93d0,0xfe80
091834  mul r0,r0
091836  sub r0,r0
091838  caseD_74: add r0,r7
09183a  addb 0x949e,0xfe82
09183e  mul r0,r0
091840  subb RL0,RH0
091842  addb RL0,RH3
091844  add 0x9570,0xfe02
091848  mul r0,r0
09184a  subb RL0,RL1
09184c  add 0xfe0e,0x104
091850  or r9,r5
091852  mul r0,r0
091854  subb RL0,RL2
091856  addb 0xfe0e,0x104
09185a  or r9,r5
09185c  mul r0,r0
09185e  subb RL1,RL0
091860  add 0x4009,0xfe0e
091888  caseD_76: add r0,#0x7
09188a  add 0x949e,0xfe08
09188e  mul r0,r0
091890  sub 0xfe10,0x709
091894  add 0x949e,0xfe08
091898  mul r0,r0
09189a  subb 0xfe00,0x70a
09189e  add 0x951c,r15
0918a2  mul r0,r0
0918a4  LAB_0918a4: subb 0xfe02,0x70a
0918a8  add 0x951c,r15
0918ac  mul r0,r0
0918ae  subb 0xfe04,0x70a
0918b2  add 0x951c,r15
0918b6  mul r0,r0
0918b8  subb 0xfe06,0x70a
0918bc  add 0x951c,r15
0918c0  mul r0,r0
0918c2  subb 0xfe08,0x70a
0918c6  add 0x951c,r15
0918ca  mul r0,r0
0918cc  sub 0xfe20,#0x70f
0918d0  addb 0x949e,0xfe88
0918d4  mul r0,r0
0918d6  sub r0,#0x1
0918d8  addc r0,r7
0918da  add 0xfe80,#0x93d0
0918de  mul r0,r0
0918e0  subc r0,r1
0918e2  add r0,r7
0918e4  addb 0x963c,0xfe08
0918e8  caseD_78: mul r0,r0
0918ea  subcb RL0,RH0
0918ec  add r0,r7
0918ee  addb 0x966c,0xfe02
0918f2  mul r0,r0
0918f4  subc 0xfe02,0x700
0918f8  addb 0x96d8,0xfe02
0918fc  LAB_0918fc: mul r0,r0
0918fe  subcb 0xfe02,0x700
091902  addb 0x975a,0xfe08
091906  mul r0,r0
091908  subcb 0x700,0xfe02
09190c  addb 0x9766,0xfe08
091910  mul r0,r0
091912  bmovn 0xfd00.0x7,0xfd02.0x0
091916  add 0x9792,0xfe02
09191a  mul r0,r0
09191c  ror r1,#0x0
09191e  add r0,r7
091920  addb RH7,#0xb6
091924  mul r0,r0
091926  jmpr cc_NE,0x09192a
091928  add r0,r7
09192a  LAB_09192a: add 0x9862,r15
09192e  mul r0,r0
091930  cmp r0,r1
091932  add r0,r7
091934  caseD_7a: add 0x98a4,0xfe02
091938  mul r0,r0
09193a  cmpb RL0,RH0
09193c  LAB_09193c: add r0,r7
09193e  add 0x98fc,0xfe02
091942  mul r0,r0
091944  and r15,r15
091946  add r15,r15
091948  addb 0xfe02,#0x6
09194c  mul r0,r0
09194e  andb 0xff00,RH7
091952  add 0xfe02,0x993c
091956  mul r0,r0
091958  bclr r15.0x6
09195a  add r15,r15
09195c  addb 0xfe02,#0x48
091960  mul r0,r0
091962  bset r15.0x6
091964  add r15,r15
091966  addb 0xfe02,#0x82
09196a  mul r0,r0
09196c  bset r15.0x7
09196e  add r15,r15
091970  addb 0xfe02,#0xbc
091974  mul r0,r0
091976  cmpi1 r15,#0xf
091978  add r15,r15
09197a  add 0xfe02,0x99f6
09197e  mul r0,r0
091980  bxor r15.0xf,r15.0xf
091984  add 0xfe02,0x9a06
091988  mul r0,r0
09198a  divlu r15
09198c  bset r15.0xf
09198e  addb 0xfe02,0x9a10
091992  mul r0,r0
091994  caseD_7c: cmpd1 r1,#0x0
091996  add r15,r15
091998  addb 0xfe02,0x92b0
09199c  mul r0,r0
09199e  cmpd1 r2,#0x0
0919a0  add r15,r15
0919a2  addb 0xfe02,0x92b0
0919a6  mul r0,r0
0919a8  cmpd1 r4,#0x0
0919aa  add r15,r15
0919ac  addb 0xfe02,0x92b0
0919b0  mul r0,r0
0919b2  cmpd1 r8,#0x0
0919b4  add r15,r15
0919b6  addb 0xfe02,0x92b0
0919ba  mul r0,r0
0919bc  negb RL0
0919be  add r15,r15
0919c0  addb RH7,0x9a3c
0919c4  mul r0,r0
0919dc  caseD_7e: bfldl 0xfd00,#0x55,#0x4
0919e0  addb 0xfe00,#0x30
0919e4  bfldl 0xfd00,#0xaa,#0x1a
0919e8  addb 0xfe00,#0xfe
0919ec  bfldl 0xfd00,#0x55,#0x10
0919f0  addb 0xfe00,#0xf4
0919f4  mul r0,r0
0919f6  LAB_0919f6: addc 0xfeaa,0x7
091a34  caseD_80: bfldl 0xfd00,#0x55,#0x3e
091a38  addb 0xfe00,#0x78
091a3c  LAB_091a3c: bfldl 0xfd00,#0x55,#0xa2
091a40  addb 0xfe00,#0x3a
091a44  mul r0,r0
091a56  caseD_82: jbc 0xfdaa.0x0,0x091a68
091a5a  bclr 0xffbc.0x9
091a5c  bfldl 0xfd00,#0x55,#0xae
091a60  addb 0xfe00,#0xc8
091a64  bfldl 0xfd00,#0x55,#0x1
091a68  LAB_091a68: addb 0xfe00,#0xaa
091a6c  bfldl 0xfd00,#0x55,#0x2
091a70  caseD_84: addb 0xfe00,#0x94
091a74  bfldl 0xfd00,#0x55,#0x3
091a78  addb 0xfe00,#0x2
091a7c  bfldl 0xfd00,#0x55,#0x6
091a80  addb 0xfe00,#0xcc
091a84  bfldl 0xfd00,#0x55,#0x7
091a88  addb 0xfe00,#0x5e
091a8c  bfldl 0xfd00,#0x55,#0x8
091a90  addb 0xfe00,#0x26
091a94  caseD_86: bfldl 0xfd00,#0x55,#0x9
091a98  addb 0xfe00,#0xb6
091a9c  bfldl 0xfd00,#0x55,#0x31
091aa0  add 0xfe00,0xd2a4
091aa4  bfldl 0xfd00,#0x55,#0x3d
091aa8  add 0xfe00,0x1a
091aac  m_ign_trans_retard: ashr r2,r13
091aae  jmpr cc_NET,0x091ab0
091ab0  LAB_091ab0: bfldh 0xfd08,#0x0,#0x1d
091ca0  caseD_8a: movb 0xfe12,#0xc9
091ca4  jmpr cc_NET,0x091ca6
091ca6  LAB_091ca6: jmpr cc_NE,0x091cac
091ca8  jmpr cc_NET,0x091caa
091cac  LAB_091cac: jmpr cc_NET,0x091cae
091cae  LAB_091cae: mov [-r1],r0
091cb0  jmpr cc_NET,0x091cb2
091cb2  LAB_091cb2: jmpr cc_C,0x091cb6
091cb4  jmpr cc_NET,0x091cb6
091cb6  m_cam_in_cool_comp: addcb RH0,#0x2
091cb8  jmpr cc_NET,0x091cba
091cba  caseD_8c: cmpb 0xfe04,0x1d
091cbe  m_cam_ex_cool_comp: addcb 0x1d,0xfe24
091cc2  cmpb 0xfe04,0x1d
091cc6  m_cam_seg_div: bset 0xfd22.0x4
091cc8  jmpr cc_NET,0x091cca
091cca  LAB_091cca: cmp r0,#0x2
091ccc  jmpr cc_NET,0x091cce
091cce  m_cam_unstick_dur: subcb RL0,[r0+]
091cd0  jmpr cc_NET,0x091cd2
091cd2  LAB_091cd2: jmpr cc_V,0x091cd8
091cd4  jmpr cc_NET,0x091cd6
091cd6  m_cam_ovr_ramp_step: shr r0,r11
091cd8  LAB_091cd8: jmpr cc_NET,0x091cda
091cda  caseD_8e: addc r0,#0x2
091cdc  jmpr cc_NET,0x091cde
091cde  m_cam_catheat_scale: cmp 0xfe36,#0x1d
091ce2  mov r0,[r6]
091ce4  jmpr cc_NET,0x091ce6
091cf4  caseD_90: jmpr cc_NET,0x091cf6
091cf6  LAB_091cf6: xor 0xfe04,0x1d
091d14  caseD_92: jmpr cc_NET,0x091d16
091d2c  caseD_94: jmpr cc_NET,0x091d2e
091d2e  LAB_091d2e: shr r0,#0x0
091d30  jmpr cc_NET,0x091d32
091d46  caseD_96: shr r0,#0x0
091d48  jmpr cc_NET,0x091d4a
091d60  caseD_98: jmpr cc_NET,0x091d62
091d80  caseD_9a: jmpr cc_NET,0x091d82
091dba  m_knk_tq_grad_thr: movb [r1],RH0
091dbc  jmpr cc_NET,0x091dbe
091dbe  LAB_091dbe: cmpd2 r0,#0x0
091dc0  jmpr cc_NET,0x091dc2
091dc2  m_oil_lvl_delay: xorb 0xfe22,0x1d
091dc6  movbz 0xfe1a,0x1c
092080  caseD_a4: jmpr cc_NET,0x092082
092082  LAB_092082: bclr 0xfd2a.0x5
092084  rol r0,#0x0
092086  shr r1,r5
092088  rol r0,#0x0
09208a  m_cat_dew_thr_front: pop 0xfe10
09208c  bset 0xfd00.0x1
09208e  bclr 0xfd1c.0x4
092090  rol r0,#0x0
092092  andb RL0,RL7
092094  rol r0,#0x0
092096  m_cat_dew_start_mul: jmpr cc_NE,0x0920b0
092098  jmpr cc_NET,0x09209a
09209a  LAB_09209a: cmpb 0xfe1c,#0x1c
09209e  m_exh_temp_base: sub 0x1f,0xfe2e
0920a2  bclr 0xfd1c.0x3
0920a4  rol r0,#0x0
0920a6  subcb 0x1c,0xfe1c
0920aa  m_exh_temp_ign_ret: subc r0,#0x5
0920ac  bclr 0xfd00.0x1
0920ae  sub 0xfe2a,#0x1c
0920b2  m_exh_temp_lam_fac: and r2,r11
0920b4  bclr 0xfd00.0x1
0920b6  cmp 0xfe2a,0x1c
0920ba  m_exh_temp_cylcut_w: xorb 0xfe18,#0x1d
0920be  xorb 0xfe1c,#0x1c
092216  caseD_6d: bclr 0xfd00.0x1
092218  mov [r7],0x1d
09221e  jmpr cc_NET,0x092220
092220  m_ped_man_sport_moving: add r0,r2
092222  bset 0xfd00.0x1
092224  bclr 0xfd0e.0x1
092226  jmpr cc_NET,0x092228
092228  LAB_092228: orb RL0,RL1
09222a  jmpr cc_NET,0x09222c
09222c  m_ped_man_sport_standstill: add r3,r11
09222e  bclr 0xfd00.0x1
092230  cmp r0,r7
092232  jmpr cc_NET,0x092234
092234  LAB_092234: orb RL0,RL1
092236  jmpr cc_NET,0x092238
092238  m_ped_ezt_sport_moving: add r0,r4
09223a  bset 0xfd00.0x1
09223c  bclr 0xfd0e.0x1
09223e  jmpr cc_NET,0x092240
092240  LAB_092240: orb RL0,RL1
092242  jmpr cc_NET,0x092244
092244  m_ped_ezt_sport_standstill: add r3,r13
092246  bclr 0xfd00.0x1
092248  cmp r0,r7
09224a  jmpr cc_NET,0x09224c
09224c  LAB_09224c: orb RL0,RL1
09224e  jmpr cc_NET,0x092250
092250  m_ped_at_sport_moving: add r0,r6
092252  bset 0xfd00.0x1
092254  bclr 0xfd0e.0x1
092256  jmpr cc_NET,0x092258
092258  LAB_092258: orb RL0,RL1
09225a  jmpr cc_NET,0x09225c
09225c  m_ped_at_sport_standstill: add r0,r0
09225e  bset 0xfd00.0x1
092260  cmp r0,r7
092262  jmpr cc_NET,0x092264
092264  LAB_092264: orb RL0,RL1
092266  jmpr cc_NET,0x092268
092268  m_tq_from_air: exts r2, #0x3
09226a  bset 0xfd00.0x1
09236e  caseD_a6: jmpr cc_NET,0x092370
092370  LAB_092370: movbs r2,RL0
092372  jmpr cc_NET,0x092374
092374  m_tipout_z2_man: bor 0xfd3a.0x0,0xfd6a.0x0
0923bc  m_damp_auto_tipout_z2: bfldh 0xfd6a,#0x0,#0x1d
092428  caseD_aa: subc 0xfe1e,0x1c
09242c  m_tq_zone_out_lo: bmov 0xfd3e.0x0,0xfd3e.0x0
092430  subc 0xfe1e,0x1c
092434  m_tq_zone_out_hi: bor 0xfd3e.0x0,0xfd3e.0x0
092438  subc 0xfe1e,0x1c
09243c  m_damp_deadband: bcmp 0xfd3e.0x0,0xfd3e.0x0
092440  subb RL0,[r3+]
092442  rol r0,#0x0
092444  m_tip_rate_factor: bmov 0xfd3a.0x0,0xfd40.0x0
092448  bclr 0xfd2a.0xf
09244a  rol r0,#0x0
09244c  m_tip_gap_factor: bclr 0xfd40.0x3
09244e  jmpr cc_NET,0x092450
092450  LAB_092450: movb [r5+#0x1c],RH0
092454  m_tipin_z1_man_sport: jb 0xfd70.0x0,0x092492
092492  LAB_092492: jmpr cc_NET,0x092494
0924d8  m_ac_switch_reserve_can: bmovn 0xfd3e.0x0,0xfd34.0x0
0924dc  movbs r3,RL0
0924de  jmpr cc_NET,0x0924e0
0924e0  m_antijerk_gain: jmpi cc_EQ,[r11]
0924e2  bclr 0xfd00.0x1
0924e4  bset 0xfd06.0x2
0924e6  jmpr cc_NET,0x0924e8
0924e8  LAB_0924e8: addcb 0xfe06,#0x1d
0924ec  m_antijerk_tq_fac: rol r12,#0x2
0924ee  bclr 0xfd00.0x1
0924f0  bclr 0xfd10.0x3
0924f2  jmpr cc_NET,0x0924f4
0924f4  m_antijerk_gain_sport: ror r12,#0x2
0924f6  bclr 0xfd00.0x1
0924f8  bset 0xfd06.0x2
0924fa  jmpr cc_NET,0x0924fc
0924fc  LAB_0924fc: addcb 0xfe06,#0x1d
092500  m_antijerk_tq_fac_sport: ror r2,r12
092502  bclr 0xfd00.0x1
092504  bclr 0xfd10.0x3
092506  jmpr cc_NET,0x092508
092526  caseD_ae: jmpr cc_NET,0x092528
092528  m_cat_heat_reserve_tq_idle: movbz 0xfe34,0x1f
09252c  bset 0xfd06.0x3
09252e  jmpr cc_NET,0x092530
092530  LAB_092530: or r0,[r0]
092532  jmpr cc_NET,0x092534
092592  caseD_b0: jmpr cc_NET,0x092594
092594  m_cyl_cut_pattern: bclr 0xfd20.0xc
092596  jmpr cc_NET,0x092598
092598  LAB_092598: sub 0xfe10,0x1d
09259c  m_cyl_cut_tcu_tq_thr: bmovn 0xfd3e.0x0,0xfd3e.0x0
0925a0  cmpb RL0,[r3+]
0925a2  rol r0,#0x0
0925a4  m_gear_from_ratio: bset 0xfd1a.0xe
0925a6  jmpr cc_NET,0x0925a8
0925a8  LAB_0925a8: mov [r5],r1
0925aa  rol r0,#0x0
0925ac  m_gear_from_ratio_b: movb 0xfe1a,#0x1d
092624  caseD_ad: rol r0,#0x0
092626  m_inj_angle_run: addb RH1,#0x3
092628  rol r0,#0x0
092a08  caseD_3f: bset r15.0xf
092a0a  bset r15.0xf
092a0c  bset r15.0xf
092a0e  bset r15.0xf
092a10  bset r15.0xf
092a12  bset r15.0xf
092a14  bset r15.0xf
092a16  bset r15.0xf
092a18  bset r15.0xf
092a1a  bset r15.0xf
092a1c  bset r15.0xf
092a1e  bset r15.0xf
092a20  bset r15.0xf
092a22  bset r15.0xf
092a24  bset r15.0xf
092a26  bset r15.0xf
092a28  bset r15.0xf
092a2a  bset r15.0xf
092c1c  bset r15.0xf
092c1e  bset r15.0xf
092c20  bset r15.0xf
092c22  bset r15.0xf
092c24  bset r15.0xf
092c26  bset r15.0xf
092c28  bset r15.0xf
092c2a  bset r15.0xf
092c2c  bset r15.0xf
092c2e  bset r15.0xf
092c30  bset r15.0xf
092c32  bset r15.0xf
092c34  bset r15.0xf
092c36  bset r15.0xf
092c38  bset r15.0xf
092c3a  bset r15.0xf
092c3c  bset r15.0xf
092e0a  caseD_33: addb RL0,#0x0
092e0c  cmp r6,r9
092e0e  mul r0,r0
092e10  jmps 0x13000b
093418  caseD_79: bset r7.0xf
09341a  bset r11.0xf
09341c  bset r13.0xf
09341e  bset r14.0xf
093420  bset r15.0x7
093422  bset r15.0xb
093424  bset r15.0xd
093426  bset r15.0xe
093428  movb 0xfffb,RH7
09342c  LAB_09342c: jmpr cc_ULE,0x09342c
09342e  bclr r15.0xf
093430  LAB_093430: bclr 0xfd22.0xf
093432  bset r15.0xf
093434  bset r15.0xf
093436  bset r15.0xf
093438  bset r15.0xf
09343a  prog_wdm_seeds: cmpi1 r14,#0x3
09343c  bset r15.0xf
09343e  subcb RL1,[r0]
093440  add r8,r0
093442  shl r5,#0x1
09360a  prog_ign_trap_jt: or r14,[r0+]
09360c  ror r11,#0xe
09360e  ror r11,#0xe
093610  jmpi cc_UGT,[r11]
093612  movbs 0xffd6,0xec78
093616  subc r14,r12
093618  or r14,[r0+]
09361a  or r14,[r0+]
09361c  addc r14,[r3]
093806  cmpi1 r5,#0x2
093808  cmpb RL7,RH2
09380a  add r2,r7
093e0e  bset r15.0xf
093e10  bset r15.0xf
093e12  bset r15.0xf
093e14  bset r15.0xf
093e16  bset r15.0xf
093e18  bset r15.0xf
093e1a  bset r15.0xf
093e1c  bset r15.0xf
093e1e  bset r15.0xf
093e20  bset r15.0xf
093e22  bset r15.0xf
093e24  bset r15.0xf
093e26  bset r15.0xf
093e28  bset r15.0xf
093e2a  bset r15.0xf
093e2c  bset r15.0xf
093e2e  bset r15.0xf
09e000  cmpd2 r6,0x51f0
09e004  mov r0,0xf6d6
09e008  jb 0xfdde.0x0,0x09e01c
09e00c  add r1,0xf6cc
09e010  jmpr cc_NC,0x09e016
09e012  mov r1,0xff1e
09e016  LAB_09e016: add r0,0xf6c6
09e01a  jmpr cc_UC,0x09e022
09e01c  LAB_09e01c: jmpr cc_EQ,0x09e034
09e01e  sub r0,0xf6ca
09e022  LAB_09e022: jmpr cc_SGT,0x09e028
09e024  mov r0,#0x0
09e026  jmpr cc_UC,0x09e030
09e028  LAB_09e028: add r1,r0
09e02a  jmpr cc_NC,0x09e030
09e02c  mov r1,0xff1e
09e030  LAB_09e030: mov 0xf6d6,r0
09e034  LAB_09e034: mov r0,0xf6b8
09e038  scxt 0xff0e,#0x0
09e03c  push 0xfe0c
09e03e  push 0xfe0e
09e040  mulu r0,r1
09e042  mov r0,0xfe0c
09e046  cmp r0,#0x1000
09e04a  jmpr cc_C,0x09e052
09e04c  mov r0,0xff1e
09e050  jmpr cc_UC,0x09e05c
09e052  LAB_09e052: mov r1,0xfe0e
09e056  shl r0,#0x4
09e058  shr r1,#0xc
09e05a  or r0,r1
09e05c  LAB_09e05c: add r0,0xf6c0
09e060  jmpr cc_NC,0x09e066
09e062  mov r0,0xff1e
09e066  LAB_09e066: atomic #0x2
09e068  bclr 0xffc0.0x0
09e06a  mov 0xfe80,0xfe52
09e06e  add 0xfe80,r0
09e072  bfldl 0xff52,#0xd,#0xf
09e076  jb r0.0xf,0x09e08e
09e07a  mov r0,0xfe52
09e07e  sub r0,0xfe80
09e082  jb r0.0xf,0x09e08e
09e086  bfldl 0xff52,#0x0,#0xf
09e08a  bset 0xffc0.0x0
09e08c  bset 0xff78.0x7
09e08e  LAB_09e08e: pop 0xfe0e
09e090  pop 0xfe0c
09e092  pop 0xff0e
09e094  jmpr cc_UC,0x09e166
09e166  LAB_09e166: pop 0xfe10
09e168  reti
09e2fc  caseD_9: bset 0xffc0.0x2
09e2fe  movb RH3,#0x12
09e302  jmpr cc_UC,0x09e388
09e388  LAB_09e388: pop 0xfe10
09e38a  reti
09e818  caseD_77: cmpb RL3,#0x6
09e81a  jmpr cc_EQ,0x09e854
09e81c  bfldl 0xff52,#0x0,#0xf
09e820  bset 0xffc0.0x0
09e822  atomic #0x1
09e824  bfldl 0xff78,#0x0,#0x80
09e828  movb RL3,#0x0
09e82a  mov 0xfe80,#0x6b
09e82e  bfldl 0xff52,#0x6,#0xf
09e832  movb RL0,#0x28
09e836  movb RH0,#0x43
09e83a  subb RH0,0xfe50
09e83e  negb RH0
09e840  cmpb RH0,#0x0
09e842  jmpr cc_SGE,0x09e848
09e844  addb RH0,#0x78
09e848  LAB_09e848: cmpb RH0,RL0
09e84a  jmpr cc_C,0x09e864
09e84c  atomic #0x1
09e84e  bfldl 0xff78,#0x80,#0x80
09e852  jmpr cc_UC,0x09e864
09e854  LAB_09e854: jnbs 0xfd86.0x9,0x09e864
09e858  bfldl 0xff52,#0x0,#0xf
09e85c  bset 0xffc0.0x0
09e85e  atomic #0x1
09e860  bfldl 0xff78,#0x80,#0x80
09e864  LAB_09e864: mov r0,0xf6d6
09e868  jb 0xfdde.0x6,0x09e884
09e86c  jnb 0xfdde.0x0,0x09e876
09e870  sub r0,0xf6c4
09e874  jmpr cc_UC,0x09e87a
09e876  LAB_09e876: add r0,0xf6c8
09e87a  LAB_09e87a: jmpr cc_SLE,0x09e87e
09e87c  mov r0,#0x0
09e87e  LAB_09e87e: mov 0xf6d6,r0
09e882  jmpr cc_UC,0x09e892
09e884  LAB_09e884: jb 0xfdde.0x0,0x09e892
09e888  add r0,0xf6cc
09e88c  jmpr cc_NN,0x09e892
09e88e  mov r0,#0x7fff
09e892  LAB_09e892: mov 0xf6ce,r0
09e896  bmov 0xfdde.0x0,0xfdde.0x6
09e89a  bclr 0xfdde.0x6
09e89c  mov r2,#0xe8a4
09e8a0  jmpa cc_UC,0x09eaf6
09eaf6  LAB_09eaf6: pop 0xfe10
09eaf8  reti
09ec10  caseD_47: cmpi1 r14,#0xf
09ec12  bfldl 0xff52,#0xd,#0xf
09ec16  jb r1.0xf,0x09ec2e
09ec1a  cmp 0xfe80,0xfe52
09ec1e  jmpr cc_EQ,0x09ec22
09ec20  jmpr cc_NN,0x09ec2e
09ec22  LAB_09ec22: bfldl 0xff52,#0x0,#0xf
09ec26  bset 0xffc0.0x0
09ec28  atomic #0x1
09ec2a  bfldl 0xff78,#0x80,#0x80
09ec2e  LAB_09ec2e: jmpr cc_UC,0x09ec78
09ee10  caseD_45: or r0,#0x0
09ee12  cmpb RL0,#0x28
09ee16  jmpa cc_ULE,0x09ef58
09ee1a  bclr 0xfd86.0xd
09ee1c  movb RL4,#0x2
09ee1e  movb RL0,0xfe50
09ee22  subb RL0,#0x2f
09ee26  cmpb RL0,#0x0
09ee28  jmpr cc_SGE,0x09ee2e
09ee2a  addb RL0,#0x78
09ee2e  LAB_09ee2e: cmpb RL0,#0x64
09ee32  jmpr cc_UGT,0x09ee7a
09ee34  bfldh 0xff52,#0xf0,#0x0
09ee38  movb RL0,0xcd22
09ee3c  addb RL0,#0x2f
09ee40  cmpb RL0,#0x78
09ee44  jmpr cc_ULE,0x09ee4a
09ee46  subb RL0,#0x78
09ee4a  LAB_09ee4a: movbz 0xfe86,RL0
09ee4e  atomic #0x1
09ee50  bfldl 0xff7e,#0x0,#0x80
09ee54  bfldh 0xff52,#0xf0,#0x60
09ee58  movb RH0,#0x2f
09ee5c  subb RH0,0xfe50
09ee60  negb RH0
09ee62  cmpb RH0,#0x0
09ee64  jmpr cc_SGE,0x09ee6a
09ee66  addb RH0,#0x78
09ee6a  LAB_09ee6a: cmpb RH0,0xcd22
09ee6e  jmpa cc_C,0x09ef58
09ee72  atomic #0x1
09ee74  bfldl 0xff7e,#0x80,#0x80
09ee78  jmpr cc_UC,0x09ef58
09ee7a  LAB_09ee7a: movb RL4,#0x0
09ee7c  jmpr cc_UC,0x09ef58
09f006  addb 0xffc0,0xf047
09f00a  sub r0,#0x0
09f00c  jmpr cc_C,0x09f026
09f00e  bset 0xfd86.0xe
09f010  subb RL0,#0x28
09f014  cmpb RL0,0xcd22
09f018  jmpr cc_C,0x09f026
09f01a  bfldl 0xff52,#0x0,#0xf0
09f01e  atomic #0x1
09f020  bfldl 0xff7a,#0x80,#0x80
09f024  jmpr cc_UC,0x09f0cc
09f026  LAB_09f026: cmp r8,0xf6b2
09f02a  jmpr cc_ULE,0x09f082
09f02c  atomic #0x2
09f02e  bfldl 0xff52,#0x0,#0xf0
09f032  mov r0,0xfe52
09f036  jb 0xff7a.0x7,0x09f082
09f03a  bclr 0xffc0.0x1
09f03c  sub 0xfe82,r0
09f040  mov r1,r8
09f042  sub r1,0xf6b2
09f046  sub 0xfe82,r1
09f04a  jmpr cc_UGT,0x09f05a
09f04c  sub r8,0xfe82
09f050  bset 0xffc0.0x1
09f052  atomic #0x1
09f054  bfldl 0xff7a,#0x80,#0x80
09f058  jmpr cc_UC,0x09f082
09f05a  LAB_09f05a: mov r8,0xf6b2
09f05e  mov r1,0xfe82
09f062  add 0xfe82,r0
09f066  bfldl 0xff52,#0xd0,#0xf0
09f06a  jb r1.0xf,0x09f082
09f06e  cmp 0xfe82,0xfe52
09f072  jmpr cc_EQ,0x09f076
09f074  jmpr cc_NN,0x09f082
09f076  LAB_09f076: bfldl 0xff52,#0x0,#0xf0
09f07a  bset 0xffc0.0x1
09f07c  atomic #0x1
09f07e  bfldl 0xff7a,#0x80,#0x80
09f082  LAB_09f082: jmpr cc_UC,0x09f0cc
09f8c0  scxt 0xfe10,#0xf304
09f8c4  atomic #0x1
09f8c6  bfldh 0xff10,#0xf0,#0x90
09f8ca  bfldl 0xff54,#0x0,#0xf
09f8ce  scxt 0xff0e,#0x0
09f8d2  push 0xfe0c
09f8d4  push 0xfe0e
09f8d6  mov r8,#0xcd2e
09f8da  movbz r5,0xcd2a
09f8de  mov r5,[r5+#0xb65a]
09f8e2  switchD: jmpi cc_UC,[r5]
09f8e4  caseD_0: mov r0,0xfcfe
09f8e8  mov r5,[r0+#0xfffc]
09f8ec  mov r0,[r0+#0xfffe]
09f8f0  sub r0,r5
09f8f2  cmp r0,#0x16
09f8f6  jmpr cc_NC,0x09f8fe
09f8f8  mov r0,0xf77c
09f8fc  jmpr cc_UC,0x09f902
09f8fe  LAB_09f8fe: mov 0xf77c,r0
09f902  LAB_09f902: movbz 0xfe0c,0xf6ed
09f906  mov r5,0xf6ec
09f90a  shl r5,#0x8
09f90c  mov 0xfe0e,r5
09f910  cmp 0xfe0c,#0x49
09f914  jmpr cc_C,0x09f926
09f916  jmpr cc_UGT,0x09f91e
09f918  cmp 0xfe0e,#0x3e00
09f91c  jmpr cc_C,0x09f926
09f91e  LAB_09f91e: mov 0xfe0c,#0x49
09f922  mov 0xfe0e,#0x3e00
09f926  LAB_09f926: divlu r0
09f928  jb 0xff10.0x2,0x09f936
09f92c  mov r1,0xfe0e
09f930  cmp r1,#0x1e00
09f934  jmpr cc_C,0x09f93a
09f936  LAB_09f936: mov r1,#0x1e00
09f93a  LAB_09f93a: jnb 0xfd8a.0x0,0x09f944
09f93e  mov r5,#0x0
09f940  movb RL5,[r8]
09f942  jmpr cc_UC,0x09f948
09f944  LAB_09f944: mov r5,#0x0
09f946  movb RL5,[r8]
09f948  LAB_09f948: shl r5,#0x4
09f94a  add r5,#0x2000
09f94e  sub r5,r1
09f950  jmpr cc_NC,0x09f956
09f952  mov r5,0xff1c
09f956  LAB_09f956: mov r0,0xfe88
09f95a  jb 0xfd8a.0x0,0x09f964
09f95e  sub r0,#0x5c
09f962  jmpr cc_UC,0x09f968
09f964  LAB_09f964: sub r0,#0x20
09f968  LAB_09f968: cmp r0,#0x0
09f96a  jmpr cc_SGE,0x09f970
09f96c  add r0,#0x78
09f970  LAB_09f970: cmpb RH5,RL0
09f972  jmpr cc_UGT,0x09f978
09f974  jmpa cc_UC,0x09fa9c
09f978  LAB_09f978: mov r1,0xfe88
09f97c  mov r6,0xfe88
09f980  subb RH5,RL0
09f982  cmpb RH5,#0x10
09f986  jmpr cc_NC,0x09f9a6
09f988  jb 0xfd8e.0x8,0x09f998
09f98c  shr r5,#0x8
09f98e  add r6,r5
09f990  movb RL0,#0x2
09f992  movb 0xcd2a,RL0
09f996  jmpr cc_UC,0x09f9ac
09f998  LAB_09f998: mov r5,#0x1
09f99a  add r6,r5
09f99c  movb RL0,#0x12
09f9a0  movb 0xcd2a,RL0
09f9a4  jmpr cc_UC,0x09f9ac
09f9a6  LAB_09f9a6: mov r5,#0x10
09f9aa  add r6,r5
09f9ac  LAB_09f9ac: cmp r6,#0x78
09f9b0  jmpr cc_ULE,0x09f9b6
09f9b2  sub r6,#0x78
09f9b6  LAB_09f9b6: mov 0xfe88,r6
09f9ba  bfldl 0xff54,#0x6,#0xf
09f9be  sub r1,0xfe50
09f9c2  neg r1
09f9c4  cmp r1,#0x0
09f9c6  jmpr cc_SGE,0x09f9cc
09f9c8  add r1,#0x78
09f9cc  LAB_09f9cc: cmp r1,r5
09f9ce  jmpr cc_C,0x09f9d2
09f9d0  bset 0xff80.0x7
09f9d2  LAB_09f9d2: jmpa cc_UC,0x09ffda
09f9d6  caseD_12: mov r0,0xfcfe
09f9da  mov r5,[r0+#0xfffc]
09f9de  mov r0,[r0+#0xfffe]
09f9e2  sub r0,r5
09f9e4  cmp r0,#0x16
09f9e8  jmpr cc_NC,0x09f9f0
09f9ea  mov r0,0xf77c
09f9ee  jmpr cc_UC,0x09f9f4
09f9f0  LAB_09f9f0: mov 0xf77c,r0
09f9f4  LAB_09f9f4: movbz 0xfe0c,0xf6ed
09f9f8  mov r5,0xf6ec
09f9fc  shl r5,#0x8
09f9fe  mov 0xfe0e,r5
09fa02  cmp 0xfe0c,#0x49
09fa06  jmpr cc_C,0x09fa18
09fa08  jmpr cc_UGT,0x09fa10
09fa0a  cmp 0xfe0e,#0x3e00
09fa0e  jmpr cc_C,0x09fa18
09fa10  LAB_09fa10: mov 0xfe0c,#0x49
09fa14  mov 0xfe0e,#0x3e00
09fa18  LAB_09fa18: divlu r0
09fa1a  jb 0xff10.0x2,0x09fa28
09fa1e  mov r6,0xfe0e
09fa22  cmp r6,#0x1e00
09fa26  jmpr cc_C,0x09fa2c
09fa28  LAB_09fa28: mov r6,#0x1e00
09fa2c  LAB_09fa2c: mov r0,0xfe88
09fa30  jb 0xfd8a.0x0,0x09fa3a
09fa34  sub r0,#0x5c
09fa38  jmpr cc_UC,0x09fa3e
09fa3a  LAB_09fa3a: sub r0,#0x20
09fa3e  LAB_09fa3e: cmp r0,#0x0
09fa40  jmpr cc_SGE,0x09fa46
09fa42  add r0,#0x78
09fa46  LAB_09fa46: jnb 0xfd8a.0x0,0x09fa50
09fa4a  mov r5,#0x0
09fa4c  movb RL5,[r8]
09fa4e  jmpr cc_UC,0x09fa54
09fa50  LAB_09fa50: mov r5,#0x0
09fa52  movb RL5,[r8]
09fa54  LAB_09fa54: shl r5,#0x4
09fa56  add r5,#0x2000
09fa5a  sub r5,r6
09fa5c  jmpr cc_NC,0x09fa62
09fa5e  mov r5,0xff1c
09fa62  LAB_09fa62: cmpb RH5,RL0
09fa64  jmpr cc_UGT,0x09fa68
09fa66  jmpr cc_UC,0x09fa9c
09fa68  LAB_09fa68: mov r1,0xfe88
09fa6c  mov r5,0xfe88
09fa70  add r5,#0x1
09fa72  cmp r5,#0x78
09fa76  jmpr cc_ULE,0x09fa7c
09fa78  sub r5,#0x78
09fa7c  LAB_09fa7c: mov 0xfe88,r5
09fa80  bfldl 0xff54,#0x6,#0xf
09fa84  sub r1,0xfe50
09fa88  neg r1
09fa8a  cmp r1,#0x0
09fa8c  jmpr cc_SGE,0x09fa92
09fa8e  add r1,#0x78
09fa92  LAB_09fa92: cmp r1,#0x1
09fa94  jmpr cc_C,0x09fa98
09fa96  bset 0xff80.0x7
09fa98  LAB_09fa98: jmpa cc_UC,0x09ffda
09fa9c  caseD_2: mov 0xfe88,0xfe50
09faa0  mov r6,0xfe9e
09faa4  cmp 0xfe88,0xfe50
09faa8  jmpr cc_NE,0x09fa9c
09faaa  mov r0,0xfe88
09faae  jb 0xfd8a.0x0,0x09fab8
09fab2  sub r0,#0x5c
09fab6  jmpr cc_UC,0x09fabc
09fab8  LAB_09fab8: sub r0,#0x20
09fabc  LAB_09fabc: cmp r0,#0x0
09fabe  jmpr cc_SGE,0x09fac4
09fac0  add r0,#0x78
09fac4  LAB_09fac4: jnb 0xfd8a.0x0,0x09face
09fac8  mov r5,#0x0
09faca  movb RL5,[r8]
09facc  jmpr cc_UC,0x09fad2
09face  LAB_09face: mov r5,#0x0
09fad0  movb RL5,[r8]
09fad2  LAB_09fad2: shl r5,#0x4
09fad4  addb RH5,#0x21
09fad8  subb RH5,RL0
09fada  jmpr cc_NC,0x09fae0
09fadc  movb RH5,0xff1c
09fae0  LAB_09fae0: mov r7,0xfcfe
09fae4  mov r1,[r7+#0xfffc]
09fae8  mov r7,[r7+#0xfffe]
09faec  sub r7,r1
09faee  cmp r7,#0x16
09faf2  jmpr cc_NC,0x09fafa
09faf4  mov r7,0xf77c
09faf8  jmpr cc_UC,0x09fafe
09fafa  LAB_09fafa: mov 0xf77c,r7
09fafe  LAB_09fafe: mulu r5,r7
09fb00  cmp 0xfe0c,#0xff
09fb04  jmpr cc_ULE,0x09fb0c
09fb06  mov r5,0xff1e
09fb0a  jmpr cc_UC,0x09fb14
09fb0c  LAB_09fb0c: movb RL5,0xfe0f
09fb10  movb RH5,0xfe0c
09fb14  LAB_09fb14: mov r0,#0x1e00
09fb18  mulu r7,r0
09fb1a  cmp 0xfe0c,#0xff
09fb1e  jmpr cc_ULE,0x09fb26
09fb20  mov r0,0xff1e
09fb24  jmpr cc_UC,0x09fb2e
09fb26  LAB_09fb26: movb RL0,0xfe0f
09fb2a  movb RH0,0xfe0c
09fb2e  LAB_09fb2e: mov r7,r0
09fb30  jnb 0xfd8e.0x8,0x09fb3e
09fb34  cmp r7,#0x493e
09fb38  jmpr cc_C,0x09fb3e
09fb3a  mov r7,#0x493e
09fb3e  LAB_09fb3e: mov r1,0xf6ec
09fb42  cmp r1,r7
09fb44  jmpr cc_ULE,0x09fb48
09fb46  mov r1,r7
09fb48  LAB_09fb48: cmp r5,r1
09fb4a  jmpr cc_NC,0x09fb4e
09fb4c  mov r1,r5
09fb4e  LAB_09fb4e: sub r5,r1
09fb50  add r5,r6
09fb52  mov 0xfe88,r5
09fb56  movb RL5,#0x4
09fb58  movb 0xcd2a,RL5
09fb5c  jnb 0xfd88.0x0,0x09fb68
09fb60  bfldl 0xff54,#0xe,#0xf
09fb64  bset 0xfd88.0x8
09fb66  jmpr cc_UC,0x09fb6c
09fb68  LAB_09fb68: bfldl 0xff54,#0xd,#0xf
09fb6c  LAB_09fb6c: cmp 0xfe88,0xfe52
09fb70  jmpr cc_EQ,0x09fb76
09fb72  jmpa cc_NN,0x09ffda
09fb76  LAB_09fb76: bset 0xff80.0x7
09fb78  jmpa cc_UC,0x09ffda
09fb7c  caseD_4: jb 0xfd88.0x8,0x09fba0
09fb80  bset 0xffc0.0x4
09fb82  bset 0xfd88.0xc
09fb84  movb RL0,0xcd39
09fb88  jmpr cc_NE,0x09fb9a
09fb8a  mov 0xfe40,#0x2e
09fb8e  mov 0xff40,#0xdc
09fb92  mov r5,0xfe52
09fb96  mov 0xf712,r5
09fb9a  LAB_09fb9a: bset r0.0x0
09fb9c  movb 0xcd39,RL0
09fba0  LAB_09fba0: mov r5,0xf6ea
09fba4  mulu r5,r1
09fba6  mov r1,0xfe0c
09fbaa  shl r1,#0x1
09fbac  cmp r1,#0x493e
09fbb0  jmpr cc_ULE,0x09fbb6
09fbb2  mov r1,#0x493e
09fbb6  LAB_09fbb6: add r1,0xf052
09fbba  movbz r5,0xcd33
09fbbe  mov r0,#0x0
09fbc0  mov [r5+#0xf704],r0
09fbc4  mov [r5+#0xf6fc],r1
09fbc8  LAB_09fbc8: cmpb RL5,0xcd32
09fbcc  jmpr cc_EQ,0x09fbfe
09fbce  mov r6,r5
09fbd0  sub r5,#0x2
09fbd2  and r5,#0x7
09fbd4  mov r0,[r5+#0xf6fc]
09fbd8  sub r0,r1
09fbda  jmpr cc_N,0x09fc12
09fbdc  mov r0,[r5+#0xf6fc]
09fbe0  mov [r5+#0xf6fc],r1
09fbe4  mov [r6+#0xf6fc],r0
09fbe8  mov r0,[r5+#0xf704]
09fbec  mov r1,[r6+#0xf704]
09fbf0  mov [r5+#0xf704],r1
09fbf4  mov [r6+#0xf704],r0
09fbf8  mov r1,[r5+#0xf6fc]
09fbfc  jmpr cc_UC,0x09fbc8
09fbfe  LAB_09fbfe: mov 0xfe76,r1
09fc02  bfldh 0xff26,#0xf0,#0xe0
09fc06  cmp 0xfe76,0xf052
09fc0a  jmpr cc_EQ,0x09fc0e
09fc0c  jmpr cc_NN,0x09fc12
09fc0e  LAB_09fc0e: extr #0x1
09fc10  bset 0xff76.0x7
09fc12  LAB_09fc12: movbz r5,0xcd33
09fc16  add r5,#0x2
09fc18  and r5,#0x7
09fc1a  movb 0xcd33,RL5
09fc1e  mov r0,0xfe50
09fc22  jnb 0xfd8a.0x0,0x09fc2c
09fc26  subb RL0,#0x20
09fc2a  jmpr cc_UC,0x09fc30
09fc2c  LAB_09fc2c: subb RL0,#0x5c
09fc30  LAB_09fc30: cmpb RL0,#0x0
09fc32  jmpr cc_SGE,0x09fc38
09fc34  addb RL0,#0x78
09fc38  LAB_09fc38: cmpb RL0,#0x20
09fc3c  jmpr cc_C,0x09fc40
09fc3e  jmpr cc_UC,0x09fc7c
09fc40  LAB_09fc40: movb RL5,#0x6
09fc42  movb 0xcd2a,RL5
09fc46  jnb 0xfd8a.0x0,0x09fc54
09fc4a  movb RH1,#0x40
09fc4e  movb RH5,#0x20
09fc52  jmpr cc_UC,0x09fc5a
09fc54  LAB_09fc54: movb RH1,#0x4
09fc56  movb RH5,#0x5c
09fc5a  LAB_09fc5a: movbz 0xfe88,RH1
09fc5e  bfldl 0xff54,#0x6,#0xf
09fc62  subb RH5,0xfe50
09fc66  negb RH5
09fc68  cmpb RH5,#0x0
09fc6a  jmpr cc_SGE,0x09fc70
09fc6c  addb RH5,#0x78
09fc70  LAB_09fc70: cmpb RH5,#0x20
09fc74  jmpr cc_C,0x09fc78
09fc76  bset 0xff80.0x7
09fc78  LAB_09fc78: jmpa cc_UC,0x09ffda
09fc7c  caseD_6: jnb 0xfd8a.0x0,0x09fc96
09fc80  mov r1,#0x0
09fc82  movb RL1,[r8]
09fc84  shl r1,#0x4
09fc86  addb RH1,#0x20
09fc8a  movb RL5,RH1
09fc8c  addb RH1,#0x20
09fc90  movb RH5,#0x20
09fc94  jmpr cc_UC,0x09fcaa
09fc96  LAB_09fc96: mov r1,#0x0
09fc98  movb RL1,[r8]
09fc9a  shl r1,#0x4
09fc9c  addb RH1,#0x20
09fca0  movb RL5,RH1
09fca2  addb RH1,#0x5c
09fca6  movb RH5,#0x5c
09fcaa  LAB_09fcaa: cmpb RH1,#0x78
09fcae  jmpr cc_ULE,0x09fcb4
09fcb0  subb RH1,#0x78
09fcb4  LAB_09fcb4: movbz 0xfe88,RH1
09fcb8  bfldl 0xff54,#0x6,#0xf
09fcbc  subb RH5,0xfe50
09fcc0  negb RH5
09fcc2  cmpb RH5,#0x0
09fcc4  jmpr cc_SGE,0x09fcca
09fcc6  addb RH5,#0x78
09fcca  LAB_09fcca: cmpb RH5,RL5
09fccc  jmpr cc_C,0x09fcd0
09fcce  bset 0xff80.0x7
09fcd0  LAB_09fcd0: movb RL5,#0x8
09fcd2  movb 0xcd2a,RL5
09fcd6  jmpa cc_UC,0x09ffda
09fcda  caseD_8: mov r0,0xfcfe
09fcde  mov r5,[r0+#0xfffc]
09fce2  mov r0,[r0+#0xfffe]
09fce6  sub r0,r5
09fce8  cmp r0,#0x16
09fcec  jmpr cc_NC,0x09fcf4
09fcee  mov r0,0xf77c
09fcf2  jmpr cc_UC,0x09fcf8
09fcf4  LAB_09fcf4: mov 0xf77c,r0
09fcf8  LAB_09fcf8: jnb 0xfd8a.0x7,0x09fd7c
09fcfc  bclr 0xff42.0x6
09fcfe  mov r5,0xfe52
09fd02  jmpr cc_N,0x09fd12
09fd04  atomic #0x2
09fd06  mov r9,0xf956
09fd0a  jnb 0xff9e.0x7,0x09fd2a
09fd0e  add r9,#0x1
09fd10  jmpr cc_UC,0x09fd2a
09fd12  LAB_09fd12: mov r9,0xf956
09fd16  cmp 0xff1e,0xfe52
09fd1a  jmpr cc_NN,0x09fd2a
09fd1c  atomic #0x2
09fd1e  jnb 0xff9e.0x7,0x09fd24
09fd22  jmpr cc_UC,0x09fd2a
09fd24  LAB_09fd24: mov r9,0xf956
09fd28  sub r9,#0x1
09fd2a  LAB_09fd2a: sub r5,0xf70c
09fd2e  subc r9,0xf70e
09fd32  sub r5,0xfe42
09fd36  subc r9,0xf710
09fd3a  jmpr cc_C,0x09fd46
09fd3c  cmp r9,#0x0
09fd3e  jmpr cc_UGT,0x09fd4e
09fd40  cmp r5,#0x38
09fd44  jmpr cc_NC,0x09fd4e
09fd46  LAB_09fd46: bclr 0xfd8a.0xa
09fd48  mov r5,#0x8000
09fd4c  jmpr cc_UC,0x09fd56
09fd4e  LAB_09fd4e: mov r5,#0x0
09fd50  bmovn r5.0xf,0xfd8a.0xa
09fd54  bset 0xfd8a.0xa
09fd56  LAB_09fd56: mov r9,0xf710
09fd5a  jmpr cc_NE,0x09fd68
09fd5c  mov r9,0xfe42
09fd60  jb r9.0xf,0x09fd68
09fd64  or r5,r9
09fd66  jmpr cc_UC,0x09fd6c
09fd68  LAB_09fd68: or r5,#0x7fff
09fd6c  LAB_09fd6c: jnb 0xfd8a.0x0,0x09fd76
09fd70  mov 0xf6f6,r5
09fd74  jmpr cc_UC,0x09fd7a
09fd76  LAB_09fd76: mov 0xf6fa,r5
09fd7a  LAB_09fd7a: jmpr cc_UC,0x09fd7c
09fd7c  LAB_09fd7c: mov r5,0xfe50
09fd80  mov r6,0xfe9e
09fd84  cmp r5,0xfe50
09fd88  jmpr cc_NE,0x09fd7c
09fd8a  cmp r5,#0x0
09fd8c  jmpr cc_NE,0x09fd92
09fd8e  mov r5,#0x78
09fd92  LAB_09fd92: sub r5,0xfe88
09fd96  jmpr cc_EQ,0x09fdb2
09fd98  cmp r5,#0x0
09fd9a  jmpr cc_SGE,0x09fda0
09fd9c  add r5,#0x78
09fda0  LAB_09fda0: cmp r5,#0x1
09fda2  jmpr cc_EQ,0x09fda8
09fda4  mov r0,#0x0
09fda6  jmpr cc_UC,0x09fdba
09fda8  LAB_09fda8: shl r1,#0x8
09fdaa  mulu r1,r0
09fdac  mov r0,0xfe0c
09fdb0  jmpr cc_UC,0x09fdba
09fdb2  LAB_09fdb2: shl r1,#0x8
09fdb4  mulu r1,r0
09fdb6  add r0,0xfe0c
09fdba  LAB_09fdba: add r0,r6
09fdbc  mov 0xfe88,r0
09fdc0  jnb 0xfd88.0x8,0x09fdca
09fdc4  bfldl 0xff54,#0xe,#0xf
09fdc8  jmpr cc_UC,0x09fdce
09fdca  LAB_09fdca: bfldl 0xff54,#0xd,#0xf
09fdce  LAB_09fdce: cmp 0xfe88,0xfe52
09fdd2  jmpr cc_EQ,0x09fdd6
09fdd4  jmpr cc_NN,0x09fdd8
09fdd6  LAB_09fdd6: bset 0xff80.0x7
09fdd8  LAB_09fdd8: movb RL5,#0xa
09fdda  movb 0xcd2a,RL5
09fdde  jmpa cc_UC,0x09ffda
09fde2  caseD_a: bclr 0xffc0.0x4
09ff4e  caseD_10: jnb 0xfd8a.0x9,0x09ff98
09ff52  mov r5,0xfe52
09ff56  sub r5,r1
09ff58  cmp r5,#0x2bf2
09ff5c  jmpr cc_NC,0x09ff98
09ff5e  movb RL0,0xb70d
09ff62  addb RL0,#0x2d
09ff66  jb 0xfd8a.0x0,0x09ff82
09ff6a  movb RH5,#0x5c
09ff6e  subb RH5,0xfe50
09ff72  negb RH5
09ff74  cmpb RH5,#0x0
09ff76  jmpr cc_SGE,0x09ff7c
09ff78  addb RH5,#0x78
09ff7c  LAB_09ff7c: cmpb RH5,RL0
09ff7e  jmpr cc_C,0x09ff9c
09ff80  jmpr cc_UC,0x09ff98
09ff82  LAB_09ff82: movb RH5,#0x20
09ff86  subb RH5,0xfe50
09ff8a  negb RH5
09ff8c  cmpb RH5,#0x0
09ff8e  jmpr cc_SGE,0x09ff94
09ff90  addb RH5,#0x78
09ff94  LAB_09ff94: cmpb RH5,RL0
09ff96  jmpr cc_C,0x09ff9c
09ff98  LAB_09ff98: bclr 0xffc0.0x4
09ff9a  jmpr cc_UC,0x09fe9c
09ff9c  LAB_09ff9c: bset 0xffc0.0x4
09ff9e  bset 0xfd88.0xc
09ffa0  movb RL0,0xcd39
09ffa4  jmpr cc_NE,0x09ffb6
09ffa6  mov 0xfe40,#0x2e
09ffaa  mov 0xff40,#0xdc
09ffae  mov r5,0xfe52
09ffb2  mov 0xf712,r5
09ffb6  LAB_09ffb6: bset r0.0x0
09ffb8  movb 0xcd39,RL0
09ffbc  movb RL5,#0xc
09ffbe  movb 0xcd2a,RL5
09ffc2  add 0xfe88,0xf6f0
09ffc6  bfldl 0xff54,#0xd,#0xf
09ffca  cmp 0xfe88,0xfe52
09ffce  jmpr cc_EQ,0x09ffd2
09ffd0  jmpr cc_NN,0x09ffd4
09ffd2  LAB_09ffd2: bset 0xff80.0x7
09ffd4  LAB_09ffd4: jmpr cc_UC,0x09ffda
09ffd6  caseD_14: bclr 0xffc0.0x4
09ffd8  jmpr cc_UC,0x09ffda
*/
