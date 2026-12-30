// inj_isr_cc4_cyl2 @ 0ebf2c  (22 bytes)

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Instruction at (ram,0x0ef0eb) overlaps instruction at (ram,0x0ef0ea)
    */
/* WARNING: Removing unreachable block (ram,0x0ee394) */
/* WARNING: Removing unreachable block (ram,0x0ee3a2) */
/* WARNING: Removing unreachable block (ram,0x0ee2d2) */
/* WARNING: Removing unreachable block (ram,0x0ee166) */
/* WARNING: Removing unreachable block (ram,0x0ee174) */
/* WARNING: Removing unreachable block (ram,0x0ee14c) */
/* WARNING: Removing unreachable block (ram,0x0ee37a) */
/* WARNING: Removing unreachable block (ram,0x0ec2e6) */
/* WARNING: Removing unreachable block (ram,0x0e6ef6) */
/* WARNING: Removing unreachable block (ram,0x0e5b90) */
/* WARNING: Removing unreachable block (ram,0x0e5b0a) */
/* WARNING: Removing unreachable block (ram,0x0e5c96) */
/* vec 0x14 CC4IC (P2.4 active-low, bank 0xFBEA): injector firing-idx 3 (cyl 2, base tooth 45, state
   0xF55A, cut 0xFDD2.3, 13-state tbl 0x90B74) */

ushort inj_isr_cc4_cyl2(ushort param_1,ushort param_2,short param_3,ushort param_4,short param_5,
                       short unaff_00000002,char unaff_00000004,short unaff_00000006)

