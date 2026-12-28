// ign_isr_cc5 @ 0a0e38  (4104 bytes)

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Instruction at (ram,0x0a01d8) overlaps instruction at (ram,0x0a01d6)
    */
/* WARNING: Removing unreachable block (ram,0x0a941a) */
/* WARNING: Removing unreachable block (ram,0x0a0b42) */
/* WARNING: Removing unreachable block (ram,0x0a101c) */
/* WARNING: Removing unreachable block (ram,0x0a8888) */
/* WARNING: Removing unreachable block (ram,0x0a886e) */
/* WARNING: Removing unreachable block (ram,0x0a862e) */
/* WARNING: Removing unreachable block (ram,0x0a7210) */
/* WARNING: Removing unreachable block (ram,0x0a7104) */
/* WARNING: Removing unreachable block (ram,0x0a7090) */
/* WARNING: Removing unreachable block (ram,0x0a6f9a) */
/* WARNING: Removing unreachable block (ram,0x0a6e94) */
/* WARNING: Removing unreachable block (ram,0x0a6e6c) */
/* WARNING: Removing unreachable block (ram,0x0a6e80) */
/* WARNING: Removing unreachable block (ram,0x0a6f70) */
/* WARNING: Removing unreachable block (ram,0x0a7178) */
/* WARNING: Removing unreachable block (ram,0x0a7182) */
/* WARNING: Removing unreachable block (ram,0x0a7200) */
/* WARNING: Removing unreachable block (ram,0x0a7294) */
/* WARNING: Removing unreachable block (ram,0x0a736c) */
/* WARNING: Removing unreachable block (ram,0x0a7334) */
/* WARNING: Removing unreachable block (ram,0x0a7388) */
/* WARNING: Removing unreachable block (ram,0x0a08fc) */
/* WARNING: Removing unreachable block (ram,0x0a04bc) */
/* WARNING: Removing unreachable block (ram,0x0a8228) */
/* WARNING: Removing unreachable block (ram,0x0a824c) */
/* WARNING: Removing unreachable block (ram,0x0a8142) */
/* WARNING: Removing unreachable block (ram,0x0a803c) */
/* WARNING: Removing unreachable block (ram,0x0a57c4) */
/* WARNING: Removing unreachable block (ram,0x0a5740) */
/* WARNING: Removing unreachable block (ram,0x0a12f4) */
/* WARNING: Removing unreachable block (ram,0x0a0bdc) */
/* WARNING: Removing unreachable block (ram,0x0a721a) */
/* WARNING: Removing unreachable block (ram,0x0a7132) */
/* WARNING: Removing unreachable block (ram,0x0a6eb2) */
/* WARNING: Removing unreachable block (ram,0x0a88a2) */
/* WARNING: Removing unreachable block (ram,0x0a6fcc) */
/* WARNING: Removing unreachable block (ram,0x0a7156) */
/* WARNING: Removing unreachable block (ram,0x0a72de) */
/* WARNING: Switch with 1 destination removed at 0x0a1d2a : 256 cases all go to same destination */
/* WARNING: Type propagation algorithm not settling */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Makes the sparks of coil index 3 (cylinder 2, pin P2.5, state 0xCD2D, table 0x9369C, spark angle
   0xCD31, coil-cut bit FD88.3). Compared instruction by instruction with ign_isr_cc4 09f8c0: same
   603 steps, only pin, flag, address and tooth numbers differ */

ushort * ign_isr_cc5(ushort *param_1,ushort *param_2,ushort *param_3,short param_4)

