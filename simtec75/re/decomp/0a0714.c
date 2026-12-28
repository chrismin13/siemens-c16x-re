// ign_isr_cc7 @ 0a0714  (3016 bytes)

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Instruction at (ram,0x0a81de) overlaps instruction at (ram,0x0a81dc)
    */
/* WARNING: Removing unreachable block (ram,0x0a5c20) */
/* WARNING: Removing unreachable block (ram,0x0a941a) */
/* WARNING: Removing unreachable block (ram,0x0a08fc) */
/* WARNING: Removing unreachable block (ram,0x0a5efa) */
/* WARNING: Removing unreachable block (ram,0x0a5d6a) */
/* WARNING: Removing unreachable block (ram,0x0a5c54) */
/* WARNING: Removing unreachable block (ram,0x0a5e0c) */
/* WARNING: Removing unreachable block (ram,0x0a5f16) */
/* WARNING: Removing unreachable block (ram,0x0a5f28) */
/* WARNING: Removing unreachable block (ram,0x0a5ed4) */
/* WARNING: Removing unreachable block (ram,0x0a12f4) */
/* WARNING: Removing unreachable block (ram,0x0a5740) */
/* WARNING: Removing unreachable block (ram,0x0a57c4) */
/* WARNING: Removing unreachable block (ram,0x0a803c) */
/* WARNING: Removing unreachable block (ram,0x0a8142) */
/* WARNING: Removing unreachable block (ram,0x0a824c) */
/* WARNING: Removing unreachable block (ram,0x0a8228) */
/* WARNING: Removing unreachable block (ram,0x0a01e4) */
/* WARNING: Removing unreachable block (ram,0x0a7388) */
/* WARNING: Removing unreachable block (ram,0x0a7294) */
/* WARNING: Removing unreachable block (ram,0x0a7200) */
/* WARNING: Removing unreachable block (ram,0x0a7104) */
/* WARNING: Removing unreachable block (ram,0x0a7090) */
/* WARNING: Removing unreachable block (ram,0x0a6f70) */
/* WARNING: Removing unreachable block (ram,0x0a6e80) */
/* WARNING: Removing unreachable block (ram,0x0a6e6c) */
/* WARNING: Removing unreachable block (ram,0x0a6e94) */
/* WARNING: Removing unreachable block (ram,0x0a6eb2) */
/* WARNING: Removing unreachable block (ram,0x0a7132) */
/* WARNING: Removing unreachable block (ram,0x0a72de) */
/* WARNING: Removing unreachable block (ram,0x0a736c) */
/* WARNING: Removing unreachable block (ram,0x0a862e) */
/* WARNING: Removing unreachable block (ram,0x0a8888) */
/* WARNING: Removing unreachable block (ram,0x0a886e) */
/* WARNING: Removing unreachable block (ram,0x0a101c) */
/* WARNING: Removing unreachable block (ram,0x0a0bdc) */
/* WARNING: Removing unreachable block (ram,0x0a04bc) */
/* WARNING: Removing unreachable block (ram,0x0a7210) */
/* WARNING: Removing unreachable block (ram,0x0a721a) */
/* WARNING: Removing unreachable block (ram,0x0a7178) */
/* WARNING: Removing unreachable block (ram,0x0a7182) */
/* WARNING: Removing unreachable block (ram,0x0a7156) */
/* WARNING: Removing unreachable block (ram,0x0a6fcc) */
/* WARNING: Removing unreachable block (ram,0x0a5f58) */
/* WARNING: Removing unreachable block (ram,0x0a5db0) */
/* WARNING: Removing unreachable block (ram,0x0a5d84) */
/* WARNING: Removing unreachable block (ram,0x0a5e76) */
/* WARNING: Removing unreachable block (ram,0x0a88a2) */
/* WARNING: Removing unreachable block (ram,0x0a6f9a) */
/* WARNING: Removing unreachable block (ram,0x0a713c) */
/* WARNING: Removing unreachable block (ram,0x0a7334) */
/* WARNING: Switch with 1 destination removed at 0x0a1d2a : 256 cases all go to same destination */
/* WARNING: Type propagation algorithm not settling */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Makes the sparks of coil index 2 (cylinder 4, pin P2.7, state 0xCD2C, table 0x93686, spark angle
   0xCD30, coil-cut bit FD88.2). Compared instruction by instruction with ign_isr_cc4 09f8c0: same
   603 steps, only pin, flag, address and tooth numbers differ */

ushort * ign_isr_cc7(ushort *param_1,ushort *param_2,ushort *param_3,short param_4)

