// ign_isr_cc6 @ 0a0000  (36 bytes)

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Instruction at (ram,0x0a81cf) overlaps instruction at (ram,0x0a81ce)
    */
/* WARNING: Removing unreachable block (ram,0x0a5c20) */
/* WARNING: Removing unreachable block (ram,0x0a941a) */
/* WARNING: Removing unreachable block (ram,0x0a8228) */
/* WARNING: Removing unreachable block (ram,0x0a01e4) */
/* WARNING: Removing unreachable block (ram,0x0a08fc) */
/* WARNING: Removing unreachable block (ram,0x0a5e0c) */
/* WARNING: Removing unreachable block (ram,0x0a5c54) */
/* WARNING: Removing unreachable block (ram,0x0a5d6a) */
/* WARNING: Removing unreachable block (ram,0x0a5d84) */
/* WARNING: Removing unreachable block (ram,0x0a5db0) */
/* WARNING: Removing unreachable block (ram,0x0a5dba) */
/* WARNING: Removing unreachable block (ram,0x0a5f16) */
/* WARNING: Removing unreachable block (ram,0x0a5f28) */
/* WARNING: Removing unreachable block (ram,0x0a5f58) */
/* WARNING: Removing unreachable block (ram,0x0a5ed4) */
/* WARNING: Removing unreachable block (ram,0x0a5efa) */
/* WARNING: Removing unreachable block (ram,0x0a12f4) */
/* WARNING: Removing unreachable block (ram,0x0a5740) */
/* WARNING: Removing unreachable block (ram,0x0a57c4) */
/* WARNING: Removing unreachable block (ram,0x0a803c) */
/* WARNING: Removing unreachable block (ram,0x0a8142) */
/* WARNING: Removing unreachable block (ram,0x0a7334) */
/* WARNING: Removing unreachable block (ram,0x0a72de) */
/* WARNING: Removing unreachable block (ram,0x0a7132) */
/* WARNING: Removing unreachable block (ram,0x0a713c) */
/* WARNING: Removing unreachable block (ram,0x0a7104) */
/* WARNING: Removing unreachable block (ram,0x0a7090) */
/* WARNING: Removing unreachable block (ram,0x0a6f70) */
/* WARNING: Removing unreachable block (ram,0x0a6eb2) */
/* WARNING: Removing unreachable block (ram,0x0a6e94) */
/* WARNING: Removing unreachable block (ram,0x0a6e6c) */
/* WARNING: Removing unreachable block (ram,0x0a6e80) */
/* WARNING: Removing unreachable block (ram,0x0a6f9a) */
/* WARNING: Removing unreachable block (ram,0x0a7294) */
/* WARNING: Removing unreachable block (ram,0x0a736c) */
/* WARNING: Removing unreachable block (ram,0x0a862e) */
/* WARNING: Removing unreachable block (ram,0x0a8888) */
/* WARNING: Removing unreachable block (ram,0x0a886e) */
/* WARNING: Removing unreachable block (ram,0x0a88a2) */
/* WARNING: Removing unreachable block (ram,0x0a101c) */
/* WARNING: Removing unreachable block (ram,0x0a0bdc) */
/* WARNING: Removing unreachable block (ram,0x0a04bc) */
/* WARNING: Removing unreachable block (ram,0x0a824c) */
/* WARNING: Removing unreachable block (ram,0x0a7210) */
/* WARNING: Removing unreachable block (ram,0x0a7178) */
/* WARNING: Removing unreachable block (ram,0x0a7182) */
/* WARNING: Removing unreachable block (ram,0x0a7156) */
/* WARNING: Removing unreachable block (ram,0x0a5e76) */
/* WARNING: Removing unreachable block (ram,0x0a6fcc) */
/* WARNING: Removing unreachable block (ram,0x0a7200) */
/* WARNING: Removing unreachable block (ram,0x0a7388) */
/* WARNING: Switch with 1 destination removed at 0x0a1c84 : 256 cases all go to same destination */
/* WARNING: Switch with 1 destination removed at 0x0a1d2a : 256 cases all go to same destination */
/* WARNING: Type propagation algorithm not settling */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Makes the sparks of coil index 1 (cylinder 3, pin P2.6, state 0xCD2B, table 0x93670, spark angle
   0xCD2F, coil-cut bit FD88.1). Compared instruction by instruction with ign_isr_cc4 09f8c0: same
   603 steps, only pin, flag, address and tooth numbers differ */

ushort * switchD_0a0736::ign_isr_cc6(ushort *param_1,ushort *param_2,ushort *param_3,short param_4)