{
  ushort *puVar1;
  undefined2 *puVar2;
  short sVar3;
  bool bVar4;
  ushort uVar5;
  byte bVar6;
  ushort uVar7;
  ushort uVar8;
  ushort *puVar9;
  ushort *puVar10;
  ushort *puVar11;
  undefined1 *puVar12;
  ushort *puVar13;
  undefined1 *puVar14;
  ushort *puVar15;
  ushort *puVar16;
  ushort *puVar17;
  ushort *puVar18;
  ushort *in_r1;
  ushort *in_r2;
  char cVar19;
  ushort *in_r3;
  byte bVar20;
  char cVar21;
  undefined1 uVar22;
  byte bVar23;
  ushort *in_r4;
  ushort uVar24;
  short sVar25;
  ushort *puVar26;
  undefined2 uVar27;
  char cVar28;
  byte bVar29;
  ushort *unaff_r6;
  ushort *puVar30;
  ushort *unaff_r7;
  undefined2 uVar31;
  ushort *unaff_r9;
  ushort in_r10;
  ushort in_MDH;
  ushort in_MDL;
  undefined2 unaff_CP;
  undefined2 in_MDC;
  ushort uVar32;
  int iVar33;
  ushort *puVar34;
  undefined4 uVar35;
  
  uVar24 = v_tq_max;
  uVar35 = CONCAT22(DAT_00d0f8,DAT_00d0f6);
code_r0x0a0e38:
  uVar8 = CCM1;
  uVar7 = PSW;
  *(ushort *)((short)register0x0000 + -2) = unaff_CP;
  unaff_CP = 0xf304;
  __atomic(1);
  uVar5 = PSW & 0xfff;
  PSW = uVar5 | 0x9000;
  CCM1 = CCM1 | 0xf0;
  *(ushort *)((short)register0x0000 + -4) = in_MDC;
  in_MDC = 0;
  *(ushort *)((short)register0x0000 + -6) = in_MDH;
  puVar17 = (ushort *)((short)register0x0000 + -8);
  puVar10 = (ushort *)((short)register0x0000 + -8);
  puVar15 = (ushort *)((short)register0x0000 + -8);
  puVar18 = (ushort *)((short)register0x0000 + -8);
  puVar16 = (ushort *)((short)register0x0000 + -8);
  puVar13 = (ushort *)((short)register0x0000 + -8);
  puVar30 = (ushort *)((short)register0x0000 + -8);
  *(ushort *)((short)register0x0000 + -8) = in_MDL;
  uVar31 = 0xcd31;
  puVar26 = *(ushort **)((uint3)DAT_00cd2d + 0x9369c);
  bVar4 = puVar26 == (ushort *)0x0;
  uVar32 = (ushort)((short)puVar26 < 0) | (ushort)bVar4 << 3;
  bVar29 = (byte)puVar26;
  puVar11 = (ushort *)((short)register0x0000 + -8);
  puVar9 = (ushort *)((short)register0x0000 + -8);
  bVar23 = (byte)(ushort *)((short)register0x0000 + -8);
  switch(DAT_00cd2d) {
  case 0:
    goto switchD_0a0736_caseD_16;
  case 1:
  case 2:
    goto switchD_0a0736_caseD_18;
  case 3:
    goto switchD_0a0736_caseD_19;
  case 4:
    if ((DAT_00fd88 & 0x800) == 0) {
      P2 = P2 | 0x20;
      DAT_00fd88 = DAT_00fd88 | 0x8000;
      if (v_coil_on_bits == 0) {
        T2 = 0x2e;
        bVar23 = 0;
        goto switchD_0a0e5a_caseD_fe;
      }
      goto LAB_0a110c;
    }
    goto LAB_0a1112;
  case 5:
    uRam00ff3a = uRam00ff3a & 0xfffe | uRam00ff3a & 1 & (DAT_00fd04 & 2) >> 1;
LAB_0aec14:
    if (((((((v_ac_flags & 0x2000) == 0) && ((v_ac_flags & 0x100) == 0)) &&
          ((DAT_00fda0 & 0x10) == 0)) &&
         (((v_flt_present_bits & 0x80) == 0 && ((v_ac_flags & 0x10) == 0)))) &&
        ((v_ac_flags & 4) == 0)) && (((v_ac_flags & 8) == 0 && ((DAT_00fd2a & 0x10) == 0)))) {
      if ((((DAT_00fd2a & 0x800) == 0) || (DAT_00c742 != '\x02')) &&
         (((DAT_00fd2a & 0x1000) == 0 || (DAT_00c743 != '\x02')))) {
        if ((((DAT_00fd32 & 0x200) == 0) && ((v_eng_flags & 4) == 0)) &&
           ((((DAT_00fd2a & 0x800) == 0 || (DAT_00c742 != '\x01')) &&
            (((DAT_00fd2a & 0x1000) == 0 || (DAT_00c743 != '\x01')))))) {
          DAT_00c740 = '\0';
        }
        else {
          DAT_00c740 = '\x01';
        }
      }
      else {
        DAT_00c740 = '\x02';
      }
    }
    else {
LAB_0aec34:
      DAT_00c740 = '\x03';
    }
    if ((((((v_ac_flags & 0x80) != 0) || ((DAT_00fd2a & 0x4000) != 0)) ||
         ((DAT_00fd2a & 0x8000) != 0)) || ((v_ac_flags & 0x200) != 0)) &&
       ((c_ac_cutout_d14a_a < DAT_00d14a && (DAT_00fd2a = DAT_00fd2a | 0x800, DAT_00f64e == 0)))) {
      DAT_00f64e = (ushort)c_ac_cutout_timer_a;
    }
    DAT_00c742 = c_ac_cutout_state_a;
    if ((((v_ac_flags & 0x40) != 0) && (c_ac_cutout_d14a_b < DAT_00d14a)) &&
       (DAT_00fd2a = DAT_00fd2a | 0x1000, DAT_00f650 == 0)) {
      DAT_00f650 = (ushort)c_ac_cutout_timer_b;
    }
    DAT_00c743 = c_ac_cutout_state_b;
    if ((v_ac_state == '\x01') && ((DAT_00c740 == '\0' || (DAT_00c740 == '\x01')))) {
      v_ac_flags = v_ac_flags | 1;
    }
    else {
      v_ac_flags = v_ac_flags & 0xfffe;
    }
    goto LAB_0aecf8;
  case 6:
    goto switchD_0a0736_caseD_1c;
  case 7:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 8:
    puVar12 = (undefined1 *)(*(short *)(DAT_00fcfe - 2) - *(short *)(DAT_00fcfe - 4));
    if ((undefined1 *)&DAT_070016 <= puVar12) {
      v_tooth_period = puVar12;
    }
    puVar12 = v_tooth_period;
    uVar24 = v_coil_burn_time;
    if ((v_pwr_flags & 0x40) == 0) goto LAB_0a12e8;
    T3CON = T3CON & 0xffbf;
    puVar12 = v_t1_ovf;
    if ((short)T1 < 0) {
      if ((-1 - (short)T1 < 0) && (__atomic(2), (T1IC & 0x80) == 0)) {
        puVar12 = v_t1_ovf + -1;
      }
    }
    else {
      __atomic(2);
      if ((T1IC & 0x80) != 0) {
        puVar12 = v_t1_ovf + 1;
      }
    }
    uVar24 = (short)T1 - (short)DAT_00f70c;
    puVar12 = puVar12 + (-(ushort)(T1 < DAT_00f70c) - (short)DAT_00f70e);
    if ((DAT_00f710 <= puVar12 && (puVar12 != DAT_00f710 || uVar24 >= T3)) &&
       (((short)puVar12 - (short)DAT_00f710 != (ushort)(uVar24 < T3) || (0x37 < uVar24 - T3)))) {
      puVar26 = (ushort *)(((v_pwr_flags & 0x400) >> 10 ^ 1) << 0xf);
      puVar11 = (ushort *)v_tooth_period;
      goto switchD_0a0e5a_caseD_f8;
    }
    v_pwr_flags = v_pwr_flags & 0xfbff;
    puVar26 = (ushort *)0x8000;
    puVar12 = v_tooth_period;
    goto LAB_0a12c2;
  case 9:
    DAT_00fef0 = *(ushort *)((short)register0x0000 + -8);
    if (-1 < (short)*(ushort *)((short)register0x0000 + -8)) {
      return param_1;
    }
    if (((ushort)param_1 & 0x100) == 0) {
      return (ushort *)&c_variant_id_hi;
    }
    return (ushort *)&c_variant_id_lo;
  case 10:
    P2 = P2 & 0xffdf;
    bVar23 = v_coil_on_bits & 0xf7;
    v_coil_on_bits = v_coil_on_bits & 0xf7;
    if (bVar23 == 0) {
      T2CON = 0;
    }
    v_pwr_flags = v_pwr_flags & 0xff7f;
    if ((DAT_00fd88 & 0x8000) != 0) {
      DAT_00fd88 = DAT_00fd88 & 0x7fff;
      puVar26 = (ushort *)(ushort)v_spark_q_rd;
      sVar25 = *(short *)(&v_spark_q_id + ZEXT23(puVar26));
      unaff_r6 = puVar26;
      while (sVar25 != 6) {
        unaff_r6 = (ushort *)((ushort)(unaff_r6 + 1) & 7);
        in_r4 = *(ushort **)(&v_spark_q_time + ZEXT23(puVar26));
switchD_0a0e5a_caseD_fa:
        uVar31 = *(undefined2 *)(&v_spark_q_time + ZEXT23(unaff_r6));
        *(ushort **)(&v_spark_q_time + ZEXT23(unaff_r6)) = in_r4;
        *(undefined2 *)(&v_spark_q_time + ZEXT23(puVar26)) = uVar31;
        in_r4 = *(ushort **)(&v_spark_q_id + ZEXT23(puVar26));
        sVar25 = *(short *)(&v_spark_q_id + ZEXT23(unaff_r6));
        *(ushort **)(&v_spark_q_id + ZEXT23(unaff_r6)) = in_r4;
        *(short *)(&v_spark_q_id + ZEXT23(puVar26)) = sVar25;
      }
      *(ushort **)(&v_spark_q_time + ZEXT23(puVar26)) = T8;
      SSCEIC = SSCEIC | 0x80;
    }
    if (((DAT_00fd88 & 0x800) == 0) && ((v_pwr_flags & 0x200) != 0)) {
      DAT_00cd38 = 0;
      in_r4 = T1;
switchD_0a0736_caseD_22:
      P2 = P2 & 0xffdf;
      DAT_00fd88 = DAT_00fd88 & 0x7fff;
      bVar23 = v_coil_on_bits & 0xf7;
      v_coil_on_bits = v_coil_on_bits & 0xf7;
      if (bVar23 == 0) {
        T2CON = 0;
      }
      if ((((v_pwr_flags & 0x200) != 0) &&
          (DAT_00cd38 = DAT_00cd38 + 1, DAT_00cd38 <= (byte)USHORT_09370e)) &&
         ((ushort)((short)T1 - (short)in_r4) < 0x2bf2)) {
        if ((v_pwr_flags & 8) == 0) {
          bVar23 = -('>' - (char)T0);
          if ((char)bVar23 < '\0') {
            bVar23 = bVar23 + 0x78;
          }
        }
        else {
          bVar23 = -('\x02' - (char)T0);
          if ((char)bVar23 < '\0') {
            bVar23 = bVar23 + 0x78;
          }
        }
        if (bVar23 < (byte)(prog_crk_cfg._1_1_ + 0x2dU)) {
          CC5 = (ushort *)(DAT_00f6ee + (short)T1);
          CCM1 = CCM1 & 0xff1f | 0xf0;
          if ((CC5 != T1) && (-1 < (short)CC5 - (short)T1)) {
            DAT_00cd2d = 0x10;
            return in_r4;
          }
          DAT_00cd2d = 0x10;
          CC5IC = CC5IC | 0x80;
          return in_r4;
        }
      }
    }
    else if ((DAT_00fd88 & 0x800) == 0) {
      T3 = 0;
      DAT_00f710 = (undefined1 *)0x0;
      v_pwr_flags = v_pwr_flags | 0x80;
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
switchD_0a0736_caseD_fc:
      __atomic(1);
      T3CON = T3CON & 0xffab | 0xff;
    }
switchD_0a0736_caseD_24:
    uVar24 = (v_pwr_flags & 8) >> 3 ^ (v_pwr_flags & 0x100) >> 8;
    v_pwr_flags = v_pwr_flags & 0xfff7 | uVar24 << 3;
    DAT_00fd88 = DAT_00fd88 & 0xf7ff;
    if (uVar24 == 0) {
      CC5 = (ushort *)((short)&DAT_07003d + 1);
    }
    else {
      CC5 = (ushort *)&DAT_070002;
    }
switchD_0a0736_caseD_65:
    DAT_00cd2d = 0;
    CCM1 = CCM1 & 0xff9f | 0xf0;
    return in_r4;
  case 0xb:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xc:
    goto switchD_0a0736_caseD_22;
  case 0xd:
    CC7 = in_r3;
LAB_0a080a:
    CCM1 = uVar8 & 0xfff | 0x60f0;
    puVar30 = (ushort *)-((short)CC7 - (short)T0);
    if ((short)puVar30 < 0) {
      puVar30 = puVar30 + 0x3c;
    }
    if (puVar26 <= puVar30) {
      CC7 = unaff_r6;
      CC7IC = CC7IC | 0x80;
      return in_r4;
    }
    CC7 = unaff_r6;
    return in_r4;
  case 0xe:
    goto switchD_0a0736_caseD_24;
  case 0xf:
    v_evap_state = 0;
    v_evap_substate = 0;
    DAT_00d022 = 0;
    DAT_00d036 = 0;
    puVar26 = (ushort *)obd_fault_heal(0x32);
    DAT_00fda4 = DAT_00fda4 & 0xfffb | ((v_flt_status_tmp & 2) >> 1) << 2;
    return puVar26;
  case 0x10:
    if (((v_pwr_flags & 0x200) != 0) && ((ushort)((short)T1 - (short)in_r4) < 0x2bf2)) {
      if ((v_pwr_flags & 8) == 0) {
        bVar23 = -('>' - (char)T0);
        if ((char)bVar23 < '\0') {
          bVar23 = bVar23 + 0x78;
        }
      }
      else {
        bVar23 = -('\x02' - (char)T0);
        if ((char)bVar23 < '\0') {
          bVar23 = bVar23 + 0x78;
        }
      }
      if (bVar23 < (byte)(prog_crk_cfg._1_1_ + 0x2dU)) {
        if (v_coil_on_bits == 0) {
          T2 = 0x2e;
          T2CON = 0xdc;
          DAT_00f718 = T1;
        }
        CC5 = (ushort *)((short)CC5 + v_coil_dwell_cold);
        CCM1 = CCM1 & 0xff2f | 0xf0;
        if ((CC5 != T1) && (-1 < (short)CC5 - (short)T1)) {
          DAT_00cd2d = 0xc;
          v_coil_on_bits = v_coil_on_bits | 8;
          DAT_00fd88 = DAT_00fd88 | 0x8000;
          P2 = P2 | 0x20;
          return in_r4;
        }
        DAT_00cd2d = 0xc;
        v_coil_on_bits = v_coil_on_bits | 8;
        DAT_00fd88 = DAT_00fd88 | 0x8000;
        CC5IC = CC5IC | 0x80;
        P2 = P2 | 0x20;
        return in_r4;
      }
    }
    P2 = P2 & 0xffdf;
    goto switchD_0a0736_caseD_24;
  case 0x11:
    goto switchD_0a0736_caseD_27;
  case 0x12:
    puVar12 = (undefined1 *)(*(short *)(DAT_00fcfe - 2) - *(short *)(DAT_00fcfe - 4));
    if ((undefined1 *)&DAT_070016 <= puVar12) {
      v_tooth_period = puVar12;
    }
    uVar32 = (ushort)v_coil_dwell._1_1_;
    uVar24 = (short)v_coil_dwell * 0x100;
    if ((0x48 < uVar32) && ((0x49 < uVar32 || (0x3dff < uVar24)))) {
      uVar32 = 0x49;
      uVar24 = 0x3e00;
    }
    uVar24 = (ushort)(CONCAT22(uVar32,uVar24) / ZEXT24(v_tooth_period));
    if (((uVar7 & 4) != 0) || (0x1dff < uVar24)) {
      uVar24 = 0x1e00;
    }
    if ((v_pwr_flags & 8) == 0) {
      puVar26 = CC5 + -0x1f;
    }
    else {
      puVar26 = CC5 + -1;
    }
    if ((short)puVar26 < 0) {
      puVar26 = puVar26 + 0x3c;
    }
    uVar32 = (ushort)DAT_070d31 * 0x10 + 0x2000;
    bVar23 = (byte)(uVar32 - uVar24 >> 8);
    if (uVar32 < uVar24) {
      bVar23 = 0;
    }
    if ((byte)puVar26 < bVar23) {
      uVar24 = (short)CC5 + 1;
      if ((short)&DAT_070077 + 1U < uVar24) {
        uVar24 = (short)CC5 - 0x77;
      }
      CCM1 = CCM1 & 0xff9f | 0xf0;
      puVar26 = (ushort *)-((short)CC5 - (short)T0);
      if ((short)puVar26 < 0) {
        puVar26 = puVar26 + 0x3c;
      }
      if (puVar26 != (ushort *)0x0) {
        CC5 = (ushort *)uVar24;
        CC5IC = CC5IC | 0x80;
        return puVar26;
      }
      CC5 = (ushort *)uVar24;
      return (ushort *)0x0;
    }
    goto switchD_0a0736_caseD_18;
  case 0x13:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x14:
    P2 = P2 & 0xffdf;
    return in_r4;
  case 0x15:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x16:
    if (bVar29 != v_ign_state) {
      CC4IC = CC4IC | 0x80;
    }
    if ((v_pwr_flags & 0x100) != 0) {
      if (bVar29 != DAT_00cd2c) {
        CC7IC = CC7IC | 0x80;
        return in_r4;
      }
      return in_r4;
    }
    return in_r4;
  case 0x17:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x18:
    if (bVar29 != DAT_00cd2b) {
      CC6IC = CC6IC | 0x80;
    }
    if ((v_pwr_flags & 0x100) != 0) {
      if (bVar29 != DAT_00cd2d) {
        CC5IC = CC5IC | 0x80;
        return in_r4;
      }
      return in_r4;
    }
    return in_r4;
  case 0x19:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x1a:
    if (bVar29 != DAT_00cd2c) {
      CC7IC = CC7IC | 0x80;
    }
    if ((v_pwr_flags & 0x100) != 0) {
      if (bVar29 != v_ign_state) {
        CC4IC = CC4IC | 0x80;
        return in_r4;
      }
      return in_r4;
    }
    return in_r4;
  case 0x1b:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x1c:
    if (bVar29 != DAT_00cd2d) {
      CC5IC = CC5IC | 0x80;
    }
    if (((v_pwr_flags & 0x100) != 0) && (bVar29 != DAT_00cd2b)) {
      CC6IC = CC6IC | 0x80;
    }
    return in_r4;
  case 0x1d:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x1e:
  case 0x24:
    goto switchD_0a0736_caseD_34;
  case 0x1f:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x20:
  case 0x22:
    goto switchD_0a0736_caseD_36;
  case 0x21:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x23:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x25:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x26:
    if ((DAT_00fd88 & 0x1000) != 0) {
      CCM1 = uVar8 | 0xff;
      P2 = P2 & 0xffef;
      DAT_00fd88 = DAT_00fd88 & 0xefff;
      v_ign_state = 10;
      CC4IC = CC4IC | 0x80;
    }
    goto LAB_0a1636;
  case 0x27:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x28:
    if ((DAT_00fd88 & 0x2000) != 0) {
      CCM1 = uVar8 & 0xf0ff | 0xf0;
      P2 = P2 & 0xffbf;
      DAT_00fd88 = DAT_00fd88 & 0xdfff;
      DAT_00cd2b = 10;
      CC6IC = CC6IC | 0x80;
    }
    goto LAB_0a1636;
  case 0x29:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x2a:
    if ((DAT_00fd88 & 0x4000) == 0) goto LAB_0a1636;
    CCM1 = uVar8 & 0xfff | 0xf0;
    P2 = P2 & 0xff7f;
    DAT_00fd88 = DAT_00fd88 & 0xbfff;
    DAT_00cd2c = 10;
    goto code_r0x0a161e;
  case 0x2b:
    goto switchD_0a0736_caseD_41;
  case 0x2c:
    if ((DAT_00fd88 & 0x8000) != 0) {
      CCM1 = uVar8 | 0xf0;
      P2 = P2 & 0xffdf;
      DAT_00fd88 = DAT_00fd88 & 0x7fff;
      DAT_00cd2d = 10;
      CC5IC = CC5IC | 0x80;
    }
    goto LAB_0a1636;
  case 0x2d:
    return (ushort *)0x7fff;
  case 0x2e:
    *(ushort *)((short)register0x0000 + -10) = 0xf304;
    DAT_00a000 = (ushort *)((short)register0x0000 + -10);
    SSCTB = DAT_070d78;
    v_ext_latch = v_ext_latch & 0xffdf;
    S0BG = 0x17;
    T6IC = T6IC | 0xc0;
    SSCEIC = (SSCEIC | 0xc0) & 0xffbf | 0xc0;
    SSCCON = SSCCON & 0x20e8 | 0xc67f;
    P3 = P3 & 0xdfff | 0x2000;
    DP3 = DP3 | 0x2000;
    return in_r4;
  case 0x2f:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x30:
    if ((v_mon_status & 0x2000) != 0) {
      SSCTB = 0xff;
      S0BG = 0x2f;
      SSCTIC = SSCTIC | 0xc0;
      SSCEIC = (SSCEIC | 0xc0) & 0xffbf | 0xc0;
      SSCCON = SSCCON & 0x20b8 | 0xdf7f;
      return in_r4;
    }
    SSCEIC = SSCEIC | 0xc0;
    P3 = P3 | 0x100;
    DP3 = DP3 & 0xddff | 0x100;
    S0BG = 0x2f;
    SSCCON = SSCCON & 0x20b8 | 0x1f7f;
    puVar13 = (ushort *)0xcd86;
  case 0xf0:
    DAT_00a000 = (ushort *)&c_ign_postcut_passes;
    SSCCON = SSCCON | 0x8000;
    SSCEIC = SSCEIC & 0xffbf | 0xc0;
    SSCRIC = 0x78;
    SSCTIC = 0xf9;
    PECC1 = 0x509;
    PECC0 = 0x309;
    v_mon_status = v_mon_status | 0x200;
    v_ext_latch = v_ext_latch & 0xffbf;
    DAT_00fce4 = (undefined1 *)puVar13;
    DAT_00fce2 = 0xcd7d;
    DAT_00cf14 = (char)((DAT_00f9ba & 0x3ff) >> 2);
    DAT_000307 = 0xf304;
    return in_r4;
  case 0x31:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x32:
    *(ushort *)((short)register0x0000 + -10) = 0xf304;
    DAT_00a000 = (ushort *)((short)register0x0000 + -10);
    SSCTB = DAT_070d9d;
    v_ext_latch = v_ext_latch & 0xfff7;
    S0BG = 0x17;
    T6IC = T6IC | 0xc0;
    SSCEIC = (SSCEIC | 0xc0) & 0xffbf | 0xc0;
    SSCCON = SSCCON & 0x20f8 | 0xc67f;
    P3 = P3 & 0xdfff | 0x2000;
    DP3 = DP3 | 0x2000;
    return (ushort *)0xcd8f;
  case 0x33:
    iVar33 = lib_sub_sat_s32(in_MDL >> 8 | param_4 << 8,param_4 >> 8);
    puVar34 = (ushort *)(iVar33 >> 6);
    v_mon_tq_permitted = (ushort *)puVar34;
    puVar26 = v_mon_tq_permitted;
    if ((int)puVar34 < 1) {
      v_mon_tq_permitted = (ushort *)0x0;
    }
    else if ((short)(ushort)(v_mon_tq_permitted != (ushort *)0xffff) <=
             (short)((uint)puVar34 >> 0x10)) {
      v_mon_tq_permitted = (ushort *)0xffff;
    }
    DAT_00e5f2 = ~(ushort)v_mon_tq_permitted;
    v_mon_perm_tq_b = (byte)unaff_r9;
    DAT_00cba0 = ~(byte)unaff_r9;
    v_mon_perm_hold = 0;
    DAT_00cb9f = 0xff;
    v_mon_flow_cnt3 = v_mon_flow_cnt3 * '\x02';
    return puVar26;
  case 0x34:
    DP3 = DP3 | 0x2000;
    S0BG = 0x17;
    SSCCON = SSCCON & 0x20f8 | 0xc67f;
    SSCEIC = (SSCEIC | 0xc0) & 0xffbf | 0xc0;
    P3 = P3 & 0xdfff | 0x2000;
    v_ext_latch = v_ext_latch & 0xffef;
    DAT_00a000 = (ushort *)((short)register0x0000 + -10);
    *(ushort *)((short)register0x0000 + -10) = 0xf304;
  case 200:
    SSCTB = DAT_070db9;
    T6IC = T6IC | 0xc0;
    return (ushort *)0xcdab;
  case 0x35:
    DAT_00c74a = (char)in_r1;
    if ((((DAT_00fd2c & 0x10) == 0) && ((DAT_00fd2c & 1) == 0)) &&
       (((DAT_00fd2a & 0x100) == 0 && (((DAT_00fd2c & 2) == 0 && ((DAT_00fd2a & 0x4000) == 0)))))) {
      DAT_00fd2a = DAT_00fd2a | 0x4000;
      *(short *)((short)register0x0000 + -8) = DAT_00f656 * 10;
      uVar24 = DAT_00d0fc;
      if (DAT_00d0fc <= (ushort)(DAT_00f656 * 10)) {
        uVar24 = *(ushort *)((short)register0x0000 + -8);
      }
      DAT_00d0fa = lib_sub_sat_u16(c_ac_wot_time,uVar24);
    }
    if (DAT_00c749 != '\0') {
      DAT_00c749 = DAT_00c749 + -1;
    }
    if (DAT_00d0fa != 0) {
      DAT_00d0fa = DAT_00d0fa - 1;
    }
    if (DAT_00d0fe == 0) {
      uVar24 = DAT_00fd2c & 0xfffe;
      if (((DAT_00fd2c & 0x10) != 0) && (v_pedal_pos < c_ac_wot_ped_off)) {
        uVar24 = DAT_00fd2c & 0xffee;
      }
    }
    else {
      DAT_00d0fe = DAT_00d0fe + -1;
      uVar24 = DAT_00fd2c;
    }
    DAT_00fd2c = uVar24;
    if (((((DAT_00fd2a & 0x4000) != 0) && (v_pedal_pos < c_ac_wot_ped_off)) && (DAT_00c74a == '\0'))
       && (DAT_00c749 == '\0')) {
      DAT_00c749 = c_ac_wot_hold;
    }
    if (((v_pedal_pos < c_ac_wot_ped_off) && (DAT_00c74a != '\0')) && (DAT_00c749 == '\0')) {
      DAT_00d0fa = 0;
    }
    if ((DAT_00d0fa == 0) && ((DAT_00fd2a & 0x4000) != 0)) {
      DAT_00fd2a = DAT_00fd2a & 0xbfff;
      DAT_00d0fe = c_ac_wot_lock;
      DAT_00fd2c = DAT_00fd2c | 0x11;
    }
    if (((DAT_00d0fe == 0) && (DAT_00d0fa == 0)) && ((DAT_00fd2c & 0x10) == 0)) {
      DAT_00fd2c = DAT_00fd2c & 0xfffb;
    }
    lib_axis_set_a_u8(3,0x1d,v_rpm32);
    if (((((DAT_00fd2c & 8) == 0) && ((v_eng_flags & 2) == 0)) &&
        (((v_eng_flags & 1) == 0 &&
         ((v_vehicle_speed < c_ac_pullaway_kmh &&
          (bVar23 = lib_split1d_u8(0x31eb,0x1d), bVar23 < v_pedal_pos)))))) &&
       ((c_ac_pullaway_manual_only == '\0' ||
        ((c_ac_pullaway_manual_only != '\0' && (v_trans_mode == '\0')))))) {
      DAT_00fd2c = DAT_00fd2c | 8;
      DAT_00c74b = '\0';
      DAT_00d0fc = 0;
      DAT_00d100 = 0;
    }
    if ((DAT_00fd2c & 8) != 0) {
      DAT_00c74c = DAT_00c74b;
      if (((((DAT_00fd2c & 0x20) == 0) && ((DAT_00fd2c & 2) == 0)) && ((DAT_00fd2a & 0x100) == 0))
         && (((DAT_00fd2c & 1) == 0 && ((DAT_00fd2a & 0x8000) == 0)))) {
        DAT_00fd2a = DAT_00fd2a | 0x8000;
        *(short *)((short)register0x0000 + -6) = DAT_00f656 * 10;
        uVar24 = DAT_00d0fa;
        if (DAT_00d0fa <= (ushort)(DAT_00f656 * 10)) {
          uVar24 = *(ushort *)((short)register0x0000 + -6);
        }
        DAT_00d0fc = lib_sub_sat_u16(c_ac_pullaway_time,uVar24);
      }
      if (DAT_00c74b != '\0') {
        DAT_00c74b = DAT_00c74b + -1;
      }
      if (DAT_00d0fc != 0) {
        DAT_00d0fc = DAT_00d0fc - 1;
      }
      if (DAT_00d100 == 0) {
        uVar24 = DAT_00fd2c & 0xfffd;
        uVar32 = DAT_00fd2c & 0x20;
        DAT_00fd2c = uVar24;
        if ((uVar32 != 0) &&
           ((bVar23 = lib_split1d_u8((short)&DAT_0731db,0x1d), v_pedal_pos < bVar23 ||
            (c_ac_pullaway_end_kmh < v_vehicle_speed)))) {
          DAT_00fd2c = DAT_00fd2c & 0xffdf;
        }
      }
      else {
        DAT_00d100 = DAT_00d100 + -1;
      }
      if (((((DAT_00fd2a & 0x8000) != 0) && (v_vehicle_speed < c_ac_pullaway_end_kmh)) &&
          (bVar23 = lib_split1d_u8((short)&DAT_0731db,0x1d), v_pedal_pos < bVar23)) &&
         ((DAT_00c74c == '\0' && (DAT_00c74b == '\0')))) {
        DAT_00c74b = c_ac_pullaway_hold;
      }
      bVar23 = lib_split1d_u8((short)&DAT_0731db,0x1d);
      if (((v_pedal_pos < bVar23) || (c_ac_pullaway_end_kmh < v_vehicle_speed)) &&
         ((DAT_00c74c != '\0' && (DAT_00c74b == '\0')))) {
        DAT_00d0fc = 0;
      }
      if ((DAT_00d0fc == 0) && ((DAT_00fd2a & 0x8000) != 0)) {
        DAT_00fd2a = DAT_00fd2a & 0x7fff;
        DAT_00d100 = c_ac_pullaway_lock;
        DAT_00fd2c = DAT_00fd2c | 0x22;
      }
      if ((c_ac_pullaway_end_kmh < v_vehicle_speed) && ((DAT_00fd2a & 0x8000) != 0)) {
        DAT_00d0fc = 0;
        DAT_00fd2a = DAT_00fd2a & 0x7fff;
        DAT_00d100 = c_ac_pullaway_lock;
        DAT_00fd2c = DAT_00fd2c | 0x22;
      }
      if (((DAT_00d100 == 0) && (DAT_00d0fc == 0)) && ((DAT_00fd2c & 0x20) == 0)) {
        DAT_00fd2c = DAT_00fd2c & 0xfff7;
      }
    }
    if ((v_trans_mode == '\x01') || (v_trans_mode == '\x03')) {
      if ((v_vehicle_speed < 0x14) && ((0xf2 < v_pedal_pos && (v_veh_accel < 0x1b)))) {
        v_ac_flags = v_ac_flags | 0x200;
      }
      if (((0x19 < v_vehicle_speed) || (v_pedal_pos < 0xea)) || (0x29 < v_veh_accel)) {
        v_ac_flags = v_ac_flags & 0xfdff;
      }
      if (((c_ac_lowspd_wot_iat < v_iat) && (v_vehicle_speed < c_ac_lowspd_wot_kmh)) &&
         ((c_ac_lowspd_wot_ped < v_pedal_pos &&
          ((v_rpm32 < c_ac_lowspd_wot_rpm32 && ((DAT_00fd2a & 0x100) == 0)))))) {
        v_ac_flags = v_ac_flags | 0x40;
      }
      else {
        if (c_ac_lowspd_wot_iat_off <= v_iat) {
LAB_0aeb74:
          if ((v_vehicle_speed <= c_ac_lowspd_wot_kmh_off) &&
             ((c_ac_lowspd_wot_ped_off <= v_pedal_pos && (v_rpm32 <= c_ac_lowspd_wot_rpm32_off))))
          goto LAB_0aeb94;
        }
LAB_0aeb92:
        v_ac_flags = v_ac_flags & 0xffbf;
      }
    }
    else {
      uVar24 = v_ac_flags & 0xfdff;
      if ((((c_ac_lowspd_wot_iat < v_iat) || (c_ac_lowspd_wot_pac < v_ac_pressure)) &&
          (v_vehicle_speed < c_ac_lowspd_wot_kmh)) &&
         ((c_ac_lowspd_wot_ped < v_pedal_pos && (v_rpm32 < c_ac_lowspd_wot_rpm32)))) {
        uVar32 = v_ac_flags & 0x40;
        v_ac_flags = uVar24;
        if (uVar32 == 0) {
          DAT_00fd2a = DAT_00fd2a | 0x200;
          DAT_00f64c = (ushort)c_ac_lowspd_wot_time;
          v_ac_flags = uVar24 | 0x40;
        }
      }
      else {
        v_ac_flags = uVar24;
        if ((DAT_00fd2a & 0x200) == 0) {
          if ((c_ac_lowspd_wot_iat_off <= v_iat) && (c_ac_lowspd_wot_pac_off <= v_ac_pressure))
          goto LAB_0aeb74;
          goto LAB_0aeb92;
        }
      }
    }
LAB_0aeb94:
    if (((v_ac_flags & 1) != 0) && ((DAT_00fd2c & 0x40) == 0)) {
      uVar24 = lib_map2d_u16_x8y16(0x8bac,v_rpm32,v_air_p_amb);
      if (uVar24 < v_booster_p) {
        if (c_ac_load_cutout_delay == 0) {
          ac_load_cutout_check();
        }
        else if (DAT_00f65a == 0) {
          DAT_00f65a = (ushort)c_ac_load_cutout_delay;
        }
      }
      else {
        DAT_00f65a = 0;
      }
    }
    if ((DAT_00fd74 & 0x1000) != 0) {
      if (((((((DAT_00fd2a & 0x2000) != 0) || ((v_pwr_flags & 0x800) == 0)) &&
            (v_ac_state != '\x02')) &&
           (((v_eng_flags2 & 0x2000) != 0 && (((DAT_00fd2a & 0x800) == 0 || (DAT_00c742 != '\x03')))
            ))) && (((DAT_00fd2a & 0x1000) == 0 || (DAT_00c743 != '\x03')))) &&
         (((v_ac_flags & 1) != 0 || (v_rpm32 < c_ac_rpm32_max)))) goto LAB_0aec14;
      goto LAB_0aec34;
    }
LAB_0aecf8:
    if (((((((v_ac_flags & 0x1000) == 0) || ((v_eng_flags & 2) != 0)) || ((v_eng_flags & 1) != 0))
         || (((v_ac_flags & 8) != 0 || ((v_ac_flags & 4) != 0)))) ||
        ((((v_ac_flags & 0x100) != 0 || (((v_ac_flags & 0x10) != 0 || ((DAT_00fd2a & 0x10) != 0))))
         || (((v_ac_flags & 0x200) != 0 ||
             ((((((v_ac_flags & 0x80) != 0 || ((v_ac_flags & 0x40) != 0)) ||
                ((DAT_00fd2c & 0x40) != 0)) ||
               (((DAT_00fd2a & 0x4000) != 0 || ((DAT_00fd2a & 0x8000) != 0)))) ||
              (((DAT_00fd2a & 0x400) != 0 ||
               (((v_ac_flags & 1) == 0 && (c_ac_rpm32_max <= v_rpm32)))))))))))) ||
       (((v_ac_flags & 1) == 0 && ((DAT_00fd30 & 4) != 0)))) {
      DAT_00fd2a = DAT_00fd2a & 0xfff7;
    }
    else {
      DAT_00fd2a = DAT_00fd2a | 8;
    }
    if ((DAT_00fd30 & 4) == 0) {
      if ((DAT_00fd2a & 8) == 0) {
        if ((DAT_00fd74 & 0x1000) == 0) {
          DAT_00f5fa = 0;
          DAT_00f5fc = 0;
          v_ac_flags = v_ac_flags & 0xf3ff;
          DAT_00f5fe = 0;
LAB_0aedd4:
          ac_relay_set(0);
        }
      }
      else if ((DAT_00fd74 & 0x1000) == 0) {
        if (v_ac_state == '\x01') {
          if ((((v_ac_flags & 0x800) == 0) && ((v_ac_flags & 1) == 0)) &&
             ((v_ac_flags & 0x400) == 0)) {
            if (c_ac_relay_on_delay == 0) {
              ac_relay_set(1);
            }
            else {
              DAT_00f5fa = (ushort)c_ac_relay_on_delay;
              v_ac_flags = v_ac_flags | 0x400;
            }
            if (c_ac_on_flag_delay == 0) {
              DAT_00fd2a = DAT_00fd2a | 0x20;
            }
            else {
              DAT_00f5fe = (ushort)c_ac_on_flag_delay;
            }
          }
        }
        else if (((v_ac_flags & 0x800) == 0) && ((v_ac_flags & 1) != 0)) {
          if (c_ac_relay_off_delay == 0) goto LAB_0aedd4;
          DAT_00f5fc = (ushort)c_ac_relay_off_delay;
          v_ac_flags = v_ac_flags | 0x800;
        }
        else if ((v_ac_flags & 0x400) != 0) {
          DAT_00f5fa = 0;
          v_ac_flags = v_ac_flags & 0xfbff;
          DAT_00f5fe = 0;
        }
      }
    }
    else {
      DAT_00f5fa = 0;
      DAT_00f5fc = 0;
      DAT_00f5fe = 0;
      DAT_00fd2a = DAT_00fd2a & 0xffdf | (v_ac_flags & 1) << 5;
      v_ac_flags = v_ac_flags & 0xf3ff;
    }
    DAT_00fd2a = DAT_00fd2a & 0xfbff;
    uVar35 = lib_bitset_u32(0,0,7);
    if (((ushort)uVar35 & DAT_00d34a) == 0 && ((ushort)((uint)uVar35 >> 0x10) & DAT_00d34c) == 0) {
      puVar26 = (ushort *)0x0;
    }
    else {
switchD_0a0736_caseD_19:
      DAT_00d0f8 = (ushort)((uint)uVar35 >> 0x10);
      DAT_00d0f6 = (ushort)uVar35;
      if ((bRam0917eb & v_eng_flags) == 0) {
        DAT_00d0cd = 0;
        DAT_00d0ce = 3;
        puVar26 = (ushort *)diag_devctl_abort_e3(0);
        uVar35 = CONCAT22(DAT_00d0f8,DAT_00d0f6);
      }
      else {
        uVar35 = lib_bitset_u32(0,0,7);
        DAT_00d0f8 = (ushort)((uint)uVar35 >> 0x10);
        DAT_00d0f6 = (ushort)uVar35;
        if ((DAT_00d0f6 & DAT_00d34e) == 0 && (DAT_00d0f8 & DAT_00d350) == 0) {
          puVar26 = (ushort *)ac_relay_set(0);
          uVar35 = CONCAT22(DAT_00d0f8,DAT_00d0f6);
        }
        else {
          puVar26 = (ushort *)ac_relay_set(1);
          uVar35 = CONCAT22(DAT_00d0f8,DAT_00d0f6);
        }
      }
    }
    DAT_00d0f8 = (ushort)((uint)uVar35 >> 0x10);
    DAT_00d0f6 = (ushort)uVar35;
    DAT_00fd2a = DAT_00fd2a & 0xdfff | ((v_pwr_flags & 0x800) >> 0xb) << 0xd;
    DAT_00c746 = (undefined1)DAT_00f5fa;
    DAT_00c747 = (undefined1)DAT_00f5fc;
    DAT_00c748 = (undefined1)DAT_00f5fe;
    return puVar26;
  case 0x36:
    *(ushort *)((short)register0x0000 + -10) = 0xf304;
    if (unaff_r6 == (ushort *)&DAT_070001) {
      if ((char)in_r2 != (char)((char)((ushort)in_r2 >> 8) + SSCRB)) {
        v_mon_status = v_mon_status | 0x4000;
      }
      v_spi_req = v_spi_req & 0x7fff;
      DAT_00fd92 = DAT_00fd92 & 0xefff;
      T6IC = T6IC & 0xff3f | 0xc0;
      v_ext_latch = v_ext_latch | 0x20;
    }
    else {
      *(ushort *)((short)register0x0000 + -10) = *(ushort *)((short)register0x0000 + -10);
      SSCTB = *(undefined1 *)((uint3)((ushort)in_r3 & 0x3fff) + 0x70000);
      v_ext_latch = v_ext_latch & 0xffdf;
    }
    DAT_00a000 = (ushort *)((short)register0x0000 + -10);
    return in_r4;
  case 0x37:
    return in_r4;
  case 0x38:
    if ((SSCCON & 0x4000) != 0) {
      if ((v_mon_status & 0x2000) == 0) {
        v_spi_req = v_spi_req & 0xbfff;
      }
      else {
        v_mon_status = v_mon_status & 0xdfff;
      }
      P3 = P3 | 0x2200;
      DP3 = DP3 & 0xfeff | 0x2200;
      v_spi_dev_mask = ~DAT_00f90c;
      v_ext_latch = v_ext_latch | 0x40;
      puVar14 = (undefined1 *)(v_spi_dev_mask - 2);
      *(undefined2 *)(v_spi_dev_mask - 2) = 0xf304;
      DAT_00a000 = (ushort *)puVar14;
      DAT_00fd92 = DAT_00fd92 & 0xefff;
      T6IC = T6IC & 0xff3f | 0xc0;
      return in_r4;
    }
    SSCRIC = 0x69;
    v_mon_status = v_mon_status & 0xfdff;
    __atomic(1);
    SSCEIC = SSCEIC | 0xc0;
  case 0xca:
    SSCCON = SSCCON & 0x7fff | 0xc000;
    SSCEIC = SSCEIC & 0xffbf | 0xc0;
    SSCTIC = SSCTIC | 0xc0;
    SSCTB = 0xff;
    return in_r4;
  case 0x39:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x3a:
    v_ext_latch = v_ext_latch | 8;
    DAT_00a000 = (ushort *)((short)register0x0000 + -10);
    *(ushort *)((short)register0x0000 + -10) = 0xf304;
    uVar31 = *(ushort *)((short)register0x0000 + -10);
    *(char *)((uint3)((ushort)in_r4 & 0x3fff) + 0x70000) = SSCRB;
    if (unaff_r6 == (ushort *)&DAT_070001) {
      DAT_00fd92 = DAT_00fd92 & 0xcfff;
      v_spi_req = v_spi_req & 0xdfff;
      T6IC = T6IC & 0xff3f | 0xc0;
      return in_r4;
    }
    *(ushort *)((short)register0x0000 + -10) = uVar31;
    DAT_00a000 = (ushort *)((short)register0x0000 + -10);
    SSCTB = *(undefined1 *)((uint3)((short)in_r3 + 1U & 0x3fff) + 0x70000);
    v_ext_latch = v_ext_latch & 0xfff7;
    return (ushort *)((short)in_r4 + 1);
  case 0x3b:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x3c:
    v_ext_latch = v_ext_latch | 0x10;
    DAT_00a000 = (ushort *)((short)register0x0000 + -10);
    *(ushort *)((short)register0x0000 + -10) = 0xf304;
    uVar31 = *(ushort *)((short)register0x0000 + -10);
    *(char *)((uint3)((ushort)in_r4 & 0x3fff) + 0x70000) = SSCRB;
    if (unaff_r6 == (ushort *)&DAT_070001) {
      DAT_00fd92 = DAT_00fd92 & 0xefff;
      v_sys_flags = v_sys_flags & 0xfffb;
      v_spi_req = v_spi_req & 0xefff;
      T6IC = T6IC & 0xff3f | 0xc0;
      return in_r4;
    }
    *(ushort *)((short)register0x0000 + -10) = uVar31;
    DAT_00a000 = (ushort *)((short)register0x0000 + -10);
    SSCTB = *(undefined1 *)((uint3)((short)in_r3 + 1U & 0x3fff) + 0x70000);
    v_ext_latch = v_ext_latch & 0xffef;
    return (ushort *)((short)in_r4 + 1);
  case 0x3d:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x3e:
    v_ext_latch = v_ext_latch | 0x20;
    puVar15 = (ushort *)((short)register0x0000 + -10);
    *(ushort *)((short)register0x0000 + -10) = 0xf304;
  case 0xd4:
    v_spi_req = v_spi_req & 0x7fff | 0x80;
    DAT_00fd92 = DAT_00fd92 & 0xefff;
    T6IC = T6IC & 0xff3f | 0xc0;
    DAT_00a000 = puVar15;
LAB_0a1ab8:
    __atomic(1);
    SSCCON = SSCCON & 0xf0ff;
    return in_r4;
  case 0x3f:
    uVar24 = (ushort)unaff_r9 & 0xfffe | (v_mon_faults_c & 0x400) >> 10;
    bVar23 = (byte)(v_mon_faults_c >> 8);
    if ((bool)((bVar23 & 4) >> 2 ^ ((byte)(v_mon_faults_cpl >> 8) & 8) >> 3 ^ 1)) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
    if (v_mon_pedal != (byte)~DAT_00c1ec) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
    uVar32 = (v_mon_faults_cpl & 0x400) >> 10 ^ 1;
    PSW = uVar7 & 0xfbf | 0x9000 | uVar32 << 6;
    if ((bool)((bVar23 & 2) >> 1 ^ (byte)uVar32)) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
    if ((v_mon_enable & 0x10) == 0) goto LAB_0a57c8;
    uVar31 = lib_sub_sat_u16(DAT_00f9bc & 0x3ff,c_mon_app1_offset);
    puVar26 = (ushort *)lib_mul_u16_u8_shr8(uVar31,c_mon_app1_gain);
    if ((ushort *)((short)&c_cam_in_mon_win_lo + 1) < puVar26) {
      puVar26 = (ushort *)&c_ign_blend_in_lo;
    }
    bVar23 = (byte)puVar26;
    v_mon_app1 = bVar23;
    uVar31 = lib_sub_sat_u16(DAT_00f9ba & 0x3ff,c_mon_app2_offset);
    in_r4 = (ushort *)lib_mul_u16_u8_shr7_sat(uVar31,c_mon_app2_gain);
    puVar30 = in_r4;
    if ((ushort *)((short)&c_cam_in_mon_win_lo + 1) < in_r4) {
      puVar30 = (ushort *)&c_ign_blend_in_lo;
    }
    bVar29 = (byte)puVar30;
    v_mon_app2 = bVar29;
    if (c_mon_pedal_rpm_min <= v_mon_rpm) {
      if ((((DAT_00fda4 & 0x400) != 0) ||
          (bVar20 = (byte)(DAT_00fda4 >> 8), (bool)((bVar20 & 2) >> 1 | (bVar20 & 8) >> 3))) ||
         (bVar20 = (byte)(v_mon_enable >> 8), (bool)((bVar20 & 2) >> 1 | (bVar20 & 4) >> 2))) {
        uVar24 = 1;
      }
      else {
        if (puVar26 < puVar30) {
          lib_axis_set_a_u8((short)&ax_mon_pedal_tol,0x1c,puVar26);
        }
        else {
          lib_axis_set_a_u8((short)&ax_mon_pedal_tol,0x1c,puVar30);
        }
        uVar31 = lib_absdiff_u8(puVar26,puVar30);
        *(undefined2 *)((short)register0x0000 + -10) = uVar31;
        bVar20 = lib_split1d_u8(0x28e7,0x1f);
        if (bVar20 < (byte)*(ushort *)((short)register0x0000 + -10)) {
          in_r4 = (ushort *)mon_cnt_inc(0xc1ed,0xc1ee,c_mon_pedal_step,c_mon_pedal_limit);
          uVar24 = uVar24 | (PSW & 0x40) >> 6;
        }
        else {
          in_r4 = (ushort *)mon_cnt_dec(0xc1ed,0xc1ee);
        }
        if (uVar24 != 0) {
          v_mon_faults_c = v_mon_faults_c | 0x200;
          v_mon_faults_cpl = v_mon_faults_cpl & 0xfbff;
        }
      }
    }
    if (uVar24 != 0) {
      if ((v_mon_enable & 0x100) == 0) {
        bVar20 = (byte)(DAT_00fda4 >> 8);
        bVar6 = (byte)(v_mon_enable >> 8);
        if ((bool)((bVar20 & 8) >> 3 | (bVar6 & 4) >> 2)) {
          if ((bool)((bVar20 & 2 | bVar6 & 2) >> 1)) goto LAB_0a575c;
        }
        else if (((bool)((bVar20 & 2 | bVar6 & 2) >> 1)) || (puVar30 <= puVar26)) {
          if (c_mon_pedal_limp_max <= bVar29) {
            puVar30 = (ushort *)(ushort)c_mon_pedal_limp_max;
          }
          puVar26 = (ushort *)((ushort)puVar30 & 0xff);
          goto LAB_0a578e;
        }
        if (c_mon_pedal_limp_max <= bVar23) {
          bVar23 = c_mon_pedal_limp_max;
        }
        puVar26 = (ushort *)(ushort)bVar23;
      }
      else {
LAB_0a575c:
        puVar26 = (ushort *)0x0;
      }
    }
LAB_0a578e:
    v_mon_faults_c = v_mon_faults_c & 0xfbff | ((PSW & 8) >> 3 ^ 1) << 10;
    v_mon_faults_cpl = v_mon_faults_cpl & 0xf7ff | ((PSW & 8) >> 3) << 0xb;
    uVar24 = (PSW & 8) >> 3 ^ 1;
    PSW = PSW & 0xffbf | uVar24 << 6;
    if ((bool)(((byte)(v_mon_faults_c >> 8) & 4) >> 2 ^ (byte)uVar24)) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
    v_mon_pedal = (byte)puVar26;
    DAT_00c1ec = ~v_mon_pedal;
LAB_0a57c8:
    v_mon_flow_cnt1 = v_mon_flow_cnt1 << 1;
    return in_r4;
  case 0x40:
    v_spi_req = v_spi_req | 0x40;
    v_wdm_spi_err = (byte)(SSCCON >> 8) & 0xf;
    DAT_00e7e5 = v_wdm_spi_err + 0x6d;
    goto LAB_0a1ab8;
  case 0x41:
    DAT_00fd00 = DAT_00fd00 | 0x8000;
    goto LAB_0a7012;
  case 0x42:
    v_ext_latch = v_ext_latch | 8;
    DAT_00a000 = (ushort *)((short)register0x0000 + -10);
    *(ushort *)((short)register0x0000 + -10) = 0xf304;
    v_spi_req = v_spi_req & 0xdfff | 0x20;
    T6IC = T6IC & 0xff3f | 0xc0;
    DAT_00fd92 = DAT_00fd92 & 0xcfff;
    goto LAB_0a1ab8;
  case 0x43:
    if ((v_ccp_res_unlocked & 2) == 0) {
      DAT_00f9db = '3';
    }
    else {
      in_r4 = (ushort *)ccp_daq_list_index(DAT_00f9d2);
      uVar24 = (ushort)in_r4 & 0xff;
      if (uVar24 < 6) {
        (&v_ccp_daq_lists)[uVar24 << 3] = 0;
        uVar32 = uVar24 * 6;
        *(ushort *)register0x0000 = uVar32;
        in_r4 = (ushort *)
                ccp_odt_clear(*(undefined2 *)((uint3)uVar32 + 0x90880),
                              *(undefined1 *)((uint3)uVar32 + 0x90882),
                              *(undefined1 *)((uint3)uVar32 + 0x90883));
        v_ccp_daq_cfg = v_ccp_daq_cfg | 1 << uVar24;
        DAT_00f9dd = *(undefined1 *)((uint3)*(ushort *)register0x0000 + 0x90882);
        DAT_00f9de = *(undefined1 *)((uint3)*(ushort *)register0x0000 + 0x90883);
      }
      else {
        DAT_00f9de = 0;
        DAT_00f9dd = 0;
      }
      DAT_00f9e2 = '\x05';
    }
    if (DAT_00f9db != '\0') {
      DAT_00f9e2 = '\x03';
    }
    v_ccp_crm = 0xff;
    DAT_00f9dc = DAT_00f9d1;
    if (DAT_00f9e2 != '\0') {
      (&v_sched_q3)[v_sched_q3_wr] = 0x66;
      v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
      if (v_sched_q3_wr == v_sched_q3_rd) {
        v_sys_flags = v_sys_flags | 0x1000;
        v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
      }
    }
    return in_r4;
  case 0x44:
    v_ext_latch = v_ext_latch | 0x10;
    DAT_00a000 = (ushort *)((short)register0x0000 + -10);
    *(ushort *)((short)register0x0000 + -10) = 0xf304;
    v_spi_req = v_spi_req & 0xefff | 0x10;
    DAT_00fd92 = DAT_00fd92 & 0xefff;
    T6IC = T6IC & 0xff3f | 0xc0;
    v_sys_flags = v_sys_flags & 0xfffb;
    goto LAB_0a1ab8;
  case 0x45:
    v_mon_demand = 0;
    DAT_00cba1 = 0xff;
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    return in_r4;
  case 0x46:
    v_adc_inj_req = v_adc_inj_req | 0x2000;
    __atomic(3);
    if ((v_sys_flags & 0x4000) == 0) {
      v_sys_flags = v_sys_flags | 0x4000;
      ADEIC = ADEIC | 0x80;
    }
    DAT_00cd18 = 2;
    break;
  case 0x47:
    lib_axis_set_a_u16(param_3 + -0x4000);
    puVar26 = (ushort *)lib_split1d_u16(0x978,0x1e);
    if (puVar26 <= DAT_00cf90) {
      puVar26 = (ushort *)lib_sub_sat_u16(DAT_00cf90,c_misf_rb_tmr_dec);
    }
    puVar34 = (ushort *)CONCAT22(DAT_00cf94,puVar26);
    if (puVar26 == (ushort *)0x0) {
      v_mon_faults_b = v_mon_faults_b & 0xfffe;
    }
    else {
      v_mon_faults_b = v_mon_faults_b | 1;
    }
    DAT_00cf90 = puVar26;
    if (((v_mon_faults_b & 1) == 0) &&
       (((v_mon_flags_1 & 0x8000) == 0 || ((v_drv_flags2 & 0x1000) != 0)))) {
      v_mon_faults_a = v_mon_faults_a & 0x7fff;
      puVar34 = (ushort *)
                lib_pt1_hl32(_DAT_00cf92,DAT_00cf94,DAT_00cf8c,(ushort)c_misf_rb_out_k << 8);
      _DAT_00cf92 = SUB42(puVar34,0);
    }
    else {
      v_mon_faults_a = v_mon_faults_a | 0x8000;
    }
    DAT_00cf94 = (undefined2)((uint)puVar34 >> 0x10);
    v_misf_rough_blend = DAT_00cf94;
    return (ushort *)puVar34;
  case 0x48:
    DAT_00f692 = DAT_00f9a6;
    DAT_00cd19 = DAT_00cd1a;
    P2 = P2 & 0xfdff;
    DAT_00cd18 = 4;
    break;
  case 0x49:
    DAT_00d022 = 2;
    return in_r4;
  case 0x4a:
    DAT_00cd19 = DAT_00cd19 + -1;
    if (DAT_00cd19 == '\0') {
      v_adc_inj_req = v_adc_inj_req | 0x2000;
      __atomic(3);
      if ((v_sys_flags & 0x4000) == 0) {
        v_sys_flags = v_sys_flags | 0x4000;
        ADEIC = ADEIC | 0x80;
      }
      DAT_00cd18 = 6;
    }
    break;
  case 0x4b:
    DAT_00f454 = 2;
    return in_r4;
  case 0x4c:
    DAT_00f694 = DAT_00f9a6;
    DAT_00cd19 = DAT_00cd1b;
    P2 = P2 | 0x200;
    DAT_00cd18 = 8;
    break;
  case 0x4d:
    if ((((ushort)param_1 & 0x8000) == 0) && (((ushort)param_1 & 0x4000) == 0)) {
      if ((DAT_00fd2c & 0x2000) == 0) {
        DAT_00c753 = '\0';
      }
      v_brake_pair_state = 0;
    }
    else {
      if ((((ushort)param_1 & 0x8000) != 0) && (((ushort)param_1 & 0x4000) != 0)) {
        if ((DAT_00fd2c & 0x2000) != 0) {
          DAT_00c750 = '\0';
        }
        v_brake_pair_state = 1;
        return in_r4;
      }
      if (((((ushort)param_1 & 0x8000) != 0) && (((ushort)param_1 & 0x4000) == 0)) &&
         (DAT_00d108 == 0)) {
        if ((DAT_00fd2c & 0x2000) == 0) {
          DAT_00c753 = DAT_00c753 + '\x01';
        }
        else {
          DAT_00c750 = DAT_00c750 + '\x01';
        }
        v_brake_pair_state = 4;
        return in_r4;
      }
    }
    return in_r4;
  case 0x4e:
    DAT_00cd19 = DAT_00cd19 + -1;
    if (DAT_00cd19 == '\0') {
      v_adc_inj_req = v_adc_inj_req | 0x2000;
      __atomic(3);
      if ((v_sys_flags & 0x4000) == 0) {
        v_sys_flags = v_sys_flags | 0x4000;
        ADEIC = ADEIC | 0x80;
      }
      DAT_00cd18 = 10;
    }
    break;
  case 0x4f:
    goto switchD_0a0736_caseD_65;
  case 0x50:
    v_nvm_flags = v_nvm_flags & 0xdfff;
    DAT_00cd18 = 0;
    break;
  case 0x51:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x52:
    v_adc_inj_req = v_adc_inj_req | 0x4000;
    __atomic(3);
    if ((v_sys_flags & 0x4000) == 0) {
      v_sys_flags = v_sys_flags | 0x4000;
      ADEIC = ADEIC | 0x80;
    }
    DAT_00cd1c = 2;
    goto LAB_0a1dc2;
  case 0x53:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x54:
    DAT_00f696 = DAT_00f9a4;
    DAT_00cd1d = DAT_00cd1e;
    P2 = P2 & 0xfeff;
    DAT_00cd1c = 4;
    goto LAB_0a1dc2;
  case 0x55:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x56:
    DAT_00cd1d = DAT_00cd1d + -1;
    if (DAT_00cd1d == '\0') {
      v_adc_inj_req = v_adc_inj_req | 0x4000;
      __atomic(3);
      if ((v_sys_flags & 0x4000) == 0) {
        v_sys_flags = v_sys_flags | 0x4000;
        ADEIC = ADEIC | 0x80;
      }
      DAT_00cd1c = 6;
    }
    goto LAB_0a1dc2;
  case 0x57:
  case 0xe1:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x58:
    DAT_00f698 = DAT_00f9a4;
    DAT_00cd1d = DAT_00cd1f;
    P2 = P2 | 0x100;
    DAT_00cd1c = 8;
    goto LAB_0a1dc2;
  case 0x59:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x5a:
    DAT_00cd1d = DAT_00cd1d + -1;
    if (DAT_00cd1d == '\0') {
      v_adc_inj_req = v_adc_inj_req | 0x4000;
      __atomic(3);
      if ((v_sys_flags & 0x4000) == 0) {
        v_sys_flags = v_sys_flags | 0x4000;
        ADEIC = ADEIC | 0x80;
      }
      DAT_00cd1c = 10;
    }
    goto LAB_0a1dc2;
  case 0x5b:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x5c:
    v_nvm_flags = v_nvm_flags & 0xbfff;
    DAT_00cd1c = 0;
    goto LAB_0a1dc2;
  case 0x5d:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x5e:
    uVar24 = 0x493e - v_o2h_front_pwm_out;
    if (uVar24 < v_o2h_rear_pwm_out) {
      v_crk_flags = v_crk_flags | 4;
      uVar32 = uVar24;
      uVar24 = v_o2h_rear_pwm_out;
    }
    else {
      v_crk_flags = v_crk_flags & 0xfffb;
      uVar32 = v_o2h_rear_pwm_out;
    }
    if ((ushort)((short)T1 - (short)CC8) < uVar32) {
      *(ushort *)((short)register0x0000 + -10) = 0xf304;
      v_ext_latch = v_ext_latch & 0xfbff | 0x100;
      *(ushort *)((short)register0x0000 + -10) = *(ushort *)((short)register0x0000 + -10);
    }
    else {
      __atomic(1);
      CC8IC = CC8IC & 0xff7f | 0x80;
      if ((v_crk_flags & 4) == 0) {
        *(ushort *)((short)register0x0000 + -10) = 0xf304;
        if (uVar24 >> 3 == 0) {
          v_ext_latch = v_ext_latch & 0xfeff | 0x400;
          *(ushort *)((short)register0x0000 + -10) = *(ushort *)((short)register0x0000 + -10);
        }
        else {
          v_ext_latch = v_ext_latch | 0x500;
          *(ushort *)((short)register0x0000 + -10) = *(ushort *)((short)register0x0000 + -10);
        }
      }
      else {
        *(ushort *)((short)register0x0000 + -10) = 0xf304;
        v_ext_latch = v_ext_latch & 0xfaff;
        *(ushort *)((short)register0x0000 + -10) = *(ushort *)((short)register0x0000 + -10);
      }
    }
    DAT_00a000 = (ushort *)((short)register0x0000 + -10);
    puVar26 = CC8;
    CC8 = (ushort *)((short)CC8 + uVar32);
    CCM2 = CCM2 & 0xfff9 | 7;
    return puVar26;
  case 0x5f:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x60:
    CC8 = (ushort *)((short)in_r4 + (short)in_r3);
    CCM2 = CCM2 & 0xfff9 | 7;
    puVar26 = (ushort *)((short)T1 - (short)in_r4);
    if (in_r3 <= puVar26) {
      __atomic(1);
      CC8IC = CC8IC & 0xff7f | 0x80;
      if ((ushort)in_r2 >> 1 == 0) {
        return puVar26;
      }
      if (0x493eU - (short)in_r2 >> 1 == 0) {
        return puVar26;
      }
    }
    if ((v_crk_flags & 4) == 0) {
      *(ushort *)((short)register0x0000 + -10) = 0xf304;
      DAT_00a000 = (ushort *)((short)register0x0000 + -10);
      v_ext_latch = v_ext_latch | 0x400;
      return puVar26;
    }
    *(ushort *)((short)register0x0000 + -10) = 0xf304;
    DAT_00a000 = (ushort *)((short)register0x0000 + -10);
    v_ext_latch = v_ext_latch & 0xfeff;
    return puVar26;
  case 0x61:
    switchD_09f8e2::caseD_42 = switchD_09f8e2::caseD_42 - CC26;
    puVar26 = param_1;
    goto code_r0x0a8024;
  case 0x62:
    uVar24 = 0x493e - (short)in_r3;
    sVar25 = (short)CC8 + uVar24;
    CCM2 = CCM2 & 0xfff9 | 7;
    if (uVar24 <= (ushort)((short)T1 - (short)CC8)) {
      __atomic(1);
      CC8IC = CC8IC & 0xff7f | 0x80;
      if (uVar24 >> 1 == 0) {
        CC8 = (ushort *)sVar25;
        return in_r4;
      }
      if (0x493e - uVar24 >> 1 == 0) {
        CC8 = (ushort *)sVar25;
        return in_r4;
      }
    }
    if ((v_crk_flags & 4) == 0) {
      v_ext_latch = v_ext_latch & 0xfeff;
      *(ushort *)((short)register0x0000 + -10) = 0xf304;
    }
    else {
      v_ext_latch = v_ext_latch | 0x400;
      *(ushort *)((short)register0x0000 + -10) = 0xf304;
    }
    DAT_00a000 = (ushort *)((short)register0x0000 + -10);
    CC8 = (ushort *)sVar25;
    return in_r4;
  case 99:
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    if (v_mon_rpm_ratio != ~DAT_00e14c) {
      v_mon_status = v_mon_status | 0x80;
    }
    if (v_mon_idle_err != (byte)~DAT_00cad1) {
      v_mon_status = v_mon_status | 0x80;
    }
    if ((v_mon_enable & 0x40) == 0) goto LAB_0a7094;
    if ((v_mon_enable & 0x8000) == 0) {
      v_mon_idle_err_f = 0x80;
      DAT_00cad0 = 0x7f;
      v_mon_idle_target = 0;
      DAT_00e14a = 0xffff;
      v_mon_rpm_ratio = 0;
      DAT_00e14c = 0xffff;
      v_mon_idle_err = 0x80;
      DAT_00cad1 = 0x7f;
      v_mon_idle_target_b = (byte)(v_idle_target >> 5);
    }
    bVar23 = lib_map1d_u8_x8(0x89ca,v_mon_coolant);
    uVar24 = v_idle_target;
    uVar32 = lib_sub_sat_u16(v_idle_target,(ushort)v_mon_idle_target_b << 5);
    if ((ushort)c_mon_idle_target_step * 0x20 < uVar32) {
      *(ushort *)((short)register0x0000 + 2) = (ushort)v_mon_idle_target_b * 0x20;
      *(ushort *)((short)register0x0000 + -8) = (ushort)bVar23 * 0x20;
      if ((ushort)v_mon_idle_target_b * 0x20 < (ushort)bVar23 * 0x20) {
        v_mon_idle_target = *(ushort *)((short)register0x0000 + 2);
      }
      else {
        v_mon_idle_target = *(ushort *)((short)register0x0000 + -8);
      }
    }
    else {
      *(ushort *)register0x0000 = (ushort)bVar23 * 0x20;
      v_mon_idle_target = uVar24;
      if ((ushort)bVar23 * 0x20 <= uVar24) {
        v_mon_idle_target = *(ushort *)register0x0000;
      }
    }
    v_mon_idle_target_b = (byte)(v_mon_idle_target >> 5);
    if ((v_thr_limp_level == '\b') &&
       ((((v_ped_start_cat_flags & 2) != 0 ||
         (((((DAT_00fda4 & 0x200) != 0 || ((DAT_00fda4 & 0x800) != 0)) &&
           ((v_flt_present_bits & 0x100) != 0)) && ((v_flt_present_bits & 0x200) != 0)))) &&
        (*(ushort *)((short)register0x0000 + -4) = (ushort)c_mon_idle_target_limp * 0x20,
        v_mon_idle_target = uVar24, (ushort)c_mon_idle_target_limp * 0x20 <= uVar24)))) {
      v_mon_idle_target = *(ushort *)((short)register0x0000 + -4);
    }
    DAT_00e14a = ~v_mon_idle_target;
    v_mon_rpm_ratio = lib_div_u32_u16_rnd_sat(0,(ushort)v_mon_rpm << 2,v_mon_idle_target);
    DAT_00e14c = ~v_mon_rpm_ratio;
    cVar21 = lib_sub_u8_sat_s8(v_mon_idle_target >> 5,v_mon_rpm);
    v_mon_idle_err = lib_add_u8_s8_sat_u8(0x80,(short)cVar21);
    DAT_00cad1 = ~v_mon_idle_err;
    uVar24 = v_idle_ovr_err_f >> 5;
    *(short *)((short)register0x0000 + -6) = (short)c_mon_idle_ovr_err_min;
    uVar32 = uVar24;
    if ((short)uVar24 <= (short)c_mon_idle_ovr_err_min) {
      uVar32 = (short)c_mon_idle_ovr_err_min;
    }
    if ((short)uVar32 < 1) {
      *(ushort *)((short)register0x0000 + -2) = uVar24;
      if ((short)*(ushort *)((short)register0x0000 + -6) < (short)uVar24) {
        unaff_r9 = *(ushort **)((short)register0x0000 + -2);
      }
      else {
        unaff_r9 = (ushort *)(short)c_mon_idle_ovr_err_min;
      }
    }
    else {
      unaff_r9 = (ushort *)0x0;
    }
LAB_0a7012:
    puVar26 = unaff_r9 + 0x40;
    if ((short)puVar26 < 0xff) {
      if ((short)puVar26 < 1) {
        puVar26 = (ushort *)0x0;
      }
    }
    else {
      puVar26 = (ushort *)&c_ign_blend_in_lo;
    }
    uVar31 = lib_mul_s16_u8_shr8(((ushort)puVar26 & 0xff) - 0x80,c_mon_idle_ovr_err_k);
    uVar31 = lib_sub_u16_s16_sat_u16(v_mon_idle_err,uVar31);
    uVar22 = lib_u16_to_u8_sat(uVar31);
    bVar23 = v_mon_idle_err_f;
    if (v_mon_idle_err_f != (byte)~DAT_00cad0) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
    sVar25 = lib_map1d_u8_x8(0x89d2,uVar22);
    in_r4 = (ushort *)lib_lerp_u16(bVar23,uVar22,sVar25 << 8);
    v_mon_idle_err_f = (byte)in_r4;
    DAT_00cad0 = ~v_mon_idle_err_f;
LAB_0a7094:
    bVar23 = (byte)(v_mon_enable >> 8);
    if ((bool)((bVar23 & 8) >> 3 ^ ((byte)(v_mon_faults_cpl2 >> 8) & 0x20) >> 5 ^ 1)) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
    uVar24 = (v_mon_faults_cpl2 & 0x4000) >> 0xe ^ 1;
    PSW = PSW & 0xffbf | uVar24 << 6;
    if ((bool)((bVar23 & 0x10) >> 4 ^ (byte)uVar24)) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
    if (DAT_00cac3 != (byte)~DAT_00cacd) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
    if (DAT_00cac4 != (byte)~DAT_00cace) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
    if (v_mon_idle_state != (byte)~DAT_00cacf) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
    if ((v_mon_enable & 0x40) != 0) {
      DAT_00cac3 = v_idle_pd_ramp_hist;
      DAT_00cacd = ~v_idle_pd_ramp_hist;
      if ((((v_mon_enable & 0x8000) == 0) && ((v_idle_pd_ramp_hist & 1) != 0)) ||
         (((v_idle_pd_ramp_hist & 0x11) == 1 ||
          (((v_idle_pd_ramp_hist & 0x11) == 0x11 && ((v_idle_pd_ramp_hist & 0xe) < 0xe)))))) {
        v_mon_enable = v_mon_enable | 0x800;
        v_mon_faults_cpl2 = v_mon_faults_cpl2 & 0xdfff;
      }
      else {
        v_mon_enable = v_mon_enable & 0xf7ff;
        v_mon_faults_cpl2 = v_mon_faults_cpl2 | 0x2000;
      }
      DAT_00cac4 = v_idle_i_ramp_hist;
      DAT_00cace = ~v_idle_i_ramp_hist;
      if (((((v_mon_enable & 0x8000) == 0) && ((v_idle_i_ramp_hist & 1) != 0)) ||
          ((v_idle_i_ramp_hist & 5) == 1)) || ((v_idle_i_ramp_hist & 7) == 5)) {
        v_mon_enable = v_mon_enable | 0x1000;
        v_mon_faults_cpl2 = v_mon_faults_cpl2 & 0xbfff;
      }
      else {
        v_mon_enable = v_mon_enable & 0xefff;
        v_mon_faults_cpl2 = v_mon_faults_cpl2 | 0x4000;
      }
      if (v_mon_idle_err != (byte)~DAT_00cad1) {
        v_mon_status = v_mon_status | 0x80;
        DAT_00fdfe = DAT_00fdfe & 0xf7ff;
      }
      if ((((v_eng_flags & 4) == 0) || ((v_mon_enable & 0x2000) == 0)) ||
         (v_mon_idle_err < c_mon_idle_err_state1)) {
        if ((((v_mon_enable & 0x2000) == 0) || (v_idle_overrun_delay != 0)) ||
           ((short)((c_mon_idle_err_state1 + 0x80) - (ushort)c_mon_idle_err_ofs_hyst) <=
            (short)(ushort)v_mon_idle_err)) {
          if ((((v_mon_enable & 0x2000) == 0) && (c_mon_idle_err_state3 < v_mon_idle_err)) &&
             (v_mon_idle_target >> 5 < (ushort)c_mon_idle_state3_tgt_max)) {
            v_mon_idle_state = 3;
          }
          else {
            v_mon_idle_state = 0;
          }
        }
        else {
          v_mon_idle_state = 2;
        }
      }
      else {
        v_mon_idle_state = 1;
      }
      DAT_00cacf = ~v_mon_idle_state;
    }
    if ((v_mon_enable & 0x40) == 0) {
      v_mon_enable = v_mon_enable & 0x7fff;
      v_mon_faults_cpl2 = v_mon_faults_cpl2 | 0x8000;
    }
    else {
      v_mon_enable = v_mon_enable | 0x8000;
      v_mon_faults_cpl2 = v_mon_faults_cpl2 & 0x7fff;
    }
    if (v_mon_tq_reserve != (ushort *)~DAT_00e14e) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
    if ((v_mon_enable & 0x40) != 0) {
      v_mon_ac_drag_cap = c_mon_ac_drag_min;
      if (c_mon_ac_drag_min <= v_ac_torque) {
        v_mon_ac_drag_cap = v_ac_torque;
      }
      v_mon_fan_drag_cap = c_mon_fan_drag_min;
      if (c_mon_fan_drag_min <= v_tq_fan_load) {
        v_mon_fan_drag_cap = v_tq_fan_load;
      }
      uVar31 = lib_add_sat_s16(v_mon_ac_drag_cap,v_mon_fan_drag_cap);
      v_mon_alt_drag_cap = c_mon_alt_drag_min;
      if (c_mon_alt_drag_min <= v_tq_alt_load) {
        v_mon_alt_drag_cap = v_tq_alt_load;
      }
      in_r4 = (ushort *)lib_add_sat_s16(uVar31,v_mon_alt_drag_cap);
      DAT_00e14e = ~(ushort)in_r4;
      v_mon_tq_reserve = in_r4;
    }
    if (v_mon_min_tq_ofs_zero != ~DAT_00e150) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
    if (v_mon_idle_mode != (byte)~DAT_00cad2) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
    uVar24 = (DAT_00fdfe & 2) >> 1 ^ 1;
    PSW = PSW & 0xffbf | uVar24 << 6;
    if ((bool)(((byte)(v_mon_enable >> 8) & 0x40) >> 6 ^ (byte)uVar24)) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
    if ((v_mon_enable & 0x40) != 0) {
      v_mon_min_tq_ofs_zero = 0;
      DAT_00e150 = 0xffff;
      if (v_mon_idle_err != (byte)~DAT_00cad1) {
        v_mon_status = v_mon_status | 0x80;
        DAT_00fdfe = DAT_00fdfe & 0xf7ff;
      }
      if ((((v_mon_enable & 0x2000) == 0) || (v_mon_idle_state == 1)) ||
         (((c_mon_idle_mode_fc_en != '\0' &&
           (((v_eng_flags & 0x20) == 0 || (0x7f < v_mon_cyl_factor)))) ||
          ((short)((c_mon_idle_err_state1 + 0x80) - (ushort)c_mon_idle_err_ofs_hyst) <=
           (short)(ushort)v_mon_idle_err)))) {
        if ((((v_mon_enable & 0x2000) == 0) || (c_mon_idle_err_state1 <= v_mon_idle_err)) ||
           (((v_mon_enable & 0x2000) != 0 &&
            ((c_mon_idle_mode_fc_en != '\0' &&
             ((short)(ushort)v_mon_idle_err <
              (short)((c_mon_idle_err_state1 + 0x80) - (ushort)c_mon_idle_err_ofs_hyst))))))) {
          v_mon_enable = v_mon_enable & 0xbfff;
          DAT_00fdfe = DAT_00fdfe | 2;
          v_mon_idle_mode = 1;
        }
        else {
          v_mon_idle_mode = 2;
        }
      }
      else {
        v_mon_enable = v_mon_enable | 0x4000;
        DAT_00fdfe = DAT_00fdfe & 0xfffd;
        v_mon_idle_mode = 0;
      }
      DAT_00cad2 = ~v_mon_idle_mode;
    }
    return in_r4;
  case 100:
    if (DAT_00cddc == '\0') {
      DAT_00f93c = v_t8_ovf;
      if (CC19 < 0) {
        if ((-1 - (short)T8 < 0) && ((T8IC & 0x80) == 0)) {
          DAT_00f93c = v_t8_ovf + -1;
        }
      }
      else if ((CC2IC & 0x80) != 0) {
        DAT_00f93c = v_t8_ovf + 1;
      }
      DAT_00cddc = 0xff;
      DAT_00f93a = CC19;
      PW2 = DAT_00f938;
      PWMCON0 = PWMCON0 | 4;
      PWMCON1 = PWMCON1 | 4;
      P7 = P7 & 0xfffb;
      return in_r4;
    }
    return in_r4;
  case 0x65:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x66:
    __atomic(2);
    uVar24 = DAT_00f93e;
    if (DAT_00f940 == 0) {
      P7 = P7 | 4;
      puVar26 = in_r4;
    }
    else {
      P7 = P7 & 0xfffb;
      puVar26 = in_r4;
      if ((DAT_00f940 != 0xff00) && (puVar26 = DAT_00f942, DAT_00f940 < DAT_00f93e)) {
        uVar24 = DAT_00f940;
      }
    }
    CCM4 = CCM4 & 0xfff | 0xe000;
    if (uVar24 == 0) {
      DAT_00f938 = PW2;
      CC19 = (short)T8 + uVar24;
      PWMCON0 = PWMCON0 & 0xbffb;
      PWMCON1 = PWMCON1 & 0xfffb;
      T5IC = T5IC & 0xff2a | 0xff;
      return puVar26;
    }
    DAT_00f938 = PW2;
    CC19 = (short)T8 + uVar24;
    PWMCON0 = PWMCON0 & 0xbffb;
    PWMCON1 = PWMCON1 & 0xfffb;
    return puVar26;
  case 0x67:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x68:
    return in_r4;
  case 0x69:
    v_diag_len = 1;
    v_diag_nrc = 0;
    return in_r4;
  case 0x6a:
    if (DAT_00cde1 == '\0') {
      DAT_00f94e = v_t1_ovf;
      if (CC9 < 0) {
        if ((-1 - (short)T1 < 0) && (__atomic(2), (T1IC & 0x80) == 0)) {
          DAT_00f94e = v_t1_ovf + -1;
        }
      }
      else {
        __atomic(2);
        if ((T1IC & 0x80) != 0) {
          DAT_00f94e = v_t1_ovf + 1;
        }
      }
      DAT_00cde1 = 0xff;
      DAT_00f94c = CC9;
      PW0 = DAT_00f94a;
      PWMCON0 = PWMCON0 | 1;
      PWMCON1 = PWMCON1 | 1;
      P7 = P7 & 0xfffe;
      return in_r4;
    }
    return in_r4;
  case 0x6b:
    if ((P4 & 0x10) == 0) {
      v_crk_flags3 = v_crk_flags3 | 0x100;
    }
    v_crk_flags3 = v_crk_flags3 & 0xfdff | ((P7 & 0x40) >> 6) << 9;
    if ((v_out_cmd_flags & 0x4000) == 0) {
      P7 = P7 & 0xffbf;
    }
    else {
      P7 = P7 | 0x40;
    }
    DAT_00fde0 = DAT_00fde0 & 0xfffe;
    return in_r4;
  case 0x6c:
    __atomic(2);
    uVar24 = DAT_00f950;
    if (DAT_00f952 == 0) {
      P7 = P7 | 1;
      puVar26 = in_r4;
    }
    else {
      P7 = P7 & 0xfffe;
      puVar26 = in_r4;
      if ((DAT_00f952 != 0xff00) && (puVar26 = DAT_00f954, DAT_00f952 < DAT_00f950)) {
        uVar24 = DAT_00f952;
      }
    }
    CCM2 = CCM2 & 0xff1f | 0xf0;
    if (uVar24 == 0) {
      __atomic(1);
      DAT_00f94a = PW0;
      CC9 = (short)T1 + uVar24;
      PWMCON0 = PWMCON0 & 0xeffe;
      PWMCON1 = PWMCON1 & 0xfffe;
      CC9IC = CC9IC & 0xff2b | 0xff;
      return puVar26;
    }
    DAT_00f94a = PW0;
    CC9 = (short)T1 + uVar24;
    PWMCON0 = PWMCON0 & 0xeffe;
    PWMCON1 = PWMCON1 & 0xfffe;
    return puVar26;
  case 0x6d:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x6e:
    return in_r4;
  case 0x6f:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x70:
    in_r2 = (ushort *)((short)in_r2 + (short)T8);
    puVar26 = (ushort *)(ushort)v_spark_q_wr;
    *(undefined2 *)(&v_spark_q_id + ZEXT23(puVar26)) = 2;
    *(ushort **)(&v_spark_q_time + ZEXT23(puVar26)) = in_r2;
    goto switchD_0a0736_caseD_36;
  case 0x71:
    puVar26 = (ushort *)nvm_flash_write(param_2,0xd110,2);
    return puVar26;
  case 0x72:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x73:
    puVar9 = (ushort *)((short)register0x0000 + -6);
  case 0x74:
  case 0x86:
    puVar10 = (ushort *)((short)puVar9 + -2);
    *(undefined2 *)((short)puVar9 + -2) = 0xf304;
    __atomic(1);
    CCM1 = uVar8 & 0xf0ff | 0xf0;
switchD_0a0736_caseD_cb:
    *(undefined2 *)((short)puVar10 + -2) = 0;
    *(ushort *)((short)puVar10 + -4) = in_MDH;
    *(ushort *)((short)puVar10 + -6) = in_MDL;
switchD_0a0736_caseD_eb:
    PSW = uVar5 | 0x9000;
                    /* WARNING: Could not recover jumptable at 0x0a0022. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    puVar26 = (ushort *)(*(code *)((uint3)*(ushort *)((uint3)DAT_00cd2b + 0x93670) | 0xa0000))();
    return puVar26;
  case 0x75:
  case 0x9e:
    if ((undefined1 *)register0x0000 == (undefined1 *)((short)&DAT_070007 + 1)) {
      T2CON = 0;
    }
    v_pwr_flags = v_pwr_flags & 0xffdf;
    if ((DAT_00fd88 & 0x2000) != 0) {
      DAT_00fd88 = DAT_00fd88 & 0xdfff;
      uVar32 = (ushort)v_spark_q_rd;
      sVar25 = *(short *)(&v_spark_q_id + uVar32);
      uVar24 = uVar32;
      while (sVar25 != 2) {
        uVar24 = uVar24 + 2 & 7;
        uVar31 = *(undefined2 *)(&v_spark_q_time + uVar24);
        *(undefined2 *)(&v_spark_q_time + uVar24) = *(undefined2 *)(&v_spark_q_time + uVar32);
        *(undefined2 *)(&v_spark_q_time + uVar32) = uVar31;
        sVar25 = *(short *)(&v_spark_q_id + uVar24);
        *(undefined2 *)(&v_spark_q_id + uVar24) = *(undefined2 *)(&v_spark_q_id + uVar32);
        *(short *)(&v_spark_q_id + uVar32) = sVar25;
      }
      *(ushort **)(&v_spark_q_time + uVar32) = T8;
      SSCEIC = SSCEIC | 0x80;
    }
    if (((DAT_00fd88 & 0x200) == 0) && ((v_pwr_flags & 0x200) != 0)) {
      DAT_00cd36 = 0;
      P2 = P2 & 0xffbf;
      DAT_00fd88 = DAT_00fd88 & 0xdfff;
      bVar23 = v_coil_on_bits & 0xfd;
      v_coil_on_bits = v_coil_on_bits & 0xfd;
      if (bVar23 == 0) {
        T2CON = 0;
      }
      in_r2 = T1;
      if ((v_pwr_flags & 0x200) != 0) {
code_r0x0a060c:
        DAT_00cd36 = DAT_00cd36 + 1;
        if ((DAT_00cd36 <= (byte)USHORT_09370e) && ((ushort)((short)T1 - (short)in_r2) < 0x2bf2)) {
          if ((v_pwr_flags & 2) == 0) {
            bVar23 = -('\x02' - (char)T0);
            if ((char)bVar23 < '\0') {
              bVar23 = bVar23 + 0x78;
            }
          }
          else {
            bVar23 = -('>' - (char)T0);
            if ((char)bVar23 < '\0') {
              bVar23 = bVar23 + 0x78;
            }
          }
          if (bVar23 < (byte)(prog_crk_cfg._1_1_ + 0x2dU)) {
            CC6 = (ushort *)(DAT_00f6ee + (short)T1);
            CCM1 = CCM1 & 0xf0ff | 0xe00;
            if ((CC6 != T1) && (-1 < (short)CC6 - (short)T1)) {
              DAT_00cd2b = 0x10;
              return in_r4;
            }
            DAT_00cd2b = 0x10;
            CC6IC = CC6IC | 0x80;
            return in_r4;
          }
        }
      }
    }
    else if ((DAT_00fd88 & 0x200) == 0) {
      T3 = 0;
      DAT_00f710 = (undefined1 *)0x0;
      v_pwr_flags = v_pwr_flags | 0x20;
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
LAB_0a05d0:
    uVar24 = (v_pwr_flags & 2) >> 1 ^ (v_pwr_flags & 0x100) >> 8;
    if (uVar24 == 0) {
      CC6 = (ushort *)&DAT_070002;
    }
    else {
      CC6 = (ushort *)((short)&DAT_07003d + 1);
    }
    DAT_00cd2b = 0;
    DAT_00fd88 = DAT_00fd88 & 0xfdff;
    v_pwr_flags = v_pwr_flags & 0xfffd | uVar24 << 1;
    CCM1 = CCM1 & 0xf0ff | 0x600;
    return in_r4;
  case 0x76:
  case 0x7e:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  default:
    goto switchD_0a0736_caseD_8d;
  case 0x78:
    goto code_r0x0a060c;
  case 0x79:
    goto switchD_0a0736_caseD_8f;
  case 0x7a:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x7b:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x7c:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x7d:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x81:
    if (!bVar4) goto LAB_0a0f22;
    goto code_r0x0a0ea8;
  case 0x82:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x83:
  case 0x85:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x84:
  case 0xae:
    goto switchD_0a0736_caseD_9a;
  case 0x87:
    goto switchD_0a0736_caseD_9d;
  case 0x88:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x89:
    if (!bVar4) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
    PSW = uVar7 & 0xfbf | 0x9000 | ((DAT_00fdfe & 0x200) >> 9 ^ 1) << 6;
  case 0xb9:
    if ((bool)((byte)((v_tq_flags & 0x10) >> 4) ^ (byte)((PSW & 0x40) >> 6))) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
switchD_0a0736_caseD_ff:
    if ((v_mon_enable & 0x40) != 0) {
code_r0x0a81d8:
      uVar32 = lib_map1d_u8_x8(0x8a2e,v_mon_rpm);
      uVar31 = lib_add_u16_s16_sat_s16((uVar32 & 0xff) << 6,v_mon_tq_loss2);
      v_mon_tq_max_excess = lib_sub_sat_s16(uVar24,uVar31);
      if (v_mon_tq_max_excess < 1) {
        in_r4 = (ushort *)mon_cnt_dec(0xcb94,0xcb95);
      }
      else {
        in_r4 = (ushort *)mon_cnt_inc(0xcb94,0xcb95,c_mon_max_tq_step,c_mon_max_tq_limit);
        if ((PSW & 0x40) != 0) {
          v_tq_flags = v_tq_flags | 0x10;
          DAT_00fdfe = DAT_00fdfe & 0xfdff;
        }
      }
      v_mon_tq_max = uVar24;
      DAT_00e5d4 = ~uVar24;
    }
    v_mon_flow_cnt1 = v_mon_flow_cnt1 << 4;
    return in_r4;
  case 0x8a:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x8b:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x8c:
    if ((0x48 < in_MDH) && ((0x49 < in_MDH || (0x3dff < in_MDL)))) {
      in_MDH = 0x49;
      in_MDL = 0x3e00;
    }
    uVar24 = (ushort)(CONCAT22(in_MDH,in_MDL) / ZEXT24((ushort *)((short)register0x0000 + -8)));
    if (((uVar7 & 4) != 0) || (0x1dff < uVar24)) {
      uVar24 = 0x1e00;
    }
    if ((v_pwr_flags & 2) == 0) {
      puVar26 = CC6 + -1;
    }
    else {
      puVar26 = CC6 + -0x1f;
    }
    if ((short)puVar26 < 0) {
      puVar26 = puVar26 + 0x3c;
    }
    uVar32 = (ushort)DAT_070d31 * 0x10 + 0x2000;
    bVar23 = (byte)(uVar32 - uVar24 >> 8);
    if (uVar32 < uVar24) {
      bVar23 = 0;
    }
    if ((byte)puVar26 < bVar23) {
      puVar26 = (ushort *)((short)CC6 + 1);
      if ((ushort *)((short)&DAT_070077 + 1) < puVar26) {
        puVar26 = (ushort *)((short)CC6 + -0x77);
      }
      CCM1 = uVar8 & 0xf0ff | 0x6f0;
      in_r2 = (ushort *)((short)CC6 - (short)T0);
      CC6 = puVar26;
      goto code_r0x0a01c4;
    }
    do {
      CC6 = T0;
code_r0x0a01dc:
    } while (CC6 != T0);
    if ((v_pwr_flags & 2) == 0) {
      puVar26 = CC6 + -1;
    }
    else {
      puVar26 = CC6 + -0x1f;
    }
    if ((short)puVar26 < 0) {
      puVar26 = puVar26 + 0x3c;
    }
    uVar24 = (ushort)DAT_070d31 << 4;
    bVar23 = (char)(uVar24 >> 8) + 0x21;
    uVar32 = CONCAT11(bVar23 - (byte)puVar26,(char)uVar24);
    if (bVar23 < (byte)puVar26) {
      uVar32 = uVar24 & 0xff;
    }
    puVar12 = (undefined1 *)
              (*(short *)((uint3)DAT_00fcfe + 0xfffe) - *(short *)((uint3)DAT_00fcfe + 0xfffc));
    if ((undefined1 *)&DAT_070016 <= puVar12) {
      v_tooth_period = puVar12;
    }
    if ((ushort)((uint)uVar32 * ZEXT24(v_tooth_period) >> 0x10) < 0x100) {
      puVar26 = (ushort *)CONCAT11(MDH,DAT_00fe0f);
    }
    else {
      puVar26 = (ushort *)0xffff;
    }
    if ((ushort)(ZEXT24(v_tooth_period) * 0x1e00 >> 0x10) < 0x100) {
      unaff_r7 = (ushort *)CONCAT11(MDH,DAT_00fe0f);
    }
    else {
      unaff_r7 = (ushort *)0xffff;
    }
    if (((v_crk_flags2 & 0x100) != 0) && ((undefined1 *)0x493d < unaff_r7)) {
      unaff_r7 = (ushort *)0x493e;
    }
    puVar30 = v_coil_dwell;
    unaff_r6 = CC15;
    if (unaff_r7 < v_coil_dwell) {
switchD_0a0736_caseD_a8:
      puVar30 = unaff_r7;
    }
    puVar16 = puVar26;
    if (puVar30 <= puVar26) {
      puVar16 = puVar30;
    }
    CC6 = (ushort *)(((short)puVar26 - (short)puVar16) + (short)unaff_r6);
    if ((DAT_00fd88 & 2) == 0) {
      CCM1 = uVar8 & 0xf0ff | 0xdf0;
    }
    else {
      CCM1 = uVar8 & 0xf0ff | 0xef0;
      DAT_00fd88 = DAT_00fd88 | 0x200;
    }
    if ((CC6 != T1) && (-1 < (short)CC6 - (short)T1)) {
      DAT_00cd2b = 4;
      return in_r4;
    }
    DAT_00cd2b = 4;
    CC6IC = CC6IC | 0x80;
    return in_r4;
  case 0x8d:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x8e:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x8f:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x90:
    goto code_r0x0a03c2;
  case 0x91:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x92:
    goto switchD_0a0736_caseD_a8;
  case 0x93:
    param_1 = *(ushort **)((uint3)((ushort)(param_1 + 1) & 0x3fff) + 0x70000);
    goto code_r0x0a410a;
  case 0x94:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x95:
code_r0x0a01c4:
    in_r2 = (ushort *)-(short)in_r2;
    uVar32 = (ushort)((short)in_r2 < 0);
switchD_0a0736_caseD_db:
    if ((bool)((byte)uVar32 & 1)) {
      in_r2 = in_r2 + 0x3c;
    }
    if (in_r2 != (ushort *)0x0) {
      CC6IC = CC6IC | 0x80;
      return in_r4;
    }
    return in_r4;
  case 0x96:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x97:
    param_2 = (ushort *)(DAT_00d058 >> 6);
  case 0xa7:
    param_2 = (ushort *)lib_sub_u16_sat_s16(param_2);
switchD_0a0e5a_caseD_f7:
    param_1 = (ushort *)lib_add_u16_s16_sat_u16(DAT_00d05a,param_2);
code_r0x0ac0dc:
    uVar31 = lib_div_shl16_rnd_sat(param_1,DAT_00d05c);
    uVar27 = lib_sub_u16_sat_s16(v_air_flow_cyl,DAT_00d050);
    uVar31 = lib_mul_s16_u16_shr16(uVar27,uVar31);
    param_1 = (ushort *)&DAT_070010;
switchD_0a0736_caseD_9d:
    param_1 = (ushort *)lib_sub_u16_sat_s16(param_1,DAT_00d05a);
switchD_0a0736_caseD_cd:
    in_r4 = (ushort *)lib_div_s16_u16_rnd_l(param_1,DAT_00d05c << 1);
switchD_0a0736_caseD_fd:
    puVar18 = (ushort *)((short)register0x0000 + -10);
    *(ushort **)((short)register0x0000 + -10) = in_r4;
    param_1 = DAT_00d052;
    param_2 = DAT_00d04e;
switchD_0a0736_caseD_ed:
    uVar27 = lib_sub_u16_sat_s16(param_1,param_2);
    uVar27 = lib_mul_q14_sat(uVar27,*puVar18);
    DAT_00d050 = DAT_00d04e;
    uVar31 = lib_add_sat_s16(uVar31,uVar27);
    DAT_00d04e = (ushort *)lib_add_u16_s16_sat_u16(DAT_00d054,uVar31);
    DAT_00d054 = DAT_00d052;
    DAT_00d052 = (ushort *)v_air_flow_cyl;
    v_evap_air_flow_dly = (ushort *)lib_lerp_u16(v_evap_air_flow_dly,DAT_00d04e,c_evap_flow_pt1);
    return v_evap_air_flow_dly;
  case 0x98:
    if ((byte)((char)((ushort)puVar26 >> 8) + 0x78U) < (byte)(ushort *)((short)register0x0000 + -8))
    {
      if (v_coil_on_bits == 0) {
        T2 = 0x2e;
        T2CON = 0xdc;
        DAT_00f714 = T1;
      }
      CC6 = (ushort *)((short)CC6 + v_coil_dwell_cold);
      CCM1 = uVar8 & 0xf0ff | 0xdf0;
      if ((CC6 != T1) && (-1 < (short)CC6 - (short)T1)) {
        DAT_00cd2b = 0xc;
        v_coil_on_bits = v_coil_on_bits | 2;
        DAT_00fd88 = DAT_00fd88 | 0x2000;
        P2 = P2 | 0x40;
        return in_r4;
      }
      DAT_00cd2b = 0xc;
      v_coil_on_bits = v_coil_on_bits | 2;
      DAT_00fd88 = DAT_00fd88 | 0x2000;
      CC6IC = CC6IC | 0x80;
      P2 = P2 | 0x40;
      return in_r4;
    }
    P2 = P2 & 0xffbf;
    goto LAB_0a05d0;
  case 0x99:
    unaff_r6 = DAT_00e5ce;
    unaff_r9 = v_mon_tq_loss_f;
    goto code_r0x0a800e;
  case 0x9a:
    if (0x1dff < in_MDL) {
      in_MDL = 0x1e00;
    }
    uVar24 = (ushort)DAT_070d31 * 0x10 + 0x2000;
    bVar23 = (byte)(uVar24 - in_MDL >> 8);
    if (uVar24 < in_MDL) {
      bVar23 = 0;
    }
    if ((v_pwr_flags & 4) == 0) {
      puVar26 = CC7 + -0x10;
    }
    else {
      puVar26 = CC7 + -0x2e;
    }
    if ((short)puVar26 < 0) {
      puVar26 = puVar26 + 0x3c;
    }
    if ((byte)puVar26 < bVar23) {
      bVar23 = bVar23 - (byte)puVar26;
      if (bVar23 < 0x10) {
        if ((v_crk_flags2 & 0x100) == 0) {
          puVar26 = (ushort *)(ushort)bVar23;
          unaff_r6 = (ushort *)((short)CC7 + (short)puVar26);
          DAT_00cd2c = 2;
        }
        else {
          puVar26 = (ushort *)&DAT_070001;
          unaff_r6 = (ushort *)((short)CC7 + 1);
          DAT_00cd2c = 0x12;
        }
      }
      else {
        puVar26 = (ushort *)&DAT_070010;
        unaff_r6 = CC7 + 8;
      }
      if ((ushort *)((short)&DAT_070077 + 1) < unaff_r6) {
        unaff_r6 = unaff_r6 + -0x3c;
      }
      goto LAB_0a080a;
    }
    goto code_r0x0a08fe;
  case 0x9b:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x9c:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x9d:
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
    in_r10 = in_r10 + in_MDL;
    in_r4 = param_3;
  case 0xb3:
    in_r1 = (ushort *)(param_4 + (short)in_r3);
    in_r3 = (ushort *)((short)in_r3 + 1);
    bVar23 = (byte)in_r4;
    if ((byte)*in_r1 <= bVar23) goto LAB_0a40e2;
    uVar32 = (ushort)(bVar23 < (byte)*in_r3) << 1 | (ushort)(bVar23 == (byte)*in_r3) << 3;
switchD_0a0736_caseD_e9:
    if (!(bool)((byte)(uVar32 >> 3) | (byte)(uVar32 >> 1) & 1)) {
      do {
        in_r1 = (ushort *)((short)in_r1 + -1);
      } while ((byte)in_r4 < (byte)*in_r1);
LAB_0a40e2:
      in_r10 = (short)in_r1 + (in_r10 - (short)in_r3);
    }
    DPP0 = 0x1c;
    return (ushort *)(ushort)*(byte *)((uint3)in_r10 + ZEXT23(param_1) * 0x4000);
  case 0xa4:
    uVar24 = (short)puVar26 - (short)DAT_00f70c;
    puVar12 = (undefined1 *)
              ((short)unaff_r9 + ((1 - (short)DAT_00f70e) - (ushort)(puVar26 < DAT_00f70c)));
    if ((puVar12 < DAT_00f710 || puVar12 == DAT_00f710 && uVar24 < T3) ||
       (((short)puVar12 - (short)DAT_00f710 == (ushort)(uVar24 < T3) && (uVar24 - T3 < 0x38)))) {
      v_pwr_flags = v_pwr_flags & 0xfbff;
      uVar24 = 0x8000;
    }
    else {
      uVar24 = ((v_pwr_flags & 0x400) >> 10 ^ 1) << 0xf;
      v_pwr_flags = v_pwr_flags | 0x400;
    }
    if ((DAT_00f710 == (undefined1 *)0x0) && ((T3 & 0x8000) == 0)) {
      uVar24 = uVar24 | T3;
    }
    else {
      uVar24 = uVar24 | 0x7fff;
    }
    if ((v_pwr_flags & 2) == 0) {
      v_coil_burn_time = uVar24;
      uVar24 = DAT_00f6f8;
    }
    DAT_00f6f8 = uVar24;
    puVar26 = T0;
    if (T0 == (ushort *)0x0) {
      puVar26 = (ushort *)((short)&DAT_070077 + 1);
    }
    sVar25 = (short)puVar26 - (short)CC6;
    if (sVar25 == 0) {
      puVar12 = (undefined1 *)
                ((short)register0x0000 +
                (short)((uint)(ushort)((short)in_r2 << 8) *
                        ZEXT24((ushort *)((short)register0x0000 + -8)) >> 0x10) + -8);
    }
    else {
      if (sVar25 < 0) {
        sVar25 = sVar25 + 0x78;
      }
      if (sVar25 == 1) {
        puVar12 = (undefined1 *)
                  ((uint)(ushort)((short)in_r2 << 8) *
                   ZEXT24((ushort *)((short)register0x0000 + -8)) >> 0x10);
      }
      else {
        puVar12 = (undefined1 *)0x0;
      }
    }
    CC6 = (ushort *)(puVar12 + (short)CC15);
    if ((DAT_00fd88 & 0x200) == 0) {
      CCM1 = uVar8 & 0xf0ff | 0xdf0;
    }
    else {
      CCM1 = uVar8 & 0xf0ff | 0xef0;
    }
    if ((CC6 == T1) || ((short)CC6 - (short)T1 < 0)) {
      CC6IC = CC6IC | 0x80;
    }
    DAT_00cd2b = 10;
    DAT_00fde0 = DAT_00fde0 & 0xfffe;
    return in_r4;
  case 0xa5:
    goto switchD_0a0736_caseD_bb;
  case 0xa6:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xa8:
    if ((T1IC & 0x80) != 0) {
      puVar30 = (ushort *)((short)register0x0000 + -7);
    }
    __atomic(1);
    T3CON = T3CON & 0xffab | 0xff;
    DAT_00f70c = unaff_r9;
    DAT_00f70e = (undefined1 *)puVar30;
    goto switchD_0a0736_caseD_e;
  case 0xa9:
    DP4 = DP4 & 0xefff;
code_r0x0a800e:
    uVar32 = (ushort)(unaff_r9 == (ushort *)~(ushort)unaff_r6) << 3;
switchD_0a0e5a_caseD_f9:
    if (!SUB21(uVar32 >> 3,0)) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
switchD_0a0736_caseD_df:
    param_3 = (ushort *)((ushort)c_mon_loss_filt_k << 8);
    puVar26 = (ushort *)0xcd31;
    param_2 = param_1;
code_r0x0a8024:
    v_mon_tq_loss_f = (ushort *)lib_lerp_s16(puVar26,param_2,param_3);
    DAT_00e5ce = (ushort *)~(ushort)v_mon_tq_loss_f;
    uVar24 = lib_absdiff_s16(v_mon_tq_loss_f,v_mon_tq_loss2);
    DAT_00e5c2 = uVar24;
    bVar23 = lib_map2d_u8_x8y8(0x8a1a,v_mon_rpm,v_mon_load_main);
    uVar31 = lib_sub_s16_u16_sat_s16(v_mon_tq_reserve,(ushort)bVar23 << 6);
    bVar23 = lib_map1d_u8_x8(0x8a26,v_mon_coolant);
    uVar31 = lib_sub_s16_u16_sat_s16(uVar31,(ushort)bVar23 << 6);
    *(short *)((short)register0x0000 + -6) = c_mon_loss_ac_adapt_min * 0x40;
    sVar25 = v_idle_adapt_ac_used;
    if (v_idle_adapt_ac_used <= c_mon_loss_ac_adapt_min * 0x40) {
      sVar25 = *(ushort *)((short)register0x0000 + -6);
    }
    uVar31 = lib_add_sat_s16(uVar31,sVar25);
    sVar25 = v_tq_loss_aux;
    if (v_tq_loss_aux <= c_mon_loss_e4ec_min) {
      sVar25 = c_mon_loss_e4ec_min;
    }
    DAT_00e5c8 = lib_add_sat_s16(uVar31,sVar25);
    if (((DAT_00fd30 & 8) == 0) ||
       ((sVar25 = v_idle_adapt_1_rpm, v_mon_trans_mode != '\x01' && (v_mon_trans_mode != '\x03'))))
    {
      sVar25 = v_idle_adapt_0_rpm;
    }
    *(short *)((short)register0x0000 + -8) = c_mon_loss_idle_adapt_min * 0x40;
    if (sVar25 <= c_mon_loss_idle_adapt_min * 0x40) {
      sVar25 = *(ushort *)((short)register0x0000 + -8);
    }
    v_mon_tq_loss_min = lib_add_sat_s16(DAT_00e5c8,sVar25);
    if ((v_mon_tq_loss < v_mon_tq_loss_min) || ((ushort)c_mon_loss_diff_tol * 0x40 < uVar24)) {
      puVar26 = (ushort *)mon_cnt_inc(0xcb92,0xcb93,c_mon_loss_step,c_mon_loss_limit);
      if ((PSW & 0x40) != 0) {
        v_tq_flags = v_tq_flags | 4;
        DAT_00fdfe = DAT_00fdfe & 0xff7f;
      }
    }
    else {
      puVar26 = (ushort *)mon_cnt_dec(0xcb92,0xcb93);
    }
    v_mon_flow_cnt2 = v_mon_flow_cnt2 << 4;
    return puVar26;
  case 0xaa:
switchD_0a0736_caseD_e:
    uVar24 = (v_pwr_flags & 4) >> 2 ^ (v_pwr_flags & 0x100) >> 8;
    if (uVar24 == 0) {
      CC7 = (ushort *)&DAT_070020;
    }
    else {
      CC7 = (ushort *)0x5c;
    }
    DAT_00cd2c = 0;
    DAT_00fd88 = DAT_00fd88 & 0xfbff;
    v_pwr_flags = v_pwr_flags & 0xfffb | uVar24 << 2;
    CCM1 = uVar8 & 0xfff | 0x60f0;
    return in_r4;
  case 0xab:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xac:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xad:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xaf:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xb0:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xb1:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xb2:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xb4:
    goto switchD_0a0736_caseD_ca;
  case 0xb5:
    goto switchD_0a0736_caseD_cb;
  case 0xb6:
    if ((ushort *)0x493e < in_r3) {
      in_r3 = (ushort *)0x493e;
    }
switchD_0a0736_caseD_8d:
    puVar26 = (ushort *)((short)in_r3 + (short)T8);
    uVar24 = (ushort)v_spark_q_wr;
    *(undefined2 *)(&v_spark_q_id + uVar24) = 4;
    *(ushort **)(&v_spark_q_time + uVar24) = puVar26;
    goto LAB_0a0a1c;
  case 0xb7:
    goto switchD_0a0736_caseD_cd;
  case 0xb8:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xba:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xbb:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xbc:
    uVar24 = DAT_00f6fa;
    if ((v_pwr_flags & 0x20) != 0) {
      T3CON = T3CON & 0xffbf;
      puVar12 = v_t1_ovf;
      if ((short)T1 < 0) {
        if ((-1 - (short)T1 < 0) && (__atomic(2), (T1IC & 0x80) == 0)) {
          puVar12 = v_t1_ovf + -1;
        }
      }
      else {
        __atomic(2);
        if ((T1IC & 0x80) != 0) {
          puVar12 = v_t1_ovf + 1;
        }
      }
      uVar24 = (short)T1 - (short)DAT_00f70c;
      puVar12 = puVar12 + (-(ushort)(T1 < DAT_00f70c) - (short)DAT_00f70e);
      if ((puVar12 < DAT_00f710 || puVar12 == DAT_00f710 && uVar24 < T3) ||
         (((short)puVar12 - (short)DAT_00f710 == (ushort)(uVar24 < T3) && (uVar24 - T3 < 0x38)))) {
        v_pwr_flags = v_pwr_flags & 0xfbff;
        uVar24 = 0x8000;
      }
      else {
        uVar24 = ((v_pwr_flags & 0x400) >> 10 ^ 1) << 0xf;
        v_pwr_flags = v_pwr_flags | 0x400;
      }
      if ((DAT_00f710 == (undefined1 *)0x0) && ((T3 & 0x8000) == 0)) {
        uVar24 = uVar24 | T3;
      }
      else {
        uVar24 = uVar24 | 0x7fff;
      }
      if ((v_pwr_flags & 4) == 0) {
        DAT_00f6f6 = uVar24;
        uVar24 = DAT_00f6fa;
      }
    }
    DAT_00f6fa = uVar24;
    puVar26 = T0;
    if (T0 == (ushort *)0x0) {
      puVar26 = (ushort *)((short)&DAT_070077 + 1);
    }
    sVar25 = (short)puVar26 - (short)CC7;
    if (sVar25 == 0) {
      puVar12 = (undefined1 *)
                ((short)register0x0000 +
                (short)((uint)(ushort)((short)in_r3 << 8) *
                        ZEXT24((ushort *)((short)register0x0000 + -8)) >> 0x10) + -8);
    }
    else {
      if (sVar25 < 0) {
        sVar25 = sVar25 + 0x78;
      }
      if (sVar25 == 1) {
        puVar12 = (undefined1 *)
                  ((uint)(ushort)((short)in_r3 << 8) *
                   ZEXT24((ushort *)((short)register0x0000 + -8)) >> 0x10);
      }
      else {
        puVar12 = (undefined1 *)0x0;
      }
    }
    CC7 = (ushort *)(puVar12 + (short)CC15);
    if ((DAT_00fd88 & 0x400) == 0) {
      CCM1 = uVar8 & 0xfff | 0xd0f0;
    }
    else {
      CCM1 = uVar8 & 0xfff | 0xe0f0;
    }
    if ((CC7 == T1) || ((short)CC7 - (short)T1 < 0)) {
      CC7IC = CC7IC | 0x80;
    }
    DAT_00cd2c = 10;
    v_tooth_period = (undefined1 *)((short)register0x0000 + -8);
    return in_r4;
  case 0xbd:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xbe:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xbf:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xc0:
    goto switchD_0a0736_caseD_d6;
  case 0xc1:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xc2:
    if ((v_pwr_flags & 4) == 0) {
      puVar26 = CC7 + -0x10;
    }
    else {
      puVar26 = CC7 + -0x2e;
    }
    if ((short)puVar26 < 0) {
      puVar26 = puVar26 + 0x3c;
    }
    puVar30 = (ushort *)((ushort)DAT_070d31 * 0x10 + 0x2000);
    bVar23 = (byte)((ushort)((short)puVar30 - (short)unaff_r6) >> 8);
    if (puVar30 < unaff_r6) {
      bVar23 = 0;
    }
    if ((byte)puVar26 < bVar23) {
      uVar24 = (short)CC7 + 1;
      if ((short)&DAT_070077 + 1U < uVar24) {
        uVar24 = (short)CC7 - 0x77;
      }
      CCM1 = uVar8 & 0xfff | 0x60f0;
      sVar25 = -((short)CC7 - (short)T0);
      if (sVar25 < 0) {
        sVar25 = sVar25 + 0x78;
      }
      if (sVar25 != 0) {
        CC7 = (ushort *)uVar24;
        CC7IC = CC7IC | 0x80;
        return in_r4;
      }
      CC7 = (ushort *)uVar24;
      return in_r4;
    }
code_r0x0a08fe:
    if ((v_pwr_flags & 4) == 0) {
      puVar26 = T0 + -0x10;
    }
    else {
      puVar26 = T0 + -0x2e;
    }
    if ((short)puVar26 < 0) {
      puVar26 = puVar26 + 0x3c;
    }
    uVar24 = (ushort)DAT_070d31 << 4;
    bVar23 = (char)(uVar24 >> 8) + 0x21;
    uVar32 = CONCAT11(bVar23 - (byte)puVar26,(char)uVar24);
    if (bVar23 < (byte)puVar26) {
      uVar32 = uVar24 & 0xff;
    }
    puVar12 = (undefined1 *)
              (*(short *)((uint3)DAT_00fcfe + 0xfffe) - *(short *)((uint3)DAT_00fcfe + 0xfffc));
    if ((undefined1 *)&DAT_070016 <= puVar12) {
      v_tooth_period = puVar12;
    }
    if ((ushort)((uint)uVar32 * ZEXT24(v_tooth_period) >> 0x10) < 0x100) {
      puVar26 = (ushort *)CONCAT11(MDH,DAT_00fe0f);
    }
    else {
      puVar26 = (ushort *)0xffff;
    }
    if ((ushort)(ZEXT24(v_tooth_period) * 0x1e00 >> 0x10) < 0x100) {
      puVar30 = (ushort *)CONCAT11(MDH,DAT_00fe0f);
    }
    else {
      puVar30 = (ushort *)0xffff;
    }
    if (((v_crk_flags2 & 0x100) != 0) && ((undefined1 *)0x493d < puVar30)) {
      puVar30 = (ushort *)0x493e;
    }
    if (v_coil_dwell <= puVar30) {
      puVar30 = v_coil_dwell;
    }
    puVar16 = puVar26;
    if (puVar30 <= puVar26) {
      puVar16 = puVar30;
    }
    CC7 = (ushort *)(((short)puVar26 - (short)puVar16) + (short)CC15);
    DAT_00cd2c = 4;
    if ((DAT_00fd88 & 4) == 0) {
      CCM1 = uVar8 & 0xfff | 0xd0f0;
    }
    else {
      CCM1 = uVar8 & 0xfff | 0xe0f0;
      DAT_00fd88 = DAT_00fd88 | 0x400;
    }
switchD_0a0736_caseD_d6:
    if ((CC7 != T1) && (-1 < (short)CC7 - (short)T1)) {
      return in_r4;
    }
    CC7IC = CC7IC | 0x80;
    return in_r4;
  case 0xc3:
code_r0x0a410a:
    param_4 = *(short *)((uint3)((ushort)in_r3 & 0x3fff) + 0x70000);
    in_r1 = (ushort *)(ushort)*(byte *)((uint3)((ushort)in_r2 & 0x3fff) + 0x70000);
    in_r4 = param_2;
switchD_0a0e5a_caseD_f3:
    in_r1 = (ushort *)(((ushort)in_r1 & 0xff) + (short)in_r2);
    in_r2 = (ushort *)((short)in_r2 + 1);
switchD_0a0736_caseD_f9:
    bVar23 = (byte)in_r4;
    if ((byte)*in_r1 <= bVar23) goto LAB_0a412a;
    if (bVar23 != (byte)*in_r2 && (byte)*in_r2 <= bVar23) {
      do {
        in_r1 = (ushort *)((short)in_r1 + -1);
      } while (bVar23 < (byte)*in_r1);
LAB_0a412a:
      in_r10 = in_r10 + ((short)in_r1 - (short)in_r2) * param_4;
    }
    puVar26 = in_r3 + param_4;
    if (param_3 < (ushort *)*puVar26) {
      puVar1 = in_r3 + 1;
      if (param_3 == (ushort *)*puVar1 || param_3 < (ushort *)*puVar1) goto LAB_0a4152;
      do {
        puVar26 = puVar26 + -1;
      } while (param_3 < (ushort *)*puVar26);
    }
    in_r10 = in_r10 + ((ushort)((short)puVar26 - (short)(in_r3 + 1)) >> 1);
LAB_0a4152:
    DPP0 = 0x1c;
    return (ushort *)(ushort)*(byte *)((uint3)in_r10 + ZEXT23(param_1) * 0x4000);
  case 0xc4:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xc5:
    goto switchD_0a0736_caseD_db;
  case 0xc6:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 199:
    goto code_r0x0ac0dc;
  case 0xc9:
    goto switchD_0a0736_caseD_df;
  case 0xcb:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xcc:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xcd:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xce:
    uVar24 = (*(ushort *)(((ushort)((short)register0x0000 + -8) >> 1) + DAT_00f69a) >> 1) +
             (*(ushort *)((short)in_r2 + ((ushort)((short)register0x0000 + -8) >> 1) + DAT_00f69a)
             >> 1);
    uVar32 = uVar24;
    if (uVar24 <= v_maf_seg_max) {
      uVar32 = v_maf_seg_max;
    }
    v_maf_seg_max = uVar32;
    uVar32 = uVar24;
    if (v_maf_seg_min <= uVar24) {
      uVar32 = v_maf_seg_min;
    }
    v_maf_seg_min = uVar32;
    if ((DAT_00fd18 & 2) == 0) {
      bVar4 = CARRY2(DAT_00f69e,uVar24);
      DAT_00f69e = DAT_00f69e + uVar24;
      DAT_00f6a0 = DAT_00f6a0 + (ushort)bVar4;
      DAT_00f6a6 = DAT_00f6a6 + 1;
    }
    else {
      bVar4 = CARRY2(DAT_00f6a2,uVar24);
      DAT_00f6a2 = DAT_00f6a2 + uVar24;
      DAT_00f6a4 = DAT_00f6a4 + (ushort)bVar4;
      DAT_00f6a8 = DAT_00f6a8 + 1;
    }
    uVar24 = DAT_00f9b0 & 0x3ff;
    if ((DAT_00fd18 & 1) == 0) {
      __atomic(3);
      bVar4 = CARRY2(DAT_00fcb2,uVar24);
      DAT_00fcb2 = DAT_00fcb2 + uVar24;
      DAT_00fcb4 = DAT_00fcb4 + (ushort)bVar4;
      DAT_00fcb6 = DAT_00fcb6 + 1;
    }
    else {
      __atomic(3);
      bVar4 = CARRY2(DAT_00fcb8,uVar24);
      DAT_00fcb8 = DAT_00fcb8 + uVar24;
      DAT_00fcba = DAT_00fcba + (ushort)bVar4;
      DAT_00fcbc = DAT_00fcbc + 1;
    }
    v_tick_div5 = v_tick_div5 + -1;
    if (v_tick_div5 == '\0') {
      v_sys_flags = v_sys_flags | 0x2000;
      v_tick_div5 = '\x05';
    }
    uVar24 = v_adc_kl15 & 0x3ff;
    if ((v_crk_flags & 1) == 0) {
      if (uVar24 < 0xa5) {
        v_pwr_flags = v_pwr_flags | 0x8000;
        DAT_00cd3c = DAT_00cd3c + -1;
        if (DAT_00cd3c == '\0') {
          v_crk_flags = v_crk_flags | 1;
          DAT_00cd3c = '\n';
        }
      }
      else {
        DAT_00cd3c = '\n';
      }
    }
    else if (uVar24 < 0xf9) {
      v_pwr_flags = v_pwr_flags | 0x8000;
      DAT_00cd3c = '\n';
    }
    else {
      DAT_00cd3c = DAT_00cd3c + -1;
      if (DAT_00cd3c == '\0') {
        v_crk_flags = v_crk_flags & 0xfffe;
        DAT_00cd3c = '\n';
      }
    }
    if (DAT_00cd3d == '\0') {
      if ((v_sys_flags & 0x2000) != 0) {
        DAT_00cd3d = '\b';
        DAT_00f71c = 0;
      }
    }
    else {
      DAT_00f71c = DAT_00f71c + uVar24;
      DAT_00cd3d = DAT_00cd3d + -1;
      if (DAT_00cd3d == '\0') {
        v_kl15_adc_avg = DAT_00f71c >> 3;
      }
    }
    if ((v_adc_kl15 & 0xf000) == 0xe000) {
      v_adc_dead_cnt = '\0';
      v_adc_kl15 = v_adc_kl15 ^ 0xf000;
    }
    else {
      v_adc_dead_cnt = v_adc_dead_cnt + '\x01';
      if (v_adc_dead_cnt == -0x38) {
        __service_watchdog();
        do {
                    /* WARNING: Do nothing block with infinite loop */
        } while( true );
      }
    }
    DAT_00fcea = 0xf9ac;
    __atomic(2);
    if ((v_sys_flags2 & 1) == 0) {
      ADCON = 0x2af;
    }
    else {
      v_sys_flags = v_sys_flags | 0x8000;
    }
    v_sys_flags = v_sys_flags | 0x40;
    if ((v_mon_status & 0x200) != 0) {
      DAT_00cf15 = DAT_00cf15 + '\x01';
    }
    if ((DAT_00fde0 & 1) == 0) {
      if ((!(bool)(((byte)(v_crk_flags3 >> 8) & 2) >> 1 ^ (byte)((P7 & 0x40) >> 6))) &&
         ((P4 & 0x10) == 0)) {
        if ((P7 & 0x40) == 0) {
          v_crk_flags3 = v_crk_flags3 | 0x80;
        }
        else {
          v_crk_flags3 = v_crk_flags3 | 0x40;
        }
      }
      v_crk_flags3 = v_crk_flags3 & 0xfdff | ((P7 & 0x40) >> 6) << 9;
    }
    if ((v_nvm_flags & 0x2000) != 0) {
      puVar16 = (ushort *)(ushort)DAT_00cd18;
      goto switchD_0a0736_caseD_f8;
    }
    break;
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
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xd3:
    goto switchD_0a0736_caseD_e9;
  case 0xd5:
    goto switchD_0a0736_caseD_eb;
  case 0xd6:
    return in_r4;
  case 0xd7:
    goto switchD_0a0736_caseD_ed;
  case 0xd8:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xd9:
    _BUSCON1 = _BUSCON1 & 0xfffb;
    goto code_r0x0a81d8;
  case 0xda:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xdb:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xdc:
                    /* WARNING: Could not recover jumptable at 0x0a1f40. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    puVar26 = (ushort *)(*(code *)(ZEXT23(in_r1) | 0xa0000))();
    return puVar26;
  case 0xdd:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xde:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xdf:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xe0:
    goto LAB_0a1dc2;
  case 0xe2:
switchD_0a0736_caseD_f8:
                    /* WARNING: Could not recover jumptable at 0x0a1c84. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    puVar26 = (ushort *)(*(code *)((uint3)*(ushort *)((short)puVar16 + -0x491e) | 0xa0000))();
    return puVar26;
  case 0xe3:
    goto switchD_0a0736_caseD_f9;
  case 0xe4:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xe5:
    DPP0 = DPP0 + sRam00f0f7;
    if ((ushort *)((short)&DAT_070077 + 1) < unaff_r6) {
      unaff_r6 = unaff_r6 + -0x3c;
    }
    CCM1 = uVar8 & 0xf0ff | 0x6f0;
    in_r2 = (ushort *)((short)in_r2 - (short)T0);
    CC6 = unaff_r6;
switchD_0a0736_caseD_34:
    in_r2 = (ushort *)-(short)in_r2;
    uVar32 = (ushort)((short)in_r2 < 0);
switchD_0a0736_caseD_bb:
    if ((bool)((byte)uVar32 & 1)) {
      in_r2 = in_r2 + 0x3c;
    }
    if (puVar26 <= in_r2) {
      CC6IC = CC6IC | 0x80;
      return in_r4;
    }
    return in_r4;
  case 0xe6:
    goto switchD_0a0736_caseD_fc;
  case 0xe7:
    goto switchD_0a0736_caseD_fd;
  case 0xe8:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xe9:
    goto switchD_0a0736_caseD_ff;
  case 0xea:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xeb:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xec:
    return in_r4;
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
    if (!bVar4) {
      return in_r4;
    }
code_r0x0a161e:
    CC7IC = CC7IC | 0x80;
LAB_0a1636:
    SSCEIC = SSCEIC & 0xff7f;
    uVar24 = v_spark_q_rd + 2 & 7;
    v_spark_q_rd = (byte)uVar24;
    if (v_spark_q_rd != v_spark_q_wr) {
      CC27 = *(ushort **)(uVar24 - 0x904);
      CCM6 = CCM6 & 0xfff | 0xe000;
      if ((CC27 == T8) || ((short)CC27 - (short)T8 < 0)) {
        SSCEIC = SSCEIC | 0x80;
      }
    }
    return in_r4;
  case 0xf3:
    goto switchD_0a0e5a_caseD_f3;
  case 0xf4:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xf5:
    DAT_00fd0e = DAT_00fd0e & 0xffb9 | 0xf2;
    goto code_r0x0a01dc;
  case 0xf6:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xf7:
    goto switchD_0a0e5a_caseD_f7;
  case 0xf8:
switchD_0a0e5a_caseD_f8:
    v_pwr_flags = v_pwr_flags | 0x400;
    puVar12 = (undefined1 *)puVar11;
LAB_0a12c2:
    if ((DAT_00f710 == (undefined1 *)0x0) && ((T3 & 0x8000) == 0)) {
      uVar32 = (ushort)puVar26 | T3;
    }
    else {
      uVar32 = (ushort)puVar26 | 0x7fff;
    }
    uVar24 = uVar32;
    if ((v_pwr_flags & 8) == 0) {
      uVar24 = v_coil_burn_time;
      DAT_00f6f8 = uVar32;
    }
LAB_0a12e8:
    v_coil_burn_time = uVar24;
    puVar26 = T0;
    if (T0 == (ushort *)0x0) {
      puVar26 = (ushort *)((short)&DAT_070077 + 1);
    }
    sVar25 = (short)puVar26 - (short)CC5;
    if (sVar25 == 0) {
      in_r4 = (ushort *)((short)in_r4 << 8);
      puVar12 = puVar12 + (short)(ZEXT24(in_r4) * ZEXT24(puVar12) >> 0x10);
    }
    else {
      if (sVar25 < 0) {
        sVar25 = sVar25 + 0x78;
      }
      if (sVar25 == 1) {
        in_r4 = (ushort *)((short)in_r4 << 8);
        puVar12 = (undefined1 *)(ZEXT24(in_r4) * ZEXT24(puVar12) >> 0x10);
      }
      else {
        puVar12 = (undefined1 *)0x0;
      }
    }
    CC5 = (ushort *)(puVar12 + (short)CC15);
    if ((DAT_00fd88 & 0x800) == 0) {
      uVar24 = CCM1 & 0xff2f;
    }
    else {
      uVar24 = CCM1 & 0xff1f;
    }
    CCM1 = uVar24 | 0xf0;
    if ((CC5 == T1) || ((short)CC5 - (short)T1 < 0)) {
      CC5IC = CC5IC | 0x80;
    }
    DAT_00cd2d = 10;
    return in_r4;
  case 0xf9:
    goto switchD_0a0e5a_caseD_f9;
  case 0xfa:
    goto switchD_0a0e5a_caseD_fa;
  case 0xfb:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xfc:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xfd:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xfe:
switchD_0a0e5a_caseD_fe:
    v_coil_on_bits = bVar23;
    T2CON = 0xdc;
    DAT_00f718 = T1;
LAB_0a110c:
    v_coil_on_bits = v_coil_on_bits | 8;
LAB_0a1112:
    uVar24 = (short)((uint)v_ign_dwell_factor * ZEXT24(in_r4) >> 0x10) * 2;
    if (0x493e < uVar24) {
      uVar24 = 0x493e;
    }
    puVar26 = (ushort *)(uVar24 + (short)T8);
    uVar24 = (ushort)v_spark_q_wr;
    *(undefined2 *)(&v_spark_q_id + uVar24) = 6;
    *(ushort **)(&v_spark_q_time + uVar24) = puVar26;
    goto LAB_0a113a;
  case 0xff:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  if ((v_nvm_flags & 0x4000) != 0) {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
LAB_0a1dc2:
  DAT_00f414 = DAT_00f414 + 1;
  return in_r4;
switchD_0a0736_caseD_ca:
  register0x0000 = (BADSPACEBASE *)((short)register0x0000 + -6);
  goto code_r0x0a0e38;
LAB_0a0a1c:
  if ((byte)uVar24 == v_spark_q_rd) {
    CCM6 = CCM6 & 0xfff | 0xe000;
    CC27 = puVar26;
    if ((puVar26 == T8) || ((short)puVar26 - (short)T8 < 0)) {
      SSCEIC = SSCEIC | 0x80;
    }
LAB_0a0a66:
    cVar21 = (char)T0;
    if ((v_pwr_flags & 4) == 0) {
      bVar23 = cVar21 - 0x20;
    }
    else {
      bVar23 = cVar21 + 0xa4;
    }
    if ((char)bVar23 < '\0') {
      bVar23 = bVar23 + 0x78;
    }
    if (bVar23 < 0x20) {
      DAT_00cd2c = 6;
      if ((v_pwr_flags & 4) == 0) {
        sVar25 = (short)&DAT_07003f;
        cVar19 = ' ';
      }
      else {
        sVar25 = (short)&DAT_070003;
        cVar19 = '\\';
      }
      CC7 = (ushort *)(sVar25 + 1);
      CCM1 = CCM1 & 0xfff | 0x6000;
      bVar23 = -(cVar19 - cVar21);
      if ((char)bVar23 < '\0') {
        bVar23 = bVar23 + 0x78;
      }
      if (0x1f < bVar23) {
        CC7IC = CC7IC | 0x80;
      }
    }
    else {
      if ((v_pwr_flags & 4) == 0) {
        cVar19 = (char)(((ushort)DAT_070d31 << 4) >> 8);
        bVar23 = cVar19 + 0x40;
        cVar28 = ' ';
      }
      else {
        cVar19 = (char)(((ushort)DAT_070d31 << 4) >> 8);
        bVar23 = cVar19 + 0x7c;
        cVar28 = '\\';
      }
      if (0x78 < bVar23) {
        bVar23 = bVar23 + 0x88;
      }
      CC7 = (ushort *)(ushort)bVar23;
      CCM1 = CCM1 & 0xfff | 0x6000;
      bVar23 = -(cVar28 - cVar21);
      if ((char)bVar23 < '\0') {
        bVar23 = bVar23 + 0x78;
      }
      if ((byte)(cVar19 + 0x20U) <= bVar23) {
        CC7IC = CC7IC | 0x80;
      }
      DAT_00cd2c = 8;
    }
    v_spark_q_wr = v_spark_q_wr + 2 & 7;
    return in_r4;
  }
  uVar32 = uVar24 - 2 & 7;
  if (*(short *)(&v_spark_q_time + uVar32) - (short)puVar26 < 0) goto LAB_0a0a66;
  uVar31 = *(undefined2 *)(&v_spark_q_time + uVar32);
  *(ushort **)(&v_spark_q_time + uVar32) = puVar26;
  *(undefined2 *)(&v_spark_q_time + uVar24) = uVar31;
  uVar31 = *(undefined2 *)(&v_spark_q_id + uVar32);
  *(undefined2 *)(&v_spark_q_id + uVar32) = *(undefined2 *)(&v_spark_q_id + uVar24);
  *(undefined2 *)(&v_spark_q_id + uVar24) = uVar31;
  puVar26 = *(ushort **)(&v_spark_q_time + uVar32);
  uVar24 = uVar32;
  goto LAB_0a0a1c;
switchD_0a0736_caseD_41:
  do {
    *(ushort *)((uint3)((ushort)(in_r1 + 1) & 0x3fff) + 0x70000) = *puVar17;
    *(undefined1 *)((uint3)((ushort)(in_r1 + 2) & 0x3fff) + 0x70000) = *(undefined1 *)(puVar17 + 1);
    if ((*(byte *)((uint3)((ushort)(puVar26 + 1) & 0x3fff) + 0x70000) & 1) != 0) {
      *(ushort *)((uint3)((ushort)(in_r3 + 1) & 0x3fff) + 0x70000) = puVar17[2];
      *(ushort *)((uint3)((ushort)(in_r3 + 2) & 0x3fff) + 0x70000) = puVar17[3];
    }
    *(undefined2 *)((uint3)((ushort)in_r3 & 0x3fff) + 0x70000) = 0xe7ff;
    do {
      while( true ) {
        while( true ) {
          while( true ) {
            uVar24 = (ushort)C2IR;
            if (uVar24 == 0) {
              if (((ushort)unaff_r6 & 2) != 0) {
                DAT_00f7d4 = 0;
                v_sched_evt_overrun =
                     v_sched_evt_overrun & 0xefff |
                     v_sched_evt_overrun & 0x1000 | v_sched_evt_pend & 0x1000;
                v_sched_evt_pend = v_sched_evt_pend & 0xefff | v_sched_evt_enable & 0x1000;
              }
              return in_r4;
            }
            if (uVar24 != 1) break;
            if ((bool)((byte)unaff_r6 & 1 ^ (byte)PSW & 1)) {
              uVar24 = (ushort)unaff_r6 & 1;
              unaff_r6 = (ushort *)((ushort)unaff_r6 & 0xfffe | 2 | C2CSR >> 0xf);
              if (uVar24 == 1) {
                DAT_00f7d6 = DAT_00f7d6 | 4;
              }
              else {
                DAT_00f7d6 = DAT_00f7d6 | 8;
              }
            }
          }
          sVar25 = uVar24 - 3;
          if (sVar25 < 0) {
            sVar25 = 0xe;
          }
          sVar3 = sVar25 * 0x10;
          in_r3 = (ushort *)(sVar3 + -0x11f0);
          *(undefined2 *)((uint3)((ushort)in_r3 & 0x3fff) + 0x70000) = 0xfffd;
          in_r4 = (ushort *)(0x8000 >> sVar25);
          if ((*(byte *)((uint3)(sVar3 + 0xee16U & 0x3fff) + 0x70000) & 8) != 0) break;
          DAT_00f7d6 = DAT_00f7d6 | 2;
          DAT_00f7da = DAT_00f7da | (ushort)in_r4;
          unaff_r6 = (ushort *)((ushort)unaff_r6 | 2);
        }
        puVar2 = *(undefined2 **)(sVar25 * 2 + -0x1872);
        if (puVar2 != (undefined2 *)0x0) break;
        DAT_00f7d6 = DAT_00f7d6 | 1;
        DAT_00f7d8 = DAT_00f7d8 | (ushort)in_r4;
        unaff_r6 = (ushort *)((ushort)unaff_r6 | 2);
      }
      *(undefined1 *)((uint3)((short)puVar2 + 0xbU & 0x3fff) + 0x70000) = 3;
      if ((*(byte *)((uint3)((ushort)(puVar2 + 1) & 0x3fff) + 0x70000) & 0x80) != 0) {
        DAT_00f7d6 = DAT_00f7d6 | 1;
        DAT_00f7d8 = DAT_00f7d8 | (ushort)in_r4;
        unaff_r6 = (ushort *)((ushort)unaff_r6 | 2);
      }
      puVar26 = (ushort *)*puVar2;
      *(ushort **)(sVar25 * 2 + -0x1872) = puVar26;
    } while (puVar26 == (ushort *)0x0);
    *(undefined2 *)((uint3)((ushort)in_r3 & 0x3fff) + 0x70000) = 0xfaff;
    *(undefined1 *)((uint3)((short)puVar26 + 0xbU & 0x3fff) + 0x70000) = 4;
    *(undefined1 *)((uint3)(sVar3 + 0xee17U & 0x3fff) + 0x70000) =
         *(undefined1 *)((short)puVar26 + 3);
    *(ushort *)((uint3)(sVar3 + 0xee18U & 0x3fff) + 0x70000) = puVar26[2];
    in_r1 = (ushort *)(sVar3 + -0x11e6);
    puVar17 = puVar26 + 4;
    *(ushort *)((uint3)((ushort)in_r1 & 0x3fff) + 0x70000) = puVar26[3];
  } while( true );
switchD_0a0736_caseD_36:
  if ((byte)puVar26 == v_spark_q_rd) {
    CCM6 = CCM6 & 0xfff | 0xe000;
    CC27 = in_r2;
    if ((in_r2 == T8) || ((short)in_r2 - (short)T8 < 0)) {
      SSCEIC = SSCEIC | 0x80;
    }
LAB_0a034c:
    v_spark_q_wr = v_spark_q_wr + 2 & 7;
    cVar21 = (char)T0;
    if ((v_pwr_flags & 2) == 0) {
      bVar23 = cVar21 - 2;
    }
    else {
      bVar23 = cVar21 - 0x3e;
    }
    if ((char)bVar23 < '\0') {
      bVar23 = bVar23 + 0x78;
    }
    if (bVar23 < 0x20) {
      DAT_00cd2b = 6;
      if ((v_pwr_flags & 2) == 0) {
        sVar25 = (short)&DAT_070021;
        cVar19 = '\x02';
      }
      else {
        sVar25 = (short)&DAT_07005d;
        cVar19 = '>';
      }
      CC6 = (ushort *)(sVar25 + 1);
      CCM1 = CCM1 & 0xf0ff | 0x600;
      bVar23 = -(cVar19 - cVar21);
      if ((char)bVar23 < '\0') {
        bVar23 = bVar23 + 0x78;
      }
      if (0x1f < bVar23) {
        CC6IC = CC6IC | 0x80;
      }
    }
    else {
      if ((v_pwr_flags & 2) == 0) {
        cVar21 = (char)(((ushort)DAT_070d31 << 4) >> 8);
        bVar23 = cVar21 + 0x20;
        bVar29 = cVar21 + 0x22;
        cVar21 = '\x02';
      }
      else {
        in_r2 = (ushort *)((ushort)(byte)((char)(((ushort)DAT_070d31 << 4) >> 8) + 0x20) << 8);
code_r0x0a03c2:
        bVar23 = (byte)((ushort)in_r2 >> 8);
        bVar29 = bVar23 + 0x3e;
        cVar21 = '>';
      }
      if (0x78 < bVar29) {
        bVar29 = bVar29 + 0x88;
      }
      CC6 = (ushort *)(ushort)bVar29;
      CCM1 = CCM1 & 0xf0ff | 0x600;
      bVar29 = -(cVar21 - (char)T0);
      if ((char)bVar29 < '\0') {
        bVar29 = bVar29 + 0x78;
      }
      if (bVar23 <= bVar29) {
        CC6IC = CC6IC | 0x80;
      }
      DAT_00cd2b = 8;
    }
    return in_r4;
  }
  puVar30 = (ushort *)((ushort)(puVar26 + -1) & 7);
  if (*(short *)(&v_spark_q_time + ZEXT23(puVar30)) - (short)in_r2 < 0) goto LAB_0a034c;
  uVar31 = *(undefined2 *)(&v_spark_q_time + ZEXT23(puVar30));
  *(ushort **)(&v_spark_q_time + ZEXT23(puVar30)) = in_r2;
  *(undefined2 *)(&v_spark_q_time + ZEXT23(puVar26)) = uVar31;
  uVar31 = *(undefined2 *)(&v_spark_q_id + ZEXT23(puVar30));
  *(undefined2 *)(&v_spark_q_id + ZEXT23(puVar30)) =
       *(undefined2 *)(&v_spark_q_id + ZEXT23(puVar26));
  *(undefined2 *)(&v_spark_q_id + ZEXT23(puVar26)) = uVar31;
  in_r2 = *(ushort **)(&v_spark_q_time + ZEXT23(puVar30));
  puVar26 = puVar30;
  goto switchD_0a0736_caseD_36;
LAB_0a113a:
  if ((byte)uVar24 == v_spark_q_rd) {
    CCM6 = CCM6 & 0xfff | 0xe000;
    CC27 = puVar26;
    if ((puVar26 == T8) || ((short)puVar26 - (short)T8 < 0)) {
      SSCEIC = SSCEIC | 0x80;
    }
LAB_0a1184:
    v_spark_q_wr = v_spark_q_wr + 2 & 7;
    cVar21 = (char)T0;
    if ((v_pwr_flags & 8) == 0) {
      bVar23 = cVar21 - 0x3e;
    }
    else {
      bVar23 = cVar21 - 2;
    }
    if ((char)bVar23 < '\0') {
      bVar23 = bVar23 + 0x78;
    }
    if (bVar23 < 0x20) {
      if ((v_pwr_flags & 8) == 0) {
        bVar23 = 0x5e;
        cVar19 = '>';
      }
      else {
        bVar23 = 0x22;
        cVar19 = '\x02';
      }
      puVar26 = (ushort *)CONCAT11(bVar23,(char)puVar26);
      CCM1 = CCM1 & 0xff9f | 0xf0;
      bVar29 = -(cVar19 - cVar21);
      if ((char)bVar29 < '\0') {
        bVar29 = bVar29 + 0x78;
      }
      if (0x1f < bVar29) {
        DAT_00cd2d = 6;
        CC5 = (ushort *)(ushort)bVar23;
        CC5IC = CC5IC | 0x80;
        return puVar26;
      }
      DAT_00cd2d = 6;
      CC5 = (ushort *)(ushort)bVar23;
      return puVar26;
    }
switchD_0a0736_caseD_1c:
    if ((v_pwr_flags & 8) == 0) {
      cVar21 = (char)(((ushort)DAT_070d31 << 4) >> 8);
      puVar26 = (ushort *)CONCAT11(cVar21 + '^',(char)((ushort)DAT_070d31 << 4));
      cVar19 = '>';
    }
    else {
      cVar21 = (char)(((ushort)DAT_070d31 << 4) >> 8);
      puVar26 = (ushort *)CONCAT11(cVar21 + '\"',(char)((ushort)DAT_070d31 << 4));
      cVar19 = '\x02';
    }
    bVar23 = (byte)((ushort)puVar26 >> 8);
    if (0x78 < bVar23) {
      puVar26 = (ushort *)CONCAT11(bVar23 + 0x88,(char)puVar26);
    }
    bVar23 = -(cVar19 - (char)T0);
    if ((char)bVar23 < '\0') {
      bVar23 = bVar23 + 0x78;
    }
    if ((byte)(cVar21 + 0x20U) <= bVar23) {
      CC5IC = CC5IC | 0x80;
    }
    DAT_00cd2d = 8;
    CC5 = (ushort *)((ushort)puVar26 >> 8);
    CCM1 = CCM1 & 0xff9f | 0xf0;
    return puVar26;
  }
  uVar32 = uVar24 - 2 & 7;
  if (*(short *)(&v_spark_q_time + uVar32) - (short)puVar26 < 0) goto LAB_0a1184;
  uVar31 = *(undefined2 *)(&v_spark_q_time + uVar32);
  *(ushort **)(&v_spark_q_time + uVar32) = puVar26;
  *(undefined2 *)(&v_spark_q_time + uVar24) = uVar31;
  uVar31 = *(undefined2 *)(&v_spark_q_id + uVar32);
  *(undefined2 *)(&v_spark_q_id + uVar32) = *(undefined2 *)(&v_spark_q_id + uVar24);
  *(undefined2 *)(&v_spark_q_id + uVar24) = uVar31;
  puVar26 = *(ushort **)(&v_spark_q_time + uVar32);
  uVar24 = uVar32;
  goto LAB_0a113a;
switchD_0a0736_caseD_27:
  do {
    if (puVar26 == (ushort *)*in_r1 || puVar26 < (ushort *)*in_r1) {
      puVar26 = *(ushort **)((uint3)((ushort)in_r1 & 0x3fff) + 0x70000);
      in_r4 = in_r1;
    }
    in_r1 = in_r1 + 1;
    param_2 = (ushort *)((short)param_2 + -1);
  } while (param_2 != (ushort *)0x0);
  return (ushort *)((ushort)((short)in_r4 - (short)param_1) >> 1);
switchD_0a0736_caseD_16:
  puVar12 = (undefined1 *)(*(short *)(DAT_00fcfe - 2) - *(short *)(DAT_00fcfe - 4));
  if ((undefined1 *)&DAT_070016 <= puVar12) {
    v_tooth_period = puVar12;
  }
  uVar32 = (ushort)v_coil_dwell._1_1_;
  uVar24 = (short)v_coil_dwell * 0x100;
  if ((0x48 < uVar32) && ((0x49 < uVar32 || (0x3dff < uVar24)))) {
    uVar32 = 0x49;
    uVar24 = 0x3e00;
  }
  in_r4 = (ushort *)(ushort *)(CONCAT22(uVar32,uVar24) / ZEXT24(v_tooth_period));
  if ((uVar7 & 4) == 0) {
code_r0x0a0ea8:
    if (in_r4 < (ushort *)0x1e00) goto LAB_0a0eb2;
  }
  in_r4 = (ushort *)0x1e00;
LAB_0a0eb2:
  puVar26 = (ushort *)((ushort)DAT_070d31 * 0x10 + 0x2000);
  bVar23 = (byte)((ushort)((short)puVar26 - (short)in_r4) >> 8);
  if (puVar26 < in_r4) {
    bVar23 = 0;
  }
  if ((v_pwr_flags & 8) == 0) {
    puVar26 = CC5 + -0x1f;
  }
  else {
    puVar26 = CC5 + -1;
  }
  if ((short)puVar26 < 0) {
    puVar26 = puVar26 + 0x3c;
  }
  if ((byte)puVar26 < bVar23) {
    bVar23 = bVar23 - (byte)puVar26;
    in_r4 = CC5;
    if (bVar23 < 0x10) {
      if ((v_crk_flags2 & 0x100) == 0) {
        puVar26 = (ushort *)(ushort)bVar23;
        unaff_r6 = CC5;
switchD_0a0736_caseD_9a:
        _P0L = _P0L + -0x7a84;
        unaff_r6 = (ushort *)((short)unaff_r6 + (short)puVar26);
switchD_0a0736_caseD_8f:
        DAT_00cd2d = 2;
      }
      else {
        puVar26 = (ushort *)&DAT_070001;
        unaff_r6 = (ushort *)((short)CC5 + 1);
        DAT_00cd2d = 0x12;
      }
    }
    else {
      puVar26 = (ushort *)&DAT_070010;
      unaff_r6 = CC5 + 8;
    }
LAB_0a0f22:
    if ((ushort *)((short)&DAT_070077 + 1) < unaff_r6) {
      unaff_r6 = unaff_r6 + -0x3c;
    }
    CCM1 = CCM1 & 0xff9f | 0xf0;
    puVar16 = (ushort *)-((short)in_r4 - (short)T0);
    if ((short)puVar16 < 0) {
      puVar16 = puVar16 + 0x3c;
    }
    CC5 = unaff_r6;
    if (puVar26 <= puVar16) {
      CC5IC = CC5IC | 0x80;
    }
  }
  else {
switchD_0a0736_caseD_18:
    if ((v_pwr_flags & 8) == 0) {
      puVar26 = T0 + -0x1f;
    }
    else {
      puVar26 = T0 + -1;
    }
    if ((short)puVar26 < 0) {
      puVar26 = puVar26 + 0x3c;
    }
    uVar24 = (ushort)DAT_070d31 << 4;
    bVar23 = (char)(uVar24 >> 8) + 0x21;
    uVar32 = CONCAT11(bVar23 - (byte)puVar26,(char)uVar24);
    if (bVar23 < (byte)puVar26) {
      uVar32 = uVar24 & 0xff;
    }
    puVar12 = (undefined1 *)
              (*(short *)((uint3)DAT_00fcfe + 0xfffe) - *(short *)((uint3)DAT_00fcfe + 0xfffc));
    if ((undefined1 *)&DAT_070016 <= puVar12) {
      v_tooth_period = puVar12;
    }
    if ((ushort)((uint)uVar32 * ZEXT24(v_tooth_period) >> 0x10) < 0x100) {
      puVar26 = (ushort *)CONCAT11(MDH,DAT_00fe0f);
    }
    else {
      puVar26 = (ushort *)0xffff;
    }
    if ((ushort)(ZEXT24(v_tooth_period) * 0x1e00 >> 0x10) < 0x100) {
      puVar30 = (ushort *)CONCAT11(MDH,DAT_00fe0f);
    }
    else {
      puVar30 = (ushort *)0xffff;
    }
    if (((v_crk_flags2 & 0x100) != 0) && ((undefined1 *)0x493d < puVar30)) {
      puVar30 = (ushort *)0x493e;
    }
    if (v_coil_dwell <= puVar30) {
      puVar30 = v_coil_dwell;
    }
    puVar16 = puVar26;
    if (puVar30 <= puVar26) {
      puVar16 = puVar30;
    }
    CC5 = (ushort *)(((short)puVar26 - (short)puVar16) + (short)CC15);
    DAT_00cd2d = 4;
    if ((DAT_00fd88 & 8) == 0) {
      uVar24 = CCM1 & 0xff2f;
    }
    else {
      uVar24 = CCM1 & 0xff1f;
      DAT_00fd88 = DAT_00fd88 | 0x800;
    }
    CCM1 = uVar24 | 0xf0;
    if ((CC5 == T1) || ((short)CC5 - (short)T1 < 0)) {
      CC5IC = CC5IC | 0x80;
    }
  }
  return puVar16;
}


/* ---- disassembly ----
0a0114  mov r0,0xfcfe
0a0118  mov r5,[r0+#0xfffc]
0a0e38  scxt 0xfe10,#0xf304
0a0e3c  atomic #0x1
0a0e3e  bfldh 0xff10,#0xf0,#0x90
0a0e42  bfldl 0xff54,#0x0,#0xf0
0a0e46  scxt 0xff0e,#0x0
0a0e4a  push 0xfe0c
0a0e4c  push 0xfe0e
0a0e4e  mov r8,#0xcd31
0a0e52  movbz r5,0xcd2d
0a0e56  mov r5,[r5+#0xb69c]
0a0e5a  switchD: jmpi cc_UC,[r5]
0a0e5c  caseD_16: mov r0,0xfcfe
0a0e60  mov r5,[r0+#0xfffc]
0a0e64  mov r0,[r0+#0xfffe]
0a0e68  sub r0,r5
0a0e6a  cmp r0,#0x16
0a0e6e  jmpr cc_NC,0x0a0e76
0a0e70  mov r0,0xf77c
0a0e74  jmpr cc_UC,0x0a0e7a
0a0e76  LAB_0a0e76: mov 0xf77c,r0
0a0e7a  LAB_0a0e7a: movbz 0xfe0c,0xf6ed
0a0e7e  mov r5,0xf6ec
0a0e82  shl r5,#0x8
0a0e84  mov 0xfe0e,r5
0a0e88  cmp 0xfe0c,#0x49
0a0e8c  jmpr cc_C,0x0a0e9e
0a0e8e  jmpr cc_UGT,0x0a0e96
0a0e90  cmp 0xfe0e,#0x3e00
0a0e94  jmpr cc_C,0x0a0e9e
0a0e96  LAB_0a0e96: mov 0xfe0c,#0x49
0a0e9a  mov 0xfe0e,#0x3e00
0a0e9e  LAB_0a0e9e: divlu r0
0a0ea0  jb 0xff10.0x2,0x0a0eae
0a0ea4  mov r4,0xfe0e
0a0ea8  cmp r4,#0x1e00
0a0eac  jmpr cc_C,0x0a0eb2
0a0eae  LAB_0a0eae: mov r4,#0x1e00
0a0eb2  LAB_0a0eb2: jnb 0xfd8a.0x3,0x0a0ebc
0a0eb6  mov r5,#0x0
0a0eb8  movb RL5,[r8]
0a0eba  jmpr cc_UC,0x0a0ec0
0a0ebc  LAB_0a0ebc: mov r5,#0x0
0a0ebe  movb RL5,[r8]
0a0ec0  LAB_0a0ec0: shl r5,#0x4
0a0ec2  add r5,#0x2000
0a0ec6  sub r5,r4
0a0ec8  jmpr cc_NC,0x0a0ece
0a0eca  mov r5,0xff1c
0a0ece  LAB_0a0ece: mov r0,0xfe8a
0a0ed2  jb 0xfd8a.0x3,0x0a0edc
0a0ed6  sub r0,#0x3e
0a0eda  jmpr cc_UC,0x0a0ede
0a0edc  LAB_0a0edc: sub r0,#0x2
0a0ede  LAB_0a0ede: cmp r0,#0x0
0a0ee0  jmpr cc_SGE,0x0a0ee6
0a0ee2  add r0,#0x78
0a0ee6  LAB_0a0ee6: cmpb RH5,RL0
0a0ee8  jmpr cc_UGT,0x0a0eee
0a0eea  jmpa cc_UC,0x0a1010
0a0eee  LAB_0a0eee: mov r4,0xfe8a
0a0ef2  mov r6,0xfe8a
0a0ef6  subb RH5,RL0
0a0ef8  cmpb RH5,#0x10
0a0efc  jmpr cc_NC,0x0a0f1c
0a0efe  jb 0xfd8e.0x8,0x0a0f0e
0a0f02  shr r5,#0x8
0a0f04  add r6,r5
0a0f06  caseD_8f: movb RL0,#0x2
0a0f08  movb 0xcd2d,RL0
0a0f0c  jmpr cc_UC,0x0a0f22
0a0f0e  LAB_0a0f0e: mov r5,#0x1
0a0f10  add r6,r5
0a0f12  movb RL0,#0x12
0a0f16  movb 0xcd2d,RL0
0a0f1a  jmpr cc_UC,0x0a0f22
0a0f1c  LAB_0a0f1c: mov r5,#0x10
0a0f20  add r6,r5
0a0f22  LAB_0a0f22: cmp r6,#0x78
0a0f26  jmpr cc_ULE,0x0a0f2c
0a0f28  sub r6,#0x78
0a0f2c  LAB_0a0f2c: mov 0xfe8a,r6
0a0f30  bfldl 0xff54,#0x60,#0xf0
0a0f34  sub r4,0xfe50
0a0f38  neg r4
0a0f3a  cmp r4,#0x0
0a0f3c  jmpr cc_SGE,0x0a0f42
0a0f3e  add r4,#0x78
0a0f42  LAB_0a0f42: cmp r4,r5
0a0f44  jmpr cc_C,0x0a0f48
0a0f46  bset 0xff82.0x7
0a0f48  LAB_0a0f48: jmpa cc_UC,0x0a1542
0a0f4c  caseD_28: mov r0,0xfcfe
0a0f50  mov r5,[r0+#0xfffc]
0a0f54  mov r0,[r0+#0xfffe]
0a0f58  sub r0,r5
0a0f5a  cmp r0,#0x16
0a0f5e  jmpr cc_NC,0x0a0f66
0a0f60  mov r0,0xf77c
0a0f64  jmpr cc_UC,0x0a0f6a
0a0f66  LAB_0a0f66: mov 0xf77c,r0
0a0f6a  LAB_0a0f6a: movbz 0xfe0c,0xf6ed
0a0f6e  mov r5,0xf6ec
0a0f72  shl r5,#0x8
0a0f74  mov 0xfe0e,r5
0a0f78  cmp 0xfe0c,#0x49
0a0f7c  jmpr cc_C,0x0a0f8e
0a0f7e  jmpr cc_UGT,0x0a0f86
0a0f80  cmp 0xfe0e,#0x3e00
0a0f84  jmpr cc_C,0x0a0f8e
0a0f86  LAB_0a0f86: mov 0xfe0c,#0x49
0a0f8a  mov 0xfe0e,#0x3e00
0a0f8e  LAB_0a0f8e: divlu r0
0a0f90  jb 0xff10.0x2,0x0a0f9e
0a0f94  mov r6,0xfe0e
0a0f98  cmp r6,#0x1e00
0a0f9c  jmpr cc_C,0x0a0fa2
0a0f9e  LAB_0a0f9e: mov r6,#0x1e00
0a0fa2  LAB_0a0fa2: mov r0,0xfe8a
0a0fa6  jb 0xfd8a.0x3,0x0a0fb0
0a0faa  sub r0,#0x3e
0a0fae  jmpr cc_UC,0x0a0fb2
0a0fb0  LAB_0a0fb0: sub r0,#0x2
0a0fb2  LAB_0a0fb2: cmp r0,#0x0
0a0fb4  jmpr cc_SGE,0x0a0fba
0a0fb6  add r0,#0x78
0a0fba  LAB_0a0fba: jnb 0xfd8a.0x3,0x0a0fc4
0a0fbe  mov r5,#0x0
0a0fc0  movb RL5,[r8]
0a0fc2  jmpr cc_UC,0x0a0fc8
0a0fc4  LAB_0a0fc4: mov r5,#0x0
0a0fc6  movb RL5,[r8]
0a0fc8  LAB_0a0fc8: shl r5,#0x4
0a0fca  add r5,#0x2000
0a0fce  sub r5,r6
0a0fd0  jmpr cc_NC,0x0a0fd6
0a0fd2  mov r5,0xff1c
0a0fd6  LAB_0a0fd6: cmpb RH5,RL0
0a0fd8  jmpr cc_UGT,0x0a0fdc
0a0fda  jmpr cc_UC,0x0a1010
0a0fdc  LAB_0a0fdc: mov r4,0xfe8a
0a0fe0  mov r5,0xfe8a
0a0fe4  add r5,#0x1
0a0fe6  cmp r5,#0x78
0a0fea  jmpr cc_ULE,0x0a0ff0
0a0fec  sub r5,#0x78
0a0ff0  LAB_0a0ff0: mov 0xfe8a,r5
0a0ff4  bfldl 0xff54,#0x60,#0xf0
0a0ff8  sub r4,0xfe50
0a0ffc  neg r4
0a0ffe  cmp r4,#0x0
0a1000  jmpr cc_SGE,0x0a1006
0a1002  add r4,#0x78
0a1006  LAB_0a1006: cmp r4,#0x1
0a1008  jmpr cc_C,0x0a100c
0a100a  bset 0xff82.0x7
0a100c  LAB_0a100c: jmpa cc_UC,0x0a1542
0a1010  caseD_18: mov 0xfe8a,0xfe50
0a1014  mov r6,0xfe9e
0a1018  cmp 0xfe8a,0xfe50
0a101c  jmpr cc_NE,0x0a1010
0a101e  mov r0,0xfe8a
0a1022  jb 0xfd8a.0x3,0x0a102c
0a1026  sub r0,#0x3e
0a102a  jmpr cc_UC,0x0a102e
0a102c  LAB_0a102c: sub r0,#0x2
0a102e  LAB_0a102e: cmp r0,#0x0
0a1030  jmpr cc_SGE,0x0a1036
0a1032  add r0,#0x78
0a1036  LAB_0a1036: jnb 0xfd8a.0x3,0x0a1040
0a103a  mov r5,#0x0
0a103c  movb RL5,[r8]
0a103e  jmpr cc_UC,0x0a1044
0a1040  LAB_0a1040: mov r5,#0x0
0a1042  movb RL5,[r8]
0a1044  LAB_0a1044: shl r5,#0x4
0a1046  addb RH5,#0x21
0a104a  subb RH5,RL0
0a104c  jmpr cc_NC,0x0a1052
0a104e  movb RH5,0xff1c
0a1052  LAB_0a1052: mov r7,0xfcfe
0a1056  mov r4,[r7+#0xfffc]
0a105a  mov r7,[r7+#0xfffe]
0a105e  sub r7,r4
0a1060  cmp r7,#0x16
0a1064  jmpr cc_NC,0x0a106c
0a1066  mov r7,0xf77c
0a106a  jmpr cc_UC,0x0a1070
0a106c  LAB_0a106c: mov 0xf77c,r7
0a1070  LAB_0a1070: mulu r5,r7
0a1072  cmp 0xfe0c,#0xff
0a1076  jmpr cc_ULE,0x0a107e
0a1078  mov r5,0xff1e
0a107c  jmpr cc_UC,0x0a1086
0a107e  LAB_0a107e: movb RL5,0xfe0f
0a1082  movb RH5,0xfe0c
0a1086  LAB_0a1086: mov r0,#0x1e00
0a108a  mulu r7,r0
0a108c  cmp 0xfe0c,#0xff
0a1090  jmpr cc_ULE,0x0a1098
0a1092  mov r0,0xff1e
0a1096  jmpr cc_UC,0x0a10a0
0a1098  LAB_0a1098: movb RL0,0xfe0f
0a109c  movb RH0,0xfe0c
0a10a0  LAB_0a10a0: mov r7,r0
0a10a2  jnb 0xfd8e.0x8,0x0a10b0
0a10a6  cmp r7,#0x493e
0a10aa  jmpr cc_C,0x0a10b0
0a10ac  mov r7,#0x493e
0a10b0  LAB_0a10b0: mov r4,0xf6ec
0a10b4  cmp r4,r7
0a10b6  jmpr cc_ULE,0x0a10ba
0a10b8  mov r4,r7
0a10ba  LAB_0a10ba: cmp r5,r4
0a10bc  jmpr cc_NC,0x0a10c0
0a10be  mov r4,r5
0a10c0  LAB_0a10c0: sub r5,r4
0a10c2  add r5,r6
0a10c4  mov 0xfe8a,r5
0a10c8  movb RL5,#0x4
0a10ca  movb 0xcd2d,RL5
0a10ce  jnb 0xfd88.0x3,0x0a10da
0a10d2  bfldl 0xff54,#0xe0,#0xf0
0a10d6  bset 0xfd88.0xb
0a10d8  jmpr cc_UC,0x0a10de
0a10da  LAB_0a10da: bfldl 0xff54,#0xd0,#0xf0
0a10de  LAB_0a10de: cmp 0xfe8a,0xfe52
0a10e2  jmpr cc_EQ,0x0a10e8
0a10e4  jmpa cc_NN,0x0a1542
0a10e8  LAB_0a10e8: bset 0xff82.0x7
0a10ea  jmpa cc_UC,0x0a1542
0a10ee  caseD_1a: jb 0xfd88.0xb,0x0a1112
0a10f2  bset 0xffc0.0x5
0a10f4  bset 0xfd88.0xf
0a10f6  movb RL0,0xcd39
0a10fa  jmpr cc_NE,0x0a110c
0a10fc  mov 0xfe40,#0x2e
0a1100  caseD_fe: mov 0xff40,#0xdc
0a1104  mov r5,0xfe52
0a1108  mov 0xf718,r5
0a110c  LAB_0a110c: bset r0.0x3
0a110e  movb 0xcd39,RL0
0a1112  LAB_0a1112: mov r5,0xf6ea
0a1116  mulu r5,r4
0a1118  mov r4,0xfe0c
0a111c  shl r4,#0x1
0a111e  cmp r4,#0x493e
0a1122  jmpr cc_ULE,0x0a1128
0a1124  mov r4,#0x493e
0a1128  LAB_0a1128: add r4,0xf052
0a112c  movbz r5,0xcd33
0a1130  mov r0,#0x6
0a1132  mov [r5+#0xf704],r0
0a1136  mov [r5+#0xf6fc],r4
0a113a  LAB_0a113a: cmpb RL5,0xcd32
0a113e  jmpr cc_EQ,0x0a1170
0a1140  mov r6,r5
0a1142  sub r5,#0x2
0a1144  and r5,#0x7
0a1146  mov r0,[r5+#0xf6fc]
0a114a  sub r0,r4
0a114c  jmpr cc_N,0x0a1184
0a114e  mov r0,[r5+#0xf6fc]
0a1152  mov [r5+#0xf6fc],r4
0a1156  mov [r6+#0xf6fc],r0
0a115a  mov r0,[r5+#0xf704]
0a115e  mov r4,[r6+#0xf704]
0a1162  mov [r5+#0xf704],r4
0a1166  mov [r6+#0xf704],r0
0a116a  mov r4,[r5+#0xf6fc]
0a116e  jmpr cc_UC,0x0a113a
0a1170  LAB_0a1170: mov 0xfe76,r4
0a1174  bfldh 0xff26,#0xf0,#0xe0
0a1178  cmp 0xfe76,0xf052
0a117c  jmpr cc_EQ,0x0a1180
0a117e  jmpr cc_NN,0x0a1184
0a1180  LAB_0a1180: extr #0x1
0a1182  bset 0xff76.0x7
0a1184  LAB_0a1184: movbz r5,0xcd33
0a1188  add r5,#0x2
0a118a  and r5,#0x7
0a118c  movb 0xcd33,RL5
0a1190  mov r0,0xfe50
0a1194  jnb 0xfd8a.0x3,0x0a119c
0a1198  subb RL0,#0x2
0a119a  jmpr cc_UC,0x0a11a0
0a119c  LAB_0a119c: subb RL0,#0x3e
0a11a0  LAB_0a11a0: cmpb RL0,#0x0
0a11a2  jmpr cc_SGE,0x0a11a8
0a11a4  addb RL0,#0x78
0a11a8  LAB_0a11a8: cmpb RL0,#0x20
0a11ac  jmpr cc_C,0x0a11b0
0a11ae  jmpr cc_UC,0x0a11ec
0a11b0  LAB_0a11b0: movb RL5,#0x6
0a11b2  movb 0xcd2d,RL5
0a11b6  jnb 0xfd8a.0x3,0x0a11c2
0a11ba  movb RH4,#0x22
0a11be  movb RH5,#0x2
0a11c0  jmpr cc_UC,0x0a11ca
0a11c2  LAB_0a11c2: movb RH4,#0x5e
0a11c6  movb RH5,#0x3e
0a11ca  LAB_0a11ca: movbz 0xfe8a,RH4
0a11ce  bfldl 0xff54,#0x60,#0xf0
0a11d2  subb RH5,0xfe50
0a11d6  negb RH5
0a11d8  cmpb RH5,#0x0
0a11da  jmpr cc_SGE,0x0a11e0
0a11dc  addb RH5,#0x78
0a11e0  LAB_0a11e0: cmpb RH5,#0x20
0a11e4  jmpr cc_C,0x0a11e8
0a11e6  bset 0xff82.0x7
0a11e8  LAB_0a11e8: jmpa cc_UC,0x0a1542
0a11ec  caseD_1c: jnb 0xfd8a.0x3,0x0a1202
0a11f0  mov r4,#0x0
0a11f2  movb RL4,[r8]
0a11f4  shl r4,#0x4
0a11f6  addb RH4,#0x20
0a11fa  movb RL5,RH4
0a11fc  addb RH4,#0x2
0a11fe  movb RH5,#0x2
0a1200  jmpr cc_UC,0x0a1216
0a1202  LAB_0a1202: mov r4,#0x0
0a1204  movb RL4,[r8]
0a1206  shl r4,#0x4
0a1208  addb RH4,#0x20
0a120c  caseD_b: movb RL5,RH4
0a120e  addb RH4,#0x3e
0a1212  movb RH5,#0x3e
0a1216  LAB_0a1216: cmpb RH4,#0x78
0a121a  jmpr cc_ULE,0x0a1220
0a121c  subb RH4,#0x78
0a1220  LAB_0a1220: movbz 0xfe8a,RH4
0a1224  bfldl 0xff54,#0x60,#0xf0
0a1228  subb RH5,0xfe50
0a122c  negb RH5
0a122e  cmpb RH5,#0x0
0a1230  jmpr cc_SGE,0x0a1236
0a1232  addb RH5,#0x78
0a1236  LAB_0a1236: cmpb RH5,RL5
0a1238  jmpr cc_C,0x0a123c
0a123a  bset 0xff82.0x7
0a123c  LAB_0a123c: movb RL5,#0x8
0a123e  movb 0xcd2d,RL5
0a1242  jmpa cc_UC,0x0a1542
0a1246  caseD_1e: mov r0,0xfcfe
0a124a  mov r5,[r0+#0xfffc]
0a124e  mov r0,[r0+#0xfffe]
0a1252  sub r0,r5
0a1254  cmp r0,#0x16
0a1258  jmpr cc_NC,0x0a1260
0a125a  mov r0,0xf77c
0a125e  jmpr cc_UC,0x0a1264
0a1260  LAB_0a1260: mov 0xf77c,r0
0a1264  LAB_0a1264: jnb 0xfd8a.0x6,0x0a12e8
0a1268  bclr 0xff42.0x6
0a126a  mov r5,0xfe52
0a126e  jmpr cc_N,0x0a127e
0a1270  atomic #0x2
0a1272  mov r9,0xf956
0a1276  jnb 0xff9e.0x7,0x0a1296
0a127a  add r9,#0x1
0a127c  jmpr cc_UC,0x0a1296
0a127e  LAB_0a127e: mov r9,0xf956
0a1282  cmp 0xff1e,0xfe52
0a1286  jmpr cc_NN,0x0a1296
0a1288  atomic #0x2
0a128a  jnb 0xff9e.0x7,0x0a1290
0a128e  jmpr cc_UC,0x0a1296
0a1290  LAB_0a1290: mov r9,0xf956
0a1294  sub r9,#0x1
0a1296  LAB_0a1296: sub r5,0xf70c
0a129a  subc r9,0xf70e
0a129e  sub r5,0xfe42
0a12a2  subc r9,0xf710
0a12a6  jmpr cc_C,0x0a12b2
0a12a8  cmp r9,#0x0
0a12aa  jmpr cc_UGT,0x0a12ba
0a12ac  cmp r5,#0x38
0a12b0  jmpr cc_NC,0x0a12ba
0a12b2  LAB_0a12b2: bclr 0xfd8a.0xa
0a12b4  mov r5,#0x8000
0a12b8  jmpr cc_UC,0x0a12c2
0a12ba  LAB_0a12ba: mov r5,#0x0
0a12bc  bmovn r5.0xf,0xfd8a.0xa
0a12c0  caseD_f8: bset 0xfd8a.0xa
0a12c2  LAB_0a12c2: mov r9,0xf710
0a12c6  jmpr cc_NE,0x0a12d4
0a12c8  mov r9,0xfe42
0a12cc  jb r9.0xf,0x0a12d4
0a12d0  or r5,r9
0a12d2  jmpr cc_UC,0x0a12d8
0a12d4  LAB_0a12d4: or r5,#0x7fff
0a12d8  LAB_0a12d8: jnb 0xfd8a.0x3,0x0a12e2
0a12dc  mov 0xf6f4,r5
0a12e0  jmpr cc_UC,0x0a12e6
0a12e2  LAB_0a12e2: mov 0xf6f8,r5
0a12e6  LAB_0a12e6: jmpr cc_UC,0x0a12e8
0a12e8  LAB_0a12e8: mov r5,0xfe50
0a12ec  mov r6,0xfe9e
0a12f0  cmp r5,0xfe50
0a12f4  jmpr cc_NE,0x0a12e8
0a12f6  cmp r5,#0x0
0a12f8  jmpr cc_NE,0x0a12fe
0a12fa  mov r5,#0x78
0a12fe  LAB_0a12fe: sub r5,0xfe8a
0a1302  jmpr cc_EQ,0x0a131e
0a1304  cmp r5,#0x0
0a1306  jmpr cc_SGE,0x0a130c
0a1308  add r5,#0x78
0a130c  LAB_0a130c: cmp r5,#0x1
0a130e  jmpr cc_EQ,0x0a1314
0a1310  mov r0,#0x0
0a1312  jmpr cc_UC,0x0a1326
0a1314  LAB_0a1314: shl r4,#0x8
0a1316  mulu r4,r0
0a1318  mov r0,0xfe0c
0a131c  jmpr cc_UC,0x0a1326
0a131e  LAB_0a131e: shl r4,#0x8
0a1320  mulu r4,r0
0a1322  add r0,0xfe0c
0a1326  LAB_0a1326: add r0,r6
0a1328  mov 0xfe8a,r0
0a132c  jnb 0xfd88.0xb,0x0a1336
0a1330  bfldl 0xff54,#0xe0,#0xf0
0a1334  jmpr cc_UC,0x0a133a
0a1336  LAB_0a1336: bfldl 0xff54,#0xd0,#0xf0
0a133a  LAB_0a133a: cmp 0xfe8a,0xfe52
0a133e  jmpr cc_EQ,0x0a1342
0a1340  jmpr cc_NN,0x0a1344
0a1342  LAB_0a1342: bset 0xff82.0x7
0a1344  LAB_0a1344: movb RL5,#0xa
0a1346  movb 0xcd2d,RL5
0a134a  jmpa cc_UC,0x0a1542
0a134e  caseD_20: bclr 0xffc0.0x5
0a1350  movbz r0,0xcd39
0a1354  bclr r0.0x3
0a1356  movb 0xcd39,RL0
0a135a  cmp r0,#0x0
0a135c  jmpr cc_NE,0x0a1362
0a135e  mov 0xff40,#0x0
0a1362  LAB_0a1362: bclr 0xfd8a.0x7
0a1364  jnb 0xfd88.0xf,0x0a13ac
0a1368  bclr 0xfd88.0xf
0a136a  movbz r5,0xcd32
0a136e  mov r0,[r5+#0xf704]
0a1372  cmp r0,#0x6
0a1374  jmpr cc_EQ,0x0a13a0
0a1376  mov r6,r5
0a1378  LAB_0a1378: add r6,#0x2
0a137a  and r6,#0x7
0a137c  mov r4,[r5+#0xf6fc]
0a1380  caseD_fa: mov r0,[r6+#0xf6fc]
0a1384  mov [r6+#0xf6fc],r4
0a1388  mov [r5+#0xf6fc],r0
0a138c  mov r4,[r5+#0xf704]
0a1390  mov r0,[r6+#0xf704]
0a1394  mov [r6+#0xf704],r4
0a1398  mov [r5+#0xf704],r0
0a139c  cmp r0,#0x6
0a139e  jmpr cc_NE,0x0a1378
0a13a0  LAB_0a13a0: mov r0,0xf052
0a13a4  mov [r5+#0xf6fc],r0
0a13a8  extr #0x1
0a13aa  bset 0xff76.0x7
0a13ac  LAB_0a13ac: jb 0xfd88.0xb,0x0a13be
0a13b0  jnb 0xfd8a.0x9,0x0a13be
0a13b4  mov r4,0xfe52
0a13b8  movb 0xcd38,0xff1c
0a13bc  jmpr cc_UC,0x0a142a
0a13be  LAB_0a13be: jb 0xfd88.0xb,0x0a1406
0a13c2  mov 0xfe42,0xff1c
0a13c6  mov 0xf710,0xff1c
0a13ca  bset 0xfd8a.0x7
0a13cc  mov r9,0xfe52
0a13d0  jmpr cc_N,0x0a13e0
0a13d2  atomic #0x2
0a13d4  mov r0,0xf956
0a13d8  jnb 0xff9e.0x7,0x0a13f8
0a13dc  add r0,#0x1
0a13de  jmpr cc_UC,0x0a13f8
0a13e0  LAB_0a13e0: mov r0,0xf956
0a13e4  cmp 0xff1e,0xfe52
0a13e8  jmpr cc_NN,0x0a13f8
0a13ea  atomic #0x2
0a13ec  jnb 0xff9e.0x7,0x0a13f2
0a13f0  jmpr cc_UC,0x0a13f8
0a13f2  LAB_0a13f2: mov r0,0xf956
0a13f6  sub r0,#0x1
0a13f8  LAB_0a13f8: mov 0xf70c,r9
0a13fc  mov 0xf70e,r0
0a1400  caseD_fc: atomic #0x1
0a1402  bfldl 0xff42,#0x54,#0xff
0a1406  LAB_0a1406: jmpr cc_UC,0x0a1408
0a1408  caseD_24: bxor 0xfd8a.0x3,0xfd8a.0x8
0a140c  bclr 0xfd88.0xb
0a140e  jnb 0xfd8a.0x3,0x0a1418
0a1412  mov 0xfe8a,#0x2
0a1416  jmpr cc_UC,0x0a141c
0a1418  LAB_0a1418: mov 0xfe8a,#0x3e
0a141c  caseD_65: bfldl 0xff54,#0x60,#0xf0
0a1420  movb RL5,#0x0
0a1422  movb 0xcd2d,RL5
0a1426  jmpa cc_UC,0x0a1542
0a142a  caseD_22: bclr 0xffc0.0x5
0a142c  bclr 0xfd88.0xf
0a142e  movbz r0,0xcd39
0a1432  bclr r0.0x3
0a1434  movb 0xcd39,RL0
0a1438  cmp r0,#0x0
0a143a  jmpr cc_NE,0x0a1440
0a143c  mov 0xff40,#0x0
0a1440  LAB_0a1440: jnb 0xfd8a.0x9,0x0a1496
0a1444  subb 0xcd38,0xff1e
0a1448  movb RL0,0xcd38
0a144c  cmpb RL0,0xb70e
0a1450  jmpr cc_UGT,0x0a1496
0a1452  mov r5,0xfe52
0a1456  sub r5,r4
0a1458  cmp r5,#0x2bf2
0a145c  jmpr cc_NC,0x0a1496
0a145e  movb RL0,0xb70d
0a1462  addb RL0,#0x2d
0a1466  jb 0xfd8a.0x3,0x0a1482
0a146a  movb RH5,#0x3e
0a146e  subb RH5,0xfe50
0a1472  negb RH5
0a1474  cmpb RH5,#0x0
0a1476  jmpr cc_SGE,0x0a147c
0a1478  addb RH5,#0x78
0a147c  LAB_0a147c: cmpb RH5,RL0
0a147e  jmpr cc_C,0x0a1498
0a1480  jmpr cc_UC,0x0a1496
0a1482  LAB_0a1482: movb RH5,#0x2
0a1484  subb RH5,0xfe50
0a1488  negb RH5
0a148a  cmpb RH5,#0x0
0a148c  jmpr cc_SGE,0x0a1492
0a148e  addb RH5,#0x78
0a1492  LAB_0a1492: cmpb RH5,RL0
0a1494  jmpr cc_C,0x0a1498
0a1496  LAB_0a1496: jmpr cc_UC,0x0a1408
0a1498  LAB_0a1498: movb RL5,#0x10
0a149c  movb 0xcd2d,RL5
0a14a0  mov 0xfe8a,0xf6ee
0a14a4  add 0xfe8a,0xfe52
0a14a8  bfldl 0xff54,#0xe0,#0xf0
0a14ac  cmp 0xfe8a,0xfe52
0a14b0  jmpr cc_EQ,0x0a14b4
0a14b2  jmpr cc_NN,0x0a14b6
0a14b4  LAB_0a14b4: bset 0xff82.0x7
0a14b6  LAB_0a14b6: jmpr cc_UC,0x0a1542
0a14b8  caseD_26: jnb 0xfd8a.0x9,0x0a1500
0a14bc  mov r5,0xfe52
0a14c0  sub r5,r4
0a14c2  cmp r5,#0x2bf2
0a14c6  jmpr cc_NC,0x0a1500
0a14c8  movb RL0,0xb70d
0a14cc  addb RL0,#0x2d
0a14d0  jb 0xfd8a.0x3,0x0a14ec
0a14d4  movb RH5,#0x3e
0a14d8  subb RH5,0xfe50
0a14dc  negb RH5
0a14de  cmpb RH5,#0x0
0a14e0  jmpr cc_SGE,0x0a14e6
0a14e2  addb RH5,#0x78
0a14e6  LAB_0a14e6: cmpb RH5,RL0
0a14e8  jmpr cc_C,0x0a1504
0a14ea  jmpr cc_UC,0x0a1500
0a14ec  LAB_0a14ec: movb RH5,#0x2
0a14ee  subb RH5,0xfe50
0a14f2  negb RH5
0a14f4  cmpb RH5,#0x0
0a14f6  jmpr cc_SGE,0x0a14fc
0a14f8  addb RH5,#0x78
0a14fc  LAB_0a14fc: cmpb RH5,RL0
0a14fe  jmpr cc_C,0x0a1504
0a1500  LAB_0a1500: bclr 0xffc0.0x5
0a1502  jmpr cc_UC,0x0a1408
0a1504  LAB_0a1504: bset 0xffc0.0x5
0a1506  bset 0xfd88.0xf
0a1508  movb RL0,0xcd39
0a150c  jmpr cc_NE,0x0a151e
0a150e  mov 0xfe40,#0x2e
0a1512  mov 0xff40,#0xdc
0a1516  mov r5,0xfe52
0a151a  mov 0xf718,r5
0a151e  LAB_0a151e: bset r0.0x3
0a1520  movb 0xcd39,RL0
0a1524  movb RL5,#0xc
0a1526  movb 0xcd2d,RL5
0a152a  add 0xfe8a,0xf6f0
0a152e  bfldl 0xff54,#0xd0,#0xf0
0a1532  cmp 0xfe8a,0xfe52
0a1536  jmpr cc_EQ,0x0a153a
0a1538  jmpr cc_NN,0x0a153c
0a153a  LAB_0a153a: bset 0xff82.0x7
0a153c  LAB_0a153c: jmpr cc_UC,0x0a1542
0a153e  caseD_2a: bclr 0xffc0.0x5
0a1540  caseD_ec: jmpr cc_UC,0x0a1542
0a1542  LAB_0a1542: pop 0xfe0e
0a1544  pop 0xfe0c
0a1546  pop 0xff0e
0a1548  pop 0xfe10
0a154a  reti
0a1566  caseD_2c: cmpb RL5,0xcd2a
0a156a  jmpr cc_EQ,0x0a156e
0a156c  bset 0xff80.0x7
0a156e  LAB_0a156e: jnb 0xfd8a.0x8,0x0a157a
0a1572  cmpb RL5,0xcd2c
0a1576  jmpr cc_EQ,0x0a157a
0a1578  bset 0xff86.0x7
0a157a  LAB_0a157a: jmpr cc_UC,0x0a15be
0a157c  caseD_2e: cmpb RL5,0xcd2b
0a1580  jmpr cc_EQ,0x0a1584
0a1582  bset 0xff84.0x7
0a1584  LAB_0a1584: jnb 0xfd8a.0x8,0x0a1590
0a1588  cmpb RL5,0xcd2d
0a158c  jmpr cc_EQ,0x0a1590
0a158e  bset 0xff82.0x7
0a1590  LAB_0a1590: jmpr cc_UC,0x0a15be
0a1592  caseD_30: cmpb RL5,0xcd2c
0a1596  jmpr cc_EQ,0x0a159a
0a1598  bset 0xff86.0x7
0a159a  LAB_0a159a: jnb 0xfd8a.0x8,0x0a15a6
0a159e  cmpb RL5,0xcd2a
0a15a2  jmpr cc_EQ,0x0a15a6
0a15a4  bset 0xff80.0x7
0a15a6  LAB_0a15a6: jmpr cc_UC,0x0a15be
0a15a8  caseD_32: cmpb RL5,0xcd2d
0a15ac  jmpr cc_EQ,0x0a15b0
0a15ae  bset 0xff82.0x7
0a15b0  LAB_0a15b0: jnb 0xfd8a.0x8,0x0a15bc
0a15b4  cmpb RL5,0xcd2b
0a15b8  jmpr cc_EQ,0x0a15bc
0a15ba  bset 0xff84.0x7
0a15bc  LAB_0a15bc: jmpr cc_UC,0x0a15be
0a15be  LAB_0a15be: pop 0xfe10
0a15c0  reti
0a15e0  caseD_3c: jnb 0xfd88.0xc,0x0a15f4
0a15e4  bfldl 0xff54,#0x0,#0xf
0a15e8  bclr 0xffc0.0x4
0a15ea  bclr 0xfd88.0xc
0a15ec  movb RL0,#0xa
0a15ee  movb 0xcd2a,RL0
0a15f2  bset 0xff80.0x7
0a15f4  LAB_0a15f4: jmpr cc_UC,0x0a1636
0a15f6  caseD_3e: jnb 0xfd88.0xd,0x0a160a
0a15fa  bfldh 0xff54,#0xf,#0x0
0a15fe  bclr 0xffc0.0x6
0a1600  bclr 0xfd88.0xd
0a1602  movb RL0,#0xa
0a1604  movb 0xcd2b,RL0
0a1608  bset 0xff84.0x7
0a160a  LAB_0a160a: jmpr cc_UC,0x0a1636
0a160c  caseD_40: jnb 0xfd88.0xe,0x0a1620
0a1610  bfldh 0xff54,#0xf0,#0x0
0a1614  bclr 0xffc0.0x7
0a1616  bclr 0xfd88.0xe
0a1618  movb RL0,#0xa
0a161a  movb 0xcd2c,RL0
0a161e  bset 0xff86.0x7
0a1620  LAB_0a1620: jmpr cc_UC,0x0a1636
0a1622  caseD_42: jnb 0xfd88.0xf,0x0a1636
0a1626  bfldl 0xff54,#0x0,#0xf0
0a162a  bclr 0xffc0.0x5
0a162c  bclr 0xfd88.0xf
0a162e  movb RL0,#0xa
0a1630  movb 0xcd2d,RL0
0a1634  bset 0xff82.0x7
0a1636  LAB_0a1636: extr #0x1
0a1638  bclr 0xff76.0x7
0a163a  movbz r0,0xcd32
0a163e  add r0,#0x2
0a1640  and r0,#0x7
0a1642  movb 0xcd32,RL0
0a1646  cmpb RL0,0xcd33
0a164a  jmpr cc_EQ,0x0a1664
0a164c  mov r0,[r0+#0xf6fc]
0a1650  mov 0xfe76,r0
0a1654  bfldh 0xff26,#0xf0,#0xe0
0a1658  cmp 0xfe76,0xf052
0a165c  jmpr cc_EQ,0x0a1660
0a165e  jmpr cc_NN,0x0a1664
0a1660  LAB_0a1660: extr #0x1
0a1662  bset 0xff76.0x7
0a1664  LAB_0a1664: pop 0xfe10
0a1666  reti
0a1746  caseD_44: bclr 0xffc4.0xd
0a1748  bfldl 0xff76,#0x0,#0xc0
0a174c  bclr 0xffb2.0xf
0a174e  bset 0xffc6.0xd
0a1750  extr #0x1
0a1752  mov 0xfeb4,#0x17
0a1756  bfldl 0xffb2,#0x17,#0x7f
0a175a  bfldh 0xffb2,#0xdf,#0x46
0a175e  bset 0xffb2.0xf
0a1760  bfldl 0xff76,#0x40,#0xc0
0a1764  bset 0xffc4.0xd
0a1766  nop
0a1768  nop
0a176a  bclr 0xfd06.0x5
0a176c  extp 0x2, #0x4
0a1770  scxt 0xfe10,#0xfd06
0a1774  nop
0a1776  mov 0x2000,r0
0a177a  pop 0xfe10
0a177c  nop
0a177e  mov r6,#0x5
0a1780  mov r3,#0xcd78
0a1784  movb 0xf0b0,[r3]
0a1788  add r3,#0x1
0a178a  movbz r2,0xcd78
0a178e  extr #0x1
0a1790  bfldl 0xff68,#0x0,#0xc0
0a1794  jmpa cc_UC,0x0a18d8
0a1798  caseD_46: jb 0xfd94.0xd,0x0a1812
0a179c  bfldl 0xff76,#0x0,#0xc0
0a17a0  bclr 0xffb2.0xf
0a17a2  bclr 0xffc6.0xd
0a17a4  nop
0a17a6  bclr 0xffc6.0x9
0a17a8  nop
0a17aa  bset 0xffc4.0x8
0a17ac  bset 0xffc6.0x8
0a17ae  extr #0x1
0a17b0  mov 0xfeb4,#0x2f
0a17b4  bfldl 0xffb2,#0x47,#0x7f
0a17b8  bfldh 0xffb2,#0xdf,#0x1f
0a17bc  mov r0,#0xcd86
0a17c0  caseD_f0: mov 0xfce4,r0
0a17c4  mov r0,#0xcd7d
0a17c8  mov 0xfce2,r0
0a17cc  mov r0,#0x509
0a17d0  mov 0xfec2,r0
0a17d4  mov r0,#0x309
0a17d8  mov 0xfec0,r0
0a17dc  mov 0xff72,#0x79
0a17e0  mov 0xff74,#0x78
0a17e4  bset 0xffb2.0xf
0a17e6  bfldl 0xff76,#0x40,#0xc0
0a17ea  bset 0xfd94.0x9
0a17ec  bset 0xff72.0x7
0a17ee  bclr 0xfd06.0x6
0a17f0  extp 0x2, #0x4
0a17f4  scxt 0xfe10,#0xfd06
0a17f8  nop
0a17fa  mov 0x2000,r0
0a17fe  pop 0xfe10
0a1800  nop
0a1802  mov r0,0xf9ba
0a1806  and r0,#0x3ff
0a180a  shr r0,#0x2
0a180c  movb 0xcf14,RL0
0a1810  jmpr cc_UC,0x0a18d8
0a1812  LAB_0a1812: bfldl 0xff76,#0x0,#0xc0
0a1816  bclr 0xffb2.0xf
0a1818  bfldl 0xffb2,#0x47,#0x7f
0a181c  bfldh 0xffb2,#0xdf,#0x1f
0a1820  extr #0x1
0a1822  mov 0xfeb4,#0x2f
0a1826  bset 0xffb2.0xe
0a1828  bset 0xffb2.0xf
0a182a  bfldl 0xff76,#0x40,#0xc0
0a182e  movb 0xf0b0,0xff1e
0a1832  bfldl 0xff72,#0x0,#0xc0
0a1836  jmpr cc_UC,0x0a18d8
0a1838  caseD_48: bclr 0xffc4.0xd
0a183a  bfldl 0xff76,#0x0,#0xc0
0a183e  bclr 0xffb2.0xf
0a1840  bset 0xffc6.0xd
0a1842  extr #0x1
0a1844  mov 0xfeb4,#0x17
0a1848  bfldl 0xffb2,#0x7,#0x7f
0a184c  bfldh 0xffb2,#0xdf,#0x46
0a1850  bset 0xffb2.0xf
0a1852  bfldl 0xff76,#0x40,#0xc0
0a1856  bset 0xffc4.0xd
0a1858  nop
0a185a  nop
0a185c  bclr 0xfd06.0x3
0a185e  extp 0x2, #0x4
0a1862  scxt 0xfe10,#0xfd06
0a1866  nop
0a1868  mov 0x2000,r0
0a186c  pop 0xfe10
0a186e  nop
0a1870  movbz r6,0xcdcd
0a1874  mov r3,#0xcd9d
0a1878  mov r4,#0xcd8f
0a187c  movb 0xf0b0,[r3]
0a1880  extr #0x1
0a1882  bfldl 0xff68,#0x0,#0xc0
0a1886  jmpr cc_UC,0x0a18d8
0a1888  caseD_4a: bclr 0xffc4.0xd
0a188a  bfldl 0xff76,#0x0,#0xc0
0a188e  bclr 0xffb2.0xf
0a1890  bset 0xffc6.0xd
0a1892  extr #0x1
0a1894  mov 0xfeb4,#0x17
0a1898  bfldl 0xffb2,#0x7,#0x7f
0a189c  bfldh 0xffb2,#0xdf,#0x46
0a18a0  bset 0xffb2.0xf
0a18a2  bfldl 0xff76,#0x40,#0xc0
0a18a6  bset 0xffc4.0xd
0a18a8  nop
0a18aa  nop
0a18ac  bclr 0xfd06.0x4
0a18ae  extp 0x2, #0x4
0a18b2  scxt 0xfe10,#0xfd06
0a18b6  nop
0a18b8  mov 0x2000,r0
0a18bc  pop 0xfe10
0a18be  nop
0a18c0  caseD_de: movbz r6,0xce02
0a18c4  mov r3,#0xcdb9
0a18c8  mov r4,#0xcdab
0a18cc  movb 0xf0b0,[r3]
0a18d0  extr #0x1
0a18d2  bfldl 0xff68,#0x0,#0xc0
0a18d6  jmpr cc_UC,0x0a18d8
0a18e8  caseD_4c: bset 0xfd06.0x5
0a18ea  extp 0x2, #0x4
0a18ee  scxt 0xfe10,#0xfd06
0a18f2  nop
0a18f4  mov 0x2000,r0
0a18f8  pop 0xfe10
0a18fa  nop
0a18fc  addb RH2,0xf0b2
0a1900  sub r6,#0x1
0a1902  jmpr cc_NE,0x0a1916
0a1904  cmpb RL2,RH2
0a1906  jmpr cc_EQ,0x0a190a
0a1908  bset 0xfd94.0xe
0a190a  LAB_0a190a: bclr 0xfdea.0xf
0a190c  bclr 0xfd92.0xc
0a190e  extr #0x1
0a1910  bfldl 0xff68,#0xc0,#0xc0
0a1914  jmpr cc_UC,0x0a1930
0a1916  LAB_0a1916: bclr 0xfd06.0x5
0a1918  extp 0x2, #0x4
0a191c  scxt 0xfe10,#0xfd06
0a1920  nop
0a1922  mov 0x2000,r0
0a1926  pop 0xfe10
0a1928  nop
0a192a  movb 0xf0b0,[r3]
0a192e  addb RL2,[r3+]
0a1930  LAB_0a1930: jmpa cc_UC,0x0a1a24
0a1934  caseD_4e: jnb 0xffb2.0xe,0x0a1974
0a1938  jbc 0xfd94.0xd,0x0a193e
0a193c  bclr 0xfdea.0xe
0a193e  LAB_0a193e: bset 0xffc4.0xd
0a1940  bset 0xffc6.0xd
0a1942  nop
0a1944  bset 0xffc4.0x9
0a1946  bset 0xffc6.0x9
0a1948  nop
0a194a  bclr 0xffc6.0x8
0a194c  mov r0,0xf90c
0a1950  cpl r0
0a1952  mov 0xf90a,r0
0a1956  bset 0xfd06.0x6
0a1958  extp 0x2, #0x4
0a195c  scxt 0xfe10,#0xfd06
0a1960  nop
0a1962  mov 0x2000,r0
0a1966  pop 0xfe10
0a1968  nop
0a196a  bclr 0xfd92.0xc
0a196c  extr #0x1
0a196e  bfldl 0xff68,#0xc0,#0xc0
0a1972  jmpr cc_UC,0x0a1a24
0a1974  LAB_0a1974: mov 0xff74,#0x69
0a1978  bclr 0xfd94.0x9
0a197a  atomic #0x1
0a197c  bfldl 0xff76,#0x0,#0xc0
0a1980  caseD_e0: bclr 0xffb2.0xf
0a1982  bset 0xffb2.0xe
0a1984  bset 0xffb2.0xf
0a1986  bfldl 0xff76,#0x40,#0xc0
0a198a  movb 0xf0b0,0xff1e
0a198e  bfldl 0xff72,#0x0,#0xc0
0a1992  jmpr cc_UC,0x0a1a24
0a1994  caseD_50: bset 0xfd06.0x3
0a1996  extp 0x2, #0x4
0a199a  scxt 0xfe10,#0xfd06
0a199e  nop
0a19a0  mov 0x2000,r0
0a19a4  pop 0xfe10
0a19a6  nop
0a19a8  movb [r4],0xf0b2
0a19ac  sub r6,#0x1
0a19ae  jmpr cc_NE,0x0a19be
0a19b0  bclr 0xfdea.0xd
0a19b2  bclr 0xfd92.0xd
0a19b4  bclr 0xfd92.0xc
0a19b6  extr #0x1
0a19b8  bfldl 0xff68,#0xc0,#0xc0
0a19bc  jmpr cc_UC,0x0a19da
0a19be  LAB_0a19be: add r4,#0x1
0a19c0  add r3,#0x1
0a19c2  bclr 0xfd06.0x3
0a19c4  extp 0x2, #0x4
0a19c8  scxt 0xfe10,#0xfd06
0a19cc  nop
0a19ce  mov 0x2000,r0
0a19d2  pop 0xfe10
0a19d4  nop
0a19d6  movb 0xf0b0,[r3]
0a19da  LAB_0a19da: jmpr cc_UC,0x0a1a24
0a19dc  caseD_52: bset 0xfd06.0x4
0a19de  extp 0x2, #0x4
0a19e2  scxt 0xfe10,#0xfd06
0a19e6  nop
0a19e8  mov 0x2000,r0
0a19ec  pop 0xfe10
0a19ee  nop
0a19f0  movb [r4],0xf0b2
0a19f4  sub r6,#0x1
0a19f6  jmpr cc_NE,0x0a1a06
0a19f8  bclr 0xfdea.0xc
0a19fa  bclr 0xfd96.0x2
0a19fc  bclr 0xfd92.0xc
0a19fe  extr #0x1
0a1a00  bfldl 0xff68,#0xc0,#0xc0
0a1a04  jmpr cc_UC,0x0a1a22
0a1a06  LAB_0a1a06: add r4,#0x1
0a1a08  add r3,#0x1
0a1a0a  bclr 0xfd06.0x4
0a1a0c  extp 0x2, #0x4
0a1a10  scxt 0xfe10,#0xfd06
0a1a14  nop
0a1a16  mov 0x2000,r0
0a1a1a  pop 0xfe10
0a1a1c  nop
0a1a1e  movb 0xf0b0,[r3]
0a1a22  LAB_0a1a22: jmpr cc_UC,0x0a1a24
0a1a24  LAB_0a1a24: pop 0xfe10
0a1a26  reti
0a1a34  caseD_54: bset 0xfd06.0x5
0a1a36  extp 0x2, #0x4
0a1a3a  scxt 0xfe10,#0xfd06
0a1a3e  nop
0a1a40  caseD_ea: mov 0x2000,r0
0a1a44  pop 0xfe10
0a1a46  nop
0a1a48  bset 0xfdea.0x7
0a1a4a  bclr 0xfdea.0xf
0a1a4c  bclr 0xfd92.0xc
0a1a4e  extr #0x1
0a1a50  bfldl 0xff68,#0xc0,#0xc0
0a1a54  jmpr cc_UC,0x0a1ab8
0a1a56  caseD_56: bset 0xfdea.0x6
0a1a58  mov r0,0xffb2
0a1a5c  and r0,#0xf00
0a1a60  movb RH1,RH0
0a1a62  movb 0xe7e4,RH1
0a1a66  subb RH1,#0x93
0a1a6a  movb 0xe7e5,RH1
0a1a6e  jmpr cc_UC,0x0a1ab8
0a1a70  caseD_58: bset 0xfd06.0x3
0a1a72  extp 0x2, #0x4
0a1a76  scxt 0xfe10,#0xfd06
0a1a7a  nop
0a1a7c  mov 0x2000,r0
0a1a80  pop 0xfe10
0a1a82  nop
0a1a84  bset 0xfdea.0x5
0a1a86  bclr 0xfdea.0xd
0a1a88  bclr 0xfd92.0xc
0a1a8a  extr #0x1
0a1a8c  bfldl 0xff68,#0xc0,#0xc0
0a1a90  bclr 0xfd92.0xd
0a1a92  jmpr cc_UC,0x0a1ab8
0a1a94  caseD_5a: bset 0xfd06.0x4
0a1a96  extp 0x2, #0x4
0a1a9a  scxt 0xfe10,#0xfd06
0a1a9e  nop
0a1aa0  mov 0x2000,r0
0a1aa4  pop 0xfe10
0a1aa6  nop
0a1aa8  bset 0xfdea.0x4
0a1aaa  bclr 0xfdea.0xc
0a1aac  bclr 0xfd92.0xc
0a1aae  extr #0x1
0a1ab0  bfldl 0xff68,#0xc0,#0xc0
0a1ab4  bclr 0xfd96.0x2
0a1ab6  jmpr cc_UC,0x0a1ab8
0a1ab8  LAB_0a1ab8: atomic #0x1
0a1aba  bfldh 0xffb2,#0xf,#0x0
0a1abe  pop 0xfe10
0a1ac0  reti
0a1c86  caseD_5c: mov r0,#0x2000
0a1c8a  or 0xf9cc,r0
0a1c8e  atomic #0x3
0a1c90  jb 0xfd96.0xe,0x0a1c98
0a1c94  bset 0xfd96.0xe
0a1c96  bset 0xff9a.0x7
0a1c98  LAB_0a1c98: movb RL0,#0x2
0a1c9a  movb 0xcd18,RL0
0a1c9e  jmpr cc_UC,0x0a1d1c
0a1ca0  caseD_5e: mov r0,0xf9a6
0a1ca4  mov 0xf692,r0
0a1ca8  movb RL0,0xcd1a
0a1cac  movb 0xcd19,RL0
0a1cb0  bclr 0xffc0.0x9
0a1cb2  movb RL0,#0x4
0a1cb4  movb 0xcd18,RL0
0a1cb8  jmpr cc_UC,0x0a1d1c
0a1cba  caseD_60: addb 0xcd19,0xff1e
0a1cbe  jmpr cc_NE,0x0a1d1c
0a1cc0  mov r0,#0x2000
0a1cc4  or 0xf9cc,r0
0a1cc8  atomic #0x3
0a1cca  jb 0xfd96.0xe,0x0a1cd2
0a1cce  bset 0xfd96.0xe
0a1cd0  bset 0xff9a.0x7
0a1cd2  LAB_0a1cd2: movb RL0,#0x6
0a1cd4  movb 0xcd18,RL0
0a1cd8  jmpr cc_UC,0x0a1d1c
0a1cda  caseD_62: mov r0,0xf9a6
0a1cde  mov 0xf694,r0
0a1ce2  movb RL0,0xcd1b
0a1ce6  movb 0xcd19,RL0
0a1cea  bset 0xffc0.0x9
0a1cec  movb RL0,#0x8
0a1cee  movb 0xcd18,RL0
0a1cf2  jmpr cc_UC,0x0a1d1c
0a1cf4  caseD_64: addb 0xcd19,0xff1e
0a1cf8  jmpr cc_NE,0x0a1d1c
0a1cfa  mov r0,#0x2000
0a1cfe  or 0xf9cc,r0
0a1d02  atomic #0x3
0a1d04  jb 0xfd96.0xe,0x0a1d0c
0a1d08  bset 0xfd96.0xe
0a1d0a  bset 0xff9a.0x7
0a1d0c  LAB_0a1d0c: movb RL0,#0xa
0a1d0e  movb 0xcd18,RL0
0a1d12  jmpr cc_UC,0x0a1d1c
0a1d14  caseD_66: bclr 0xfd84.0xd
0a1d16  movb RL0,#0x0
0a1d18  movb 0xcd18,RL0
0a1d2c  caseD_68: mov r0,#0x4000
0a1d30  or 0xf9cc,r0
0a1d34  atomic #0x3
0a1d36  jb 0xfd96.0xe,0x0a1d3e
0a1d3a  bset 0xfd96.0xe
0a1d3c  bset 0xff9a.0x7
0a1d3e  LAB_0a1d3e: movb RL0,#0x2
0a1d40  movb 0xcd1c,RL0
0a1d44  jmpr cc_UC,0x0a1dc2
0a1d46  caseD_6a: mov r0,0xf9a4
0a1d4a  mov 0xf696,r0
0a1d4e  movb RL0,0xcd1e
0a1d52  movb 0xcd1d,RL0
0a1d56  bclr 0xffc0.0x8
0a1d58  movb RL0,#0x4
0a1d5a  movb 0xcd1c,RL0
0a1d5e  jmpr cc_UC,0x0a1dc2
0a1d60  caseD_6c: addb 0xcd1d,0xff1e
0a1d64  jmpr cc_NE,0x0a1dc2
0a1d66  mov r0,#0x4000
0a1d6a  or 0xf9cc,r0
0a1d6e  atomic #0x3
0a1d70  jb 0xfd96.0xe,0x0a1d78
0a1d74  bset 0xfd96.0xe
0a1d76  bset 0xff9a.0x7
0a1d78  LAB_0a1d78: movb RL0,#0x6
0a1d7a  movb 0xcd1c,RL0
0a1d7e  jmpr cc_UC,0x0a1dc2
0a1d80  caseD_6e: mov r0,0xf9a4
0a1d84  mov 0xf698,r0
0a1d88  movb RL0,0xcd1f
0a1d8c  movb 0xcd1d,RL0
0a1d90  bset 0xffc0.0x8
0a1d92  movb RL0,#0x8
0a1d94  movb 0xcd1c,RL0
0a1d98  jmpr cc_UC,0x0a1dc2
0a1d9a  caseD_70: addb 0xcd1d,0xff1e
0a1d9e  jmpr cc_NE,0x0a1dc2
0a1da0  mov r0,#0x4000
0a1da4  or 0xf9cc,r0
0a1da8  atomic #0x3
0a1daa  jb 0xfd96.0xe,0x0a1db2
0a1dae  bset 0xfd96.0xe
0a1db0  bset 0xff9a.0x7
0a1db2  LAB_0a1db2: movb RL0,#0xa
0a1db4  movb 0xcd1c,RL0
0a1db8  jmpr cc_UC,0x0a1dc2
0a1dba  caseD_72: bclr 0xfd84.0xe
0a1dbc  movb RL0,#0x0
0a1dbe  movb 0xcd1c,RL0
0a1f42  caseD_74: mov r4,0xfe90
0a1f46  mov r2,0xf72c
0a1f4a  mov r3,#0x493e
0a1f4e  sub r3,0xf72a
0a1f52  cmp r2,r3
0a1f54  jmpr cc_UGT,0x0a1f5a
0a1f56  bclr 0xfd8c.0x2
0a1f58  jmpr cc_UC,0x0a1f62
0a1f5a  LAB_0a1f5a: mov r1,r3
0a1f5c  mov r3,r2
0a1f5e  mov r2,r1
0a1f60  bset 0xfd8c.0x2
0a1f62  LAB_0a1f62: mov r1,0xfe90
0a1f66  add 0xfe90,r2
0a1f6a  bfldl 0xff56,#0x6,#0x7
0a1f6e  neg r1
0a1f70  add r1,0xfe52
0a1f74  cmp r1,r2
0a1f76  jmpr cc_C,0x0a1ff4
0a1f78  atomic #0x1
0a1f7a  bfldl 0xff88,#0x80,#0x80
0a1f7e  jb 0xfd8c.0x2,0x0a1fc8
0a1f82  bset 0xfd06.0xa
0a1f84  extp 0x2, #0x4
0a1f88  scxt 0xfe10,#0xfd06
0a1f8c  nop
0a1f8e  mov 0x2000,r0
0a1f92  pop 0xfe10
0a1f94  nop
0a1f96  mov r1,r3
0a1f98  shr r1,#0x3
0a1f9a  jmpr cc_EQ,0x0a1fb2
0a1f9c  bset 0xfd06.0x8
0a1f9e  extp 0x2, #0x4
0a1fa2  scxt 0xfe10,#0xfd06
0a1fa6  nop
0a1fa8  mov 0x2000,r0
0a1fac  pop 0xfe10
0a1fae  nop
0a1fb0  jmpr cc_UC,0x0a201e
0a1fb2  LAB_0a1fb2: bclr 0xfd06.0x8
0a1fb4  extp 0x2, #0x4
0a1fb8  scxt 0xfe10,#0xfd06
0a1fbc  nop
0a1fbe  mov 0x2000,r0
0a1fc2  pop 0xfe10
0a1fc4  nop
0a1fc6  jmpr cc_UC,0x0a201e
0a1fc8  LAB_0a1fc8: bclr 0xfd06.0xa
0a1fca  extp 0x2, #0x4
0a1fce  scxt 0xfe10,#0xfd06
0a1fd2  nop
0a1fd4  mov 0x2000,r0
0a1fd8  pop 0xfe10
0a1fda  nop
0a1fdc  nop
0a1fde  bclr 0xfd06.0x8
0a1fe0  extp 0x2, #0x4
0a1fe4  scxt 0xfe10,#0xfd06
0a1fe8  nop
0a1fea  mov 0x2000,r0
0a1fee  pop 0xfe10
0a1ff0  nop
0a1ff2  jmpr cc_UC,0x0a201e
0a1ff4  LAB_0a1ff4: bclr 0xfd06.0xa
0a1ff6  extp 0x2, #0x4
0a1ffa  scxt 0xfe10,#0xfd06
0a1ffe  nop
0a2000  mov 0x2000,r0
0a2004  pop 0xfe10
0a2006  nop
0a2008  nop
0a200a  bset 0xfd06.0x8
0a200c  extp 0x2, #0x4
0a2010  scxt 0xfe10,#0xfd06
0a2014  nop
0a2016  mov 0x2000,r0
0a201a  pop 0xfe10
0a201c  nop
0a201e  LAB_0a201e: mov r0,#0x2
0a2020  jmpr cc_UC,0x0a20e4
0a2022  caseD_76: mov 0xfe90,r4
0a2026  add 0xfe90,r3
0a202a  bfldl 0xff56,#0x6,#0x7
0a202e  neg r4
0a2030  add r4,0xfe52
0a2034  cmp r4,r3
0a2036  jmpr cc_C,0x0a204e
0a2038  atomic #0x1
0a203a  bfldl 0xff88,#0x80,#0x80
0a203e  mov r1,r2
0a2040  shr r1,#0x1
0a2042  jmpr cc_EQ,0x0a207c
0a2044  mov r1,#0x493e
0a2048  sub r1,r2
0a204a  shr r1,#0x1
0a204c  jmpr cc_EQ,0x0a207c
0a204e  LAB_0a204e: jb 0xfd8c.0x2,0x0a2068
0a2052  bset 0xfd06.0xa
0a2054  extp 0x2, #0x4
0a2058  scxt 0xfe10,#0xfd06
0a205c  nop
0a205e  mov 0x2000,r0
0a2062  pop 0xfe10
0a2064  nop
0a2066  jmpr cc_UC,0x0a207c
0a2068  LAB_0a2068: bclr 0xfd06.0x8
0a206a  extp 0x2, #0x4
0a206e  scxt 0xfe10,#0xfd06
0a2072  nop
0a2074  mov 0x2000,r0
0a2078  pop 0xfe10
0a207a  nop
0a207c  LAB_0a207c: mov r0,#0x4
0a207e  jmpr cc_UC,0x0a20e4
0a2080  caseD_78: neg r3
0a2082  add r3,#0x493e
0a2086  mov r1,0xfe90
0a208a  add 0xfe90,r3
0a208e  bfldl 0xff56,#0x6,#0x7
0a2092  neg r1
0a2094  add r1,0xfe52
0a2098  cmp r1,r3
0a209a  jmpr cc_C,0x0a20b2
0a209c  atomic #0x1
0a209e  bfldl 0xff88,#0x80,#0x80
0a20a2  mov r1,r3
0a20a4  shr r1,#0x1
0a20a6  jmpr cc_EQ,0x0a20e0
0a20a8  mov r1,#0x493e
0a20ac  sub r1,r3
0a20ae  shr r1,#0x1
0a20b0  jmpr cc_EQ,0x0a20e0
0a20b2  LAB_0a20b2: jb 0xfd8c.0x2,0x0a20cc
0a20b6  bclr 0xfd06.0x8
0a20b8  extp 0x2, #0x4
0a20bc  scxt 0xfe10,#0xfd06
0a20c0  nop
0a20c2  mov 0x2000,r0
0a20c6  pop 0xfe10
0a20c8  nop
0a20ca  jmpr cc_UC,0x0a20e0
0a20cc  LAB_0a20cc: bset 0xfd06.0xa
0a20ce  extp 0x2, #0x4
0a20d2  scxt 0xfe10,#0xfd06
0a20d6  nop
0a20d8  mov 0x2000,r0
0a20dc  pop 0xfe10
0a20de  nop
0a20e0  LAB_0a20e0: mov r0,#0x0
0a20e2  jmpr cc_UC,0x0a20e4
0a20e4  LAB_0a20e4: pop 0xfe10
0a20e6  reti
0a236e  caseD_7a: movbz r0,0xcddc
0a2372  jmpa cc_NE,0x0a24b2
0a2376  bclr 0xffd0.0x2
0a2378  bset 0xff32.0x2
0a237a  bset 0xff30.0x2
0a237c  mov 0xfe34,0xf938
0a2380  mov r0,0xfe66
0a2384  jmpr cc_N,0x0a2394
0a2386  extr #0x2
0a2388  mov r1,0xf958
0a238c  jnb 0xff7c.0x7,0x0a23ac
0a2390  add r1,#0x1
0a2392  jmpr cc_UC,0x0a23ac
0a2394  LAB_0a2394: mov r1,0xf958
0a2398  cmp 0xff1e,0xf052
0a239c  jmpr cc_NN,0x0a23ac
0a239e  extr #0x2
0a23a0  jnb 0xf17c.0x7,0x0a23a6
0a23a4  jmpr cc_UC,0x0a23ac
0a23a6  LAB_0a23a6: mov r1,0xf958
0a23aa  sub r1,#0x1
0a23ac  LAB_0a23ac: mov 0xf93a,r0
0a23b0  mov 0xf93c,r1
0a23b4  movb 0xcddc,0xff1e
0a23b8  jmpa cc_UC,0x0a24b2
0a23bc  caseD_7c: atomic #0x2
0a23be  bclr 0xff30.0x2
0a23c0  mov 0xfe66,0xf052
0a23c4  bclr 0xff32.0x2
0a23c6  bclr 0xff30.0xe
0a23c8  mov 0xf938,0xfe34
0a23cc  mov r3,0xf940
0a23d0  jmpr cc_NE,0x0a23de
0a23d2  bset 0xffd0.0x2
0a23d4  mov r1,0xf93e
0a23d8  mov r2,0xff1c
0a23dc  jmpr cc_UC,0x0a240a
0a23de  LAB_0a23de: bclr 0xffd0.0x2
0a23e0  cmp r3,#0xff00
0a23e4  jmpr cc_NE,0x0a23f0
0a23e6  mov r1,0xf93e
0a23ea  mov r2,0xff1c
0a23ee  jmpr cc_UC,0x0a240a
0a23f0  LAB_0a23f0: mov r2,0xf93e
0a23f4  mov r4,0xf942
0a23f8  mov r1,r3
0a23fa  mov r0,r2
0a23fc  sub r0,r1
0a23fe  jmpr cc_UGT,0x0a2408
0a2400  mov r1,r2
0a2402  mov r2,0xff1c
0a2406  jmpr cc_UC,0x0a240a
0a2408  LAB_0a2408: mov r2,r0
0a240a  LAB_0a240a: mov r0,0xfe66
0a240e  add 0xfe66,r1
0a2412  bfldh 0xff22,#0xf0,#0xe0
0a2416  neg r0
0a2418  add r0,0xf052
0a241c  cmp r0,r1
0a241e  jmpr cc_C,0x0a24b2
0a2420  extr #0x1
0a2422  bfldl 0xff66,#0xd5,#0xff
0a2426  jmpr cc_UC,0x0a24b2
0a2428  caseD_7e: jmpr cc_UC,0x0a24b2
0a24d8  caseD_80: movbz r0,0xcde1
0a24dc  jmpa cc_NE,0x0a261c
0a24e0  bclr 0xffd0.0x0
0a24e2  bset 0xff32.0x0
0a24e4  bset 0xff30.0x0
0a24e6  mov 0xfe30,0xf94a
0a24ea  mov r0,0xfe92
0a24ee  jmpr cc_N,0x0a24fe
0a24f0  atomic #0x2
0a24f2  mov r1,0xf956
0a24f6  jnb 0xff9e.0x7,0x0a2516
0a24fa  add r1,#0x1
0a24fc  jmpr cc_UC,0x0a2516
0a24fe  LAB_0a24fe: mov r1,0xf956
0a2502  cmp 0xff1e,0xfe52
0a2506  jmpr cc_NN,0x0a2516
0a2508  atomic #0x2
0a250a  jnb 0xff9e.0x7,0x0a2510
0a250e  jmpr cc_UC,0x0a2516
0a2510  LAB_0a2510: mov r1,0xf956
0a2514  sub r1,#0x1
0a2516  LAB_0a2516: mov 0xf94c,r0
0a251a  mov 0xf94e,r1
0a251e  movb 0xcde1,0xff1e
0a2522  jmpa cc_UC,0x0a261c
0a2526  caseD_82: atomic #0x2
0a2528  bclr 0xff30.0x0
0a252a  mov 0xfe92,0xfe52
0a252e  bclr 0xff32.0x0
0a2530  bclr 0xff30.0xc
0a2532  mov 0xf94a,0xfe30
0a2536  mov r3,0xf952
0a253a  jmpr cc_NE,0x0a2548
0a253c  bset 0xffd0.0x0
0a253e  mov r1,0xf950
0a2542  mov r2,0xff1c
0a2546  jmpr cc_UC,0x0a2574
0a2548  LAB_0a2548: bclr 0xffd0.0x0
0a254a  cmp r3,#0xff00
0a254e  jmpr cc_NE,0x0a255a
0a2550  mov r1,0xf950
0a2554  mov r2,0xff1c
0a2558  jmpr cc_UC,0x0a2574
0a255a  LAB_0a255a: mov r2,0xf950
0a255e  mov r4,0xf954
0a2562  mov r1,r3
0a2564  mov r0,r2
0a2566  sub r0,r1
0a2568  jmpr cc_UGT,0x0a2572
0a256a  mov r1,r2
0a256c  mov r2,0xff1c
0a2570  jmpr cc_UC,0x0a2574
0a2572  LAB_0a2572: mov r2,r0
0a2574  LAB_0a2574: mov r0,0xfe92
0a2578  add 0xfe92,r1
0a257c  bfldl 0xff56,#0xe0,#0xf0
0a2580  neg r0
0a2582  add r0,0xfe52
0a2586  cmp r0,r1
0a2588  jmpr cc_C,0x0a261c
0a258a  atomic #0x1
0a258c  bfldl 0xff8a,#0xd4,#0xff
0a2590  jmpr cc_UC,0x0a261c
0a2592  caseD_84: jmpr cc_UC,0x0a261c
0a2822  bset r15.0xf
0a2824  bset r15.0xf
0a2826  bset r15.0xf
0a2828  bset r15.0xf
0a282a  bset r15.0xf
0a282c  bset r15.0xf
0a282e  bset r15.0xf
0a2830  bset r15.0xf
0a2832  bset r15.0xf
0a2834  bset r15.0xf
0a2836  bset r15.0xf
0a2838  bset r15.0xf
0a283a  bset r15.0xf
0a283c  bset r15.0xf
0a283e  bset r15.0xf
0a2840  bset r15.0xf
0a2842  bset r15.0xf
0a2a12  bset r15.0xf
0a2a14  bset r15.0xf
0a2a16  bset r15.0xf
0a2a18  bset r15.0xf
0a2a1a  bset r15.0xf
0a2a1c  bset r15.0xf
0a2a1e  bset r15.0xf
0a2a20  bset r15.0xf
0a2a22  bset r15.0xf
0a2a24  bset r15.0xf
0a2a26  bset r15.0xf
0a2a28  bset r15.0xf
0a2a2a  bset r15.0xf
0a2c1c  bset r15.0xf
0a2c1e  bset r15.0xf
0a2c20  bset r15.0xf
0a2c22  bset r15.0xf
0a2c24  bset r15.0xf
0a2c26  bset r15.0xf
0a2c28  bset r15.0xf
0a2c2a  bset r15.0xf
0a2c2c  bset r15.0xf
0a2c2e  bset r15.0xf
0a2c30  bset r15.0xf
0a2c32  bset r15.0xf
0a2c34  bset r15.0xf
0a2c36  bset r15.0xf
0a2c38  bset r15.0xf
0a2c3a  bset r15.0xf
0a2c3c  bset r15.0xf
*/