{
  ushort *puVar1;
  undefined2 *puVar2;
  byte *pbVar3;
  short sVar4;
  bool bVar5;
  ushort uVar6;
  ushort uVar7;
  ushort uVar8;
  undefined1 *puVar9;
  undefined1 *puVar10;
  undefined1 *puVar11;
  undefined1 *puVar12;
  undefined1 *puVar13;
  ushort **ppuVar14;
  undefined1 *puVar15;
  ushort *puVar16;
  ushort **ppuVar17;
  ushort *in_r1;
  byte *pbVar18;
  ushort *puVar19;
  ushort *in_r2;
  byte *pbVar20;
  byte *pbVar21;
  ushort *in_r3;
  byte bVar22;
  byte bVar23;
  char cVar24;
  undefined1 uVar25;
  byte bVar26;
  ushort *in_r4;
  byte bVar31;
  ushort *puVar27;
  ushort uVar28;
  short sVar29;
  undefined2 uVar30;
  char cVar32;
  ushort *unaff_r6;
  ushort *unaff_r7;
  ushort *puVar33;
  undefined2 uVar34;
  ushort *unaff_r9;
  ushort in_r10;
  ushort in_MDH;
  ushort in_MDL;
  ushort uVar35;
  int iVar36;
  ushort *puVar37;
  undefined4 uVar38;
  ushort *puStack_a;
  undefined1 auStack_8 [6];
  
  uVar6 = CCM1;
  uVar8 = PSW;
  uVar7 = v_tq_max;
  uVar38 = CONCAT22(DAT_00d0f8,DAT_00d0f6);
  __atomic(1);
  uVar28 = PSW & 0xfff;
  PSW = uVar28 | 0x9000;
  CCM1 = CCM1 & 0xfff;
  puVar16 = (ushort *)auStack_8;
  puVar10 = auStack_8;
  puVar11 = auStack_8;
  ppuVar14 = (ushort **)auStack_8;
  ppuVar17 = (ushort **)auStack_8;
  puVar15 = auStack_8;
  uVar34 = 0xcd30;
  puVar27 = *(ushort **)((uint3)DAT_00cd2c + 0x93686);
  bVar5 = puVar27 == (ushort *)0x0;
  uVar35 = (ushort)((short)puVar27 < 0) | (ushort)bVar5 << 3;
  bVar26 = (byte)puVar27;
  puVar12 = auStack_8;
  puVar9 = auStack_8;
  switch(DAT_00cd2c) {
  case 0:
    puVar11 = (undefined1 *)(*(short *)(DAT_00fcfe - 2) - *(short *)(DAT_00fcfe - 4));
    if ((undefined1 *)&DAT_070016 <= puVar11) {
      v_tooth_period = puVar11;
    }
    uVar28 = (ushort)v_coil_dwell._1_1_;
    uVar35 = (short)v_coil_dwell * 0x100;
    if ((0x48 < uVar28) && ((0x49 < uVar28 || (0x3dff < uVar35)))) {
      uVar28 = 0x49;
      uVar35 = 0x3e00;
    }
    in_MDL = (ushort)(CONCAT22(uVar28,uVar35) / ZEXT24(v_tooth_period));
    if ((uVar8 & 4) == 0) goto switchD_0a0736_caseD_b0;
LAB_0a078a:
    in_MDL = 0x1e00;
    goto LAB_0a078e;
  case 1:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 2:
    goto switchD_0a0736_caseD_2;
  case 3:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 4:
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
  case 0xcc:
    if ((ushort *)0x493e < in_r3) {
      in_r3 = (ushort *)0x493e;
    }
switchD_0a0736_caseD_8d:
    puVar27 = (ushort *)((short)in_r3 + (short)T8);
    uVar35 = (ushort)v_spark_q_wr;
    *(undefined2 *)(&v_spark_q_id + uVar35) = 4;
    *(ushort **)(&v_spark_q_time + uVar35) = puVar27;
    while ((byte)uVar35 != v_spark_q_rd) {
      uVar28 = uVar35 - 2 & 7;
      if (*(short *)(&v_spark_q_time + uVar28) - (short)puVar27 < 0) goto LAB_0a0a66;
      uVar34 = *(undefined2 *)(&v_spark_q_time + uVar28);
      *(ushort **)(&v_spark_q_time + uVar28) = puVar27;
      *(undefined2 *)(&v_spark_q_time + uVar35) = uVar34;
      uVar34 = *(undefined2 *)(&v_spark_q_id + uVar28);
      *(undefined2 *)(&v_spark_q_id + uVar28) = *(undefined2 *)(&v_spark_q_id + uVar35);
      *(undefined2 *)(&v_spark_q_id + uVar35) = uVar34;
      puVar27 = *(ushort **)(&v_spark_q_time + uVar28);
      uVar35 = uVar28;
    }
    CCM6 = CCM6 & 0xfff | 0xe000;
    CC27 = puVar27;
    if ((puVar27 == T8) || ((short)puVar27 - (short)T8 < 0)) {
      SSCEIC = SSCEIC | 0x80;
    }
LAB_0a0a66:
    v_spark_q_wr = v_spark_q_wr + 2 & 7;
    cVar24 = (char)T0;
    if ((v_pwr_flags & 4) == 0) {
      bVar26 = cVar24 - 0x20;
    }
    else {
      bVar26 = cVar24 + 0xa4;
    }
    if ((char)bVar26 < '\0') {
      bVar26 = bVar26 + 0x78;
    }
    if (bVar26 < 0x20) {
      if ((v_pwr_flags & 4) == 0) {
        sVar29 = (short)&DAT_07003f;
        cVar32 = ' ';
      }
      else {
        sVar29 = (short)&DAT_070003;
        cVar32 = '\\';
      }
      CCM1 = CCM1 & 0xfff | 0x6000;
      bVar26 = -(cVar32 - cVar24);
      if ((char)bVar26 < '\0') {
        bVar26 = bVar26 + 0x78;
      }
      if (bVar26 < 0x20) {
        DAT_00cd2c = 6;
        CC7 = (ushort *)(sVar29 + 1);
        return in_r4;
      }
      DAT_00cd2c = 6;
      CC7 = (ushort *)(sVar29 + 1);
      CC7IC = CC7IC | 0x80;
      return in_r4;
    }
switchD_0a0736_caseD_6:
    if ((v_pwr_flags & 4) == 0) {
      cVar24 = (char)(((ushort)DAT_070d30 << 4) >> 8);
      bVar26 = cVar24 + 0x40;
      cVar32 = ' ';
    }
    else {
      cVar24 = (char)(((ushort)DAT_070d30 << 4) >> 8);
      bVar26 = cVar24 + 0x7c;
      cVar32 = '\\';
    }
    if (0x78 < bVar26) {
      bVar26 = bVar26 + 0x88;
    }
    bVar31 = -(cVar32 - (char)T0);
    if ((char)bVar31 < '\0') {
      bVar31 = bVar31 + 0x78;
    }
    if ((byte)(cVar24 + 0x20U) <= bVar31) {
      CC7IC = CC7IC | 0x80;
    }
    DAT_00cd2c = 8;
    CC7 = (ushort *)(ushort)bVar26;
    CCM1 = CCM1 & 0xfff | 0x6000;
    return in_r4;
  case 5:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 6:
    goto switchD_0a0736_caseD_6;
  case 7:
    goto switchD_0a0736_caseD_7;
  case 8:
    puVar11 = (undefined1 *)(*(short *)(DAT_00fcfe - 2) - *(short *)(DAT_00fcfe - 4));
    uVar35 = (ushort)(puVar11 < 0x16) << 1;
  case 0xd2:
    if (!(bool)((byte)(uVar35 >> 1) & 1)) {
      v_tooth_period = puVar11;
    }
    uVar35 = DAT_00f6fa;
    if ((v_pwr_flags & 0x20) != 0) {
      T3CON = T3CON & 0xffbf;
      puVar11 = v_t1_ovf;
      if ((short)T1 < 0) {
        if ((-1 - (short)T1 < 0) && (__atomic(2), (T1IC & 0x80) == 0)) {
          puVar11 = v_t1_ovf + -1;
        }
      }
      else {
        __atomic(2);
        if ((T1IC & 0x80) != 0) {
          puVar11 = v_t1_ovf + 1;
        }
      }
      uVar35 = (short)T1 - (short)DAT_00f70c;
      puVar11 = puVar11 + (-(ushort)(T1 < DAT_00f70c) - (short)DAT_00f70e);
      if ((puVar11 < DAT_00f710 || puVar11 == DAT_00f710 && uVar35 < T3) ||
         (((short)puVar11 - (short)DAT_00f710 == (ushort)(uVar35 < T3) && (uVar35 - T3 < 0x38)))) {
        v_pwr_flags = v_pwr_flags & 0xfbff;
        uVar35 = 0x8000;
      }
      else {
        uVar35 = ((v_pwr_flags & 0x400) >> 10 ^ 1) << 0xf;
        v_pwr_flags = v_pwr_flags | 0x400;
      }
      if ((DAT_00f710 == (undefined1 *)0x0) && ((T3 & 0x8000) == 0)) {
        uVar35 = uVar35 | T3;
      }
      else {
        uVar35 = uVar35 | 0x7fff;
      }
      if ((v_pwr_flags & 4) == 0) {
        DAT_00f6f6 = uVar35;
        uVar35 = DAT_00f6fa;
      }
    }
    DAT_00f6fa = uVar35;
    sVar29 = T0;
    if (T0 == 0) {
      sVar29 = 0x78;
    }
    sVar29 = sVar29 - (short)CC7;
    if (sVar29 == 0) {
      puVar11 = v_tooth_period +
                (short)((uint)(ushort)((short)in_r3 << 8) * ZEXT24(v_tooth_period) >> 0x10);
    }
    else {
      if (sVar29 < 0) {
        sVar29 = sVar29 + 0x78;
      }
      if (sVar29 == 1) {
        puVar11 = (undefined1 *)((uint)(ushort)((short)in_r3 << 8) * ZEXT24(v_tooth_period) >> 0x10)
        ;
      }
      else {
        puVar11 = (undefined1 *)0x0;
      }
    }
    CC7 = (ushort *)(puVar11 + (short)CC15);
    if ((DAT_00fd88 & 0x400) == 0) {
      CCM1 = CCM1 | 0xd000;
    }
    else {
      CCM1 = CCM1 | 0xe000;
    }
    if ((CC7 == T1) || ((short)CC7 - (short)T1 < 0)) {
      CC7IC = CC7IC | 0x80;
    }
    DAT_00cd2c = 10;
    return in_r4;
  case 9:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 10:
    P2 = P2 & 0xff7f;
    bVar26 = v_coil_on_bits & 0xfb;
    v_coil_on_bits = v_coil_on_bits & 0xfb;
    if (bVar26 == 0) {
      T2CON = 0;
    }
    v_pwr_flags = v_pwr_flags & 0xffbf;
    if ((DAT_00fd88 & 0x4000) != 0) {
      DAT_00fd88 = DAT_00fd88 & 0xbfff;
      uVar28 = (ushort)v_spark_q_rd;
      sVar29 = *(short *)(&v_spark_q_id + uVar28);
      uVar35 = uVar28;
      while (sVar29 != 4) {
        uVar35 = uVar35 + 2 & 7;
        uVar34 = *(undefined2 *)(&v_spark_q_time + uVar35);
        *(undefined2 *)(&v_spark_q_time + uVar35) = *(undefined2 *)(&v_spark_q_time + uVar28);
        *(undefined2 *)(&v_spark_q_time + uVar28) = uVar34;
        sVar29 = *(short *)(&v_spark_q_id + uVar35);
        *(undefined2 *)(&v_spark_q_id + uVar35) = *(undefined2 *)(&v_spark_q_id + uVar28);
        *(short *)(&v_spark_q_id + uVar28) = sVar29;
      }
      *(ushort **)(&v_spark_q_time + uVar28) = T8;
      SSCEIC = SSCEIC | 0x80;
    }
    if (((DAT_00fd88 & 0x400) == 0) && ((v_pwr_flags & 0x200) != 0)) {
      DAT_00cd37 = 0;
      in_r3 = T1;
      goto switchD_0a0736_caseD_c;
    }
    if ((DAT_00fd88 & 0x400) != 0) goto switchD_0a0736_caseD_e;
    T3 = 0;
    DAT_00f710 = (undefined1 *)0x0;
    v_pwr_flags = v_pwr_flags | 0x40;
    unaff_r9 = T1;
    if (-1 < (short)T1) {
      __atomic(2);
      puVar12 = v_t1_ovf;
      goto switchD_0a0736_caseD_be;
    }
    DAT_00f70e = v_t1_ovf;
    if ((-1 - (short)T1 < 0) && (__atomic(2), (T1IC & 0x80) == 0)) {
      DAT_00f70e = v_t1_ovf + -1;
    }
    goto LAB_0a0ce0;
  case 0xb:
    goto switchD_0a0736_caseD_b;
  case 0xc:
switchD_0a0736_caseD_c:
    P2 = P2 & 0xff7f;
    DAT_00fd88 = DAT_00fd88 & 0xbfff;
    bVar26 = v_coil_on_bits & 0xfb;
    v_coil_on_bits = v_coil_on_bits & 0xfb;
    if (bVar26 == 0) {
      T2CON = 0;
    }
    if ((((v_pwr_flags & 0x200) != 0) &&
        (DAT_00cd37 = DAT_00cd37 + 1, DAT_00cd37 <= (byte)USHORT_09370e)) &&
       ((ushort)((short)T1 - (short)in_r3) < 0x2bf2)) {
      if ((v_pwr_flags & 4) == 0) {
        bVar26 = -(' ' - (char)T0);
        if ((char)bVar26 < '\0') {
          bVar26 = bVar26 + 0x78;
        }
      }
      else {
        bVar26 = -('\\' - (char)T0);
        if ((char)bVar26 < '\0') {
          bVar26 = bVar26 + 0x78;
        }
      }
      if (bVar26 < (byte)(prog_crk_cfg._1_1_ + 0x2dU)) {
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
  case 0xc0:
    goto switchD_0a0736_caseD_e;
  case 0xd:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xe:
    goto switchD_0a0736_caseD_e;
  case 0xf:
    v_ign_retard_lim = (char)param_1;
    return in_r4;
  case 0x10:
    if (((v_pwr_flags & 0x200) != 0) && ((ushort)((short)T1 - (short)in_r3) < 0x2bf2)) {
      if ((v_pwr_flags & 4) == 0) {
        bVar26 = -(' ' - (char)T0);
        if ((char)bVar26 < '\0') {
          bVar26 = bVar26 + 0x78;
        }
      }
      else {
        bVar26 = -('\\' - (char)T0);
        if ((char)bVar26 < '\0') {
          bVar26 = bVar26 + 0x78;
        }
      }
      if (bVar26 < (byte)(prog_crk_cfg._1_1_ + 0x2dU)) {
        if (v_coil_on_bits == 0) {
          T2 = 0x2e;
          T2CON = 0xdc;
          DAT_00f716 = T1;
        }
        CC7 = (ushort *)((short)CC7 + v_coil_dwell_cold);
        if ((CC7 != T1) && (-1 < (short)CC7 - (short)T1)) {
          DAT_00cd2c = 0xc;
          v_coil_on_bits = v_coil_on_bits | 4;
          DAT_00fd88 = DAT_00fd88 | 0x4000;
          CCM1 = CCM1 | 0xd000;
          P2 = P2 | 0x80;
          return in_r4;
        }
        DAT_00cd2c = 0xc;
        v_coil_on_bits = v_coil_on_bits | 4;
        DAT_00fd88 = DAT_00fd88 | 0x4000;
        CCM1 = CCM1 | 0xd000;
        CC7IC = CC7IC | 0x80;
        P2 = P2 | 0x80;
        return in_r4;
      }
    }
    P2 = P2 & 0xff7f;
    goto switchD_0a0736_caseD_e;
  case 0x11:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x12:
    puVar11 = (undefined1 *)(*(short *)(DAT_00fcfe - 2) - *(short *)(DAT_00fcfe - 4));
    if ((undefined1 *)&DAT_070016 <= puVar11) {
      v_tooth_period = puVar11;
    }
    uVar28 = (ushort)v_coil_dwell._1_1_;
    uVar35 = (short)v_coil_dwell * 0x100;
    if ((0x48 < uVar28) && ((0x49 < uVar28 || (0x3dff < uVar35)))) {
      uVar28 = 0x49;
      uVar35 = 0x3e00;
    }
    unaff_r6 = (ushort *)(ushort *)(CONCAT22(uVar28,uVar35) / ZEXT24(v_tooth_period));
    if (((uVar8 & 4) != 0) || ((ushort *)0x1dff < unaff_r6)) {
      unaff_r6 = (ushort *)0x1e00;
    }
  case 0xd8:
    if ((v_pwr_flags & 4) == 0) {
      puVar27 = CC7 + -0x10;
    }
    else {
      puVar27 = CC7 + -0x2e;
    }
    if ((short)puVar27 < 0) {
      puVar27 = puVar27 + 0x3c;
    }
    puVar33 = (ushort *)((ushort)DAT_070d30 * 0x10 + 0x2000);
    bVar26 = (byte)((ushort)((short)puVar33 - (short)unaff_r6) >> 8);
    if (puVar33 < unaff_r6) {
      bVar26 = 0;
    }
    if ((byte)puVar27 < bVar26) {
      uVar35 = (short)CC7 + 1;
      if ((short)&DAT_070077 + 1U < uVar35) {
        uVar35 = (short)CC7 - 0x77;
      }
      sVar29 = -((short)CC7 - T0);
      if (sVar29 < 0) {
        sVar29 = sVar29 + 0x78;
      }
      if (sVar29 == 0) {
        CC7 = (ushort *)uVar35;
        CCM1 = CCM1 | 0x6000;
        return in_r4;
      }
      CC7 = (ushort *)uVar35;
      CCM1 = CCM1 | 0x6000;
      CC7IC = CC7IC | 0x80;
      return in_r4;
    }
    goto switchD_0a0736_caseD_2;
  case 0x13:
switchD_0a0736_caseD_7:
    pbVar18 = (byte *)((short)param_1 + 1);
    pbVar3 = (byte *)((short)param_1 +
                     (ushort)*(byte *)((uint3)((ushort)param_1 & 0x3fff) + 0x70000));
    bVar26 = (byte)param_3;
    pbVar21 = pbVar3;
    if ((bVar26 < *pbVar3) && (pbVar21 = pbVar18, bVar26 != *pbVar18 && *pbVar18 <= bVar26)) {
      do {
        pbVar20 = pbVar3;
        pbVar3 = pbVar20 + -1;
      } while (bVar26 < *pbVar3);
      pbVar21 = pbVar3;
      if (bVar26 != *pbVar3) {
        puVar27 = (ushort *)
                  (ushort)(byte)(*(char *)((uint3)((ushort)pbVar20 & 0x3fff) + 0x70000) - *pbVar3);
        v_lib_axis_a_idx = (char)pbVar3 - (char)pbVar18;
        v_lib_axis_a_frac = (short)(((uint)(byte)(bVar26 - *pbVar3) << 0x10) / ZEXT24(puVar27));
        DPP0 = 0x1c;
        return puVar27;
      }
    }
    v_lib_axis_a_idx = (char)pbVar21 - (char)pbVar18;
    v_lib_axis_a_frac = 0;
    DPP0 = 0x1c;
    return param_3;
  case 0x14:
    P2 = P2 & 0xff7f;
    return in_r4;
  case 0x15:
    if (((((v_can_rx_flags & 0x100) == 0) && ((v_can_rx_flags & 0x200) == 0)) ||
        (unaff_r9 != (ushort *)0x0)) ||
       ((((v_drv_misc_flags & 1) != 0 || ((v_flt_active_50 & 0x100) != 0)) ||
        (((v_flt_active_50 & 0x40) != 0 ||
         ((c_mon_ext_tq_ubatt_min < (byte)unaff_r7 && ((v_flt_active_50 & 4) != 0)))))))) {
      puVar27 = (ushort *)mon_cnt_inc(0xc79a,0xc79f,c_mon_esp_step,c_mon_esp_limit);
      if ((PSW & 0x40) != 0) {
        v_can_flags = v_can_flags | 0x100;
        v_mon_faults_cpl = v_mon_faults_cpl & 0xdfff;
      }
    }
    else {
      puVar27 = (ushort *)mon_cnt_dec(0xc79a,0xc79f);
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
      bVar26 = DAT_00c782;
      bVar31 = c_mon_tcu_timeout;
      if ((DAT_00c7a6 == DAT_00c782) && (bVar26 = DAT_00c7a6, bVar31 = DAT_00c7a5, DAT_00c7a5 != 0))
      {
        bVar31 = DAT_00c7a5 - 1;
      }
      DAT_00c7a9 = ~bVar26;
      DAT_00c7a8 = ~bVar31;
      uVar35 = v_mon_faults_cpl2 & 1 ^ 1;
      PSW = PSW & 0xffbf | uVar35 << 6;
      if ((bool)(((byte)(v_can_flags >> 8) & 8) >> 3 ^ (byte)uVar35)) {
        v_mon_status = v_mon_status | 0x80;
        DAT_00fdfe = DAT_00fdfe & 0xf7ff;
      }
      DAT_00c7a5 = bVar31;
      DAT_00c7a6 = bVar26;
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
      uVar35 = v_mon_faults_cpl >> 0xf ^ 1;
      PSW = PSW & 0xffbf | uVar35 << 6;
      if ((bool)(((byte)(v_can_flags >> 8) & 2) >> 1 ^ (byte)uVar35)) {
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
      puVar33 = (ushort *)lib_s16_max0(DAT_00d13c);
      puVar27 = (ushort *)lib_s16_max0(DAT_00d13a);
      if (puVar27 < puVar33) {
        v_mon_tcu_tq_inc = (byte)((ushort)puVar33 >> 6);
      }
      else {
        v_mon_tcu_tq_inc = (byte)((ushort)puVar27 >> 6);
      }
      DAT_00c7a2 = ~v_mon_tcu_tq_inc;
      if (DAT_00c7a5 != (byte)~DAT_00c7a8) {
        v_mon_status = v_mon_status | 0x80;
        DAT_00fdfe = DAT_00fdfe & 0xf7ff;
      }
      uVar28 = v_mon_faults_cpl >> 0xf ^ 1;
      uVar35 = PSW & 0xffbf;
      PSW = uVar35 | uVar28 << 6;
      bVar26 = (byte)(v_can_flags >> 8);
      if ((bool)((bVar26 & 2) >> 1 ^ (byte)uVar28)) {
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
        uVar28 = v_mon_faults_cpl2 & 1 ^ 1;
        PSW = uVar35 | uVar28 << 6;
        if ((bool)((bVar26 & 8) >> 3 ^ (byte)uVar28)) {
          v_mon_status = v_mon_status | 0x80;
          DAT_00fdfe = DAT_00fdfe & 0xf7ff;
        }
        if ((((((DAT_00fd30 & 0x1000) == 0) && ((v_can_flags & 0x800) == 0)) && (DAT_00c7a5 != 0))
            && (((DAT_00fd2e & 0x800) != 0 || ((DAT_00fd2e & 0x1000) != 0)))) &&
           ((((v_flt_active_50 & 0x80) == 0 && ((v_flt_active_50 & 0x10) == 0)) &&
            (((byte)unaff_r7 <= c_mon_ext_tq_ubatt_min || ((v_flt_active_50 & 4) == 0)))))) {
          puVar27 = (ushort *)mon_cnt_dec(0xc7a4,0xc7a7);
        }
        else {
          puVar27 = (ushort *)mon_cnt_inc(0xc7a4,0xc7a7,c_mon_tcu_step,c_mon_tcu_limit);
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
    return puVar27;
  case 0x16:
    puVar11 = (undefined1 *)(*(short *)(DAT_00fcfe - 2) - *(short *)(DAT_00fcfe - 4));
    if ((undefined1 *)&DAT_070016 <= puVar11) {
      v_tooth_period = puVar11;
    }
    uVar28 = (ushort)v_coil_dwell._1_1_;
    uVar35 = (short)v_coil_dwell * 0x100;
    if ((0x48 < uVar28) && ((0x49 < uVar28 || (0x3dff < uVar35)))) {
      uVar28 = 0x49;
      uVar35 = 0x3e00;
    }
    in_r4 = (ushort *)(ushort *)(CONCAT22(uVar28,uVar35) / ZEXT24(v_tooth_period));
    if ((uVar8 & 4) == 0) goto code_r0x0a0ea8;
LAB_0a0eae:
    in_r4 = (ushort *)0x1e00;
    goto LAB_0a0eb2;
  case 0x17:
  case 0x18:
    goto switchD_0a0736_caseD_18;
  case 0x19:
    goto switchD_0a0736_caseD_19;
  case 0x1a:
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
    uVar35 = (short)((uint)v_ign_dwell_factor * ZEXT24(in_r4) >> 0x10) * 2;
    if (0x493e < uVar35) {
      uVar35 = 0x493e;
    }
    puVar27 = (ushort *)(uVar35 + (short)T8);
    uVar35 = (ushort)v_spark_q_wr;
    *(undefined2 *)(&v_spark_q_id + uVar35) = 6;
    *(ushort **)(&v_spark_q_time + uVar35) = puVar27;
    while ((byte)uVar35 != v_spark_q_rd) {
      uVar28 = uVar35 - 2 & 7;
      if (*(short *)(&v_spark_q_time + uVar28) - (short)puVar27 < 0) goto LAB_0a1184;
      uVar34 = *(undefined2 *)(&v_spark_q_time + uVar28);
      *(ushort **)(&v_spark_q_time + uVar28) = puVar27;
      *(undefined2 *)(&v_spark_q_time + uVar35) = uVar34;
      uVar34 = *(undefined2 *)(&v_spark_q_id + uVar28);
      *(undefined2 *)(&v_spark_q_id + uVar28) = *(undefined2 *)(&v_spark_q_id + uVar35);
      *(undefined2 *)(&v_spark_q_id + uVar35) = uVar34;
      puVar27 = *(ushort **)(&v_spark_q_time + uVar28);
      uVar35 = uVar28;
    }
    CCM6 = CCM6 & 0xfff | 0xe000;
    CC27 = puVar27;
    if ((puVar27 == T8) || ((short)puVar27 - (short)T8 < 0)) {
      SSCEIC = SSCEIC | 0x80;
    }
LAB_0a1184:
    v_spark_q_wr = v_spark_q_wr + 2 & 7;
    cVar24 = (char)T0;
    if ((v_pwr_flags & 8) == 0) {
      bVar26 = cVar24 - 0x3e;
    }
    else {
      bVar26 = cVar24 - 2;
    }
    if ((char)bVar26 < '\0') {
      bVar26 = bVar26 + 0x78;
    }
    if (bVar26 < 0x20) {
      if ((v_pwr_flags & 8) == 0) {
        bVar26 = 0x5e;
        cVar32 = '>';
      }
      else {
        bVar26 = 0x22;
        cVar32 = '\x02';
      }
      puVar27 = (ushort *)CONCAT11(bVar26,(char)puVar27);
      CCM1 = CCM1 & 0xff9f | 0xf0;
      bVar31 = -(cVar32 - cVar24);
      if ((char)bVar31 < '\0') {
        bVar31 = bVar31 + 0x78;
      }
      if (bVar31 < 0x20) {
        DAT_00cd2d = 6;
        CC5 = (ushort *)(ushort)bVar26;
        return puVar27;
      }
      DAT_00cd2d = 6;
      CC5 = (ushort *)(ushort)bVar26;
      CC5IC = CC5IC | 0x80;
      return puVar27;
    }
  case 0x1c:
    if ((v_pwr_flags & 8) == 0) {
      in_r4 = (ushort *)
              CONCAT11((char)(((ushort)DAT_070d30 << 4) >> 8) + ' ',(char)((ushort)DAT_070d30 << 4))
      ;
switchD_0a0736_caseD_b:
      bVar26 = (byte)((ushort)in_r4 >> 8);
      puVar27 = (ushort *)CONCAT11(bVar26 + 0x3e,(char)in_r4);
      cVar24 = '>';
    }
    else {
      cVar24 = (char)(((ushort)DAT_070d30 << 4) >> 8);
      bVar26 = cVar24 + 0x20;
      puVar27 = (ushort *)CONCAT11(cVar24 + '\"',(char)((ushort)DAT_070d30 << 4));
      cVar24 = '\x02';
    }
    bVar31 = (byte)((ushort)puVar27 >> 8);
    if (0x78 < bVar31) {
      puVar27 = (ushort *)CONCAT11(bVar31 + 0x88,(char)puVar27);
    }
    bVar31 = -(cVar24 - (char)T0);
    if ((char)bVar31 < '\0') {
      bVar31 = bVar31 + 0x78;
    }
    if (bVar26 <= bVar31) {
      CC5IC = CC5IC | 0x80;
    }
    DAT_00cd2d = 8;
    CC5 = (ushort *)((ushort)puVar27 >> 8);
    CCM1 = CCM1 & 0xff9f | 0xf0;
    return puVar27;
  case 0x1b:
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
  case 0x1d:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x1e:
    puVar11 = (undefined1 *)(*(short *)(DAT_00fcfe - 2) - *(short *)(DAT_00fcfe - 4));
    if ((undefined1 *)&DAT_070016 <= puVar11) {
      v_tooth_period = puVar11;
    }
    uVar35 = v_coil_burn_time;
    if ((v_pwr_flags & 0x40) != 0) {
      T3CON = T3CON & 0xffbf;
      puVar11 = v_t1_ovf;
      if ((short)T1 < 0) {
        if ((-1 - (short)T1 < 0) && (__atomic(2), (T1IC & 0x80) == 0)) {
          puVar11 = v_t1_ovf + -1;
        }
      }
      else {
        __atomic(2);
        if ((T1IC & 0x80) != 0) {
          puVar11 = v_t1_ovf + 1;
        }
      }
      uVar35 = (short)T1 - (short)DAT_00f70c;
      puVar11 = puVar11 + (-(ushort)(T1 < DAT_00f70c) - (short)DAT_00f70e);
      if ((puVar11 < DAT_00f710 || puVar11 == DAT_00f710 && uVar35 < T3) ||
         (((short)puVar11 - (short)DAT_00f710 == (ushort)(uVar35 < T3) && (uVar35 - T3 < 0x38)))) {
        v_pwr_flags = v_pwr_flags & 0xfbff;
        uVar28 = 0x8000;
      }
      else {
        uVar28 = ((v_pwr_flags & 0x400) >> 10 ^ 1) << 0xf;
        v_pwr_flags = v_pwr_flags | 0x400;
      }
      if ((DAT_00f710 == (undefined1 *)0x0) && ((T3 & 0x8000) == 0)) {
        uVar28 = uVar28 | T3;
      }
      else {
        uVar28 = uVar28 | 0x7fff;
      }
      uVar35 = uVar28;
      if ((v_pwr_flags & 8) == 0) {
        uVar35 = v_coil_burn_time;
        DAT_00f6f8 = uVar28;
      }
    }
    v_coil_burn_time = uVar35;
    sVar29 = T0;
    if (T0 == 0) {
      sVar29 = 0x78;
    }
    sVar29 = sVar29 - (short)CC5;
    if (sVar29 == 0) {
      in_r4 = (ushort *)((short)in_r4 << 8);
      puVar11 = v_tooth_period + (short)(ZEXT24(in_r4) * ZEXT24(v_tooth_period) >> 0x10);
    }
    else {
      if (sVar29 < 0) {
        sVar29 = sVar29 + 0x78;
      }
      if (sVar29 == 1) {
        in_r4 = (ushort *)((short)in_r4 << 8);
        puVar11 = (undefined1 *)(ZEXT24(in_r4) * ZEXT24(v_tooth_period) >> 0x10);
      }
      else {
        puVar11 = (undefined1 *)0x0;
      }
    }
    CC5 = (ushort *)(puVar11 + (short)CC15);
    if ((DAT_00fd88 & 0x800) == 0) {
      uVar6 = uVar6 & 0xf2f;
    }
    else {
      uVar6 = uVar6 & 0xf1f;
    }
    CCM1 = uVar6 | 0xf0;
    if ((CC5 == T1) || ((short)CC5 - (short)T1 < 0)) {
      CC5IC = CC5IC | 0x80;
    }
    DAT_00cd2d = 10;
    return in_r4;
  case 0x1f:
    DAT_00fef0 = in_MDL;
    if (-1 < (short)in_MDL) {
      return param_1;
    }
    if (((ushort)param_1 & 0x100) != 0) {
      return (ushort *)&c_variant_id_lo;
    }
    return (ushort *)&c_variant_id_hi;
  case 0x20:
    P2 = P2 & 0xffdf;
    bVar26 = v_coil_on_bits & 0xf7;
    v_coil_on_bits = v_coil_on_bits & 0xf7;
    if (bVar26 == 0) {
      T2CON = 0;
    }
    v_pwr_flags = v_pwr_flags & 0xff7f;
    if ((DAT_00fd88 & 0x8000) != 0) {
      DAT_00fd88 = DAT_00fd88 & 0x7fff;
      uVar28 = (ushort)v_spark_q_rd;
      sVar29 = *(short *)(&v_spark_q_id + uVar28);
      uVar35 = uVar28;
      while (sVar29 != 6) {
        uVar35 = uVar35 + 2 & 7;
        uVar34 = *(undefined2 *)(&v_spark_q_time + uVar35);
        *(undefined2 *)(&v_spark_q_time + uVar35) = *(undefined2 *)(&v_spark_q_time + uVar28);
        *(undefined2 *)(&v_spark_q_time + uVar28) = uVar34;
        in_r4 = *(ushort **)(&v_spark_q_id + uVar28);
        sVar29 = *(short *)(&v_spark_q_id + uVar35);
        *(ushort **)(&v_spark_q_id + uVar35) = in_r4;
        *(short *)(&v_spark_q_id + uVar28) = sVar29;
      }
      *(ushort **)(&v_spark_q_time + uVar28) = T8;
      SSCEIC = SSCEIC | 0x80;
    }
    if (((DAT_00fd88 & 0x800) == 0) && ((v_pwr_flags & 0x200) != 0)) {
      DAT_00cd38 = 0;
      in_r4 = T1;
      goto switchD_0a0736_caseD_22;
    }
    if ((DAT_00fd88 & 0x800) == 0) {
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
      goto switchD_0a0736_caseD_fc;
    }
    goto switchD_0a0736_caseD_24;
  case 0x21:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x22:
switchD_0a0736_caseD_22:
    P2 = P2 & 0xffdf;
    DAT_00fd88 = DAT_00fd88 & 0x7fff;
    bVar26 = v_coil_on_bits & 0xf7;
    v_coil_on_bits = v_coil_on_bits & 0xf7;
    if (bVar26 == 0) {
      T2CON = 0;
    }
    if ((((v_pwr_flags & 0x200) != 0) &&
        (DAT_00cd38 = DAT_00cd38 + 1, DAT_00cd38 <= (byte)USHORT_09370e)) &&
       ((ushort)((short)T1 - (short)in_r4) < 0x2bf2)) {
      if ((v_pwr_flags & 8) == 0) {
        bVar26 = -('>' - (char)T0);
        if ((char)bVar26 < '\0') {
          bVar26 = bVar26 + 0x78;
        }
      }
      else {
        bVar26 = -('\x02' - (char)T0);
        if ((char)bVar26 < '\0') {
          bVar26 = bVar26 + 0x78;
        }
      }
      if (bVar26 < (byte)(prog_crk_cfg._1_1_ + 0x2dU)) {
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
    goto switchD_0a0736_caseD_24;
  case 0x23:
    CC7 = in_r3;
    goto LAB_0a080a;
  case 0x24:
    goto switchD_0a0736_caseD_24;
  case 0x25:
    v_evap_state = 0;
    v_evap_substate = 0;
    DAT_00d022 = 0;
    DAT_00d036 = 0;
    puVar27 = (ushort *)obd_fault_heal(0x32);
    DAT_00fda4 = DAT_00fda4 & 0xfffb | ((v_flt_status_tmp & 2) >> 1) << 2;
    return puVar27;
  case 0x26:
    if (((v_pwr_flags & 0x200) != 0) && ((ushort)((short)T1 - (short)in_r4) < 0x2bf2)) {
      if ((v_pwr_flags & 8) == 0) {
        bVar26 = -('>' - (char)T0);
        if ((char)bVar26 < '\0') {
          bVar26 = bVar26 + 0x78;
        }
      }
      else {
        bVar26 = -('\x02' - (char)T0);
        if ((char)bVar26 < '\0') {
          bVar26 = bVar26 + 0x78;
        }
      }
      if (bVar26 < (byte)(prog_crk_cfg._1_1_ + 0x2dU)) {
        if (v_coil_on_bits == 0) {
          T2 = 0x2e;
          T2CON = 0xdc;
          DAT_00f718 = T1;
        }
        CC5 = (ushort *)((short)CC5 + v_coil_dwell_cold);
        CCM1 = uVar6 & 0xf2f | 0xf0;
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
  case 0x27:
    do {
      if (puVar27 == (ushort *)*in_r1 || puVar27 < (ushort *)*in_r1) {
        puVar27 = *(ushort **)((uint3)((ushort)in_r1 & 0x3fff) + 0x70000);
        in_r4 = in_r1;
      }
      in_r1 = in_r1 + 1;
      param_2 = (ushort *)((short)param_2 + -1);
    } while (param_2 != (ushort *)0x0);
    return (ushort *)((ushort)((short)in_r4 - (short)param_1) >> 1);
  case 0x28:
    puVar11 = (undefined1 *)(*(short *)(DAT_00fcfe - 2) - *(short *)(DAT_00fcfe - 4));
    if ((undefined1 *)&DAT_070016 <= puVar11) {
      v_tooth_period = puVar11;
    }
    uVar28 = (ushort)v_coil_dwell._1_1_;
    uVar35 = (short)v_coil_dwell * 0x100;
    if ((0x48 < uVar28) && ((0x49 < uVar28 || (0x3dff < uVar35)))) {
      uVar28 = 0x49;
      uVar35 = 0x3e00;
    }
    uVar35 = (ushort)(CONCAT22(uVar28,uVar35) / ZEXT24(v_tooth_period));
    if (((uVar8 & 4) != 0) || (0x1dff < uVar35)) {
      uVar35 = 0x1e00;
    }
    if ((v_pwr_flags & 8) == 0) {
      puVar27 = CC5 + -0x1f;
    }
    else {
      puVar27 = CC5 + -1;
    }
    if ((short)puVar27 < 0) {
      puVar27 = puVar27 + 0x3c;
    }
    uVar28 = (ushort)DAT_070d30 * 0x10 + 0x2000;
    bVar26 = (byte)(uVar28 - uVar35 >> 8);
    if (uVar28 < uVar35) {
      bVar26 = 0;
    }
    if ((byte)puVar27 < bVar26) {
      uVar35 = (short)CC5 + 1;
      if ((short)&DAT_070077 + 1U < uVar35) {
        uVar35 = (short)CC5 - 0x77;
      }
      CCM1 = uVar6 & 3999 | 0xf0;
      puVar27 = (ushort *)-((short)CC5 - T0);
      if ((short)puVar27 < 0) {
        puVar27 = puVar27 + 0x3c;
      }
      if (puVar27 == (ushort *)0x0) {
        CC5 = (ushort *)uVar35;
        return (ushort *)0x0;
      }
      CC5 = (ushort *)uVar35;
      CC5IC = CC5IC | 0x80;
      return puVar27;
    }
    goto switchD_0a0736_caseD_18;
  case 0x29:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x2a:
    P2 = P2 & 0xffdf;
    return in_r4;
  case 0x2b:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x2c:
    if (bVar26 != v_ign_state) {
      CC4IC = CC4IC | 0x80;
    }
    if ((v_pwr_flags & 0x100) == 0) {
      return in_r4;
    }
    if (bVar26 == DAT_00cd2c) {
      return in_r4;
    }
    CC7IC = CC7IC | 0x80;
    return in_r4;
  case 0x2d:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x2e:
    if (bVar26 != DAT_00cd2b) {
      CC6IC = CC6IC | 0x80;
    }
    if ((v_pwr_flags & 0x100) == 0) {
      return in_r4;
    }
    if (bVar26 == DAT_00cd2d) {
      return in_r4;
    }
    CC5IC = CC5IC | 0x80;
    return in_r4;
  case 0x2f:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x30:
    if (bVar26 != DAT_00cd2c) {
      CC7IC = CC7IC | 0x80;
    }
    if ((v_pwr_flags & 0x100) == 0) {
      return in_r4;
    }
    if (bVar26 == v_ign_state) {
      return in_r4;
    }
    CC4IC = CC4IC | 0x80;
    return in_r4;
  case 0x31:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x32:
    if (bVar26 != DAT_00cd2d) {
      CC5IC = CC5IC | 0x80;
    }
    if (((v_pwr_flags & 0x100) != 0) && (bVar26 != DAT_00cd2b)) {
      CC6IC = CC6IC | 0x80;
    }
    return in_r4;
  case 0x33:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x34:
  case 0x3a:
    goto switchD_0a0736_caseD_34;
  case 0x35:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x36:
  case 0x38:
    goto switchD_0a0736_caseD_36;
  case 0x37:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x39:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x3b:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x3c:
    if ((DAT_00fd88 & 0x1000) != 0) {
      CCM1 = CCM1 | 0xf;
      P2 = P2 & 0xffef;
      DAT_00fd88 = DAT_00fd88 & 0xefff;
      v_ign_state = 10;
      CC4IC = CC4IC | 0x80;
    }
    goto LAB_0a1636;
  case 0x3d:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x3e:
    if ((DAT_00fd88 & 0x2000) != 0) {
      CCM1 = uVar6 & 0xff;
      P2 = P2 & 0xffbf;
      DAT_00fd88 = DAT_00fd88 & 0xdfff;
      DAT_00cd2b = 10;
      CC6IC = CC6IC | 0x80;
    }
    goto LAB_0a1636;
  case 0x3f:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x40:
    if ((DAT_00fd88 & 0x4000) != 0) {
      P2 = P2 & 0xff7f;
      DAT_00fd88 = DAT_00fd88 & 0xbfff;
      DAT_00cd2c = 10;
      CC7IC = CC7IC | 0x80;
    }
    goto LAB_0a1636;
  case 0x41:
    do {
      *(ushort *)((uint3)((ushort)(in_r1 + 1) & 0x3fff) + 0x70000) = *puVar16;
      *(undefined1 *)((uint3)((ushort)(in_r1 + 2) & 0x3fff) + 0x70000) =
           *(undefined1 *)(puVar16 + 1);
      if ((*(byte *)((uint3)((ushort)(puVar27 + 1) & 0x3fff) + 0x70000) & 1) != 0) {
        *(ushort *)((uint3)((ushort)(in_r3 + 1) & 0x3fff) + 0x70000) = puVar16[2];
        *(ushort *)((uint3)((ushort)(in_r3 + 2) & 0x3fff) + 0x70000) = puVar16[3];
      }
      *(undefined2 *)((uint3)((ushort)in_r3 & 0x3fff) + 0x70000) = 0xe7ff;
      do {
        while( true ) {
          while( true ) {
            while( true ) {
              uVar35 = (ushort)C2IR;
              if (uVar35 == 0) {
                if (((ushort)unaff_r6 & 2) != 0) {
                  DAT_00f7d4 = 0;
                  v_sched_evt_overrun =
                       v_sched_evt_overrun & 0xefff |
                       v_sched_evt_overrun & 0x1000 | v_sched_evt_pend & 0x1000;
                  v_sched_evt_pend = v_sched_evt_pend & 0xefff | v_sched_evt_enable & 0x1000;
                }
                return in_r4;
              }
              if (uVar35 != 1) break;
              if ((bool)((byte)unaff_r6 & 1 ^ (byte)PSW & 1)) {
                uVar35 = (ushort)unaff_r6 & 1;
                unaff_r6 = (ushort *)((ushort)unaff_r6 & 0xfffe | 2 | C2CSR >> 0xf);
                if (uVar35 == 1) {
                  DAT_00f7d6 = DAT_00f7d6 | 4;
                }
                else {
                  DAT_00f7d6 = DAT_00f7d6 | 8;
                }
              }
            }
            sVar29 = uVar35 - 3;
            if (sVar29 < 0) {
              sVar29 = 0xe;
            }
            sVar4 = sVar29 * 0x10;
            in_r3 = (ushort *)(sVar4 + -0x11f0);
            *(undefined2 *)((uint3)((ushort)in_r3 & 0x3fff) + 0x70000) = 0xfffd;
            in_r4 = (ushort *)(0x8000 >> sVar29);
            if ((*(byte *)((uint3)(sVar4 + 0xee16U & 0x3fff) + 0x70000) & 8) != 0) break;
            DAT_00f7d6 = DAT_00f7d6 | 2;
            DAT_00f7da = DAT_00f7da | (ushort)in_r4;
            unaff_r6 = (ushort *)((ushort)unaff_r6 | 2);
          }
          puVar2 = *(undefined2 **)(sVar29 * 2 + -0x1872);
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
        puVar27 = (ushort *)*puVar2;
        *(ushort **)(sVar29 * 2 + -0x1872) = puVar27;
      } while (puVar27 == (ushort *)0x0);
      *(undefined2 *)((uint3)((ushort)in_r3 & 0x3fff) + 0x70000) = 0xfaff;
      *(undefined1 *)((uint3)((short)puVar27 + 0xbU & 0x3fff) + 0x70000) = 4;
      *(undefined1 *)((uint3)(sVar4 + 0xee17U & 0x3fff) + 0x70000) =
           *(undefined1 *)((short)puVar27 + 3);
      *(ushort *)((uint3)(sVar4 + 0xee18U & 0x3fff) + 0x70000) = puVar27[2];
      in_r1 = (ushort *)(sVar4 + -0x11e6);
      puVar16 = puVar27 + 4;
      *(ushort *)((uint3)((ushort)in_r1 & 0x3fff) + 0x70000) = puVar27[3];
    } while( true );
  case 0x42:
    if ((DAT_00fd88 & 0x8000) != 0) {
      CCM1 = CCM1 | 0xf0;
      P2 = P2 & 0xffdf;
      DAT_00fd88 = DAT_00fd88 & 0x7fff;
      DAT_00cd2d = 10;
      CC5IC = CC5IC | 0x80;
    }
LAB_0a1636:
    SSCEIC = SSCEIC & 0xff7f;
    uVar35 = v_spark_q_rd + 2 & 7;
    v_spark_q_rd = (byte)uVar35;
    if (v_spark_q_rd != v_spark_q_wr) {
      CC27 = *(ushort **)(uVar35 - 0x904);
      CCM6 = CCM6 & 0xfff | 0xe000;
      if ((CC27 == T8) || ((short)CC27 - (short)T8 < 0)) {
        SSCEIC = SSCEIC | 0x80;
      }
    }
    return in_r4;
  case 0x43:
    return (ushort *)0x7fff;
  case 0x44:
    DAT_00a000 = &puStack_a;
    SSCTB = DAT_070d78;
    v_ext_latch = v_ext_latch & 0xffdf;
    S0BG = 0x17;
    T6IC = T6IC | 0xc0;
    SSCEIC = (SSCEIC | 0xc0) & 0xffbf | 0xc0;
    SSCCON = SSCCON & 0x20e8 | 0xc67f;
    P3 = P3 & 0xdfff | 0x2000;
    DP3 = DP3 | 0x2000;
    return in_r4;
  case 0x45:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x46:
    if ((v_mon_status & 0x2000) != 0) {
      SSCTB = 0xff;
      S0BG = 0x2f;
      SSCTIC = SSCTIC | 0xc0;
      SSCEIC = (SSCEIC | 0xc0) & 0xffbf | 0xc0;
      SSCCON = SSCCON & 0x20b8 | 0xdf7f;
      return in_r4;
    }
    DAT_00a000 = (ushort **)&c_ign_postcut_passes;
    DAT_000307 = 0xf304;
    DAT_00cf14 = (char)((DAT_00f9ba & 0x3ff) >> 2);
    DAT_00fce2 = 0xcd7d;
    DAT_00fce4 = 0xcd86;
    v_ext_latch = v_ext_latch & 0xffbf;
    v_mon_status = v_mon_status | 0x200;
    S0BG = 0x2f;
    PECC0 = 0x309;
    PECC1 = 0x509;
    SSCTIC = 0xf9;
    SSCRIC = 0x78;
    SSCEIC = (SSCEIC | 0xc0) & 0xffbf | 0xc0;
    SSCCON = SSCCON & 0x20b8 | 0x9f7f;
    P3 = P3 | 0x100;
    DP3 = DP3 & 0xddff | 0x100;
    return in_r4;
  case 0x47:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x48:
    DAT_00a000 = &puStack_a;
    SSCTB = DAT_070d9d;
    v_ext_latch = v_ext_latch & 0xfff7;
    S0BG = 0x17;
    T6IC = T6IC | 0xc0;
    SSCEIC = (SSCEIC | 0xc0) & 0xffbf | 0xc0;
    SSCCON = SSCCON & 0x20f8 | 0xc67f;
    P3 = P3 & 0xdfff | 0x2000;
    DP3 = DP3 | 0x2000;
    return (ushort *)0xcd8f;
  case 0x49:
    iVar36 = lib_sub_sat_s32(in_MDL >> 8 | param_4 << 8,param_4 >> 8);
    puVar37 = (ushort *)(iVar36 >> 6);
    v_mon_tq_permitted = (ushort *)puVar37;
    puVar27 = v_mon_tq_permitted;
    if ((int)puVar37 < 1) {
      v_mon_tq_permitted = (ushort *)0x0;
    }
    else if ((short)(ushort)(v_mon_tq_permitted != (ushort *)0xffff) <=
             (short)((uint)puVar37 >> 0x10)) {
      v_mon_tq_permitted = (ushort *)0xffff;
    }
    DAT_00e5f2 = ~(ushort)v_mon_tq_permitted;
    v_mon_perm_tq_b = (byte)unaff_r9;
    DAT_00cba0 = ~(byte)unaff_r9;
    v_mon_perm_hold = 0;
    DAT_00cb9f = 0xff;
    v_mon_flow_cnt3 = v_mon_flow_cnt3 * '\x02';
    return puVar27;
  case 0x4a:
    DP3 = DP3 | 0x2000;
    S0BG = 0x17;
    SSCCON = SSCCON & 0x20f8 | 0xc67f;
    SSCEIC = (SSCEIC | 0xc0) & 0xffbf | 0xc0;
    P3 = P3 & 0xdfff | 0x2000;
    v_ext_latch = v_ext_latch & 0xffef;
    DAT_00a000 = &puStack_a;
  case 0xde:
    T6IC = T6IC | 0xc0;
    SSCTB = DAT_070db9;
    return (ushort *)0xcdab;
  case 0x4b:
    DAT_00c74a = (char)in_r1;
    if ((((DAT_00fd2c & 0x10) == 0) && ((DAT_00fd2c & 1) == 0)) &&
       (((DAT_00fd2a & 0x100) == 0 && (((DAT_00fd2c & 2) == 0 && ((DAT_00fd2a & 0x4000) == 0)))))) {
      DAT_00fd2a = DAT_00fd2a | 0x4000;
      uVar35 = DAT_00d0fc;
      if (DAT_00d0fc <= (ushort)(DAT_00f656 * 10)) {
        uVar35 = DAT_00f656 * 10;
      }
      DAT_00d0fa = lib_sub_sat_u16(c_ac_wot_time,uVar35);
    }
    if (DAT_00c749 != '\0') {
      DAT_00c749 = DAT_00c749 + -1;
    }
    if (DAT_00d0fa != 0) {
      DAT_00d0fa = DAT_00d0fa - 1;
    }
    if (DAT_00d0fe == 0) {
      uVar35 = DAT_00fd2c & 0xfffe;
      if (((DAT_00fd2c & 0x10) != 0) && (v_pedal_pos < c_ac_wot_ped_off)) {
        uVar35 = DAT_00fd2c & 0xffee;
      }
    }
    else {
      DAT_00d0fe = DAT_00d0fe + -1;
      uVar35 = DAT_00fd2c;
    }
    DAT_00fd2c = uVar35;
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
          (bVar26 = lib_split1d_u8(0x31eb,0x1d), bVar26 < v_pedal_pos)))))) &&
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
        uVar35 = DAT_00d0fa;
        if (DAT_00d0fa <= (ushort)(DAT_00f656 * 10)) {
          uVar35 = DAT_00f656 * 10;
        }
        DAT_00d0fc = lib_sub_sat_u16(c_ac_pullaway_time,uVar35);
      }
      if (DAT_00c74b != '\0') {
        DAT_00c74b = DAT_00c74b + -1;
      }
      if (DAT_00d0fc != 0) {
        DAT_00d0fc = DAT_00d0fc - 1;
      }
      if (DAT_00d100 == 0) {
        uVar35 = DAT_00fd2c & 0xfffd;
        uVar28 = DAT_00fd2c & 0x20;
        DAT_00fd2c = uVar35;
        if ((uVar28 != 0) &&
           ((bVar26 = lib_split1d_u8((short)&DAT_0731db,0x1d), v_pedal_pos < bVar26 ||
            (c_ac_pullaway_end_kmh < v_vehicle_speed)))) {
          DAT_00fd2c = DAT_00fd2c & 0xffdf;
        }
      }
      else {
        DAT_00d100 = DAT_00d100 + -1;
      }
      if (((((DAT_00fd2a & 0x8000) != 0) && (v_vehicle_speed < c_ac_pullaway_end_kmh)) &&
          (bVar26 = lib_split1d_u8((short)&DAT_0731db,0x1d), v_pedal_pos < bVar26)) &&
         ((DAT_00c74c == '\0' && (DAT_00c74b == '\0')))) {
        DAT_00c74b = c_ac_pullaway_hold;
      }
      bVar26 = lib_split1d_u8((short)&DAT_0731db,0x1d);
      if (((v_pedal_pos < bVar26) || (c_ac_pullaway_end_kmh < v_vehicle_speed)) &&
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
      uVar35 = v_ac_flags & 0xfdff;
      if ((((c_ac_lowspd_wot_iat < v_iat) || (c_ac_lowspd_wot_pac < v_ac_pressure)) &&
          (v_vehicle_speed < c_ac_lowspd_wot_kmh)) &&
         ((c_ac_lowspd_wot_ped < v_pedal_pos && (v_rpm32 < c_ac_lowspd_wot_rpm32)))) {
        uVar28 = v_ac_flags & 0x40;
        v_ac_flags = uVar35;
        if (uVar28 == 0) {
          DAT_00fd2a = DAT_00fd2a | 0x200;
          DAT_00f64c = (ushort)c_ac_lowspd_wot_time;
          v_ac_flags = uVar35 | 0x40;
        }
      }
      else {
        v_ac_flags = uVar35;
        if ((DAT_00fd2a & 0x200) == 0) {
          if ((c_ac_lowspd_wot_iat_off <= v_iat) && (c_ac_lowspd_wot_pac_off <= v_ac_pressure))
          goto LAB_0aeb74;
          goto LAB_0aeb92;
        }
      }
    }
LAB_0aeb94:
    if (((v_ac_flags & 1) != 0) && ((DAT_00fd2c & 0x40) == 0)) {
      uVar35 = lib_map2d_u16_x8y16(0x8bac,v_rpm32,v_air_p_amb);
      if (uVar35 < v_booster_p) {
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
    uVar38 = lib_bitset_u32(0,0,7);
    if (((ushort)uVar38 & DAT_00d34a) == 0 && ((ushort)((uint)uVar38 >> 0x10) & DAT_00d34c) == 0) {
      puVar27 = (ushort *)0x0;
    }
    else {
switchD_0a0736_caseD_19:
      DAT_00d0f8 = (ushort)((uint)uVar38 >> 0x10);
      DAT_00d0f6 = (ushort)uVar38;
      if ((bRam0917eb & v_eng_flags) == 0) {
        DAT_00d0cd = 0;
        DAT_00d0ce = 3;
        puVar27 = (ushort *)diag_devctl_abort_e3(0);
        uVar38 = CONCAT22(DAT_00d0f8,DAT_00d0f6);
      }
      else {
        uVar38 = lib_bitset_u32(0,0,7);
        DAT_00d0f8 = (ushort)((uint)uVar38 >> 0x10);
        DAT_00d0f6 = (ushort)uVar38;
        if ((DAT_00d0f6 & DAT_00d34e) == 0 && (DAT_00d0f8 & DAT_00d350) == 0) {
          puVar27 = (ushort *)ac_relay_set(0);
          uVar38 = CONCAT22(DAT_00d0f8,DAT_00d0f6);
        }
        else {
          puVar27 = (ushort *)ac_relay_set(1);
          uVar38 = CONCAT22(DAT_00d0f8,DAT_00d0f6);
        }
      }
    }
    DAT_00d0f8 = (ushort)((uint)uVar38 >> 0x10);
    DAT_00d0f6 = (ushort)uVar38;
    DAT_00fd2a = DAT_00fd2a & 0xdfff | ((v_pwr_flags & 0x800) >> 0xb) << 0xd;
    DAT_00c746 = (undefined1)DAT_00f5fa;
    DAT_00c747 = (undefined1)DAT_00f5fc;
    DAT_00c748 = (undefined1)DAT_00f5fe;
    return puVar27;
  case 0x4c:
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
      SSCTB = *(undefined1 *)((uint3)((ushort)in_r3 & 0x3fff) + 0x70000);
      v_ext_latch = v_ext_latch & 0xffdf;
    }
    DAT_00a000 = &puStack_a;
    return in_r4;
  case 0x4d:
    return in_r4;
  case 0x4e:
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
      puVar13 = (undefined1 *)(v_spi_dev_mask - 2);
      *(undefined2 *)(v_spi_dev_mask - 2) = 0xf304;
      DAT_00a000 = (ushort **)puVar13;
      DAT_00fd92 = DAT_00fd92 & 0xefff;
      T6IC = T6IC & 0xff3f | 0xc0;
      return in_r4;
    }
    SSCRIC = 0x69;
    v_mon_status = v_mon_status & 0xfdff;
    __atomic(1);
    SSCEIC = SSCEIC | 0xc0;
  case 0xe0:
    SSCCON = SSCCON & 0x7fff | 0xc000;
    SSCEIC = SSCEIC & 0xffbf | 0xc0;
    SSCTIC = SSCTIC | 0xc0;
    SSCTB = 0xff;
    return in_r4;
  case 0x4f:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x50:
    v_ext_latch = v_ext_latch | 8;
    DAT_00a000 = &puStack_a;
    *(char *)((uint3)((ushort)in_r4 & 0x3fff) + 0x70000) = SSCRB;
    if (unaff_r6 != (ushort *)&DAT_070001) {
      DAT_00a000 = &puStack_a;
      SSCTB = *(undefined1 *)((uint3)((short)in_r3 + 1U & 0x3fff) + 0x70000);
      v_ext_latch = v_ext_latch & 0xfff7;
      return (ushort *)((short)in_r4 + 1);
    }
    DAT_00fd92 = DAT_00fd92 & 0xcfff;
    v_spi_req = v_spi_req & 0xdfff;
    T6IC = T6IC & 0xff3f | 0xc0;
    return in_r4;
  case 0x51:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x52:
    v_ext_latch = v_ext_latch | 0x10;
    DAT_00a000 = &puStack_a;
    *(char *)((uint3)((ushort)in_r4 & 0x3fff) + 0x70000) = SSCRB;
    if (unaff_r6 != (ushort *)&DAT_070001) {
      DAT_00a000 = &puStack_a;
      SSCTB = *(undefined1 *)((uint3)((short)in_r3 + 1U & 0x3fff) + 0x70000);
      v_ext_latch = v_ext_latch & 0xffef;
      return (ushort *)((short)in_r4 + 1);
    }
    DAT_00fd92 = DAT_00fd92 & 0xefff;
    v_sys_flags = v_sys_flags & 0xfffb;
    v_spi_req = v_spi_req & 0xefff;
    T6IC = T6IC & 0xff3f | 0xc0;
    return in_r4;
  case 0x53:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x54:
    v_ext_latch = v_ext_latch | 0x20;
    ppuVar14 = &puStack_a;
  case 0xea:
    v_spi_req = v_spi_req & 0x7fff | 0x80;
    DAT_00fd92 = DAT_00fd92 & 0xefff;
    T6IC = T6IC & 0xff3f | 0xc0;
    DAT_00a000 = ppuVar14;
LAB_0a1ab8:
    __atomic(1);
    SSCCON = SSCCON & 0xf0ff;
    return in_r4;
  case 0x55:
    uVar35 = (ushort)unaff_r9 & 0xfffe | (v_mon_faults_c & 0x400) >> 10;
    bVar26 = (byte)(v_mon_faults_c >> 8);
    if ((bool)((bVar26 & 4) >> 2 ^ ((byte)(v_mon_faults_cpl >> 8) & 8) >> 3 ^ 1)) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
    if (v_mon_pedal != (byte)~DAT_00c1ec) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
    uVar28 = (v_mon_faults_cpl & 0x400) >> 10 ^ 1;
    PSW = uVar8 & 0xfbf | 0x9000 | uVar28 << 6;
    if ((bool)((bVar26 & 2) >> 1 ^ (byte)uVar28)) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
    if ((v_mon_enable & 0x10) == 0) goto LAB_0a57c8;
    uVar34 = lib_sub_sat_u16(DAT_00f9bc & 0x3ff,c_mon_app1_offset);
    puVar27 = (ushort *)lib_mul_u16_u8_shr8(uVar34,c_mon_app1_gain);
    if ((ushort *)((short)&c_cam_in_mon_win_lo + 1) < puVar27) {
      puVar27 = (ushort *)&c_ign_blend_in_lo;
    }
    bVar26 = (byte)puVar27;
    v_mon_app1 = bVar26;
    uVar34 = lib_sub_sat_u16(DAT_00f9ba & 0x3ff,c_mon_app2_offset);
    in_r4 = (ushort *)lib_mul_u16_u8_shr7_sat(uVar34,c_mon_app2_gain);
    puVar33 = in_r4;
    if ((ushort *)((short)&c_cam_in_mon_win_lo + 1) < in_r4) {
      puVar33 = (ushort *)&c_ign_blend_in_lo;
    }
    bVar31 = (byte)puVar33;
    v_mon_app2 = bVar31;
    if (c_mon_pedal_rpm_min <= v_mon_rpm) {
      if ((((DAT_00fda4 & 0x400) != 0) ||
          (bVar22 = (byte)(DAT_00fda4 >> 8), (bool)((bVar22 & 2) >> 1 | (bVar22 & 8) >> 3))) ||
         (bVar22 = (byte)(v_mon_enable >> 8), (bool)((bVar22 & 2) >> 1 | (bVar22 & 4) >> 2))) {
        uVar35 = 1;
      }
      else {
        if (puVar27 < puVar33) {
          lib_axis_set_a_u8((short)&ax_mon_pedal_tol,0x1c,puVar27);
        }
        else {
          lib_axis_set_a_u8((short)&ax_mon_pedal_tol,0x1c,puVar33);
        }
        bVar22 = lib_absdiff_u8(puVar27,puVar33);
        bVar23 = lib_split1d_u8(0x28e7,0x1f);
        if (bVar23 < bVar22) {
          in_r4 = (ushort *)mon_cnt_inc(0xc1ed,0xc1ee,c_mon_pedal_step,c_mon_pedal_limit);
          uVar35 = uVar35 | (PSW & 0x40) >> 6;
        }
        else {
          in_r4 = (ushort *)mon_cnt_dec(0xc1ed,0xc1ee);
        }
        if (uVar35 != 0) {
          v_mon_faults_c = v_mon_faults_c | 0x200;
          v_mon_faults_cpl = v_mon_faults_cpl & 0xfbff;
        }
      }
    }
    if (uVar35 != 0) {
      if ((v_mon_enable & 0x100) == 0) {
        bVar22 = (byte)(DAT_00fda4 >> 8);
        bVar23 = (byte)(v_mon_enable >> 8);
        if ((bool)((bVar22 & 8) >> 3 | (bVar23 & 4) >> 2)) {
          if ((bool)((bVar22 & 2 | bVar23 & 2) >> 1)) goto LAB_0a575c;
        }
        else if (((bool)((bVar22 & 2 | bVar23 & 2) >> 1)) || (puVar33 <= puVar27)) {
          if (c_mon_pedal_limp_max <= bVar31) {
            puVar33 = (ushort *)(ushort)c_mon_pedal_limp_max;
          }
          puVar27 = (ushort *)((ushort)puVar33 & 0xff);
          goto LAB_0a578e;
        }
        if (c_mon_pedal_limp_max <= bVar26) {
          bVar26 = c_mon_pedal_limp_max;
        }
        puVar27 = (ushort *)(ushort)bVar26;
      }
      else {
LAB_0a575c:
        puVar27 = (ushort *)0x0;
      }
    }
LAB_0a578e:
    v_mon_faults_c = v_mon_faults_c & 0xfbff | ((PSW & 8) >> 3 ^ 1) << 10;
    v_mon_faults_cpl = v_mon_faults_cpl & 0xf7ff | ((PSW & 8) >> 3) << 0xb;
    uVar35 = (PSW & 8) >> 3 ^ 1;
    PSW = PSW & 0xffbf | uVar35 << 6;
    if ((bool)(((byte)(v_mon_faults_c >> 8) & 4) >> 2 ^ (byte)uVar35)) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
    v_mon_pedal = (byte)puVar27;
    DAT_00c1ec = ~v_mon_pedal;
LAB_0a57c8:
    v_mon_flow_cnt1 = v_mon_flow_cnt1 << 1;
    return in_r4;
  case 0x56:
    v_spi_req = v_spi_req | 0x40;
    v_wdm_spi_err = (byte)(SSCCON >> 8) & 0xf;
    DAT_00e7e5 = v_wdm_spi_err + 0x6d;
    goto LAB_0a1ab8;
  case 0x57:
    DAT_00fd00 = DAT_00fd00 | 0x8000;
    goto LAB_0a7012;
  case 0x58:
    v_ext_latch = v_ext_latch | 8;
    DAT_00a000 = &puStack_a;
    v_spi_req = v_spi_req & 0xdfff | 0x20;
    T6IC = T6IC & 0xff3f | 0xc0;
    DAT_00fd92 = DAT_00fd92 & 0xcfff;
    goto LAB_0a1ab8;
  case 0x59:
    if ((v_ccp_res_unlocked & 2) == 0) {
      DAT_00f9db = '3';
    }
    else {
      in_r4 = (ushort *)ccp_daq_list_index(DAT_00f9d2);
      uVar35 = (ushort)in_r4 & 0xff;
      if (uVar35 < 6) {
        (&v_ccp_daq_lists)[uVar35 << 3] = 0;
        uVar28 = uVar35 * 6;
        in_r4 = (ushort *)
                ccp_odt_clear(*(undefined2 *)((uint3)uVar28 + 0x90880),
                              *(undefined1 *)((uint3)uVar28 + 0x90882),
                              *(undefined1 *)((uint3)uVar28 + 0x90883));
        v_ccp_daq_cfg = v_ccp_daq_cfg | 1 << uVar35;
        DAT_00f9dd = *(undefined1 *)((uint3)uVar28 + 0x90882);
        DAT_00f9de = *(undefined1 *)((uint3)uVar28 + 0x90883);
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
  case 0x5a:
    v_ext_latch = v_ext_latch | 0x10;
    DAT_00a000 = &puStack_a;
    v_spi_req = v_spi_req & 0xefff | 0x10;
    DAT_00fd92 = DAT_00fd92 & 0xefff;
    T6IC = T6IC & 0xff3f | 0xc0;
    v_sys_flags = v_sys_flags & 0xfffb;
    goto LAB_0a1ab8;
  case 0x5b:
    v_mon_demand = 0;
    DAT_00cba1 = 0xff;
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    return in_r4;
  case 0x5c:
    v_adc_inj_req = v_adc_inj_req | 0x2000;
    __atomic(3);
    if ((v_sys_flags & 0x4000) == 0) {
      v_sys_flags = v_sys_flags | 0x4000;
      ADEIC = ADEIC | 0x80;
    }
    DAT_00cd18 = 2;
    break;
  case 0x5d:
    lib_axis_set_a_u16(param_3 + -0x4000);
    puVar27 = (ushort *)lib_split1d_u16(0x978,0x1e);
    if (puVar27 <= DAT_00cf90) {
      puVar27 = (ushort *)lib_sub_sat_u16(DAT_00cf90,c_misf_rb_tmr_dec);
    }
    puVar37 = (ushort *)CONCAT22(DAT_00cf94,puVar27);
    if (puVar27 == (ushort *)0x0) {
      v_mon_faults_b = v_mon_faults_b & 0xfffe;
    }
    else {
      v_mon_faults_b = v_mon_faults_b | 1;
    }
    DAT_00cf90 = puVar27;
    if (((v_mon_faults_b & 1) == 0) &&
       (((v_mon_flags_1 & 0x8000) == 0 || ((v_drv_flags2 & 0x1000) != 0)))) {
      v_mon_faults_a = v_mon_faults_a & 0x7fff;
      puVar37 = (ushort *)
                lib_pt1_hl32(_DAT_00cf92,DAT_00cf94,DAT_00cf8c,(ushort)c_misf_rb_out_k << 8);
      _DAT_00cf92 = SUB42(puVar37,0);
    }
    else {
      v_mon_faults_a = v_mon_faults_a | 0x8000;
    }
    DAT_00cf94 = (undefined2)((uint)puVar37 >> 0x10);
    v_misf_rough_blend = DAT_00cf94;
    return (ushort *)puVar37;
  case 0x5e:
    DAT_00f692 = DAT_00f9a6;
    DAT_00cd19 = DAT_00cd1a;
    P2 = P2 & 0xfdff;
    DAT_00cd18 = 4;
    break;
  case 0x5f:
    DAT_00d022 = 2;
    return in_r4;
  case 0x60:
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
  case 0x61:
    DAT_00f454 = 2;
    return in_r4;
  case 0x62:
    DAT_00f694 = DAT_00f9a6;
    DAT_00cd19 = DAT_00cd1b;
    P2 = P2 | 0x200;
    DAT_00cd18 = 8;
    break;
  case 99:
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
  case 100:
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
  case 0x65:
    goto switchD_0a0736_caseD_65;
  case 0x66:
    v_nvm_flags = v_nvm_flags & 0xdfff;
    DAT_00cd18 = 0;
    break;
  case 0x67:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x68:
    v_adc_inj_req = v_adc_inj_req | 0x4000;
    __atomic(3);
    if ((v_sys_flags & 0x4000) == 0) {
      v_sys_flags = v_sys_flags | 0x4000;
      ADEIC = ADEIC | 0x80;
    }
    DAT_00cd1c = 2;
    goto LAB_0a1dc2;
  case 0x69:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x6a:
    DAT_00f696 = DAT_00f9a4;
    DAT_00cd1d = DAT_00cd1e;
    P2 = P2 & 0xfeff;
    DAT_00cd1c = 4;
    goto LAB_0a1dc2;
  case 0x6b:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x6c:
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
  case 0x6d:
  case 0xf7:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x6e:
    DAT_00f698 = DAT_00f9a4;
    DAT_00cd1d = DAT_00cd1f;
    P2 = P2 | 0x100;
    DAT_00cd1c = 8;
    goto LAB_0a1dc2;
  case 0x6f:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x70:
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
  case 0x71:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x72:
    v_nvm_flags = v_nvm_flags & 0xbfff;
    DAT_00cd1c = 0;
    goto LAB_0a1dc2;
  case 0x73:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x74:
    uVar35 = 0x493e - v_o2h_front_pwm_out;
    if (uVar35 < v_o2h_rear_pwm_out) {
      v_crk_flags = v_crk_flags | 4;
      uVar28 = uVar35;
      uVar35 = v_o2h_rear_pwm_out;
    }
    else {
      v_crk_flags = v_crk_flags & 0xfffb;
      uVar28 = v_o2h_rear_pwm_out;
    }
    if ((ushort)((short)T1 - (short)CC8) < uVar28) {
      v_ext_latch = v_ext_latch & 0xfbff | 0x100;
    }
    else {
      __atomic(1);
      CC8IC = CC8IC & 0xff7f | 0x80;
      if ((v_crk_flags & 4) == 0) {
        if (uVar35 >> 3 == 0) {
          v_ext_latch = v_ext_latch & 0xfeff | 0x400;
        }
        else {
          v_ext_latch = v_ext_latch | 0x500;
        }
      }
      else {
        v_ext_latch = v_ext_latch & 0xfaff;
      }
    }
    DAT_00a000 = &puStack_a;
    puVar27 = CC8;
    CC8 = (ushort *)((short)CC8 + uVar28);
    CCM2 = CCM2 & 0xfff9 | 7;
    return puVar27;
  case 0x75:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x76:
    CC8 = (ushort *)((short)in_r4 + (short)in_r3);
    CCM2 = CCM2 & 0xfff9 | 7;
    puVar27 = (ushort *)((short)T1 - (short)in_r4);
    if (in_r3 <= puVar27) {
      __atomic(1);
      CC8IC = CC8IC & 0xff7f | 0x80;
      if ((ushort)in_r2 >> 1 == 0) {
        return puVar27;
      }
      if (0x493eU - (short)in_r2 >> 1 == 0) {
        return puVar27;
      }
    }
    if ((v_crk_flags & 4) != 0) {
      DAT_00a000 = &puStack_a;
      v_ext_latch = v_ext_latch & 0xfeff;
      return puVar27;
    }
    DAT_00a000 = &puStack_a;
    v_ext_latch = v_ext_latch | 0x400;
    return puVar27;
  case 0x77:
    switchD_09f8e2::caseD_42 = switchD_09f8e2::caseD_42 - CC26;
    puVar27 = param_1;
    goto code_r0x0a8024;
  case 0x78:
    uVar35 = 0x493e - (short)in_r3;
    sVar29 = (short)CC8 + uVar35;
    CCM2 = CCM2 & 0xfff9 | 7;
    if (uVar35 <= (ushort)((short)T1 - (short)CC8)) {
      __atomic(1);
      CC8IC = CC8IC & 0xff7f | 0x80;
      if (uVar35 >> 1 == 0) {
        CC8 = (ushort *)sVar29;
        return in_r4;
      }
      if (0x493e - uVar35 >> 1 == 0) {
        CC8 = (ushort *)sVar29;
        return in_r4;
      }
    }
    if ((v_crk_flags & 4) == 0) {
      v_ext_latch = v_ext_latch & 0xfeff;
    }
    else {
      v_ext_latch = v_ext_latch | 0x400;
    }
    DAT_00a000 = &puStack_a;
    CC8 = (ushort *)sVar29;
    return in_r4;
  case 0x79:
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
    bVar26 = lib_map1d_u8_x8(0x89ca,v_mon_coolant);
    uVar35 = v_idle_target;
    uVar28 = lib_sub_sat_u16(v_idle_target,(ushort)v_mon_idle_target_b << 5);
    if ((ushort)c_mon_idle_target_step * 0x20 < uVar28) {
      v_mon_idle_target = (ushort)v_mon_idle_target_b * 0x20;
      if ((ushort)bVar26 * 0x20 <= (ushort)v_mon_idle_target_b * 0x20) {
        v_mon_idle_target = (ushort)bVar26 * 0x20;
      }
    }
    else {
      v_mon_idle_target = uVar35;
      if ((ushort)bVar26 * 0x20 <= uVar35) {
        v_mon_idle_target = (ushort)bVar26 * 0x20;
      }
    }
    v_mon_idle_target_b = (byte)(v_mon_idle_target >> 5);
    if ((v_thr_limp_level == '\b') &&
       ((((v_ped_start_cat_flags & 2) != 0 ||
         (((((DAT_00fda4 & 0x200) != 0 || ((DAT_00fda4 & 0x800) != 0)) &&
           ((v_flt_present_bits & 0x100) != 0)) && ((v_flt_present_bits & 0x200) != 0)))) &&
        (v_mon_idle_target = uVar35, (ushort)c_mon_idle_target_limp * 0x20 <= uVar35)))) {
      v_mon_idle_target = (ushort)c_mon_idle_target_limp * 0x20;
    }
    DAT_00e14a = ~v_mon_idle_target;
    v_mon_rpm_ratio = lib_div_u32_u16_rnd_sat(0,(ushort)v_mon_rpm << 2,v_mon_idle_target);
    DAT_00e14c = ~v_mon_rpm_ratio;
    cVar24 = lib_sub_u8_sat_s8(v_mon_idle_target >> 5,v_mon_rpm);
    v_mon_idle_err = lib_add_u8_s8_sat_u8(0x80,(short)cVar24);
    DAT_00cad1 = ~v_mon_idle_err;
    unaff_r9 = (ushort *)(v_idle_ovr_err_f >> 5);
    puVar27 = unaff_r9;
    if ((short)unaff_r9 <= (short)c_mon_idle_ovr_err_min) {
      puVar27 = (ushort *)(short)c_mon_idle_ovr_err_min;
    }
    if ((short)puVar27 < 1) {
      if ((short)unaff_r9 <= (short)c_mon_idle_ovr_err_min) {
        unaff_r9 = (ushort *)(short)c_mon_idle_ovr_err_min;
      }
    }
    else {
      unaff_r9 = (ushort *)0x0;
    }
LAB_0a7012:
    puVar27 = unaff_r9 + 0x40;
    if ((short)puVar27 < 0xff) {
      if ((short)puVar27 < 1) {
        puVar27 = (ushort *)0x0;
      }
    }
    else {
      puVar27 = (ushort *)&c_ign_blend_in_lo;
    }
    uVar34 = lib_mul_s16_u8_shr8(((ushort)puVar27 & 0xff) - 0x80,c_mon_idle_ovr_err_k);
    uVar34 = lib_sub_u16_s16_sat_u16(v_mon_idle_err,uVar34);
    uVar25 = lib_u16_to_u8_sat(uVar34);
    bVar26 = v_mon_idle_err_f;
    if (v_mon_idle_err_f != (byte)~DAT_00cad0) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
    sVar29 = lib_map1d_u8_x8(0x89d2,uVar25);
    in_r4 = (ushort *)lib_lerp_u16(bVar26,uVar25,sVar29 << 8);
    v_mon_idle_err_f = (byte)in_r4;
    DAT_00cad0 = ~v_mon_idle_err_f;
LAB_0a7094:
    bVar26 = (byte)(v_mon_enable >> 8);
    if ((bool)((bVar26 & 8) >> 3 ^ ((byte)(v_mon_faults_cpl2 >> 8) & 0x20) >> 5 ^ 1)) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
    uVar35 = (v_mon_faults_cpl2 & 0x4000) >> 0xe ^ 1;
    PSW = PSW & 0xffbf | uVar35 << 6;
    if ((bool)((bVar26 & 0x10) >> 4 ^ (byte)uVar35)) {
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
      uVar34 = lib_add_sat_s16(v_mon_ac_drag_cap,v_mon_fan_drag_cap);
      v_mon_alt_drag_cap = c_mon_alt_drag_min;
      if (c_mon_alt_drag_min <= v_tq_alt_load) {
        v_mon_alt_drag_cap = v_tq_alt_load;
      }
      in_r4 = (ushort *)lib_add_sat_s16(uVar34,v_mon_alt_drag_cap);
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
    uVar35 = (DAT_00fdfe & 2) >> 1 ^ 1;
    PSW = PSW & 0xffbf | uVar35 << 6;
    if ((bool)(((byte)(v_mon_enable >> 8) & 0x40) >> 6 ^ (byte)uVar35)) {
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
  case 0x7a:
    if (DAT_00cddc != '\0') {
      return in_r4;
    }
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
  case 0x7b:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x7c:
    __atomic(2);
    uVar35 = DAT_00f93e;
    if (DAT_00f940 == 0) {
      P7 = P7 | 4;
      puVar27 = in_r4;
    }
    else {
      P7 = P7 & 0xfffb;
      puVar27 = in_r4;
      if ((DAT_00f940 != 0xff00) && (puVar27 = DAT_00f942, DAT_00f940 < DAT_00f93e)) {
        uVar35 = DAT_00f940;
      }
    }
    CCM4 = CCM4 & 0xfff | 0xe000;
    if (uVar35 != 0) {
      DAT_00f938 = PW2;
      CC19 = (short)T8 + uVar35;
      PWMCON0 = PWMCON0 & 0xbffb;
      PWMCON1 = PWMCON1 & 0xfffb;
      return puVar27;
    }
    DAT_00f938 = PW2;
    CC19 = (short)T8 + uVar35;
    PWMCON0 = PWMCON0 & 0xbffb;
    PWMCON1 = PWMCON1 & 0xfffb;
    T5IC = T5IC & 0xff2a | 0xff;
    return puVar27;
  case 0x7d:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x7e:
    return in_r4;
  case 0x7f:
    v_diag_len = 1;
    v_diag_nrc = 0;
    return in_r4;
  case 0x80:
    if (DAT_00cde1 != '\0') {
      return in_r4;
    }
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
  case 0x81:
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
  case 0x82:
    __atomic(2);
    uVar35 = DAT_00f950;
    if (DAT_00f952 == 0) {
      P7 = P7 | 1;
      puVar27 = in_r4;
    }
    else {
      P7 = P7 & 0xfffe;
      puVar27 = in_r4;
      if ((DAT_00f952 != 0xff00) && (puVar27 = DAT_00f954, DAT_00f952 < DAT_00f950)) {
        uVar35 = DAT_00f952;
      }
    }
    CCM2 = CCM2 & 0xff1f | 0xf0;
    if (uVar35 != 0) {
      DAT_00f94a = PW0;
      CC9 = (short)T1 + uVar35;
      PWMCON0 = PWMCON0 & 0xeffe;
      PWMCON1 = PWMCON1 & 0xfffe;
      return puVar27;
    }
    __atomic(1);
    DAT_00f94a = PW0;
    CC9 = (short)T1 + uVar35;
    PWMCON0 = PWMCON0 & 0xeffe;
    PWMCON1 = PWMCON1 & 0xfffe;
    CC9IC = CC9IC & 0xff2b | 0xff;
    return puVar27;
  case 0x83:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x84:
    return in_r4;
  case 0x85:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x86:
    in_r2 = (ushort *)((short)in_r2 + (short)T8);
    puVar27 = (ushort *)(ushort)v_spark_q_wr;
    *(undefined2 *)(&v_spark_q_id + ZEXT23(puVar27)) = 2;
    *(ushort **)(&v_spark_q_time + ZEXT23(puVar27)) = in_r2;
switchD_0a0736_caseD_36:
    while ((byte)puVar27 != v_spark_q_rd) {
      puVar33 = (ushort *)((ushort)(puVar27 + -1) & 7);
      if (*(short *)(&v_spark_q_time + ZEXT23(puVar33)) - (short)in_r2 < 0) goto LAB_0a034c;
      uVar34 = *(undefined2 *)(&v_spark_q_time + ZEXT23(puVar33));
      *(ushort **)(&v_spark_q_time + ZEXT23(puVar33)) = in_r2;
      *(undefined2 *)(&v_spark_q_time + ZEXT23(puVar27)) = uVar34;
      uVar34 = *(undefined2 *)(&v_spark_q_id + ZEXT23(puVar33));
      *(undefined2 *)(&v_spark_q_id + ZEXT23(puVar33)) =
           *(undefined2 *)(&v_spark_q_id + ZEXT23(puVar27));
      *(undefined2 *)(&v_spark_q_id + ZEXT23(puVar27)) = uVar34;
      in_r2 = *(ushort **)(&v_spark_q_time + ZEXT23(puVar33));
      puVar27 = puVar33;
    }
    CCM6 = CCM6 & 0xfff | 0xe000;
    CC27 = in_r2;
    if ((in_r2 == T8) || ((short)in_r2 - (short)T8 < 0)) {
      SSCEIC = SSCEIC | 0x80;
    }
LAB_0a034c:
    v_spark_q_wr = v_spark_q_wr + 2 & 7;
    cVar24 = (char)T0;
    if ((v_pwr_flags & 2) == 0) {
      bVar26 = cVar24 - 2;
    }
    else {
      bVar26 = cVar24 - 0x3e;
    }
    if ((char)bVar26 < '\0') {
      bVar26 = bVar26 + 0x78;
    }
    if (bVar26 < 0x20) {
      if ((v_pwr_flags & 2) == 0) {
        sVar29 = (short)&DAT_070021;
        cVar32 = '\x02';
      }
      else {
        sVar29 = (short)&DAT_07005d;
        cVar32 = '>';
      }
      CCM1 = CCM1 & 0xf0ff | 0x600;
      bVar26 = -(cVar32 - cVar24);
      if ((char)bVar26 < '\0') {
        bVar26 = bVar26 + 0x78;
      }
      if (bVar26 < 0x20) {
        DAT_00cd2b = 6;
        CC6 = (ushort *)(sVar29 + 1);
        return in_r4;
      }
      DAT_00cd2b = 6;
      CC6 = (ushort *)(sVar29 + 1);
      CC6IC = CC6IC | 0x80;
      return in_r4;
    }
    if ((v_pwr_flags & 2) == 0) {
      cVar24 = (char)(((ushort)DAT_070d30 << 4) >> 8);
      bVar26 = cVar24 + 0x20;
      bVar31 = cVar24 + 0x22;
      cVar24 = '\x02';
    }
    else {
      in_r2 = (ushort *)((ushort)(byte)((char)(((ushort)DAT_070d30 << 4) >> 8) + 0x20) << 8);
code_r0x0a03c2:
      bVar26 = (byte)((ushort)in_r2 >> 8);
      bVar31 = bVar26 + 0x3e;
      cVar24 = '>';
    }
    if (0x78 < bVar31) {
      bVar31 = bVar31 + 0x88;
    }
    bVar22 = -(cVar24 - (char)T0);
    if ((char)bVar22 < '\0') {
      bVar22 = bVar22 + 0x78;
    }
    if (bVar26 <= bVar22) {
      CC6IC = CC6IC | 0x80;
    }
    DAT_00cd2b = 8;
    CC6 = (ushort *)(ushort)bVar31;
    CCM1 = CCM1 & 0xf0ff | 0x600;
    return in_r4;
  case 0x87:
    puVar27 = (ushort *)nvm_flash_write(param_2,0xd110,2);
    return puVar27;
  case 0x88:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x89:
    puVar9 = auStack_8 + 2;
  case 0x8a:
  case 0x9c:
    puVar10 = puVar9 + -2;
    *(undefined2 *)(puVar9 + -2) = 0xf304;
    __atomic(1);
    CCM1 = uVar6 & 0xff;
switchD_0a0736_caseD_cb:
    *(undefined2 *)(puVar10 + -2) = 0;
    *(ushort *)(puVar10 + -4) = in_MDH;
    *(ushort *)(puVar10 + -6) = in_MDL;
switchD_0a0736_caseD_eb:
    PSW = uVar28 | 0x9000;
                    /* WARNING: Could not recover jumptable at 0x0a0022. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    puVar27 = (ushort *)(*(code *)((uint3)*(ushort *)((uint3)DAT_00cd2b + 0x93670) | 0xa0000))();
    return puVar27;
  case 0x8b:
  case 0xb4:
    if (&stack0x0000 == (undefined1 *)((short)&DAT_070007 + 1)) {
      T2CON = 0;
    }
    v_pwr_flags = v_pwr_flags & 0xffdf;
    if ((DAT_00fd88 & 0x2000) != 0) {
      DAT_00fd88 = DAT_00fd88 & 0xdfff;
      uVar28 = (ushort)v_spark_q_rd;
      sVar29 = *(short *)(&v_spark_q_id + uVar28);
      uVar35 = uVar28;
      while (sVar29 != 2) {
        uVar35 = uVar35 + 2 & 7;
        uVar34 = *(undefined2 *)(&v_spark_q_time + uVar35);
        *(undefined2 *)(&v_spark_q_time + uVar35) = *(undefined2 *)(&v_spark_q_time + uVar28);
        *(undefined2 *)(&v_spark_q_time + uVar28) = uVar34;
        sVar29 = *(short *)(&v_spark_q_id + uVar35);
        *(undefined2 *)(&v_spark_q_id + uVar35) = *(undefined2 *)(&v_spark_q_id + uVar28);
        *(short *)(&v_spark_q_id + uVar28) = sVar29;
      }
      *(ushort **)(&v_spark_q_time + uVar28) = T8;
      SSCEIC = SSCEIC | 0x80;
    }
    if (((DAT_00fd88 & 0x200) != 0) || ((v_pwr_flags & 0x200) == 0)) {
      if ((DAT_00fd88 & 0x200) == 0) {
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
      goto LAB_0a05d0;
    }
    DAT_00cd36 = 0;
    P2 = P2 & 0xffbf;
    DAT_00fd88 = DAT_00fd88 & 0xdfff;
    bVar26 = v_coil_on_bits & 0xfd;
    v_coil_on_bits = v_coil_on_bits & 0xfd;
    if (bVar26 == 0) {
      T2CON = 0;
    }
    in_r2 = T1;
    if ((v_pwr_flags & 0x200) == 0) goto LAB_0a05d0;
    goto code_r0x0a060c;
  case 0x8c:
  case 0x94:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  default:
    goto switchD_0a0736_caseD_8d;
  case 0x8e:
code_r0x0a060c:
    DAT_00cd36 = DAT_00cd36 + 1;
    if ((DAT_00cd36 <= (byte)USHORT_09370e) && ((ushort)((short)T1 - (short)in_r2) < 0x2bf2)) {
      if ((v_pwr_flags & 2) == 0) {
        bVar26 = -('\x02' - (char)T0);
        if ((char)bVar26 < '\0') {
          bVar26 = bVar26 + 0x78;
        }
      }
      else {
        bVar26 = -('>' - (char)T0);
        if ((char)bVar26 < '\0') {
          bVar26 = bVar26 + 0x78;
        }
      }
      if (bVar26 < (byte)(prog_crk_cfg._1_1_ + 0x2dU)) {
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
LAB_0a05d0:
    uVar35 = (v_pwr_flags & 2) >> 1 ^ (v_pwr_flags & 0x100) >> 8;
    if (uVar35 == 0) {
      CC6 = (ushort *)&DAT_070002;
    }
    else {
      CC6 = (ushort *)((short)&DAT_07003d + 1);
    }
    CCM1 = CCM1 & 0xf0ff | 0x600;
    v_pwr_flags = v_pwr_flags & 0xfffd | uVar35 << 1;
    DAT_00fd88 = DAT_00fd88 & 0xfdff;
    DAT_00cd2b = 0;
    return in_r4;
  case 0x8f:
    goto switchD_0a0736_caseD_8f;
  case 0x90:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x91:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x92:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x93:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x97:
    if (!bVar5) goto LAB_0a0f22;
code_r0x0a0ea8:
    if ((ushort *)0x1dff < in_r4) goto LAB_0a0eae;
LAB_0a0eb2:
    puVar27 = (ushort *)((ushort)DAT_070d30 * 0x10 + 0x2000);
    bVar26 = (byte)((ushort)((short)puVar27 - (short)in_r4) >> 8);
    if (puVar27 < in_r4) {
      bVar26 = 0;
    }
    if ((v_pwr_flags & 8) == 0) {
      puVar27 = CC5 + -0x1f;
    }
    else {
      puVar27 = CC5 + -1;
    }
    if ((short)puVar27 < 0) {
      puVar27 = puVar27 + 0x3c;
    }
    if ((byte)puVar27 < bVar26) {
      bVar26 = bVar26 - (byte)puVar27;
      in_r4 = CC5;
      if (bVar26 < 0x10) {
        if ((v_crk_flags2 & 0x100) == 0) {
          puVar27 = (ushort *)(ushort)bVar26;
          unaff_r6 = CC5;
switchD_0a0736_caseD_9a:
          _P0L = _P0L + -0x7a84;
          unaff_r6 = (ushort *)((short)unaff_r6 + (short)puVar27);
switchD_0a0736_caseD_8f:
          DAT_00cd2d = 2;
        }
        else {
          puVar27 = (ushort *)&DAT_070001;
          unaff_r6 = (ushort *)((short)CC5 + 1);
          DAT_00cd2d = 0x12;
        }
      }
      else {
        puVar27 = (ushort *)&DAT_070010;
        unaff_r6 = CC5 + 8;
      }
LAB_0a0f22:
      if ((ushort *)((short)&DAT_070077 + 1) < unaff_r6) {
        unaff_r6 = unaff_r6 + -0x3c;
      }
      CCM1 = uVar6 & 3999 | 0xf0;
      puVar33 = (ushort *)-((short)in_r4 - T0);
      if ((short)puVar33 < 0) {
        puVar33 = puVar33 + 0x3c;
      }
      if (puVar33 < puVar27) {
        CC5 = unaff_r6;
        return puVar33;
      }
      CC5 = unaff_r6;
      CC5IC = CC5IC | 0x80;
      return puVar33;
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
    uVar35 = (ushort)DAT_070d30 << 4;
    bVar26 = (char)(uVar35 >> 8) + 0x21;
    uVar28 = CONCAT11(bVar26 - (byte)puVar11,(char)uVar35);
    if (bVar26 < (byte)puVar11) {
      uVar28 = uVar35 & 0xff;
    }
    puVar11 = (undefined1 *)
              (*(short *)((uint3)DAT_00fcfe + 0xfffe) - *(short *)((uint3)DAT_00fcfe + 0xfffc));
    if ((undefined1 *)&DAT_070016 <= puVar11) {
      v_tooth_period = puVar11;
    }
    if ((ushort)((uint)uVar28 * ZEXT24(v_tooth_period) >> 0x10) < 0x100) {
      puVar27 = (ushort *)CONCAT11(MDH,DAT_00fe0f);
    }
    else {
      puVar27 = (ushort *)0xffff;
    }
    if ((ushort)(ZEXT24(v_tooth_period) * 0x1e00 >> 0x10) < 0x100) {
      puVar33 = (ushort *)CONCAT11(MDH,DAT_00fe0f);
    }
    else {
      puVar33 = (ushort *)0xffff;
    }
    if (((v_crk_flags2 & 0x100) != 0) && ((undefined1 *)0x493d < puVar33)) {
      puVar33 = (ushort *)0x493e;
    }
    if (v_coil_dwell <= puVar33) {
      puVar33 = v_coil_dwell;
    }
    puVar19 = puVar27;
    if (puVar33 <= puVar27) {
      puVar19 = puVar33;
    }
    CC5 = (ushort *)(((short)puVar27 - (short)puVar19) + (short)CC15);
    if ((DAT_00fd88 & 8) == 0) {
      uVar6 = uVar6 & 0xf2f;
    }
    else {
      uVar6 = uVar6 & 0xf1f;
      DAT_00fd88 = DAT_00fd88 | 0x800;
    }
    CCM1 = uVar6 | 0xf0;
    if ((CC5 != T1) && (-1 < (short)CC5 - (short)T1)) {
      DAT_00cd2d = 4;
      return puVar19;
    }
    DAT_00cd2d = 4;
    CC5IC = CC5IC | 0x80;
    return puVar19;
  case 0x98:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x99:
  case 0x9b:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x9a:
  case 0xc4:
    goto switchD_0a0736_caseD_9a;
  case 0x9d:
    goto switchD_0a0736_caseD_9d;
  case 0x9e:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x9f:
    if (!bVar5) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
    PSW = uVar8 & 0xfbf | 0x9000 | ((DAT_00fdfe & 0x200) >> 9 ^ 1) << 6;
  case 0xcf:
    if ((bool)((byte)((v_tq_flags & 0x10) >> 4) ^ (byte)((PSW & 0x40) >> 6))) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
switchD_0a0736_caseD_ff:
    if ((v_mon_enable & 0x40) != 0) {
code_r0x0a81d8:
      uVar35 = lib_map1d_u8_x8(0x8a2e,v_mon_rpm);
      uVar34 = lib_add_u16_s16_sat_s16((uVar35 & 0xff) << 6,v_mon_tq_loss2);
      v_mon_tq_max_excess = lib_sub_sat_s16(uVar7,uVar34);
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
      v_mon_tq_max = uVar7;
      DAT_00e5d4 = ~uVar7;
    }
    v_mon_flow_cnt1 = v_mon_flow_cnt1 << 4;
    return in_r4;
  case 0xa0:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xa1:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xa2:
    if ((0x48 < in_MDH) && ((0x49 < in_MDH || (0x3dff < in_MDL)))) {
      in_MDH = 0x49;
      in_MDL = 0x3e00;
    }
    uVar35 = (ushort)(CONCAT22(in_MDH,in_MDL) / ZEXT24(auStack_8));
    if (((uVar8 & 4) != 0) || (0x1dff < uVar35)) {
      uVar35 = 0x1e00;
    }
    if ((v_pwr_flags & 2) == 0) {
      puVar27 = CC6 + -1;
    }
    else {
      puVar27 = CC6 + -0x1f;
    }
    if ((short)puVar27 < 0) {
      puVar27 = puVar27 + 0x3c;
    }
    uVar28 = (ushort)DAT_070d30 * 0x10 + 0x2000;
    bVar26 = (byte)(uVar28 - uVar35 >> 8);
    if (uVar28 < uVar35) {
      bVar26 = 0;
    }
    if (bVar26 <= (byte)puVar27) {
      if ((v_pwr_flags & 2) == 0) {
        puVar11 = (undefined1 *)(T0 + -2);
      }
      else {
        puVar11 = (undefined1 *)(T0 + -0x3e);
      }
      if ((short)puVar11 < 0) {
        puVar11 = puVar11 + 0x78;
      }
      uVar35 = (ushort)DAT_070d30 << 4;
      bVar26 = (char)(uVar35 >> 8) + 0x21;
      uVar28 = CONCAT11(bVar26 - (byte)puVar11,(char)uVar35);
      if (bVar26 < (byte)puVar11) {
        uVar28 = uVar35 & 0xff;
      }
      puVar11 = (undefined1 *)
                (*(short *)((uint3)DAT_00fcfe + 0xfffe) - *(short *)((uint3)DAT_00fcfe + 0xfffc));
      if ((undefined1 *)&DAT_070016 <= puVar11) {
        v_tooth_period = puVar11;
      }
      if ((ushort)((uint)uVar28 * ZEXT24(v_tooth_period) >> 0x10) < 0x100) {
        puVar27 = (ushort *)CONCAT11(MDH,DAT_00fe0f);
      }
      else {
        puVar27 = (ushort *)0xffff;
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
      puVar33 = v_coil_dwell;
      unaff_r6 = CC15;
      if (v_coil_dwell <= unaff_r7) goto LAB_0a0282;
      goto switchD_0a0736_caseD_a8;
    }
    puVar27 = (ushort *)((short)CC6 + 1);
    if ((ushort *)((short)&DAT_070077 + 1) < puVar27) {
      puVar27 = (ushort *)((short)CC6 + -0x77);
    }
    CCM1 = uVar6 & 0xff | 0x600;
    in_r2 = (ushort *)((short)CC6 - T0);
    CC6 = puVar27;
    goto code_r0x0a01c4;
  case 0xa3:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xa4:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xa5:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xa6:
    goto code_r0x0a03c2;
  case 0xa7:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xa8:
switchD_0a0736_caseD_a8:
    puVar33 = unaff_r7;
LAB_0a0282:
    puVar19 = puVar27;
    if (puVar33 <= puVar27) {
      puVar19 = puVar33;
    }
    CC6 = (ushort *)(((short)puVar27 - (short)puVar19) + (short)unaff_r6);
    if ((DAT_00fd88 & 2) == 0) {
      CCM1 = uVar6 & 0xff | 0xd00;
    }
    else {
      CCM1 = uVar6 & 0xff | 0xe00;
      DAT_00fd88 = DAT_00fd88 | 0x200;
    }
    if ((CC6 != T1) && (-1 < (short)CC6 - (short)T1)) {
      DAT_00cd2b = 4;
      return in_r4;
    }
    DAT_00cd2b = 4;
    CC6IC = CC6IC | 0x80;
    return in_r4;
  case 0xa9:
    param_1 = *(ushort **)((uint3)((ushort)(param_1 + 1) & 0x3fff) + 0x70000);
    goto code_r0x0a410a;
  case 0xaa:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xab:
code_r0x0a01c4:
    in_r2 = (ushort *)-(short)in_r2;
    uVar35 = (ushort)((short)in_r2 < 0);
switchD_0a0736_caseD_db:
    if ((bool)((byte)uVar35 & 1)) {
      in_r2 = in_r2 + 0x3c;
    }
    if (in_r2 == (ushort *)0x0) {
      return in_r4;
    }
    CC6IC = CC6IC | 0x80;
    return in_r4;
  case 0xac:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xad:
    param_2 = (ushort *)(DAT_00d058 >> 6);
  case 0xbd:
    uVar34 = lib_sub_u16_sat_s16(param_2);
    param_1 = (ushort *)lib_add_u16_s16_sat_u16(DAT_00d05a,uVar34);
switchD_0a0736_caseD_dd:
    uVar34 = lib_div_shl16_rnd_sat(param_1,DAT_00d05c);
    uVar30 = lib_sub_u16_sat_s16(v_air_flow_cyl,DAT_00d050);
    uVar34 = lib_mul_s16_u16_shr16(uVar30,uVar34);
    param_1 = (ushort *)&DAT_070010;
switchD_0a0736_caseD_9d:
    param_1 = (ushort *)lib_sub_u16_sat_s16(param_1,DAT_00d05a);
switchD_0a0736_caseD_cd:
    in_r4 = (ushort *)lib_div_s16_u16_rnd_l(param_1,DAT_00d05c << 1);
switchD_0a0736_caseD_fd:
    ppuVar17 = &puStack_a;
    puStack_a = in_r4;
    param_1 = DAT_00d052;
    param_2 = DAT_00d04e;
switchD_0a0736_caseD_ed:
    uVar30 = lib_sub_u16_sat_s16(param_1,param_2);
    uVar30 = lib_mul_q14_sat(uVar30,*ppuVar17);
    DAT_00d050 = DAT_00d04e;
    uVar34 = lib_add_sat_s16(uVar34,uVar30);
    DAT_00d04e = (ushort *)lib_add_u16_s16_sat_u16(DAT_00d054,uVar34);
    DAT_00d054 = DAT_00d052;
    DAT_00d052 = (ushort *)v_air_flow_cyl;
    v_evap_air_flow_dly = (ushort *)lib_lerp_u16(v_evap_air_flow_dly,DAT_00d04e,c_evap_flow_pt1);
    return v_evap_air_flow_dly;
  case 0xae:
    if ((byte)((char)((ushort)puVar27 >> 8) + 0x78U) < (byte)auStack_8) {
      if (v_coil_on_bits == 0) {
        T2 = 0x2e;
        T2CON = 0xdc;
        DAT_00f714 = T1;
      }
      CC6 = (ushort *)((short)CC6 + v_coil_dwell_cold);
      CCM1 = uVar6 & 0xff | 0xd00;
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
  case 0xaf:
    unaff_r6 = DAT_00e5ce;
    unaff_r9 = v_mon_tq_loss_f;
    goto code_r0x0a800e;
  case 0xb0:
switchD_0a0736_caseD_b0:
    if (0x1dff < in_MDL) goto LAB_0a078a;
LAB_0a078e:
    uVar35 = (ushort)DAT_070d30 * 0x10 + 0x2000;
    bVar26 = (byte)(uVar35 - in_MDL >> 8);
    if (uVar35 < in_MDL) {
      bVar26 = 0;
    }
    if ((v_pwr_flags & 4) == 0) {
      puVar27 = CC7 + -0x10;
    }
    else {
      puVar27 = CC7 + -0x2e;
    }
    if ((short)puVar27 < 0) {
      puVar27 = puVar27 + 0x3c;
    }
    if ((byte)puVar27 < bVar26) {
      bVar26 = bVar26 - (byte)puVar27;
      if (bVar26 < 0x10) {
        if ((v_crk_flags2 & 0x100) == 0) {
          puVar27 = (ushort *)(ushort)bVar26;
          unaff_r6 = (ushort *)((short)CC7 + (short)puVar27);
          DAT_00cd2c = 2;
        }
        else {
          puVar27 = (ushort *)&DAT_070001;
          unaff_r6 = (ushort *)((short)CC7 + 1);
          DAT_00cd2c = 0x12;
        }
      }
      else {
        puVar27 = (ushort *)&DAT_070010;
        unaff_r6 = CC7 + 8;
      }
      if ((ushort *)((short)&DAT_070077 + 1) < unaff_r6) {
        unaff_r6 = unaff_r6 + -0x3c;
      }
LAB_0a080a:
      puVar33 = (ushort *)-((short)CC7 - T0);
      if ((short)puVar33 < 0) {
        puVar33 = puVar33 + 0x3c;
      }
      if (puVar33 < puVar27) {
        CC7 = unaff_r6;
        CCM1 = CCM1 | 0x6000;
        return in_r4;
      }
      CC7 = unaff_r6;
      CCM1 = CCM1 | 0x6000;
      CC7IC = CC7IC | 0x80;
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
    uVar35 = (ushort)DAT_070d30 << 4;
    bVar26 = (char)(uVar35 >> 8) + 0x21;
    uVar28 = CONCAT11(bVar26 - (byte)puVar11,(char)uVar35);
    if (bVar26 < (byte)puVar11) {
      uVar28 = uVar35 & 0xff;
    }
    puVar11 = (undefined1 *)
              (*(short *)((uint3)DAT_00fcfe + 0xfffe) - *(short *)((uint3)DAT_00fcfe + 0xfffc));
    if ((undefined1 *)&DAT_070016 <= puVar11) {
      v_tooth_period = puVar11;
    }
    if ((ushort)((uint)uVar28 * ZEXT24(v_tooth_period) >> 0x10) < 0x100) {
      puVar27 = (ushort *)CONCAT11(MDH,DAT_00fe0f);
    }
    else {
      puVar27 = (ushort *)0xffff;
    }
    if ((ushort)(ZEXT24(v_tooth_period) * 0x1e00 >> 0x10) < 0x100) {
      puVar33 = (ushort *)CONCAT11(MDH,DAT_00fe0f);
    }
    else {
      puVar33 = (ushort *)0xffff;
    }
    if (((v_crk_flags2 & 0x100) != 0) && ((undefined1 *)0x493d < puVar33)) {
      puVar33 = (ushort *)0x493e;
    }
    if (v_coil_dwell <= puVar33) {
      puVar33 = v_coil_dwell;
    }
    puVar19 = puVar27;
    if (puVar33 <= puVar27) {
      puVar19 = puVar33;
    }
    CC7 = (ushort *)(((short)puVar27 - (short)puVar19) + (short)CC15);
    DAT_00cd2c = 4;
    if ((DAT_00fd88 & 4) == 0) {
      CCM1 = CCM1 | 0xd000;
    }
    else {
      CCM1 = CCM1 | 0xe000;
      DAT_00fd88 = DAT_00fd88 | 0x400;
    }
switchD_0a0736_caseD_d6:
    if ((CC7 != T1) && (-1 < (short)CC7 - (short)T1)) {
      return in_r4;
    }
    CC7IC = CC7IC | 0x80;
    return in_r4;
  case 0xb1:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xb2:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xb3:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xb5:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xb6:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xb7:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xb8:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xb9:
    in_r10 = in_r10 + in_MDL;
    in_r4 = param_3;
  case 0xc9:
    in_r1 = (ushort *)(param_4 + (short)in_r3);
    in_r3 = (ushort *)((short)in_r3 + 1);
    bVar26 = (byte)in_r4;
    if (bVar26 < (byte)*in_r1) {
      uVar35 = (ushort)(bVar26 < (byte)*in_r3) << 1 | (ushort)(bVar26 == (byte)*in_r3) << 3;
switchD_0a0736_caseD_e9:
      if ((bool)((byte)(uVar35 >> 3) | (byte)(uVar35 >> 1) & 1)) goto LAB_0a40e6;
      do {
        in_r1 = (ushort *)((short)in_r1 + -1);
      } while ((byte)in_r4 < (byte)*in_r1);
    }
    in_r10 = (short)in_r1 + (in_r10 - (short)in_r3);
LAB_0a40e6:
    DPP0 = 0x1c;
    return (ushort *)(ushort)*(byte *)((uint3)in_r10 + ZEXT23(param_1) * 0x4000);
  case 0xba:
    uVar35 = (short)puVar27 - (short)DAT_00f70c;
    puVar11 = (undefined1 *)
              ((short)unaff_r9 + ((1 - (short)DAT_00f70e) - (ushort)(puVar27 < DAT_00f70c)));
    if ((puVar11 < DAT_00f710 || puVar11 == DAT_00f710 && uVar35 < T3) ||
       (((short)puVar11 - (short)DAT_00f710 == (ushort)(uVar35 < T3) && (uVar35 - T3 < 0x38)))) {
      v_pwr_flags = v_pwr_flags & 0xfbff;
      uVar35 = 0x8000;
    }
    else {
      uVar35 = ((v_pwr_flags & 0x400) >> 10 ^ 1) << 0xf;
      v_pwr_flags = v_pwr_flags | 0x400;
    }
    if ((DAT_00f710 == (undefined1 *)0x0) && ((T3 & 0x8000) == 0)) {
      uVar35 = uVar35 | T3;
    }
    else {
      uVar35 = uVar35 | 0x7fff;
    }
    if ((v_pwr_flags & 2) == 0) {
      v_coil_burn_time = uVar35;
      uVar35 = DAT_00f6f8;
    }
    DAT_00f6f8 = uVar35;
    sVar29 = T0;
    if (T0 == 0) {
      sVar29 = 0x78;
    }
    sVar29 = sVar29 - (short)CC6;
    if (sVar29 == 0) {
      puVar11 = auStack_8 + (short)((uint)(ushort)((short)in_r2 << 8) * ZEXT24(auStack_8) >> 0x10);
    }
    else {
      if (sVar29 < 0) {
        sVar29 = sVar29 + 0x78;
      }
      if (sVar29 == 1) {
        puVar11 = (undefined1 *)((uint)(ushort)((short)in_r2 << 8) * ZEXT24(auStack_8) >> 0x10);
      }
      else {
        puVar11 = (undefined1 *)0x0;
      }
    }
    CC6 = (ushort *)(puVar11 + (short)CC15);
    if ((DAT_00fd88 & 0x200) == 0) {
      CCM1 = uVar6 & 0xff | 0xd00;
    }
    else {
      CCM1 = uVar6 & 0xff | 0xe00;
    }
    if ((CC6 == T1) || ((short)CC6 - (short)T1 < 0)) {
      CC6IC = CC6IC | 0x80;
    }
    DAT_00cd2b = 10;
    DAT_00fde0 = DAT_00fde0 & 0xfffe;
    return in_r4;
  case 0xbb:
    goto switchD_0a0736_caseD_bb;
  case 0xbc:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xbe:
switchD_0a0736_caseD_be:
    DAT_00f70e = puVar12;
    if ((T1IC & 0x80) != 0) {
      DAT_00f70e = puVar12 + 1;
    }
LAB_0a0ce0:
    __atomic(1);
    T3CON = T3CON & 0xffab | 0xff;
    DAT_00f70c = unaff_r9;
switchD_0a0736_caseD_e:
    uVar35 = (v_pwr_flags & 4) >> 2 ^ (v_pwr_flags & 0x100) >> 8;
    if (uVar35 == 0) {
      CC7 = (ushort *)&DAT_070020;
    }
    else {
      CC7 = (ushort *)0x5c;
    }
    CCM1 = CCM1 & 0xfff | 0x6000;
    v_pwr_flags = v_pwr_flags & 0xfffb | uVar35 << 2;
    DAT_00fd88 = DAT_00fd88 & 0xfbff;
    DAT_00cd2c = 0;
    return in_r4;
  case 0xbf:
    DP4 = DP4 & 0xefff;
code_r0x0a800e:
    if (unaff_r9 != (ushort *)~(ushort)unaff_r6) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
switchD_0a0736_caseD_df:
    param_3 = (ushort *)((ushort)c_mon_loss_filt_k << 8);
    puVar27 = (ushort *)0xcd30;
    param_2 = param_1;
code_r0x0a8024:
    v_mon_tq_loss_f = (ushort *)lib_lerp_s16(puVar27,param_2,param_3);
    DAT_00e5ce = (ushort *)~(ushort)v_mon_tq_loss_f;
    uVar35 = lib_absdiff_s16(v_mon_tq_loss_f,v_mon_tq_loss2);
    DAT_00e5c2 = uVar35;
    bVar26 = lib_map2d_u8_x8y8(0x8a1a,v_mon_rpm,v_mon_load_main);
    uVar34 = lib_sub_s16_u16_sat_s16(v_mon_tq_reserve,(ushort)bVar26 << 6);
    bVar26 = lib_map1d_u8_x8(0x8a26,v_mon_coolant);
    uVar34 = lib_sub_s16_u16_sat_s16(uVar34,(ushort)bVar26 << 6);
    sVar29 = v_idle_adapt_ac_used;
    if (v_idle_adapt_ac_used <= c_mon_loss_ac_adapt_min * 0x40) {
      sVar29 = c_mon_loss_ac_adapt_min * 0x40;
    }
    uVar34 = lib_add_sat_s16(uVar34,sVar29);
    sVar29 = v_tq_loss_aux;
    if (v_tq_loss_aux <= c_mon_loss_e4ec_min) {
      sVar29 = c_mon_loss_e4ec_min;
    }
    DAT_00e5c8 = lib_add_sat_s16(uVar34,sVar29);
    if (((DAT_00fd30 & 8) == 0) ||
       ((sVar29 = v_idle_adapt_1_rpm, v_mon_trans_mode != '\x01' && (v_mon_trans_mode != '\x03'))))
    {
      sVar29 = v_idle_adapt_0_rpm;
    }
    if (sVar29 <= c_mon_loss_idle_adapt_min * 0x40) {
      sVar29 = c_mon_loss_idle_adapt_min * 0x40;
    }
    v_mon_tq_loss_min = lib_add_sat_s16(DAT_00e5c8,sVar29);
    if ((v_mon_tq_loss < v_mon_tq_loss_min) || ((ushort)c_mon_loss_diff_tol * 0x40 < uVar35)) {
      puVar27 = (ushort *)mon_cnt_inc(0xcb92,0xcb93,c_mon_loss_step,c_mon_loss_limit);
      if ((PSW & 0x40) != 0) {
        v_tq_flags = v_tq_flags | 4;
        DAT_00fdfe = DAT_00fdfe & 0xff7f;
      }
    }
    else {
      puVar27 = (ushort *)mon_cnt_dec(0xcb92,0xcb93);
    }
    v_mon_flow_cnt2 = v_mon_flow_cnt2 << 4;
    return puVar27;
  case 0xc1:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xc2:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xc3:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xc5:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xc6:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 199:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 200:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xca:
    CCM1 = CCM1 | 0xf0;
                    /* WARNING: Could not recover jumptable at 0x0a0e5a. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    puVar27 = (ushort *)(*(code *)((uint3)*(ushort *)((uint3)DAT_00cd2d + 0x9369c) | 0xa0000))();
    return puVar27;
  case 0xcb:
    goto switchD_0a0736_caseD_cb;
  case 0xcd:
    goto switchD_0a0736_caseD_cd;
  case 0xce:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xd0:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xd1:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xd3:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xd4:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xd5:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xd6:
    goto switchD_0a0736_caseD_d6;
  case 0xd7:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xd9:
code_r0x0a410a:
    param_4 = *(short *)((uint3)((ushort)in_r3 & 0x3fff) + 0x70000);
    in_r1 = (ushort *)((ushort)*(byte *)((uint3)((ushort)in_r2 & 0x3fff) + 0x70000) + (short)in_r2);
    in_r2 = (ushort *)((short)in_r2 + 1);
    in_r4 = param_2;
switchD_0a0736_caseD_f9:
    bVar26 = (byte)in_r4;
    if (bVar26 < (byte)*in_r1) {
      if (bVar26 != (byte)*in_r2 && (byte)*in_r2 <= bVar26) {
        do {
          in_r1 = (ushort *)((short)in_r1 + -1);
        } while (bVar26 < (byte)*in_r1);
        goto LAB_0a412a;
      }
    }
    else {
LAB_0a412a:
      in_r10 = in_r10 + ((short)in_r1 - (short)in_r2) * param_4;
    }
    puVar27 = in_r3 + param_4;
    if (param_3 < (ushort *)*puVar27) {
      puVar1 = in_r3 + 1;
      if (param_3 == (ushort *)*puVar1 || param_3 < (ushort *)*puVar1) goto LAB_0a4152;
      do {
        puVar27 = puVar27 + -1;
      } while (param_3 < (ushort *)*puVar27);
    }
    in_r10 = in_r10 + ((ushort)((short)puVar27 - (short)(in_r3 + 1)) >> 1);
LAB_0a4152:
    DPP0 = 0x1c;
    return (ushort *)(ushort)*(byte *)((uint3)in_r10 + ZEXT23(param_1) * 0x4000);
  case 0xda:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xdb:
    goto switchD_0a0736_caseD_db;
  case 0xdc:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xdd:
    goto switchD_0a0736_caseD_dd;
  case 0xdf:
    goto switchD_0a0736_caseD_df;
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
    sVar29 = ((ushort)auStack_8 >> 1) + DAT_00f69a;
    uVar35 = (*(ushort *)sVar29 >> 1) + (*(ushort *)((short)in_r2 + sVar29) >> 1);
    uVar28 = uVar35;
    if (uVar35 <= v_maf_seg_max) {
      uVar28 = v_maf_seg_max;
    }
    v_maf_seg_max = uVar28;
    uVar28 = uVar35;
    if (v_maf_seg_min <= uVar35) {
      uVar28 = v_maf_seg_min;
    }
    v_maf_seg_min = uVar28;
    if ((DAT_00fd18 & 2) == 0) {
      bVar5 = CARRY2(DAT_00f69e,uVar35);
      DAT_00f69e = DAT_00f69e + uVar35;
      DAT_00f6a0 = DAT_00f6a0 + (ushort)bVar5;
      DAT_00f6a6 = DAT_00f6a6 + 1;
    }
    else {
      bVar5 = CARRY2(DAT_00f6a2,uVar35);
      DAT_00f6a2 = DAT_00f6a2 + uVar35;
      DAT_00f6a4 = DAT_00f6a4 + (ushort)bVar5;
      DAT_00f6a8 = DAT_00f6a8 + 1;
    }
    uVar35 = DAT_00f9b0 & 0x3ff;
    if ((DAT_00fd18 & 1) == 0) {
      __atomic(3);
      bVar5 = CARRY2(DAT_00fcb2,uVar35);
      DAT_00fcb2 = DAT_00fcb2 + uVar35;
      DAT_00fcb4 = DAT_00fcb4 + (ushort)bVar5;
      DAT_00fcb6 = DAT_00fcb6 + 1;
    }
    else {
      __atomic(3);
      bVar5 = CARRY2(DAT_00fcb8,uVar35);
      DAT_00fcb8 = DAT_00fcb8 + uVar35;
      DAT_00fcba = DAT_00fcba + (ushort)bVar5;
      DAT_00fcbc = DAT_00fcbc + 1;
    }
    v_tick_div5 = v_tick_div5 + -1;
    if (v_tick_div5 == '\0') {
      v_sys_flags = v_sys_flags | 0x2000;
      v_tick_div5 = '\x05';
    }
    uVar35 = v_adc_kl15 & 0x3ff;
    if ((v_crk_flags & 1) == 0) {
      if (uVar35 < 0xa5) {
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
    else if (uVar35 < 0xf9) {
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
      DAT_00f71c = DAT_00f71c + uVar35;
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
      puVar15 = (undefined1 *)(ushort)DAT_00cd18;
      goto switchD_0a0736_caseD_f8;
    }
    break;
  case 0xe5:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xe6:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xe7:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xe8:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xe9:
    goto switchD_0a0736_caseD_e9;
  case 0xeb:
    goto switchD_0a0736_caseD_eb;
  case 0xec:
    return in_r4;
  case 0xed:
    goto switchD_0a0736_caseD_ed;
  case 0xee:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xef:
    _BUSCON1 = _BUSCON1 & 0xfffb;
    goto code_r0x0a81d8;
  case 0xf0:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xf1:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xf2:
                    /* WARNING: Could not recover jumptable at 0x0a1f40. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    puVar27 = (ushort *)(*(code *)(ZEXT23(in_r1) | 0xa0000))();
    return puVar27;
  case 0xf3:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xf4:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xf5:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xf6:
    goto LAB_0a1dc2;
  case 0xf8:
switchD_0a0736_caseD_f8:
                    /* WARNING: Could not recover jumptable at 0x0a1c84. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    puVar27 = (ushort *)(*(code *)((uint3)*(ushort *)(puVar15 + -0x491e) | 0xa0000))();
    return puVar27;
  case 0xf9:
    goto switchD_0a0736_caseD_f9;
  case 0xfa:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xfb:
    DPP0 = DPP0 + sRam00f0f7;
    if ((ushort *)((short)&DAT_070077 + 1) < unaff_r6) {
      unaff_r6 = unaff_r6 + -0x3c;
    }
    CCM1 = uVar6 & 0xff | 0x600;
    in_r2 = (ushort *)((short)in_r2 - T0);
    CC6 = unaff_r6;
switchD_0a0736_caseD_34:
    in_r2 = (ushort *)-(short)in_r2;
    uVar35 = (ushort)((short)in_r2 < 0);
switchD_0a0736_caseD_bb:
    if ((bool)((byte)uVar35 & 1)) {
      in_r2 = in_r2 + 0x3c;
    }
    if (in_r2 < puVar27) {
      return in_r4;
    }
    CC6IC = CC6IC | 0x80;
    return in_r4;
  case 0xfc:
switchD_0a0736_caseD_fc:
    __atomic(1);
    T3CON = T3CON & 0xffab | 0xff;
switchD_0a0736_caseD_24:
    uVar35 = (v_pwr_flags & 8) >> 3 ^ (v_pwr_flags & 0x100) >> 8;
    v_pwr_flags = v_pwr_flags & 0xfff7 | uVar35 << 3;
    DAT_00fd88 = DAT_00fd88 & 0xf7ff;
    if (uVar35 == 0) {
      CC5 = (ushort *)((short)&DAT_07003d + 1);
    }
    else {
      CC5 = (ushort *)&DAT_070002;
    }
switchD_0a0736_caseD_65:
    CCM1 = CCM1 & 0xff9f | 0xf0;
    DAT_00cd2d = 0;
    return in_r4;
  case 0xfd:
    goto switchD_0a0736_caseD_fd;
  case 0xfe:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xff:
    goto switchD_0a0736_caseD_ff;
  }
  if ((v_nvm_flags & 0x4000) != 0) {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
LAB_0a1dc2:
  DAT_00f414 = DAT_00f414 + 1;
  return in_r4;
}


/* ---- disassembly ----
0a00c6  jb 0xfd8e.0x8,0x0a00d6
0a00ca  shr r5,#0x8
0a00cc  add r6,r5
0a00ce  movb RL0,#0x2
0a00d0  movb 0xcd2b,RL0
0a00d4  jmpr cc_UC,0x0a00ea
0a00d6  LAB_0a00d6: mov r5,#0x1
0a00d8  add r6,r5
0a00da  movb RL0,#0x12
0a00de  movb 0xcd2b,RL0
0a00e2  jmpr cc_UC,0x0a00ea
0a00ea  LAB_0a00ea: cmp r6,#0x78
0a00ee  jmpr cc_ULE,0x0a00f4
0a00f0  sub r6,#0x78
0a00f4  LAB_0a00f4: mov 0xfe8c,r6
0a00f8  bfldh 0xff54,#0xf,#0x6
0a00fc  sub r2,0xfe50
0a0100  caseD_34: neg r2
0a0102  cmp r2,#0x0
0a0104  caseD_bb: jmpr cc_SGE,0x0a010a
0a0106  add r2,#0x78
0a010a  LAB_0a010a: cmp r2,r5
0a010c  jmpr cc_C,0x0a0110
0a010e  bset 0xff84.0x7
0a0110  LAB_0a0110: jmpa cc_UC,0x0a070a
0a011e  bclr r15.0xf
0a0120  sub r0,r5
0a0122  cmp r0,#0x16
0a0126  jmpr cc_NC,0x0a012e
0a0128  mov r0,0xf77c
0a012c  jmpr cc_UC,0x0a0132
0a012e  LAB_0a012e: mov 0xf77c,r0
0a0132  LAB_0a0132: movbz 0xfe0c,0xf6ed
0a0136  mov r5,0xf6ec
0a013a  shl r5,#0x8
0a013c  mov 0xfe0e,r5
0a0140  caseD_a2: cmp 0xfe0c,#0x49
0a0144  jmpr cc_C,0x0a0156
0a0146  jmpr cc_UGT,0x0a014e
0a0148  cmp 0xfe0e,#0x3e00
0a014c  jmpr cc_C,0x0a0156
0a014e  LAB_0a014e: mov 0xfe0c,#0x49
0a0152  mov 0xfe0e,#0x3e00
0a0156  LAB_0a0156: divlu r0
0a0158  jb 0xff10.0x2,0x0a0166
0a015c  mov r6,0xfe0e
0a0160  cmp r6,#0x1e00
0a0164  jmpr cc_C,0x0a016a
0a0166  LAB_0a0166: mov r6,#0x1e00
0a016a  LAB_0a016a: mov r0,0xfe8c
0a016e  jb 0xfd8a.0x1,0x0a0176
0a0172  sub r0,#0x2
0a0174  jmpr cc_UC,0x0a017a
0a0176  LAB_0a0176: sub r0,#0x3e
0a017a  LAB_0a017a: cmp r0,#0x0
0a017c  jmpr cc_SGE,0x0a0182
0a017e  add r0,#0x78
0a0182  LAB_0a0182: jnb 0xfd8a.0x1,0x0a018c
0a0186  mov r5,#0x0
0a0188  movb RL5,[r8]
0a018a  jmpr cc_UC,0x0a0190
0a018c  LAB_0a018c: mov r5,#0x0
0a018e  movb RL5,[r8]
0a0190  LAB_0a0190: shl r5,#0x4
0a0192  add r5,#0x2000
0a0196  sub r5,r6
0a0198  jmpr cc_NC,0x0a019e
0a019a  mov r5,0xff1c
0a019e  LAB_0a019e: cmpb RH5,RL0
0a01a0  jmpr cc_UGT,0x0a01a4
0a01a2  jmpr cc_UC,0x0a01d8
0a01a4  LAB_0a01a4: mov r2,0xfe8c
0a01a8  mov r5,0xfe8c
0a01ac  add r5,#0x1
0a01ae  cmp r5,#0x78
0a01b2  jmpr cc_ULE,0x0a01b8
0a01b4  sub r5,#0x78
0a01b8  LAB_0a01b8: mov 0xfe8c,r5
0a01bc  bfldh 0xff54,#0xf,#0x6
0a01c0  sub r2,0xfe50
0a01c4  neg r2
0a01c6  cmp r2,#0x0
0a01c8  caseD_db: jmpr cc_SGE,0x0a01ce
0a01ca  add r2,#0x78
0a01ce  LAB_0a01ce: cmp r2,#0x1
0a01d0  jmpr cc_C,0x0a01d4
0a01d2  bset 0xff84.0x7
0a01d4  LAB_0a01d4: jmpa cc_UC,0x0a070a
0a01d8  LAB_0a01d8: mov 0xfe8c,0xfe50
0a01dc  mov r6,0xfe9e
0a01e0  cmp 0xfe8c,0xfe50
0a01e4  jmpr cc_NE,0x0a01d8
0a01e6  mov r0,0xfe8c
0a01ea  jb 0xfd8a.0x1,0x0a01f2
0a01ee  sub r0,#0x2
0a01f0  jmpr cc_UC,0x0a01f6
0a01f2  LAB_0a01f2: sub r0,#0x3e
0a01f6  LAB_0a01f6: cmp r0,#0x0
0a01f8  jmpr cc_SGE,0x0a01fe
0a01fa  add r0,#0x78
0a01fe  LAB_0a01fe: jnb 0xfd8a.0x1,0x0a0208
0a0202  mov r5,#0x0
0a0204  movb RL5,[r8]
0a0206  jmpr cc_UC,0x0a020c
0a0208  LAB_0a0208: mov r5,#0x0
0a020a  movb RL5,[r8]
0a020c  LAB_0a020c: shl r5,#0x4
0a020e  addb RH5,#0x21
0a0212  subb RH5,RL0
0a0214  jmpr cc_NC,0x0a021a
0a0216  movb RH5,0xff1c
0a021a  LAB_0a021a: mov r7,0xfcfe
0a021e  mov r2,[r7+#0xfffc]
0a0222  mov r7,[r7+#0xfffe]
0a0226  sub r7,r2
0a0228  cmp r7,#0x16
0a022c  jmpr cc_NC,0x0a0234
0a022e  mov r7,0xf77c
0a0232  jmpr cc_UC,0x0a0238
0a0234  LAB_0a0234: mov 0xf77c,r7
0a0238  LAB_0a0238: mulu r5,r7
0a023a  cmp 0xfe0c,#0xff
0a023e  jmpr cc_ULE,0x0a0246
0a0240  mov r5,0xff1e
0a0244  jmpr cc_UC,0x0a024e
0a0246  LAB_0a0246: movb RL5,0xfe0f
0a024a  movb RH5,0xfe0c
0a024e  LAB_0a024e: mov r0,#0x1e00
0a0252  mulu r7,r0
0a0254  cmp 0xfe0c,#0xff
0a0258  jmpr cc_ULE,0x0a0260
0a025a  mov r0,0xff1e
0a025e  jmpr cc_UC,0x0a0268
0a0260  LAB_0a0260: movb RL0,0xfe0f
0a0264  movb RH0,0xfe0c
0a0268  LAB_0a0268: mov r7,r0
0a026a  jnb 0xfd8e.0x8,0x0a0278
0a026e  cmp r7,#0x493e
0a0272  jmpr cc_C,0x0a0278
0a0274  mov r7,#0x493e
0a0278  LAB_0a0278: mov r2,0xf6ec
0a027c  cmp r2,r7
0a027e  jmpr cc_ULE,0x0a0282
0a0280  caseD_a8: mov r2,r7
0a0282  LAB_0a0282: cmp r5,r2
0a0284  jmpr cc_NC,0x0a0288
0a0286  mov r2,r5
0a0288  LAB_0a0288: sub r5,r2
0a028a  add r5,r6
0a028c  mov 0xfe8c,r5
0a0290  movb RL5,#0x4
0a0292  movb 0xcd2b,RL5
0a0296  jnb 0xfd88.0x1,0x0a02a2
0a029a  bfldh 0xff54,#0xf,#0xe
0a029e  bset 0xfd88.0x9
0a02a0  jmpr cc_UC,0x0a02a6
0a02a2  LAB_0a02a2: bfldh 0xff54,#0xf,#0xd
0a02a6  LAB_0a02a6: cmp 0xfe8c,0xfe52
0a02aa  jmpr cc_EQ,0x0a02b0
0a02ac  jmpa cc_NN,0x0a070a
0a02b0  LAB_0a02b0: bset 0xff84.0x7
0a02b2  jmpa cc_UC,0x0a070a
0a02f0  caseD_86: add r2,0xf052
0a02f4  movbz r5,0xcd33
0a02f8  mov r0,#0x2
0a02fa  mov [r5+#0xf704],r0
0a02fe  mov [r5+#0xf6fc],r2
0a0302  caseD_36: cmpb RL5,0xcd32
0a0306  jmpr cc_EQ,0x0a0338
0a0308  mov r6,r5
0a030a  sub r5,#0x2
0a030c  and r5,#0x7
0a030e  mov r0,[r5+#0xf6fc]
0a0312  sub r0,r2
0a0314  jmpr cc_N,0x0a034c
0a0316  mov r0,[r5+#0xf6fc]
0a031a  mov [r5+#0xf6fc],r2
0a031e  mov [r6+#0xf6fc],r0
0a0322  mov r0,[r5+#0xf704]
0a0326  mov r2,[r6+#0xf704]
0a032a  mov [r5+#0xf704],r2
0a032e  mov [r6+#0xf704],r0
0a0332  mov r2,[r5+#0xf6fc]
0a0336  jmpr cc_UC,0x0a0302
0a0338  LAB_0a0338: mov 0xfe76,r2
0a033c  bfldh 0xff26,#0xf0,#0xe0
0a0340  cmp 0xfe76,0xf052
0a0344  jmpr cc_EQ,0x0a0348
0a0346  jmpr cc_NN,0x0a034c
0a0348  LAB_0a0348: extr #0x1
0a034a  bset 0xff76.0x7
0a034c  LAB_0a034c: movbz r5,0xcd33
0a0350  add r5,#0x2
0a0352  and r5,#0x7
0a0354  movb 0xcd33,RL5
0a0358  mov r0,0xfe50
0a035c  jnb 0xfd8a.0x1,0x0a0366
0a0360  subb RL0,#0x3e
0a0364  jmpr cc_UC,0x0a0368
0a0366  LAB_0a0366: subb RL0,#0x2
0a0368  LAB_0a0368: cmpb RL0,#0x0
0a036a  jmpr cc_SGE,0x0a0370
0a036c  addb RL0,#0x78
0a0370  LAB_0a0370: cmpb RL0,#0x20
0a0374  jmpr cc_C,0x0a0378
0a0376  jmpr cc_UC,0x0a03b4
0a0378  LAB_0a0378: movb RL5,#0x6
0a037a  movb 0xcd2b,RL5
0a037e  jnb 0xfd8a.0x1,0x0a038c
0a0382  movb RH2,#0x5e
0a0386  movb RH5,#0x3e
0a038a  jmpr cc_UC,0x0a0392
0a038c  LAB_0a038c: movb RH2,#0x22
0a0390  movb RH5,#0x2
0a0392  LAB_0a0392: movbz 0xfe8c,RH2
0a0396  bfldh 0xff54,#0xf,#0x6
0a039a  subb RH5,0xfe50
0a039e  negb RH5
0a03a0  cmpb RH5,#0x0
0a03a2  jmpr cc_SGE,0x0a03a8
0a03a4  addb RH5,#0x78
0a03a8  LAB_0a03a8: cmpb RH5,#0x20
0a03ac  jmpr cc_C,0x0a03b0
0a03ae  bset 0xff84.0x7
0a03b0  LAB_0a03b0: jmpa cc_UC,0x0a070a
0a03b4  LAB_0a03b4: jnb 0xfd8a.0x1,0x0a03ce
0a03b8  mov r2,#0x0
0a03ba  movb RL2,[r8]
0a03bc  shl r2,#0x4
0a03be  addb RH2,#0x20
0a03c2  movb RL5,RH2
0a03c4  addb RH2,#0x3e
0a03c8  movb RH5,#0x3e
0a03cc  jmpr cc_UC,0x0a03de
0a03ce  LAB_0a03ce: mov r2,#0x0
0a03d0  movb RL2,[r8]
0a03d2  shl r2,#0x4
0a03d4  addb RH2,#0x20
0a03d8  movb RL5,RH2
0a03da  addb RH2,#0x2
0a03dc  movb RH5,#0x2
0a03de  LAB_0a03de: cmpb RH2,#0x78
0a03e2  jmpr cc_ULE,0x0a03e8
0a03e4  subb RH2,#0x78
0a03e8  LAB_0a03e8: movbz 0xfe8c,RH2
0a03ec  bfldh 0xff54,#0xf,#0x6
0a03f0  subb RH5,0xfe50
0a03f4  negb RH5
0a03f6  cmpb RH5,#0x0
0a03f8  jmpr cc_SGE,0x0a03fe
0a03fa  addb RH5,#0x78
0a03fe  LAB_0a03fe: cmpb RH5,RL5
0a0400  jmpr cc_C,0x0a0404
0a0402  bset 0xff84.0x7
0a0404  LAB_0a0404: movb RL5,#0x8
0a0406  movb 0xcd2b,RL5
0a040a  jmpa cc_UC,0x0a070a
0a0440  caseD_ba: bclr 0xfde0.0x0
0a0442  add r9,#0x1
0a0444  jmpr cc_UC,0x0a045e
0a045e  LAB_0a045e: sub r5,0xf70c
0a0462  subc r9,0xf70e
0a0466  sub r5,0xfe42
0a046a  subc r9,0xf710
0a046e  jmpr cc_C,0x0a047a
0a0470  cmp r9,#0x0
0a0472  jmpr cc_UGT,0x0a0482
0a0474  cmp r5,#0x38
0a0478  jmpr cc_NC,0x0a0482
0a047a  LAB_0a047a: bclr 0xfd8a.0xa
0a047c  mov r5,#0x8000
0a0480  jmpr cc_UC,0x0a048a
0a0482  LAB_0a0482: mov r5,#0x0
0a0484  bmovn r5.0xf,0xfd8a.0xa
0a0488  bset 0xfd8a.0xa
0a048a  LAB_0a048a: mov r9,0xf710
0a048e  jmpr cc_NE,0x0a049c
0a0490  mov r9,0xfe42
0a0494  jb r9.0xf,0x0a049c
0a0498  or r5,r9
0a049a  jmpr cc_UC,0x0a04a0
0a049c  LAB_0a049c: or r5,#0x7fff
0a04a0  LAB_0a04a0: jnb 0xfd8a.0x1,0x0a04aa
0a04a4  mov 0xf6f8,r5
0a04a8  jmpr cc_UC,0x0a04ae
0a04aa  LAB_0a04aa: mov 0xf6f4,r5
0a04ae  LAB_0a04ae: jmpr cc_UC,0x0a04b0
0a04b0  LAB_0a04b0: mov r5,0xfe50
0a04b4  mov r6,0xfe9e
0a04b8  cmp r5,0xfe50
0a04bc  jmpr cc_NE,0x0a04b0
0a04be  cmp r5,#0x0
0a04c0  jmpr cc_NE,0x0a04c6
0a04c2  mov r5,#0x78
0a04c6  LAB_0a04c6: sub r5,0xfe8c
0a04ca  jmpr cc_EQ,0x0a04e6
0a04cc  cmp r5,#0x0
0a04ce  jmpr cc_SGE,0x0a04d4
0a04d0  add r5,#0x78
0a04d4  LAB_0a04d4: cmp r5,#0x1
0a04d6  jmpr cc_EQ,0x0a04dc
0a04d8  mov r0,#0x0
0a04da  jmpr cc_UC,0x0a04ee
0a04dc  LAB_0a04dc: shl r2,#0x8
0a04de  mulu r2,r0
0a04e0  mov r0,0xfe0c
0a04e4  jmpr cc_UC,0x0a04ee
0a04e6  LAB_0a04e6: shl r2,#0x8
0a04e8  mulu r2,r0
0a04ea  add r0,0xfe0c
0a04ee  LAB_0a04ee: add r0,r6
0a04f0  mov 0xfe8c,r0
0a04f4  jnb 0xfd88.0x9,0x0a04fe
0a04f8  bfldh 0xff54,#0xf,#0xe
0a04fc  jmpr cc_UC,0x0a0502
0a04fe  LAB_0a04fe: bfldh 0xff54,#0xf,#0xd
0a0502  LAB_0a0502: cmp 0xfe8c,0xfe52
0a0506  jmpr cc_EQ,0x0a050a
0a0508  jmpr cc_NN,0x0a050c
0a050a  LAB_0a050a: bset 0xff84.0x7
0a050c  LAB_0a050c: movb RL5,#0xa
0a050e  movb 0xcd2b,RL5
0a0512  jmpa cc_UC,0x0a070a
0a05d0  LAB_0a05d0: bxor 0xfd8a.0x1,0xfd8a.0x8
0a05d4  bclr 0xfd88.0x9
0a05d6  jnb 0xfd8a.0x1,0x0a05e0
0a05da  mov 0xfe8c,#0x3e
0a05de  jmpr cc_UC,0x0a05e4
0a05e0  LAB_0a05e0: mov 0xfe8c,#0x2
0a05e4  LAB_0a05e4: bfldh 0xff54,#0xf,#0x6
0a05e8  movb RL5,#0x0
0a05ea  movb 0xcd2b,RL5
0a05ee  jmpa cc_UC,0x0a070a
0a060a  caseD_8e: subb RH4,#0x0
0a060c  subb 0xcd36,0xff1e
0a0610  movb RL0,0xcd36
0a0614  cmpb RL0,0xb70e
0a0618  jmpr cc_UGT,0x0a065e
0a061a  mov r5,0xfe52
0a061e  sub r5,r2
0a0620  cmp r5,#0x2bf2
0a0624  jmpr cc_NC,0x0a065e
0a0626  movb RL0,0xb70d
0a062a  addb RL0,#0x2d
0a062e  jb 0xfd8a.0x1,0x0a0648
0a0632  movb RH5,#0x2
0a0634  subb RH5,0xfe50
0a0638  negb RH5
0a063a  cmpb RH5,#0x0
0a063c  jmpr cc_SGE,0x0a0642
0a063e  addb RH5,#0x78
0a0642  LAB_0a0642: cmpb RH5,RL0
0a0644  jmpr cc_C,0x0a0660
0a0646  jmpr cc_UC,0x0a065e
0a0648  LAB_0a0648: movb RH5,#0x3e
0a064c  subb RH5,0xfe50
0a0650  negb RH5
0a0652  cmpb RH5,#0x0
0a0654  jmpr cc_SGE,0x0a065a
0a0656  addb RH5,#0x78
0a065a  LAB_0a065a: cmpb RH5,RL0
0a065c  jmpr cc_C,0x0a0660
0a065e  LAB_0a065e: jmpr cc_UC,0x0a05d0
0a0660  LAB_0a0660: movb RL5,#0x10
0a0664  movb 0xcd2b,RL5
0a0668  mov 0xfe8c,0xf6ee
0a066c  add 0xfe8c,0xfe52
0a0670  bfldh 0xff54,#0xf,#0xe
0a0674  cmp 0xfe8c,0xfe52
0a0678  jmpr cc_EQ,0x0a067c
0a067a  jmpr cc_NN,0x0a067e
0a067c  LAB_0a067c: bset 0xff84.0x7
0a067e  LAB_0a067e: jmpr cc_UC,0x0a070a
0a06c0  caseD_ae: addb RH5,#0x78
0a06c4  cmpb RH5,RL0
0a06c6  jmpr cc_C,0x0a06cc
0a06c8  bclr 0xffc0.0x6
0a06ca  jmpr cc_UC,0x0a05d0
0a06cc  LAB_0a06cc: bset 0xffc0.0x6
0a06ce  bset 0xfd88.0xd
0a06d0  movb RL0,0xcd39
0a06d4  jmpr cc_NE,0x0a06e6
0a06d6  mov 0xfe40,#0x2e
0a06da  mov 0xff40,#0xdc
0a06de  mov r5,0xfe52
0a06e2  mov 0xf714,r5
0a06e6  LAB_0a06e6: bset r0.0x1
0a06e8  movb 0xcd39,RL0
0a06ec  movb RL5,#0xc
0a06ee  movb 0xcd2b,RL5
0a06f2  add 0xfe8c,0xf6f0
0a06f6  bfldh 0xff54,#0xf,#0xd
0a06fa  cmp 0xfe8c,0xfe52
0a06fe  jmpr cc_EQ,0x0a0702
0a0700  jmpr cc_NN,0x0a0704
0a0702  LAB_0a0702: bset 0xff84.0x7
0a0704  LAB_0a0704: jmpr cc_UC,0x0a070a
0a070a  LAB_0a070a: pop 0xfe0e
0a070c  pop 0xfe0c
0a070e  pop 0xff0e
0a0710  pop 0xfe10
0a0712  reti
0a0714  scxt 0xfe10,#0xf304
0a0718  atomic #0x1
0a071a  bfldh 0xff10,#0xf0,#0x90
0a071e  bfldh 0xff54,#0xf0,#0x0
0a0722  scxt 0xff0e,#0x0
0a0726  push 0xfe0c
0a0728  push 0xfe0e
0a072a  mov r8,#0xcd30
0a072e  movbz r5,0xcd2c
0a0732  mov r5,[r5+#0xb686]
0a0736  switchD: jmpi cc_UC,[r5]
0a0738  caseD_0: mov r0,0xfcfe
0a073c  mov r5,[r0+#0xfffc]
0a0740  mov r0,[r0+#0xfffe]
0a0744  sub r0,r5
0a0746  cmp r0,#0x16
0a074a  jmpr cc_NC,0x0a0752
0a074c  mov r0,0xf77c
0a0750  jmpr cc_UC,0x0a0756
0a0752  LAB_0a0752: mov 0xf77c,r0
0a0756  LAB_0a0756: movbz 0xfe0c,0xf6ed
0a075a  mov r5,0xf6ec
0a075e  shl r5,#0x8
0a0760  mov 0xfe0e,r5
0a0764  cmp 0xfe0c,#0x49
0a0768  jmpr cc_C,0x0a077a
0a076a  jmpr cc_UGT,0x0a0772
0a076c  cmp 0xfe0e,#0x3e00
0a0770  jmpr cc_C,0x0a077a
0a0772  LAB_0a0772: mov 0xfe0c,#0x49
0a0776  mov 0xfe0e,#0x3e00
0a077a  LAB_0a077a: divlu r0
0a077c  jb 0xff10.0x2,0x0a078a
0a0780  caseD_b0: mov r3,0xfe0e
0a0784  cmp r3,#0x1e00
0a0788  jmpr cc_C,0x0a078e
0a078a  LAB_0a078a: mov r3,#0x1e00
0a078e  LAB_0a078e: jnb 0xfd8a.0x2,0x0a0798
0a0792  mov r5,#0x0
0a0794  movb RL5,[r8]
0a0796  jmpr cc_UC,0x0a079c
0a0798  LAB_0a0798: mov r5,#0x0
0a079a  movb RL5,[r8]
0a079c  LAB_0a079c: shl r5,#0x4
0a079e  add r5,#0x2000
0a07a2  sub r5,r3
0a07a4  jmpr cc_NC,0x0a07aa
0a07a6  mov r5,0xff1c
0a07aa  LAB_0a07aa: mov r0,0xfe8e
0a07ae  jb 0xfd8a.0x2,0x0a07b8
0a07b2  sub r0,#0x20
0a07b6  jmpr cc_UC,0x0a07bc
0a07b8  LAB_0a07b8: sub r0,#0x5c
0a07bc  LAB_0a07bc: cmp r0,#0x0
0a07be  jmpr cc_SGE,0x0a07c4
0a07c0  add r0,#0x78
0a07c4  LAB_0a07c4: cmpb RH5,RL0
0a07c6  jmpr cc_UGT,0x0a07cc
0a07c8  jmpa cc_UC,0x0a08f0
0a07cc  LAB_0a07cc: mov r3,0xfe8e
0a07d0  mov r6,0xfe8e
0a07d4  subb RH5,RL0
0a07d6  cmpb RH5,#0x10
0a07da  jmpr cc_NC,0x0a07fa
0a07dc  jb 0xfd8e.0x8,0x0a07ec
0a07e0  shr r5,#0x8
0a07e2  add r6,r5
0a07e4  movb RL0,#0x2
0a07e6  movb 0xcd2c,RL0
0a07ea  jmpr cc_UC,0x0a0800
0a07ec  LAB_0a07ec: mov r5,#0x1
0a07ee  add r6,r5
0a07f0  movb RL0,#0x12
0a07f4  movb 0xcd2c,RL0
0a07f8  jmpr cc_UC,0x0a0800
0a07fa  LAB_0a07fa: mov r5,#0x10
0a07fe  add r6,r5
0a0800  LAB_0a0800: cmp r6,#0x78
0a0804  jmpr cc_ULE,0x0a080a
0a0806  sub r6,#0x78
0a080a  LAB_0a080a: mov 0xfe8e,r6
0a080e  bfldh 0xff54,#0xf0,#0x60
0a0812  sub r3,0xfe50
0a0816  neg r3
0a0818  cmp r3,#0x0
0a081a  jmpr cc_SGE,0x0a0820
0a081c  add r3,#0x78
0a0820  LAB_0a0820: cmp r3,r5
0a0822  jmpr cc_C,0x0a0826
0a0824  bset 0xff86.0x7
0a0826  LAB_0a0826: jmpa cc_UC,0x0a0e2e
0a082a  caseD_12: mov r0,0xfcfe
0a082e  mov r5,[r0+#0xfffc]
0a0832  mov r0,[r0+#0xfffe]
0a0836  sub r0,r5
0a0838  cmp r0,#0x16
0a083c  jmpr cc_NC,0x0a0844
0a083e  mov r0,0xf77c
0a0842  jmpr cc_UC,0x0a0848
0a0844  LAB_0a0844: mov 0xf77c,r0
0a0848  LAB_0a0848: movbz 0xfe0c,0xf6ed
0a084c  mov r5,0xf6ec
0a0850  shl r5,#0x8
0a0852  mov 0xfe0e,r5
0a0856  cmp 0xfe0c,#0x49
0a085a  jmpr cc_C,0x0a086c
0a085c  jmpr cc_UGT,0x0a0864
0a085e  cmp 0xfe0e,#0x3e00
0a0862  jmpr cc_C,0x0a086c
0a0864  LAB_0a0864: mov 0xfe0c,#0x49
0a0868  mov 0xfe0e,#0x3e00
0a086c  LAB_0a086c: divlu r0
0a086e  jb 0xff10.0x2,0x0a087c
0a0872  mov r6,0xfe0e
0a0876  cmp r6,#0x1e00
0a087a  jmpr cc_C,0x0a0880
0a087c  LAB_0a087c: mov r6,#0x1e00
0a0880  caseD_d8: mov r0,0xfe8e
0a0884  jb 0xfd8a.0x2,0x0a088e
0a0888  sub r0,#0x20
0a088c  jmpr cc_UC,0x0a0892
0a088e  LAB_0a088e: sub r0,#0x5c
0a0892  LAB_0a0892: cmp r0,#0x0
0a0894  jmpr cc_SGE,0x0a089a
0a0896  add r0,#0x78
0a089a  LAB_0a089a: jnb 0xfd8a.0x2,0x0a08a4
0a089e  mov r5,#0x0
0a08a0  movb RL5,[r8]
0a08a2  jmpr cc_UC,0x0a08a8
0a08a4  LAB_0a08a4: mov r5,#0x0
0a08a6  movb RL5,[r8]
0a08a8  LAB_0a08a8: shl r5,#0x4
0a08aa  add r5,#0x2000
0a08ae  sub r5,r6
0a08b0  jmpr cc_NC,0x0a08b6
0a08b2  mov r5,0xff1c
0a08b6  LAB_0a08b6: cmpb RH5,RL0
0a08b8  jmpr cc_UGT,0x0a08bc
0a08ba  jmpr cc_UC,0x0a08f0
0a08bc  LAB_0a08bc: mov r3,0xfe8e
0a08c0  mov r5,0xfe8e
0a08c4  add r5,#0x1
0a08c6  cmp r5,#0x78
0a08ca  jmpr cc_ULE,0x0a08d0
0a08cc  sub r5,#0x78
0a08d0  LAB_0a08d0: mov 0xfe8e,r5
0a08d4  bfldh 0xff54,#0xf0,#0x60
0a08d8  sub r3,0xfe50
0a08dc  neg r3
0a08de  cmp r3,#0x0
0a08e0  jmpr cc_SGE,0x0a08e6
0a08e2  add r3,#0x78
0a08e6  LAB_0a08e6: cmp r3,#0x1
0a08e8  jmpr cc_C,0x0a08ec
0a08ea  bset 0xff86.0x7
0a08ec  LAB_0a08ec: jmpa cc_UC,0x0a0e2e
0a08f0  caseD_2: mov 0xfe8e,0xfe50
0a08f4  mov r6,0xfe9e
0a08f8  cmp 0xfe8e,0xfe50
0a08fc  jmpr cc_NE,0x0a08f0
0a08fe  mov r0,0xfe8e
0a0902  jb 0xfd8a.0x2,0x0a090c
0a0906  sub r0,#0x20
0a090a  jmpr cc_UC,0x0a0910
0a090c  LAB_0a090c: sub r0,#0x5c
0a0910  LAB_0a0910: cmp r0,#0x0
0a0912  jmpr cc_SGE,0x0a0918
0a0914  add r0,#0x78
0a0918  LAB_0a0918: jnb 0xfd8a.0x2,0x0a0922
0a091c  mov r5,#0x0
0a091e  movb RL5,[r8]
0a0920  jmpr cc_UC,0x0a0926
0a0922  LAB_0a0922: mov r5,#0x0
0a0924  movb RL5,[r8]
0a0926  LAB_0a0926: shl r5,#0x4
0a0928  addb RH5,#0x21
0a092c  subb RH5,RL0
0a092e  jmpr cc_NC,0x0a0934
0a0930  movb RH5,0xff1c
0a0934  LAB_0a0934: mov r7,0xfcfe
0a0938  mov r3,[r7+#0xfffc]
0a093c  mov r7,[r7+#0xfffe]
0a0940  sub r7,r3
0a0942  cmp r7,#0x16
0a0946  jmpr cc_NC,0x0a094e
0a0948  mov r7,0xf77c
0a094c  jmpr cc_UC,0x0a0952
0a094e  LAB_0a094e: mov 0xf77c,r7
0a0952  LAB_0a0952: mulu r5,r7
0a0954  cmp 0xfe0c,#0xff
0a0958  jmpr cc_ULE,0x0a0960
0a095a  mov r5,0xff1e
0a095e  jmpr cc_UC,0x0a0968
0a0960  LAB_0a0960: movb RL5,0xfe0f
0a0964  movb RH5,0xfe0c
0a0968  LAB_0a0968: mov r0,#0x1e00
0a096c  mulu r7,r0
0a096e  cmp 0xfe0c,#0xff
0a0972  jmpr cc_ULE,0x0a097a
0a0974  mov r0,0xff1e
0a0978  jmpr cc_UC,0x0a0982
0a097a  LAB_0a097a: movb RL0,0xfe0f
0a097e  movb RH0,0xfe0c
0a0982  LAB_0a0982: mov r7,r0
0a0984  jnb 0xfd8e.0x8,0x0a0992
0a0988  cmp r7,#0x493e
0a098c  jmpr cc_C,0x0a0992
0a098e  mov r7,#0x493e
0a0992  LAB_0a0992: mov r3,0xf6ec
0a0996  cmp r3,r7
0a0998  jmpr cc_ULE,0x0a099c
0a099a  mov r3,r7
0a099c  LAB_0a099c: cmp r5,r3
0a099e  jmpr cc_NC,0x0a09a2
0a09a0  mov r3,r5
0a09a2  LAB_0a09a2: sub r5,r3
0a09a4  add r5,r6
0a09a6  mov 0xfe8e,r5
0a09aa  movb RL5,#0x4
0a09ac  movb 0xcd2c,RL5
0a09b0  jnb 0xfd88.0x2,0x0a09bc
0a09b4  bfldh 0xff54,#0xf0,#0xe0
0a09b8  bset 0xfd88.0xa
0a09ba  jmpr cc_UC,0x0a09c0
0a09bc  LAB_0a09bc: bfldh 0xff54,#0xf0,#0xd0
0a09c0  caseD_d6: cmp 0xfe8e,0xfe52
0a09c4  jmpr cc_EQ,0x0a09ca
0a09c6  jmpa cc_NN,0x0a0e2e
0a09ca  LAB_0a09ca: bset 0xff86.0x7
0a09cc  jmpa cc_UC,0x0a0e2e
0a09d0  caseD_4: jb 0xfd88.0xa,0x0a09f4
0a09d4  bset 0xffc0.0x7
0a09d6  bset 0xfd88.0xe
0a09d8  movb RL0,0xcd39
0a09dc  jmpr cc_NE,0x0a09ee
0a09de  mov 0xfe40,#0x2e
0a09e2  mov 0xff40,#0xdc
0a09e6  mov r5,0xfe52
0a09ea  mov 0xf716,r5
0a09ee  LAB_0a09ee: bset r0.0x2
0a09f0  movb 0xcd39,RL0
0a09f4  LAB_0a09f4: mov r5,0xf6ea
0a09f8  mulu r5,r3
0a09fa  mov r3,0xfe0c
0a09fe  shl r3,#0x1
0a0a00  caseD_cc: cmp r3,#0x493e
0a0a04  jmpr cc_ULE,0x0a0a0a
0a0a06  mov r3,#0x493e
0a0a0a  caseD_8d: add r3,0xf052
0a0a0e  movbz r5,0xcd33
0a0a12  mov r0,#0x4
0a0a14  mov [r5+#0xf704],r0
0a0a18  mov [r5+#0xf6fc],r3
0a0a1c  LAB_0a0a1c: cmpb RL5,0xcd32
0a0a20  jmpr cc_EQ,0x0a0a52
0a0a22  mov r6,r5
0a0a24  sub r5,#0x2
0a0a26  and r5,#0x7
0a0a28  mov r0,[r5+#0xf6fc]
0a0a2c  sub r0,r3
0a0a2e  jmpr cc_N,0x0a0a66
0a0a30  mov r0,[r5+#0xf6fc]
0a0a34  mov [r5+#0xf6fc],r3
0a0a38  mov [r6+#0xf6fc],r0
0a0a3c  mov r0,[r5+#0xf704]
0a0a40  mov r3,[r6+#0xf704]
0a0a44  mov [r5+#0xf704],r3
0a0a48  mov [r6+#0xf704],r0
0a0a4c  mov r3,[r5+#0xf6fc]
0a0a50  jmpr cc_UC,0x0a0a1c
0a0a52  LAB_0a0a52: mov 0xfe76,r3
0a0a56  bfldh 0xff26,#0xf0,#0xe0
0a0a5a  cmp 0xfe76,0xf052
0a0a5e  jmpr cc_EQ,0x0a0a62
0a0a60  jmpr cc_NN,0x0a0a66
0a0a62  LAB_0a0a62: extr #0x1
0a0a64  bset 0xff76.0x7
0a0a66  LAB_0a0a66: movbz r5,0xcd33
0a0a6a  add r5,#0x2
0a0a6c  and r5,#0x7
0a0a6e  movb 0xcd33,RL5
0a0a72  mov r0,0xfe50
0a0a76  jnb 0xfd8a.0x2,0x0a0a80
0a0a7a  subb RL0,#0x5c
0a0a7e  jmpr cc_UC,0x0a0a84
0a0a80  LAB_0a0a80: subb RL0,#0x20
0a0a84  LAB_0a0a84: cmpb RL0,#0x0
0a0a86  jmpr cc_SGE,0x0a0a8c
0a0a88  addb RL0,#0x78
0a0a8c  LAB_0a0a8c: cmpb RL0,#0x20
0a0a90  jmpr cc_C,0x0a0a94
0a0a92  jmpr cc_UC,0x0a0ad0
0a0a94  LAB_0a0a94: movb RL5,#0x6
0a0a96  movb 0xcd2c,RL5
0a0a9a  jnb 0xfd8a.0x2,0x0a0aa6
0a0a9e  movb RH3,#0x4
0a0aa0  movb RH5,#0x5c
0a0aa4  jmpr cc_UC,0x0a0aae
0a0aa6  LAB_0a0aa6: movb RH3,#0x40
0a0aaa  movb RH5,#0x20
0a0aae  LAB_0a0aae: movbz 0xfe8e,RH3
0a0ab2  bfldh 0xff54,#0xf0,#0x60
0a0ab6  subb RH5,0xfe50
0a0aba  negb RH5
0a0abc  cmpb RH5,#0x0
0a0abe  jmpr cc_SGE,0x0a0ac4
0a0ac0  addb RH5,#0x78
0a0ac4  LAB_0a0ac4: cmpb RH5,#0x20
0a0ac8  jmpr cc_C,0x0a0acc
0a0aca  bset 0xff86.0x7
0a0acc  LAB_0a0acc: jmpa cc_UC,0x0a0e2e
0a0ad0  caseD_6: jnb 0xfd8a.0x2,0x0a0aea
0a0ad4  mov r3,#0x0
0a0ad6  movb RL3,[r8]
0a0ad8  shl r3,#0x4
0a0ada  addb RH3,#0x20
0a0ade  movb RL5,RH3
0a0ae0  addb RH3,#0x5c
0a0ae4  movb RH5,#0x5c
0a0ae8  jmpr cc_UC,0x0a0afe
0a0aea  LAB_0a0aea: mov r3,#0x0
0a0aec  movb RL3,[r8]
0a0aee  shl r3,#0x4
0a0af0  addb RH3,#0x20
0a0af4  movb RL5,RH3
0a0af6  addb RH3,#0x20
0a0afa  movb RH5,#0x20
0a0afe  LAB_0a0afe: cmpb RH3,#0x78
0a0b02  jmpr cc_ULE,0x0a0b08
0a0b04  subb RH3,#0x78
0a0b08  LAB_0a0b08: movbz 0xfe8e,RH3
0a0b0c  bfldh 0xff54,#0xf0,#0x60
0a0b10  subb RH5,0xfe50
0a0b14  negb RH5
0a0b16  cmpb RH5,#0x0
0a0b18  jmpr cc_SGE,0x0a0b1e
0a0b1a  addb RH5,#0x78
0a0b1e  LAB_0a0b1e: cmpb RH5,RL5
0a0b20  jmpr cc_C,0x0a0b24
0a0b22  bset 0xff86.0x7
0a0b24  LAB_0a0b24: movb RL5,#0x8
0a0b26  movb 0xcd2c,RL5
0a0b2a  jmpa cc_UC,0x0a0e2e
0a0b2e  caseD_8: mov r0,0xfcfe
0a0b32  mov r5,[r0+#0xfffc]
0a0b36  mov r0,[r0+#0xfffe]
0a0b3a  sub r0,r5
0a0b3c  cmp r0,#0x16
0a0b40  caseD_d2: jmpr cc_NC,0x0a0b48
0a0b42  mov r0,0xf77c
0a0b46  jmpr cc_UC,0x0a0b4c
0a0b48  LAB_0a0b48: mov 0xf77c,r0
0a0b4c  LAB_0a0b4c: jnb 0xfd8a.0x5,0x0a0bd0
0a0b50  bclr 0xff42.0x6
0a0b52  mov r5,0xfe52
0a0b56  jmpr cc_N,0x0a0b66
0a0b58  atomic #0x2
0a0b5a  mov r9,0xf956
0a0b5e  jnb 0xff9e.0x7,0x0a0b7e
0a0b62  add r9,#0x1
0a0b64  jmpr cc_UC,0x0a0b7e
0a0b66  LAB_0a0b66: mov r9,0xf956
0a0b6a  cmp 0xff1e,0xfe52
0a0b6e  jmpr cc_NN,0x0a0b7e
0a0b70  atomic #0x2
0a0b72  jnb 0xff9e.0x7,0x0a0b78
0a0b76  jmpr cc_UC,0x0a0b7e
0a0b78  LAB_0a0b78: mov r9,0xf956
0a0b7c  sub r9,#0x1
0a0b7e  LAB_0a0b7e: sub r5,0xf70c
0a0b82  subc r9,0xf70e
0a0b86  sub r5,0xfe42
0a0b8a  subc r9,0xf710
0a0b8e  jmpr cc_C,0x0a0b9a
0a0b90  cmp r9,#0x0
0a0b92  jmpr cc_UGT,0x0a0ba2
0a0b94  cmp r5,#0x38
0a0b98  jmpr cc_NC,0x0a0ba2
0a0b9a  LAB_0a0b9a: bclr 0xfd8a.0xa
0a0b9c  mov r5,#0x8000
0a0ba0  jmpr cc_UC,0x0a0baa
0a0ba2  LAB_0a0ba2: mov r5,#0x0
0a0ba4  bmovn r5.0xf,0xfd8a.0xa
0a0ba8  bset 0xfd8a.0xa
0a0baa  LAB_0a0baa: mov r9,0xf710
0a0bae  jmpr cc_NE,0x0a0bbc
0a0bb0  mov r9,0xfe42
0a0bb4  jb r9.0xf,0x0a0bbc
0a0bb8  or r5,r9
0a0bba  jmpr cc_UC,0x0a0bc0
0a0bbc  LAB_0a0bbc: or r5,#0x7fff
0a0bc0  LAB_0a0bc0: jnb 0xfd8a.0x2,0x0a0bca
0a0bc4  mov 0xf6fa,r5
0a0bc8  jmpr cc_UC,0x0a0bce
0a0bca  LAB_0a0bca: mov 0xf6f6,r5
0a0bce  LAB_0a0bce: jmpr cc_UC,0x0a0bd0
0a0bd0  LAB_0a0bd0: mov r5,0xfe50
0a0bd4  mov r6,0xfe9e
0a0bd8  cmp r5,0xfe50
0a0bdc  jmpr cc_NE,0x0a0bd0
0a0bde  cmp r5,#0x0
0a0be0  jmpr cc_NE,0x0a0be6
0a0be2  mov r5,#0x78
0a0be6  LAB_0a0be6: sub r5,0xfe8e
0a0bea  jmpr cc_EQ,0x0a0c06
0a0bec  cmp r5,#0x0
0a0bee  jmpr cc_SGE,0x0a0bf4
0a0bf0  add r5,#0x78
0a0bf4  LAB_0a0bf4: cmp r5,#0x1
0a0bf6  jmpr cc_EQ,0x0a0bfc
0a0bf8  mov r0,#0x0
0a0bfa  jmpr cc_UC,0x0a0c0e
0a0bfc  LAB_0a0bfc: shl r3,#0x8
0a0bfe  mulu r3,r0
0a0c00  mov r0,0xfe0c
0a0c04  jmpr cc_UC,0x0a0c0e
0a0c06  LAB_0a0c06: shl r3,#0x8
0a0c08  mulu r3,r0
0a0c0a  add r0,0xfe0c
0a0c0e  LAB_0a0c0e: add r0,r6
0a0c10  mov 0xfe8e,r0
0a0c14  jnb 0xfd88.0xa,0x0a0c1e
0a0c18  bfldh 0xff54,#0xf0,#0xe0
0a0c1c  jmpr cc_UC,0x0a0c22
0a0c1e  LAB_0a0c1e: bfldh 0xff54,#0xf0,#0xd0
0a0c22  LAB_0a0c22: cmp 0xfe8e,0xfe52
0a0c26  jmpr cc_EQ,0x0a0c2a
0a0c28  jmpr cc_NN,0x0a0c2c
0a0c2a  LAB_0a0c2a: bset 0xff86.0x7
0a0c2c  LAB_0a0c2c: movb RL5,#0xa
0a0c2e  movb 0xcd2c,RL5
0a0c32  jmpa cc_UC,0x0a0e2e
0a0c36  caseD_a: bclr 0xffc0.0x7
0a0c38  movbz r0,0xcd39
0a0c3c  bclr r0.0x2
0a0c3e  movb 0xcd39,RL0
0a0c42  cmp r0,#0x0
0a0c44  jmpr cc_NE,0x0a0c4a
0a0c46  mov 0xff40,#0x0
0a0c4a  LAB_0a0c4a: bclr 0xfd8a.0x6
0a0c4c  jnb 0xfd88.0xe,0x0a0c94
0a0c50  bclr 0xfd88.0xe
0a0c52  movbz r5,0xcd32
0a0c56  mov r0,[r5+#0xf704]
0a0c5a  cmp r0,#0x4
0a0c5c  jmpr cc_EQ,0x0a0c88
0a0c5e  mov r6,r5
0a0c60  LAB_0a0c60: add r6,#0x2
0a0c62  and r6,#0x7
0a0c64  mov r3,[r5+#0xf6fc]
0a0c68  mov r0,[r6+#0xf6fc]
0a0c6c  mov [r6+#0xf6fc],r3
0a0c70  mov [r5+#0xf6fc],r0
0a0c74  mov r3,[r5+#0xf704]
0a0c78  mov r0,[r6+#0xf704]
0a0c7c  mov [r6+#0xf704],r3
0a0c80  mov [r5+#0xf704],r0
0a0c84  cmp r0,#0x4
0a0c86  jmpr cc_NE,0x0a0c60
0a0c88  LAB_0a0c88: mov r0,0xf052
0a0c8c  mov [r5+#0xf6fc],r0
0a0c90  extr #0x1
0a0c92  bset 0xff76.0x7
0a0c94  LAB_0a0c94: jb 0xfd88.0xa,0x0a0ca6
0a0c98  jnb 0xfd8a.0x9,0x0a0ca6
0a0c9c  mov r3,0xfe52
0a0ca0  movb 0xcd37,0xff1c
0a0ca4  jmpr cc_UC,0x0a0d12
0a0ca6  LAB_0a0ca6: jb 0xfd88.0xa,0x0a0cee
0a0caa  mov 0xfe42,0xff1c
0a0cae  mov 0xf710,0xff1c
0a0cb2  bset 0xfd8a.0x6
0a0cb4  mov r9,0xfe52
0a0cb8  jmpr cc_N,0x0a0cc8
0a0cba  atomic #0x2
0a0cbc  mov r0,0xf956
0a0cc0  caseD_be: jnb 0xff9e.0x7,0x0a0ce0
0a0cc4  add r0,#0x1
0a0cc6  jmpr cc_UC,0x0a0ce0
0a0cc8  LAB_0a0cc8: mov r0,0xf956
0a0ccc  cmp 0xff1e,0xfe52
0a0cd0  jmpr cc_NN,0x0a0ce0
0a0cd2  atomic #0x2
0a0cd4  jnb 0xff9e.0x7,0x0a0cda
0a0cd8  jmpr cc_UC,0x0a0ce0
0a0cda  LAB_0a0cda: mov r0,0xf956
0a0cde  sub r0,#0x1
0a0ce0  LAB_0a0ce0: mov 0xf70c,r9
0a0ce4  mov 0xf70e,r0
0a0ce8  atomic #0x1
0a0cea  bfldl 0xff42,#0x54,#0xff
0a0cee  LAB_0a0cee: jmpr cc_UC,0x0a0cf0
0a0cf0  caseD_e: bxor 0xfd8a.0x2,0xfd8a.0x8
0a0cf4  bclr 0xfd88.0xa
0a0cf6  jnb 0xfd8a.0x2,0x0a0d00
0a0cfa  mov 0xfe8e,#0x5c
0a0cfe  jmpr cc_UC,0x0a0d04
0a0d00  LAB_0a0d00: mov 0xfe8e,#0x20
0a0d04  LAB_0a0d04: bfldh 0xff54,#0xf0,#0x60
0a0d08  movb RL5,#0x0
0a0d0a  movb 0xcd2c,RL5
0a0d0e  jmpa cc_UC,0x0a0e2e
0a0d12  caseD_c: bclr 0xffc0.0x7
0a0d14  bclr 0xfd88.0xe
0a0d16  movbz r0,0xcd39
0a0d1a  bclr r0.0x2
0a0d1c  movb 0xcd39,RL0
0a0d20  cmp r0,#0x0
0a0d22  jmpr cc_NE,0x0a0d28
0a0d24  mov 0xff40,#0x0
0a0d28  LAB_0a0d28: jnb 0xfd8a.0x9,0x0a0d80
0a0d2c  subb 0xcd37,0xff1e
0a0d30  movb RL0,0xcd37
0a0d34  cmpb RL0,0xb70e
0a0d38  jmpr cc_UGT,0x0a0d80
0a0d3a  mov r5,0xfe52
0a0d3e  sub r5,r3
0a0d40  cmp r5,#0x2bf2
0a0d44  jmpr cc_NC,0x0a0d80
0a0d46  movb RL0,0xb70d
0a0d4a  addb RL0,#0x2d
0a0d4e  jb 0xfd8a.0x2,0x0a0d6a
0a0d52  movb RH5,#0x20
0a0d56  subb RH5,0xfe50
0a0d5a  negb RH5
0a0d5c  cmpb RH5,#0x0
0a0d5e  jmpr cc_SGE,0x0a0d64
0a0d60  addb RH5,#0x78
0a0d64  LAB_0a0d64: cmpb RH5,RL0
0a0d66  jmpr cc_C,0x0a0d82
0a0d68  jmpr cc_UC,0x0a0d80
0a0d6a  LAB_0a0d6a: movb RH5,#0x5c
0a0d6e  subb RH5,0xfe50
0a0d72  negb RH5
0a0d74  cmpb RH5,#0x0
0a0d76  jmpr cc_SGE,0x0a0d7c
0a0d78  addb RH5,#0x78
0a0d7c  LAB_0a0d7c: cmpb RH5,RL0
0a0d7e  jmpr cc_C,0x0a0d82
0a0d80  caseD_c0: jmpr cc_UC,0x0a0cf0
0a0d82  LAB_0a0d82: movb RL5,#0x10
0a0d86  movb 0xcd2c,RL5
0a0d8a  mov 0xfe8e,0xf6ee
0a0d8e  add 0xfe8e,0xfe52
0a0d92  bfldh 0xff54,#0xf0,#0xe0
0a0d96  cmp 0xfe8e,0xfe52
0a0d9a  jmpr cc_EQ,0x0a0d9e
0a0d9c  jmpr cc_NN,0x0a0da0
0a0d9e  LAB_0a0d9e: bset 0xff86.0x7
0a0da0  LAB_0a0da0: jmpr cc_UC,0x0a0e2e
0a0da2  caseD_10: jnb 0xfd8a.0x9,0x0a0dec
0a0da6  mov r5,0xfe52
0a0daa  sub r5,r3
0a0dac  cmp r5,#0x2bf2
0a0db0  jmpr cc_NC,0x0a0dec
0a0db2  movb RL0,0xb70d
0a0db6  addb RL0,#0x2d
0a0dba  jb 0xfd8a.0x2,0x0a0dd6
0a0dbe  movb RH5,#0x20
0a0dc2  subb RH5,0xfe50
0a0dc6  negb RH5
0a0dc8  cmpb RH5,#0x0
0a0dca  jmpr cc_SGE,0x0a0dd0
0a0dcc  addb RH5,#0x78
0a0dd0  LAB_0a0dd0: cmpb RH5,RL0
0a0dd2  jmpr cc_C,0x0a0df0
0a0dd4  jmpr cc_UC,0x0a0dec
0a0dd6  LAB_0a0dd6: movb RH5,#0x5c
0a0dda  subb RH5,0xfe50
0a0dde  negb RH5
0a0de0  cmpb RH5,#0x0
0a0de2  jmpr cc_SGE,0x0a0de8
0a0de4  addb RH5,#0x78
0a0de8  LAB_0a0de8: cmpb RH5,RL0
0a0dea  jmpr cc_C,0x0a0df0
0a0dec  LAB_0a0dec: bclr 0xffc0.0x7
0a0dee  jmpr cc_UC,0x0a0cf0
0a0df0  LAB_0a0df0: bset 0xffc0.0x7
0a0df2  bset 0xfd88.0xe
0a0df4  movb RL0,0xcd39
0a0df8  jmpr cc_NE,0x0a0e0a
0a0dfa  mov 0xfe40,#0x2e
0a0dfe  mov 0xff40,#0xdc
0a0e02  mov r5,0xfe52
0a0e06  mov 0xf716,r5
0a0e0a  LAB_0a0e0a: bset r0.0x2
0a0e0c  movb 0xcd39,RL0
0a0e10  movb RL5,#0xc
0a0e12  movb 0xcd2c,RL5
0a0e16  add 0xfe8e,0xf6f0
0a0e1a  bfldh 0xff54,#0xf0,#0xd0
0a0e1e  cmp 0xfe8e,0xfe52
0a0e22  jmpr cc_EQ,0x0a0e26
0a0e24  jmpr cc_NN,0x0a0e28
0a0e26  LAB_0a0e26: bset 0xff86.0x7
0a0e28  LAB_0a0e28: jmpr cc_UC,0x0a0e2e
0a0e2a  caseD_14: bclr 0xffc0.0x7
0a0e2c  jmpr cc_UC,0x0a0e2e
0a0e2e  LAB_0a0e2e: pop 0xfe0e
0a0e30  pop 0xfe0c
0a0e32  pop 0xff0e
0a0e34  pop 0xfe10
0a0e36  reti
*/