{
  ushort *puVar1;
  byte *pbVar2;
  undefined2 *puVar3;
  bool bVar4;
  byte bVar5;
  short *psVar6;
  short *psVar7;
  short *psVar8;
  short *psVar9;
  short *psVar10;
  undefined1 *puVar11;
  undefined1 *puVar12;
  ushort *puVar13;
  ushort *in_r1;
  byte *pbVar14;
  byte *pbVar15;
  ushort *in_r2;
  ushort *puVar16;
  byte *pbVar17;
  byte *pbVar18;
  ushort *in_r3;
  byte bVar19;
  char cVar20;
  undefined1 uVar21;
  byte bVar22;
  ushort *in_r4;
  byte bVar27;
  short sVar23;
  ushort uVar24;
  ushort *puVar25;
  undefined2 uVar26;
  ushort uVar28;
  char cVar30;
  ushort uVar29;
  ushort *unaff_r6;
  ushort *unaff_r7;
  ushort *puVar31;
  undefined2 uVar32;
  ushort *unaff_r9;
  short sVar33;
  ushort in_r10;
  ushort in_MDH;
  ushort in_MDL;
  undefined2 unaff_CP;
  undefined2 in_MDC;
  ushort uVar34;
  int iVar35;
  ushort *puVar36;
  undefined4 uVar37;
  
  uVar28 = v_tq_max;
  uVar37 = CONCAT22(DAT_00d0f8,DAT_00d0f6);
  uVar24 = PSW;
  uVar29 = CCM1;
code_r0x0a0000:
  CCM1 = uVar29;
  PSW = uVar24;
  *(undefined2 *)((short)register0x0000 + -2) = unaff_CP;
  unaff_CP = 0xf304;
  __atomic(1);
  uVar24 = PSW & 0xfff | 0x9000;
  uVar29 = CCM1 & 0xf0ff;
  psVar8 = (short *)((short)register0x0000 + -2);
switchD_0a0736_caseD_cb:
  psVar6 = psVar8;
  psVar6[-1] = in_MDC;
  in_MDC = 0;
  psVar6[-2] = in_MDH;
  puVar13 = (ushort *)(psVar6 + -3);
  bVar22 = (byte)(psVar6 + -3);
  psVar10 = psVar6 + -3;
  psVar9 = psVar6 + -3;
  psVar6[-3] = in_MDL;
  uVar32 = 0xcd2f;
  puVar25 = *(ushort **)((uint3)DAT_00cd2b + 0x93670);
  bVar4 = puVar25 == (ushort *)0x0;
  uVar34 = (ushort)((short)puVar25 < 0) | (ushort)bVar4 << 3;
  bVar19 = (byte)puVar25;
  puVar31 = (ushort *)(psVar6 + -3);
  psVar7 = psVar6 + -3;
  register0x0000 = (BADSPACEBASE *)(psVar6 + -3);
  psVar8 = psVar6 + -3;
  bVar27 = (byte)(psVar6 + -3);
  switch(DAT_00cd2b) {
  case 0:
    goto code_r0x0a0024;
  case 1:
    uVar28 = DPP0 + uRam00f2f7;
    DAT_00fcf2._0_1_ = ((char)DAT_00fcf2 - (char)in_r2) - CARRY2(DPP0,uRam00f2f7);
    if (param_1 != (ushort *)&DAT_070002) {
      DPP0 = uVar28;
      PSW = uVar24;
      CCM1 = uVar29;
      return in_r4;
    }
    if (*(char *)((uint3)(v_diag_req_ptr & 0x3fff) + 0x70000) == '\x02') {
      v_diag_len = 1;
      v_diag_nrc = 0;
      DAT_00f604 = DAT_00f42e;
      DAT_00fd02 = DAT_00fd02 | 0x400;
      DAT_00fd2a = DAT_00fd2a | 2;
      DPP0 = uVar28;
      PSW = uVar24;
      CCM1 = uVar29;
      return in_r4;
    }
    DPP0 = uVar28;
    PSW = uVar24;
    CCM1 = uVar29;
    return in_r4;
  case 2:
    goto LAB_0a01d8;
  case 3:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 4:
    if ((DAT_00fd88 & 0x200) == 0) {
      P2 = P2 | 0x40;
      DAT_00fd88 = DAT_00fd88 | 0x2000;
      if (v_coil_on_bits == 0) {
        T2 = 0x2e;
        T2CON = 0xdc;
        DAT_00f714 = T1;
      }
      v_coil_on_bits = v_coil_on_bits | 2;
    }
    in_r2 = (ushort *)((short)((uint)v_ign_dwell_factor * ZEXT24(in_r2) >> 0x10) * 2);
    if ((ushort *)0x493e < in_r2) {
      in_r2 = (ushort *)0x493e;
    }
  case 0x9c:
    in_r2 = (ushort *)((short)in_r2 + (short)T8);
    puVar25 = (ushort *)(ushort)v_spark_q_wr;
    PSW = uVar24;
    CCM1 = uVar29;
    *(undefined2 *)(&v_spark_q_id + ZEXT23(puVar25)) = 2;
    *(ushort **)(&v_spark_q_time + ZEXT23(puVar25)) = in_r2;
    uVar24 = PSW;
    uVar29 = CCM1;
    goto switchD_0a0736_caseD_36;
  case 5:
    v_start_adapt_cold = c_start_fac_fixed;
    v_start_adapt_mild = c_start_fac_fixed;
    v_start_adapt_warm = c_start_fac_fixed;
    v_start_enrich_fac = c_start_fac_fixed;
    PSW = uVar24;
    CCM1 = uVar29;
    return in_r4;
  case 6:
    goto LAB_0a03b4;
  case 7:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 8:
    puVar11 = (undefined1 *)(*(short *)(DAT_00fcfe - 2) - *(short *)(DAT_00fcfe - 4));
    if ((undefined1 *)&DAT_070016 <= puVar11) {
      v_tooth_period = puVar11;
    }
    puVar11 = v_tooth_period;
    uVar28 = DAT_00f6f8;
    if ((v_pwr_flags & 0x10) == 0) goto LAB_0a04b0;
    T3CON = T3CON & 0xffbf;
    puVar25 = T1;
    puVar31 = v_t1_ovf;
    if ((short)T1 < 0) {
      if ((-1 - (short)T1 < 0) && (__atomic(2), (T1IC & 0x80) == 0)) {
        puVar31 = (ushort *)((short)v_t1_ovf + -1);
      }
    }
    else {
      __atomic(2);
      psVar8 = (short *)v_tooth_period;
      unaff_r9 = v_t1_ovf;
      if ((T1IC & 0x80) != 0) goto code_r0x0a0442;
    }
    goto LAB_0a045e;
  case 9:
    goto code_r0x0a1604;
  case 10:
    P2 = P2 & 0xffbf;
    psVar9 = (short *)(v_coil_on_bits & 0xfffd);
    v_coil_on_bits = (byte)psVar9;
    goto code_r0x0a0522;
  case 0xb:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xc:
    goto code_r0x0a05f2;
  case 0xd:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xe:
    goto LAB_0a05d0;
  case 0xf:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x10:
    if (((v_pwr_flags & 0x200) != 0) && ((ushort)((short)T1 - (short)in_r2) < 0x2bf2)) {
      bVar22 = prog_crk_cfg._1_1_ + 0x2d;
      if ((v_pwr_flags & 2) != 0) {
        bVar27 = -('>' - (char)T0);
        puVar25 = (ushort *)((ushort)bVar27 << 8);
        if ((char)bVar27 < '\0') goto switchD_0a0736_caseD_ae;
        goto code_r0x0a06c4;
      }
      bVar27 = -('\x02' - (char)T0);
      if ((char)bVar27 < '\0') {
        bVar27 = bVar27 + 0x78;
      }
      if (bVar27 < bVar22) goto LAB_0a06cc;
    }
    goto code_r0x0a06c8;
  case 0x11:
    goto LAB_0a1406;
  case 0x12:
    puVar11 = (undefined1 *)(*(short *)(DAT_00fcfe - 2) - *(short *)(DAT_00fcfe - 4));
    if ((undefined1 *)&DAT_070016 <= puVar11) {
      v_tooth_period = puVar11;
    }
    in_MDH = (ushort)v_coil_dwell._1_1_;
    in_MDL = (short)v_coil_dwell << 8;
    psVar7 = (short *)v_tooth_period;
  case 0xb8:
    if ((0x48 < in_MDH) && ((0x49 < in_MDH || (0x3dff < in_MDL)))) {
      in_MDH = 0x49;
      in_MDL = 0x3e00;
    }
    uVar28 = (ushort)(CONCAT22(in_MDH,in_MDL) / ZEXT24(psVar7));
    if (((PSW & 4) != 0) || (0x1dff < uVar28)) {
      uVar28 = 0x1e00;
    }
    if ((v_pwr_flags & 2) == 0) {
      puVar11 = (undefined1 *)((short)CC6 - 2);
    }
    else {
      puVar11 = (undefined1 *)((short)CC6 - 0x3e);
    }
    if ((short)puVar11 < 0) {
      puVar11 = puVar11 + 0x78;
    }
    uVar34 = (ushort)bRam070d2f * 0x10 + 0x2000;
    bVar22 = (byte)(uVar34 - uVar28 >> 8);
    if (uVar34 < uVar28) {
      bVar22 = 0;
    }
    if ((byte)puVar11 < bVar22) {
      uVar28 = (short)CC6 + 1;
      if ((short)&DAT_070077 + 1U < uVar28) {
        uVar28 = (short)CC6 - 0x77;
      }
      CCM1 = uVar29 | 0x600;
      in_r2 = (ushort *)((short)CC6 - T0);
      CC6 = (ushort *)uVar28;
code_r0x0a01c4:
      in_r2 = (ushort *)-(short)in_r2;
      uVar34 = (ushort)((short)in_r2 < 0);
      uVar29 = CCM1;
switchD_0a0736_caseD_db:
      CCM1 = uVar29;
      if ((bool)((byte)uVar34 & 1)) {
        in_r2 = in_r2 + 0x3c;
      }
      if (in_r2 != (ushort *)0x0) {
        PSW = uVar24;
        CC6IC = CC6IC | 0x80;
        return in_r4;
      }
      PSW = uVar24;
      return in_r4;
    }
    goto LAB_0a01d8;
  case 0x13:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x14:
    PSW = uVar24;
    CCM1 = uVar29;
    P2 = P2 & 0xffbf;
    return in_r4;
  case 0x15:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x16:
    puVar11 = (undefined1 *)(*(short *)(DAT_00fcfe - 2) - *(short *)(DAT_00fcfe - 4));
    if ((undefined1 *)&DAT_070016 <= puVar11) {
      v_tooth_period = puVar11;
    }
    uVar28 = (ushort)v_coil_dwell._1_1_;
    uVar29 = (short)v_coil_dwell * 0x100;
    if ((0x48 < uVar28) && ((0x49 < uVar28 || (0x3dff < uVar29)))) {
      uVar28 = 0x49;
      uVar29 = 0x3e00;
    }
    in_MDL = (ushort)(CONCAT22(uVar28,uVar29) / ZEXT24(v_tooth_period));
    if ((PSW & 4) == 0) goto switchD_0a0736_caseD_b0;
LAB_0a078a:
    in_MDL = 0x1e00;
    goto LAB_0a078e;
  case 0x17:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x18:
    goto switchD_0a0736_caseD_2;
  case 0x19:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x1a:
    if ((DAT_00fd88 & 0x400) == 0) {
      P2 = P2 | 0x80;
      DAT_00fd88 = DAT_00fd88 | 0x4000;
      if (v_coil_on_bits == 0) {
        T2 = 0x2e;
        T2CON = 0xdc;
        DAT_00f716 = T1;
      }
      v_coil_on_bits = v_coil_on_bits | 4;
    }
    in_r3 = (ushort *)((short)((uint)v_ign_dwell_factor * ZEXT24(in_r3) >> 0x10) << 1);
  case 0xe2:
    if ((ushort *)0x493e < in_r3) {
      in_r3 = (ushort *)0x493e;
    }
switchD_0a0736_caseD_8d:
    puVar25 = (ushort *)((short)in_r3 + (short)T8);
    uVar28 = (ushort)v_spark_q_wr;
    PSW = uVar24;
    CCM1 = uVar29;
    *(undefined2 *)(&v_spark_q_id + uVar28) = 4;
    *(ushort **)(&v_spark_q_time + uVar28) = puVar25;
    goto LAB_0a0a1c;
  case 0x1b:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x1c:
    goto switchD_0a0736_caseD_6;
  case 0x1d:
    goto switchD_0a0736_caseD_7;
  case 0x1e:
    psVar10 = (short *)(*(short *)(DAT_00fcfe - 2) - *(short *)(DAT_00fcfe - 4));
    uVar34 = (ushort)(psVar10 < (undefined1 *)&DAT_070016) << 1;
  case 0xe8:
    if (!(bool)((byte)(uVar34 >> 1) & 1)) {
      v_tooth_period = (undefined1 *)psVar10;
    }
    uVar29 = DAT_00f6fa;
    if ((v_pwr_flags & 0x20) != 0) {
      T3CON = T3CON & 0xffbf;
      puVar25 = v_t1_ovf;
      if ((short)T1 < 0) {
        if ((-1 - (short)T1 < 0) && (__atomic(2), (T1IC & 0x80) == 0)) {
          puVar25 = (ushort *)((short)v_t1_ovf + -1);
        }
      }
      else {
        __atomic(2);
        if ((T1IC & 0x80) != 0) {
          puVar25 = (ushort *)((short)v_t1_ovf + 1);
        }
      }
      uVar29 = (short)T1 - (short)DAT_00f70c;
      uVar28 = (short)puVar25 + (-(ushort)(T1 < DAT_00f70c) - (short)DAT_00f70e);
      if ((uVar28 < DAT_00f710 || uVar28 == DAT_00f710 && uVar29 < T3) ||
         ((uVar28 - DAT_00f710 == (ushort)(uVar29 < T3) && (uVar29 - T3 < 0x38)))) {
        v_pwr_flags = v_pwr_flags & 0xfbff;
        uVar29 = 0x8000;
      }
      else {
        uVar29 = ((v_pwr_flags & 0x400) >> 10 ^ 1) << 0xf;
        v_pwr_flags = v_pwr_flags | 0x400;
      }
      if ((DAT_00f710 == 0) && ((T3 & 0x8000) == 0)) {
        uVar29 = uVar29 | T3;
      }
      else {
        uVar29 = uVar29 | 0x7fff;
      }
      if ((v_pwr_flags & 4) == 0) {
        DAT_00f6f6 = uVar29;
        uVar29 = DAT_00f6fa;
      }
    }
    DAT_00f6fa = uVar29;
    sVar23 = T0;
    if (T0 == 0) {
      sVar23 = 0x78;
    }
    sVar23 = sVar23 - (short)CC7;
    if (sVar23 == 0) {
      puVar11 = v_tooth_period +
                (short)((uint)(ushort)((short)in_r3 << 8) * ZEXT24(v_tooth_period) >> 0x10);
    }
    else {
      if (sVar23 < 0) {
        sVar23 = sVar23 + 0x78;
      }
      if (sVar23 == 1) {
        puVar11 = (undefined1 *)((uint)(ushort)((short)in_r3 << 8) * ZEXT24(v_tooth_period) >> 0x10)
        ;
      }
      else {
        puVar11 = (undefined1 *)0x0;
      }
    }
    CC7 = (ushort *)(puVar11 + (short)CC15);
    if ((DAT_00fd88 & 0x400) == 0) {
      CCM1 = CCM1 & 0xff | 0xd000;
    }
    else {
      CCM1 = CCM1 & 0xff | 0xe000;
    }
    if ((CC7 == T1) || ((short)CC7 - (short)T1 < 0)) {
      CC7IC = CC7IC | 0x80;
    }
    DAT_00cd2c = 10;
    PSW = uVar24;
    return in_r4;
  case 0x1f:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x20:
    P2 = P2 & 0xff7f;
    bVar22 = v_coil_on_bits & 0xfb;
    v_coil_on_bits = v_coil_on_bits & 0xfb;
    if (bVar22 == 0) {
      T2CON = 0;
    }
    v_pwr_flags = v_pwr_flags & 0xffbf;
    PSW = uVar24;
    CCM1 = uVar29;
    if ((DAT_00fd88 & 0x4000) != 0) {
      DAT_00fd88 = DAT_00fd88 & 0xbfff;
      uVar28 = (ushort)v_spark_q_rd;
      sVar23 = *(short *)(&v_spark_q_id + uVar28);
      uVar24 = uVar28;
      while (sVar23 != 4) {
        uVar24 = uVar24 + 2 & 7;
        uVar32 = *(undefined2 *)(&v_spark_q_time + uVar24);
        *(undefined2 *)(&v_spark_q_time + uVar24) = *(undefined2 *)(&v_spark_q_time + uVar28);
        *(undefined2 *)(&v_spark_q_time + uVar28) = uVar32;
        sVar23 = *(short *)(&v_spark_q_id + uVar24);
        *(undefined2 *)(&v_spark_q_id + uVar24) = *(undefined2 *)(&v_spark_q_id + uVar28);
        *(short *)(&v_spark_q_id + uVar28) = sVar23;
      }
      *(ushort **)(&v_spark_q_time + uVar28) = T8;
      SSCEIC = SSCEIC | 0x80;
    }
    uVar24 = PSW;
    uVar29 = CCM1;
    if (((DAT_00fd88 & 0x400) == 0) && ((v_pwr_flags & 0x200) != 0)) {
      DAT_00cd37 = 0;
      in_r3 = T1;
switchD_0a0736_caseD_c:
      CCM1 = uVar29;
      PSW = uVar24;
      P2 = P2 & 0xff7f;
      DAT_00fd88 = DAT_00fd88 & 0xbfff;
      bVar22 = v_coil_on_bits & 0xfb;
      v_coil_on_bits = v_coil_on_bits & 0xfb;
      if (bVar22 == 0) {
        T2CON = 0;
      }
      uVar24 = PSW;
      uVar29 = CCM1;
      if ((((v_pwr_flags & 0x200) != 0) &&
          (DAT_00cd37 = DAT_00cd37 + 1, DAT_00cd37 <= (byte)USHORT_09370e)) &&
         ((ushort)((short)T1 - (short)in_r3) < 0x2bf2)) {
        if ((v_pwr_flags & 4) == 0) {
          bVar22 = -(' ' - (char)T0);
          if ((char)bVar22 < '\0') {
            bVar22 = bVar22 + 0x78;
          }
        }
        else {
          bVar22 = -('\\' - (char)T0);
          if ((char)bVar22 < '\0') {
            bVar22 = bVar22 + 0x78;
          }
        }
        if (bVar22 < (byte)(prog_crk_cfg._1_1_ + 0x2dU)) {
          CC7 = (ushort *)(DAT_00f6ee + (short)T1);
          CCM1 = CCM1 & 0xfff | 0xe000;
          if ((CC7 != T1) && (-1 < (short)CC7 - (short)T1)) {
            DAT_00cd2c = 0x10;
            return in_r4;
          }
          DAT_00cd2c = 0x10;
          CC7IC = CC7IC | 0x80;
          return in_r4;
        }
      }
switchD_0a0736_caseD_c0:
      CCM1 = uVar29;
      PSW = uVar24;
      uVar24 = PSW;
      uVar29 = CCM1;
    }
    else if ((DAT_00fd88 & 0x400) == 0) {
      T3 = 0;
      DAT_00f710 = 0;
      v_pwr_flags = v_pwr_flags | 0x40;
      unaff_r9 = T1;
      if ((short)T1 < 0) {
        DAT_00f70e = v_t1_ovf;
        if ((-1 - (short)T1 < 0) && (__atomic(2), (T1IC & 0x80) == 0)) {
          DAT_00f70e = (ushort *)((short)v_t1_ovf + -1);
        }
      }
      else {
        __atomic(2);
        puVar31 = v_t1_ovf;
switchD_0a0736_caseD_be:
        CCM1 = uVar29;
        PSW = uVar24;
        DAT_00f70e = puVar31;
        if ((T1IC & 0x80) != 0) {
          DAT_00f70e = (ushort *)((short)puVar31 + 1);
        }
      }
      __atomic(1);
      T3CON = T3CON & 0xffab | 0xff;
      DAT_00f70c = unaff_r9;
      uVar24 = PSW;
      uVar29 = CCM1;
    }
switchD_0a0736_caseD_e:
    CCM1 = uVar29;
    PSW = uVar24;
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
    CCM1 = CCM1 & 0xfff | 0x6000;
    return in_r4;
  case 0x21:
    goto switchD_0a0736_caseD_b;
  case 0x22:
    goto switchD_0a0736_caseD_c;
  case 0x23:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x24:
    goto switchD_0a0736_caseD_e;
  case 0x25:
    v_ign_retard_lim = (char)param_1;
    PSW = uVar24;
    CCM1 = uVar29;
    return in_r4;
  case 0x26:
    if (((v_pwr_flags & 0x200) != 0) && ((ushort)((short)T1 - (short)in_r3) < 0x2bf2)) {
      if ((v_pwr_flags & 4) == 0) {
        bVar22 = -(' ' - (char)T0);
        if ((char)bVar22 < '\0') {
          bVar22 = bVar22 + 0x78;
        }
      }
      else {
        bVar22 = -('\\' - (char)T0);
        if ((char)bVar22 < '\0') {
          bVar22 = bVar22 + 0x78;
        }
      }
      if (bVar22 < (byte)(prog_crk_cfg._1_1_ + 0x2dU)) {
        if (v_coil_on_bits == 0) {
          T2 = 0x2e;
          T2CON = 0xdc;
          DAT_00f716 = T1;
        }
        CC7 = (ushort *)((short)CC7 + v_coil_dwell_cold);
        CCM1 = CCM1 & 0xff | 0xd000;
        if ((CC7 != T1) && (-1 < (short)CC7 - (short)T1)) {
          DAT_00cd2c = 0xc;
          v_coil_on_bits = v_coil_on_bits | 4;
          DAT_00fd88 = DAT_00fd88 | 0x4000;
          PSW = uVar24;
          P2 = P2 | 0x80;
          return in_r4;
        }
        DAT_00cd2c = 0xc;
        v_coil_on_bits = v_coil_on_bits | 4;
        DAT_00fd88 = DAT_00fd88 | 0x4000;
        PSW = uVar24;
        CC7IC = CC7IC | 0x80;
        P2 = P2 | 0x80;
        return in_r4;
      }
    }
    P2 = P2 & 0xff7f;
    goto switchD_0a0736_caseD_e;
  case 0x27:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x28:
    puVar11 = (undefined1 *)(*(short *)(DAT_00fcfe - 2) - *(short *)(DAT_00fcfe - 4));
    if ((undefined1 *)&DAT_070016 <= puVar11) {
      v_tooth_period = puVar11;
    }
    uVar28 = (ushort)v_coil_dwell._1_1_;
    uVar29 = (short)v_coil_dwell * 0x100;
    if ((0x48 < uVar28) && ((0x49 < uVar28 || (0x3dff < uVar29)))) {
      uVar28 = 0x49;
      uVar29 = 0x3e00;
    }
    unaff_r6 = (ushort *)(ushort *)(CONCAT22(uVar28,uVar29) / ZEXT24(v_tooth_period));
    if (((PSW & 4) != 0) || ((ushort *)0x1dff < unaff_r6)) {
      unaff_r6 = (ushort *)0x1e00;
    }
  case 0xee:
    if ((v_pwr_flags & 4) == 0) {
      puVar25 = CC7 + -0x10;
    }
    else {
      puVar25 = CC7 + -0x2e;
    }
    if ((short)puVar25 < 0) {
      puVar25 = puVar25 + 0x3c;
    }
    puVar31 = (ushort *)((ushort)bRam070d2f * 0x10 + 0x2000);
    bVar22 = (byte)((ushort)((short)puVar31 - (short)unaff_r6) >> 8);
    if (puVar31 < unaff_r6) {
      bVar22 = 0;
    }
    if ((byte)puVar25 < bVar22) {
      uVar29 = (short)CC7 + 1;
      if ((short)&DAT_070077 + 1U < uVar29) {
        uVar29 = (short)CC7 - 0x77;
      }
      CCM1 = CCM1 & 0xff | 0x6000;
      sVar23 = -((short)CC7 - T0);
      if (sVar23 < 0) {
        sVar23 = sVar23 + 0x78;
      }
      if (sVar23 != 0) {
        CC7 = (ushort *)uVar29;
        PSW = uVar24;
        CC7IC = CC7IC | 0x80;
        return in_r4;
      }
      CC7 = (ushort *)uVar29;
      PSW = uVar24;
      return in_r4;
    }
    goto switchD_0a0736_caseD_2;
  case 0x29:
switchD_0a0736_caseD_7:
    pbVar14 = (byte *)((short)param_1 + 1);
    pbVar15 = (byte *)((short)param_1 +
                      (ushort)*(byte *)((uint3)((ushort)param_1 & 0x3fff) + 0x70000));
    bVar22 = (byte)param_3;
    pbVar18 = pbVar15;
    if ((bVar22 < *pbVar15) && (pbVar18 = pbVar14, bVar22 != *pbVar14 && *pbVar14 <= bVar22)) {
      do {
        pbVar17 = pbVar15;
        pbVar15 = pbVar17 + -1;
      } while (bVar22 < *pbVar15);
      pbVar18 = pbVar15;
      if (bVar22 != *pbVar15) {
        puVar25 = (ushort *)
                  (ushort)(byte)(*(char *)((uint3)((ushort)pbVar17 & 0x3fff) + 0x70000) - *pbVar15);
        v_lib_axis_a_idx = (char)pbVar15 - (char)pbVar14;
        v_lib_axis_a_frac = (short)(((uint)(byte)(bVar22 - *pbVar15) << 0x10) / ZEXT24(puVar25));
        DPP0 = 0x1c;
        PSW = uVar24;
        CCM1 = uVar29;
        return puVar25;
      }
    }
    v_lib_axis_a_idx = (char)pbVar18 - (char)pbVar14;
    v_lib_axis_a_frac = 0;
    DPP0 = 0x1c;
    PSW = uVar24;
    CCM1 = uVar29;
    return param_3;
  case 0x2a:
    PSW = uVar24;
    CCM1 = uVar29;
    P2 = P2 & 0xff7f;
    return in_r4;
  case 0x2b:
    if (((((v_can_rx_flags & 0x100) == 0) && ((v_can_rx_flags & 0x200) == 0)) ||
        (unaff_r9 != (ushort *)0x0)) ||
       ((((v_drv_misc_flags & 1) != 0 || ((v_flt_active_50 & 0x100) != 0)) ||
        (((v_flt_active_50 & 0x40) != 0 ||
         ((c_mon_ext_tq_ubatt_min < (byte)unaff_r7 && ((v_flt_active_50 & 4) != 0)))))))) {
      PSW = uVar24;
      CCM1 = uVar29;
      puVar25 = (ushort *)mon_cnt_inc(0xc79a,0xc79f,c_mon_esp_step,c_mon_esp_limit);
      if ((PSW & 0x40) != 0) {
        v_can_flags = v_can_flags | 0x100;
        v_mon_faults_cpl = v_mon_faults_cpl & 0xdfff;
      }
    }
    else {
      PSW = uVar24;
      CCM1 = uVar29;
      puVar25 = (ushort *)mon_cnt_dec(0xc79a,0xc79f);
    }
    if ((v_can_flags & 0x8000) != 0) {
      if (DAT_00c7a6 != (byte)~DAT_00c7a9) {
        v_mon_status = v_mon_status | 0x80;
        DAT_00fdfe = DAT_00fdfe & 0xf7ff;
      }
      if (DAT_00c7a5 != (byte)~DAT_00c7a8) {
        v_mon_status = v_mon_status | 0x80;
        DAT_00fdfe = DAT_00fdfe & 0xf7ff;
      }
      bVar22 = DAT_00c782;
      bVar27 = c_mon_tcu_timeout;
      if ((DAT_00c7a6 == DAT_00c782) && (bVar22 = DAT_00c7a6, bVar27 = DAT_00c7a5, DAT_00c7a5 != 0))
      {
        bVar27 = DAT_00c7a5 - 1;
      }
      DAT_00c7a9 = ~bVar22;
      DAT_00c7a8 = ~bVar27;
      uVar24 = v_mon_faults_cpl2 & 1 ^ 1;
      PSW = PSW & 0xffbf | uVar24 << 6;
      if ((bool)(((byte)(v_can_flags >> 8) & 8) >> 3 ^ (byte)uVar24)) {
        v_mon_status = v_mon_status | 0x80;
        DAT_00fdfe = DAT_00fdfe & 0xf7ff;
      }
      DAT_00c7a5 = bVar27;
      DAT_00c7a6 = bVar22;
      if ((byte)-(char)DAT_00d142 == (byte)(DAT_00c782 + (char)DAT_00d144)) {
        v_can_flags = v_can_flags & 0xf7ff;
        v_mon_faults_cpl2 = v_mon_faults_cpl2 | 1;
      }
      else {
        v_can_flags = v_can_flags | 0x800;
        v_mon_faults_cpl2 = v_mon_faults_cpl2 & 0xfffe;
      }
    }
    if ((v_mon_enable & 0x40) == 0) {
      if (v_mon_tcu_tq_inc != (byte)~DAT_00c7a2) {
        v_mon_status = v_mon_status | 0x80;
        DAT_00fdfe = DAT_00fdfe & 0xf7ff;
      }
      uVar24 = v_mon_faults_cpl >> 0xf ^ 1;
      PSW = PSW & 0xffbf | uVar24 << 6;
      if ((bool)(((byte)(v_can_flags >> 8) & 2) >> 1 ^ (byte)uVar24)) {
        v_mon_status = v_mon_status | 0x80;
        DAT_00fdfe = DAT_00fdfe & 0xf7ff;
      }
      if (DAT_00c799 != (byte)~DAT_00c7a3) {
        v_mon_status = v_mon_status | 0x80;
        DAT_00fdfe = DAT_00fdfe & 0xf7ff;
      }
    }
    else {
      if (v_mon_tcu_tq_inc != (byte)~DAT_00c7a2) {
        v_mon_status = v_mon_status | 0x80;
        DAT_00fdfe = DAT_00fdfe & 0xf7ff;
      }
      puVar31 = (ushort *)lib_s16_max0(DAT_00d13c);
      puVar25 = (ushort *)lib_s16_max0(DAT_00d13a);
      if (puVar25 < puVar31) {
        v_mon_tcu_tq_inc = (byte)((ushort)puVar31 >> 6);
      }
      else {
        v_mon_tcu_tq_inc = (byte)((ushort)puVar25 >> 6);
      }
      DAT_00c7a2 = ~v_mon_tcu_tq_inc;
      if (DAT_00c7a5 != (byte)~DAT_00c7a8) {
        v_mon_status = v_mon_status | 0x80;
        DAT_00fdfe = DAT_00fdfe & 0xf7ff;
      }
      uVar29 = v_mon_faults_cpl >> 0xf ^ 1;
      uVar24 = PSW & 0xffbf;
      PSW = uVar24 | uVar29 << 6;
      bVar22 = (byte)(v_can_flags >> 8);
      if ((bool)((bVar22 & 2) >> 1 ^ (byte)uVar29)) {
        v_mon_status = v_mon_status | 0x80;
        DAT_00fdfe = DAT_00fdfe & 0xf7ff;
      }
      if (DAT_00c799 != (byte)~DAT_00c7a3) {
        v_mon_status = v_mon_status | 0x80;
        DAT_00fdfe = DAT_00fdfe & 0xf7ff;
      }
      if (((v_tq_interv_flags & 0x400) == 0) || ((v_tq_interv_flags & 0x200) == 0)) {
        if (DAT_00c799 == 0) {
          v_mon_tcu_tq_inc = 0;
          DAT_00c7a2 = 0xff;
        }
        else {
          DAT_00c799 = DAT_00c799 - 1;
          DAT_00c7a3 = ~DAT_00c799;
        }
        if (DAT_00c7a4 != (byte)~DAT_00c7a7) {
          v_mon_status = v_mon_status | 0x80;
          DAT_00fdfe = DAT_00fdfe & 0xf7ff;
        }
        if (DAT_00c7a4 <= c_mon_tcu_err_thr) {
          DAT_00c7a4 = 0;
          DAT_00c7a7 = 0xff;
        }
      }
      else if ((v_can_flags & 0x200) == 0) {
        DAT_00c799 = c_mon_tcu_alive_max;
        DAT_00c7a3 = ~c_mon_tcu_alive_max;
        uVar29 = v_mon_faults_cpl2 & 1 ^ 1;
        PSW = uVar24 | uVar29 << 6;
        if ((bool)((bVar22 & 8) >> 3 ^ (byte)uVar29)) {
          v_mon_status = v_mon_status | 0x80;
          DAT_00fdfe = DAT_00fdfe & 0xf7ff;
        }
        if ((((((DAT_00fd30 & 0x1000) == 0) && ((v_can_flags & 0x800) == 0)) && (DAT_00c7a5 != 0))
            && (((DAT_00fd2e & 0x800) != 0 || ((DAT_00fd2e & 0x1000) != 0)))) &&
           ((((v_flt_active_50 & 0x80) == 0 && ((v_flt_active_50 & 0x10) == 0)) &&
            (((byte)unaff_r7 <= c_mon_ext_tq_ubatt_min || ((v_flt_active_50 & 4) == 0)))))) {
          puVar25 = (ushort *)mon_cnt_dec(0xc7a4,0xc7a7);
        }
        else {
          puVar25 = (ushort *)mon_cnt_inc(0xc7a4,0xc7a7,c_mon_tcu_step,c_mon_tcu_limit);
          if ((PSW & 0x40) != 0) {
            v_can_flags = v_can_flags | 0x200;
            v_mon_faults_cpl = v_mon_faults_cpl & 0x7fff;
          }
        }
      }
      else {
        v_mon_tcu_tq_inc = 0;
        DAT_00c7a2 = 0xff;
      }
    }
    DAT_00cf04 = DAT_00cf04 << 1;
    return puVar25;
  case 0x2c:
    puVar11 = (undefined1 *)(*(short *)(DAT_00fcfe - 2) - *(short *)(DAT_00fcfe - 4));
    if ((undefined1 *)&DAT_070016 <= puVar11) {
      v_tooth_period = puVar11;
    }
    uVar28 = (ushort)v_coil_dwell._1_1_;
    uVar29 = (short)v_coil_dwell * 0x100;
    if ((0x48 < uVar28) && ((0x49 < uVar28 || (0x3dff < uVar29)))) {
      uVar28 = 0x49;
      uVar29 = 0x3e00;
    }
    in_r4 = (ushort *)(ushort *)(CONCAT22(uVar28,uVar29) / ZEXT24(v_tooth_period));
    if ((PSW & 4) == 0) goto code_r0x0a0ea8;
LAB_0a0eae:
    in_r4 = (ushort *)0x1e00;
    goto LAB_0a0eb2;
  case 0x2d:
  case 0x2e:
    goto switchD_0a0736_caseD_18;
  case 0x2f:
    goto switchD_0a0736_caseD_19;
  case 0x30:
    if ((DAT_00fd88 & 0x800) == 0) {
      P2 = P2 | 0x20;
      DAT_00fd88 = DAT_00fd88 | 0x8000;
      if (v_coil_on_bits == 0) {
        T2 = 0x2e;
        T2CON = 0xdc;
        DAT_00f718 = T1;
      }
      v_coil_on_bits = v_coil_on_bits | 8;
    }
    uVar28 = (short)((uint)v_ign_dwell_factor * ZEXT24(in_r4) >> 0x10) * 2;
    if (0x493e < uVar28) {
      uVar28 = 0x493e;
    }
    puVar25 = (ushort *)(uVar28 + (short)T8);
    uVar28 = (ushort)v_spark_q_wr;
    PSW = uVar24;
    CCM1 = uVar29;
    *(undefined2 *)(&v_spark_q_id + uVar28) = 6;
    *(ushort **)(&v_spark_q_time + uVar28) = puVar25;
    goto LAB_0a113a;
  case 0x31:
    uRam00ff3a = uRam00ff3a & 0xfffe | uRam00ff3a & 1 & (DAT_00fd04 & 2) >> 1;
    PSW = uVar24;
    CCM1 = uVar29;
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
  case 0x32:
    goto switchD_0a0736_caseD_1c;
  case 0x33:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x34:
    puVar11 = (undefined1 *)(*(short *)(DAT_00fcfe - 2) - *(short *)(DAT_00fcfe - 4));
    if ((undefined1 *)&DAT_070016 <= puVar11) {
      v_tooth_period = puVar11;
    }
    uVar29 = v_coil_burn_time;
    if ((v_pwr_flags & 0x40) != 0) {
      T3CON = T3CON & 0xffbf;
      puVar25 = v_t1_ovf;
      if ((short)T1 < 0) {
        if ((-1 - (short)T1 < 0) && (__atomic(2), (T1IC & 0x80) == 0)) {
          puVar25 = (ushort *)((short)v_t1_ovf + -1);
        }
      }
      else {
        __atomic(2);
        if ((T1IC & 0x80) != 0) {
          puVar25 = (ushort *)((short)v_t1_ovf + 1);
        }
      }
      uVar29 = (short)T1 - (short)DAT_00f70c;
      uVar28 = (short)puVar25 + (-(ushort)(T1 < DAT_00f70c) - (short)DAT_00f70e);
      if ((uVar28 < DAT_00f710 || uVar28 == DAT_00f710 && uVar29 < T3) ||
         ((uVar28 - DAT_00f710 == (ushort)(uVar29 < T3) && (uVar29 - T3 < 0x38)))) {
        v_pwr_flags = v_pwr_flags & 0xfbff;
        uVar28 = 0x8000;
      }
      else {
        uVar28 = ((v_pwr_flags & 0x400) >> 10 ^ 1) << 0xf;
        v_pwr_flags = v_pwr_flags | 0x400;
      }
      if ((DAT_00f710 == 0) && ((T3 & 0x8000) == 0)) {
        uVar28 = uVar28 | T3;
      }
      else {
        uVar28 = uVar28 | 0x7fff;
      }
      uVar29 = uVar28;
      if ((v_pwr_flags & 8) == 0) {
        uVar29 = v_coil_burn_time;
        DAT_00f6f8 = uVar28;
      }
    }
    v_coil_burn_time = uVar29;
    sVar23 = T0;
    if (T0 == 0) {
      sVar23 = 0x78;
    }
    sVar23 = sVar23 - (short)CC5;
    if (sVar23 == 0) {
      in_r4 = (ushort *)((short)in_r4 << 8);
      puVar11 = v_tooth_period + (short)(ZEXT24(in_r4) * ZEXT24(v_tooth_period) >> 0x10);
    }
    else {
      if (sVar23 < 0) {
        sVar23 = sVar23 + 0x78;
      }
      if (sVar23 == 1) {
        in_r4 = (ushort *)((short)in_r4 << 8);
        puVar11 = (undefined1 *)(ZEXT24(in_r4) * ZEXT24(v_tooth_period) >> 0x10);
      }
      else {
        puVar11 = (undefined1 *)0x0;
      }
    }
    CC5 = (ushort *)(puVar11 + (short)CC15);
    if ((DAT_00fd88 & 0x800) == 0) {
      uVar29 = CCM1 & 0xf02f;
    }
    else {
      uVar29 = CCM1 & 0xf01f;
    }
    CCM1 = uVar29 | 0xf0;
    if ((CC5 == T1) || ((short)CC5 - (short)T1 < 0)) {
      CC5IC = CC5IC | 0x80;
    }
    DAT_00cd2d = 10;
    PSW = uVar24;
    return in_r4;
  case 0x35:
    DAT_00fef0 = psVar6[-3];
    if (-1 < psVar6[-3]) {
      PSW = uVar24;
      CCM1 = uVar29;
      return param_1;
    }
    if (((ushort)param_1 & 0x100) == 0) {
      PSW = uVar24;
      CCM1 = uVar29;
      return (ushort *)&c_variant_id_hi;
    }
    PSW = uVar24;
    CCM1 = uVar29;
    return (ushort *)&c_variant_id_lo;
  case 0x36:
    P2 = P2 & 0xffdf;
    bVar22 = v_coil_on_bits & 0xf7;
    v_coil_on_bits = v_coil_on_bits & 0xf7;
    if (bVar22 == 0) {
      T2CON = 0;
    }
    v_pwr_flags = v_pwr_flags & 0xff7f;
    PSW = uVar24;
    CCM1 = uVar29;
    if ((DAT_00fd88 & 0x8000) != 0) {
      DAT_00fd88 = DAT_00fd88 & 0x7fff;
      uVar28 = (ushort)v_spark_q_rd;
      sVar23 = *(short *)(&v_spark_q_id + uVar28);
      uVar24 = uVar28;
      while (sVar23 != 6) {
        uVar24 = uVar24 + 2 & 7;
        uVar32 = *(undefined2 *)(&v_spark_q_time + uVar24);
        *(undefined2 *)(&v_spark_q_time + uVar24) = *(undefined2 *)(&v_spark_q_time + uVar28);
        *(undefined2 *)(&v_spark_q_time + uVar28) = uVar32;
        in_r4 = *(ushort **)(&v_spark_q_id + uVar28);
        sVar23 = *(short *)(&v_spark_q_id + uVar24);
        *(ushort **)(&v_spark_q_id + uVar24) = in_r4;
        *(short *)(&v_spark_q_id + uVar28) = sVar23;
      }
      *(ushort **)(&v_spark_q_time + uVar28) = T8;
      SSCEIC = SSCEIC | 0x80;
    }
    if (((DAT_00fd88 & 0x800) == 0) && ((v_pwr_flags & 0x200) != 0)) {
      DAT_00cd38 = 0;
      in_r4 = T1;
      uVar24 = PSW;
      uVar29 = CCM1;
switchD_0a0736_caseD_22:
      CCM1 = uVar29;
      PSW = uVar24;
      P2 = P2 & 0xffdf;
      DAT_00fd88 = DAT_00fd88 & 0x7fff;
      bVar22 = v_coil_on_bits & 0xf7;
      v_coil_on_bits = v_coil_on_bits & 0xf7;
      if (bVar22 == 0) {
        T2CON = 0;
      }
      uVar24 = PSW;
      uVar29 = CCM1;
      if ((((v_pwr_flags & 0x200) != 0) &&
          (DAT_00cd38 = DAT_00cd38 + 1, DAT_00cd38 <= (byte)USHORT_09370e)) &&
         ((ushort)((short)T1 - (short)in_r4) < 0x2bf2)) {
        if ((v_pwr_flags & 8) == 0) {
          bVar22 = -('>' - (char)T0);
          if ((char)bVar22 < '\0') {
            bVar22 = bVar22 + 0x78;
          }
        }
        else {
          bVar22 = -('\x02' - (char)T0);
          if ((char)bVar22 < '\0') {
            bVar22 = bVar22 + 0x78;
          }
        }
        if (bVar22 < (byte)(prog_crk_cfg._1_1_ + 0x2dU)) {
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
    else {
      uVar24 = PSW;
      uVar29 = CCM1;
      if ((DAT_00fd88 & 0x800) == 0) {
        T3 = 0;
        DAT_00f710 = 0;
        v_pwr_flags = v_pwr_flags | 0x80;
        DAT_00f70e = v_t1_ovf;
        if ((short)T1 < 0) {
          if ((-1 - (short)T1 < 0) && (__atomic(2), (T1IC & 0x80) == 0)) {
            DAT_00f70e = (ushort *)((short)v_t1_ovf + -1);
          }
        }
        else {
          __atomic(2);
          if ((T1IC & 0x80) != 0) {
            DAT_00f70e = (ushort *)((short)v_t1_ovf + 1);
          }
        }
        DAT_00f70c = T1;
        __atomic(1);
        T3CON = T3CON & 0xffab | 0xff;
      }
LAB_0a1406:
      CCM1 = uVar29;
      PSW = uVar24;
      uVar24 = PSW;
      uVar29 = CCM1;
    }
switchD_0a0736_caseD_24:
    CCM1 = uVar29;
    PSW = uVar24;
    uVar28 = (v_pwr_flags & 8) >> 3 ^ (v_pwr_flags & 0x100) >> 8;
    v_pwr_flags = v_pwr_flags & 0xfff7 | uVar28 << 3;
    DAT_00fd88 = DAT_00fd88 & 0xf7ff;
    uVar24 = PSW;
    uVar29 = CCM1;
    if (uVar28 == 0) {
      CC5 = (ushort *)((short)&DAT_07003d + 1);
    }
    else {
      CC5 = (ushort *)&DAT_070002;
    }
switchD_0a0736_caseD_65:
    CCM1 = uVar29;
    PSW = uVar24;
    DAT_00cd2d = 0;
    CCM1 = CCM1 & 0xff9f | 0xf0;
    return in_r4;
  case 0x37:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x38:
    goto switchD_0a0736_caseD_22;
  case 0x39:
    CC7 = in_r3;
    goto LAB_0a080a;
  case 0x3a:
    goto switchD_0a0736_caseD_24;
  case 0x3b:
    v_evap_state = 0;
    v_evap_substate = 0;
    DAT_00d022 = 0;
    DAT_00d036 = 0;
    PSW = uVar24;
    CCM1 = uVar29;
    puVar25 = (ushort *)obd_fault_heal(0x32);
    DAT_00fda4 = DAT_00fda4 & 0xfffb | ((v_flt_status_tmp & 2) >> 1) << 2;
    return puVar25;
  case 0x3c:
    if (((v_pwr_flags & 0x200) != 0) && ((ushort)((short)T1 - (short)in_r4) < 0x2bf2)) {
      if ((v_pwr_flags & 8) == 0) {
        bVar22 = -('>' - (char)T0);
        if ((char)bVar22 < '\0') {
          bVar22 = bVar22 + 0x78;
        }
      }
      else {
        bVar22 = -('\x02' - (char)T0);
        if ((char)bVar22 < '\0') {
          bVar22 = bVar22 + 0x78;
        }
      }
      if (bVar22 < (byte)(prog_crk_cfg._1_1_ + 0x2dU)) {
        if (v_coil_on_bits == 0) {
          T2 = 0x2e;
          T2CON = 0xdc;
          DAT_00f718 = T1;
        }
        CC5 = (ushort *)((short)CC5 + v_coil_dwell_cold);
        CCM1 = CCM1 & 0xf02f | 0xf0;
        if ((CC5 != T1) && (-1 < (short)CC5 - (short)T1)) {
          DAT_00cd2d = 0xc;
          v_coil_on_bits = v_coil_on_bits | 8;
          DAT_00fd88 = DAT_00fd88 | 0x8000;
          PSW = uVar24;
          P2 = P2 | 0x20;
          return in_r4;
        }
        DAT_00cd2d = 0xc;
        v_coil_on_bits = v_coil_on_bits | 8;
        DAT_00fd88 = DAT_00fd88 | 0x8000;
        PSW = uVar24;
        CC5IC = CC5IC | 0x80;
        P2 = P2 | 0x20;
        return in_r4;
      }
    }
    P2 = P2 & 0xffdf;
    goto switchD_0a0736_caseD_24;
  case 0x3d:
    goto switchD_0a0736_caseD_27;
  case 0x3e:
    puVar11 = (undefined1 *)(*(short *)(DAT_00fcfe - 2) - *(short *)(DAT_00fcfe - 4));
    if ((undefined1 *)&DAT_070016 <= puVar11) {
      v_tooth_period = puVar11;
    }
    uVar28 = (ushort)v_coil_dwell._1_1_;
    uVar29 = (short)v_coil_dwell * 0x100;
    if ((0x48 < uVar28) && ((0x49 < uVar28 || (0x3dff < uVar29)))) {
      uVar28 = 0x49;
      uVar29 = 0x3e00;
    }
    uVar29 = (ushort)(CONCAT22(uVar28,uVar29) / ZEXT24(v_tooth_period));
    if (((PSW & 4) != 0) || (0x1dff < uVar29)) {
      uVar29 = 0x1e00;
    }
    if ((v_pwr_flags & 8) == 0) {
      puVar25 = CC5 + -0x1f;
    }
    else {
      puVar25 = CC5 + -1;
    }
    if ((short)puVar25 < 0) {
      puVar25 = puVar25 + 0x3c;
    }
    uVar28 = (ushort)bRam070d2f * 0x10 + 0x2000;
    bVar22 = (byte)(uVar28 - uVar29 >> 8);
    if (uVar28 < uVar29) {
      bVar22 = 0;
    }
    if ((byte)puVar25 < bVar22) {
      uVar29 = (short)CC5 + 1;
      if ((short)&DAT_070077 + 1U < uVar29) {
        uVar29 = (short)CC5 - 0x77;
      }
      CCM1 = CCM1 & 0xf09f | 0xf0;
      puVar25 = (ushort *)-((short)CC5 - T0);
      if ((short)puVar25 < 0) {
        puVar25 = puVar25 + 0x3c;
      }
      if (puVar25 != (ushort *)0x0) {
        CC5 = (ushort *)uVar29;
        PSW = uVar24;
        CC5IC = CC5IC | 0x80;
        return puVar25;
      }
      CC5 = (ushort *)uVar29;
      PSW = uVar24;
      return (ushort *)0x0;
    }
    goto switchD_0a0736_caseD_18;
  case 0x3f:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x40:
    PSW = uVar24;
    CCM1 = uVar29;
    P2 = P2 & 0xffdf;
    return in_r4;
  case 0x41:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x42:
    if (bVar19 != v_ign_state) {
      CC4IC = CC4IC | 0x80;
    }
    if ((v_pwr_flags & 0x100) != 0) {
      if (bVar19 != DAT_00cd2c) {
        PSW = uVar24;
        CCM1 = uVar29;
        CC7IC = CC7IC | 0x80;
        return in_r4;
      }
      PSW = uVar24;
      CCM1 = uVar29;
      return in_r4;
    }
    PSW = uVar24;
    CCM1 = uVar29;
    return in_r4;
  case 0x43:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x44:
    if (bVar19 != DAT_00cd2b) {
      CC6IC = CC6IC | 0x80;
    }
    if ((v_pwr_flags & 0x100) != 0) {
      if (bVar19 != DAT_00cd2d) {
        PSW = uVar24;
        CCM1 = uVar29;
        CC5IC = CC5IC | 0x80;
        return in_r4;
      }
      PSW = uVar24;
      CCM1 = uVar29;
      return in_r4;
    }
    PSW = uVar24;
    CCM1 = uVar29;
    return in_r4;
  case 0x45:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x46:
    if (bVar19 != DAT_00cd2c) {
      CC7IC = CC7IC | 0x80;
    }
    if ((v_pwr_flags & 0x100) != 0) {
      if (bVar19 != v_ign_state) {
        PSW = uVar24;
        CCM1 = uVar29;
        CC4IC = CC4IC | 0x80;
        return in_r4;
      }
      PSW = uVar24;
      CCM1 = uVar29;
      return in_r4;
    }
    PSW = uVar24;
    CCM1 = uVar29;
    return in_r4;
  case 0x47:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x48:
    if (bVar19 != DAT_00cd2d) {
      CC5IC = CC5IC | 0x80;
    }
    if (((v_pwr_flags & 0x100) != 0) && (bVar19 != DAT_00cd2b)) {
      CC6IC = CC6IC | 0x80;
    }
    PSW = uVar24;
    CCM1 = uVar29;
    return in_r4;
  case 0x49:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x4a:
  case 0x50:
    goto switchD_0a0736_caseD_34;
  case 0x4b:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x4c:
  case 0x4e:
    goto switchD_0a0736_caseD_36;
  case 0x4d:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x4f:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x51:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x52:
    if ((DAT_00fd88 & 0x1000) != 0) {
      P2 = P2 & 0xffef;
      DAT_00fd88 = DAT_00fd88 & 0xefff;
      v_ign_state = 10;
      CC4IC = CC4IC | 0x80;
      uVar29 = uVar29 | 0xf;
    }
    goto LAB_0a1636;
  case 0x53:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x54:
    if ((DAT_00fd88 & 0x2000) == 0) goto LAB_0a1636;
    P2 = P2 & 0xffbf;
    DAT_00fd88 = DAT_00fd88 & 0xdfff;
    bVar27 = 10;
code_r0x0a1604:
    DAT_00cd2b = bVar27;
    CC6IC = CC6IC | 0x80;
    goto LAB_0a1636;
  case 0x55:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x56:
    if ((DAT_00fd88 & 0x4000) != 0) {
      P2 = P2 & 0xff7f;
      DAT_00fd88 = DAT_00fd88 & 0xbfff;
      DAT_00cd2c = 10;
      CC7IC = CC7IC | 0x80;
      uVar29 = CCM1 & 0xff;
    }
    goto LAB_0a1636;
  case 0x57:
    goto switchD_0a0736_caseD_41;
  case 0x58:
    if ((DAT_00fd88 & 0x8000) != 0) {
      P2 = P2 & 0xffdf;
      DAT_00fd88 = DAT_00fd88 & 0x7fff;
      DAT_00cd2d = 10;
      CC5IC = CC5IC | 0x80;
      uVar29 = uVar29 | 0xf0;
    }
LAB_0a1636:
    CCM1 = uVar29;
    SSCEIC = SSCEIC & 0xff7f;
    uVar29 = v_spark_q_rd + 2 & 7;
    v_spark_q_rd = (byte)uVar29;
    if (v_spark_q_rd != v_spark_q_wr) {
      CC27 = *(ushort **)(uVar29 - 0x904);
      CCM6 = CCM6 & 0xfff | 0xe000;
      if ((CC27 == T8) || ((short)CC27 - (short)T8 < 0)) {
        SSCEIC = SSCEIC | 0x80;
      }
    }
    PSW = uVar24;
    return in_r4;
  case 0x59:
    PSW = uVar24;
    CCM1 = uVar29;
    return (ushort *)0x7fff;
  case 0x5a:
    psVar6[-4] = 0xf304;
    DAT_00a000 = psVar6 + -4;
    SSCTB = DAT_070d78;
    v_ext_latch = v_ext_latch & 0xffdf;
    S0BG = 0x17;
    PSW = uVar24;
    CCM1 = uVar29;
    T6IC = T6IC | 0xc0;
    SSCEIC = (SSCEIC | 0xc0) & 0xffbf | 0xc0;
    SSCCON = SSCCON & 0x20e8 | 0xc67f;
    P3 = P3 & 0xdfff | 0x2000;
    DP3 = DP3 | 0x2000;
    return in_r4;
  case 0x5b:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x5c:
    if ((v_mon_status & 0x2000) == 0) {
      DAT_00a000 = (short *)&c_ign_postcut_passes;
      DAT_000307 = 0xf304;
      DAT_00cf14 = (char)((DAT_00f9ba & 0x3ff) >> 2);
      DAT_00fce2 = 0xcd7d;
      DAT_00fce4 = 0xcd86;
      v_ext_latch = v_ext_latch & 0xffbf;
      v_mon_status = v_mon_status | 0x200;
      S0BG = 0x2f;
      PECC0 = 0x309;
      PECC1 = 0x509;
      PSW = uVar24;
      CCM1 = uVar29;
      SSCTIC = 0xf9;
      SSCRIC = 0x78;
      SSCEIC = (SSCEIC | 0xc0) & 0xffbf | 0xc0;
      SSCCON = SSCCON & 0x20b8 | 0x9f7f;
      P3 = P3 | 0x100;
      DP3 = DP3 & 0xddff | 0x100;
      return in_r4;
    }
    SSCTB = 0xff;
    S0BG = 0x2f;
    PSW = uVar24;
    CCM1 = uVar29;
    SSCTIC = SSCTIC | 0xc0;
    SSCEIC = (SSCEIC | 0xc0) & 0xffbf | 0xc0;
    SSCCON = SSCCON & 0x20b8 | 0xdf7f;
    return in_r4;
  case 0x5d:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x5e:
    psVar6[-4] = 0xf304;
    DAT_00a000 = psVar6 + -4;
    SSCTB = DAT_070d9d;
    v_ext_latch = v_ext_latch & 0xfff7;
    S0BG = 0x17;
    PSW = uVar24;
    CCM1 = uVar29;
    T6IC = T6IC | 0xc0;
    SSCEIC = (SSCEIC | 0xc0) & 0xffbf | 0xc0;
    SSCCON = SSCCON & 0x20f8 | 0xc67f;
    P3 = P3 & 0xdfff | 0x2000;
    DP3 = DP3 | 0x2000;
    return (ushort *)0xcd8f;
  case 0x5f:
    PSW = uVar24;
    CCM1 = uVar29;
    iVar35 = lib_sub_sat_s32(in_MDL >> 8 | param_4 << 8,param_4 >> 8);
    puVar36 = (ushort *)(iVar35 >> 6);
    v_mon_tq_permitted = (ushort *)puVar36;
    puVar25 = v_mon_tq_permitted;
    if ((int)puVar36 < 1) {
      v_mon_tq_permitted = (ushort *)0x0;
    }
    else if ((short)(ushort)(v_mon_tq_permitted != (ushort *)0xffff) <=
             (short)((uint)puVar36 >> 0x10)) {
      v_mon_tq_permitted = (ushort *)0xffff;
    }
    DAT_00e5f2 = ~(ushort)v_mon_tq_permitted;
    v_mon_perm_tq_b = (byte)unaff_r9;
    DAT_00cba0 = ~(byte)unaff_r9;
    v_mon_perm_hold = 0;
    DAT_00cb9f = 0xff;
    v_mon_flow_cnt3 = v_mon_flow_cnt3 * '\x02';
    return puVar25;
  case 0x60:
    DP3 = DP3 | 0x2000;
    S0BG = 0x17;
    SSCCON = SSCCON & 0x20f8 | 0xc67f;
    SSCEIC = (SSCEIC | 0xc0) & 0xffbf | 0xc0;
    P3 = P3 & 0xdfff | 0x2000;
    v_ext_latch = v_ext_latch & 0xffef;
    DAT_00a000 = psVar6 + -4;
    psVar6[-4] = 0xf304;
  case 0xf4:
    T6IC = T6IC | 0xc0;
    SSCTB = DAT_070db9;
    PSW = uVar24;
    CCM1 = uVar29;
    return (ushort *)0xcdab;
  case 0x61:
    DAT_00c74a = (char)in_r1;
    PSW = uVar24;
    CCM1 = uVar29;
    if ((((DAT_00fd2c & 0x10) == 0) && ((DAT_00fd2c & 1) == 0)) &&
       (((DAT_00fd2a & 0x100) == 0 && (((DAT_00fd2c & 2) == 0 && ((DAT_00fd2a & 0x4000) == 0)))))) {
      DAT_00fd2a = DAT_00fd2a | 0x4000;
      psVar6[-3] = DAT_00f656 * 10;
      uVar28 = DAT_00d0fc;
      if (DAT_00d0fc <= (ushort)(DAT_00f656 * 10)) {
        uVar28 = psVar6[-3];
      }
      DAT_00d0fa = lib_sub_sat_u16(c_ac_wot_time,uVar28);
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
          (bVar22 = lib_split1d_u8(0x31eb,0x1d), bVar22 < v_pedal_pos)))))) &&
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
        psVar6[-2] = DAT_00f656 * 10;
        uVar24 = DAT_00d0fa;
        if (DAT_00d0fa <= (ushort)(DAT_00f656 * 10)) {
          uVar24 = psVar6[-2];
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
        uVar29 = DAT_00fd2c & 0x20;
        DAT_00fd2c = uVar24;
        if ((uVar29 != 0) &&
           ((bVar22 = lib_split1d_u8((short)&DAT_0731db,0x1d), v_pedal_pos < bVar22 ||
            (c_ac_pullaway_end_kmh < v_vehicle_speed)))) {
          DAT_00fd2c = DAT_00fd2c & 0xffdf;
        }
      }
      else {
        DAT_00d100 = DAT_00d100 + -1;
      }
      if (((((DAT_00fd2a & 0x8000) != 0) && (v_vehicle_speed < c_ac_pullaway_end_kmh)) &&
          (bVar22 = lib_split1d_u8((short)&DAT_0731db,0x1d), v_pedal_pos < bVar22)) &&
         ((DAT_00c74c == '\0' && (DAT_00c74b == '\0')))) {
        DAT_00c74b = c_ac_pullaway_hold;
      }
      bVar22 = lib_split1d_u8((short)&DAT_0731db,0x1d);
      if (((v_pedal_pos < bVar22) || (c_ac_pullaway_end_kmh < v_vehicle_speed)) &&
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
        uVar29 = v_ac_flags & 0x40;
        v_ac_flags = uVar24;
        if (uVar29 == 0) {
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
    uVar37 = lib_bitset_u32(0,0,7);
    uVar24 = PSW;
    uVar29 = CCM1;
    if (((ushort)uVar37 & DAT_00d34a) == 0 && ((ushort)((uint)uVar37 >> 0x10) & DAT_00d34c) == 0) {
      puVar25 = (ushort *)0x0;
    }
    else {
switchD_0a0736_caseD_19:
      CCM1 = uVar29;
      PSW = uVar24;
      DAT_00d0f8 = (ushort)((uint)uVar37 >> 0x10);
      DAT_00d0f6 = (ushort)uVar37;
      if ((bRam0917eb & v_eng_flags) == 0) {
        DAT_00d0cd = 0;
        DAT_00d0ce = 3;
        puVar25 = (ushort *)diag_devctl_abort_e3(0);
        uVar37 = CONCAT22(DAT_00d0f8,DAT_00d0f6);
      }
      else {
        uVar37 = lib_bitset_u32(0,0,7);
        DAT_00d0f8 = (ushort)((uint)uVar37 >> 0x10);
        DAT_00d0f6 = (ushort)uVar37;
        if ((DAT_00d0f6 & DAT_00d34e) == 0 && (DAT_00d0f8 & DAT_00d350) == 0) {
          puVar25 = (ushort *)ac_relay_set(0);
          uVar37 = CONCAT22(DAT_00d0f8,DAT_00d0f6);
        }
        else {
          puVar25 = (ushort *)ac_relay_set(1);
          uVar37 = CONCAT22(DAT_00d0f8,DAT_00d0f6);
        }
      }
    }
    DAT_00d0f8 = (ushort)((uint)uVar37 >> 0x10);
    DAT_00d0f6 = (ushort)uVar37;
    DAT_00fd2a = DAT_00fd2a & 0xdfff | ((v_pwr_flags & 0x800) >> 0xb) << 0xd;
    DAT_00c746 = (undefined1)DAT_00f5fa;
    DAT_00c747 = (undefined1)DAT_00f5fc;
    DAT_00c748 = (undefined1)DAT_00f5fe;
    return puVar25;
  case 0x62:
    psVar6[-4] = 0xf304;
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
      psVar6[-4] = psVar6[-4];
      SSCTB = *(undefined1 *)((uint3)((ushort)in_r3 & 0x3fff) + 0x70000);
      v_ext_latch = v_ext_latch & 0xffdf;
    }
    DAT_00a000 = psVar6 + -4;
    PSW = uVar24;
    CCM1 = uVar29;
    return in_r4;
  case 99:
    PSW = uVar24;
    CCM1 = uVar29;
    return in_r4;
  case 100:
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
      puVar12 = (undefined1 *)(v_spi_dev_mask - 2);
      PSW = uVar24;
      CCM1 = uVar29;
      *(undefined2 *)(v_spi_dev_mask - 2) = 0xf304;
      DAT_00a000 = (short *)puVar12;
      DAT_00fd92 = DAT_00fd92 & 0xefff;
      T6IC = T6IC & 0xff3f | 0xc0;
      return in_r4;
    }
    SSCRIC = 0x69;
    v_mon_status = v_mon_status & 0xfdff;
    __atomic(1);
    SSCEIC = SSCEIC | 0xc0;
  case 0xf6:
    SSCCON = SSCCON & 0x7fff | 0xc000;
    SSCEIC = SSCEIC & 0xffbf | 0xc0;
    SSCTIC = SSCTIC | 0xc0;
    CCM1 = uVar29;
    PSW = uVar24;
    SSCTB = 0xff;
    return in_r4;
  case 0x65:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x66:
    v_ext_latch = v_ext_latch | 8;
    DAT_00a000 = psVar6 + -4;
    psVar6[-4] = 0xf304;
    uVar32 = psVar6[-4];
    PSW = uVar24;
    CCM1 = uVar29;
    *(char *)((uint3)((ushort)in_r4 & 0x3fff) + 0x70000) = SSCRB;
    if (unaff_r6 == (ushort *)&DAT_070001) {
      DAT_00fd92 = DAT_00fd92 & 0xcfff;
      v_spi_req = v_spi_req & 0xdfff;
      T6IC = T6IC & 0xff3f | 0xc0;
      return in_r4;
    }
    psVar6[-4] = uVar32;
    DAT_00a000 = psVar6 + -4;
    SSCTB = *(undefined1 *)((uint3)((short)in_r3 + 1U & 0x3fff) + 0x70000);
    v_ext_latch = v_ext_latch & 0xfff7;
    return (ushort *)((short)in_r4 + 1);
  case 0x67:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x68:
    v_ext_latch = v_ext_latch | 0x10;
    DAT_00a000 = psVar6 + -4;
    psVar6[-4] = 0xf304;
    uVar32 = psVar6[-4];
    PSW = uVar24;
    CCM1 = uVar29;
    *(char *)((uint3)((ushort)in_r4 & 0x3fff) + 0x70000) = SSCRB;
    if (unaff_r6 == (ushort *)&DAT_070001) {
      DAT_00fd92 = DAT_00fd92 & 0xefff;
      v_sys_flags = v_sys_flags & 0xfffb;
      v_spi_req = v_spi_req & 0xefff;
      T6IC = T6IC & 0xff3f | 0xc0;
      return in_r4;
    }
    psVar6[-4] = uVar32;
    DAT_00a000 = psVar6 + -4;
    SSCTB = *(undefined1 *)((uint3)((short)in_r3 + 1U & 0x3fff) + 0x70000);
    v_ext_latch = v_ext_latch & 0xffef;
    return (ushort *)((short)in_r4 + 1);
  case 0x69:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x6a:
    v_ext_latch = v_ext_latch | 0x20;
    DAT_00a000 = psVar6 + -4;
    psVar6[-4] = 0xf304;
    v_spi_req = v_spi_req & 0x7fff | 0x80;
    DAT_00fd92 = DAT_00fd92 & 0xefff;
    T6IC = T6IC & 0xff3f | 0xc0;
    goto LAB_0a1ab8;
  case 0x6b:
    uVar24 = (ushort)unaff_r9 & 0xfffe | (v_mon_faults_c & 0x400) >> 10;
    bVar22 = (byte)(v_mon_faults_c >> 8);
    if ((bool)((bVar22 & 4) >> 2 ^ ((byte)(v_mon_faults_cpl >> 8) & 8) >> 3 ^ 1)) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
    if (v_mon_pedal != (byte)~DAT_00c1ec) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
    uVar28 = (v_mon_faults_cpl & 0x400) >> 10 ^ 1;
    PSW = PSW & 0xfbf | 0x9000 | uVar28 << 6;
    if ((bool)((bVar22 & 2) >> 1 ^ (byte)uVar28)) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
    CCM1 = uVar29;
    if ((v_mon_enable & 0x10) == 0) goto LAB_0a57c8;
    uVar32 = lib_sub_sat_u16(DAT_00f9bc & 0x3ff,c_mon_app1_offset);
    puVar25 = (ushort *)lib_mul_u16_u8_shr8(uVar32,c_mon_app1_gain);
    if ((ushort *)((short)&c_cam_in_mon_win_lo + 1) < puVar25) {
      puVar25 = (ushort *)&c_ign_blend_in_lo;
    }
    bVar22 = (byte)puVar25;
    v_mon_app1 = bVar22;
    uVar32 = lib_sub_sat_u16(DAT_00f9ba & 0x3ff,c_mon_app2_offset);
    in_r4 = (ushort *)lib_mul_u16_u8_shr7_sat(uVar32,c_mon_app2_gain);
    puVar31 = in_r4;
    if ((ushort *)((short)&c_cam_in_mon_win_lo + 1) < in_r4) {
      puVar31 = (ushort *)&c_ign_blend_in_lo;
    }
    bVar27 = (byte)puVar31;
    v_mon_app2 = bVar27;
    if (c_mon_pedal_rpm_min <= v_mon_rpm) {
      if ((((DAT_00fda4 & 0x400) != 0) ||
          (bVar19 = (byte)(DAT_00fda4 >> 8), (bool)((bVar19 & 2) >> 1 | (bVar19 & 8) >> 3))) ||
         (bVar19 = (byte)(v_mon_enable >> 8), (bool)((bVar19 & 2) >> 1 | (bVar19 & 4) >> 2))) {
        uVar24 = 1;
      }
      else {
        if (puVar25 < puVar31) {
          lib_axis_set_a_u8((short)&ax_mon_pedal_tol,0x1c,puVar25);
        }
        else {
          lib_axis_set_a_u8((short)&ax_mon_pedal_tol,0x1c,puVar31);
        }
        uVar32 = lib_absdiff_u8(puVar25,puVar31);
        psVar6[-4] = uVar32;
        bVar19 = lib_split1d_u8(0x28e7,0x1f);
        if (bVar19 < (byte)psVar6[-4]) {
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
        bVar19 = (byte)(DAT_00fda4 >> 8);
        bVar5 = (byte)(v_mon_enable >> 8);
        if ((bool)((bVar19 & 8) >> 3 | (bVar5 & 4) >> 2)) {
          if ((bool)((bVar19 & 2 | bVar5 & 2) >> 1)) goto LAB_0a575c;
        }
        else if (((bool)((bVar19 & 2 | bVar5 & 2) >> 1)) || (puVar31 <= puVar25)) {
          if (c_mon_pedal_limp_max <= bVar27) {
            puVar31 = (ushort *)(ushort)c_mon_pedal_limp_max;
          }
          puVar25 = (ushort *)((ushort)puVar31 & 0xff);
          goto LAB_0a578e;
        }
        if (c_mon_pedal_limp_max <= bVar22) {
          bVar22 = c_mon_pedal_limp_max;
        }
        puVar25 = (ushort *)(ushort)bVar22;
      }
      else {
LAB_0a575c:
        puVar25 = (ushort *)0x0;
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
    v_mon_pedal = (byte)puVar25;
    DAT_00c1ec = ~v_mon_pedal;
LAB_0a57c8:
    v_mon_flow_cnt1 = v_mon_flow_cnt1 << 1;
    return in_r4;
  case 0x6c:
    v_spi_req = v_spi_req | 0x40;
    v_wdm_spi_err = (byte)(SSCCON >> 8) & 0xf;
    DAT_00e7e5 = v_wdm_spi_err + 0x6d;
    goto LAB_0a1ab8;
  case 0x6d:
    DAT_00fd00 = DAT_00fd00 | 0x8000;
    PSW = uVar24;
    CCM1 = uVar29;
    goto LAB_0a7012;
  case 0x6e:
    v_ext_latch = v_ext_latch | 8;
    DAT_00a000 = psVar6 + -4;
    psVar6[-4] = 0xf304;
    v_spi_req = v_spi_req & 0xdfff | 0x20;
    T6IC = T6IC & 0xff3f | 0xc0;
    DAT_00fd92 = DAT_00fd92 & 0xcfff;
    goto LAB_0a1ab8;
  case 0x6f:
    if ((v_ccp_res_unlocked & 2) == 0) {
      DAT_00f9db = '3';
      PSW = uVar24;
      CCM1 = uVar29;
    }
    else {
      PSW = uVar24;
      CCM1 = uVar29;
      in_r4 = (ushort *)ccp_daq_list_index(DAT_00f9d2);
      uVar24 = (ushort)in_r4 & 0xff;
      if (uVar24 < 6) {
        (&v_ccp_daq_lists)[uVar24 << 3] = 0;
        uVar29 = uVar24 * 6;
        psVar6[1] = uVar29;
        in_r4 = (ushort *)
                ccp_odt_clear(*(undefined2 *)((uint3)uVar29 + 0x90880),
                              *(undefined1 *)((uint3)uVar29 + 0x90882),
                              *(undefined1 *)((uint3)uVar29 + 0x90883));
        v_ccp_daq_cfg = v_ccp_daq_cfg | 1 << uVar24;
        DAT_00f9dd = *(undefined1 *)((uint3)(ushort)psVar6[1] + 0x90882);
        DAT_00f9de = *(undefined1 *)((uint3)(ushort)psVar6[1] + 0x90883);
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
  case 0x70:
    v_ext_latch = v_ext_latch | 0x10;
    DAT_00a000 = psVar6 + -4;
    psVar6[-4] = 0xf304;
    v_spi_req = v_spi_req & 0xefff | 0x10;
    DAT_00fd92 = DAT_00fd92 & 0xefff;
    T6IC = T6IC & 0xff3f | 0xc0;
    v_sys_flags = v_sys_flags & 0xfffb;
LAB_0a1ab8:
    __atomic(1);
    SSCCON = SSCCON & 0xf0ff;
    PSW = uVar24;
    CCM1 = uVar29;
    return in_r4;
  case 0x71:
    v_mon_demand = 0;
    DAT_00cba1 = 0xff;
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    PSW = uVar24;
    CCM1 = uVar29;
    return in_r4;
  case 0x72:
    v_adc_inj_req = v_adc_inj_req | 0x2000;
    __atomic(3);
    if ((v_sys_flags & 0x4000) == 0) {
      v_sys_flags = v_sys_flags | 0x4000;
      ADEIC = ADEIC | 0x80;
    }
    DAT_00cd18 = 2;
    break;
  case 0x73:
    PSW = uVar24;
    CCM1 = uVar29;
    lib_axis_set_a_u16(param_3 + -0x4000);
    puVar25 = (ushort *)lib_split1d_u16(0x978,0x1e);
    if (puVar25 <= DAT_00cf90) {
      puVar25 = (ushort *)lib_sub_sat_u16(DAT_00cf90,c_misf_rb_tmr_dec);
    }
    puVar36 = (ushort *)CONCAT22(DAT_00cf94,puVar25);
    if (puVar25 == (ushort *)0x0) {
      v_mon_faults_b = v_mon_faults_b & 0xfffe;
    }
    else {
      v_mon_faults_b = v_mon_faults_b | 1;
    }
    DAT_00cf90 = puVar25;
    if (((v_mon_faults_b & 1) == 0) &&
       (((v_mon_flags_1 & 0x8000) == 0 || ((v_drv_flags2 & 0x1000) != 0)))) {
      v_mon_faults_a = v_mon_faults_a & 0x7fff;
      puVar36 = (ushort *)
                lib_pt1_hl32(_DAT_00cf92,DAT_00cf94,DAT_00cf8c,(ushort)c_misf_rb_out_k << 8);
      _DAT_00cf92 = SUB42(puVar36,0);
    }
    else {
      v_mon_faults_a = v_mon_faults_a | 0x8000;
    }
    DAT_00cf94 = (undefined2)((uint)puVar36 >> 0x10);
    v_misf_rough_blend = DAT_00cf94;
    return (ushort *)puVar36;
  case 0x74:
    DAT_00f692 = DAT_00f9a6;
    DAT_00cd19 = DAT_00cd1a;
    P2 = P2 & 0xfdff;
    DAT_00cd18 = 4;
    break;
  case 0x75:
    DAT_00d022 = 2;
    PSW = uVar24;
    CCM1 = uVar29;
    return in_r4;
  case 0x76:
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
  case 0x77:
    DAT_00f454 = 2;
    PSW = uVar24;
    CCM1 = uVar29;
    return in_r4;
  case 0x78:
    DAT_00f694 = DAT_00f9a6;
    DAT_00cd19 = DAT_00cd1b;
    P2 = P2 | 0x200;
    DAT_00cd18 = 8;
    break;
  case 0x79:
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
        PSW = uVar24;
        CCM1 = uVar29;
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
        PSW = uVar24;
        CCM1 = uVar29;
        return in_r4;
      }
    }
    PSW = uVar24;
    CCM1 = uVar29;
    return in_r4;
  case 0x7a:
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
  case 0x7b:
    goto switchD_0a0736_caseD_65;
  case 0x7c:
    v_nvm_flags = v_nvm_flags & 0xdfff;
    DAT_00cd18 = 0;
    break;
  case 0x7d:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x7e:
    v_adc_inj_req = v_adc_inj_req | 0x4000;
    __atomic(3);
    if ((v_sys_flags & 0x4000) == 0) {
      v_sys_flags = v_sys_flags | 0x4000;
      ADEIC = ADEIC | 0x80;
    }
    DAT_00cd1c = 2;
    goto LAB_0a1dc2;
  case 0x7f:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x80:
    DAT_00f696 = DAT_00f9a4;
    DAT_00cd1d = DAT_00cd1e;
    P2 = P2 & 0xfeff;
    DAT_00cd1c = 4;
    goto LAB_0a1dc2;
  case 0x81:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x82:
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
  case 0x83:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x84:
    DAT_00f698 = DAT_00f9a4;
    DAT_00cd1d = DAT_00cd1f;
    P2 = P2 | 0x100;
    DAT_00cd1c = 8;
    goto LAB_0a1dc2;
  case 0x85:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x86:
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
  case 0x87:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x88:
    v_nvm_flags = v_nvm_flags & 0xbfff;
    DAT_00cd1c = 0;
    goto LAB_0a1dc2;
  case 0x89:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x8a:
    uVar28 = 0x493e - v_o2h_front_pwm_out;
    if (uVar28 < v_o2h_rear_pwm_out) {
      v_crk_flags = v_crk_flags | 4;
      uVar34 = uVar28;
      uVar28 = v_o2h_rear_pwm_out;
    }
    else {
      v_crk_flags = v_crk_flags & 0xfffb;
      uVar34 = v_o2h_rear_pwm_out;
    }
    if ((ushort)((short)T1 - (short)CC8) < uVar34) {
      psVar6[-4] = 0xf304;
      v_ext_latch = v_ext_latch & 0xfbff | 0x100;
      psVar6[-4] = psVar6[-4];
    }
    else {
      __atomic(1);
      CC8IC = CC8IC & 0xff7f | 0x80;
      if ((v_crk_flags & 4) == 0) {
        psVar6[-4] = 0xf304;
        if (uVar28 >> 3 == 0) {
          v_ext_latch = v_ext_latch & 0xfeff | 0x400;
          psVar6[-4] = psVar6[-4];
        }
        else {
          v_ext_latch = v_ext_latch | 0x500;
          psVar6[-4] = psVar6[-4];
        }
      }
      else {
        psVar6[-4] = 0xf304;
        v_ext_latch = v_ext_latch & 0xfaff;
        psVar6[-4] = psVar6[-4];
      }
    }
    DAT_00a000 = psVar6 + -4;
    puVar25 = CC8;
    CC8 = (ushort *)((short)CC8 + uVar34);
    PSW = uVar24;
    CCM1 = uVar29;
    CCM2 = CCM2 & 0xfff9 | 7;
    return puVar25;
  case 0x8b:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x8c:
    CC8 = (ushort *)((short)in_r4 + (short)in_r3);
    CCM2 = CCM2 & 0xfff9 | 7;
    puVar25 = (ushort *)((short)T1 - (short)in_r4);
    if (in_r3 <= puVar25) {
      __atomic(1);
      CC8IC = CC8IC & 0xff7f | 0x80;
      if ((ushort)in_r2 >> 1 == 0) {
        PSW = uVar24;
        CCM1 = uVar29;
        return puVar25;
      }
      if (0x493eU - (short)in_r2 >> 1 == 0) {
        PSW = uVar24;
        CCM1 = uVar29;
        return puVar25;
      }
    }
    if ((v_crk_flags & 4) == 0) {
      psVar6[-4] = 0xf304;
      DAT_00a000 = psVar6 + -4;
      v_ext_latch = v_ext_latch | 0x400;
      PSW = uVar24;
      CCM1 = uVar29;
      return puVar25;
    }
    psVar6[-4] = 0xf304;
    DAT_00a000 = psVar6 + -4;
    v_ext_latch = v_ext_latch & 0xfeff;
    PSW = uVar24;
    CCM1 = uVar29;
    return puVar25;
  case 0x8d:
    switchD_09f8e2::caseD_42 = switchD_09f8e2::caseD_42 - CC26;
    puVar25 = param_1;
    goto code_r0x0a8024;
  case 0x8e:
    uVar28 = 0x493e - (short)in_r3;
    sVar23 = (short)CC8 + uVar28;
    CCM2 = CCM2 & 0xfff9 | 7;
    if (uVar28 <= (ushort)((short)T1 - (short)CC8)) {
      __atomic(1);
      CC8IC = CC8IC & 0xff7f | 0x80;
      if (uVar28 >> 1 == 0) {
        CC8 = (ushort *)sVar23;
        PSW = uVar24;
        CCM1 = uVar29;
        return in_r4;
      }
      if (0x493e - uVar28 >> 1 == 0) {
        CC8 = (ushort *)sVar23;
        PSW = uVar24;
        CCM1 = uVar29;
        return in_r4;
      }
    }
    if ((v_crk_flags & 4) == 0) {
      v_ext_latch = v_ext_latch & 0xfeff;
      psVar6[-4] = 0xf304;
    }
    else {
      v_ext_latch = v_ext_latch | 0x400;
      psVar6[-4] = 0xf304;
    }
    DAT_00a000 = psVar6 + -4;
    CC8 = (ushort *)sVar23;
    PSW = uVar24;
    CCM1 = uVar29;
    return in_r4;
  case 0x8f:
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    if (v_mon_rpm_ratio != ~DAT_00e14c) {
      v_mon_status = v_mon_status | 0x80;
    }
    if (v_mon_idle_err != (byte)~DAT_00cad1) {
      v_mon_status = v_mon_status | 0x80;
    }
    PSW = uVar24;
    CCM1 = uVar29;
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
    bVar22 = lib_map1d_u8_x8(0x89ca,v_mon_coolant);
    uVar24 = v_idle_target;
    uVar29 = lib_sub_sat_u16(v_idle_target,(ushort)v_mon_idle_target_b << 5);
    if ((ushort)c_mon_idle_target_step * 0x20 < uVar29) {
      psVar6[2] = (ushort)v_mon_idle_target_b * 0x20;
      psVar6[-3] = (ushort)bVar22 * 0x20;
      if ((ushort)v_mon_idle_target_b * 0x20 < (ushort)bVar22 * 0x20) {
        v_mon_idle_target = psVar6[2];
      }
      else {
        v_mon_idle_target = psVar6[-3];
      }
    }
    else {
      psVar6[1] = (ushort)bVar22 * 0x20;
      v_mon_idle_target = uVar24;
      if ((ushort)bVar22 * 0x20 <= uVar24) {
        v_mon_idle_target = psVar6[1];
      }
    }
    v_mon_idle_target_b = (byte)(v_mon_idle_target >> 5);
    if ((v_thr_limp_level == '\b') &&
       ((((v_ped_start_cat_flags & 2) != 0 ||
         (((((DAT_00fda4 & 0x200) != 0 || ((DAT_00fda4 & 0x800) != 0)) &&
           ((v_flt_present_bits & 0x100) != 0)) && ((v_flt_present_bits & 0x200) != 0)))) &&
        (psVar6[-1] = (ushort)c_mon_idle_target_limp * 0x20, v_mon_idle_target = uVar24,
        (ushort)c_mon_idle_target_limp * 0x20 <= uVar24)))) {
      v_mon_idle_target = psVar6[-1];
    }
    DAT_00e14a = ~v_mon_idle_target;
    v_mon_rpm_ratio = lib_div_u32_u16_rnd_sat(0,(ushort)v_mon_rpm << 2,v_mon_idle_target);
    DAT_00e14c = ~v_mon_rpm_ratio;
    cVar20 = lib_sub_u8_sat_s8(v_mon_idle_target >> 5,v_mon_rpm);
    v_mon_idle_err = lib_add_u8_s8_sat_u8(0x80,(short)cVar20);
    DAT_00cad1 = ~v_mon_idle_err;
    sVar23 = v_idle_ovr_err_f >> 5;
    psVar6[-2] = (short)c_mon_idle_ovr_err_min;
    sVar33 = sVar23;
    if (sVar23 <= c_mon_idle_ovr_err_min) {
      sVar33 = (short)c_mon_idle_ovr_err_min;
    }
    if (sVar33 < 1) {
      *psVar6 = sVar23;
      if (psVar6[-2] < sVar23) {
        unaff_r9 = (ushort *)*psVar6;
      }
      else {
        unaff_r9 = (ushort *)(short)c_mon_idle_ovr_err_min;
      }
    }
    else {
      unaff_r9 = (ushort *)0x0;
    }
LAB_0a7012:
    puVar25 = unaff_r9 + 0x40;
    if ((short)puVar25 < 0xff) {
      if ((short)puVar25 < 1) {
        puVar25 = (ushort *)0x0;
      }
    }
    else {
      puVar25 = (ushort *)&c_ign_blend_in_lo;
    }
    uVar32 = lib_mul_s16_u8_shr8(((ushort)puVar25 & 0xff) - 0x80,c_mon_idle_ovr_err_k);
    uVar32 = lib_sub_u16_s16_sat_u16(v_mon_idle_err,uVar32);
    uVar21 = lib_u16_to_u8_sat(uVar32);
    bVar22 = v_mon_idle_err_f;
    if (v_mon_idle_err_f != (byte)~DAT_00cad0) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
    sVar23 = lib_map1d_u8_x8(0x89d2,uVar21);
    in_r4 = (ushort *)lib_lerp_u16(bVar22,uVar21,sVar23 << 8);
    v_mon_idle_err_f = (byte)in_r4;
    DAT_00cad0 = ~v_mon_idle_err_f;
LAB_0a7094:
    bVar22 = (byte)(v_mon_enable >> 8);
    if ((bool)((bVar22 & 8) >> 3 ^ ((byte)(v_mon_faults_cpl2 >> 8) & 0x20) >> 5 ^ 1)) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
    uVar24 = (v_mon_faults_cpl2 & 0x4000) >> 0xe ^ 1;
    PSW = PSW & 0xffbf | uVar24 << 6;
    if ((bool)((bVar22 & 0x10) >> 4 ^ (byte)uVar24)) {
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
      uVar32 = lib_add_sat_s16(v_mon_ac_drag_cap,v_mon_fan_drag_cap);
      v_mon_alt_drag_cap = c_mon_alt_drag_min;
      if (c_mon_alt_drag_min <= v_tq_alt_load) {
        v_mon_alt_drag_cap = v_tq_alt_load;
      }
      in_r4 = (ushort *)lib_add_sat_s16(uVar32,v_mon_alt_drag_cap);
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
  case 0x90:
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
      PSW = uVar24;
      PWMCON0 = PWMCON0 | 4;
      PWMCON1 = PWMCON1 | 4;
      CCM1 = uVar29;
      P7 = P7 & 0xfffb;
      return in_r4;
    }
    PSW = uVar24;
    CCM1 = uVar29;
    return in_r4;
  case 0x91:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x92:
    __atomic(2);
    uVar28 = DAT_00f93e;
    if (DAT_00f940 == 0) {
      P7 = P7 | 4;
      puVar25 = in_r4;
    }
    else {
      P7 = P7 & 0xfffb;
      puVar25 = in_r4;
      if ((DAT_00f940 != 0xff00) && (puVar25 = DAT_00f942, DAT_00f940 < DAT_00f93e)) {
        uVar28 = DAT_00f940;
      }
    }
    CCM4 = CCM4 & 0xfff | 0xe000;
    if (uVar28 == 0) {
      DAT_00f938 = PW2;
      CC19 = (short)T8 + uVar28;
      PSW = uVar24;
      PWMCON0 = PWMCON0 & 0xbffb;
      PWMCON1 = PWMCON1 & 0xfffb;
      CCM1 = uVar29;
      T5IC = T5IC & 0xff2a | 0xff;
      return puVar25;
    }
    DAT_00f938 = PW2;
    CC19 = (short)T8 + uVar28;
    PSW = uVar24;
    PWMCON0 = PWMCON0 & 0xbffb;
    PWMCON1 = PWMCON1 & 0xfffb;
    CCM1 = uVar29;
    return puVar25;
  case 0x93:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x94:
    PSW = uVar24;
    CCM1 = uVar29;
    return in_r4;
  case 0x95:
    v_diag_nrc = 0;
    v_diag_len = 1;
    PSW = uVar24;
    CCM1 = uVar29;
    return in_r4;
  case 0x96:
    if (DAT_00cde1 == '\0') {
      DAT_00f94e = v_t1_ovf;
      if (CC9 < 0) {
        if ((-1 - (short)T1 < 0) && (__atomic(2), (T1IC & 0x80) == 0)) {
          DAT_00f94e = (ushort *)((short)v_t1_ovf + -1);
        }
      }
      else {
        __atomic(2);
        if ((T1IC & 0x80) != 0) {
          DAT_00f94e = (ushort *)((short)v_t1_ovf + 1);
        }
      }
      DAT_00cde1 = 0xff;
      DAT_00f94c = CC9;
      PW0 = DAT_00f94a;
      PSW = uVar24;
      PWMCON0 = PWMCON0 | 1;
      PWMCON1 = PWMCON1 | 1;
      CCM1 = uVar29;
      P7 = P7 & 0xfffe;
      return in_r4;
    }
    PSW = uVar24;
    CCM1 = uVar29;
    return in_r4;
  case 0x97:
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
    PSW = uVar24;
    CCM1 = uVar29;
    return in_r4;
  case 0x98:
    __atomic(2);
    uVar28 = DAT_00f950;
    if (DAT_00f952 == 0) {
      P7 = P7 | 1;
      puVar25 = in_r4;
    }
    else {
      P7 = P7 & 0xfffe;
      puVar25 = in_r4;
      if ((DAT_00f952 != 0xff00) && (puVar25 = DAT_00f954, DAT_00f952 < DAT_00f950)) {
        uVar28 = DAT_00f952;
      }
    }
    CCM2 = CCM2 & 0xff1f | 0xf0;
    if (uVar28 == 0) {
      __atomic(1);
      DAT_00f94a = PW0;
      CC9 = (short)T1 + uVar28;
      PSW = uVar24;
      PWMCON0 = PWMCON0 & 0xeffe;
      PWMCON1 = PWMCON1 & 0xfffe;
      CCM1 = uVar29;
      CC9IC = CC9IC & 0xff2b | 0xff;
      return puVar25;
    }
    DAT_00f94a = PW0;
    CC9 = (short)T1 + uVar28;
    PSW = uVar24;
    PWMCON0 = PWMCON0 & 0xeffe;
    PWMCON1 = PWMCON1 & 0xfffe;
    CCM1 = uVar29;
    return puVar25;
  case 0x99:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x9a:
    PSW = uVar24;
    CCM1 = uVar29;
    return in_r4;
  case 0x9b:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x9d:
    PSW = uVar24;
    CCM1 = uVar29;
    puVar25 = (ushort *)nvm_flash_write(param_2,0xd110,2);
    return puVar25;
  case 0x9e:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x9f:
    register0x0000 = (BADSPACEBASE *)(psVar6 + -2);
  case 0xa0:
  case 0xb2:
    goto code_r0x0a0000;
  case 0xa1:
  case 0xca:
code_r0x0a0522:
    if (psVar9 == (short *)0x0) {
      T2CON = 0;
    }
    v_pwr_flags = v_pwr_flags & 0xffdf;
    PSW = uVar24;
    CCM1 = uVar29;
    if ((DAT_00fd88 & 0x2000) != 0) {
      DAT_00fd88 = DAT_00fd88 & 0xdfff;
      uVar28 = (ushort)v_spark_q_rd;
      sVar23 = *(short *)(&v_spark_q_id + uVar28);
      uVar24 = uVar28;
      while (sVar23 != 2) {
        uVar24 = uVar24 + 2 & 7;
        uVar32 = *(undefined2 *)(&v_spark_q_time + uVar24);
        *(undefined2 *)(&v_spark_q_time + uVar24) = *(undefined2 *)(&v_spark_q_time + uVar28);
        *(undefined2 *)(&v_spark_q_time + uVar28) = uVar32;
        sVar23 = *(short *)(&v_spark_q_id + uVar24);
        *(undefined2 *)(&v_spark_q_id + uVar24) = *(undefined2 *)(&v_spark_q_id + uVar28);
        *(short *)(&v_spark_q_id + uVar28) = sVar23;
      }
      *(ushort **)(&v_spark_q_time + uVar28) = T8;
      SSCEIC = SSCEIC | 0x80;
    }
    uVar24 = PSW;
    uVar29 = CCM1;
    if (((DAT_00fd88 & 0x200) == 0) && ((v_pwr_flags & 0x200) != 0)) {
      DAT_00cd36 = 0;
      in_r2 = T1;
code_r0x0a05f2:
      CCM1 = uVar29;
      PSW = uVar24;
      P2 = P2 & 0xffbf;
      DAT_00fd88 = DAT_00fd88 & 0xdfff;
      bVar22 = v_coil_on_bits & 0xfd;
      v_coil_on_bits = v_coil_on_bits & 0xfd;
      if (bVar22 == 0) {
        T2CON = 0;
      }
      uVar24 = PSW;
      uVar29 = CCM1;
      if ((v_pwr_flags & 0x200) != 0) {
code_r0x0a060c:
        DAT_00cd36 = DAT_00cd36 + 1;
        uVar24 = PSW;
        uVar29 = CCM1;
        if ((DAT_00cd36 <= (byte)USHORT_09370e) && ((ushort)((short)T1 - (short)in_r2) < 0x2bf2)) {
          if ((v_pwr_flags & 2) == 0) {
            bVar22 = -('\x02' - (char)T0);
            if ((char)bVar22 < '\0') {
              bVar22 = bVar22 + 0x78;
            }
          }
          else {
            bVar22 = -('>' - (char)T0);
            if ((char)bVar22 < '\0') {
              bVar22 = bVar22 + 0x78;
            }
          }
          if (bVar22 < (byte)(prog_crk_cfg._1_1_ + 0x2dU)) {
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
      DAT_00f710 = 0;
      v_pwr_flags = v_pwr_flags | 0x20;
      DAT_00f70e = v_t1_ovf;
      if ((short)T1 < 0) {
        if ((-1 - (short)T1 < 0) && (__atomic(2), (T1IC & 0x80) == 0)) {
          DAT_00f70e = (ushort *)((short)v_t1_ovf + -1);
        }
      }
      else {
        __atomic(2);
        if ((T1IC & 0x80) != 0) {
          DAT_00f70e = (ushort *)((short)v_t1_ovf + 1);
        }
      }
      DAT_00f70c = T1;
      __atomic(1);
      T3CON = T3CON & 0xffab | 0xff;
    }
LAB_0a05d0:
    CCM1 = uVar29;
    PSW = uVar24;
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
  case 0xa2:
  case 0xaa:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  default:
    goto switchD_0a0736_caseD_8d;
  case 0xa4:
    PSW = uVar24;
    CCM1 = uVar29;
    goto code_r0x0a060c;
  case 0xa5:
    goto switchD_0a0736_caseD_8f;
  case 0xa6:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xa7:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xa8:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xa9:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xad:
    if (!bVar4) goto LAB_0a0f22;
code_r0x0a0ea8:
    if ((ushort *)0x1dff < in_r4) goto LAB_0a0eae;
LAB_0a0eb2:
    puVar25 = (ushort *)((ushort)bRam070d2f * 0x10 + 0x2000);
    bVar22 = (byte)((ushort)((short)puVar25 - (short)in_r4) >> 8);
    if (puVar25 < in_r4) {
      bVar22 = 0;
    }
    if ((v_pwr_flags & 8) == 0) {
      puVar25 = CC5 + -0x1f;
    }
    else {
      puVar25 = CC5 + -1;
    }
    if ((short)puVar25 < 0) {
      puVar25 = puVar25 + 0x3c;
    }
    if ((byte)puVar25 < bVar22) {
      bVar22 = bVar22 - (byte)puVar25;
      in_r4 = CC5;
      if (bVar22 < 0x10) {
        if ((v_crk_flags2 & 0x100) == 0) {
          puVar25 = (ushort *)(ushort)bVar22;
          unaff_r6 = CC5;
switchD_0a0736_caseD_9a:
          _P0L = _P0L + -0x7a84;
          unaff_r6 = (ushort *)((short)unaff_r6 + (short)puVar25);
switchD_0a0736_caseD_8f:
          DAT_00cd2d = 2;
        }
        else {
          puVar25 = (ushort *)&DAT_070001;
          unaff_r6 = (ushort *)((short)CC5 + 1);
          DAT_00cd2d = 0x12;
        }
      }
      else {
        puVar25 = (ushort *)&DAT_070010;
        unaff_r6 = CC5 + 8;
      }
LAB_0a0f22:
      if ((ushort *)((short)&DAT_070077 + 1) < unaff_r6) {
        unaff_r6 = unaff_r6 + -0x3c;
      }
      CCM1 = CCM1 & 0xf09f | 0xf0;
      puVar31 = (ushort *)-((short)in_r4 - T0);
      if ((short)puVar31 < 0) {
        puVar31 = puVar31 + 0x3c;
      }
      if (puVar25 <= puVar31) {
        CC5 = unaff_r6;
        PSW = uVar24;
        CC5IC = CC5IC | 0x80;
        return puVar31;
      }
      CC5 = unaff_r6;
      PSW = uVar24;
      return puVar31;
    }
switchD_0a0736_caseD_18:
    if ((v_pwr_flags & 8) == 0) {
      puVar11 = (undefined1 *)(T0 + -0x3e);
    }
    else {
      puVar11 = (undefined1 *)(T0 + -2);
    }
    if ((short)puVar11 < 0) {
      puVar11 = puVar11 + 0x78;
    }
    uVar29 = (ushort)bRam070d2f << 4;
    bVar22 = (char)(uVar29 >> 8) + 0x21;
    uVar28 = CONCAT11(bVar22 - (byte)puVar11,(char)uVar29);
    if (bVar22 < (byte)puVar11) {
      uVar28 = uVar29 & 0xff;
    }
    puVar11 = (undefined1 *)
              (*(short *)((uint3)DAT_00fcfe + 0xfffe) - *(short *)((uint3)DAT_00fcfe + 0xfffc));
    if ((undefined1 *)&DAT_070016 <= puVar11) {
      v_tooth_period = puVar11;
    }
    if ((ushort)((uint)uVar28 * ZEXT24(v_tooth_period) >> 0x10) < 0x100) {
      puVar25 = (ushort *)CONCAT11(MDH,DAT_00fe0f);
    }
    else {
      puVar25 = (ushort *)0xffff;
    }
    if ((ushort)(ZEXT24(v_tooth_period) * 0x1e00 >> 0x10) < 0x100) {
      puVar31 = (ushort *)CONCAT11(MDH,DAT_00fe0f);
    }
    else {
      puVar31 = (ushort *)0xffff;
    }
    if (((v_crk_flags2 & 0x100) != 0) && ((undefined1 *)0x493d < puVar31)) {
      puVar31 = (ushort *)0x493e;
    }
    if (v_coil_dwell <= puVar31) {
      puVar31 = v_coil_dwell;
    }
    puVar16 = puVar25;
    if (puVar31 <= puVar25) {
      puVar16 = puVar31;
    }
    CC5 = (ushort *)(((short)puVar25 - (short)puVar16) + (short)CC15);
    if ((DAT_00fd88 & 8) == 0) {
      uVar29 = CCM1 & 0xf02f;
    }
    else {
      uVar29 = CCM1 & 0xf01f;
      DAT_00fd88 = DAT_00fd88 | 0x800;
    }
    CCM1 = uVar29 | 0xf0;
    if ((CC5 != T1) && (-1 < (short)CC5 - (short)T1)) {
      DAT_00cd2d = 4;
      PSW = uVar24;
      return puVar16;
    }
    DAT_00cd2d = 4;
    PSW = uVar24;
    CC5IC = CC5IC | 0x80;
    return puVar16;
  case 0xae:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xaf:
  case 0xb1:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xb0:
  case 0xda:
    goto switchD_0a0736_caseD_9a;
  case 0xb3:
    goto switchD_0a0736_caseD_9d;
  case 0xb4:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xb5:
    if (!bVar4) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
    uVar24 = PSW & 0xfbf | 0x9000 | ((DAT_00fdfe & 0x200) >> 9 ^ 1) << 6;
  case 0xe5:
    PSW = uVar24;
    if ((bool)((byte)((v_tq_flags & 0x10) >> 4) ^ (byte)((PSW & 0x40) >> 6))) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
    CCM1 = uVar29;
    if ((v_mon_enable & 0x40) != 0) {
      uVar24 = lib_map1d_u8_x8(0x8a2e,v_mon_rpm);
      uVar32 = lib_add_u16_s16_sat_s16((uVar24 & 0xff) << 6,v_mon_tq_loss2);
      v_mon_tq_max_excess = lib_sub_sat_s16(uVar28,uVar32);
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
      v_mon_tq_max = uVar28;
      DAT_00e5d4 = ~uVar28;
    }
    v_mon_flow_cnt1 = v_mon_flow_cnt1 << 4;
    return in_r4;
  case 0xb6:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xb7:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xb9:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xba:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xbb:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xbc:
    PSW = uVar24;
    CCM1 = uVar29;
    goto code_r0x0a03c2;
  case 0xbd:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xbe:
    goto switchD_0a0736_caseD_a8;
  case 0xbf:
    param_1 = *(ushort **)((uint3)((ushort)(param_1 + 1) & 0x3fff) + 0x70000);
    goto code_r0x0a410a;
  case 0xc0:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xc1:
    CCM1 = uVar29;
    goto code_r0x0a01c4;
  case 0xc2:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xc3:
    param_2 = (ushort *)(DAT_00d058 >> 6);
  case 0xd3:
    PSW = uVar24;
    CCM1 = uVar29;
    uVar32 = lib_sub_u16_sat_s16(param_2);
    param_1 = (ushort *)lib_add_u16_s16_sat_u16(DAT_00d05a,uVar32);
    uVar24 = PSW;
    uVar29 = CCM1;
switchD_0a0736_caseD_dd:
    CCM1 = uVar29;
    PSW = uVar24;
    uVar32 = lib_div_shl16_rnd_sat(param_1,DAT_00d05c);
    uVar26 = lib_sub_u16_sat_s16(v_air_flow_cyl,DAT_00d050);
    uVar32 = lib_mul_s16_u16_shr16(uVar26,uVar32);
    param_1 = (ushort *)&DAT_070010;
    uVar24 = PSW;
    uVar29 = CCM1;
switchD_0a0736_caseD_9d:
    CCM1 = uVar29;
    PSW = uVar24;
    param_1 = (ushort *)lib_sub_u16_sat_s16(param_1,DAT_00d05a);
    uVar24 = PSW;
    uVar29 = CCM1;
switchD_0a0736_caseD_cd:
    CCM1 = uVar29;
    PSW = uVar24;
    uVar26 = lib_div_s16_u16_rnd_l(param_1,DAT_00d05c << 1);
    psVar6[-4] = uVar26;
    uVar26 = lib_sub_u16_sat_s16(DAT_00d052,DAT_00d04e);
    uVar26 = lib_mul_q14_sat(uVar26,psVar6[-4]);
    DAT_00d050 = DAT_00d04e;
    uVar32 = lib_add_sat_s16(uVar32,uVar26);
    DAT_00d04e = lib_add_u16_s16_sat_u16(DAT_00d054,uVar32);
    DAT_00d054 = DAT_00d052;
    DAT_00d052 = v_air_flow_cyl;
    v_evap_air_flow_dly = (ushort *)lib_lerp_u16(v_evap_air_flow_dly,DAT_00d04e,c_evap_flow_pt1);
    return v_evap_air_flow_dly;
  case 0xc4:
switchD_0a0736_caseD_ae:
    bVar27 = (char)((ushort)puVar25 >> 8) + 0x78;
code_r0x0a06c4:
    if (bVar27 < bVar22) {
LAB_0a06cc:
      if (v_coil_on_bits == 0) {
        T2 = 0x2e;
        T2CON = 0xdc;
        DAT_00f714 = T1;
      }
      CC6 = (ushort *)((short)CC6 + v_coil_dwell_cold);
      if ((CC6 != T1) && (-1 < (short)CC6 - (short)T1)) {
        DAT_00cd2b = 0xc;
        v_coil_on_bits = v_coil_on_bits | 2;
        DAT_00fd88 = DAT_00fd88 | 0x2000;
        PSW = uVar24;
        CCM1 = uVar29 | 0xd00;
        P2 = P2 | 0x40;
        return in_r4;
      }
      DAT_00cd2b = 0xc;
      v_coil_on_bits = v_coil_on_bits | 2;
      DAT_00fd88 = DAT_00fd88 | 0x2000;
      PSW = uVar24;
      CCM1 = uVar29 | 0xd00;
      CC6IC = CC6IC | 0x80;
      P2 = P2 | 0x40;
      return in_r4;
    }
code_r0x0a06c8:
    P2 = P2 & 0xffbf;
    goto LAB_0a05d0;
  case 0xc5:
    unaff_r6 = DAT_00e5ce;
    unaff_r9 = v_mon_tq_loss_f;
    goto code_r0x0a800e;
  case 0xc6:
switchD_0a0736_caseD_b0:
    if (0x1dff < in_MDL) goto LAB_0a078a;
LAB_0a078e:
    uVar29 = (ushort)bRam070d2f * 0x10 + 0x2000;
    bVar22 = (byte)(uVar29 - in_MDL >> 8);
    if (uVar29 < in_MDL) {
      bVar22 = 0;
    }
    if ((v_pwr_flags & 4) == 0) {
      puVar25 = CC7 + -0x10;
    }
    else {
      puVar25 = CC7 + -0x2e;
    }
    if ((short)puVar25 < 0) {
      puVar25 = puVar25 + 0x3c;
    }
    if ((byte)puVar25 < bVar22) {
      bVar22 = bVar22 - (byte)puVar25;
      if (bVar22 < 0x10) {
        if ((v_crk_flags2 & 0x100) == 0) {
          puVar25 = (ushort *)(ushort)bVar22;
          unaff_r6 = (ushort *)((short)CC7 + (short)puVar25);
          DAT_00cd2c = 2;
        }
        else {
          puVar25 = (ushort *)&DAT_070001;
          unaff_r6 = (ushort *)((short)CC7 + 1);
          DAT_00cd2c = 0x12;
        }
      }
      else {
        puVar25 = (ushort *)&DAT_070010;
        unaff_r6 = CC7 + 8;
      }
      if ((ushort *)((short)&DAT_070077 + 1) < unaff_r6) {
        unaff_r6 = unaff_r6 + -0x3c;
      }
LAB_0a080a:
      CCM1 = CCM1 & 0xff | 0x6000;
      puVar31 = (ushort *)-((short)CC7 - T0);
      if ((short)puVar31 < 0) {
        puVar31 = puVar31 + 0x3c;
      }
      if (puVar25 <= puVar31) {
        CC7 = unaff_r6;
        PSW = uVar24;
        CC7IC = CC7IC | 0x80;
        return in_r4;
      }
      CC7 = unaff_r6;
      PSW = uVar24;
      return in_r4;
    }
switchD_0a0736_caseD_2:
    if ((v_pwr_flags & 4) == 0) {
      puVar11 = (undefined1 *)(T0 + -0x20);
    }
    else {
      puVar11 = (undefined1 *)(T0 + -0x5c);
    }
    if ((short)puVar11 < 0) {
      puVar11 = puVar11 + 0x78;
    }
    uVar29 = (ushort)bRam070d2f << 4;
    bVar22 = (char)(uVar29 >> 8) + 0x21;
    uVar28 = CONCAT11(bVar22 - (byte)puVar11,(char)uVar29);
    if (bVar22 < (byte)puVar11) {
      uVar28 = uVar29 & 0xff;
    }
    puVar11 = (undefined1 *)
              (*(short *)((uint3)DAT_00fcfe + 0xfffe) - *(short *)((uint3)DAT_00fcfe + 0xfffc));
    if ((undefined1 *)&DAT_070016 <= puVar11) {
      v_tooth_period = puVar11;
    }
    if ((ushort)((uint)uVar28 * ZEXT24(v_tooth_period) >> 0x10) < 0x100) {
      puVar25 = (ushort *)CONCAT11(MDH,DAT_00fe0f);
    }
    else {
      puVar25 = (ushort *)0xffff;
    }
    if ((ushort)(ZEXT24(v_tooth_period) * 0x1e00 >> 0x10) < 0x100) {
      puVar31 = (ushort *)CONCAT11(MDH,DAT_00fe0f);
    }
    else {
      puVar31 = (ushort *)0xffff;
    }
    if (((v_crk_flags2 & 0x100) != 0) && ((undefined1 *)0x493d < puVar31)) {
      puVar31 = (ushort *)0x493e;
    }
    if (v_coil_dwell <= puVar31) {
      puVar31 = v_coil_dwell;
    }
    puVar16 = puVar25;
    if (puVar31 <= puVar25) {
      puVar16 = puVar31;
    }
    CC7 = (ushort *)(((short)puVar25 - (short)puVar16) + (short)CC15);
    DAT_00cd2c = 4;
    if ((DAT_00fd88 & 4) == 0) {
      uVar29 = CCM1 & 0xff | 0xd000;
    }
    else {
      DAT_00fd88 = DAT_00fd88 | 0x400;
      uVar29 = CCM1 & 0xff | 0xe000;
    }
switchD_0a0736_caseD_d6:
    CCM1 = uVar29;
    if ((CC7 != T1) && (-1 < (short)CC7 - (short)T1)) {
      PSW = uVar24;
      return in_r4;
    }
    PSW = uVar24;
    CC7IC = CC7IC | 0x80;
    return in_r4;
  case 199:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 200:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xc9:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xcb:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xcc:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xcd:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xce:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xcf:
    in_r10 = in_r10 + in_MDL;
    in_r4 = param_3;
  case 0xdf:
    in_r1 = (ushort *)(param_4 + (short)in_r3);
    in_r3 = (ushort *)((short)in_r3 + 1);
    bVar22 = (byte)in_r4;
    if ((byte)*in_r1 <= bVar22) goto LAB_0a40e2;
    uVar34 = (ushort)(bVar22 < (byte)*in_r3) << 1 | (ushort)(bVar22 == (byte)*in_r3) << 3;
switchD_0a0736_caseD_e9:
    if (!(bool)((byte)(uVar34 >> 3) | (byte)(uVar34 >> 1) & 1)) {
      do {
        in_r1 = (ushort *)((short)in_r1 + -1);
      } while ((byte)in_r4 < (byte)*in_r1);
LAB_0a40e2:
      in_r10 = (short)in_r1 + (in_r10 - (short)in_r3);
    }
    DPP0 = 0x1c;
    PSW = uVar24;
    CCM1 = uVar29;
    return (ushort *)(ushort)*(byte *)((uint3)in_r10 + ZEXT23(param_1) * 0x4000);
  case 0xd0:
    DAT_00fde0 = DAT_00fde0 & 0xfffe;
    psVar8 = psVar6 + -3;
code_r0x0a0442:
    puVar11 = (undefined1 *)psVar8;
    puVar31 = (ushort *)((short)unaff_r9 + 1);
LAB_0a045e:
    uVar28 = (short)puVar25 - (short)DAT_00f70c;
    uVar34 = (short)puVar31 + (-(ushort)(puVar25 < DAT_00f70c) - (short)DAT_00f70e);
    if ((uVar34 < DAT_00f710 || uVar34 == DAT_00f710 && uVar28 < T3) ||
       ((uVar34 - DAT_00f710 == (ushort)(uVar28 < T3) && (uVar28 - T3 < 0x38)))) {
      v_pwr_flags = v_pwr_flags & 0xfbff;
      uVar28 = 0x8000;
    }
    else {
      uVar28 = ((v_pwr_flags & 0x400) >> 10 ^ 1) << 0xf;
      v_pwr_flags = v_pwr_flags | 0x400;
    }
    if ((DAT_00f710 == 0) && ((T3 & 0x8000) == 0)) {
      uVar28 = uVar28 | T3;
    }
    else {
      uVar28 = uVar28 | 0x7fff;
    }
    if ((v_pwr_flags & 2) == 0) {
      v_coil_burn_time = uVar28;
      uVar28 = DAT_00f6f8;
    }
LAB_0a04b0:
    DAT_00f6f8 = uVar28;
    sVar23 = T0;
    if (T0 == 0) {
      sVar23 = 0x78;
    }
    sVar23 = sVar23 - (short)CC6;
    if (sVar23 == 0) {
      puVar11 = puVar11 + (short)((uint)(ushort)((short)in_r2 << 8) * ZEXT24(puVar11) >> 0x10);
    }
    else {
      if (sVar23 < 0) {
        sVar23 = sVar23 + 0x78;
      }
      if (sVar23 == 1) {
        puVar11 = (undefined1 *)((uint)(ushort)((short)in_r2 << 8) * ZEXT24(puVar11) >> 0x10);
      }
      else {
        puVar11 = (undefined1 *)0x0;
      }
    }
    CC6 = (ushort *)(puVar11 + (short)CC15);
    if ((DAT_00fd88 & 0x200) == 0) {
      CCM1 = uVar29 | 0xd00;
    }
    else {
      CCM1 = uVar29 | 0xe00;
    }
    if ((CC6 == T1) || ((short)CC6 - (short)T1 < 0)) {
      CC6IC = CC6IC | 0x80;
    }
    DAT_00cd2b = 10;
    PSW = uVar24;
    return in_r4;
  case 0xd1:
    goto switchD_0a0736_caseD_bb;
  case 0xd2:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xd4:
    goto switchD_0a0736_caseD_be;
  case 0xd5:
    DP4 = DP4 & 0xefff;
code_r0x0a800e:
    if (unaff_r9 != (ushort *)~(ushort)unaff_r6) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
switchD_0a0736_caseD_df:
    param_3 = (ushort *)((ushort)c_mon_loss_filt_k << 8);
    puVar25 = (ushort *)0xcd2f;
    param_2 = param_1;
code_r0x0a8024:
    PSW = uVar24;
    CCM1 = uVar29;
    v_mon_tq_loss_f = (ushort *)lib_lerp_s16(puVar25,param_2,param_3);
    DAT_00e5ce = (ushort *)~(ushort)v_mon_tq_loss_f;
    uVar24 = lib_absdiff_s16(v_mon_tq_loss_f,v_mon_tq_loss2);
    DAT_00e5c2 = uVar24;
    bVar22 = lib_map2d_u8_x8y8(0x8a1a,v_mon_rpm,v_mon_load_main);
    uVar32 = lib_sub_s16_u16_sat_s16(v_mon_tq_reserve,(ushort)bVar22 << 6);
    bVar22 = lib_map1d_u8_x8(0x8a26,v_mon_coolant);
    uVar32 = lib_sub_s16_u16_sat_s16(uVar32,(ushort)bVar22 << 6);
    psVar6[-2] = c_mon_loss_ac_adapt_min * 0x40;
    sVar23 = v_idle_adapt_ac_used;
    if (v_idle_adapt_ac_used <= c_mon_loss_ac_adapt_min * 0x40) {
      sVar23 = psVar6[-2];
    }
    uVar32 = lib_add_sat_s16(uVar32,sVar23);
    sVar23 = v_tq_loss_aux;
    if (v_tq_loss_aux <= c_mon_loss_e4ec_min) {
      sVar23 = c_mon_loss_e4ec_min;
    }
    DAT_00e5c8 = lib_add_sat_s16(uVar32,sVar23);
    if (((DAT_00fd30 & 8) == 0) ||
       ((sVar23 = v_idle_adapt_1_rpm, v_mon_trans_mode != '\x01' && (v_mon_trans_mode != '\x03'))))
    {
      sVar23 = v_idle_adapt_0_rpm;
    }
    psVar6[-3] = c_mon_loss_idle_adapt_min * 0x40;
    if (sVar23 <= c_mon_loss_idle_adapt_min * 0x40) {
      sVar23 = psVar6[-3];
    }
    v_mon_tq_loss_min = lib_add_sat_s16(DAT_00e5c8,sVar23);
    if ((v_mon_tq_loss < v_mon_tq_loss_min) || ((ushort)c_mon_loss_diff_tol * 0x40 < uVar24)) {
      puVar25 = (ushort *)mon_cnt_inc(0xcb92,0xcb93,c_mon_loss_step,c_mon_loss_limit);
      if ((PSW & 0x40) != 0) {
        v_tq_flags = v_tq_flags | 4;
        DAT_00fdfe = DAT_00fdfe & 0xff7f;
      }
    }
    else {
      puVar25 = (ushort *)mon_cnt_dec(0xcb92,0xcb93);
    }
    v_mon_flow_cnt2 = v_mon_flow_cnt2 << 4;
    return puVar25;
  case 0xd6:
    goto switchD_0a0736_caseD_c0;
  case 0xd7:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xd8:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xd9:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xdb:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xdc:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xdd:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xde:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xe0:
    CCM1 = uVar29 | 0xf0;
    psVar6[-3] = 0;
    psVar6[-4] = in_MDH;
    psVar6[-5] = in_MDL;
                    /* WARNING: Could not recover jumptable at 0x0a0e5a. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    PSW = uVar24;
    puVar25 = (ushort *)(*(code *)((uint3)*(ushort *)((uint3)DAT_00cd2d + 0x9369c) | 0xa0000))();
    return puVar25;
  case 0xe1:
    goto switchD_0a0736_caseD_cb;
  case 0xe3:
    goto switchD_0a0736_caseD_cd;
  case 0xe4:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xe6:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xe7:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xe9:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xea:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xeb:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xec:
    goto switchD_0a0736_caseD_d6;
  case 0xed:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xef:
code_r0x0a410a:
    sVar23 = *(short *)((uint3)((ushort)in_r3 & 0x3fff) + 0x70000);
    pbVar15 = (byte *)((ushort)*(byte *)((uint3)((ushort)in_r2 & 0x3fff) + 0x70000) + (short)in_r2);
    bVar22 = (byte)param_2;
    if (*pbVar15 <= bVar22) goto LAB_0a412a;
    pbVar2 = (byte *)((short)in_r2 + 1);
    if (bVar22 != *pbVar2 && *pbVar2 <= bVar22) {
      do {
        pbVar15 = pbVar15 + -1;
      } while (bVar22 < *pbVar15);
LAB_0a412a:
      in_r10 = in_r10 + ((short)pbVar15 - ((short)in_r2 + 1)) * sVar23;
    }
    puVar25 = in_r3 + sVar23;
    if (param_3 < (ushort *)*puVar25) {
      puVar1 = in_r3 + 1;
      if (param_3 == (ushort *)*puVar1 || param_3 < (ushort *)*puVar1) goto LAB_0a4152;
      do {
        puVar25 = puVar25 + -1;
      } while (param_3 < (ushort *)*puVar25);
    }
    in_r10 = in_r10 + ((ushort)((short)puVar25 - (short)(in_r3 + 1)) >> 1);
LAB_0a4152:
    DPP0 = 0x1c;
    PSW = uVar24;
    CCM1 = uVar29;
    return (ushort *)(ushort)*(byte *)((uint3)in_r10 + ZEXT23(param_1) * 0x4000);
  case 0xf0:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xf1:
    goto switchD_0a0736_caseD_db;
  case 0xf2:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xf3:
    goto switchD_0a0736_caseD_dd;
  case 0xf5:
    goto switchD_0a0736_caseD_df;
  case 0xf7:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xf8:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xf9:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xfa:
    uVar28 = (*(ushort *)(((ushort)(psVar6 + -3) >> 1) + DAT_00f69a) >> 1) +
             (*(ushort *)((short)in_r2 + ((ushort)(psVar6 + -3) >> 1) + DAT_00f69a) >> 1);
    uVar34 = uVar28;
    if (uVar28 <= v_maf_seg_max) {
      uVar34 = v_maf_seg_max;
    }
    v_maf_seg_max = uVar34;
    uVar34 = uVar28;
    if (v_maf_seg_min <= uVar28) {
      uVar34 = v_maf_seg_min;
    }
    v_maf_seg_min = uVar34;
    if ((DAT_00fd18 & 2) == 0) {
      bVar4 = CARRY2(DAT_00f69e,uVar28);
      DAT_00f69e = DAT_00f69e + uVar28;
      DAT_00f6a0 = DAT_00f6a0 + (ushort)bVar4;
      DAT_00f6a6 = DAT_00f6a6 + 1;
    }
    else {
      bVar4 = CARRY2(DAT_00f6a2,uVar28);
      DAT_00f6a2 = DAT_00f6a2 + uVar28;
      DAT_00f6a4 = DAT_00f6a4 + (ushort)bVar4;
      DAT_00f6a8 = DAT_00f6a8 + 1;
    }
    uVar28 = DAT_00f9b0 & 0x3ff;
    if ((DAT_00fd18 & 1) == 0) {
      __atomic(3);
      bVar4 = CARRY2(DAT_00fcb2,uVar28);
      DAT_00fcb2 = DAT_00fcb2 + uVar28;
      DAT_00fcb4 = DAT_00fcb4 + (ushort)bVar4;
      DAT_00fcb6 = DAT_00fcb6 + 1;
    }
    else {
      __atomic(3);
      bVar4 = CARRY2(DAT_00fcb8,uVar28);
      DAT_00fcb8 = DAT_00fcb8 + uVar28;
      DAT_00fcba = DAT_00fcba + (ushort)bVar4;
      DAT_00fcbc = DAT_00fcbc + 1;
    }
    v_tick_div5 = v_tick_div5 + -1;
    if (v_tick_div5 == '\0') {
      v_sys_flags = v_sys_flags | 0x2000;
      v_tick_div5 = '\x05';
    }
    uVar28 = v_adc_kl15 & 0x3ff;
    if ((v_crk_flags & 1) == 0) {
      if (uVar28 < 0xa5) {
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
    else if (uVar28 < 0xf9) {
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
      DAT_00f71c = DAT_00f71c + uVar28;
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
      DAT_00fcea = 0xf9ac;
      PSW = uVar24;
      CCM1 = uVar29;
      halt_baddata();
    }
    break;
  case 0xfb:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xfc:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xfd:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xfe:
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xff:
    goto switchD_0a0736_caseD_e9;
  }
  if ((v_nvm_flags & 0x4000) != 0) {
    PSW = uVar24;
    CCM1 = uVar29;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
LAB_0a1dc2:
  DAT_00f414 = DAT_00f414 + 1;
  PSW = uVar24;
  CCM1 = uVar29;
  return in_r4;
switchD_0a0736_caseD_41:
  do {
    CCM1 = uVar29;
    PSW = uVar24;
    *(ushort *)((uint3)((ushort)(in_r1 + 1) & 0x3fff) + 0x70000) = *puVar13;
    *(undefined1 *)((uint3)((ushort)(in_r1 + 2) & 0x3fff) + 0x70000) = *(undefined1 *)(puVar13 + 1);
    if ((*(byte *)((uint3)((ushort)(puVar25 + 1) & 0x3fff) + 0x70000) & 1) != 0) {
      *(ushort *)((uint3)((ushort)(in_r3 + 1) & 0x3fff) + 0x70000) = puVar13[2];
      *(ushort *)((uint3)((ushort)(in_r3 + 2) & 0x3fff) + 0x70000) = puVar13[3];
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
          sVar23 = uVar24 - 3;
          if (sVar23 < 0) {
            sVar23 = 0xe;
          }
          sVar33 = sVar23 * 0x10;
          in_r3 = (ushort *)(sVar33 + -0x11f0);
          *(undefined2 *)((uint3)((ushort)in_r3 & 0x3fff) + 0x70000) = 0xfffd;
          in_r4 = (ushort *)(0x8000 >> sVar23);
          if ((*(byte *)((uint3)(sVar33 + 0xee16U & 0x3fff) + 0x70000) & 8) != 0) break;
          DAT_00f7d6 = DAT_00f7d6 | 2;
          DAT_00f7da = DAT_00f7da | (ushort)in_r4;
          unaff_r6 = (ushort *)((ushort)unaff_r6 | 2);
        }
        puVar3 = *(undefined2 **)(sVar23 * 2 + -0x1872);
        if (puVar3 != (undefined2 *)0x0) break;
        DAT_00f7d6 = DAT_00f7d6 | 1;
        DAT_00f7d8 = DAT_00f7d8 | (ushort)in_r4;
        unaff_r6 = (ushort *)((ushort)unaff_r6 | 2);
      }
      *(undefined1 *)((uint3)((short)puVar3 + 0xbU & 0x3fff) + 0x70000) = 3;
      if ((*(byte *)((uint3)((ushort)(puVar3 + 1) & 0x3fff) + 0x70000) & 0x80) != 0) {
        DAT_00f7d6 = DAT_00f7d6 | 1;
        DAT_00f7d8 = DAT_00f7d8 | (ushort)in_r4;
        unaff_r6 = (ushort *)((ushort)unaff_r6 | 2);
      }
      puVar25 = (ushort *)*puVar3;
      *(ushort **)(sVar23 * 2 + -0x1872) = puVar25;
    } while (puVar25 == (ushort *)0x0);
    *(undefined2 *)((uint3)((ushort)in_r3 & 0x3fff) + 0x70000) = 0xfaff;
    *(undefined1 *)((uint3)((short)puVar25 + 0xbU & 0x3fff) + 0x70000) = 4;
    *(undefined1 *)((uint3)(sVar33 + 0xee17U & 0x3fff) + 0x70000) =
         *(undefined1 *)((short)puVar25 + 3);
    *(ushort *)((uint3)(sVar33 + 0xee18U & 0x3fff) + 0x70000) = puVar25[2];
    in_r1 = (ushort *)(sVar33 + -0x11e6);
    puVar13 = puVar25 + 4;
    *(ushort *)((uint3)((ushort)in_r1 & 0x3fff) + 0x70000) = puVar25[3];
    uVar24 = PSW;
    uVar29 = CCM1;
  } while( true );
LAB_0a113a:
  if ((byte)uVar28 == v_spark_q_rd) {
    CCM6 = CCM6 & 0xfff | 0xe000;
    CC27 = puVar25;
    if ((puVar25 == T8) || ((short)puVar25 - (short)T8 < 0)) {
      SSCEIC = SSCEIC | 0x80;
    }
LAB_0a1184:
    v_spark_q_wr = v_spark_q_wr + 2 & 7;
    cVar20 = (char)T0;
    if ((v_pwr_flags & 8) == 0) {
      bVar22 = cVar20 - 0x3e;
    }
    else {
      bVar22 = cVar20 - 2;
    }
    if ((char)bVar22 < '\0') {
      bVar22 = bVar22 + 0x78;
    }
    uVar24 = PSW;
    uVar29 = CCM1;
    if (bVar22 < 0x20) {
      DAT_00cd2d = 6;
      if ((v_pwr_flags & 8) == 0) {
        bVar22 = 0x5e;
        cVar30 = '>';
      }
      else {
        bVar22 = 0x22;
        cVar30 = '\x02';
      }
      puVar25 = (ushort *)CONCAT11(bVar22,(char)puVar25);
      CC5 = (ushort *)(ushort)bVar22;
      CCM1 = CCM1 & 0xff9f | 0xf0;
      bVar22 = -(cVar30 - cVar20);
      if ((char)bVar22 < '\0') {
        bVar22 = bVar22 + 0x78;
      }
      if (0x1f < bVar22) {
        CC5IC = CC5IC | 0x80;
      }
    }
    else {
switchD_0a0736_caseD_1c:
      CCM1 = uVar29;
      PSW = uVar24;
      if ((v_pwr_flags & 8) == 0) {
        in_r4 = (ushort *)
                CONCAT11((char)(((ushort)bRam070d2f << 4) >> 8) + ' ',
                         (char)((ushort)bRam070d2f << 4));
        uVar24 = PSW;
        uVar29 = CCM1;
switchD_0a0736_caseD_b:
        CCM1 = uVar29;
        PSW = uVar24;
        bVar22 = (byte)((ushort)in_r4 >> 8);
        puVar25 = (ushort *)CONCAT11(bVar22 + 0x3e,(char)in_r4);
        cVar20 = '>';
      }
      else {
        cVar20 = (char)(((ushort)bRam070d2f << 4) >> 8);
        bVar22 = cVar20 + 0x20;
        puVar25 = (ushort *)CONCAT11(cVar20 + '\"',(char)((ushort)bRam070d2f << 4));
        cVar20 = '\x02';
      }
      bVar27 = (byte)((ushort)puVar25 >> 8);
      if (0x78 < bVar27) {
        puVar25 = (ushort *)CONCAT11(bVar27 + 0x88,(char)puVar25);
      }
      CC5 = (ushort *)((ushort)puVar25 >> 8);
      CCM1 = CCM1 & 0xff9f | 0xf0;
      bVar27 = -(cVar20 - (char)T0);
      if ((char)bVar27 < '\0') {
        bVar27 = bVar27 + 0x78;
      }
      if (bVar22 <= bVar27) {
        CC5IC = CC5IC | 0x80;
      }
      DAT_00cd2d = 8;
    }
    return puVar25;
  }
  uVar24 = uVar28 - 2 & 7;
  if (*(short *)(&v_spark_q_time + uVar24) - (short)puVar25 < 0) goto LAB_0a1184;
  uVar32 = *(undefined2 *)(&v_spark_q_time + uVar24);
  *(ushort **)(&v_spark_q_time + uVar24) = puVar25;
  *(undefined2 *)(&v_spark_q_time + uVar28) = uVar32;
  uVar32 = *(undefined2 *)(&v_spark_q_id + uVar24);
  *(undefined2 *)(&v_spark_q_id + uVar24) = *(undefined2 *)(&v_spark_q_id + uVar28);
  *(undefined2 *)(&v_spark_q_id + uVar28) = uVar32;
  puVar25 = *(ushort **)(&v_spark_q_time + uVar24);
  uVar28 = uVar24;
  goto LAB_0a113a;
LAB_0a0a1c:
  if ((byte)uVar28 == v_spark_q_rd) {
    CCM6 = CCM6 & 0xfff | 0xe000;
    CC27 = puVar25;
    if ((puVar25 == T8) || ((short)puVar25 - (short)T8 < 0)) {
      SSCEIC = SSCEIC | 0x80;
    }
LAB_0a0a66:
    v_spark_q_wr = v_spark_q_wr + 2 & 7;
    cVar20 = (char)T0;
    if ((v_pwr_flags & 4) == 0) {
      bVar22 = cVar20 - 0x20;
    }
    else {
      bVar22 = cVar20 + 0xa4;
    }
    if ((char)bVar22 < '\0') {
      bVar22 = bVar22 + 0x78;
    }
    uVar24 = PSW;
    uVar29 = CCM1;
    if (bVar22 < 0x20) {
      DAT_00cd2c = 6;
      if ((v_pwr_flags & 4) == 0) {
        sVar23 = (short)&DAT_07003f;
        cVar30 = ' ';
      }
      else {
        sVar23 = (short)&DAT_070003;
        cVar30 = '\\';
      }
      CC7 = (ushort *)(sVar23 + 1);
      CCM1 = CCM1 & 0xfff | 0x6000;
      bVar22 = -(cVar30 - cVar20);
      if ((char)bVar22 < '\0') {
        bVar22 = bVar22 + 0x78;
      }
      if (0x1f < bVar22) {
        CC7IC = CC7IC | 0x80;
      }
    }
    else {
switchD_0a0736_caseD_6:
      CCM1 = uVar29;
      PSW = uVar24;
      if ((v_pwr_flags & 4) == 0) {
        cVar20 = (char)(((ushort)bRam070d2f << 4) >> 8);
        bVar22 = cVar20 + 0x40;
        cVar30 = ' ';
      }
      else {
        cVar20 = (char)(((ushort)bRam070d2f << 4) >> 8);
        bVar22 = cVar20 + 0x7c;
        cVar30 = '\\';
      }
      if (0x78 < bVar22) {
        bVar22 = bVar22 + 0x88;
      }
      CC7 = (ushort *)(ushort)bVar22;
      CCM1 = CCM1 & 0xfff | 0x6000;
      bVar22 = -(cVar30 - (char)T0);
      if ((char)bVar22 < '\0') {
        bVar22 = bVar22 + 0x78;
      }
      if ((byte)(cVar20 + 0x20U) <= bVar22) {
        CC7IC = CC7IC | 0x80;
      }
      DAT_00cd2c = 8;
    }
    return in_r4;
  }
  uVar24 = uVar28 - 2 & 7;
  if (*(short *)(&v_spark_q_time + uVar24) - (short)puVar25 < 0) goto LAB_0a0a66;
  uVar32 = *(undefined2 *)(&v_spark_q_time + uVar24);
  *(ushort **)(&v_spark_q_time + uVar24) = puVar25;
  *(undefined2 *)(&v_spark_q_time + uVar28) = uVar32;
  uVar32 = *(undefined2 *)(&v_spark_q_id + uVar24);
  *(undefined2 *)(&v_spark_q_id + uVar24) = *(undefined2 *)(&v_spark_q_id + uVar28);
  *(undefined2 *)(&v_spark_q_id + uVar28) = uVar32;
  puVar25 = *(ushort **)(&v_spark_q_time + uVar24);
  uVar28 = uVar24;
  goto LAB_0a0a1c;
switchD_0a0736_caseD_36:
  CCM1 = uVar29;
  PSW = uVar24;
  if ((byte)puVar25 == v_spark_q_rd) {
    CCM6 = CCM6 & 0xfff | 0xe000;
    CC27 = in_r2;
    if ((in_r2 == T8) || ((short)in_r2 - (short)T8 < 0)) {
      SSCEIC = SSCEIC | 0x80;
    }
LAB_0a034c:
    v_spark_q_wr = v_spark_q_wr + 2 & 7;
    cVar20 = (char)T0;
    if ((v_pwr_flags & 2) == 0) {
      bVar22 = cVar20 - 2;
    }
    else {
      bVar22 = cVar20 - 0x3e;
    }
    if ((char)bVar22 < '\0') {
      bVar22 = bVar22 + 0x78;
    }
    uVar24 = PSW;
    uVar29 = CCM1;
    if (bVar22 < 0x20) {
      DAT_00cd2b = 6;
      if ((v_pwr_flags & 2) == 0) {
        sVar23 = (short)&DAT_070021;
        cVar30 = '\x02';
      }
      else {
        sVar23 = (short)&DAT_07005d;
        cVar30 = '>';
      }
      CC6 = (ushort *)(sVar23 + 1);
      CCM1 = CCM1 & 0xf0ff | 0x600;
      bVar22 = -(cVar30 - cVar20);
      if ((char)bVar22 < '\0') {
        bVar22 = bVar22 + 0x78;
      }
      if (0x1f < bVar22) {
        CC6IC = CC6IC | 0x80;
      }
    }
    else {
LAB_0a03b4:
      CCM1 = uVar29;
      PSW = uVar24;
      if ((v_pwr_flags & 2) == 0) {
        cVar20 = (char)(((ushort)bRam070d2f << 4) >> 8);
        bVar22 = cVar20 + 0x20;
        bVar27 = cVar20 + 0x22;
        cVar20 = '\x02';
      }
      else {
        in_r2 = (ushort *)((ushort)(byte)((char)(((ushort)bRam070d2f << 4) >> 8) + 0x20) << 8);
code_r0x0a03c2:
        bVar22 = (byte)((ushort)in_r2 >> 8);
        bVar27 = bVar22 + 0x3e;
        cVar20 = '>';
      }
      if (0x78 < bVar27) {
        bVar27 = bVar27 + 0x88;
      }
      CC6 = (ushort *)(ushort)bVar27;
      CCM1 = CCM1 & 0xf0ff | 0x600;
      bVar27 = -(cVar20 - (char)T0);
      if ((char)bVar27 < '\0') {
        bVar27 = bVar27 + 0x78;
      }
      if (bVar22 <= bVar27) {
        CC6IC = CC6IC | 0x80;
      }
      DAT_00cd2b = 8;
    }
    return in_r4;
  }
  puVar31 = (ushort *)((ushort)(puVar25 + -1) & 7);
  if (*(short *)(&v_spark_q_time + ZEXT23(puVar31)) - (short)in_r2 < 0) goto LAB_0a034c;
  uVar32 = *(undefined2 *)(&v_spark_q_time + ZEXT23(puVar31));
  *(ushort **)(&v_spark_q_time + ZEXT23(puVar31)) = in_r2;
  *(undefined2 *)(&v_spark_q_time + ZEXT23(puVar25)) = uVar32;
  uVar32 = *(undefined2 *)(&v_spark_q_id + ZEXT23(puVar31));
  *(undefined2 *)(&v_spark_q_id + ZEXT23(puVar31)) =
       *(undefined2 *)(&v_spark_q_id + ZEXT23(puVar25));
  *(undefined2 *)(&v_spark_q_id + ZEXT23(puVar25)) = uVar32;
  in_r2 = *(ushort **)(&v_spark_q_time + ZEXT23(puVar31));
  puVar25 = puVar31;
  uVar24 = PSW;
  uVar29 = CCM1;
  goto switchD_0a0736_caseD_36;
switchD_0a0736_caseD_27:
  do {
    if (puVar25 == (ushort *)*in_r1 || puVar25 < (ushort *)*in_r1) {
      puVar25 = *(ushort **)((uint3)((ushort)in_r1 & 0x3fff) + 0x70000);
      in_r4 = in_r1;
    }
    in_r1 = in_r1 + 1;
    param_2 = (ushort *)((short)param_2 - 1);
  } while (param_2 != (ushort *)0x0);
  PSW = uVar24;
  CCM1 = uVar29;
  return (ushort *)((ushort)((short)in_r4 - (short)param_1) >> 1);
code_r0x0a0024:
  puVar11 = (undefined1 *)(*(short *)(DAT_00fcfe - 2) - *(short *)(DAT_00fcfe - 4));
  if ((undefined1 *)&DAT_070016 <= puVar11) {
    v_tooth_period = puVar11;
  }
  uVar34 = (ushort)v_coil_dwell._1_1_;
  uVar28 = (short)v_coil_dwell * 0x100;
  if ((0x48 < uVar34) && ((0x49 < uVar34 || (0x3dff < uVar28)))) {
    uVar34 = 0x49;
    uVar28 = 0x3e00;
  }
  uVar28 = (ushort)(CONCAT22(uVar34,uVar28) / ZEXT24(v_tooth_period));
  if (((PSW & 4) != 0) || (0x1dff < uVar28)) {
    uVar28 = 0x1e00;
  }
  uVar34 = (ushort)bRam070d2f * 0x10 + 0x2000;
  bVar22 = (byte)(uVar34 - uVar28 >> 8);
  if (uVar34 < uVar28) {
    bVar22 = 0;
  }
  if ((v_pwr_flags & 2) == 0) {
    puVar11 = (undefined1 *)((short)CC6 - 2);
  }
  else {
    puVar11 = (undefined1 *)((short)CC6 - 0x3e);
  }
  if ((short)puVar11 < 0) {
    puVar11 = puVar11 + 0x78;
  }
  if (bVar22 <= (byte)puVar11) {
LAB_0a01d8:
    if ((v_pwr_flags & 2) == 0) {
      puVar11 = (undefined1 *)(T0 + -2);
    }
    else {
      puVar11 = (undefined1 *)(T0 + -0x3e);
    }
    if ((short)puVar11 < 0) {
      puVar11 = puVar11 + 0x78;
    }
    uVar28 = (ushort)bRam070d2f << 4;
    bVar22 = (char)(uVar28 >> 8) + 0x21;
    uVar34 = CONCAT11(bVar22 - (byte)puVar11,(char)uVar28);
    if (bVar22 < (byte)puVar11) {
      uVar34 = uVar28 & 0xff;
    }
    puVar11 = (undefined1 *)
              (*(short *)((uint3)DAT_00fcfe + 0xfffe) - *(short *)((uint3)DAT_00fcfe + 0xfffc));
    if ((undefined1 *)&DAT_070016 <= puVar11) {
      v_tooth_period = puVar11;
    }
    if ((ushort)((uint)uVar34 * ZEXT24(v_tooth_period) >> 0x10) < 0x100) {
      puVar25 = (ushort *)CONCAT11(MDH,DAT_00fe0f);
    }
    else {
      puVar25 = (ushort *)0xffff;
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
    puVar31 = v_coil_dwell;
    unaff_r6 = CC15;
    if (unaff_r7 < v_coil_dwell) {
switchD_0a0736_caseD_a8:
      puVar31 = unaff_r7;
    }
    puVar16 = puVar25;
    if (puVar31 <= puVar25) {
      puVar16 = puVar31;
    }
    CC6 = (ushort *)(((short)puVar25 - (short)puVar16) + (short)unaff_r6);
    if ((DAT_00fd88 & 2) == 0) {
      CCM1 = uVar29 | 0xd00;
    }
    else {
      CCM1 = uVar29 | 0xe00;
      DAT_00fd88 = DAT_00fd88 | 0x200;
    }
    if ((CC6 != T1) && (-1 < (short)CC6 - (short)T1)) {
      DAT_00cd2b = 4;
      PSW = uVar24;
      return in_r4;
    }
    DAT_00cd2b = 4;
    PSW = uVar24;
    CC6IC = CC6IC | 0x80;
    return in_r4;
  }
  bVar22 = bVar22 - (byte)puVar11;
  if (bVar22 < 0x10) {
    if ((v_crk_flags2 & 0x100) == 0) {
      puVar25 = (ushort *)(ushort)bVar22;
      uVar28 = (short)CC6 + (short)puVar25;
      DAT_00cd2b = 2;
    }
    else {
      puVar25 = (ushort *)&DAT_070001;
      uVar28 = (short)CC6 + 1;
      DAT_00cd2b = 0x12;
    }
  }
  else {
    puVar25 = (ushort *)&DAT_070010;
    uVar28 = (short)CC6 + 0x10;
  }
  if ((short)&DAT_070077 + 1U < uVar28) {
    uVar28 = uVar28 - 0x78;
  }
  in_r2 = (ushort *)((short)CC6 - T0);
  CC6 = (ushort *)uVar28;
  uVar29 = uVar29 | 0x600;
switchD_0a0736_caseD_34:
  CCM1 = uVar29;
  in_r2 = (ushort *)-(short)in_r2;
  uVar34 = (ushort)((short)in_r2 < 0);
  uVar29 = CCM1;
switchD_0a0736_caseD_bb:
  CCM1 = uVar29;
  if ((bool)((byte)uVar34 & 1)) {
    in_r2 = in_r2 + 0x3c;
  }
  if (puVar25 <= in_r2) {
    PSW = uVar24;
    CC6IC = CC6IC | 0x80;
    return in_r4;
  }
  PSW = uVar24;
  return in_r4;
}


/* ---- disassembly ----
0a0000  scxt 0xfe10,#0xf304
0a0004  atomic #0x1
0a0006  bfldh 0xff10,#0xf0,#0x90
0a000a  bfldh 0xff54,#0xf,#0x0
0a000e  caseD_cb: scxt 0xff0e,#0x0
0a0012  push 0xfe0c
0a0014  push 0xfe0e
0a0016  mov r8,#0xcd2f
0a001a  caseD_eb: movbz r5,0xcd2b
0a001e  mov r5,[r5+#0xb670]
0a0022  jmpi cc_UC,[r5]
*/