{
  uint uVar1;
  uint uVar2;
  byte bVar3;
  ushort uVar4;
  undefined2 uVar5;
  undefined1 uVar6;
  undefined1 uVar7;
  byte bVar8;
  undefined1 *puVar9;
  undefined1 *puVar10;
  byte *pbVar11;
  char cVar12;
  ushort in_r1;
  byte bVar13;
  ushort in_r3;
  undefined1 uVar14;
  ushort uVar15;
  short sVar16;
  short sVar17;
  undefined2 uVar18;
  ushort uVar19;
  ushort in_r4;
  char cVar20;
  short sVar21;
  ushort in_r5;
  char cVar22;
  ushort unaff_r6;
  ushort uVar23;
  undefined1 *unaff_r7;
  ushort unaff_r8;
  bool bVar24;
  ushort unaff_r9;
  undefined2 in_MDH;
  undefined2 in_MDL;
  ushort unaff_CP;
  undefined2 in_MDC;
  byte abStack_b03 [2815];
  undefined2 uStack_4;
  
  uVar15 = PSW;
  PSW = uVar15 & 0xfff | 0x7000;
  uVar15 = CCM1;
  CCM1 = uVar15 | 0xf;
  uVar15 = *(ushort *)((uint3)DAT_00f55a + 0x90b74);
  uVar14 = (undefined1)in_r4;
  cVar12 = (char)in_r1;
  cVar20 = (char)(in_r4 >> 8);
  cVar22 = (char)in_r5;
  bVar13 = (byte)&stack0xfffe;
  switch(DAT_00f55a) {
  case 0:
    uVar15 = DAT_00fda4;
    DAT_00fda4 = uVar15 & 0xfffb;
    uVar15 = DAT_00fda4;
    DAT_00fda4 = uVar15 & 0xfff7;
    bVar13 = v_inj_start_tooth + 0x2d;
    if (0x48 < bVar13) {
      bVar13 = v_inj_start_tooth - 0x1b;
    }
    CC4 = (ushort)bVar13;
    uVar15 = CCM1;
    CCM1 = uVar15 & 0xfff9 | 0xf;
    cVar12 = T0._0_1_;
    bVar13 = -('-' - cVar12);
    if ((char)bVar13 < '\0') {
      bVar13 = bVar13 + 0x48;
    }
    if (v_inj_start_tooth <= bVar13) {
      uVar15 = CC4IC;
      CC4IC = uVar15 | 0x80;
    }
    DAT_00f55a = 2;
    break;
  case 1:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 2:
    puVar9 = (undefined1 *)v_inj_skip_pattern;
    uVar15 = DAT_00f8fe;
    if (puVar9 != (undefined1 *)uVar15) {
      if (((ushort)puVar9 & 0x8000) != 0) {
        puVar9 = (undefined1 *)((ushort)puVar9 & 0x7fff);
        v_inj_skip_pattern = puVar9;
        v_inj_skip_rot = 8;
      }
      DAT_00f8fe = puVar9;
    }
    uVar19 = v_inj_skip_rot;
    uVar15 = uVar19 >> 1;
    if (1 < (uVar19 & 1)) {
      uVar15 = uVar15 | 8;
    }
    v_inj_skip_rot = uVar15;
    uVar15 = DAT_00fda2;
    if (((uVar15 & 0x200) != 0) || (uVar15 = DAT_00f8fe, (uVar19 & uVar15) != 0)) {
      DAT_00f55a = 0;
      return in_r4;
    }
    DAT_00f55a = 4;
  case 4:
    uVar15 = Ram00fdd2;
    if ((uVar15 & 8) == 0) {
      uVar15 = v_inj_fired_flags;
      v_inj_fired_flags = uVar15 | 8;
      uVar15 = DAT_00fda2;
      if ((uVar15 & 0x100) == 0) {
        uVar19 = v_inj_pulse_req;
        uVar23 = Ram00f8f0;
        uVar15 = uVar19 + uVar23;
        if (CARRY2(uVar19,uVar23)) {
          uVar15 = 0xffff;
        }
        sVar21 = DAT_00f8e6;
        *(undefined2 *)(sVar21 + -2) = in_MDC;
        *(undefined2 *)(sVar21 + -4) = in_MDH;
        *(undefined2 *)(sVar21 + -6) = in_MDL;
        uVar1 = (uint)(sVar21 - 6) * (uint)uVar15;
        if (uVar1 < 0x10000000) {
          puVar9 = (undefined1 *)((short)(uVar1 >> 0x10) << 4 | (ushort)uVar1 >> 0xc);
        }
        else {
          puVar9 = (undefined1 *)0xffff;
        }
        uVar15 = v_inj_dead_time;
        puVar10 = puVar9 + uVar15;
        if (CARRY2((ushort)puVar9,uVar15)) {
          puVar10 = (undefined1 *)0xffff;
        }
        Ram00f8f8 = (ushort)puVar10 >> 1;
        __atomic(2);
        uVar15 = P2;
        P2 = uVar15 & 0xffef;
        uVar18 = T1;
        CC4 = uVar18;
        sVar21 = CC4;
        CC4 = puVar10 + sVar21;
        uVar15 = CCM1;
        CCM1 = uVar15 & 0xfff2 | 0xf;
        if (((ushort)puVar10 & 0x8000) == 0) {
          sVar21 = T1;
          sVar16 = CC4;
          if ((sVar21 - sVar16 & 0x8000U) == 0) {
            uVar15 = CCM1;
            CCM1 = uVar15 | 0xf;
            uVar15 = P2;
            P2 = uVar15 | 0x10;
            uVar15 = CC4IC;
            CC4IC = uVar15 | 0x80;
          }
        }
        DAT_00f55a = 6;
      }
      else {
        uVar19 = DAT_00f8de;
        uVar23 = v_inj_dead_time;
        uVar15 = uVar19 + (uVar23 >> 1);
        if (CARRY2(uVar19,uVar23 >> 1)) {
          uVar15 = 0xffff;
        }
        Ram00f8f8 = uVar15;
        if (uVar15 < 0x8000) {
          DAT_00f906 = 0;
          __atomic(3);
          sVar21 = T1;
          CC4 = uVar15 * 2 + sVar21;
          uVar15 = P2;
          P2 = uVar15 & 0xffef;
          uVar15 = CCM1;
          CCM1 = uVar15 & 0xfff2 | 0xf;
          DAT_00f55a = 0x18;
        }
        else {
          DAT_00f906 = uVar15 + 0x8800;
          __atomic(3);
          sVar21 = T1;
          CC4 = sVar21 + -0x1000;
          uVar15 = P2;
          P2 = uVar15 & 0xffef;
          uVar15 = CCM1;
          CCM1 = uVar15 & 0xfff1 | 0xf;
          DAT_00f55a = 0x14;
        }
      }
    }
    break;
  case 3:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 5:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 6:
  case 8:
    uVar15 = P2;
    P2 = uVar15 | 0x10;
    uVar15 = DAT_00fda4;
    if ((uVar15 & 4) != 0) {
      uVar15 = CC4IC;
      CC4IC = uVar15 | 0x80;
      DAT_00f55a = 0;
      return in_r4;
    }
    uVar15 = DAT_00fda4;
    if ((uVar15 & 8) != 0) {
      CC4 = 0x2d;
      uVar15 = CCM1;
      CCM1 = uVar15 & 0xfff9 | 0xf;
      cVar12 = T0._0_1_;
      bVar13 = -('\x15' - cVar12);
      if ((char)bVar13 < '\0') {
        bVar13 = bVar13 + 0x48;
      }
      if (bVar13 < 0x18) {
        DAT_00f55a = 0;
        return in_r4;
      }
      uVar15 = CC4IC;
      CC4IC = uVar15 | 0x80;
      DAT_00f55a = 0;
      return in_r4;
    }
    puVar9 = (undefined1 *)v_inj_pulse_req;
    uVar15 = (short)puVar9 - (short)unaff_r7;
    if (uVar15 != 0 && unaff_r7 <= puVar9) {
      uVar19 = DAT_00f8da;
      uVar23 = DAT_00f8da;
      if (uVar15 != uVar23 && uVar19 <= uVar15) {
        uVar18 = v_inj_pulse_req;
        __atomic(2);
        uVar19 = P2;
        P2 = uVar19 & 0xffef;
        uVar18 = T1;
        CC4 = uVar18;
        sVar21 = CC4;
        CC4 = sVar21 + uVar15;
        uVar19 = CCM1;
        CCM1 = uVar19 & 0xfff2 | 0xf;
        if ((uVar15 & 0x8000) != 0) {
          DAT_00f55a = 8;
          return in_r4;
        }
        sVar21 = T1;
        sVar16 = CC4;
        if ((sVar21 - sVar16 & 0x8000U) != 0) {
          DAT_00f55a = 8;
          return in_r4;
        }
        uVar15 = CCM1;
        CCM1 = uVar15 | 0xf;
        uVar15 = P2;
        P2 = uVar15 | 0x10;
        uVar15 = CC4IC;
        CC4IC = uVar15 | 0x80;
        DAT_00f55a = 8;
        return in_r4;
      }
    }
    DAT_00f55a = 0xc;
  case 0xc:
  case 0x12:
    break;
  case 7:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 9:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 10:
    bVar13 = v_inj_prime_mask;
    v_inj_prime_mask = bVar13 & 0xf7;
    uVar15 = DAT_00f8d8;
    uVar19 = v_inj_dead_time;
    puVar9 = (undefined1 *)(uVar15 + (uVar19 >> 2));
    if (CARRY2(uVar15,uVar19 >> 2)) {
      puVar9 = (undefined1 *)0xffff;
    }
    if ((undefined1 *)((short)&DAT_0f3ffe + 1U) < puVar9) {
      DAT_00f906 = puVar9 + -0x3c00;
      __atomic(3);
      sVar21 = T1;
      CC4 = sVar21 + -0x1000;
      uVar15 = P2;
      P2 = uVar15 & 0xffef;
      uVar15 = CCM1;
      CCM1 = uVar15 & 0xfff1 | 0xf;
      DAT_00f55a = 0x16;
    }
    else {
      DAT_00f906 = 0;
      __atomic(3);
      sVar21 = T1;
      CC4 = (short)puVar9 * 4 + sVar21;
      uVar15 = P2;
      P2 = uVar15 & 0xffef;
      uVar15 = CCM1;
      CCM1 = uVar15 & 0xfff2 | 0xf;
      DAT_00f55a = 0x10;
    }
    break;
  case 0xb:
                    /* WARNING: Could not recover jumptable at 0x0ed4c4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    uVar15 = (*(code *)((uint3)*(ushort *)((uint3)in_r1 + 0x90bf6) | 0xe0000))();
    return uVar15;
  case 0xd:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xe:
    uVar15 = P2;
    P2 = uVar15 | 0x10;
    break;
  case 0xf:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x10:
    uVar15 = P2;
    P2 = uVar15 | 0x10;
    DAT_00f906 = 0;
    DAT_00f55a = 0x12;
    break;
  case 0x11:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x13:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x14:
    uVar15 = DAT_00f906;
    sVar21 = CC4;
    if (uVar15 < 0x8000) {
      DAT_00f906 = 0;
      CC4 = uVar15 * 2 + sVar21;
      uVar15 = CCM1;
      CCM1 = uVar15 & 0xfff2 | 0xf;
      DAT_00f55a = 0x18;
    }
    else {
      DAT_00f906 = uVar15 + 0x8800;
      CC4 = sVar21 + -0x1000;
      uVar15 = CCM1;
      CCM1 = uVar15 & 0xfff1 | 0xf;
    }
    break;
  case 0x15:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x16:
    uVar15 = DAT_00f906;
    sVar21 = CC4;
    if (uVar15 < 0x4000) {
      DAT_00f906 = 0;
      CC4 = uVar15 * 4 + sVar21;
      uVar15 = CCM1;
      CCM1 = uVar15 & 0xfff2 | 0xf;
      DAT_00f55a = 0x10;
    }
    else {
      DAT_00f906 = uVar15 + 0xc400;
      CC4 = sVar21 + -0x1000;
      uVar15 = CCM1;
      CCM1 = uVar15 & 0xfff1 | 0xf;
    }
    break;
  case 0x17:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x18:
    DAT_00f906 = 0;
    uVar15 = P2;
    P2 = uVar15 | 0x10;
    uVar15 = CC4IC;
    CC4IC = uVar15 & 0xff7f;
    break;
  case 0x19:
    DAT_00e3e8 = 0;
  case 0x27:
  case 0x29:
  case 0x2f:
  case 0x31:
    DAT_00e3e9 = 0;
    DAT_00e3ea = 0;
    DAT_00e3eb = 0;
    DAT_00e3ec = 0;
    DAT_00e3ed = 0;
    DAT_00e3ee = 0;
    v_wdm_state = 0xcf;
LAB_0e759a:
    bVar13 = v_wdm_srst_cnt;
    if ((bVar13 != 0) && (bVar13 < 8)) {
      cVar12 = DAT_00e3e3;
      if (cVar12 == -1) {
        uVar15 = v_crc_flags;
        if ((((uVar15 & 0x20) != 0) && (uVar15 = v_crc_flags, (uVar15 & 1) != 0)) &&
           (uVar15 = v_crc_flags, (uVar15 & 0x400) != 0)) {
          DAT_00e3e3 = 0;
          cVar12 = v_wdm_srst_cnt;
          v_wdm_srst_cnt = cVar12 + -1;
          uVar14 = v_wdm_srst_cnt;
          sys_pair8_write(0xe7d7,0xe7db,uVar14);
        }
      }
      else {
        cVar12 = DAT_00e3e3;
        DAT_00e3e3 = cVar12 + '\x01';
      }
    }
    cVar12 = v_wdm_state;
    if (cVar12 == ';') {
      uVar15 = v_mon_wdm_flags;
      v_mon_wdm_flags = uVar15 & 0xfffb;
      DAT_00e3e7 = 0x3b;
      uVar14 = v_wdm_last_fault;
      DAT_00e3e8 = uVar14;
      uVar14 = v_wdm_srst_cnt;
      DAT_00e3e9 = uVar14;
      cVar12 = DAT_00e3e6;
      if (cVar12 != -1) {
        DAT_00e3e6 = cVar12 + '\x01';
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
    bVar13 = v_wdm_srst_cnt;
    if (bVar13 < 2) {
      uVar15 = v_mon_wdm_flags;
      if ((uVar15 & 1) == 0) {
        uVar15 = v_mon_wdm_flags;
        v_mon_wdm_flags = uVar15 & 0xffef;
      }
    }
    else if (bVar13 < 8) {
      bVar13 = DAT_00e3e4;
      if (bVar13 < 0x33) {
        DAT_00e3e4 = bVar13 + 1;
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
    uVar14 = sys_wdm_frame_xor(0xe3e7);
    DAT_00e3ef = uVar14;
    uVar15 = sys_wdm_spi_kick();
    return uVar15;
  default:
    goto LAB_0ec670;
  case 0x1b:
    return in_r4;
  case 0x1c:
  case 0x1e:
code_r0x0ec544:
    cVar12 = T0._0_1_;
    bVar13 = cVar12 - 0x3f;
    if ((char)bVar13 < '\0') {
      bVar13 = cVar12 + 9;
    }
    if (bVar13 < 0x3d) {
      uVar15 = CCM1;
      CCM1 = uVar15 | 0xf0;
      bVar13 = v_inj_start_tooth + 0x3f;
      if (0x48 < bVar13) {
        bVar13 = v_inj_start_tooth - 9;
      }
      CC5 = (ushort)bVar13;
      uVar15 = CC5IC;
      CC5IC = uVar15 & 0xff7f;
      uVar15 = CCM1;
      CCM1 = uVar15 & 0xff9f | 0xf0;
      cVar12 = T0._0_1_;
      bVar13 = -('?' - cVar12);
      if ((char)bVar13 < '\0') {
        bVar13 = bVar13 + 0x48;
      }
      if (v_inj_start_tooth <= bVar13) {
        uVar15 = CC5IC;
        CC5IC = uVar15 | 0x80;
      }
    }
    else {
      v_inj_cyl_state = 0;
    }
    goto LAB_0ec670;
  case 0x1d:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x1f:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x20:
    uVar15 = DAT_00fda2;
    if ((uVar15 & 0x2000) != 0) {
      uVar18 = T0;
      bVar13 = (char)uVar18 - 0x27;
      if ((char)bVar13 < '\0') {
        bVar13 = (char)uVar18 + 0x21;
      }
      uVar15 = DAT_00fda2;
      if (((uVar15 & 0x1000) != 0) || (0x17 < bVar13)) {
        uVar15 = DAT_00fda2;
        DAT_00fda2 = uVar15 | 0x1000;
        if (v_inj_start_tooth <= (byte)(bVar13 - 0x18)) {
          uVar15 = CCM1;
          CCM1 = uVar15 | 0xf0;
          uVar15 = CC5IC;
          CC5IC = uVar15 | 0x80;
          goto LAB_0ec670;
        }
      }
    }
  case 0x22:
    uVar15 = v_inj_pulse_req;
    uVar19 = v_inj_pulse_req;
    if (in_r4 != uVar19 && uVar15 <= in_r4) {
      __atomic(2);
      uVar15 = CCM1;
      CCM1 = uVar15 | 0xf0;
      sVar21 = T1;
      uVar15 = CC5IC;
      if ((uVar15 & 0x80) == 0) {
        uVar15 = P2;
        P2 = uVar15 & 0xffdf;
        sVar16 = CC5;
        CC5 = sVar16 - sVar21;
        sVar17 = v_inj_pulse_req;
        uVar15 = CC5;
        sVar16 = uVar15 - (in_r4 - sVar17);
        CC5 = sVar16;
        if (sVar16 == 0 || uVar15 < in_r4 - sVar17) {
          sVar21 = CC5;
          in_r4 = in_r4 - sVar21;
          uVar15 = P2;
          P2 = uVar15 | 0x20;
          uVar15 = CC5IC;
          CC5IC = uVar15 | 0x80;
        }
        else {
          in_r4 = v_inj_pulse_req;
          uVar15 = CC5;
          sVar16 = CC5;
          CC5 = sVar16 + sVar21;
          uVar19 = CCM1;
          CCM1 = uVar19 & 0xff2f | 0xf0;
          if ((uVar15 & 0x8000) == 0) {
            sVar16 = CC5;
            sVar21 = T1;
            if ((sVar16 == sVar21) || (sVar16 - sVar21 < 0)) {
              uVar15 = CCM1;
              CCM1 = uVar15 | 0xf0;
              uVar15 = P2;
              P2 = uVar15 | 0x20;
              uVar15 = CC5IC;
              CC5IC = uVar15 | 0x80;
            }
          }
        }
      }
    }
    goto LAB_0ec670;
  case 0x21:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x23:
  case 0x2d:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x25:
    goto code_r0x0e26c6;
  case 0x26:
    uVar19 = v_inj_pulse_req;
    uVar15 = uVar19 - in_r4;
    if (uVar15 != 0 && in_r4 <= uVar19) {
      uVar19 = DAT_00f8da;
      uVar23 = DAT_00f8da;
      if (uVar15 != uVar23 && uVar19 <= uVar15) {
        v_inj_cyl_state = 8;
        in_r4 = v_inj_pulse_req;
        uVar19 = v_inj_dead_time;
        puVar9 = (undefined1 *)(uVar15 + uVar19);
        if (CARRY2(uVar15,uVar19)) {
          puVar9 = (undefined1 *)0xffff;
        }
        __atomic(2);
        uVar15 = P2;
        P2 = uVar15 & 0xffdf;
        uVar18 = T1;
        CC5 = uVar18;
        sVar21 = CC5;
        CC5 = puVar9 + sVar21;
        uVar15 = CCM1;
        CCM1 = uVar15 & 0xff2f | 0xf0;
        if (((ushort)puVar9 & 0x8000) == 0) {
          sVar21 = T1;
          sVar16 = CC5;
          if ((sVar21 - sVar16 & 0x8000U) == 0) {
            uVar15 = CCM1;
            CCM1 = uVar15 | 0xf0;
            uVar15 = P2;
            P2 = uVar15 | 0x20;
            uVar15 = CC5IC;
            CC5IC = uVar15 | 0x80;
          }
        }
      }
    }
    goto LAB_0ec670;
  case 0x2b:
    goto code_r0x0e1cc6;
  case 0x2c:
    uVar18 = DAT_00fda2;
    uVar5 = DAT_00fda2;
    if ((bool)(((byte)((ushort)uVar18 >> 8) & 0x20 & (byte)((ushort)uVar5 >> 8) & 0x20) >> 5)) {
      uVar18 = T0;
      bVar13 = (char)uVar18 - 0x27;
      if ((char)bVar13 < '\0') {
        bVar13 = (char)uVar18 + 0x21;
      }
      if (0x18 < bVar13) {
        uVar15 = DAT_00fda2;
        DAT_00fda2 = uVar15 & 0xdfff;
        v_inj_cyl_state = 2;
        goto code_r0x0ec544;
      }
    }
LAB_0ec670:
    bVar13 = v_inj_cut_mask;
    if ((bVar13 & 2) == 0) {
                    /* WARNING: Could not recover jumptable at 0x0ec682. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      uVar15 = (*(code *)((uint3)*(ushort *)((uint3)DAT_00f558 + 0x90ba8) | 0xe0000))();
      return uVar15;
    }
    goto LAB_0ec7d6;
  case 0x33:
  case 0x47:
    goto code_r0x0ed6c6;
  case 0x34:
  case 0x3e:
  case 0x42:
  case 0x44:
  case 0x48:
  case 0x4a:
  case 0x4c:
    goto LAB_0ec7d6;
  case 0x35:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x36:
  case 0x38:
code_r0x0ec6ac:
    cVar12 = T0._0_1_;
    bVar13 = cVar12 - 9;
    if ((char)bVar13 < '\0') {
      bVar13 = cVar12 + 0x3f;
    }
    if (bVar13 < 0x3d) {
      uVar15 = CCM1;
      CCM1 = uVar15 & 0xf0ff;
      bVar13 = v_inj_start_tooth;
      goto code_r0x0ec6ca;
    }
    DAT_00f558 = 0;
    goto LAB_0ec7d6;
  case 0x37:
    uVar19 = DAT_00f968;
    in_r4 = (ushort)v_cam_in_tooth * 0x10 +
            (short)(CONCAT22(uVar15 >> 0xc,in_r4 << 4) / (uint)uVar19);
    v_cam_in_angle = in_r4;
  case 0xcb:
    uVar15 = v_crk_sync_flags;
    v_crk_sync_flags = uVar15 | 0x2000;
    return in_r4;
  case 0x39:
    goto code_r0x0e04c6;
  case 0x3a:
    uVar15 = DAT_00fda2;
    if ((uVar15 & 0x8000) != 0) {
      uVar18 = T0;
      bVar13 = (char)uVar18 - 0x39;
      if ((char)bVar13 < '\0') {
        bVar13 = (char)uVar18 + 0xf;
      }
      uVar15 = DAT_00fda2;
      if (((uVar15 & 0x4000) != 0) || (0x17 < bVar13)) {
        uVar15 = DAT_00fda2;
        DAT_00fda2 = uVar15 | 0x4000;
        if (v_inj_start_tooth <= (byte)(bVar13 - 0x18)) {
          uVar15 = CCM1;
          CCM1 = uVar15 & 0xf0ff;
          uVar15 = CC6IC;
          CC6IC = uVar15 | 0x80;
          goto LAB_0ec7d6;
        }
      }
    }
  case 0x3c:
    uVar15 = v_inj_pulse_req;
    uVar19 = v_inj_pulse_req;
    if (in_r5 != uVar19 && uVar15 <= in_r5) {
      __atomic(2);
      uVar15 = CCM1;
      CCM1 = uVar15 & 0xf0ff;
      sVar21 = T1;
      uVar15 = CC6IC;
      if ((uVar15 & 0x80) == 0) {
        uVar15 = P2;
        P2 = uVar15 & 0xffbf;
        sVar16 = CC6;
        CC6 = sVar16 - sVar21;
        sVar17 = v_inj_pulse_req;
        uVar15 = CC6;
        sVar16 = uVar15 - (in_r5 - sVar17);
        CC6 = sVar16;
        if (sVar16 == 0 || uVar15 < in_r5 - sVar17) {
          uVar15 = P2;
          P2 = uVar15 | 0x40;
          uVar15 = CC6IC;
          CC6IC = uVar15 | 0x80;
        }
        else {
          uVar15 = CC6;
          sVar16 = CC6;
          CC6 = sVar16 + sVar21;
          uVar19 = CCM1;
          CCM1 = uVar19 & 0xf0ff | 0xd00;
          if ((uVar15 & 0x8000) == 0) {
            sVar16 = CC6;
            sVar21 = T1;
            if ((sVar16 == sVar21) || (sVar16 - sVar21 < 0)) {
              uVar15 = CCM1;
              CCM1 = uVar15 & 0xf0ff;
              uVar15 = P2;
              P2 = uVar15 | 0x40;
              uVar15 = CC6IC;
              CC6IC = uVar15 | 0x80;
            }
          }
        }
      }
    }
    goto LAB_0ec7d6;
  case 0x3b:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x3d:
  case 0x41:
  case 0x43:
  case 0x49:
  case 0x4b:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x3f:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x40:
    uVar19 = v_inj_pulse_req;
    uVar15 = uVar19 - in_r5;
    if (uVar15 != 0 && in_r5 <= uVar19) {
      uVar19 = DAT_00f8da;
      uVar23 = DAT_00f8da;
      if (uVar15 != uVar23 && uVar19 <= uVar15) {
        DAT_00f558 = 8;
        uVar19 = v_inj_dead_time;
        puVar9 = (undefined1 *)(uVar15 + uVar19);
        if (CARRY2(uVar15,uVar19)) {
          puVar9 = (undefined1 *)0xffff;
        }
        __atomic(2);
        uVar15 = P2;
        P2 = uVar15 & 0xffbf;
        uVar18 = T1;
        CC6 = uVar18;
        sVar21 = CC6;
        CC6 = puVar9 + sVar21;
        uVar15 = CCM1;
        CCM1 = uVar15 & 0xf0ff | 0xd00;
        if (((ushort)puVar9 & 0x8000) == 0) {
          sVar21 = T1;
          sVar16 = CC6;
          if ((sVar21 - sVar16 & 0x8000U) == 0) {
            uVar15 = CCM1;
            CCM1 = uVar15 & 0xf0ff;
            uVar15 = P2;
            P2 = uVar15 | 0x40;
            uVar15 = CC6IC;
            CC6IC = uVar15 | 0x80;
          }
        }
      }
    }
    goto LAB_0ec7d6;
  case 0x45:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x46:
    uVar18 = DAT_00fda2;
    uVar5 = DAT_00fda2;
    if ((bool)((byte)((byte)((ushort)uVar18 >> 8) & (byte)((ushort)uVar5 >> 8)) >> 7)) {
      uVar18 = T0;
      bVar13 = (char)uVar18 - 0x39;
      if ((char)bVar13 < '\0') {
        bVar13 = (char)uVar18 + 0xf;
      }
      if (0x18 < bVar13) {
        uVar15 = DAT_00fda2;
        DAT_00fda2 = uVar15 & 0x7fff;
        DAT_00f558 = 2;
        goto code_r0x0ec6ac;
      }
    }
    goto LAB_0ec7d6;
  case 0x4d:
  case 0x61:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x4e:
  case 0x58:
  case 0x5c:
  case 0x5e:
  case 0x62:
  case 100:
  case 0x66:
    goto LAB_0ec93a;
  case 0x4f:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x50:
  case 0x52:
code_r0x0ec810:
    cVar12 = T0._0_1_;
    bVar13 = cVar12 - 0x1b;
    if ((char)bVar13 < '\0') {
      bVar13 = cVar12 + 0x2d;
    }
    if (bVar13 < 0x3d) {
      uVar15 = CCM0;
      CCM0 = uVar15 | 0xf0;
      bVar13 = v_inj_start_tooth + 0x1b;
      if (0x48 < bVar13) {
        bVar13 = v_inj_start_tooth - 0x2d;
      }
      CC1 = (ushort)bVar13;
      uVar15 = CC1IC;
      CC1IC = uVar15 & 0xff7f;
      uVar15 = CCM0;
      CCM0 = uVar15 & 0xff9f | 0xf0;
      cVar12 = T0._0_1_;
      bVar13 = -('\x1b' - cVar12);
      if ((char)bVar13 < '\0') {
        bVar13 = bVar13 + 0x48;
      }
      if (v_inj_start_tooth <= bVar13) {
        uVar15 = CC1IC;
        CC1IC = uVar15 | 0x80;
      }
    }
    else {
      DAT_00f559 = 0;
    }
    goto LAB_0ec93a;
  case 0x51:
    goto code_r0x0e10c8;
  case 0x53:
    DAT_00f518 = 0x90;
    DAT_00f519 = (byte)param_1 & 0xf | 0x20;
    DAT_00f51a = (byte)((param_1 & 0xf0) >> 4) | 0x30;
    bVar13 = (byte)(param_1 >> 8);
    DAT_00f51b = bVar13 & 0xf | 0x40;
    DAT_00f51c = bVar13 >> 4 | 0x50;
    uVar15 = v_mon_wdm_flags;
    if ((char)((uVar15 & 4) >> 2) == '\x01') {
      DAT_00f51d = DAT_00f508 >> 4 | 0xa0;
      uVar15 = (ushort)DAT_00f51d;
      DAT_00f51e = 0xb0;
      DAT_00f525 = 7;
    }
    else if (DAT_00f50a == 'd') {
      DAT_00f50a = '\0';
      DAT_00f51d = 0xb0;
      DAT_00f51e = 0xdf;
      DAT_00f51f = 0xcf;
      DAT_00f520 = 0xef;
      DAT_00f521 = 0xff;
      DAT_00f522 = 0xb0;
      uVar15 = 0xb;
      DAT_00f525 = 0xb;
    }
    else if (DAT_00f509 < 0xd) {
      uVar15 = 0xb0;
      DAT_00f51d = 0xb0;
      DAT_00f525 = 6;
    }
    else {
      DAT_00f509 = 0;
      DAT_00f51d = DAT_00f508 & 0xf | 0x10;
      DAT_00f51e = DAT_00f508 >> 4 | 0xa0;
      uVar15 = (ushort)DAT_00f51e;
      DAT_00f51f = 0x70;
      DAT_00f520 = 0xb0;
      DAT_00f525 = 9;
    }
    uVar19 = v_ssc_job_flags;
    v_ssc_job_flags = uVar19 & 0xffdf;
    uVar19 = v_ssc_job_flags;
    v_ssc_job_flags = uVar19 | 0x2000;
    __atomic(2);
    uVar19 = DAT_00fd98;
    if ((uVar19 & 0x800) == 0) {
      uVar19 = SSCTIC;
      SSCTIC = uVar19 & 0xff3f | 0xc0;
    }
    return uVar15;
  case 0x54:
    uVar15 = DAT_00fda4;
    if ((uVar15 & 2) != 0) {
      uVar18 = T0;
      bVar13 = (char)uVar18 - 3;
      if ((char)bVar13 < '\0') {
        bVar13 = (char)uVar18 + 0x45;
      }
      uVar15 = DAT_00fda4;
      if (((uVar15 & 1) != 0) || (0x17 < bVar13)) {
        uVar15 = DAT_00fda4;
        DAT_00fda4 = uVar15 | 1;
        if (v_inj_start_tooth <= (byte)(bVar13 - 0x18)) {
          uVar15 = CCM0;
          CCM0 = uVar15 | 0xf0;
          uVar15 = CC1IC;
          CC1IC = uVar15 | 0x80;
          goto LAB_0ec93a;
        }
      }
    }
  case 0x56:
    uVar15 = v_inj_pulse_req;
    uVar19 = v_inj_pulse_req;
    if (unaff_r6 != uVar19 && uVar15 <= unaff_r6) {
      __atomic(2);
      uVar15 = CCM0;
      CCM0 = uVar15 | 0xf0;
      sVar21 = T1;
      uVar15 = CC1IC;
      if ((uVar15 & 0x80) == 0) {
        uVar15 = P2;
        P2 = uVar15 & 0xfffd;
        sVar16 = CC1;
        CC1 = sVar16 - sVar21;
        sVar17 = v_inj_pulse_req;
        uVar15 = CC1;
        sVar16 = uVar15 - (unaff_r6 - sVar17);
        CC1 = sVar16;
        if (sVar16 == 0 || uVar15 < unaff_r6 - sVar17) {
          uVar15 = P2;
          P2 = uVar15 | 2;
          uVar15 = CC1IC;
          CC1IC = uVar15 | 0x80;
        }
        else {
          uVar15 = CC1;
          sVar16 = CC1;
          CC1 = sVar16 + sVar21;
          uVar19 = CCM0;
          CCM0 = uVar19 & 0xff2f | 0xf0;
          if ((uVar15 & 0x8000) == 0) {
            sVar16 = CC1;
            sVar21 = T1;
            if ((sVar16 == sVar21) || (sVar16 - sVar21 < 0)) {
              uVar15 = CCM0;
              CCM0 = uVar15 | 0xf0;
              uVar15 = P2;
              P2 = uVar15 | 2;
              uVar15 = CC1IC;
              CC1IC = uVar15 | 0x80;
            }
          }
        }
      }
    }
    goto LAB_0ec93a;
  case 0x55:
    while ((in_r4 - unaff_r9 < 0x2ee && (uVar15 = v_ssc_job_flags, (uVar15 & 0x2000) != 0))) {
      in_r4 = T1;
    }
    uVar15 = PSW;
    PSW = uVar15 & 0xf7ff;
    sys_rst_fallback_clear();
    uVar15 = v_ram_blk_csum;
    v_ram_blk_csum = ~uVar15;
    return ~uVar15;
  case 0x57:
  case 0x5b:
    while( true ) {
      param_3 = param_3 + 10;
      in_r4 = 1 << param_2;
      param_4 = param_4 | in_r4;
      param_1 = param_1 + 1;
code_r0x0e3ad4:
      if (4 < param_1) break;
      param_2 = (*(short *)((uint3)(param_3 + 4U & 0x3fff) + 0xf0000) + 0x11f0U & 0xf0) >> 4;
      *(short *)((int3)&DAT_00e51a + (uint3)(param_2 << 1)) = param_3;
    }
    DAT_00e518 = param_4;
    v_can2_hw_state = 0;
    return in_r4;
  case 0x59:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x5a:
    uVar19 = v_inj_pulse_req;
    uVar15 = uVar19 - unaff_r6;
    if (uVar15 != 0 && unaff_r6 <= uVar19) {
      uVar19 = DAT_00f8da;
      uVar23 = DAT_00f8da;
      if (uVar15 != uVar23 && uVar19 <= uVar15) {
        DAT_00f559 = 8;
        uVar19 = v_inj_dead_time;
        puVar9 = (undefined1 *)(uVar15 + uVar19);
        if (CARRY2(uVar15,uVar19)) {
          puVar9 = (undefined1 *)0xffff;
        }
        __atomic(2);
        uVar15 = P2;
        P2 = uVar15 & 0xfffd;
        uVar18 = T1;
        CC1 = uVar18;
        sVar21 = CC1;
        CC1 = puVar9 + sVar21;
        uVar15 = CCM0;
        CCM0 = uVar15 & 0xff2f | 0xf0;
        if (((ushort)puVar9 & 0x8000) == 0) {
          sVar21 = T1;
          sVar16 = CC1;
          if ((sVar21 - sVar16 & 0x8000U) == 0) {
            uVar15 = CCM0;
            CCM0 = uVar15 | 0xf0;
            uVar15 = P2;
            P2 = uVar15 | 2;
            uVar15 = CC1IC;
            CC1IC = uVar15 | 0x80;
          }
        }
      }
    }
    goto LAB_0ec93a;
  case 0x5d:
  case 99:
  case 0x65:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x5f:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x60:
    uVar15 = DAT_00fda4;
    uVar19 = DAT_00fda4;
    if ((bool)((byte)((uVar15 & 2) >> 1) & (byte)((uVar19 & 2) >> 1))) {
      uVar18 = T0;
      bVar13 = (char)uVar18 - 3;
      if ((char)bVar13 < '\0') {
        bVar13 = (char)uVar18 + 0x45;
      }
      if (0x18 < bVar13) {
        uVar15 = DAT_00fda4;
        DAT_00fda4 = uVar15 & 0xfffd;
        DAT_00f559 = 2;
        goto code_r0x0ec810;
      }
    }
    goto LAB_0ec93a;
  case 0x67:
  case 0x7b:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x68:
  case 0x72:
  case 0x76:
  case 0x78:
  case 0x7c:
  case 0x7e:
  case 0x80:
    goto LAB_0ecaa4;
  case 0x69:
    DAT_00e3c8 = uVar14;
    v_mon_flow_aux6 = 3;
    v_mon_flow_aux7 = 3;
    bVar13 = DAT_00e3ce;
    DAT_00e3cf = ~bVar13;
    uVar15 = sys_l2_romtest_init();
    return uVar15;
  case 0x6a:
  case 0x6c:
    goto code_r0x0ec978;
  case 0x6b:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x6d:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x6e:
    uVar15 = DAT_00fda4;
    if ((uVar15 & 8) != 0) {
      uVar18 = T0;
      bVar13 = (char)uVar18 - 0x15;
      if ((char)bVar13 < '\0') {
        bVar13 = (char)uVar18 + 0x33;
      }
      uVar15 = DAT_00fda4;
      if (((uVar15 & 4) != 0) || (0x17 < bVar13)) {
        uVar15 = DAT_00fda4;
        DAT_00fda4 = uVar15 | 4;
        if (v_inj_start_tooth <= (byte)(bVar13 - 0x18)) {
          uVar15 = CCM1;
          CCM1 = uVar15 | 0xf;
          uVar15 = CC4IC;
          CC4IC = uVar15 | 0x80;
          return in_r4;
        }
      }
    }
  case 0x70:
    puVar9 = (undefined1 *)v_inj_pulse_req;
    puVar10 = (undefined1 *)v_inj_pulse_req;
    if (unaff_r7 == puVar10 || unaff_r7 < puVar9) {
      return in_r4;
    }
    __atomic(2);
    uVar15 = CCM1;
    CCM1 = uVar15 | 0xf;
    sVar21 = T1;
    uVar15 = CC4IC;
    if ((uVar15 & 0x80) != 0) {
      return in_r4;
    }
    uVar15 = P2;
    P2 = uVar15 & 0xffef;
    sVar16 = CC4;
    CC4 = sVar16 - sVar21;
    sVar17 = v_inj_pulse_req;
    uVar15 = CC4;
    sVar16 = uVar15 - ((short)unaff_r7 - sVar17);
    CC4 = sVar16;
    if (sVar16 == 0 || uVar15 < (ushort)((short)unaff_r7 - sVar17)) {
      uVar18 = CC4;
      uVar15 = P2;
      P2 = uVar15 | 0x10;
      uVar15 = CC4IC;
      CC4IC = uVar15 | 0x80;
      return in_r4;
    }
    uVar15 = CC4;
    sVar16 = CC4;
    CC4 = sVar16 + sVar21;
    uVar19 = CCM1;
    CCM1 = uVar19 & 0xfff2 | 0xf;
    if ((uVar15 & 0x8000) != 0) {
      return in_r4;
    }
    sVar16 = CC4;
    sVar21 = T1;
    if ((sVar16 != sVar21) && (-1 < sVar16 - sVar21)) {
      return in_r4;
    }
    uVar15 = CCM1;
    CCM1 = uVar15 | 0xf;
    uVar15 = P2;
    P2 = uVar15 | 0x10;
    uVar15 = CC4IC;
    CC4IC = uVar15 | 0x80;
    return in_r4;
  case 0x6f:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x71:
  case 0x75:
  case 0x77:
  case 0x7d:
  case 0x7f:
    uVar15 = v_crk_t5_ovf;
    uVar19 = CAPREL;
    if (((uVar19 & 0x8000) != 0) && (uVar23 = T5, (uVar23 & 0x8000) == 0)) {
      do {
        uVar15 = T5IC;
      } while ((uVar15 & 0x80) != 0);
      sVar21 = v_crk_t5_ovf;
      uVar15 = sVar21 - 1;
    }
    uVar23 = Ram00f99c;
    sVar21 = uVar19 - uVar23;
    Ram00f99c = uVar19;
    sVar16 = Ram00f99e;
    Ram00f99e = uVar15;
    if (uVar15 - sVar16 != (ushort)(uVar19 < uVar23)) {
      sVar21 = -1;
      uVar19 = DAT_00fda8;
      DAT_00fda8 = uVar19 | 0x200;
      uVar19 = DAT_00fda8;
      DAT_00fda8 = uVar19 | 0x400;
    }
    Ram00f9ba = sVar21;
    uVar18 = Ram00f9ba;
    DAT_00f9b4 = uVar18;
    uVar18 = DAT_00fda8;
    uVar19 = DAT_00fda8;
    uVar23 = DAT_00fda8;
    DAT_00fda8 = uVar23 & 0xffbf | ((uVar19 & 0x200) >> 9) << 6;
    uVar19 = DAT_00fda8;
    DAT_00fda8 = uVar19 & 0xfdff;
    uVar18 = DAT_00fda8;
    uVar19 = DAT_00fda8;
    uVar23 = DAT_00fda8;
    DAT_00fda8 = uVar23 & 0xff7f | ((uVar19 & 0x400) >> 10) << 7;
    uVar19 = DAT_00fda8;
    DAT_00fda8 = uVar19 & 0xfbff;
    uVar23 = v_sched_evt_ovf;
    uVar19 = v_os_event_pend;
    uVar4 = v_sched_evt_ovf;
    v_sched_evt_ovf = uVar4 & 0xff7f | uVar23 & 0x80 | uVar19 & 0x80;
    uVar18 = v_os_event_pend;
    uVar23 = v_sched_evt_en;
    uVar19 = v_os_event_pend;
    v_os_event_pend = uVar19 & 0xff7f | uVar23 & 0x80;
    return uVar15;
  case 0x73:
    sVar21 = DAT_00f9ce;
    if (sVar21 == 0) {
      if (*(char *)((uint3)(unaff_r8 & 0x3fff) + 0xf0000) == '\x18') {
        DAT_00f9d4 = 0xf575;
        uVar15 = DAT_00f9d4;
        sVar21 = DAT_00f9d4;
        DAT_00f9d4 = sVar21 + 1;
        *(undefined1 *)((uint3)(uVar15 & 0x3fff) + 0xf0000) = 0;
        DAT_00f9ce = 0x20;
      }
      else {
        DAT_00f574 = DAT_00f574 + '\x01';
      }
    }
    else if (sVar21 == 0x20) {
      cVar12 = *(char *)((uint3)(unaff_r8 & 0x3fff) + 0xf0000);
      if (cVar12 == '\x19') {
        DAT_00f9ce = 0;
      }
      else if (cVar12 == '\x16') {
        if (*(char *)((uint3)(unaff_r8 + 2 & 0x3fff) + 0xf0000) == '\0') {
          DAT_00f9ce = 0x30;
        }
        else {
          DAT_00f574 = DAT_00f574 + '\x01';
        }
      }
      else if (cVar12 == '\x17') {
        DAT_00f9d4 = 0xf575;
        DAT_00f9d6 = unaff_r8 + 2;
        uVar19 = DAT_00f9d6;
        sVar21 = DAT_00f9d6;
        DAT_00f9d6 = sVar21 + 1;
        uVar15 = DAT_00f9d4;
        sVar21 = DAT_00f9d4;
        DAT_00f9d4 = sVar21 + 1;
        *(undefined1 *)((uint3)(uVar15 & 0x3fff) + 0xf0000) =
             *(undefined1 *)((uint3)(uVar19 & 0x3fff) + 0xf0000);
      }
      else if (cVar12 == '\"') {
        cVar12 = *(char *)((uint3)(unaff_r8 + 2 & 0x3fff) + 0xf0000);
        if (cVar12 == '\x03') {
          can_nm_busoff_cb(3);
          DAT_00f9d0 = 0x32;
          can_drv_process(0xf9d0);
        }
        else if (cVar12 == '\0') {
          can_nm_busoff_cb(0);
        }
        else if (cVar12 == '\x02') {
          can_nm_busoff_cb(2);
        }
        else if (cVar12 == '\x01') {
          can_nm_busoff_cb(1);
        }
        else {
          DAT_00f574 = DAT_00f574 + '\x01';
        }
      }
      else if (cVar12 == '0') {
        if (((ushort)*(byte *)((uint3)(*(byte *)((uint3)(unaff_r8 + 3 & 0x3fff) + 0xf0000) >> 3) +
                              0xf575) &
            1 << (*(byte *)((uint3)(unaff_r8 + 3 & 0x3fff) + 0xf0000) & 7)) != 0) {
          can_nm_noop_cb();
        }
      }
      else {
        DAT_00f574 = DAT_00f574 + '\x01';
      }
    }
    else if (sVar21 == 0x30) {
      cVar12 = *(char *)((uint3)(unaff_r8 & 0x3fff) + 0xf0000);
      if (cVar12 == '\x19') {
        DAT_00f9ce = 0;
      }
      else if (cVar12 == '\x16') {
        if (*(char *)((uint3)(unaff_r8 + 2 & 0x3fff) + 0xf0000) == '\0') {
          DAT_00f9ce = 0x20;
        }
        else {
          DAT_00f574 = DAT_00f574 + '\x01';
        }
      }
      else if (cVar12 == '\x17') {
        DAT_00f9d4 = 0xf575;
        DAT_00f9d6 = unaff_r8 + 2;
        uVar19 = DAT_00f9d6;
        sVar21 = DAT_00f9d6;
        DAT_00f9d6 = sVar21 + 1;
        uVar15 = DAT_00f9d4;
        sVar21 = DAT_00f9d4;
        DAT_00f9d4 = sVar21 + 1;
        *(undefined1 *)((uint3)(uVar15 & 0x3fff) + 0xf0000) =
             *(undefined1 *)((uint3)(uVar19 & 0x3fff) + 0xf0000);
      }
      else if (cVar12 == '\"') {
        cVar12 = *(char *)((uint3)(unaff_r8 + 2 & 0x3fff) + 0xf0000);
        if (cVar12 == '\x03') {
          can_nm_busoff_cb(3);
          DAT_00f9d0 = 0x29;
          can_drv_process(0xf9d0);
          DAT_00f802 = 10;
        }
        else if (cVar12 == '\0') {
          can_nm_busoff_cb(0);
        }
        else if (cVar12 == '\x02') {
          can_nm_busoff_cb(2);
        }
        else if (cVar12 == '\x01') {
          can_nm_busoff_cb(1);
        }
        else {
          DAT_00f574 = DAT_00f574 + '\x01';
        }
      }
      else if (cVar12 == '0') {
        if (((ushort)*(byte *)((uint3)(*(byte *)((uint3)(unaff_r8 + 3 & 0x3fff) + 0xf0000) >> 3) +
                              0xf575) &
            1 << (*(byte *)((uint3)(unaff_r8 + 3 & 0x3fff) + 0xf0000) & 7)) != 0) {
          can_nm_rx_ok_cb(*(undefined1 *)((uint3)(unaff_r8 + 2 & 0x3fff) + 0xf0000));
        }
      }
      else if (cVar12 == '/') {
        if (((ushort)*(byte *)((uint3)(*(byte *)((uint3)(unaff_r8 + 3 & 0x3fff) + 0xf0000) >> 3) +
                              0xf575) &
            1 << (*(byte *)((uint3)(unaff_r8 + 3 & 0x3fff) + 0xf0000) & 7)) != 0) {
          can_nm_rx_timeout_cb(*(undefined1 *)((uint3)(unaff_r8 + 2 & 0x3fff) + 0xf0000));
        }
      }
      else {
        DAT_00f574 = DAT_00f574 + '\x01';
      }
    }
    else {
      DAT_00f574 = DAT_00f574 + '\x01';
    }
    return 0;
  case 0x74:
    puVar9 = (undefined1 *)v_inj_pulse_req;
    uVar15 = (short)puVar9 - (short)unaff_r7;
    if (uVar15 == 0 || puVar9 < unaff_r7) {
      return in_r4;
    }
    uVar19 = DAT_00f8da;
    uVar23 = DAT_00f8da;
    if (uVar15 == uVar23 || uVar15 < uVar19) {
      return in_r4;
    }
    uVar19 = v_inj_dead_time;
    puVar9 = (undefined1 *)(uVar15 + uVar19);
    if (CARRY2(uVar15,uVar19)) {
      puVar9 = (undefined1 *)0xffff;
    }
    __atomic(2);
    uVar15 = P2;
    P2 = uVar15 & 0xffef;
    uVar18 = T1;
    CC4 = uVar18;
    sVar21 = CC4;
    CC4 = puVar9 + sVar21;
    uVar15 = CCM1;
    CCM1 = uVar15 & 0xfff2 | 0xf;
    if (((ushort)puVar9 & 0x8000) != 0) {
      DAT_00f55a = 8;
      return in_r4;
    }
    sVar21 = T1;
    sVar16 = CC4;
    if ((sVar21 - sVar16 & 0x8000U) != 0) {
      DAT_00f55a = 8;
      return in_r4;
    }
    uVar15 = CCM1;
    CCM1 = uVar15 | 0xf;
    uVar15 = P2;
    P2 = uVar15 | 0x10;
    uVar15 = CC4IC;
    CC4IC = uVar15 | 0x80;
    DAT_00f55a = 8;
    return in_r4;
  case 0x79:
    uVar15 = (short)&stack0xfffe << (short)&stack0xfffe |
             (ushort)&stack0xfffe >> 0x10 - (short)&stack0xfffe;
    can_memcpy_thunk(*(undefined1 *)((uint3)(in_r4 + 4 & 0x3fff) + 0xf0000));
    if ((*(char *)(uVar15 + 2) == '\0') &&
       (*(char *)((uint3)(*(short *)(uVar15 + 0xc) + 2U & 0x3fff) + 0xf0000) != '\0')) {
      uVar19 = v_sched_evt_ovf;
      uVar15 = v_os_event_pend;
      uVar23 = v_sched_evt_ovf;
      v_sched_evt_ovf = uVar23 & 0xfffb | uVar19 & 4 | uVar15 & 4;
      uVar18 = v_os_event_pend;
      uVar19 = v_sched_evt_en;
      uVar15 = v_os_event_pend;
      v_os_event_pend = uVar15 & 0xfffb | uVar19 & 4;
    }
    return (ushort)unaff_r7 & 0xff;
  case 0x7a:
    uVar15 = DAT_00fda4;
    uVar19 = DAT_00fda4;
    if (!(bool)((byte)((uVar15 & 8) >> 3) & (byte)((uVar19 & 8) >> 3))) {
      return in_r4;
    }
    uVar18 = T0;
    bVar13 = (char)uVar18 - 0x15;
    if ((char)bVar13 < '\0') {
      bVar13 = (char)uVar18 + 0x33;
    }
    if (bVar13 < 0x19) {
      return in_r4;
    }
    uVar15 = DAT_00fda4;
    DAT_00fda4 = uVar15 & 0xfff7;
    DAT_00f55a = 2;
code_r0x0ec978:
    cVar12 = T0._0_1_;
    bVar13 = cVar12 - 0x2d;
    if ((char)bVar13 < '\0') {
      bVar13 = cVar12 + 0x1b;
    }
    if (0x3c < bVar13) {
      DAT_00f55a = 0;
      return in_r4;
    }
    uVar15 = CCM1;
    CCM1 = uVar15 | 0xf;
    bVar13 = v_inj_start_tooth + 0x2d;
    if (0x48 < bVar13) {
      bVar13 = v_inj_start_tooth - 0x1b;
    }
    CC4 = (ushort)bVar13;
    uVar15 = CC4IC;
    CC4IC = uVar15 & 0xff7f;
    uVar15 = CCM1;
    CCM1 = uVar15 & 0xfff9 | 0xf;
    cVar12 = T0._0_1_;
    bVar13 = -('-' - cVar12);
    if ((char)bVar13 < '\0') {
      bVar13 = bVar13 + 0x48;
    }
    if (bVar13 < v_inj_start_tooth) {
      return in_r4;
    }
    uVar15 = CC4IC;
    CC4IC = uVar15 | 0x80;
    return in_r4;
  case 0x81:
code_r0x0ec6ca:
    bVar8 = bVar13 + 9;
    if (0x48 < bVar8) {
      bVar8 = bVar13 - 0x3f;
    }
    CC6 = (ushort)bVar8;
    uVar15 = CC6IC;
    CC6IC = uVar15 & 0xff7f;
    uVar15 = CCM1;
    CCM1 = uVar15 & 0xf0ff | 0x600;
    cVar12 = T0._0_1_;
    bVar13 = -('\t' - cVar12);
    if ((char)bVar13 < '\0') {
      bVar13 = bVar13 + 0x48;
    }
    if (v_inj_start_tooth <= bVar13) {
      uVar15 = CC6IC;
      CC6IC = uVar15 | 0x80;
    }
LAB_0ec7d6:
    bVar13 = v_inj_cut_mask;
    if ((bVar13 & 4) == 0) {
                    /* WARNING: Could not recover jumptable at 0x0ec7e8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      uVar15 = (*(code *)((uint3)*(ushort *)((uint3)DAT_00f559 + 0x90bc2) | 0xe0000))();
      return uVar15;
    }
LAB_0ec93a:
    bVar13 = v_inj_cut_mask;
    if ((bVar13 & 8) == 0) {
                    /* WARNING: Could not recover jumptable at 0x0ec94e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      uVar15 = (*(code *)((uint3)*(ushort *)((uint3)DAT_00f55a + 0x90bdc) | 0xe0000))();
      return uVar15;
    }
LAB_0ecaa4:
    return in_r4;
  case 0x82:
    sVar16 = CC15;
    sVar21 = v_crk_prev_stamp;
    puVar9 = (undefined1 *)(sVar16 - sVar21);
    sVar21 = CC15;
    if ((sVar16 == sVar21) && ((undefined1 *)0x4b < puVar9)) {
      v_crk_tooth_per_sh = puVar9;
    }
    else {
      puVar9 = (undefined1 *)v_crk_tooth_per_sh;
    }
    uVar15 = v_ign_dwell_active;
    if (0x493e < uVar15) {
      uVar15 = 0x493e;
    }
    uVar15 = (ushort)(CONCAT22(uVar15 >> 8,uVar15 << 8) / ZEXT24(puVar9));
    uVar19 = PSW;
    if (((uVar19 & 4) != 0) || (0x11ff < uVar15)) {
      uVar15 = 0x1200;
    }
    bVar13 = (byte)((in_r4 + 0x1400) - uVar15 >> 8);
    if (in_r4 + 0x1400 < uVar15) {
      bVar13 = 0;
    }
    sVar21 = CC12;
    puVar9 = (undefined1 *)(sVar21 - in_r5);
    if ((short)puVar9 < 0) {
      puVar9 = puVar9 + 0x48;
    }
    bVar8 = bVar13 - (byte)puVar9;
    if (bVar8 != 0 && (byte)puVar9 <= bVar13) {
      sVar21 = CC12;
      sVar16 = CC12;
      if (bVar8 < 10) {
        uVar15 = v_crk_sync_flags;
        if ((uVar15 & 0x8000) == 0) {
          uVar19 = (ushort)bVar8;
          uVar15 = sVar16 + uVar19;
          v_ign_coil14_state = 2;
        }
        else {
          uVar19 = 1;
          uVar15 = sVar16 + 1;
          v_ign_coil14_state = 0x10;
        }
      }
      else {
        v_ign_coil14_state = 0;
        uVar19 = 10;
        uVar15 = sVar16 + 10;
      }
      if (0x48 < uVar15) {
        uVar15 = uVar15 - 0x48;
      }
      CC12 = uVar15;
      uVar15 = CCM3;
      CCM3 = uVar15 & 0xfff9 | 0xf;
      sVar16 = T0;
      uVar15 = -(sVar21 - sVar16);
      if ((short)uVar15 < 0) {
        uVar15 = uVar15 + 0x48;
      }
      if (uVar15 < uVar19) {
        return in_r4;
      }
      uVar15 = CC12IC;
      CC12IC = uVar15 | 0x80;
      return in_r4;
    }
    goto code_r0x0ed63a;
  case 0x83:
    goto code_r0x0e3ad4;
  case 0x84:
    goto code_r0x0ed63a;
  case 0x85:
    goto code_r0x0e10d6;
  case 0x86:
    goto code_r0x0ed710;
  case 0x87:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x88:
    do {
      uVar18 = T0;
      CC12 = uVar18;
      sVar17 = CC15;
      sVar16 = CC12;
      sVar21 = T0;
    } while (sVar16 != sVar21);
    sVar21 = CC12;
    puVar9 = (undefined1 *)(sVar21 - in_r5);
    if ((short)puVar9 < 0) {
      puVar9 = puVar9 + 0x48;
    }
    if ((byte)puVar9 <= (byte)(cVar20 + 0x15U)) {
      sVar16 = CC15;
      sVar21 = v_crk_prev_stamp;
      uVar15 = sVar16 - sVar21;
      sVar21 = CC15;
      if ((sVar16 == sVar21) && (0x4b < uVar15)) {
        v_crk_tooth_per_sh = uVar15;
      }
      else {
        uVar15 = v_crk_tooth_per_sh;
      }
      if ((ushort)((uint)CONCAT11((cVar20 + 0x15U) - (byte)puVar9,uVar14) * (uint)uVar15 >> 0x10) <
          0x100) {
        uVar6 = DAT_00fe0f;
        uVar14 = MDH;
        sVar21 = CONCAT11(uVar14,uVar6);
      }
      else {
        sVar21 = -1;
      }
      CC12 = sVar21 + sVar17;
      uVar15 = DAT_00fda0;
      if ((uVar15 & 8) == 0) {
        uVar15 = CCM3;
        CCM3 = uVar15 & 0xfff2 | 0xf;
      }
      else {
        uVar15 = CCM3;
        CCM3 = uVar15 & 0xfff1 | 0xf;
      }
      sVar16 = CC12;
      sVar21 = T1;
      if ((sVar16 != sVar21) && (-1 < sVar16 - sVar21)) {
        v_ign_coil14_state = 8;
        return in_r4;
      }
    }
    uVar15 = CCM3;
    CCM3 = uVar15 | 0xf;
    uVar15 = DAT_00fda0;
    if ((uVar15 & 8) == 0) {
      __atomic(2);
      uVar18 = T1;
      CC12 = uVar18;
      uVar15 = P2;
      P2 = uVar15 & 0xefff;
    }
    else {
      uVar18 = T1;
      CC12 = uVar18;
    }
    uVar15 = CC12IC;
    CC12IC = uVar15 & 0xff7f;
  case 0x8a:
    uVar15 = P2;
    P2 = uVar15 & 0xefff;
    uVar15 = DAT_00fda0;
    if ((uVar15 & 4) != 0) {
      uVar18 = CC12;
      DAT_00f8aa = uVar18;
      uVar15 = DAT_00fda0;
      DAT_00fda0 = uVar15 & 0xfffb;
      uVar19 = (ushort)v_ign_queue_head;
      sVar21 = *(short *)(&DAT_00f8a4 + uVar19);
      uVar15 = uVar19;
      while (sVar21 != 0) {
        uVar15 = uVar15 + 2 & 3;
        uVar18 = *(undefined2 *)(&v_ign_queue_time + uVar15);
        *(undefined2 *)(&v_ign_queue_time + uVar15) = *(undefined2 *)(&v_ign_queue_time + uVar19);
        *(undefined2 *)(&v_ign_queue_time + uVar19) = uVar18;
        sVar21 = *(short *)(&DAT_00f8a4 + uVar15);
        *(undefined2 *)(&DAT_00f8a4 + uVar15) = *(undefined2 *)(&DAT_00f8a4 + uVar19);
        *(short *)(&DAT_00f8a4 + uVar19) = sVar21;
      }
      uVar18 = T1;
      *(undefined2 *)(&v_ign_queue_time + uVar19) = uVar18;
      uVar15 = CC8IC;
      CC8IC = uVar15 | 0x80;
    }
    uVar15 = DAT_00fda0;
    if (((uVar15 & 8) == 0) && (uVar15 = DAT_00fd9e, (uVar15 & 0x40) != 0)) {
      unaff_r7 = (undefined1 *)CC12;
      bRam00f53c = 0;
code_r0x0ed914:
      uVar15 = P2;
      P2 = uVar15 & 0xefff;
      uVar15 = DAT_00fd9e;
      if ((((uVar15 & 0x40) != 0) && (bRam00f53c = bRam00f53c + 1, bRam00f53c <= bRam00f52a)) &&
         (sVar21 = T1, (ushort)(sVar21 - (short)unaff_r7) < 0x57e4)) {
        bVar13 = bRam00f529;
        if (3 < bRam00f529) {
          bVar13 = 3;
        }
        cVar12 = T0._0_1_;
        bVar8 = -(cVar22 - cVar12);
        if ((char)bVar8 < '\0') {
          bVar8 = bVar8 + 0x48;
        }
        if (bVar8 < (byte)(bVar13 + 0x1c)) {
          uVar15 = DAT_00fda0;
          DAT_00fda0 = uVar15 | 0x800;
          sVar16 = CC12;
          sVar21 = Ram00f884;
          CC12 = sVar16 + sVar21;
          uVar15 = CCM3;
          CCM3 = uVar15 & 0xfff1 | 0xf;
          sVar16 = CC12;
          sVar21 = T1;
          if ((sVar16 != sVar21) && (-1 < sVar16 - sVar21)) {
            v_ign_coil14_state = 0xe;
            return in_r4;
          }
          uVar15 = CC12IC;
          CC12IC = uVar15 | 0x80;
          v_ign_coil14_state = 0xe;
          return in_r4;
        }
      }
    }
code_r0x0ed8f2:
    uVar15 = DAT_00fda0;
    DAT_00fda0 = uVar15 & 0xf7ff;
    uVar19 = DAT_00fda0;
    uVar15 = DAT_00fd9e;
    uVar23 = DAT_00fda0;
    DAT_00fda0 = uVar23 & 0xfffd | ((uVar19 & 2) >> 1 ^ (uVar15 & 0x20) >> 5) << 1;
    uVar15 = DAT_00fda0;
    DAT_00fda0 = uVar15 & 0xfff7;
    uVar15 = DAT_00fda0;
    if ((uVar15 & 2) == 0) {
      CC12 = 0x35;
    }
    else {
      CC12 = 0x11;
    }
    uVar15 = CCM3;
    CCM3 = uVar15 & 0xfff9 | 0xf;
    v_ign_coil14_state = 0;
    return in_r4;
  case 0x89:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x8b:
    goto code_r0x0e14d8;
  case 0x8c:
    goto code_r0x0ed914;
  case 0x8d:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x8e:
    goto code_r0x0ed8f2;
  case 0x8f:
    uVar18 = DP3;
    goto LAB_0e74d2;
  case 0x90:
    uVar15 = DAT_00fd9e;
    if (((uVar15 & 0x40) != 0) && (sVar21 = T1, (ushort)(sVar21 - (short)unaff_r7) < 0x57e4)) {
      bVar13 = bRam00f529;
      if (3 < bRam00f529) {
        bVar13 = 3;
      }
      cVar12 = T0._0_1_;
      bVar8 = -(cVar22 - cVar12);
      if ((char)bVar8 < '\0') {
        bVar8 = bVar8 + 0x48;
      }
      if (bVar8 < (byte)(bVar13 + 0x1c)) {
        uVar15 = P2;
        P2 = uVar15 | 0x1000;
        uVar15 = DAT_00fda0;
        DAT_00fda0 = uVar15 | 0x800;
        sVar16 = CC12;
        sVar21 = Ram00f882;
        CC12 = sVar16 + sVar21;
        uVar15 = CCM3;
        CCM3 = uVar15 & 0xfff2 | 0xf;
        sVar16 = CC12;
        sVar21 = T1;
        if ((sVar16 != sVar21) && (-1 < sVar16 - sVar21)) {
          v_ign_coil14_state = 10;
          return in_r4;
        }
        uVar15 = CC12IC;
        CC12IC = uVar15 | 0x80;
        v_ign_coil14_state = 10;
        return in_r4;
      }
    }
    uVar15 = P2;
    P2 = uVar15 & 0xefff;
    goto code_r0x0ed8f2;
  case 0x91:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x92:
    sVar16 = CC15;
    sVar21 = v_crk_prev_stamp;
    puVar9 = (undefined1 *)(sVar16 - sVar21);
    sVar21 = CC15;
    if ((sVar16 == sVar21) && ((undefined1 *)0x4b < puVar9)) {
      v_crk_tooth_per_sh = puVar9;
    }
    else {
      puVar9 = (undefined1 *)v_crk_tooth_per_sh;
    }
    uVar15 = v_ign_dwell_active;
    if (0x493e < uVar15) {
      uVar15 = 0x493e;
    }
    uVar15 = (ushort)(CONCAT22(uVar15 >> 8,uVar15 << 8) / ZEXT24(puVar9));
    uVar19 = PSW;
    if (((uVar19 & 4) != 0) || (0x11ff < uVar15)) {
      uVar15 = 0x1200;
    }
    sVar21 = CC12;
    puVar9 = (undefined1 *)(sVar21 - in_r5);
    if ((short)puVar9 < 0) {
      puVar9 = puVar9 + 0x48;
    }
    bVar13 = (byte)((in_r4 + 0x1400) - uVar15 >> 8);
    if (in_r4 + 0x1400 < uVar15) {
      bVar13 = 0;
    }
    if ((byte)puVar9 < bVar13) {
      sVar21 = CC12;
      sVar16 = CC12;
      uVar15 = sVar16 + 1;
      if (0x48 < uVar15) {
        uVar15 = sVar16 - 0x47;
      }
      CC12 = uVar15;
      uVar15 = CCM3;
      CCM3 = uVar15 & 0xfff9 | 0xf;
      sVar16 = T0;
      sVar21 = -(sVar21 - sVar16);
      if (sVar21 < 0) {
        sVar21 = sVar21 + 0x48;
      }
      if (sVar21 == 0) {
        return in_r4;
      }
      uVar15 = CC12IC;
      CC12IC = uVar15 | 0x80;
      return in_r4;
    }
code_r0x0ed63a:
    v_ign_coil14_state = '\x04';
    do {
      uVar18 = T0;
      CC12 = uVar18;
      uVar15 = CC15;
      sVar16 = CC12;
      sVar21 = T0;
    } while (sVar16 != sVar21);
    sVar16 = CC15;
    sVar21 = v_crk_prev_stamp;
    uVar19 = sVar16 - sVar21;
    sVar21 = CC15;
    if ((sVar16 == sVar21) && (0x4b < uVar19)) {
      v_crk_tooth_per_sh = uVar19;
    }
    else {
      uVar19 = v_crk_tooth_per_sh;
    }
    puVar9 = (undefined1 *)v_ign_dwell_active;
    if ((ushort)((uint)uVar19 * 0x1200 >> 0x10) < 0x100) {
      uVar7 = DAT_00fe0f;
      uVar6 = MDH;
      unaff_r7 = (undefined1 *)CONCAT11(uVar6,uVar7);
    }
    else {
      unaff_r7 = (undefined1 *)0xffff;
    }
    if ((undefined1 *)0x493e < unaff_r7) {
      unaff_r7 = (undefined1 *)0x493e;
    }
    if (puVar9 <= unaff_r7) {
      unaff_r7 = puVar9;
    }
    sVar21 = CC12;
    puVar9 = (undefined1 *)(sVar21 - in_r5);
    if ((short)puVar9 < 0) {
      puVar9 = puVar9 + 0x48;
    }
    if ((byte)puVar9 <= (byte)(cVar20 + 0x15U)) {
      if ((ushort)((uint)CONCAT11((cVar20 + 0x15U) - (byte)puVar9,uVar14) * (uint)uVar19 >> 0x10) <
          0x100) {
code_r0x0ed6c6:
        uVar6 = DAT_00fe0f;
        uVar14 = MDH;
        sVar21 = CONCAT11(uVar14,uVar6);
      }
      else {
        sVar21 = -1;
      }
      CC12 = (sVar21 - (short)unaff_r7) + uVar15;
      uVar15 = v_ign_coil_cut_lat;
      if ((uVar15 & 1) == 0) {
        uVar15 = CCM3;
        CCM3 = uVar15 & 0xfff2 | 0xf;
      }
      else {
        uVar15 = CCM3;
        CCM3 = uVar15 & 0xfff1 | 0xf;
        uVar15 = DAT_00fda0;
        DAT_00fda0 = uVar15 | 8;
      }
code_r0x0ed6e6:
      sVar16 = CC12;
      sVar21 = T1;
      if ((sVar16 != sVar21) && (-1 < sVar16 - sVar21)) {
        return in_r4;
      }
    }
    uVar15 = CCM3;
    CCM3 = uVar15 | 0xf;
    uVar15 = DAT_00fda0;
    if ((uVar15 & 8) == 0) {
      __atomic(2);
      uVar18 = T1;
      CC12 = uVar18;
      uVar15 = P2;
      P2 = uVar15 | 0x1000;
    }
    else {
      uVar18 = T1;
      CC12 = uVar18;
    }
    uVar15 = CC12IC;
    CC12IC = uVar15 & 0xff7f;
    unaff_r7 = (undefined1 *)DAT_00f88c;
code_r0x0ed710:
    v_ign_coil14_state = 6;
    uVar15 = DAT_00fda0;
    if ((uVar15 & 8) == 0) {
      uVar15 = P2;
      P2 = uVar15 | 0x1000;
      uVar15 = DAT_00fda0;
      DAT_00fda0 = uVar15 | 4;
      uVar18 = CC12;
      DAT_00f8a8 = uVar18;
      uVar18 = CC12;
      DAT_00f8ce = uVar18;
    }
    sVar21 = T1;
    puVar9 = unaff_r7 + sVar21;
    uVar15 = (ushort)DAT_00f541;
    *(undefined2 *)(&DAT_00f8a4 + uVar15) = 0;
    *(undefined1 **)(&v_ign_queue_time + uVar15) = puVar9;
    while ((byte)uVar15 != v_ign_queue_head) {
      uVar19 = uVar15 - 2 & 3;
      if (*(short *)(&v_ign_queue_time + uVar19) - (short)puVar9 < 0) goto code_r0x0ed780;
      uVar18 = *(undefined2 *)(&v_ign_queue_time + uVar19);
      *(undefined1 **)(&v_ign_queue_time + uVar19) = puVar9;
      *(undefined2 *)(&v_ign_queue_time + uVar15) = uVar18;
      uVar18 = *(undefined2 *)(&DAT_00f8a4 + uVar19);
      *(undefined2 *)(&DAT_00f8a4 + uVar19) = *(undefined2 *)(&DAT_00f8a4 + uVar15);
      *(undefined2 *)(&DAT_00f8a4 + uVar15) = uVar18;
      puVar9 = *(undefined1 **)(&v_ign_queue_time + uVar19);
      uVar15 = uVar19;
    }
    Ram00fe90 = puVar9;
    uVar15 = CCM2;
    CCM2 = uVar15 & 0xfff1 | 0xf;
    sVar16 = Ram00fe90;
    sVar21 = T1;
    if ((sVar16 == sVar21) || (sVar16 - sVar21 < 0)) {
      uVar15 = CC8IC;
      CC8IC = uVar15 | 0x80;
    }
code_r0x0ed780:
    puVar9 = (undefined1 *)DAT_00f88a;
    sVar16 = CC15;
    sVar21 = v_crk_prev_stamp;
    uVar15 = sVar16 - sVar21;
    sVar21 = CC15;
    if ((sVar16 == sVar21) && (0x4b < uVar15)) {
      v_crk_tooth_per_sh = uVar15;
    }
    else {
      uVar15 = v_crk_tooth_per_sh;
    }
    if ((ushort)((uint)uVar15 * 0x1200 >> 0x10) < 0x100) {
      uVar6 = DAT_00fe0f;
      uVar14 = MDH;
      puVar10 = (undefined1 *)CONCAT11(uVar14,uVar6);
    }
    else {
      puVar10 = (undefined1 *)0xffff;
    }
    if ((undefined1 *)0x493e < puVar10) {
      puVar10 = (undefined1 *)0x493e;
    }
    if (puVar9 <= puVar10) {
      puVar10 = puVar9;
    }
    sVar21 = CC12;
    CC12 = puVar10 + sVar21;
    uVar15 = CCM3;
    CCM3 = uVar15 & 0xfff1 | 0xf;
    sVar16 = CC12;
    sVar21 = T1;
    if ((sVar16 == sVar21) || (sVar16 - sVar21 < 0)) {
      uVar15 = CC12IC;
      CC12IC = uVar15 | 0x80;
    }
    DAT_00f541 = DAT_00f541 + 2 & 3;
    return in_r4;
  case 0x93:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x94:
    uVar15 = P2;
    P2 = uVar15 & 0xefff;
    return in_r4;
  case 0x95:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x96:
    uVar15 = P2;
    P2 = uVar15 & 0xefff;
    return in_r4;
  case 0x97:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x98:
    sVar16 = CC15;
    sVar21 = v_crk_prev_stamp;
    puVar9 = (undefined1 *)(sVar16 - sVar21);
    sVar21 = CC15;
    if ((sVar16 == sVar21) && ((undefined1 *)0x4b < puVar9)) {
      v_crk_tooth_per_sh = puVar9;
    }
    else {
      puVar9 = (undefined1 *)v_crk_tooth_per_sh;
    }
    uVar15 = v_ign_dwell_active;
    if (0x493e < uVar15) {
      uVar15 = 0x493e;
    }
    uVar15 = (ushort)(CONCAT22(uVar15 >> 8,uVar15 << 8) / ZEXT24(puVar9));
    uVar19 = PSW;
    if (((uVar19 & 4) != 0) || (0x11ff < uVar15)) {
      uVar15 = 0x1200;
    }
    bVar13 = (byte)((in_r4 + 0x1400) - uVar15 >> 8);
    if (in_r4 + 0x1400 < uVar15) {
      bVar13 = 0;
    }
    sVar21 = CC13;
    puVar9 = (undefined1 *)(sVar21 - in_r5);
    if ((short)puVar9 < 0) {
      puVar9 = puVar9 + 0x48;
    }
    bVar8 = bVar13 - (byte)puVar9;
    if (bVar8 != 0 && (byte)puVar9 <= bVar13) {
      sVar21 = CC13;
      sVar16 = CC13;
      if (bVar8 < 10) {
        uVar15 = v_crk_sync_flags;
        if ((uVar15 & 0x8000) == 0) {
          uVar19 = (ushort)bVar8;
          uVar15 = sVar16 + uVar19;
          v_ign_coil32_state = 2;
        }
        else {
          uVar19 = 1;
          uVar15 = sVar16 + 1;
          v_ign_coil32_state = 0x10;
        }
      }
      else {
        v_ign_coil32_state = 0;
        uVar19 = 10;
        uVar15 = sVar16 + 10;
      }
      if (0x48 < uVar15) {
        uVar15 = uVar15 - 0x48;
      }
      CC13 = uVar15;
      uVar15 = CCM3;
      CCM3 = uVar15 & 0xff9f | 0xf0;
      sVar16 = T0;
      uVar15 = -(sVar21 - sVar16);
      if ((short)uVar15 < 0) {
        uVar15 = uVar15 + 0x48;
      }
      if (uVar15 < uVar19) {
        return in_r4;
      }
      uVar15 = CC13IC;
      CC13IC = uVar15 | 0x80;
      return in_r4;
    }
    goto code_r0x0edbba;
  case 0x99:
    uVar18 = Ram00e06f;
    SSCEIC = uVar18;
    uVar15 = DAT_00fda2;
    if ((uVar15 & 0x4000) == 0) {
      uVar15 = DAT_00fda2;
      if ((uVar15 & 0x8000) == 0) {
        uVar19 = v_inj_pulse_req;
        uVar15 = uVar19 - in_r5;
        if (uVar15 != 0 && in_r5 <= uVar19) {
          uVar19 = DAT_00f8da;
          uVar23 = DAT_00f8da;
          if (uVar15 != uVar23 && uVar19 <= uVar15) {
            uVar18 = v_inj_pulse_req;
            __atomic(2);
            uVar19 = P2;
            P2 = uVar19 & 0xffbf;
            uVar18 = T1;
            CC6 = uVar18;
            sVar21 = CC6;
            CC6 = sVar21 + uVar15;
            uVar19 = CCM1;
            CCM1 = uVar19 & 0xf0ff | 0xd00;
            if ((uVar15 & 0x8000) != 0) {
              DAT_00f558 = 8;
              return in_r4;
            }
            sVar21 = T1;
            sVar16 = CC6;
            if ((sVar21 - sVar16 & 0x8000U) != 0) {
              DAT_00f558 = 8;
              return in_r4;
            }
            uVar15 = CCM1;
            CCM1 = uVar15 & 0xf0ff;
            uVar15 = P2;
            P2 = uVar15 | 0x40;
            uVar15 = CC6IC;
            CC6IC = uVar15 | 0x80;
            DAT_00f558 = 8;
            return in_r4;
          }
        }
        DAT_00f558 = 0xc;
      }
      else {
        DAT_00f558 = 0;
        CC6 = 9;
        uVar15 = CCM1;
        CCM1 = uVar15 & 0xf0ff | 0x600;
        cVar12 = T0._0_1_;
        bVar13 = -('9' - cVar12);
        if ((char)bVar13 < '\0') {
          bVar13 = bVar13 + 0x48;
        }
        if (0x17 < bVar13) {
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
    return in_r4;
  case 0x9a:
    goto code_r0x0edbba;
  case 0x9b:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x9c:
    goto code_r0x0edc90;
  case 0x9d:
    uVar15 = DP3;
    DP3 = uVar15 & 0xbfff;
    goto LAB_0e76de;
  case 0x9e:
    do {
      uVar18 = T0;
      CC13 = uVar18;
      sVar17 = CC15;
      sVar16 = CC13;
      sVar21 = T0;
    } while (sVar16 != sVar21);
    sVar21 = CC13;
    puVar9 = (undefined1 *)(sVar21 - in_r5);
    if ((short)puVar9 < 0) {
      puVar9 = puVar9 + 0x48;
    }
    if ((byte)puVar9 <= (byte)(cVar20 + 0x15U)) {
      sVar16 = CC15;
      sVar21 = v_crk_prev_stamp;
      uVar15 = sVar16 - sVar21;
      sVar21 = CC15;
      if ((sVar16 == sVar21) && (0x4b < uVar15)) {
        v_crk_tooth_per_sh = uVar15;
      }
      else {
        uVar15 = v_crk_tooth_per_sh;
      }
      if ((ushort)((uint)CONCAT11((cVar20 + 0x15U) - (byte)puVar9,uVar14) * (uint)uVar15 >> 0x10) <
          0x100) {
        uVar6 = DAT_00fe0f;
        uVar14 = MDH;
        sVar21 = CONCAT11(uVar14,uVar6);
      }
      else {
        sVar21 = -1;
      }
      CC13 = sVar21 + sVar17;
      uVar15 = DAT_00fda0;
      if ((uVar15 & 0x40) == 0) {
        uVar15 = CCM3;
        CCM3 = uVar15 & 0xff2f | 0xf0;
      }
      else {
        uVar15 = CCM3;
        CCM3 = uVar15 & 0xff1f | 0xf0;
      }
      sVar16 = CC13;
      sVar21 = T1;
      if ((sVar16 != sVar21) && (-1 < sVar16 - sVar21)) {
        v_ign_coil32_state = 8;
        return in_r4;
      }
    }
    uVar15 = CCM3;
    CCM3 = uVar15 | 0xf0;
    uVar15 = DAT_00fda0;
    if ((uVar15 & 0x40) == 0) {
      __atomic(2);
      uVar18 = T1;
      CC13 = uVar18;
      uVar15 = P2;
      P2 = uVar15 & 0xdfff;
    }
    else {
      uVar18 = T1;
      CC13 = uVar18;
    }
    uVar15 = CC13IC;
    CC13IC = uVar15 & 0xff7f;
  case 0xa0:
    uVar15 = P2;
    P2 = uVar15 & 0xdfff;
    uVar15 = DAT_00fda0;
    if ((uVar15 & 0x20) != 0) {
      uVar18 = CC13;
      DAT_00f8b0 = uVar18;
      uVar15 = DAT_00fda0;
      DAT_00fda0 = uVar15 & 0xffdf;
      uVar19 = (ushort)v_ign_queue_head;
      sVar21 = *(short *)(&DAT_00f8a4 + uVar19);
      uVar15 = uVar19;
      while (sVar21 != 2) {
        uVar15 = uVar15 + 2 & 3;
        uVar18 = *(undefined2 *)(&v_ign_queue_time + uVar15);
        *(undefined2 *)(&v_ign_queue_time + uVar15) = *(undefined2 *)(&v_ign_queue_time + uVar19);
        *(undefined2 *)(&v_ign_queue_time + uVar19) = uVar18;
        sVar21 = *(short *)(&DAT_00f8a4 + uVar15);
        *(undefined2 *)(&DAT_00f8a4 + uVar15) = *(undefined2 *)(&DAT_00f8a4 + uVar19);
        *(short *)(&DAT_00f8a4 + uVar19) = sVar21;
      }
      uVar18 = T1;
      *(undefined2 *)(&v_ign_queue_time + uVar19) = uVar18;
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
         (sVar21 = T1, sVar21 - unaff_r8 < 0x57e4)) {
        bVar13 = bRam00f529;
        if (3 < bRam00f529) {
          bVar13 = 3;
        }
        cVar12 = T0._0_1_;
        bVar8 = -(cVar22 - cVar12);
        if ((char)bVar8 < '\0') {
          bVar8 = bVar8 + 0x48;
        }
        if (bVar8 < (byte)(bVar13 + 0x1c)) {
          uVar15 = DAT_00fda2;
          DAT_00fda2 = uVar15 | 1;
          v_ign_coil32_state = '\x0e';
          sVar16 = CC13;
          sVar21 = Ram00f884;
          CC13 = sVar16 + sVar21;
          uVar15 = CCM3;
          CCM3 = uVar15 & 0xff1f | 0xf0;
code_r0x0edee8:
          sVar16 = CC13;
          sVar21 = T1;
          if ((sVar16 != sVar21) && (-1 < sVar16 - sVar21)) {
            return in_r4;
          }
          uVar15 = CC13IC;
          CC13IC = uVar15 | 0x80;
          return in_r4;
        }
      }
    }
code_r0x0ede72:
    uVar15 = DAT_00fda2;
    DAT_00fda2 = uVar15 & 0xfffe;
    uVar19 = DAT_00fda0;
    uVar15 = DAT_00fd9e;
    uVar23 = DAT_00fda0;
    DAT_00fda0 = uVar23 & 0xffef | ((uVar19 & 0x10) >> 4 ^ (uVar15 & 0x20) >> 5) << 4;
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
    return in_r4;
  case 0x9f:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xa1:
    uVar18 = DAT_00d4b4;
    uVar19 = nvm_eeprom_read_word(uVar18);
    uVar15 = v_fuel_tc_flags;
    if ((uVar15 & 0x4000) != 0) {
      *(undefined1 *)((uint3)DAT_00f435 + 0xf4d6) = 2;
      DAT_00f435 = DAT_00f435 + 1 & 0x1f;
      if (DAT_00f435 == v_sched_q3_head) {
        uVar15 = DAT_00fd96;
        DAT_00fd96 = uVar15 | 0x100;
        v_sched_q3_head = v_sched_q3_head + 1 & 0x1f;
      }
      uVar19 = 0x3c;
      DAT_00f7cc = 0x3c;
    }
    return uVar19;
  case 0xa2:
    goto code_r0x0ede94;
  case 0xa3:
    uVar18 = DAT_00d4da;
    uVar18 = sys_wdm_answer_0(uVar18);
    DAT_00d4d8 = uVar18;
    cVar12 = DAT_00e3d9;
    if ((cVar12 == '\x02') && (cVar12 = DAT_00e3f3, cVar12 == '\0')) {
      uVar14 = DAT_00e3d8;
      DAT_00e3cb = uVar14;
      *(undefined1 *)((uint3)DAT_00f431 + 0xf436) = 0x48;
      DAT_00f431 = DAT_00f431 + 1 & 0x1f;
      if (DAT_00f431 == v_sched_q1_head) {
        uVar15 = DAT_00fd96;
        DAT_00fd96 = uVar15 | 0x40;
        v_sched_q1_head = v_sched_q1_head + 1 & 0x1f;
      }
    }
    cVar12 = DAT_00e3d9;
    if (cVar12 == '\x03') {
      bVar13 = DAT_00e3cb;
      sVar21 = DAT_00d4d8;
      DAT_00d4d8 = sVar21 - (ushort)bVar13;
      uVar18 = v_wdm_qa_result;
      uVar15 = sys_wdm_answer_idx(uVar18);
      sVar21 = DAT_00d4d8;
      DAT_00d4d8 = sVar21 + (uVar15 & 0xff);
      cVar12 = DAT_00e3f3;
      if (cVar12 != '\0') {
        *(undefined1 *)((uint3)DAT_00f431 + 0xf436) = 0x48;
        DAT_00f431 = DAT_00f431 + 1 & 0x1f;
        if (DAT_00f431 == v_sched_q1_head) {
          uVar15 = DAT_00fd96;
          DAT_00fd96 = uVar15 | 0x40;
          v_sched_q1_head = v_sched_q1_head + 1 & 0x1f;
        }
      }
    }
    cVar12 = DAT_00e3da;
    if (cVar12 == '\x1e') {
      cVar22 = DAT_00e3f3;
      cVar12 = DAT_00e3db;
      if (cVar22 == cVar12) {
        sys_wdm_err_count(0xe3d5,3,0xc,6);
        cVar12 = DAT_00e3da;
        DAT_00e3da = cVar12 + -1;
      }
      else {
        sys_wdm_err_heal(0xe3d5);
        DAT_00e3da = 0;
      }
    }
    else {
      cVar12 = DAT_00e3da;
      DAT_00e3da = cVar12 + '\x01';
    }
    cVar12 = DAT_00e3da;
    if (cVar12 == '\x1d') {
      cVar12 = DAT_00e3f3;
      if (cVar12 == '\0') {
        bVar13 = DAT_00e3d8;
        DAT_00d4d8 = *(undefined2 *)((uint3)bVar13 * 2 + 0x90722);
      }
      uVar14 = DAT_00e3f3;
      DAT_00e3db = uVar14;
    }
    cVar12 = DAT_00e3f3;
    cVar22 = (char)unaff_r6;
    if (cVar12 == '\0') {
      cVar12 = DAT_00e3dc;
      if (cVar22 == cVar12) {
        sys_wdm_err_heal(0xe3d6);
      }
      else {
        sys_wdm_err_count(0xe3d6,3,0xc,6);
      }
    }
    if (cVar22 == '\'') {
      DAT_00e3dc = 0;
    }
    else {
      DAT_00e3dc = cVar22 + '\x01';
    }
    uVar15 = v_mon_wdm_flags;
    if (((uVar15 & 0x100) != 0) || (uVar15 = DAT_00fd98, (uVar15 & 0x4000) != 0)) {
      bVar13 = DAT_00e3d8;
      DAT_00d4d8 = *(undefined2 *)((uint3)bVar13 * 2 + 0x90722);
    }
    uVar14 = DAT_00d4d8._1_1_;
    DAT_00e3e8 = uVar14;
    uVar14 = DAT_00d4d8._0_1_;
    DAT_00e3e9 = uVar14;
    bVar3 = DAT_00e3f2;
    uVar18 = v_mon_alive_bits;
    DAT_00d4da = uVar18;
    uVar14 = DAT_00d4da._0_1_;
    DAT_00e3ea = uVar14;
    bVar8 = DAT_00d4da._1_1_;
    bVar13 = DAT_00d4da._0_1_;
    DAT_00d4da._0_1_ = bVar13 & ~(bVar8 ^ bVar3);
    bVar13 = DAT_00d4da._0_1_;
    DAT_00d4da._0_1_ = bVar13 | (bVar8 ^ bVar3) & bVar3;
    DAT_00d4da._1_1_ = bVar3;
    uVar18 = DAT_00d4da;
    v_mon_alive_bits = uVar18;
    cVar12 = DAT_00e3de;
    if (cVar12 == '\a') {
      bVar13 = DAT_00e3dd;
      if ((bVar3 & 0x3e ^ bVar13 & 0x3e) == 0x3e) {
        sys_wdm_err_heal(0xe3d7);
      }
      else {
        sys_wdm_err_count(0xe3d7,3,0xc,7);
      }
      DAT_00e3dd = bVar3;
      DAT_00e3de = 0;
    }
    else {
      cVar12 = DAT_00e3de;
      DAT_00e3de = cVar12 + '\x01';
    }
LAB_0e74d2:
    DAT_00e3eb = 0;
    DAT_00e3ec = 0;
    DAT_00e3ed = 0;
    DAT_00e3ee = 0;
    DAT_00e3e7 = 0xad;
    goto LAB_0e759a;
  case 0xa4:
    goto code_r0x0ede72;
  case 0xa5:
    DAT_00f51b = (byte)in_r3 | 0x40;
    uVar18 = v_odrvA_out;
    DAT_00f51c = (byte)((ushort)uVar18 >> 0xc) | 0x50;
    uVar15 = v_ssc_job_flags;
    v_ssc_job_flags = uVar15 & 0xffdf;
    uVar15 = v_ssc_job_flags;
    v_ssc_job_flags = uVar15 | 0x2000;
    __atomic(2);
    uVar15 = DAT_00fd98;
    if ((uVar15 & 0x800) != 0) {
      DAT_00f51d = 0xb0;
      DAT_00f525 = 6;
      return CONCAT11(cVar20,0xb0);
    }
    uVar15 = SSCTIC;
    SSCTIC = uVar15 & 0xff3f | 0xc0;
    DAT_00f51d = 0xb0;
    DAT_00f525 = 6;
    return CONCAT11(cVar20,0xb0);
  case 0xa6:
    uVar15 = DAT_00fd9e;
    if (((uVar15 & 0x40) != 0) && (sVar21 = T1, sVar21 - unaff_r8 < 0x57e4)) {
      bVar13 = bRam00f529;
      if (3 < bRam00f529) {
        bVar13 = 3;
      }
      cVar12 = T0._0_1_;
      bVar8 = -(cVar22 - cVar12);
      if ((char)bVar8 < '\0') {
        bVar8 = bVar8 + 0x48;
      }
      if (bVar8 < (byte)(bVar13 + 0x1c)) {
        uVar15 = P2;
        P2 = uVar15 | 0x2000;
        uVar15 = DAT_00fda2;
        DAT_00fda2 = uVar15 | 1;
        sVar16 = CC13;
        sVar21 = Ram00f882;
        CC13 = sVar16 + sVar21;
        uVar15 = CCM3;
        CCM3 = uVar15 & 0xff2f | 0xf0;
        sVar16 = CC13;
        sVar21 = T1;
        if ((sVar16 != sVar21) && (-1 < sVar16 - sVar21)) {
          v_ign_coil32_state = 10;
          return in_r4;
        }
        uVar15 = CC13IC;
        CC13IC = uVar15 | 0x80;
        v_ign_coil32_state = 10;
        return in_r4;
      }
    }
    uVar15 = P2;
    P2 = uVar15 & 0xdfff;
    goto code_r0x0ede72;
  case 0xa7:
    goto code_r0x0e14de;
  case 0xa8:
    sVar16 = CC15;
    sVar21 = v_crk_prev_stamp;
    puVar9 = (undefined1 *)(sVar16 - sVar21);
    sVar21 = CC15;
    if ((sVar16 == sVar21) && ((undefined1 *)0x4b < puVar9)) {
      v_crk_tooth_per_sh = puVar9;
    }
    else {
      puVar9 = (undefined1 *)v_crk_tooth_per_sh;
    }
    uVar15 = v_ign_dwell_active;
    if (0x493e < uVar15) {
      uVar15 = 0x493e;
    }
    uVar15 = (ushort)(CONCAT22(uVar15 >> 8,uVar15 << 8) / ZEXT24(puVar9));
    uVar19 = PSW;
    if (((uVar19 & 4) != 0) || (0x11ff < uVar15)) {
      uVar15 = 0x1200;
    }
    sVar21 = CC13;
    puVar9 = (undefined1 *)(sVar21 - in_r5);
    if ((short)puVar9 < 0) {
      puVar9 = puVar9 + 0x48;
    }
    bVar13 = (byte)((in_r4 + 0x1400) - uVar15 >> 8);
    if (in_r4 + 0x1400 < uVar15) {
      bVar13 = 0;
    }
    if ((byte)puVar9 < bVar13) {
      sVar21 = CC13;
      sVar16 = CC13;
      uVar15 = sVar16 + 1;
      if (0x48 < uVar15) {
        uVar15 = sVar16 - 0x47;
      }
      CC13 = uVar15;
      uVar15 = CCM3;
      CCM3 = uVar15 & 0xff9f | 0xf0;
      sVar16 = T0;
      sVar21 = -(sVar21 - sVar16);
      if (sVar21 < 0) {
        sVar21 = sVar21 + 0x48;
      }
      if (sVar21 == 0) {
        return in_r4;
      }
      uVar15 = CC13IC;
      CC13IC = uVar15 | 0x80;
      return in_r4;
    }
code_r0x0edbba:
    do {
      uVar18 = T0;
      CC13 = uVar18;
      sVar17 = CC15;
      sVar16 = CC13;
      sVar21 = T0;
    } while (sVar16 != sVar21);
    sVar16 = CC15;
    sVar21 = v_crk_prev_stamp;
    uVar15 = sVar16 - sVar21;
    sVar21 = CC15;
    if ((sVar16 == sVar21) && (0x4b < uVar15)) {
      v_crk_tooth_per_sh = uVar15;
    }
    else {
      uVar15 = v_crk_tooth_per_sh;
    }
    puVar9 = (undefined1 *)v_ign_dwell_active;
    if ((ushort)((uint)uVar15 * 0x1200 >> 0x10) < 0x100) {
      uVar7 = DAT_00fe0f;
      uVar6 = MDH;
      puVar10 = (undefined1 *)CONCAT11(uVar6,uVar7);
    }
    else {
      puVar10 = (undefined1 *)0xffff;
    }
    if ((undefined1 *)0x493e < puVar10) {
      puVar10 = (undefined1 *)0x493e;
    }
    if (puVar9 <= puVar10) {
      puVar10 = puVar9;
    }
    sVar21 = CC13;
    puVar9 = (undefined1 *)(sVar21 - in_r5);
    if ((short)puVar9 < 0) {
      puVar9 = puVar9 + 0x48;
    }
    if ((byte)puVar9 <= (byte)(cVar20 + 0x15U)) {
      if ((ushort)((uint)CONCAT11((cVar20 + 0x15U) - (byte)puVar9,uVar14) * (uint)uVar15 >> 0x10) <
          0x100) {
        uVar6 = DAT_00fe0f;
        uVar14 = MDH;
        sVar21 = CONCAT11(uVar14,uVar6);
      }
      else {
        sVar21 = -1;
      }
      CC13 = (sVar21 - (short)puVar10) + sVar17;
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
      sVar16 = CC13;
      sVar21 = T1;
      if ((sVar16 != sVar21) && (-1 < sVar16 - sVar21)) {
        v_ign_coil32_state = 4;
        return in_r4;
      }
    }
    uVar15 = CCM3;
    CCM3 = uVar15 | 0xf0;
    uVar15 = DAT_00fda0;
    if ((uVar15 & 0x40) == 0) {
      __atomic(2);
      uVar18 = T1;
      CC13 = uVar18;
      uVar15 = P2;
      P2 = uVar15 | 0x2000;
    }
    else {
      uVar18 = T1;
      CC13 = uVar18;
    }
    uVar15 = CC13IC;
    CC13IC = uVar15 & 0xff7f;
    unaff_r8 = DAT_00f88c;
code_r0x0edc90:
    v_ign_coil32_state = '\x06';
    uVar15 = DAT_00fda0;
    if ((uVar15 & 0x40) == 0) {
      uVar15 = P2;
      P2 = uVar15 | 0x2000;
      uVar15 = DAT_00fda0;
      DAT_00fda0 = uVar15 | 0x20;
      uVar18 = CC13;
      DAT_00f8ae = uVar18;
      uVar18 = CC13;
      DAT_00f8d6 = uVar18;
    }
    sVar21 = T1;
    unaff_r8 = unaff_r8 + sVar21;
    uVar15 = (ushort)DAT_00f541;
    *(undefined2 *)(&DAT_00f8a4 + uVar15) = 2;
    *(ushort *)(&v_ign_queue_time + uVar15) = unaff_r8;
    while ((byte)uVar15 != v_ign_queue_head) {
      in_r1 = uVar15 - 2 & 3;
      if ((short)(*(short *)(&v_ign_queue_time + in_r1) - unaff_r8) < 0) goto code_r0x0edd00;
      uVar18 = *(undefined2 *)(&v_ign_queue_time + in_r1);
      *(ushort *)(&v_ign_queue_time + in_r1) = unaff_r8;
      *(undefined2 *)(&v_ign_queue_time + uVar15) = uVar18;
      uVar18 = *(undefined2 *)(&DAT_00f8a4 + in_r1);
      *(undefined2 *)(&DAT_00f8a4 + in_r1) = *(undefined2 *)(&DAT_00f8a4 + uVar15);
      *(undefined2 *)(&DAT_00f8a4 + uVar15) = uVar18;
      unaff_r8 = *(ushort *)(&v_ign_queue_time + in_r1);
code_r0x0edcec:
      uVar15 = in_r1;
    }
    Ram00fe90 = unaff_r8;
    uVar15 = CCM2;
    CCM2 = uVar15 & 0xfff1 | 0xf;
    sVar16 = Ram00fe90;
    sVar21 = T1;
    if ((sVar16 == sVar21) || (sVar16 - sVar21 < 0)) {
      uVar15 = CC8IC;
      CC8IC = uVar15 | 0x80;
    }
code_r0x0edd00:
    puVar9 = (undefined1 *)DAT_00f88a;
    sVar16 = CC15;
    sVar21 = v_crk_prev_stamp;
    uVar15 = sVar16 - sVar21;
    sVar21 = CC15;
    if ((sVar16 == sVar21) && (0x4b < uVar15)) {
      v_crk_tooth_per_sh = uVar15;
    }
    else {
      uVar15 = v_crk_tooth_per_sh;
    }
    if ((ushort)((uint)uVar15 * 0x1200 >> 0x10) < 0x100) {
      uVar6 = DAT_00fe0f;
      uVar14 = MDH;
      puVar10 = (undefined1 *)CONCAT11(uVar14,uVar6);
    }
    else {
      puVar10 = (undefined1 *)0xffff;
    }
    if ((undefined1 *)0x493e < puVar10) {
      puVar10 = (undefined1 *)0x493e;
    }
    if (puVar9 <= puVar10) {
      puVar10 = puVar9;
    }
    sVar21 = CC13;
    CC13 = puVar10 + sVar21;
    uVar15 = CCM3;
    CCM3 = uVar15 & 0xff1f | 0xf0;
    sVar16 = CC13;
    sVar21 = T1;
    if ((sVar16 == sVar21) || (sVar16 - sVar21 < 0)) {
      uVar15 = CC13IC;
      CC13IC = uVar15 | 0x80;
    }
    DAT_00f541 = DAT_00f541 + 2 & 3;
    return in_r4;
  case 0xa9:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xaa:
    uVar15 = P2;
    P2 = uVar15 & 0xdfff;
    return in_r4;
  case 0xab:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xac:
    uVar15 = P2;
    P2 = uVar15 & 0xdfff;
    return in_r4;
  case 0xad:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xae:
    if (cVar12 == v_ign_coil14_state) {
      return in_r4;
    }
    uVar15 = CC12IC;
    CC12IC = uVar15 | 0x80;
    return in_r4;
  case 0xaf:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xb0:
    if (cVar12 != v_ign_coil32_state) {
      uVar15 = CC13IC;
      CC13IC = uVar15 | 0x80;
    }
    return in_r4;
  case 0xb1:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xb2:
  case 0xb4:
    goto code_r0x0e0100;
  case 0xb3:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xb5:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xb6:
    uVar15 = DAT_00fda0;
    if ((uVar15 & 4) != 0) {
      uVar15 = CCM3;
      CCM3 = uVar15 | 0xf;
      __atomic(2);
      uVar18 = T1;
      CC12 = uVar18;
      uVar15 = P2;
      P2 = uVar15 & 0xefff;
      uVar18 = CC12;
      DAT_00f8aa = uVar18;
      uVar15 = DAT_00fda0;
      DAT_00fda0 = uVar15 & 0xfffb;
      v_ign_coil14_state = '\b';
      uVar15 = CC12IC;
      CC12IC = uVar15 | 0x80;
    }
    goto code_r0x0edfe4;
  case 0xb7:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xb8:
    uVar15 = DAT_00fda0;
    if ((uVar15 & 0x20) != 0) {
      uVar15 = CCM3;
      CCM3 = uVar15 | 0xf0;
      __atomic(2);
      uVar18 = T1;
      CC13 = uVar18;
      uVar15 = P2;
      P2 = uVar15 & 0xdfff;
      uVar18 = CC13;
      DAT_00f8b0 = uVar18;
      uVar15 = DAT_00fda0;
      DAT_00fda0 = uVar15 & 0xffdf;
      v_ign_coil32_state = '\b';
      uVar15 = CC13IC;
      CC13IC = uVar15 | 0x80;
    }
code_r0x0edfe4:
    __atomic(1);
    uVar15 = CC8IC;
    CC8IC = uVar15 | 0x80;
    uVar15 = v_ign_queue_head + 2 & 3;
    v_ign_queue_head = (byte)uVar15;
    if (v_ign_queue_head != DAT_00f541) {
      Ram00fe90 = *(undefined2 *)(uVar15 - 0x760);
      uVar15 = CCM2;
      CCM2 = uVar15 & 0xfff1 | 0xf;
      sVar16 = Ram00fe90;
      sVar21 = T1;
      if ((sVar16 == sVar21) || (sVar16 - sVar21 < 0)) {
        uVar15 = CC8IC;
        CC8IC = uVar15 | 0x80;
      }
    }
    return in_r4;
  case 0xb9:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xba:
    pbVar11 = (byte *)&uStack_4;
    uStack_4 = 0xfbea;
    uVar15 = DAT_00fd96;
    if ((uVar15 & 0x1000) != 0) {
      uVar15 = DAT_00fd96;
      DAT_00fd96 = uVar15 & 0xefff;
      pbVar11 = (undefined1 *)0xf4fd;
      uVar15 = SSCEIC;
      SSCEIC = uVar15 & 0xffbf;
      uVar15 = SSCCON;
      SSCCON = uVar15 & 0x7fff;
      Ram00feb4 = 0x17;
      uVar15 = SSCCON;
      SSCCON = uVar15 & 0xffe8 | 0x7f;
      uVar15 = SSCCON;
      SSCCON = uVar15 & 0xf0ff | 0xf000;
      uVar15 = SSCCON;
      SSCCON = uVar15 | 0x8000;
      uVar15 = SSCEIC;
      SSCEIC = uVar15 | 0x40;
    }
    uVar15 = DAT_00fd98;
    DAT_00fd98 = uVar15 | 0x800;
    uVar15 = P6;
    P6 = uVar15 & 0xff7f;
    Ram00f0b0 = (ushort)*pbVar11;
    return in_r4;
  case 0xbb:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xbc:
    uVar15 = SSCEIC;
    SSCEIC = uVar15 & 0xffbf;
    uVar15 = SSCCON;
    SSCCON = uVar15 & 0x7fff;
    uVar15 = DP3;
    DP3 = uVar15 & 0xdfff;
    uVar15 = DP3;
    DP3 = uVar15 & 0xfdff;
    uVar15 = P3;
    P3 = uVar15 | 0x100;
    uVar15 = DP3;
    DP3 = uVar15 | 0x100;
    Ram00feb4 = 0x2f;
    __atomic(1);
    uVar15 = SSCCON;
    SSCCON = uVar15 & 0xffb8 | 0x7f;
    __atomic(1);
    uVar15 = SSCCON;
    SSCCON = uVar15 & 0x20ff | 0x1f00;
    uVar18 = DAT_00fd98;
    uVar19 = SSCCON;
    uVar15 = DAT_00fd98;
    DAT_00fd98 = uVar15 & 0xefff | ((uVar19 & 0x40) >> 6 ^ 1) << 0xc;
    uVar15 = DAT_00fd98;
    DAT_00fd98 = uVar15 | 0x800;
    Ram00fcf4 = 0xe3e7;
    Ram00fcf2 = 0xe3f0;
    Ram00feca = 0x509;
    Ram00fec8 = 0x309;
    SSCTIC = 0x7d;
    SSCRIC = 0x7c;
    uVar15 = SSCCON;
    SSCCON = uVar15 | 0x8000;
    uVar15 = SSCEIC;
    SSCEIC = uVar15 | 0x40;
    uVar15 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar15 | 0x200;
    uVar15 = SSCTIC;
    SSCTIC = uVar15 | 0x80;
    uVar15 = P3;
    P3 = uVar15 & 0xfff7;
    uVar15 = DAT_00d4ea;
    DAT_00e3d1 = (char)((uVar15 & 0x3ff) >> 2);
    return in_r4;
  case 0xbd:
    goto code_r0x0edee8;
  case 0xbe:
    uVar15 = SSCEIC;
    SSCEIC = uVar15 & 0xffbf;
    uVar15 = SSCCON;
    SSCCON = uVar15 & 0x7fff;
    Ram00feb4 = 0x17;
    uVar15 = SSCCON;
    SSCCON = uVar15 & 0xfff8 | 0x7f;
    uVar15 = SSCCON;
    SSCCON = uVar15 & 0xf0ff | 0xf000;
    uVar15 = SSCCON;
    SSCCON = uVar15 | 0x8000;
    uVar15 = SSCEIC;
    SSCEIC = uVar15 | 0x40;
    uVar15 = DAT_00fd98;
    DAT_00fd98 = uVar15 | 0x800;
    uVar15 = P6;
    P6 = uVar15 & 0xffef;
    Ram00f0b0 = (ushort)bRam0f3518;
    return in_r4;
  case 0xbf:
  case 0xc5:
    puVar9 = (undefined1 *)(DAT_00f56b - in_r3);
    if ((short)puVar9 < 0) {
      puVar9 = puVar9 + 0x48;
    }
    sVar21 = CC1;
    puVar10 = (undefined1 *)(sVar21 - in_r3);
    if ((short)puVar10 < 0) {
      puVar10 = puVar10 + 0x48;
    }
    if (puVar10 <= puVar9) {
      uVar15 = CC1IC;
      CC1IC = uVar15 | 0x80;
    }
    if (DAT_00f55a == 10) {
      uVar5 = v_cam_crk_flags;
      uVar18 = DAT_00fda2;
      if ((bool)((byte)((ushort)uVar5 >> 0xf) ^ ((byte)((ushort)uVar18 >> 8) & 8) >> 3)) {
        puVar9 = (undefined1 *)(DAT_00f555 + 0x2d);
        if (0x48 < puVar9) {
          puVar9 = (undefined1 *)(DAT_00f555 - 0x1b);
        }
        CC4 = puVar9;
        puVar9 = (undefined1 *)(DAT_00f56b - 0x2d);
        if ((short)puVar9 < 0) {
          puVar9 = (undefined1 *)(DAT_00f56b + 0x1b);
        }
        sVar21 = CC4;
        puVar10 = (undefined1 *)((ushort)DAT_00f56b - sVar21);
        if ((short)puVar10 < 0) {
          puVar10 = puVar10 + 0x48;
        }
        if (puVar10 <= puVar9) {
          puVar9 = (undefined1 *)-(short)puVar9;
          if (puVar9 != (undefined1 *)0x0) {
            if ((short)puVar9 < 0) {
              puVar9 = puVar9 + 0x48;
            }
            uVar15 = v_crk_tooth_per_sh;
            uVar1 = ZEXT24(puVar9) * (uint)uVar15;
            if ((uVar1 < 0x40000) &&
               (uVar15 = DAT_00f8d8, ((ushort)uVar1 >> 2 | (short)(uVar1 >> 0x10) << 0xe) < uVar15))
            goto LAB_0ed448;
          }
          uVar15 = CC4IC;
          CC4IC = uVar15 | 0x80;
        }
      }
      else {
        puVar9 = (undefined1 *)(DAT_00f56b - in_r3);
        if ((short)puVar9 < 0) {
          puVar9 = puVar9 + 0x48;
        }
        sVar21 = CC4;
        puVar10 = (undefined1 *)(sVar21 - in_r3);
        if ((short)puVar10 < 0) {
          puVar10 = puVar10 + 0x48;
        }
        if (puVar10 <= puVar9) {
          uVar15 = CC4IC;
          CC4IC = uVar15 | 0x80;
        }
      }
    }
    else {
      uVar15 = v_cam_crk_flags;
      if (((uVar15 & 0x8000) != 0) &&
         (((DAT_00f55a == 0x10 || (DAT_00f55a == 0x16)) || (DAT_00f55a == 0x12)))) {
        puVar9 = (undefined1 *)(DAT_00f56b - in_r3);
        if ((short)puVar9 < 0) {
          puVar9 = puVar9 + 0x48;
        }
        puVar10 = (undefined1 *)(-in_r3 + 0x2d);
        if ((short)puVar10 < 0) {
          puVar10 = (undefined1 *)(-in_r3 + 0x75);
        }
        if (puVar10 <= puVar9) {
          uVar15 = DAT_00fda4;
          DAT_00fda4 = uVar15 | 8;
          if ((DAT_00f54c != '\0') && ((DAT_00f55a == 0x10 || (DAT_00f55a == 0x16)))) {
            uVar15 = CC4IC;
            CC4IC = uVar15 | 0x80;
          }
        }
      }
    }
LAB_0ed448:
    uVar18 = DAT_00fda2;
    uVar19 = v_cam_crk_flags;
    uVar15 = DAT_00fda2;
    DAT_00fda2 = uVar15 & 0xf7ff | (uVar19 >> 0xf) << 0xb;
    return in_r4;
  case 0xc0:
  case 0xc4:
  case 0xc6:
    do {
    } while( true );
  case 0xc1:
    sVar21 = T1;
    uVar15 = sVar21 + param_2;
    CC5 = uVar15;
    uVar19 = CCM1;
    CCM1 = uVar19 & 0xff2f | 0xf0;
    if (param_2 < 0x8000) {
      sVar21 = T1;
      sVar16 = CC5;
      uVar15 = sVar21 - sVar16;
      if (uVar15 < 0x8000) {
        uVar19 = CCM1;
        CCM1 = uVar19 | 0xf0;
        uVar19 = P2;
        P2 = uVar19 | 0x20;
      }
    }
    return uVar15;
  case 0xc2:
    uVar15 = SSCEIC;
    SSCEIC = uVar15 & 0xffbf;
    uVar15 = SSCCON;
    SSCCON = uVar15 & 0x7fff;
    Ram00feb4 = 0x17;
    uVar15 = SSCCON;
    SSCCON = uVar15 & 0xfff8 | 0x7f;
    uVar15 = SSCCON;
    SSCCON = uVar15 & 0xf0ff | 0xf000;
    uVar15 = SSCCON;
    SSCCON = uVar15 | 0x8000;
    uVar15 = SSCEIC;
    SSCEIC = uVar15 | 0x40;
    uVar15 = DAT_00fd98;
    DAT_00fd98 = uVar15 | 0x800;
    uVar15 = P6;
    P6 = uVar15 & 0xfff7;
    Ram00feb0 = 0x96;
    return in_r4;
  case 0xc3:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 199:
    param_4 = param_4 | 0x8000;
code_r0x0e0100:
    param_4 = param_4 | 0x8000;
code_r0x0e04c6:
    param_4 = param_4 | 0x8000;
code_r0x0e10c8:
    param_4 = param_4 | 0x8000;
code_r0x0e10d6:
    param_4 = param_4 | 0x8000;
code_r0x0e14d8:
    param_4 = param_4 | 0x8000;
code_r0x0e14de:
    param_4 = param_4 | 0x8000;
code_r0x0e16e8:
    param_4 = param_4 | 0x8000;
code_r0x0e1cc6:
    param_4 = param_4 | 0x8000;
code_r0x0e26c6:
    param_4 = param_4 | 0x8000;
code_r0x0e2aec:
    uVar15 = func_0x0001a4(param_4 | 0x8000);
    return uVar15;
  case 200:
    uVar15 = SSCEIC;
    SSCEIC = uVar15 & 0xffbf;
    uVar15 = SSCCON;
    SSCCON = uVar15 & 0x7fff;
    Ram00feb4 = 0x17;
    uVar15 = SSCCON;
    SSCCON = uVar15 & 0xffc0 | 0x7f;
    uVar15 = SSCCON;
    SSCCON = uVar15 & 0xf0ff | 0xf000;
    uVar15 = SSCCON;
    SSCCON = uVar15 | 0x8000;
    uVar15 = SSCEIC;
    SSCEIC = uVar15 | 0x40;
    uVar15 = DAT_00fd98;
    DAT_00fd98 = uVar15 | 0x800;
    uVar15 = P8;
    P8 = uVar15 | 1;
    sVar21 = T1;
    do {
      sVar16 = T1;
    } while ((ushort)(sVar16 - sVar21) < 2);
    uVar15 = DAT_00fdaa;
    if (((uVar15 & 0x100) == 0) || (uVar15 = P3, (uVar15 & 0x100) != 0)) {
      uVar18 = DAT_00fdaa;
      uVar15 = DAT_00fdaa;
      uVar19 = DAT_00fdaa;
      DAT_00fdaa = uVar19 & 0xfeff | ((uVar15 & 0x80) >> 7) << 8;
      uVar18 = DAT_00fb4a;
      Ram00feb0 = uVar18;
    }
    else {
      uVar15 = v_ssc_job_flags;
      v_ssc_job_flags = uVar15 & 0xfeff;
      uVar15 = v_ssc_job_flags;
      v_ssc_job_flags = uVar15 | 1;
      uVar15 = P8;
      P8 = uVar15 & 0xfffe;
      uVar15 = DAT_00fd98;
      DAT_00fd98 = uVar15 & 0xf7ff;
    }
    return in_r4;
  case 0xc9:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xca:
    cVar22 = SSCRB;
    if (cVar22 == cVar12) {
      if (&param_5 == (undefined2 *)0xf505) {
        uVar15 = v_ssc_job_flags;
        v_ssc_job_flags = uVar15 & 0x7fff;
      }
    }
    else {
      uVar15 = v_ssc_job_flags;
      v_ssc_job_flags = uVar15 | 0x80;
      uVar15 = v_ssc_job_flags;
      v_ssc_job_flags = uVar15 & 0x7fff;
    }
    uVar15 = P6;
    P6 = uVar15 | 0x80;
    uVar15 = DAT_00fd98;
    DAT_00fd98 = uVar15 & 0xf7ff;
    return in_r4;
  case 0xcc:
    uVar15 = SSCCON;
    if ((uVar15 & 0x4000) == 0) {
      uVar15 = v_mon_wdm_flags;
      v_mon_wdm_flags = uVar15 & 0xfdff;
      uVar15 = SSCEIC;
      SSCEIC = uVar15 & 0xffbf;
      uVar15 = SSCCON;
      SSCCON = uVar15 & 0x7fff;
      SSCCON = 0x4617;
      uVar15 = SSCCON;
      SSCCON = uVar15 | 0x8000;
      uVar15 = SSCEIC;
      SSCEIC = uVar15 | 0x40;
      Ram00f0b0 = 0xffff;
    }
    else {
      uVar15 = v_ssc_job_flags;
      v_ssc_job_flags = uVar15 & 0xbfff;
      uVar15 = P3;
      P3 = uVar15 | 0x2000;
      uVar15 = DP3;
      DP3 = uVar15 | 0x2000;
      uVar15 = P3;
      P3 = uVar15 | 0x200;
      uVar15 = DP3;
      DP3 = uVar15 | 0x200;
      uVar15 = DP3;
      DP3 = uVar15 & 0xfeff;
      uVar15 = P3;
      P3 = uVar15 | 8;
      uVar15 = DAT_00fd98;
      DAT_00fd98 = uVar15 & 0xf7ff;
    }
    return in_r4;
  case 0xcd:
    goto code_r0x0e16e8;
  case 0xce:
    uVar19 = P6;
    P6 = uVar19 | 0x10;
    uVar14 = SSCRB;
    *(undefined1 *)((uint3)(uVar15 & 0x3fff) + 0xf0000) = uVar14;
    if (uVar15 + 1 == DAT_00f525 - 0xaf5) {
      uVar15 = v_ssc_job_flags;
      v_ssc_job_flags = uVar15 & 0xdfff;
      uVar15 = DAT_00fd98;
      DAT_00fd98 = uVar15 & 0xf7ff;
      uVar15 = DAT_00fd98;
      if ((uVar15 & 8) != 0) {
        uVar15 = T2IC;
        T2IC = uVar15 & 0xff3f | 0xc0;
      }
    }
    else {
      uVar15 = P6;
      P6 = uVar15 & 0xffef;
      Ram00f0b0 = (ushort)*(byte *)((uint3)(in_r1 + 1 & 0x3fff) + 0xf0000);
    }
    return in_r4;
  case 0xcf:
  case 0xd3:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xd0:
  case 0xd4:
  case 0xd6:
    do {
    } while( true );
  case 0xd1:
    sVar16 = CC15;
    sVar21 = v_crk_prev_stamp;
    uVar15 = sVar16 - sVar21;
    if (uVar15 < 0x5162) {
      if (0x4b < uVar15) {
        uVar1 = ((uint)in_r4 * (uint)in_r4) / (uint)unaff_r6;
        uVar2 = CONCAT22(uVar15 >> 8,uVar15 * 0x100) / (uVar1 & 0xffff);
        uVar19 = (ushort)uVar2;
        if ((short)uVar1 == 0 || 0xffff < uVar2) {
          uVar19 = 0xffff;
        }
        Ram00f998 = uVar19;
        in_r4 = uVar15;
        if ((uVar19 < 0x181) && (0x7f < uVar19)) {
          uVar18 = P8;
          if (in_r3 != 1) {
            return uVar15;
          }
          uVar19 = v_crk_sync_flags;
          v_crk_sync_flags = uVar19 | 0x100;
          uVar19 = v_cam_crk_flags;
          v_cam_crk_flags = uVar19 | 0x2000;
          uVar19 = v_crk_sync_flags;
          v_crk_sync_flags = uVar19 | 0x20;
          uVar19 = v_crk_sync_flags;
          v_crk_sync_flags = uVar19 & 0x7fff;
          if (uVar15 < 0x4e3) {
            return uVar15;
          }
          uVar19 = v_crk_sync_flags;
          v_crk_sync_flags = uVar19 | 0x8000;
          return uVar15;
        }
      }
      uVar15 = T78CON;
      T78CON = uVar15 & 0xffbf;
      uVar15 = v_crk_sync_flags;
      v_crk_sync_flags = uVar15 | 0x20;
      uVar15 = v_crk_sync_flags;
      v_crk_sync_flags = uVar15 | 0x40;
      CC24 = 0x8002;
      T7 = 0x8001;
      uVar15 = S0EIC;
      S0EIC = uVar15 & 0xff7f;
      uVar15 = T78CON;
      T78CON = uVar15 | 0x40;
    }
    else {
      uVar15 = S0EIC;
      S0EIC = uVar15 & 0xffbf;
      uVar15 = T6IC;
      T6IC = uVar15 & 0xffbf;
      uVar15 = S0TIC;
      S0TIC = uVar15 & 0xffbf;
      uVar15 = CC6IC;
      CC6IC = uVar15 & 0xffbf;
      uVar15 = CC15IC;
      CC15IC = uVar15 & 0xffbf;
      uVar15 = T5IC;
      T5IC = uVar15 & 0xffbf;
      uVar15 = T4IC;
      T4IC = uVar15 & 0xffbf;
      uVar15 = T4CON;
      T4CON = uVar15 & 0xffbf;
      uVar15 = T01CON;
      T01CON = uVar15 & 0xffbf;
      uVar15 = T78CON;
      T78CON = uVar15 & 0xffbf;
      uVar15 = v_crk_sync_flags;
      v_crk_sync_flags = uVar15 | 0x80;
      uVar15 = v_crk_sync_flags;
      v_crk_sync_flags = uVar15 | 0x40;
      sVar21 = DAT_00f99a;
      DAT_00f99a = sVar21 + 1;
    }
    return in_r4;
  case 0xd2:
    uVar14 = SSCRB;
    if (&param_5 == (undefined2 *)0xf52b) {
      uVar15 = v_ssc_job_flags;
      v_ssc_job_flags = uVar15 & 0xf7ff;
      uVar15 = P6;
      P6 = uVar15 | 8;
      uVar15 = DAT_00fd98;
      DAT_00fd98 = uVar15 & 0xf7ff;
    }
    else {
      Ram00feb0 = 0xffff;
    }
    return in_r4;
  case 0xd5:
    goto code_r0x0ed6e6;
  case 0xd7:
    bVar13 = CC4IC._0_1_;
    bRam0fcf25 = bRam0fcf25 ^ bVar13;
    uVar15 = CC4IC;
    CC4IC = uVar15 ^ 0xf8f3;
    uVar15 = CC4IC;
    CC4IC = uVar15 ^ 0x8349;
    if ((uVar15 ^ 0x8349) != 0) {
      return unaff_r8;
    }
    can_isotp_send_fc();
    DAT_00c056 = 0;
    return unaff_r8;
  case 0xd8:
    uVar18 = Ram00feb2;
    DAT_00fb48 = uVar18;
    uVar15 = DAT_00fdaa;
    if ((uVar15 & 0x40) == 0) {
      uVar15 = v_ssc_job_flags;
      v_ssc_job_flags = uVar15 & 0xfeff;
      uVar15 = P8;
      P8 = uVar15 & 0xfffe;
      uVar15 = DAT_00fd98;
      DAT_00fd98 = uVar15 & 0xf7ff;
    }
    else {
      uVar15 = DAT_00fdaa;
      DAT_00fdaa = uVar15 & 0xffbf;
      uVar15 = DAT_00fdaa;
      if ((uVar15 & 0x20) != 0) {
        uVar15 = DAT_00fdaa;
        DAT_00fdaa = uVar15 & 0xffdf;
        uVar15 = SSCEIC;
        SSCEIC = uVar15 & 0xffbf;
        uVar15 = P3;
        P3 = uVar15 & 0xdfff;
        uVar15 = SSCCON;
        SSCCON = uVar15 & 0x7fff;
        Ram00feb4 = 0x17;
        uVar15 = SSCCON;
        SSCCON = uVar15 & 0xffe0 | 0x7f;
        uVar15 = SSCCON;
        SSCCON = uVar15 & 0xf0ff | 0xf000;
        uVar15 = SSCCON;
        SSCCON = uVar15 | 0x8000;
        uVar15 = P3;
        P3 = uVar15 | 0x2000;
        uVar15 = SSCEIC;
        SSCEIC = uVar15 | 0x40;
      }
      uVar18 = DAT_00fb4c;
      Ram00feb0 = uVar18;
    }
    return in_r4;
  case 0xd9:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xda:
    uVar15 = v_ssc_job_flags;
    v_ssc_job_flags = uVar15 | 0x80;
    uVar15 = v_ssc_job_flags;
    v_ssc_job_flags = uVar15 & 0x7fff;
    uVar15 = P6;
    P6 = uVar15 | 0x80;
    uVar15 = DAT_00fd98;
    DAT_00fd98 = uVar15 & 0xf7ff;
    return in_r4;
  case 0xdb:
    DAT_00f89e = uVar15;
    uVar15 = DAT_00fd9e;
    DAT_00fd9e = uVar15 | 0x100;
    DAT_00c28b = cVar12 + 0x7fU;
    if ((byte)(cVar12 + 0x7fU) < 0x80) {
      uVar15 = v_ign_coil_diag_cut;
      v_ign_coil_diag_cut = uVar15 & 0xfffe;
    }
    else {
      uVar15 = v_ign_coil_diag_cut;
      v_ign_coil_diag_cut = uVar15 | 1;
    }
    uVar15 = DAT_00fda0;
    DAT_00fda0 = uVar15 & 0xfeff;
    uVar15 = DAT_00fda0;
    if (((uVar15 & 0x200) != 0) || (uVar15 = P2, (uVar15 & 0x1000) != 0)) {
      sVar16 = DAT_00f8a8;
      sVar21 = DAT_00f88e;
      sVar17 = v_adc_scan_t1;
      if (sVar16 + sVar21 == sVar17 || (sVar16 + sVar21) - sVar17 < 0) {
        uVar15 = v_crk_sync_flags;
        if ((uVar15 & 0x10) == 0) {
          sVar21 = Ram00f95c;
          uVar15 = Ram00f95a;
          if ((sVar21 == 0) && (uVar15 < 0x2bf2)) {
            uVar15 = DAT_00fd9e;
            if ((uVar15 & 0x20) == 0) {
              uVar19 = P2;
              uVar15 = PSW;
              PSW = uVar15 & 0xfffd | ((uVar19 & 0x2000) >> 0xd) << 1;
            }
            sVar21 = DAT_00f8b0;
            sVar16 = v_adc_scan_t1;
            if (-1 < sVar21 - sVar16) goto LAB_0ee18e;
            uVar19 = P2;
            uVar15 = PSW;
            PSW = uVar15 & 0xfffd | ((uVar19 & 0x2000) >> 0xd) << 1;
          }
        }
        sVar21 = DAT_00f850;
        if (sVar21 == -1) {
          DAT_00f8ac = in_r3;
          uVar15 = DAT_00fda0;
          DAT_00fda0 = uVar15 | 0x400;
        }
      }
    }
LAB_0ee18e:
    uVar15 = DAT_00fda0;
    if (((uVar15 & 0x200) != 0) && (uVar15 = DAT_00fda0, (uVar15 & 0x400) != 0)) {
      uVar15 = DAT_00f8ac;
      DAT_00f8b8 = uVar15;
      uVar19 = DAT_00f8ba;
      if (uVar15 < uVar19) {
        DAT_00f8ba = uVar15;
      }
      uVar19 = DAT_00f8ac;
      uVar15 = DAT_00f892;
      if (uVar19 < uVar15) {
        uVar15 = DAT_00f896;
        DAT_00f896 = uVar15 | 1;
        uVar15 = DAT_00f89e;
        DAT_00f89e = uVar15 & 0xfffe;
        uVar15 = DAT_00f898;
        DAT_00f898 = uVar15 | 1;
        DAT_00f544 = '\x10';
        uVar15 = DAT_00f89e;
        DAT_00f89e = uVar15 & 0xfffe;
        cVar12 = DAT_00c28c;
        DAT_00c28c = cVar12 + '\x01';
        uVar15 = DAT_00fd9e;
        DAT_00fd9e = uVar15 | 0x100;
      }
      uVar15 = DAT_00fda0;
      DAT_00fda0 = uVar15 & 0xfdff;
      uVar15 = DAT_00fda0;
      DAT_00fda0 = uVar15 & 0xfeff;
      uVar15 = DAT_00fda0;
      DAT_00fda0 = uVar15 & 0xfbff;
    }
    uVar23 = DAT_00f89a;
    uVar19 = DAT_00f898;
    uVar15 = DAT_00f896;
    DAT_00f89c = uVar23 | uVar19 | uVar15;
    if (DAT_00f543 == '\0') {
      uVar15 = DAT_00f89c;
      if ((uVar15 & 1) == 0) {
        if (DAT_00f544 == '\0') {
          uVar15 = DAT_00f89e;
          DAT_00f89e = uVar15 & 0xfffe;
        }
        else {
          DAT_00f544 = DAT_00f544 + -1;
          uVar15 = DAT_00f89e;
          DAT_00f89e = uVar15 | 1;
        }
      }
      else {
        DAT_00f544 = '\x10';
        uVar15 = DAT_00f89e;
        DAT_00f89e = uVar15 & 0xfffe;
      }
    }
    uVar15 = v_ign_coil_diag_cut;
    if ((uVar15 & 2) != 0) {
      uVar15 = DAT_00fda0;
      DAT_00fda0 = uVar15 & 0xefff;
      uVar15 = DAT_00fda0;
      DAT_00fda0 = uVar15 & 0xdfff;
      uVar15 = DAT_00fda0;
      DAT_00fda0 = uVar15 & 0xbfff;
      uVar15 = DAT_00fda0;
      DAT_00fda0 = uVar15 & 0x7fff;
      uVar15 = DAT_00fd9e;
      DAT_00fd9e = uVar15 | 0x200;
      goto LAB_0ee48e;
    }
    uVar15 = P2;
    if (((uVar15 & 0x2000) == 0) || (uVar15 = DAT_00fda2, (uVar15 & 1) != 0)) {
      uVar15 = DAT_00fda0;
      if ((uVar15 & 0x1000) == 0) {
        uVar15 = DAT_00fda0;
        DAT_00fda0 = uVar15 & 0xdfff;
        uVar15 = DAT_00fda0;
        DAT_00fda0 = uVar15 & 0xbfff;
      }
      else {
        uVar15 = DAT_00fda0;
        DAT_00fda0 = uVar15 & 0xefff;
        uVar15 = DAT_00fda0;
        DAT_00fda0 = uVar15 | 0x4000;
      }
    }
    else {
      uVar15 = DAT_00fda0;
      if ((uVar15 & 0x1000) == 0) {
        uVar15 = DAT_00fda0;
        DAT_00fda0 = uVar15 | 0x1000;
        uVar15 = DAT_00fda0;
        DAT_00fda0 = uVar15 | 0x2000;
      }
    }
    uVar15 = DAT_00fda0;
    if ((uVar15 & 0x1000) == 0) {
      sVar16 = v_adc_scan_t1;
      sVar21 = DAT_00f8b0;
      if (sVar16 + 0x4b == sVar21 || (sVar16 + 0x4b) - sVar21 < 0) goto LAB_0ee29e;
    }
    else {
LAB_0ee29e:
      uVar15 = DAT_00fda0;
      if ((uVar15 & 0x2000) != 0) {
        sVar21 = DAT_00f8ae;
        sVar16 = v_adc_scan_t1;
        if (sVar21 + 0x12 == sVar16 || (sVar21 + 0x12) - sVar16 < 0) {
          uVar15 = v_crk_sync_flags;
          if ((uVar15 & 0x10) == 0) {
            sVar21 = Ram00f95c;
            uVar15 = Ram00f95a;
            if ((sVar21 == 0) && (uVar15 < 0x2bf2)) {
              uVar19 = P2;
              uVar15 = PSW;
              PSW = uVar15 & 0xfffd | ((uVar19 & 0x1000) >> 0xc) << 1;
              sVar16 = DAT_00f8aa;
              sVar21 = DAT_00f890;
              sVar17 = v_adc_scan_t1;
              if (sVar16 + sVar21 != sVar17 && -1 < (sVar16 + sVar21) - sVar17) goto LAB_0ee33e;
            }
          }
          DAT_00f8b4 = in_r3;
          uVar15 = DAT_00f8b6;
          uVar19 = DAT_00f8b6;
          if (in_r3 != uVar19 && uVar15 <= in_r3) {
            DAT_00f8b6 = in_r3;
          }
          cVar12 = DAT_00c28d;
          uVar15 = DAT_00f894;
          uVar19 = DAT_00f894;
          if (in_r3 == uVar19 || in_r3 < uVar15) {
            bVar13 = cVar12 - 1;
            if (cVar12 == '\0') {
              bVar13 = 0;
            }
          }
          else {
            uVar15 = DAT_00f89a;
            DAT_00f89a = uVar15 | 2;
            DAT_00f545 = '\x10';
            uVar15 = DAT_00f89e;
            DAT_00f89e = uVar15 & 0xfffd;
            bVar13 = cVar12 + 0x7f;
            uVar15 = DAT_00fd9e;
            DAT_00fd9e = uVar15 | 0x200;
          }
          DAT_00c28d = bVar13;
          if (bVar13 < 0x80) {
            uVar15 = v_ign_coil_diag_cut;
            v_ign_coil_diag_cut = uVar15 & 0xfffd;
          }
          else {
            uVar15 = v_ign_coil_diag_cut;
            v_ign_coil_diag_cut = uVar15 | 2;
          }
          uVar15 = DAT_00fda0;
          DAT_00fda0 = uVar15 & 0xdfff;
        }
      }
LAB_0ee33e:
      uVar15 = DAT_00fda0;
      if (((uVar15 & 0x4000) != 0) || (uVar15 = P2, (uVar15 & 0x2000) != 0)) {
        sVar16 = DAT_00f8ae;
        sVar21 = DAT_00f88e;
        sVar17 = v_adc_scan_t1;
        if (sVar16 + sVar21 == sVar17 || (sVar16 + sVar21) - sVar17 < 0) {
          uVar15 = v_crk_sync_flags;
          if ((uVar15 & 0x10) == 0) {
            sVar21 = Ram00f95c;
            uVar15 = Ram00f95a;
            if ((sVar21 == 0) && (uVar15 < 0x2bf2)) {
              uVar15 = DAT_00fd9e;
              if ((uVar15 & 0x20) == 0) {
                uVar19 = P2;
                uVar15 = PSW;
                PSW = uVar15 & 0xfffd | ((uVar19 & 0x1000) >> 0xc) << 1;
              }
              sVar21 = DAT_00f8aa;
              sVar16 = v_adc_scan_t1;
              if (-1 < sVar21 - sVar16) goto LAB_0ee3bc;
              uVar19 = P2;
              uVar15 = PSW;
              PSW = uVar15 & 0xfffd | ((uVar19 & 0x1000) >> 0xc) << 1;
            }
          }
          sVar21 = DAT_00f850;
          if (sVar21 == -1) {
            DAT_00f8b2 = in_r3;
            uVar15 = DAT_00fda0;
            DAT_00fda0 = uVar15 | 0x8000;
          }
        }
      }
    }
LAB_0ee3bc:
    uVar15 = DAT_00fda0;
    if (((uVar15 & 0x4000) != 0) && (uVar15 = DAT_00fda0, (uVar15 & 0x8000) != 0)) {
      uVar15 = DAT_00f8b2;
      DAT_00f8b8 = uVar15;
      uVar19 = DAT_00f8ba;
      if (uVar15 < uVar19) {
        DAT_00f8ba = uVar15;
      }
      uVar19 = DAT_00f8b2;
      uVar15 = DAT_00f892;
      if (uVar19 < uVar15) {
        uVar15 = DAT_00f896;
        DAT_00f896 = uVar15 | 2;
        uVar15 = DAT_00f89e;
        DAT_00f89e = uVar15 & 0xfffd;
        uVar15 = DAT_00f898;
        DAT_00f898 = uVar15 | 2;
        DAT_00f545 = '\x10';
        uVar15 = DAT_00f89e;
        DAT_00f89e = uVar15 & 0xfffd;
        cVar12 = DAT_00c28e;
        DAT_00c28e = cVar12 + '\x01';
        uVar15 = DAT_00fd9e;
        DAT_00fd9e = uVar15 | 0x200;
      }
      uVar15 = DAT_00fda0;
      DAT_00fda0 = uVar15 & 0xbfff;
      uVar15 = DAT_00fda0;
      DAT_00fda0 = uVar15 & 0xdfff;
      uVar15 = DAT_00fda0;
      DAT_00fda0 = uVar15 & 0x7fff;
    }
    uVar23 = DAT_00f89a;
    uVar19 = DAT_00f898;
    uVar15 = DAT_00f896;
    DAT_00f89c = uVar23 | uVar19 | uVar15;
    if (DAT_00f543 == '\0') {
      uVar15 = DAT_00f89c;
      if ((uVar15 & 2) == 0) {
        if (DAT_00f545 == '\0') {
          uVar15 = DAT_00f89e;
          DAT_00f89e = uVar15 & 0xfffd;
        }
        else {
          DAT_00f545 = DAT_00f545 + -1;
          uVar15 = DAT_00f89e;
          DAT_00f89e = uVar15 | 2;
        }
      }
      else {
        DAT_00f545 = '\x10';
        uVar15 = DAT_00f89e;
        DAT_00f89e = uVar15 & 0xfffd;
      }
    }
LAB_0ee48e:
    if (DAT_00f543 == '\0') {
      DAT_00f543 = '@';
    }
    return in_r4;
  case 0xdc:
    uVar15 = v_ssc_job_flags;
    v_ssc_job_flags = uVar15 | 0x40;
    uVar18 = SSCCON;
    bVar13 = (byte)((ushort)uVar18 >> 8) & 0xf;
    v_wdm_spi_err = bVar13;
    UNK_00e7da = bVar13 + 0x6d;
    return in_r4;
  case 0xdd:
    return in_r4;
  case 0xde:
    uVar15 = v_ssc_job_flags;
    v_ssc_job_flags = uVar15 | 0x20;
    uVar15 = v_ssc_job_flags;
    v_ssc_job_flags = uVar15 & 0xdfff;
    uVar15 = P6;
    P6 = uVar15 | 0x10;
    uVar15 = DAT_00fd98;
    DAT_00fd98 = uVar15 & 0xf7ff;
    return in_r4;
  case 0xdf:
  case 0xe3:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xe0:
  case 0xe4:
  case 0xe6:
    do {
    } while( true );
  case 0xe1:
    uVar15 = CC5IC;
    CC5IC = uVar15 | 0x80;
    uVar18 = v_inj_fired_flags;
    DAT_00f54a = DAT_00f54a & 0xfe | (byte)uVar18 & 1;
    uVar15 = v_inj_fired_flags;
    v_inj_fired_flags = uVar15 & 0xfffe;
    return in_r4;
  case 0xe2:
    uVar15 = v_ssc_job_flags;
    v_ssc_job_flags = uVar15 | 8;
    uVar15 = v_ssc_job_flags;
    v_ssc_job_flags = uVar15 & 0xf7ff;
    uVar15 = P6;
    P6 = uVar15 | 8;
    uVar15 = DAT_00fd98;
    DAT_00fd98 = uVar15 & 0xf7ff;
    return in_r4;
  case 0xe5:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xe7:
    uVar19 = DAT_00fd9e;
    uVar15 = DAT_00fd92;
    DAT_00fd92 = uVar15 & 0xffdf | ((uVar19 & 4) >> 2) << 5;
    WDTCON = 0xc501;
    __service_watchdog();
    sVar21 = T1;
    do {
      uVar15 = v_ssc_job_flags;
      if ((uVar15 & 0x2000) == 0) break;
      sVar16 = T1;
    } while ((ushort)(sVar16 - sVar21) < 0x232);
    uVar15 = DAT_00fd9c;
    DAT_00fd9c = uVar15 & 0xfff7;
    uVar15 = DAT_00fd9c;
    if ((uVar15 & 4) == 0) {
      uVar15 = v_odrvA_out;
      v_odrvA_out = uVar15 & 0xfeff;
    }
    uVar18 = v_odrvA_out;
    io_odrvA_frame(uVar18);
    sVar21 = T1;
    do {
      sVar16 = T1;
    } while ((ushort)(sVar16 - sVar21) < 15000);
    uVar15 = v_adc_mrel_avg;
    if (c_mrel_sticky_thresh < uVar15) {
      WDTCON = 0x6d01;
      __service_watchdog();
      sVar21 = T1;
      while ((sVar16 = T1, (ushort)(sVar16 - sVar21) < 0x927c &&
             (uVar15 = DAT_00fd92, (uVar15 & 0x20) != 0))) {
        uVar19 = DAT_00fd9e;
        uVar15 = DAT_00fd92;
        DAT_00fd92 = uVar15 & 0xffdf | ((uVar19 & 4) >> 2) << 5;
      }
      WDTCON = 0x6d01;
      __service_watchdog();
      sVar21 = T1;
      while ((sVar16 = T1, (ushort)(sVar16 - sVar21) < 0xdbba &&
             (uVar15 = DAT_00fd92, (uVar15 & 0x20) != 0))) {
        uVar19 = DAT_00fd9e;
        uVar15 = DAT_00fd92;
        DAT_00fd92 = uVar15 & 0xffdf | ((uVar19 & 4) >> 2) << 5;
      }
      WDTCON = 0x6d01;
      __service_watchdog();
      sVar21 = T1;
      while( true ) {
        sVar16 = T1;
        uVar15 = sVar16 - sVar21;
        if ((0xdbb9 < uVar15) || (uVar19 = DAT_00fd92, (uVar19 & 0x20) == 0)) break;
        uVar19 = DAT_00fd9e;
        uVar15 = DAT_00fd92;
        DAT_00fd92 = uVar15 & 0xffdf | ((uVar19 & 4) >> 2) << 5;
      }
      uVar19 = DAT_00fd92;
      if (((uVar19 & 0x20) != 0) && (uVar15 = v_adc_mrel_avg, c_mrel_sticky_thresh < uVar15)) {
        uVar19 = DAT_00fdf8;
        DAT_00fdf8 = uVar19 | 0x100;
      }
    }
    return uVar15;
  case 0xe8:
    uVar15 = v_ssc_job_flags;
    v_ssc_job_flags = uVar15 | 1;
    uVar15 = v_ssc_job_flags;
    v_ssc_job_flags = uVar15 & 0xfeff;
    uVar15 = P8;
    P8 = uVar15 & 0xfffe;
    uVar15 = DAT_00fd98;
    DAT_00fd98 = uVar15 & 0xf7ff;
    return in_r4;
  case 0xe9:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xea:
    uVar15 = DAT_00d4f4;
    DAT_00f90c = uVar15 & 0x3ff;
    cRam00f55c = DAT_00f55d;
    uVar15 = P3;
    P3 = uVar15 & 0xff7f;
    DAT_00f55b = 2;
    goto LAB_0eec32;
  case 0xeb:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xec:
    cRam00f55c = cRam00f55c + -1;
    if (cRam00f55c == '\0') {
      DAT_00f55b = 4;
    }
    goto LAB_0eec32;
  case 0xed:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xee:
    uVar15 = DAT_00d4f4;
    DAT_00f90e = uVar15 & 0x3ff;
    cRam00f55c = DAT_00f55e;
    uVar15 = P3;
    P3 = uVar15 | 0x80;
    DAT_00f55b = 6;
    goto LAB_0eec32;
  case 0xef:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xf0:
    uVar15 = DAT_00d4f4;
    uVar19 = DAT_00f90e;
    uVar23 = DAT_00f90e;
    if (((uVar15 & 0x3ff) != uVar23 && uVar19 <= (uVar15 & 0x3ff)) ||
       (cRam00f55c = cRam00f55c + -1, cRam00f55c == '\0')) {
      DAT_00f55b = 8;
    }
    goto LAB_0eec32;
  case 0xf1:
    goto code_r0x0e2aec;
  case 0xf2:
    uVar15 = DAT_00fda4;
    DAT_00fda4 = uVar15 & 0xffef;
    DAT_00f55b = 0;
LAB_0eec32:
    uVar15 = DAT_00fda4;
    if ((uVar15 & 0x20) != 0) {
                    /* WARNING: Could not emulate address calculation at 0x0eec3c */
                    /* WARNING: Treating indirect jump as call */
      uVar15 = (*(code *)((uint3)*(ushort *)(DAT_00f55f + 0x4c68) | 0xe0000))();
      return uVar15;
    }
LAB_0eecb0:
    DAT_00fce2 = 0xd4e0;
    __atomic(3);
    uVar15 = DAT_00fda4;
    if ((uVar15 & 0x400) == 0) {
      ADCON = 0x2af;
      uVar18 = T1;
      v_adc_scan_t1 = uVar18;
    }
    else {
      uVar15 = DAT_00fda4;
      DAT_00fda4 = uVar15 | 0x200;
    }
    uVar19 = v_sched_evt_ovf;
    uVar15 = v_os_event_pend;
    uVar23 = v_sched_evt_ovf;
    v_sched_evt_ovf = uVar23 & 0xefff | uVar19 & 0x1000 | uVar15 & 0x1000;
    uVar18 = v_os_event_pend;
    uVar19 = v_sched_evt_en;
    uVar15 = v_os_event_pend;
    v_os_event_pend = uVar15 & 0xefff | uVar19 & 0x1000;
    return in_r4;
  case 0xf3:
    if (uVar15 == 0) {
      bVar13 = *(byte *)((uint3)(unaff_00000006 + 2U & 0x3fff) + 0xf0000);
      *(char *)((uint3)bVar13 + 0xf59c) =
           *(char *)((uint3)(*(ushort *)((uint3)bVar13 * 2 + 0x906d2) & 0x3fff) + 0xf0000) + -1;
      DAT_00fb38 = 0x2f;
      DAT_00fb3a = *(undefined1 *)((uint3)bVar13 + 0x906d8);
      DAT_00fb3b = bVar13;
      unaff_r8 = can_nm_sm(0xfb38);
    }
    else {
      DAT_00f59f = DAT_00f59f + '\x01';
    }
    return unaff_r8;
  case 0xf4:
    uVar15 = DAT_00d4f2;
    DAT_00f910 = uVar15 & 0x3ff;
    cRam00f560 = DAT_00f561;
    uVar15 = P3;
    P3 = uVar15 & 0xffbf;
    DAT_00f55f = 2;
    goto LAB_0eecb0;
  case 0xf5:
    do {
    } while( true );
  case 0xf6:
    cRam00f560 = cRam00f560 + -1;
    if (cRam00f560 == '\0') {
      DAT_00f55f = 4;
    }
    goto LAB_0eecb0;
  case 0xf7:
    uVar15 = DAT_00f866;
    DAT_00f866 = uVar15 | 0x100;
    DAT_00f502 = 0;
    uVar15 = DAT_00f86e;
    uVar15 = (ushort)DAT_00f50c << 8 & uVar15;
    if ((uVar15 & 0x100) != 0) {
      uVar19 = DAT_00f858;
      DAT_00f858 = uVar19 | 2;
    }
    if ((uVar15 & 0x200) != 0) {
      uVar15 = DAT_00f858;
      DAT_00f858 = uVar15 | 8;
    }
    uVar19 = DAT_00f864;
    uVar23 = DAT_00f866;
    uVar15 = DAT_00f85c;
    DAT_00f85c = uVar15 | uVar19 & uVar23;
    uVar19 = DAT_00f866;
    uVar15 = DAT_00f864;
    DAT_00f864 = uVar15 & ~uVar19;
    uVar15 = DAT_00f866;
    DAT_00f866 = uVar15 & 0x57aa;
    uVar19 = DAT_00f858;
    uVar15 = DAT_00f86a;
    DAT_00f86a = uVar15 | uVar19;
    uVar23 = DAT_00f85a;
    uVar15 = DAT_00f85c;
    uVar15 = uVar19 | uVar23 | uVar15;
    DAT_00f85e = uVar15;
    return uVar15;
  case 0xf8:
    uVar15 = DAT_00d4f2;
    DAT_00f912 = uVar15 & 0x3ff;
    cRam00f560 = DAT_00f562;
    uVar15 = P3;
    P3 = uVar15 | 0x40;
    DAT_00f55f = 6;
    goto LAB_0eecb0;
  case 0xf9:
    uVar15 = unaff_r6 + in_r1;
    do {
      do {
        uVar19 = v_ssc_job_flags;
      } while ((uVar19 & 0x100) != 0);
      uVar19 = v_ssc_job_flags;
      if ((uVar19 & 1) == 0) {
        if (unaff_r7 == (undefined1 *)(*(ushort *)((uint3)(unaff_r8 + 2 & 0x3fff) + 0xf0000) >> 1))
        {
          uVar18 = DAT_00fb48;
          *(undefined2 *)
           ((uint3)(*(ushort *)((uint3)(unaff_r8 + 4 & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000) =
               uVar18;
        }
        else {
          uVar18 = DAT_00fb48;
          *(undefined2 *)((uint3)(unaff_CP & 0x3fff) + 0xf0000) = uVar18;
        }
      }
      else {
        uVar15 = (ushort)(byte)((char)uVar15 + 1);
      }
      uVar19 = v_ssc_job_flags;
      if (((uVar19 & 1) == 0) || (4 < (byte)uVar15)) {
        if (4 < (byte)uVar15) {
          unaff_r9 = unaff_r9 | 1;
        }
        unaff_CP = unaff_CP + 2;
        param_5 = param_5 + 1;
        unaff_r7 = unaff_r7 + 1;
        while (((undefined1 *)((*(ushort *)((uint3)(unaff_r8 + 2 & 0x3fff) + 0xf0000) >> 1) + 1) <=
                unaff_r7 || ((unaff_r9 & 1) != 0))) {
          uVar15 = unaff_r8;
          if (((unaff_r9 & 1) == 0) &&
             (uVar19 = *(ushort *)((uint3)(unaff_r8 & 0x3fff) + 0xf0000),
             sVar21 = lib_crc16_arc_far(0,uVar19 & 0x3fff,
                                        *(undefined2 *)((uint3)((uVar19 >> 0xe) << 1) + 0xfe00),
                                        *(undefined2 *)((uint3)(unaff_r8 + 2 & 0x3fff) + 0xf0000)),
             *(short *)((uint3)(*(ushort *)((uint3)(unaff_r8 + 4 & 0x3fff) + 0xf0000) & 0x3fff) +
                       0xf0000) == sVar21)) {
            uVar19 = DAT_00fdaa;
            DAT_00fdaa = uVar19 | 0x800;
          }
          while( true ) {
            while( true ) {
              sVar21 = unaff_00000002 + (*(ushort *)((uint3)(uVar15 + 2 & 0x3fff) + 0xf0000) >> 1);
              unaff_00000002 = sVar21 + 1;
              unaff_r8 = uVar15 + 0xc;
              uVar19 = *(ushort *)((uint3)(unaff_r8 & 0x3fff) + 0xf0000);
              unaff_00000004 = unaff_00000004 + '\x01';
              if ((unaff_r8 == 0) || (uVar19 == 0)) {
                bVar24 = true;
              }
              else {
                bVar24 = false;
              }
              if (bVar24) {
                DAT_00d4b0 = 0x49ae;
                DAT_00d4b8 = DAT_0f09ae;
                DAT_00d4ba = 0;
                DAT_00e3bb = 0;
                uVar19 = nvm_eeprom_sm_event(1);
                uVar15 = DAT_00fdf8;
                if ((uVar15 & 0x200) == 0) {
                  uVar15 = DAT_00fdaa;
                  DAT_00fdaa = uVar15 & 0xfdff;
                }
                else {
                  uVar15 = DAT_00fd90;
                  if ((uVar15 & 1) != 0) {
                    cVar12 = DAT_00c287;
                    DAT_00c287 = cVar12 + '\x01';
                  }
                  uVar15 = v_fuel_tc_flags;
                  if ((uVar15 & 0x8000) != 0) {
                    sVar21 = DAT_00c372;
                    DAT_00c372 = sVar21 + 1;
                  }
                }
                uVar15 = DAT_00fdf8;
                DAT_00fdf8 = uVar15 | 0x200;
                return uVar19;
              }
              uVar23 = DAT_00fdaa;
              DAT_00fdaa = uVar23 & 0xf7ff;
              param_5 = sVar21 + 0xe;
              uVar23 = 0;
              bVar24 = false;
              while ((uVar23 < (*(ushort *)((uint3)(uVar15 + 0xe & 0x3fff) + 0xf0000) >> 1) + 1 &&
                     (!bVar24))) {
                bVar13 = 0;
                do {
                  nvm_eeprom_read_word(param_5);
                  do {
                    uVar4 = v_ssc_job_flags;
                  } while ((uVar4 & 0x100) != 0);
                  uVar4 = v_ssc_job_flags;
                  if ((uVar4 & 1) == 0) {
                    if (uVar23 == *(ushort *)((uint3)(uVar15 + 0xe & 0x3fff) + 0xf0000) >> 1) {
                      uVar18 = DAT_00fb48;
                      *(undefined2 *)
                       ((uint3)(*(ushort *)((uint3)(uVar15 + 0x10 & 0x3fff) + 0xf0000) & 0x3fff) +
                       0xf0000) = uVar18;
                    }
                    else {
                      uVar18 = DAT_00fb48;
                      *(undefined2 *)((uint3)(uVar19 & 0x3fff) + 0xf0000) = uVar18;
                    }
                  }
                  else {
                    bVar13 = bVar13 + 1;
                  }
                  uVar4 = v_ssc_job_flags;
                } while (((uVar4 & 1) != 0) && (bVar13 < 5));
                if (4 < bVar13) {
                  bVar24 = true;
                }
                uVar19 = uVar19 + 2;
                param_5 = param_5 + 1;
                uVar23 = uVar23 + 1;
              }
              if ((!bVar24) &&
                 (uVar19 = *(ushort *)((uint3)(unaff_r8 & 0x3fff) + 0xf0000),
                 sVar16 = lib_crc16_arc_far(0,uVar19 & 0x3fff,
                                            *(undefined2 *)((uint3)((uVar19 >> 0xe) << 1) + 0xfe00),
                                            *(undefined2 *)
                                             ((uint3)(uVar15 + 0xe & 0x3fff) + 0xf0000)),
                 *(short *)((uint3)(*(ushort *)((uint3)(uVar15 + 0x10 & 0x3fff) + 0xf0000) & 0x3fff)
                           + 0xf0000) == sVar16)) {
                uVar19 = DAT_00fdaa;
                DAT_00fdaa = uVar19 | 0x800;
              }
              sVar16 = *(short *)((uint3)(*(ushort *)((uint3)(uVar15 + 0x10 & 0x3fff) + 0xf0000) &
                                         0x3fff) + 0xf0000);
              uVar19 = *(ushort *)((uint3)(unaff_r8 & 0x3fff) + 0xf0000);
              bVar24 = false;
              uVar23 = DAT_00fdaa;
              DAT_00fdaa = uVar23 & 0xfbff;
              uVar23 = 0;
              param_5 = unaff_00000002;
              while ((uVar23 < (*(ushort *)((uint3)(uVar15 + 0xe & 0x3fff) + 0xf0000) >> 1) + 1 &&
                     (!bVar24))) {
                bVar13 = 0;
                do {
                  nvm_eeprom_read_word(param_5);
                  do {
                    uVar4 = v_ssc_job_flags;
                  } while ((uVar4 & 0x100) != 0);
                  uVar4 = v_ssc_job_flags;
                  if ((uVar4 & 1) == 0) {
                    if (uVar23 == *(ushort *)((uint3)(uVar15 + 0xe & 0x3fff) + 0xf0000) >> 1) {
                      uVar18 = DAT_00fb48;
                      *(undefined2 *)
                       ((uint3)(*(ushort *)((uint3)(uVar15 + 0x10 & 0x3fff) + 0xf0000) & 0x3fff) +
                       0xf0000) = uVar18;
                    }
                    else {
                      uVar18 = DAT_00fb48;
                      *(undefined2 *)((uint3)(uVar19 & 0x3fff) + 0xf0000) = uVar18;
                    }
                  }
                  else {
                    bVar13 = bVar13 + 1;
                  }
                  uVar4 = v_ssc_job_flags;
                } while (((uVar4 & 1) != 0) && (bVar13 < 5));
                if (4 < bVar13) {
                  bVar24 = true;
                }
                uVar19 = uVar19 + 2;
                param_5 = param_5 + 1;
                uVar23 = uVar23 + 1;
              }
              if ((!bVar24) &&
                 (uVar19 = *(ushort *)((uint3)(unaff_r8 & 0x3fff) + 0xf0000),
                 sVar17 = lib_crc16_arc_far(0,uVar19 & 0x3fff,
                                            *(undefined2 *)((uint3)((uVar19 >> 0xe) << 1) + 0xfe00),
                                            *(undefined2 *)
                                             ((uint3)(uVar15 + 0xe & 0x3fff) + 0xf0000)),
                 *(short *)((uint3)(*(ushort *)((uint3)(uVar15 + 0x10 & 0x3fff) + 0xf0000) & 0x3fff)
                           + 0xf0000) == sVar17)) {
                uVar19 = DAT_00fdaa;
                DAT_00fdaa = uVar19 | 0x400;
              }
              uVar19 = DAT_00fdaa;
              if ((uVar19 & 0x400) == 0) break;
              uVar19 = DAT_00fdaa;
              if (((uVar19 & 0x800) == 0) ||
                 (uVar19 = uVar15 + 0x10, uVar15 = unaff_r8,
                 sVar16 != **(short **)((uint3)(uVar19 & 0x3fff) + 0xf0000))) {
                uVar15 = v_fuel_tc_flags;
                v_fuel_tc_flags = uVar15 | 0x8000;
                nvm_eeprom_queue_write(unaff_00000004 * '\x02' + '\x01');
                uVar15 = unaff_r8;
              }
            }
            uVar19 = DAT_00fdaa;
            if ((uVar19 & 0x800) != 0) break;
            sys_call_far_r4r5();
            uVar19 = *(ushort *)((uint3)(unaff_r8 & 0x3fff) + 0xf0000);
            uVar18 = lib_crc16_arc_far(0,uVar19 & 0x3fff,
                                       *(undefined2 *)((uint3)((uVar19 >> 0xe) << 1) + 0xfe00),
                                       *(undefined2 *)((uint3)(uVar15 + 0xe & 0x3fff) + 0xf0000));
            *(undefined2 *)
             ((uint3)(*(ushort *)((uint3)(uVar15 + 0x10 & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000) =
                 uVar18;
            uVar15 = DAT_00fdaa;
            DAT_00fdaa = uVar15 | 0x200;
            uVar15 = DAT_00fd90;
            DAT_00fd90 = uVar15 | 1;
            nvm_eeprom_queue_write(unaff_00000004 * '\x02' + '\x01');
            uVar15 = unaff_r8;
          }
          unaff_CP = *(ushort *)((uint3)(unaff_r8 & 0x3fff) + 0xf0000);
          uVar15 = v_fuel_tc_flags;
          v_fuel_tc_flags = uVar15 | 0x8000;
          unaff_r9 = 0;
          uVar15 = DAT_00fdaa;
          DAT_00fdaa = uVar15 & 0xf7ff;
          param_5 = sVar21 + 0xe;
          unaff_r7 = (undefined1 *)0x0;
        }
        uVar15 = 0;
      }
      nvm_eeprom_read_word(param_5);
    } while( true );
  case 0xfa:
    uVar15 = DAT_00d4f2;
    uVar19 = DAT_00f912;
    uVar23 = DAT_00f912;
    if (((uVar15 & 0x3ff) != uVar23 && uVar19 <= (uVar15 & 0x3ff)) ||
       (cRam00f560 = cRam00f560 + -1, cRam00f560 == '\0')) {
      DAT_00f55f = 8;
    }
    goto LAB_0eecb0;
  case 0xfb:
    do {
      uVar19 = T5IC;
    } while ((uVar19 & 0x80) != 0);
    sVar21 = v_crk_t5_ovf;
    uVar19 = sVar21 - 1;
    uVar23 = Ram00f99c;
    sVar21 = uVar15 - uVar23;
    Ram00f99c = uVar15;
    sVar16 = Ram00f99e;
    Ram00f99e = uVar19;
    if (uVar19 - sVar16 != (ushort)(uVar15 < uVar23)) {
      sVar21 = -1;
      uVar15 = DAT_00fda8;
      DAT_00fda8 = uVar15 | 0x200;
    }
    Ram00f9b8 = sVar21;
    return uVar19;
  case 0xfc:
    uVar15 = DAT_00fda4;
    DAT_00fda4 = uVar15 & 0xffdf;
    DAT_00f55f = 0;
    goto LAB_0eecb0;
  case 0xfd:
    goto code_r0x0edcec;
  case 0xfe:
    uVar15 = DAT_00fd98;
    if ((((uVar15 & 4) == 0) && (uVar15 = DAT_00f862, (uVar15 & 8) == 0)) &&
       (uVar15 = DAT_00fd9c, (uVar15 & 0x40) != 0x40)) {
      uVar15 = DAT_00fd9c;
      DAT_00fd9c = uVar15 | 0x40;
      uVar19 = v_odrvA_out;
      uVar15 = DAT_00fd9c;
      DAT_00fd9c = uVar15 & 0xff7f | ((uVar19 & 0x200) >> 9) << 7;
      uVar15 = v_odrvA_out;
      if ((uVar15 & 0x200) == 0x200) {
        uVar15 = DAT_00fd98;
        if ((uVar15 & 0x20) == 0) {
          bVar24 = true;
        }
        else {
          uVar15 = DAT_00f86a;
          in_r4 = uVar15 & 8;
          bVar24 = in_r4 == 0;
        }
      }
      else {
        uVar15 = DAT_00fd98;
        if ((uVar15 & 0x20) == 0) {
          bVar24 = false;
        }
        else {
          bVar24 = true;
        }
      }
      if (bVar24) {
        uVar15 = DAT_00fd9c;
        DAT_00fd9c = uVar15 & 0xffbf;
        uVar15 = DAT_00fd98;
        DAT_00fd98 = uVar15 & 0xfff7;
      }
      else {
        uVar18 = v_odrvA_out;
        uVar19 = PSW;
        uVar15 = v_odrvA_out;
        v_odrvA_out = uVar15 & 0xfdff | ((uVar19 & 2) >> 1 ^ 1) << 9;
        uVar15 = DAT_00fd98;
        DAT_00fd98 = uVar15 | 8;
      }
    }
    else {
      uVar15 = DAT_00fd98;
      if ((((uVar15 & 4) == 0) && (uVar15 = DAT_00f862, (uVar15 & 0x20) == 0)) &&
         (uVar15 = DAT_00fd9c, (uVar15 & 0x10) != 0x10)) {
        uVar15 = DAT_00fd9c;
        DAT_00fd9c = uVar15 | 0x10;
        uVar19 = v_odrvA_out;
        uVar15 = DAT_00fd9c;
        DAT_00fd9c = uVar15 & 0xffdf | ((uVar19 & 0x400) >> 10) << 5;
        uVar15 = v_odrvA_out;
        if ((uVar15 & 0x400) == 0x400) {
          uVar15 = DAT_00fd98;
          if ((uVar15 & 0x20) == 0) {
            bVar24 = true;
          }
          else {
            uVar15 = DAT_00f86a;
            in_r4 = uVar15 & 0x20;
            bVar24 = in_r4 == 0;
          }
        }
        else {
          uVar15 = DAT_00fd98;
          if ((uVar15 & 0x20) == 0) {
            bVar24 = false;
          }
          else {
            bVar24 = true;
          }
        }
        if (bVar24) {
          uVar15 = DAT_00fd9c;
          DAT_00fd9c = uVar15 & 0xffef;
          uVar15 = DAT_00fd98;
          DAT_00fd98 = uVar15 & 0xfff7;
        }
        else {
          uVar18 = v_odrvA_out;
          uVar19 = PSW;
          uVar15 = v_odrvA_out;
          v_odrvA_out = uVar15 & 0xfbff | ((uVar19 & 2) >> 1 ^ 1) << 10;
          uVar15 = DAT_00fd98;
          DAT_00fd98 = uVar15 | 8;
        }
      }
      else {
        uVar15 = DAT_00fd98;
        if ((((uVar15 & 4) == 0) && (uVar15 = DAT_00f862, (uVar15 & 0x200) == 0)) &&
           (uVar15 = DAT_00fd9c, (uVar15 & 0x1000) != 0x1000)) {
          uVar15 = DAT_00fd9c;
          DAT_00fd9c = uVar15 | 0x1000;
          uVar19 = v_odrvA_out;
          uVar15 = DAT_00fd9c;
          DAT_00fd9c = uVar15 & 0xdfff | ((uVar19 & 0x1000) >> 0xc) << 0xd;
          uVar15 = v_odrvA_out;
          if ((uVar15 & 0x1000) == 0x1000) {
            uVar15 = DAT_00fd98;
            if ((uVar15 & 0x20) == 0) {
              bVar24 = true;
            }
            else {
              uVar15 = DAT_00f86a;
              in_r4 = uVar15 & 0x200;
              bVar24 = in_r4 == 0;
            }
          }
          else {
            uVar15 = DAT_00fd98;
            if ((uVar15 & 0x20) == 0) {
              bVar24 = false;
            }
            else {
              bVar24 = true;
            }
          }
          if (bVar24) {
            uVar15 = DAT_00fd9c;
            DAT_00fd9c = uVar15 & 0xefff;
            uVar15 = DAT_00fd98;
            DAT_00fd98 = uVar15 & 0xfff7;
          }
          else {
            uVar18 = v_odrvA_out;
            uVar19 = PSW;
            uVar15 = v_odrvA_out;
            v_odrvA_out = uVar15 & 0xefff | ((uVar19 & 2) >> 1 ^ 1) << 0xc;
            uVar15 = DAT_00fd98;
            DAT_00fd98 = uVar15 | 8;
          }
        }
        else {
          uVar15 = DAT_00fd98;
          if ((((uVar15 & 4) == 0) && (uVar15 = DAT_00f862, (uVar15 & 2) == 0)) &&
             (uVar15 = DAT_00fd9c, (uVar15 & 4) != 4)) {
            uVar15 = DAT_00fd9c;
            DAT_00fd9c = uVar15 | 4;
            uVar19 = v_odrvA_out;
            uVar15 = DAT_00fd9c;
            DAT_00fd9c = uVar15 & 0xfff7 | ((uVar19 & 0x100) >> 8) << 3;
            uVar15 = v_odrvA_out;
            if ((uVar15 & 0x100) == 0x100) {
              uVar15 = DAT_00fd98;
              if ((uVar15 & 0x20) == 0) {
                bVar24 = true;
              }
              else {
                uVar15 = DAT_00f86a;
                in_r4 = uVar15 & 2;
                bVar24 = in_r4 == 0;
              }
            }
            else {
              uVar15 = DAT_00fd98;
              if ((uVar15 & 0x20) == 0) {
                bVar24 = false;
              }
              else {
                bVar24 = true;
              }
            }
            if (bVar24) {
              uVar15 = DAT_00fd9c;
              DAT_00fd9c = uVar15 & 0xfffb;
              uVar15 = DAT_00fd98;
              DAT_00fd98 = uVar15 & 0xfff7;
            }
            else {
              uVar18 = v_odrvA_out;
              uVar19 = PSW;
              uVar15 = v_odrvA_out;
              v_odrvA_out = uVar15 & 0xfeff | ((uVar19 & 2) >> 1 ^ 1) << 8;
              uVar15 = DAT_00fd98;
              DAT_00fd98 = uVar15 | 8;
            }
          }
        }
      }
    }
    return in_r4;
  case 0xff:
    DAT_00fb22 = uVar14;
    uVar15 = can_drv_process(0xfb22);
    v_can_tp_layer_st = 0;
    return uVar15;
  }
  return in_r4;
}


/* ---- disassembly ----
0ebf2c  scxt 0xfe10,#0xfbea
0ebf30  bfldh 0xff10,#0xf0,#0x70
0ebf34  bfldl 0xff54,#0x0,#0xf
0ebf38  movbz r2,0xf55a
0ebf3c  mov r2,[r2+#0x4b74]
0ebf40  jmpi cc_UC,[r2]
*/
