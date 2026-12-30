// ign_isr_cc12_coil14 @ 0ed45a  (122 bytes)

/* WARNING: Control flow encountered bad instruction data */
/* vec 0x1C CC12IC (P2.12 active-high, bank 0xFBFA): wasted-spark coil A ISR (cyl 1/4, firing idx
   0/2, base teeth 53/17, state 0xF53A, tbl 0x90BF6) */

void ign_isr_cc12_coil14(ushort param_1,short param_2,ushort param_3)

{
  undefined2 uVar1;
  short sVar2;
  ushort uVar3;
  undefined1 uVar4;
  short sVar5;
  short sVar6;
  undefined1 *puVar7;
  undefined1 *puVar8;
  byte bVar9;
  char cVar12;
  ushort uVar10;
  byte bVar13;
  short sVar11;
  ushort uVar14;
  undefined1 uVar15;
  short sVar16;
  short unaff_r7;
  
  uVar14 = PSW;
  PSW = uVar14 & 0xfff | 0x9000;
  __atomic(1);
  uVar14 = CCM3;
  CCM3 = uVar14 | 0xf;
  uVar14 = DAT_00fda0;
  if ((uVar14 & 2) == 0) {
    sVar16 = 0x35;
    uVar14 = 0;
  }
  else {
    sVar16 = 0x11;
    uVar14 = 2;
  }
  uVar1 = DAT_00f8c8;
  v_ign_dwell_active = uVar1;
  (&DAT_00f52b)[uVar14] = (&v_ign_angle_cyl)[uVar14];
  sVar11 = (ushort)(byte)(&v_ign_angle_cyl)[uVar14] * 0x10;
  uVar14 = v_ign_coil_cut_lat;
  if ((((uVar14 & 0x100) == 0) && (uVar14 = v_ign_coil_diag_cut, (uVar14 & 1) == 0)) &&
     (uVar14 = DAT_00fd9e, (uVar14 & 8) == 0)) {
    uVar14 = v_ign_coil_cut_lat;
    v_ign_coil_cut_lat = uVar14 & 0xfffe;
  }
  else {
    uVar14 = v_ign_coil_cut_lat;
    v_ign_coil_cut_lat = uVar14 | 1;
  }
  if ((0x13 < v_ign_coil14_state) || ((v_ign_coil14_state & 1) != 0)) {
    uVar14 = P2;
    P2 = uVar14 & 0xefff;
    return;
  }
  cVar12 = (char)((ushort)sVar11 >> 8);
  switch(v_ign_coil14_state) {
  case 0:
    sVar5 = CC15;
    sVar2 = v_crk_prev_stamp;
    puVar7 = (undefined1 *)(sVar5 - sVar2);
    sVar2 = CC15;
    if ((sVar5 == sVar2) && ((undefined1 *)0x4b < puVar7)) {
      v_crk_tooth_per_sh = puVar7;
    }
    else {
      puVar7 = (undefined1 *)v_crk_tooth_per_sh;
    }
    uVar14 = v_ign_dwell_active;
    if (0x493e < uVar14) {
      uVar14 = 0x493e;
    }
    uVar14 = (ushort)(CONCAT22(uVar14 >> 8,uVar14 << 8) / ZEXT24(puVar7));
    uVar10 = PSW;
    if (((uVar10 & 4) != 0) || (0x11ff < uVar14)) {
      uVar14 = 0x1200;
    }
    bVar13 = (byte)((sVar11 + 0x1400U) - uVar14 >> 8);
    if (sVar11 + 0x1400U < uVar14) {
      bVar13 = 0;
    }
    sVar2 = CC12;
    puVar7 = (undefined1 *)(sVar2 - sVar16);
    if ((short)puVar7 < 0) {
      puVar7 = puVar7 + 0x48;
    }
    bVar9 = bVar13 - (byte)puVar7;
    if (bVar9 != 0 && (byte)puVar7 <= bVar13) {
      sVar16 = CC12;
      sVar11 = CC12;
      if (bVar9 < 10) {
        uVar14 = v_crk_sync_flags;
        if ((uVar14 & 0x8000) == 0) {
          uVar10 = (ushort)bVar9;
          uVar14 = sVar11 + uVar10;
          v_ign_coil14_state = 2;
        }
        else {
          uVar10 = 1;
          uVar14 = sVar11 + 1;
          v_ign_coil14_state = 0x10;
        }
      }
      else {
        v_ign_coil14_state = 0;
        uVar10 = 10;
        uVar14 = sVar11 + 10;
      }
      if (0x48 < uVar14) {
        uVar14 = uVar14 - 0x48;
      }
      CC12 = uVar14;
      uVar14 = CCM3;
      CCM3 = uVar14 & 0xfff9 | 0xf;
      sVar11 = T0;
      uVar14 = -(sVar16 - sVar11);
      if ((short)uVar14 < 0) {
        uVar14 = uVar14 + 0x48;
      }
      if (uVar14 < uVar10) {
        return;
      }
      uVar14 = CC12IC;
      CC12IC = uVar14 | 0x80;
      return;
    }
    break;
  case 1:
    for (; param_1 < 5; param_1 = param_1 + 1) {
      uVar14 = (*(short *)((uint3)(param_2 + 4U & 0x3fff) + 0xf0000) + 0x11f0U & 0xf0) >> 4;
      *(short *)((int3)&DAT_00e51a + (uint3)(uVar14 << 1)) = param_2;
      param_2 = param_2 + 10;
      param_3 = param_3 | 1 << uVar14;
    }
    DAT_00e518 = param_3;
    v_can2_hw_state = 0;
    return;
  case 3:
    param_3 = param_3 | 0x8000;
  case 9:
    func_0x0001a4(param_3 | 0x8000);
    return;
  case 4:
    goto code_r0x0ed710;
  case 5:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 6:
    do {
      uVar1 = T0;
      CC12 = uVar1;
      sVar6 = CC15;
      sVar5 = CC12;
      sVar2 = T0;
    } while (sVar5 != sVar2);
    sVar2 = CC12;
    puVar7 = (undefined1 *)(sVar2 - sVar16);
    if ((short)puVar7 < 0) {
      puVar7 = puVar7 + 0x48;
    }
    bVar13 = cVar12 + 0x15;
    if ((byte)puVar7 <= bVar13) {
      sVar5 = CC15;
      sVar2 = v_crk_prev_stamp;
      uVar14 = sVar5 - sVar2;
      sVar2 = CC15;
      if ((sVar5 == sVar2) && (0x4b < uVar14)) {
        v_crk_tooth_per_sh = uVar14;
      }
      else {
        uVar14 = v_crk_tooth_per_sh;
      }
      if ((ushort)((uint)CONCAT11(bVar13 - (byte)puVar7,(char)sVar11) * (uint)uVar14 >> 0x10) <
          0x100) {
        uVar4 = DAT_00fe0f;
        uVar15 = MDH;
        sVar11 = CONCAT11(uVar15,uVar4);
      }
      else {
        sVar11 = -1;
      }
      CC12 = sVar11 + sVar6;
      uVar14 = DAT_00fda0;
      if ((uVar14 & 8) == 0) {
        uVar14 = CCM3;
        CCM3 = uVar14 & 0xfff2 | 0xf;
      }
      else {
        uVar14 = CCM3;
        CCM3 = uVar14 & 0xfff1 | 0xf;
      }
      sVar2 = CC12;
      sVar11 = T1;
      if ((sVar2 != sVar11) && (-1 < sVar2 - sVar11)) {
        v_ign_coil14_state = 8;
        return;
      }
    }
    uVar14 = CCM3;
    CCM3 = uVar14 | 0xf;
    uVar14 = DAT_00fda0;
    if ((uVar14 & 8) == 0) {
      __atomic(2);
      uVar1 = T1;
      CC12 = uVar1;
      uVar14 = P2;
      P2 = uVar14 & 0xefff;
    }
    else {
      uVar1 = T1;
      CC12 = uVar1;
    }
    uVar14 = CC12IC;
    CC12IC = uVar14 & 0xff7f;
  case 8:
    uVar14 = P2;
    P2 = uVar14 & 0xefff;
    uVar14 = DAT_00fda0;
    if ((uVar14 & 4) != 0) {
      uVar1 = CC12;
      DAT_00f8aa = uVar1;
      uVar14 = DAT_00fda0;
      DAT_00fda0 = uVar14 & 0xfffb;
      uVar10 = (ushort)v_ign_queue_head;
      sVar11 = *(short *)(&DAT_00f8a4 + uVar10);
      uVar14 = uVar10;
      while (sVar11 != 0) {
        uVar14 = uVar14 + 2 & 3;
        uVar1 = *(undefined2 *)(&v_ign_queue_time + uVar14);
        *(undefined2 *)(&v_ign_queue_time + uVar14) = *(undefined2 *)(&v_ign_queue_time + uVar10);
        *(undefined2 *)(&v_ign_queue_time + uVar10) = uVar1;
        sVar11 = *(short *)(&DAT_00f8a4 + uVar14);
        *(undefined2 *)(&DAT_00f8a4 + uVar14) = *(undefined2 *)(&DAT_00f8a4 + uVar10);
        *(short *)(&DAT_00f8a4 + uVar10) = sVar11;
      }
      uVar1 = T1;
      *(undefined2 *)(&v_ign_queue_time + uVar10) = uVar1;
      uVar14 = CC8IC;
      CC8IC = uVar14 | 0x80;
    }
    uVar14 = DAT_00fda0;
    if (((uVar14 & 8) == 0) && (uVar14 = DAT_00fd9e, (uVar14 & 0x40) != 0)) {
      unaff_r7 = CC12;
      bRam00f53c = 0;
code_r0x0ed914:
      uVar14 = P2;
      P2 = uVar14 & 0xefff;
      uVar14 = DAT_00fd9e;
      if ((((uVar14 & 0x40) != 0) && (bRam00f53c = bRam00f53c + 1, bRam00f53c <= bRam00f52a)) &&
         (sVar11 = T1, (ushort)(sVar11 - unaff_r7) < 0x57e4)) {
        bVar13 = bRam00f529;
        if (3 < bRam00f529) {
          bVar13 = 3;
        }
        cVar12 = T0._0_1_;
        bVar9 = -((char)sVar16 - cVar12);
        if ((char)bVar9 < '\0') {
          bVar9 = bVar9 + 0x48;
        }
        if (bVar9 < (byte)(bVar13 + 0x1c)) {
          uVar14 = DAT_00fda0;
          DAT_00fda0 = uVar14 | 0x800;
          sVar11 = CC12;
          sVar16 = Ram00f884;
          CC12 = sVar11 + sVar16;
          uVar14 = CCM3;
          CCM3 = uVar14 & 0xfff1 | 0xf;
          sVar11 = CC12;
          sVar16 = T1;
          if ((sVar11 != sVar16) && (-1 < sVar11 - sVar16)) {
            v_ign_coil14_state = 0xe;
            return;
          }
          uVar14 = CC12IC;
          CC12IC = uVar14 | 0x80;
          v_ign_coil14_state = 0xe;
          return;
        }
      }
    }
code_r0x0ed8f2:
    uVar14 = DAT_00fda0;
    DAT_00fda0 = uVar14 & 0xf7ff;
    uVar10 = DAT_00fda0;
    uVar14 = DAT_00fd9e;
    uVar3 = DAT_00fda0;
    DAT_00fda0 = uVar3 & 0xfffd | ((uVar10 & 2) >> 1 ^ (uVar14 & 0x20) >> 5) << 1;
    uVar14 = DAT_00fda0;
    DAT_00fda0 = uVar14 & 0xfff7;
    uVar14 = DAT_00fda0;
    if ((uVar14 & 2) == 0) {
      CC12 = 0x35;
    }
    else {
      CC12 = 0x11;
    }
    uVar14 = CCM3;
    CCM3 = uVar14 & 0xfff9 | 0xf;
    v_ign_coil14_state = 0;
    return;
  case 7:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 10:
    goto code_r0x0ed914;
  case 0xb:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xc:
    goto code_r0x0ed8f2;
  case 0xd:
    uVar1 = DP3;
    *(undefined2 *)(*(short *)((uint3)v_ign_coil14_state + 0x90bf6) + -2) = uVar1;
    DAT_00e3ed = 0;
    DAT_00e3ee = 0;
    DAT_00e3e7 = 0xad;
    bVar13 = v_wdm_srst_cnt;
    if ((bVar13 != 0) && (bVar13 < 8)) {
      cVar12 = DAT_00e3e3;
      if (cVar12 == -1) {
        uVar14 = v_crc_flags;
        if ((((uVar14 & 0x20) != 0) && (uVar14 = v_crc_flags, (uVar14 & 1) != 0)) &&
           (uVar14 = v_crc_flags, (uVar14 & 0x400) != 0)) {
          DAT_00e3e3 = 0;
          cVar12 = v_wdm_srst_cnt;
          v_wdm_srst_cnt = cVar12 + -1;
          uVar15 = v_wdm_srst_cnt;
          sys_pair8_write(0xe7d7,0xe7db,uVar15);
        }
      }
      else {
        cVar12 = DAT_00e3e3;
        DAT_00e3e3 = cVar12 + '\x01';
      }
    }
    cVar12 = v_wdm_state;
    if (cVar12 == ';') {
      uVar14 = v_mon_wdm_flags;
      v_mon_wdm_flags = uVar14 & 0xfffb;
      DAT_00e3e7 = 0x3b;
      uVar15 = v_wdm_last_fault;
      DAT_00e3e8 = uVar15;
      uVar15 = v_wdm_srst_cnt;
      DAT_00e3e9 = uVar15;
      cVar12 = DAT_00e3e6;
      if (cVar12 != -1) {
        DAT_00e3e6 = cVar12 + '\x01';
      }
      DAT_00e3eb = 0;
      DAT_00e3ec = 0;
      DAT_00e3ed = 0;
      DAT_00e3ee = 0;
    }
    uVar14 = DAT_00c0b6;
    if (((uVar14 & 0x1e) != 0) || (uVar14 = DAT_00c0b8, (uVar14 & 0x1e) != 0)) {
      sys_wdm_fault_reset(0xb);
    }
    uVar14 = v_mon_wdm_flags;
    if ((uVar14 & 0x20) != 0) {
      sys_wdm_fault_reset(10);
    }
    uVar14 = v_mon_wdm_flags;
    if (((uVar14 & 0x80) != 0) || (uVar14 = v_mon_cpl_bits_b, (uVar14 & 0x4000) == 0)) {
      sys_wdm_fault_reset(9);
    }
    bVar13 = v_wdm_srst_cnt;
    if (bVar13 < 2) {
      uVar14 = v_mon_wdm_flags;
      if ((uVar14 & 1) == 0) {
        uVar14 = v_mon_wdm_flags;
        v_mon_wdm_flags = uVar14 & 0xffef;
      }
    }
    else if (bVar13 < 8) {
      bVar13 = DAT_00e3e4;
      if (bVar13 < 0x33) {
        DAT_00e3e4 = bVar13 + 1;
        uVar14 = v_mon_wdm_flags;
        v_mon_wdm_flags = uVar14 | 0x10;
      }
      else {
        uVar14 = v_mon_wdm_flags;
        if ((uVar14 & 1) == 0) {
          uVar14 = v_mon_wdm_flags;
          v_mon_wdm_flags = uVar14 & 0xffef;
        }
      }
    }
    else {
      uVar14 = v_mon_wdm_flags;
      v_mon_wdm_flags = uVar14 | 8;
    }
    uVar15 = sys_wdm_frame_xor(0xe3e7);
    DAT_00e3ef = uVar15;
    sys_wdm_spi_kick();
    return;
  case 0xe:
    uVar14 = DAT_00fd9e;
    if (((uVar14 & 0x40) != 0) && (sVar11 = T1, (ushort)(sVar11 - unaff_r7) < 0x57e4)) {
      bVar13 = bRam00f529;
      if (3 < bRam00f529) {
        bVar13 = 3;
      }
      cVar12 = T0._0_1_;
      bVar9 = -((char)sVar16 - cVar12);
      if ((char)bVar9 < '\0') {
        bVar9 = bVar9 + 0x48;
      }
      if (bVar9 < (byte)(bVar13 + 0x1c)) {
        uVar14 = P2;
        P2 = uVar14 | 0x1000;
        uVar14 = DAT_00fda0;
        DAT_00fda0 = uVar14 | 0x800;
        sVar11 = CC12;
        sVar16 = Ram00f882;
        CC12 = sVar11 + sVar16;
        uVar14 = CCM3;
        CCM3 = uVar14 & 0xfff2 | 0xf;
        sVar11 = CC12;
        sVar16 = T1;
        if ((sVar11 != sVar16) && (-1 < sVar11 - sVar16)) {
          v_ign_coil14_state = 10;
          return;
        }
        uVar14 = CC12IC;
        CC12IC = uVar14 | 0x80;
        v_ign_coil14_state = 10;
        return;
      }
    }
    uVar14 = P2;
    P2 = uVar14 & 0xefff;
    goto code_r0x0ed8f2;
  case 0xf:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x10:
    sVar5 = CC15;
    sVar2 = v_crk_prev_stamp;
    puVar7 = (undefined1 *)(sVar5 - sVar2);
    sVar2 = CC15;
    if ((sVar5 == sVar2) && ((undefined1 *)0x4b < puVar7)) {
      v_crk_tooth_per_sh = puVar7;
    }
    else {
      puVar7 = (undefined1 *)v_crk_tooth_per_sh;
    }
    uVar14 = v_ign_dwell_active;
    if (0x493e < uVar14) {
      uVar14 = 0x493e;
    }
    uVar14 = (ushort)(CONCAT22(uVar14 >> 8,uVar14 << 8) / ZEXT24(puVar7));
    uVar10 = PSW;
    if (((uVar10 & 4) != 0) || (0x11ff < uVar14)) {
      uVar14 = 0x1200;
    }
    sVar2 = CC12;
    puVar7 = (undefined1 *)(sVar2 - sVar16);
    if ((short)puVar7 < 0) {
      puVar7 = puVar7 + 0x48;
    }
    bVar13 = (byte)((sVar11 + 0x1400U) - uVar14 >> 8);
    if (sVar11 + 0x1400U < uVar14) {
      bVar13 = 0;
    }
    if ((byte)puVar7 < bVar13) {
      sVar16 = CC12;
      sVar11 = CC12;
      uVar14 = sVar11 + 1;
      if (0x48 < uVar14) {
        uVar14 = sVar11 - 0x47;
      }
      CC12 = uVar14;
      uVar14 = CCM3;
      CCM3 = uVar14 & 0xfff9 | 0xf;
      sVar11 = T0;
      sVar16 = -(sVar16 - sVar11);
      if (sVar16 < 0) {
        sVar16 = sVar16 + 0x48;
      }
      if (sVar16 == 0) {
        return;
      }
      uVar14 = CC12IC;
      CC12IC = uVar14 | 0x80;
      return;
    }
    break;
  case 0x11:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x12:
    uVar14 = P2;
    P2 = uVar14 & 0xefff;
    return;
  case 0x13:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  do {
    uVar1 = T0;
    CC12 = uVar1;
    sVar6 = CC15;
    sVar5 = CC12;
    sVar2 = T0;
  } while (sVar5 != sVar2);
  sVar5 = CC15;
  sVar2 = v_crk_prev_stamp;
  uVar14 = sVar5 - sVar2;
  sVar2 = CC15;
  if ((sVar5 == sVar2) && (0x4b < uVar14)) {
    v_crk_tooth_per_sh = uVar14;
  }
  else {
    uVar14 = v_crk_tooth_per_sh;
  }
  puVar7 = (undefined1 *)v_ign_dwell_active;
  if ((ushort)((uint)uVar14 * 0x1200 >> 0x10) < 0x100) {
    uVar4 = DAT_00fe0f;
    uVar15 = MDH;
    puVar8 = (undefined1 *)CONCAT11(uVar15,uVar4);
  }
  else {
    puVar8 = (undefined1 *)0xffff;
  }
  if ((undefined1 *)0x493e < puVar8) {
    puVar8 = (undefined1 *)0x493e;
  }
  if (puVar7 <= puVar8) {
    puVar8 = puVar7;
  }
  sVar2 = CC12;
  puVar7 = (undefined1 *)(sVar2 - sVar16);
  if ((short)puVar7 < 0) {
    puVar7 = puVar7 + 0x48;
  }
  bVar13 = cVar12 + 0x15;
  if ((byte)puVar7 <= bVar13) {
    if ((ushort)((uint)CONCAT11(bVar13 - (byte)puVar7,(char)sVar11) * (uint)uVar14 >> 0x10) < 0x100)
    {
      uVar4 = DAT_00fe0f;
      uVar15 = MDH;
      sVar16 = CONCAT11(uVar15,uVar4);
    }
    else {
      sVar16 = -1;
    }
    CC12 = (sVar16 - (short)puVar8) + sVar6;
    uVar14 = v_ign_coil_cut_lat;
    if ((uVar14 & 1) == 0) {
      uVar14 = CCM3;
      CCM3 = uVar14 & 0xfff2 | 0xf;
    }
    else {
      uVar14 = CCM3;
      CCM3 = uVar14 & 0xfff1 | 0xf;
      uVar14 = DAT_00fda0;
      DAT_00fda0 = uVar14 | 8;
    }
    sVar11 = CC12;
    sVar16 = T1;
    if ((sVar11 != sVar16) && (-1 < sVar11 - sVar16)) {
      v_ign_coil14_state = 4;
      return;
    }
  }
  uVar14 = CCM3;
  CCM3 = uVar14 | 0xf;
  uVar14 = DAT_00fda0;
  if ((uVar14 & 8) == 0) {
    __atomic(2);
    uVar1 = T1;
    CC12 = uVar1;
    uVar14 = P2;
    P2 = uVar14 | 0x1000;
  }
  else {
    uVar1 = T1;
    CC12 = uVar1;
  }
  uVar14 = CC12IC;
  CC12IC = uVar14 & 0xff7f;
  unaff_r7 = DAT_00f88c;
code_r0x0ed710:
  v_ign_coil14_state = 6;
  uVar14 = DAT_00fda0;
  if ((uVar14 & 8) == 0) {
    uVar14 = P2;
    P2 = uVar14 | 0x1000;
    uVar14 = DAT_00fda0;
    DAT_00fda0 = uVar14 | 4;
    uVar1 = CC12;
    DAT_00f8a8 = uVar1;
    uVar1 = CC12;
    DAT_00f8ce = uVar1;
  }
  sVar16 = T1;
  sVar16 = unaff_r7 + sVar16;
  uVar14 = (ushort)DAT_00f541;
  *(undefined2 *)(&DAT_00f8a4 + uVar14) = 0;
  *(short *)(&v_ign_queue_time + uVar14) = sVar16;
  while ((byte)uVar14 != v_ign_queue_head) {
    uVar10 = uVar14 - 2 & 3;
    if (*(short *)(&v_ign_queue_time + uVar10) - sVar16 < 0) goto code_r0x0ed780;
    uVar1 = *(undefined2 *)(&v_ign_queue_time + uVar10);
    *(short *)(&v_ign_queue_time + uVar10) = sVar16;
    *(undefined2 *)(&v_ign_queue_time + uVar14) = uVar1;
    uVar1 = *(undefined2 *)(&DAT_00f8a4 + uVar10);
    *(undefined2 *)(&DAT_00f8a4 + uVar10) = *(undefined2 *)(&DAT_00f8a4 + uVar14);
    *(undefined2 *)(&DAT_00f8a4 + uVar14) = uVar1;
    sVar16 = *(short *)(&v_ign_queue_time + uVar10);
    uVar14 = uVar10;
  }
  Ram00fe90 = sVar16;
  uVar14 = CCM2;
  CCM2 = uVar14 & 0xfff1 | 0xf;
  sVar11 = Ram00fe90;
  sVar16 = T1;
  if ((sVar11 == sVar16) || (sVar11 - sVar16 < 0)) {
    uVar14 = CC8IC;
    CC8IC = uVar14 | 0x80;
  }
code_r0x0ed780:
  puVar7 = (undefined1 *)DAT_00f88a;
  sVar11 = CC15;
  sVar16 = v_crk_prev_stamp;
  uVar14 = sVar11 - sVar16;
  sVar16 = CC15;
  if ((sVar11 == sVar16) && (0x4b < uVar14)) {
    v_crk_tooth_per_sh = uVar14;
  }
  else {
    uVar14 = v_crk_tooth_per_sh;
  }
  if ((ushort)((uint)uVar14 * 0x1200 >> 0x10) < 0x100) {
    uVar4 = DAT_00fe0f;
    uVar15 = MDH;
    puVar8 = (undefined1 *)CONCAT11(uVar15,uVar4);
  }
  else {
    puVar8 = (undefined1 *)0xffff;
  }
  if ((undefined1 *)0x493e < puVar8) {
    puVar8 = (undefined1 *)0x493e;
  }
  if (puVar7 <= puVar8) {
    puVar8 = puVar7;
  }
  sVar16 = CC12;
  CC12 = puVar8 + sVar16;
  uVar14 = CCM3;
  CCM3 = uVar14 & 0xfff1 | 0xf;
  sVar11 = CC12;
  sVar16 = T1;
  if ((sVar11 == sVar16) || (sVar11 - sVar16 < 0)) {
    uVar14 = CC12IC;
    CC12IC = uVar14 | 0x80;
  }
  DAT_00f541 = DAT_00f541 + 2 & 3;
  return;
}


/* ---- disassembly ----
0ed45a  bfldh 0xff10,#0xf0,#0x90
0ed45e  scxt 0xfe10,#0xfbfa
0ed462  nop
0ed464  atomic #0x1
0ed466  bfldl 0xff58,#0x0,#0xf
0ed46a  scxt 0xff0e,#0x0
0ed46e  push 0xfe0c
0ed470  push 0xfe0e
0ed472  mov r4,0xff1c
0ed476  jnb 0xfda0.0x1,0x0ed482
0ed47a  mov r5,#0x11
0ed47e  mov r2,#0x2
0ed480  jmpr cc_UC,0x0ed488
0ed482  LAB_0ed482: mov r5,#0x35
0ed486  mov r2,#0x0
0ed488  LAB_0ed488: movb RL4,[r2+#0xf534]
0ed48c  mov r1,0xf8c8
0ed490  mov 0xf886,r1
0ed494  movb [r2+#0xf52b],RL4
0ed498  shl r4,#0x4
0ed49a  jb 0xfdcc.0x8,0x0ed4aa
0ed49e  jb 0xfdce.0x0,0x0ed4aa
0ed4a2  jb 0xfd9e.0x3,0x0ed4aa
0ed4a6  bclr 0xfdcc.0x0
0ed4a8  jmpr cc_UC,0x0ed4ac
0ed4aa  LAB_0ed4aa: bset 0xfdcc.0x0
0ed4ac  LAB_0ed4ac: movbz r1,0xf53a
0ed4b0  cmpb RL1,#0x14
0ed4b4  jmpa cc_NC,0x0ed9cc
0ed4b8  jnb r1.0x0,0x0ed4c0
0ed4bc  jmpa cc_UC,0x0ed9cc
0ed4c0  LAB_0ed4c0: mov r0,[r1+#0x4bf6]
0ed4c4  jmpi cc_UC,[r0]
0ed9cc  LAB_0ed9cc: bclr 0xffc0.0xc
0ed9ce  jmpr cc_UC,0x0ed9d0
0ed9d0  LAB_0ed9d0: pop 0xfe0e
0ed9d2  pop 0xfe0c
0ed9d4  pop 0xff0e
0ed9d6  pop 0xfe10
0ed9d8  reti
*/
