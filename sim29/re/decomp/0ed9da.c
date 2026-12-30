// ign_isr_cc13_coil32 @ 0ed9da  (122 bytes)

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Instruction at (ram,0x0e76dc) overlaps instruction at (ram,0x0e76da)
    */
/* vec 0x1D CC13IC (P2.13 active-high, bank 0xFBFA): wasted-spark coil B ISR (cyl 3/2, firing idx
   1/3, base teeth 71/35, state 0xF53B, tbl 0x90C0C) */

ushort ign_isr_cc13_coil32(ushort param_1)

{
  short sVar1;
  byte bVar2;
  char cVar3;
  ushort uVar4;
  undefined1 uVar5;
  short sVar6;
  short sVar7;
  byte bVar10;
  undefined1 *puVar8;
  undefined1 *puVar9;
  byte bVar11;
  char cVar14;
  ushort uVar12;
  short sVar13;
  ushort uVar15;
  byte in_RL3;
  undefined1 uVar16;
  undefined2 uVar17;
  ushort uVar18;
  char unaff_RL6;
  short unaff_r8;
  
  uVar15 = PSW;
  PSW = uVar15 & 0xfff | 0x9000;
  __atomic(1);
  uVar15 = CCM3;
  CCM3 = uVar15 | 0xf0;
  uVar15 = DAT_00fda0;
  if ((uVar15 & 0x10) == 0) {
    uVar18 = 0x47;
    uVar15 = 1;
  }
  else {
    uVar18 = 0x23;
    uVar15 = 3;
  }
  uVar17 = DAT_00f8d0;
  v_ign_dwell_active = uVar17;
  (&DAT_00f52b)[uVar15] = (&v_ign_angle_cyl)[uVar15];
  sVar13 = (ushort)(byte)(&v_ign_angle_cyl)[uVar15] * 0x10;
  uVar15 = v_ign_coil_cut_lat;
  if ((((uVar15 & 0x200) == 0) && (uVar15 = v_ign_coil_diag_cut, (uVar15 & 2) == 0)) &&
     (uVar15 = DAT_00fd9e, (uVar15 & 0x10) == 0)) {
    uVar15 = v_ign_coil_cut_lat;
    v_ign_coil_cut_lat = uVar15 & 0xfffd;
  }
  else {
    uVar15 = v_ign_coil_cut_lat;
    v_ign_coil_cut_lat = uVar15 | 2;
  }
  if ((0x13 < v_ign_coil32_state) || ((v_ign_coil32_state & 1) != 0)) {
    uVar15 = P2;
    P2 = uVar15 & 0xdfff;
    return uVar18;
  }
  cVar14 = (char)((ushort)sVar13 >> 8);
  switch(v_ign_coil32_state) {
  case 0:
    sVar6 = CC15;
    sVar1 = v_crk_prev_stamp;
    puVar8 = (undefined1 *)(sVar6 - sVar1);
    sVar1 = CC15;
    if ((sVar6 == sVar1) && ((undefined1 *)0x4b < puVar8)) {
      v_crk_tooth_per_sh = puVar8;
    }
    else {
      puVar8 = (undefined1 *)v_crk_tooth_per_sh;
    }
    uVar15 = v_ign_dwell_active;
    if (0x493e < uVar15) {
      uVar15 = 0x493e;
    }
    uVar15 = (ushort)(CONCAT22(uVar15 >> 8,uVar15 << 8) / ZEXT24(puVar8));
    uVar12 = PSW;
    if (((uVar12 & 4) != 0) || (0x11ff < uVar15)) {
      uVar15 = 0x1200;
    }
    bVar10 = (byte)((sVar13 + 0x1400U) - uVar15 >> 8);
    if (sVar13 + 0x1400U < uVar15) {
      bVar10 = 0;
    }
    sVar1 = CC13;
    puVar8 = (undefined1 *)(sVar1 - uVar18);
    if ((short)puVar8 < 0) {
      puVar8 = puVar8 + 0x48;
    }
    bVar11 = bVar10 - (byte)puVar8;
    if (bVar11 != 0 && (byte)puVar8 <= bVar10) {
      sVar13 = CC13;
      sVar1 = CC13;
      if (bVar11 < 10) {
        uVar15 = v_crk_sync_flags;
        if ((uVar15 & 0x8000) == 0) {
          uVar12 = (ushort)bVar11;
          uVar15 = sVar1 + uVar12;
          v_ign_coil32_state = 2;
        }
        else {
          uVar12 = 1;
          uVar15 = sVar1 + 1;
          v_ign_coil32_state = 0x10;
        }
      }
      else {
        v_ign_coil32_state = 0;
        uVar12 = 10;
        uVar15 = sVar1 + 10;
      }
      if (0x48 < uVar15) {
        uVar15 = uVar15 - 0x48;
      }
      CC13 = uVar15;
      uVar15 = CCM3;
      CCM3 = uVar15 & 0xff9f | 0xf0;
      sVar1 = T0;
      uVar15 = -(sVar13 - sVar1);
      if ((short)uVar15 < 0) {
        uVar15 = uVar15 + 0x48;
      }
      if (uVar15 < uVar12) {
        return uVar18;
      }
      uVar15 = CC13IC;
      CC13IC = uVar15 | 0x80;
      return uVar18;
    }
    break;
  case 1:
    uVar17 = Ram00e06f;
    SSCEIC = uVar17;
    uVar15 = DAT_00fda2;
    if ((uVar15 & 0x4000) == 0) {
      uVar15 = DAT_00fda2;
      if ((uVar15 & 0x8000) == 0) {
        uVar12 = v_inj_pulse_req;
        uVar15 = uVar12 - uVar18;
        if (uVar15 != 0 && uVar18 <= uVar12) {
          uVar12 = DAT_00f8da;
          uVar4 = DAT_00f8da;
          if (uVar15 != uVar4 && uVar12 <= uVar15) {
            uVar18 = v_inj_pulse_req;
            __atomic(2);
            uVar12 = P2;
            P2 = uVar12 & 0xffbf;
            uVar17 = T1;
            CC6 = uVar17;
            sVar13 = CC6;
            CC6 = sVar13 + uVar15;
            uVar12 = CCM1;
            CCM1 = uVar12 & 0xf0ff | 0xd00;
            if ((uVar15 & 0x8000) != 0) {
              DAT_00f558 = 8;
              return uVar18;
            }
            sVar13 = T1;
            sVar1 = CC6;
            if ((sVar13 - sVar1 & 0x8000U) != 0) {
              DAT_00f558 = 8;
              return uVar18;
            }
            uVar15 = CCM1;
            CCM1 = uVar15 & 0xf0ff;
            uVar15 = P2;
            P2 = uVar15 | 0x40;
            uVar15 = CC6IC;
            CC6IC = uVar15 | 0x80;
            DAT_00f558 = 8;
            return uVar18;
          }
        }
        DAT_00f558 = 0xc;
      }
      else {
        DAT_00f558 = 0;
        CC6 = 9;
        uVar15 = CCM1;
        CCM1 = uVar15 & 0xf0ff | 0x600;
        cVar14 = T0._0_1_;
        bVar10 = -('9' - cVar14);
        if ((char)bVar10 < '\0') {
          bVar10 = bVar10 + 0x48;
        }
        if (0x17 < bVar10) {
          uVar15 = CC6IC;
          CC6IC = uVar15 | 0x80;
        }
      }
    }
    else {
      DAT_00f558 = 0;
      uVar15 = CC6IC;
      CC6IC = uVar15 | 0x80;
    }
    return uVar18;
  case 3:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 4:
    goto code_r0x0edc90;
  case 5:
    uVar15 = DP3;
    DP3 = uVar15 & 0xbfff;
    goto LAB_0e76de;
  case 6:
    do {
      uVar17 = T0;
      CC13 = uVar17;
      sVar7 = CC15;
      sVar6 = CC13;
      sVar1 = T0;
    } while (sVar6 != sVar1);
    sVar1 = CC13;
    puVar8 = (undefined1 *)(sVar1 - uVar18);
    if ((short)puVar8 < 0) {
      puVar8 = puVar8 + 0x48;
    }
    bVar10 = cVar14 + 0x15;
    if ((byte)puVar8 <= bVar10) {
      sVar6 = CC15;
      sVar1 = v_crk_prev_stamp;
      uVar15 = sVar6 - sVar1;
      sVar1 = CC15;
      if ((sVar6 == sVar1) && (0x4b < uVar15)) {
        v_crk_tooth_per_sh = uVar15;
      }
      else {
        uVar15 = v_crk_tooth_per_sh;
      }
      if ((ushort)((uint)CONCAT11(bVar10 - (byte)puVar8,(char)sVar13) * (uint)uVar15 >> 0x10) <
          0x100) {
        uVar5 = DAT_00fe0f;
        uVar16 = MDH;
        sVar13 = CONCAT11(uVar16,uVar5);
      }
      else {
        sVar13 = -1;
      }
      CC13 = sVar13 + sVar7;
      uVar15 = DAT_00fda0;
      if ((uVar15 & 0x40) == 0) {
        uVar15 = CCM3;
        CCM3 = uVar15 & 0xff2f | 0xf0;
      }
      else {
        uVar15 = CCM3;
        CCM3 = uVar15 & 0xff1f | 0xf0;
      }
      sVar1 = CC13;
      sVar13 = T1;
      if ((sVar1 != sVar13) && (-1 < sVar1 - sVar13)) {
        v_ign_coil32_state = 8;
        return uVar18;
      }
    }
    uVar15 = CCM3;
    CCM3 = uVar15 | 0xf0;
    uVar15 = DAT_00fda0;
    if ((uVar15 & 0x40) == 0) {
      __atomic(2);
      uVar17 = T1;
      CC13 = uVar17;
      uVar15 = P2;
      P2 = uVar15 & 0xdfff;
    }
    else {
      uVar17 = T1;
      CC13 = uVar17;
    }
    uVar15 = CC13IC;
    CC13IC = uVar15 & 0xff7f;
  case 8:
    uVar15 = P2;
    P2 = uVar15 & 0xdfff;
    uVar15 = DAT_00fda0;
    if ((uVar15 & 0x20) != 0) {
      uVar17 = CC13;
      DAT_00f8b0 = uVar17;
      uVar15 = DAT_00fda0;
      DAT_00fda0 = uVar15 & 0xffdf;
      uVar12 = (ushort)v_ign_queue_head;
      sVar13 = *(short *)(&DAT_00f8a4 + uVar12);
      uVar15 = uVar12;
      while (sVar13 != 2) {
        uVar15 = uVar15 + 2 & 3;
        uVar17 = *(undefined2 *)(&v_ign_queue_time + uVar15);
        *(undefined2 *)(&v_ign_queue_time + uVar15) = *(undefined2 *)(&v_ign_queue_time + uVar12);
        *(undefined2 *)(&v_ign_queue_time + uVar12) = uVar17;
        sVar13 = *(short *)(&DAT_00f8a4 + uVar15);
        *(undefined2 *)(&DAT_00f8a4 + uVar15) = *(undefined2 *)(&DAT_00f8a4 + uVar12);
        *(short *)(&DAT_00f8a4 + uVar12) = sVar13;
      }
      uVar17 = T1;
      *(undefined2 *)(&v_ign_queue_time + uVar12) = uVar17;
      uVar15 = CC8IC;
      CC8IC = uVar15 | 0x80;
    }
    uVar15 = DAT_00fda0;
    if (((uVar15 & 0x40) == 0) && (uVar15 = DAT_00fd9e, (uVar15 & 0x40) != 0)) {
      unaff_r8 = CC13;
      bRam00f53d = 0;
code_r0x0ede94:
      uVar15 = P2;
      P2 = uVar15 & 0xdfff;
      uVar15 = DAT_00fd9e;
      if ((((uVar15 & 0x40) != 0) && (bRam00f53d = bRam00f53d + 1, bRam00f53d <= bRam00f52a)) &&
         (sVar13 = T1, (ushort)(sVar13 - unaff_r8) < 0x57e4)) {
        bVar10 = bRam00f529;
        if (3 < bRam00f529) {
          bVar10 = 3;
        }
        cVar14 = T0._0_1_;
        bVar11 = -((char)uVar18 - cVar14);
        if ((char)bVar11 < '\0') {
          bVar11 = bVar11 + 0x48;
        }
        if (bVar11 < (byte)(bVar10 + 0x1c)) {
          uVar15 = DAT_00fda2;
          DAT_00fda2 = uVar15 | 1;
          sVar1 = CC13;
          sVar13 = Ram00f884;
          CC13 = sVar1 + sVar13;
          uVar15 = CCM3;
          CCM3 = uVar15 & 0xff1f | 0xf0;
          sVar1 = CC13;
          sVar13 = T1;
          if ((sVar1 != sVar13) && (-1 < sVar1 - sVar13)) {
            v_ign_coil32_state = 0xe;
            return uVar18;
          }
          uVar15 = CC13IC;
          CC13IC = uVar15 | 0x80;
          v_ign_coil32_state = 0xe;
          return uVar18;
        }
      }
    }
code_r0x0ede72:
    uVar15 = DAT_00fda2;
    DAT_00fda2 = uVar15 & 0xfffe;
    uVar12 = DAT_00fda0;
    uVar15 = DAT_00fd9e;
    uVar4 = DAT_00fda0;
    DAT_00fda0 = uVar4 & 0xffef | ((uVar12 & 0x10) >> 4 ^ (uVar15 & 0x20) >> 5) << 4;
    uVar15 = DAT_00fda0;
    DAT_00fda0 = uVar15 & 0xffbf;
    uVar15 = DAT_00fda0;
    if ((uVar15 & 0x10) == 0) {
      CC13 = 0x47;
    }
    else {
      CC13 = 0x23;
    }
    uVar15 = CCM3;
    CCM3 = uVar15 & 0xff9f | 0xf0;
    v_ign_coil32_state = 0;
    return uVar18;
  case 7:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 9:
    uVar17 = DAT_00d4b4;
    uVar15 = nvm_eeprom_read_word(uVar17);
    uVar18 = v_fuel_tc_flags;
    if ((uVar18 & 0x4000) != 0) {
      uVar15 = (ushort)DAT_00f435;
      *(undefined1 *)((uint3)uVar15 + 0xf4d6) = 2;
      DAT_00f435 = DAT_00f435 + 1 & 0x1f;
      if (DAT_00f435 == v_sched_q3_head) {
        uVar15 = DAT_00fd96;
        DAT_00fd96 = uVar15 | 0x100;
        v_sched_q3_head = v_sched_q3_head + 1 & 0x1f;
        uVar15 = (ushort)v_sched_q3_head;
      }
      DAT_00f7cc = 0x3c;
    }
    return uVar15;
  case 10:
    goto code_r0x0ede94;
  case 0xb:
    uVar17 = DAT_00d4da;
    uVar17 = sys_wdm_answer_0(uVar17);
    DAT_00d4d8 = uVar17;
    cVar14 = DAT_00e3d9;
    if ((cVar14 == '\x02') && (cVar14 = DAT_00e3f3, cVar14 == '\0')) {
      uVar16 = DAT_00e3d8;
      DAT_00e3cb = uVar16;
      *(undefined1 *)((uint3)DAT_00f431 + 0xf436) = 0x48;
      DAT_00f431 = DAT_00f431 + 1 & 0x1f;
      if (DAT_00f431 == v_sched_q1_head) {
        uVar15 = DAT_00fd96;
        DAT_00fd96 = uVar15 | 0x40;
        v_sched_q1_head = v_sched_q1_head + 1 & 0x1f;
      }
    }
    cVar14 = DAT_00e3d9;
    if (cVar14 == '\x03') {
      bVar10 = DAT_00e3cb;
      sVar13 = DAT_00d4d8;
      DAT_00d4d8 = sVar13 - (ushort)bVar10;
      uVar17 = v_wdm_qa_result;
      uVar15 = sys_wdm_answer_idx(uVar17);
      sVar13 = DAT_00d4d8;
      DAT_00d4d8 = sVar13 + (uVar15 & 0xff);
      cVar14 = DAT_00e3f3;
      if (cVar14 != '\0') {
        *(undefined1 *)((uint3)DAT_00f431 + 0xf436) = 0x48;
        DAT_00f431 = DAT_00f431 + 1 & 0x1f;
        if (DAT_00f431 == v_sched_q1_head) {
          uVar15 = DAT_00fd96;
          DAT_00fd96 = uVar15 | 0x40;
          v_sched_q1_head = v_sched_q1_head + 1 & 0x1f;
        }
      }
    }
    cVar14 = DAT_00e3da;
    if (cVar14 == '\x1e') {
      cVar3 = DAT_00e3f3;
      cVar14 = DAT_00e3db;
      if (cVar3 == cVar14) {
        sys_wdm_err_count(0xe3d5,3,0xc,6);
        cVar14 = DAT_00e3da;
        DAT_00e3da = cVar14 + -1;
      }
      else {
        sys_wdm_err_heal(0xe3d5);
        DAT_00e3da = 0;
      }
    }
    else {
      cVar14 = DAT_00e3da;
      DAT_00e3da = cVar14 + '\x01';
    }
    cVar14 = DAT_00e3da;
    if (cVar14 == '\x1d') {
      cVar14 = DAT_00e3f3;
      if (cVar14 == '\0') {
        bVar10 = DAT_00e3d8;
        DAT_00d4d8 = *(undefined2 *)((uint3)bVar10 * 2 + 0x90722);
      }
      uVar16 = DAT_00e3f3;
      DAT_00e3db = uVar16;
    }
    cVar14 = DAT_00e3f3;
    if (cVar14 == '\0') {
      cVar14 = DAT_00e3dc;
      if (unaff_RL6 == cVar14) {
        sys_wdm_err_heal(0xe3d6);
      }
      else {
        sys_wdm_err_count(0xe3d6,3,0xc,6);
      }
    }
    if (unaff_RL6 == '\'') {
      DAT_00e3dc = 0;
    }
    else {
      DAT_00e3dc = unaff_RL6 + '\x01';
    }
    uVar15 = v_mon_wdm_flags;
    if (((uVar15 & 0x100) != 0) || (uVar15 = DAT_00fd98, (uVar15 & 0x4000) != 0)) {
      bVar10 = DAT_00e3d8;
      DAT_00d4d8 = *(undefined2 *)((uint3)bVar10 * 2 + 0x90722);
    }
    uVar16 = DAT_00d4d8._1_1_;
    DAT_00e3e8 = uVar16;
    uVar16 = DAT_00d4d8._0_1_;
    DAT_00e3e9 = uVar16;
    bVar2 = DAT_00e3f2;
    uVar17 = v_mon_alive_bits;
    DAT_00d4da = uVar17;
    uVar16 = DAT_00d4da._0_1_;
    DAT_00e3ea = uVar16;
    bVar11 = DAT_00d4da._1_1_;
    bVar10 = DAT_00d4da._0_1_;
    DAT_00d4da._0_1_ = bVar10 & ~(bVar11 ^ bVar2);
    bVar10 = DAT_00d4da._0_1_;
    DAT_00d4da._0_1_ = bVar10 | (bVar11 ^ bVar2) & bVar2;
    DAT_00d4da._1_1_ = bVar2;
    uVar17 = DAT_00d4da;
    v_mon_alive_bits = uVar17;
    cVar14 = DAT_00e3de;
    if (cVar14 == '\a') {
      bVar10 = DAT_00e3dd;
      if ((bVar2 & 0x3e ^ bVar10 & 0x3e) == 0x3e) {
        sys_wdm_err_heal(0xe3d7);
      }
      else {
        sys_wdm_err_count(0xe3d7,3,0xc,7);
      }
      DAT_00e3dd = bVar2;
      DAT_00e3de = 0;
    }
    else {
      cVar14 = DAT_00e3de;
      DAT_00e3de = cVar14 + '\x01';
    }
    DAT_00e3eb = 0;
    DAT_00e3ec = 0;
    DAT_00e3ed = 0;
    DAT_00e3ee = 0;
    DAT_00e3e7 = 0xad;
    bVar10 = v_wdm_srst_cnt;
    if ((bVar10 != 0) && (bVar10 < 8)) {
      cVar14 = DAT_00e3e3;
      if (cVar14 == -1) {
        uVar15 = v_crc_flags;
        if ((((uVar15 & 0x20) != 0) && (uVar15 = v_crc_flags, (uVar15 & 1) != 0)) &&
           (uVar15 = v_crc_flags, (uVar15 & 0x400) != 0)) {
          DAT_00e3e3 = 0;
          cVar14 = v_wdm_srst_cnt;
          v_wdm_srst_cnt = cVar14 + -1;
          uVar16 = v_wdm_srst_cnt;
          sys_pair8_write(0xe7d7,0xe7db,uVar16);
        }
      }
      else {
        cVar14 = DAT_00e3e3;
        DAT_00e3e3 = cVar14 + '\x01';
      }
    }
    cVar14 = v_wdm_state;
    if (cVar14 == ';') {
      uVar15 = v_mon_wdm_flags;
      v_mon_wdm_flags = uVar15 & 0xfffb;
      DAT_00e3e7 = 0x3b;
      uVar16 = v_wdm_last_fault;
      DAT_00e3e8 = uVar16;
      uVar16 = v_wdm_srst_cnt;
      DAT_00e3e9 = uVar16;
      cVar14 = DAT_00e3e6;
      if (cVar14 != -1) {
        DAT_00e3e6 = cVar14 + '\x01';
      }
      DAT_00e3eb = 0;
      DAT_00e3ec = 0;
      DAT_00e3ed = 0;
      DAT_00e3ee = 0;
    }
LAB_0e76de:
    uVar15 = DAT_00c0b6;
    if (((uVar15 & 0x1e) != 0) || (uVar15 = DAT_00c0b8, (uVar15 & 0x1e) != 0)) {
      sys_wdm_fault_reset(0xb);
    }
    uVar15 = v_mon_wdm_flags;
    if ((uVar15 & 0x20) != 0) {
      sys_wdm_fault_reset(10);
    }
    uVar15 = v_mon_wdm_flags;
    if (((uVar15 & 0x80) != 0) || (uVar15 = v_mon_cpl_bits_b, (uVar15 & 0x4000) == 0)) {
      sys_wdm_fault_reset(9);
    }
    bVar10 = v_wdm_srst_cnt;
    if (bVar10 < 2) {
      uVar15 = v_mon_wdm_flags;
      if ((uVar15 & 1) == 0) {
        uVar15 = v_mon_wdm_flags;
        v_mon_wdm_flags = uVar15 & 0xffef;
      }
    }
    else if (bVar10 < 8) {
      bVar10 = DAT_00e3e4;
      if (bVar10 < 0x33) {
        DAT_00e3e4 = bVar10 + 1;
        uVar15 = v_mon_wdm_flags;
        v_mon_wdm_flags = uVar15 | 0x10;
      }
      else {
        uVar15 = v_mon_wdm_flags;
        if ((uVar15 & 1) == 0) {
          uVar15 = v_mon_wdm_flags;
          v_mon_wdm_flags = uVar15 & 0xffef;
        }
      }
    }
    else {
      uVar15 = v_mon_wdm_flags;
      v_mon_wdm_flags = uVar15 | 8;
    }
    uVar16 = sys_wdm_frame_xor(0xe3e7);
    DAT_00e3ef = uVar16;
    uVar15 = sys_wdm_spi_kick();
    return uVar15;
  case 0xc:
    goto code_r0x0ede72;
  case 0xd:
    DAT_00f51b = in_RL3 | 0x40;
    uVar17 = v_odrvA_out;
    DAT_00f51c = (byte)((ushort)uVar17 >> 0xc) | 0x50;
    DAT_00f51d = 0xb0;
    DAT_00f525 = 6;
    uVar15 = v_ssc_job_flags;
    v_ssc_job_flags = uVar15 & 0xffdf;
    uVar15 = v_ssc_job_flags;
    v_ssc_job_flags = uVar15 | 0x2000;
    __atomic(2);
    uVar15 = DAT_00fd98;
    if ((uVar15 & 0x800) == 0) {
      uVar15 = SSCTIC;
      SSCTIC = uVar15 & 0xff3f | 0xc0;
    }
    return uVar18;
  case 0xe:
    uVar15 = DAT_00fd9e;
    if (((uVar15 & 0x40) != 0) && (sVar13 = T1, (ushort)(sVar13 - unaff_r8) < 0x57e4)) {
      bVar10 = bRam00f529;
      if (3 < bRam00f529) {
        bVar10 = 3;
      }
      cVar14 = T0._0_1_;
      bVar11 = -((char)uVar18 - cVar14);
      if ((char)bVar11 < '\0') {
        bVar11 = bVar11 + 0x48;
      }
      if (bVar11 < (byte)(bVar10 + 0x1c)) {
        uVar15 = P2;
        P2 = uVar15 | 0x2000;
        uVar15 = DAT_00fda2;
        DAT_00fda2 = uVar15 | 1;
        sVar1 = CC13;
        sVar13 = Ram00f882;
        CC13 = sVar1 + sVar13;
        uVar15 = CCM3;
        CCM3 = uVar15 & 0xff2f | 0xf0;
        sVar1 = CC13;
        sVar13 = T1;
        if ((sVar1 != sVar13) && (-1 < sVar1 - sVar13)) {
          v_ign_coil32_state = 10;
          return uVar18;
        }
        uVar15 = CC13IC;
        CC13IC = uVar15 | 0x80;
        v_ign_coil32_state = 10;
        return uVar18;
      }
    }
    uVar15 = P2;
    P2 = uVar15 & 0xdfff;
    goto code_r0x0ede72;
  case 0xf:
    uVar15 = func_0x0001a4(param_1 | 0x8000);
    return uVar15;
  case 0x10:
    sVar6 = CC15;
    sVar1 = v_crk_prev_stamp;
    puVar8 = (undefined1 *)(sVar6 - sVar1);
    sVar1 = CC15;
    if ((sVar6 == sVar1) && ((undefined1 *)0x4b < puVar8)) {
      v_crk_tooth_per_sh = puVar8;
    }
    else {
      puVar8 = (undefined1 *)v_crk_tooth_per_sh;
    }
    uVar15 = v_ign_dwell_active;
    if (0x493e < uVar15) {
      uVar15 = 0x493e;
    }
    uVar15 = (ushort)(CONCAT22(uVar15 >> 8,uVar15 << 8) / ZEXT24(puVar8));
    uVar12 = PSW;
    if (((uVar12 & 4) != 0) || (0x11ff < uVar15)) {
      uVar15 = 0x1200;
    }
    sVar1 = CC13;
    puVar8 = (undefined1 *)(sVar1 - uVar18);
    if ((short)puVar8 < 0) {
      puVar8 = puVar8 + 0x48;
    }
    bVar10 = (byte)((sVar13 + 0x1400U) - uVar15 >> 8);
    if (sVar13 + 0x1400U < uVar15) {
      bVar10 = 0;
    }
    if ((byte)puVar8 < bVar10) {
      sVar13 = CC13;
      sVar1 = CC13;
      uVar15 = sVar1 + 1;
      if (0x48 < uVar15) {
        uVar15 = sVar1 - 0x47;
      }
      CC13 = uVar15;
      uVar15 = CCM3;
      CCM3 = uVar15 & 0xff9f | 0xf0;
      sVar1 = T0;
      sVar13 = -(sVar13 - sVar1);
      if (sVar13 < 0) {
        sVar13 = sVar13 + 0x48;
      }
      if (sVar13 == 0) {
        return uVar18;
      }
      uVar15 = CC13IC;
      CC13IC = uVar15 | 0x80;
      return uVar18;
    }
    break;
  case 0x11:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x12:
    uVar15 = P2;
    P2 = uVar15 & 0xdfff;
    return uVar18;
  case 0x13:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  do {
    uVar17 = T0;
    CC13 = uVar17;
    sVar7 = CC15;
    sVar6 = CC13;
    sVar1 = T0;
  } while (sVar6 != sVar1);
  sVar6 = CC15;
  sVar1 = v_crk_prev_stamp;
  uVar15 = sVar6 - sVar1;
  sVar1 = CC15;
  if ((sVar6 == sVar1) && (0x4b < uVar15)) {
    v_crk_tooth_per_sh = uVar15;
  }
  else {
    uVar15 = v_crk_tooth_per_sh;
  }
  puVar8 = (undefined1 *)v_ign_dwell_active;
  if ((ushort)((uint)uVar15 * 0x1200 >> 0x10) < 0x100) {
    uVar5 = DAT_00fe0f;
    uVar16 = MDH;
    puVar9 = (undefined1 *)CONCAT11(uVar16,uVar5);
  }
  else {
    puVar9 = (undefined1 *)0xffff;
  }
  if ((undefined1 *)0x493e < puVar9) {
    puVar9 = (undefined1 *)0x493e;
  }
  if (puVar8 <= puVar9) {
    puVar9 = puVar8;
  }
  sVar1 = CC13;
  puVar8 = (undefined1 *)(sVar1 - uVar18);
  if ((short)puVar8 < 0) {
    puVar8 = puVar8 + 0x48;
  }
  bVar10 = cVar14 + 0x15;
  if ((byte)puVar8 <= bVar10) {
    if ((ushort)((uint)CONCAT11(bVar10 - (byte)puVar8,(char)sVar13) * (uint)uVar15 >> 0x10) < 0x100)
    {
      uVar5 = DAT_00fe0f;
      uVar16 = MDH;
      sVar13 = CONCAT11(uVar16,uVar5);
    }
    else {
      sVar13 = -1;
    }
    CC13 = (sVar13 - (short)puVar9) + sVar7;
    uVar15 = v_ign_coil_cut_lat;
    if ((uVar15 & 2) == 0) {
      uVar15 = CCM3;
      CCM3 = uVar15 & 0xff2f | 0xf0;
    }
    else {
      uVar15 = CCM3;
      CCM3 = uVar15 & 0xff1f | 0xf0;
      uVar15 = DAT_00fda0;
      DAT_00fda0 = uVar15 | 0x40;
    }
    sVar1 = CC13;
    sVar13 = T1;
    if ((sVar1 != sVar13) && (-1 < sVar1 - sVar13)) {
      v_ign_coil32_state = 4;
      return uVar18;
    }
  }
  uVar15 = CCM3;
  CCM3 = uVar15 | 0xf0;
  uVar15 = DAT_00fda0;
  if ((uVar15 & 0x40) == 0) {
    __atomic(2);
    uVar17 = T1;
    CC13 = uVar17;
    uVar15 = P2;
    P2 = uVar15 | 0x2000;
  }
  else {
    uVar17 = T1;
    CC13 = uVar17;
  }
  uVar15 = CC13IC;
  CC13IC = uVar15 & 0xff7f;
  unaff_r8 = DAT_00f88c;
code_r0x0edc90:
  v_ign_coil32_state = 6;
  uVar15 = DAT_00fda0;
  if ((uVar15 & 0x40) == 0) {
    uVar15 = P2;
    P2 = uVar15 | 0x2000;
    uVar15 = DAT_00fda0;
    DAT_00fda0 = uVar15 | 0x20;
    uVar17 = CC13;
    DAT_00f8ae = uVar17;
    uVar17 = CC13;
    DAT_00f8d6 = uVar17;
  }
  sVar13 = T1;
  sVar13 = unaff_r8 + sVar13;
  uVar15 = (ushort)DAT_00f541;
  *(undefined2 *)(&DAT_00f8a4 + uVar15) = 2;
  *(short *)(&v_ign_queue_time + uVar15) = sVar13;
  while ((byte)uVar15 != v_ign_queue_head) {
    uVar12 = uVar15 - 2 & 3;
    if (*(short *)(&v_ign_queue_time + uVar12) - sVar13 < 0) goto code_r0x0edd00;
    uVar17 = *(undefined2 *)(&v_ign_queue_time + uVar12);
    *(short *)(&v_ign_queue_time + uVar12) = sVar13;
    *(undefined2 *)(&v_ign_queue_time + uVar15) = uVar17;
    uVar17 = *(undefined2 *)(&DAT_00f8a4 + uVar12);
    *(undefined2 *)(&DAT_00f8a4 + uVar12) = *(undefined2 *)(&DAT_00f8a4 + uVar15);
    *(undefined2 *)(&DAT_00f8a4 + uVar15) = uVar17;
    sVar13 = *(short *)(&v_ign_queue_time + uVar12);
    uVar15 = uVar12;
  }
  Ram00fe90 = sVar13;
  uVar15 = CCM2;
  CCM2 = uVar15 & 0xfff1 | 0xf;
  sVar1 = Ram00fe90;
  sVar13 = T1;
  if ((sVar1 == sVar13) || (sVar1 - sVar13 < 0)) {
    uVar15 = CC8IC;
    CC8IC = uVar15 | 0x80;
  }
code_r0x0edd00:
  puVar8 = (undefined1 *)DAT_00f88a;
  sVar1 = CC15;
  sVar13 = v_crk_prev_stamp;
  uVar15 = sVar1 - sVar13;
  sVar13 = CC15;
  if ((sVar1 == sVar13) && (0x4b < uVar15)) {
    v_crk_tooth_per_sh = uVar15;
  }
  else {
    uVar15 = v_crk_tooth_per_sh;
  }
  if ((ushort)((uint)uVar15 * 0x1200 >> 0x10) < 0x100) {
    uVar5 = DAT_00fe0f;
    uVar16 = MDH;
    puVar9 = (undefined1 *)CONCAT11(uVar16,uVar5);
  }
  else {
    puVar9 = (undefined1 *)0xffff;
  }
  if ((undefined1 *)0x493e < puVar9) {
    puVar9 = (undefined1 *)0x493e;
  }
  if (puVar8 <= puVar9) {
    puVar9 = puVar8;
  }
  sVar13 = CC13;
  CC13 = puVar9 + sVar13;
  uVar15 = CCM3;
  CCM3 = uVar15 & 0xff1f | 0xf0;
  sVar1 = CC13;
  sVar13 = T1;
  if ((sVar1 == sVar13) || (sVar1 - sVar13 < 0)) {
    uVar15 = CC13IC;
    CC13IC = uVar15 | 0x80;
  }
  DAT_00f541 = DAT_00f541 + 2 & 3;
  return uVar18;
}


/* ---- disassembly ----
0ed9da  bfldh 0xff10,#0xf0,#0x90
0ed9de  scxt 0xfe10,#0xfbfa
0ed9e2  nop
0ed9e4  atomic #0x1
0ed9e6  bfldl 0xff58,#0x0,#0xf0
0ed9ea  scxt 0xff0e,#0x0
0ed9ee  push 0xfe0c
0ed9f0  push 0xfe0e
0ed9f2  mov r4,0xff1c
0ed9f6  jnb 0xfda0.0x4,0x0eda02
0ed9fa  mov r5,#0x23
0ed9fe  mov r2,#0x3
0eda00  jmpr cc_UC,0x0eda08
0eda02  LAB_0eda02: mov r5,#0x47
0eda06  mov r2,#0x1
0eda08  LAB_0eda08: movb RL4,[r2+#0xf534]
0eda0c  mov r1,0xf8d0
0eda10  mov 0xf886,r1
0eda14  movb [r2+#0xf52b],RL4
0eda18  shl r4,#0x4
0eda1a  jb 0xfdcc.0x9,0x0eda2a
0eda1e  jb 0xfdce.0x1,0x0eda2a
0eda22  jb 0xfd9e.0x4,0x0eda2a
0eda26  bclr 0xfdcc.0x1
0eda28  jmpr cc_UC,0x0eda2c
0eda2a  LAB_0eda2a: bset 0xfdcc.0x1
0eda2c  LAB_0eda2c: movbz r1,0xf53b
0eda30  cmpb RL1,#0x14
0eda34  jmpa cc_NC,0x0edf4c
0eda38  jnb r1.0x0,0x0eda40
0eda3c  jmpa cc_UC,0x0edf4c
0eda40  LAB_0eda40: mov r0,[r1+#0x4c0c]
0eda44  jmpi cc_UC,[r0]
0edf4c  LAB_0edf4c: bclr 0xffc0.0xd
0edf4e  jmpr cc_UC,0x0edf50
0edf50  LAB_0edf50: pop 0xfe0e
0edf52  pop 0xfe0c
0edf54  pop 0xff0e
0edf56  pop 0xfe10
0edf58  reti
*/
