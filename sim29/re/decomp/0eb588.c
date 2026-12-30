// inj_isr_cc5_cyl1 @ 0eb588  (22 bytes)

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Instruction at (ram,0x0e76dc) overlaps instruction at (ram,0x0e76da)
    */
/* WARNING: Removing unreachable block (ram,0x0e5c96) */
/* WARNING: Removing unreachable block (ram,0x0e5b90) */
/* WARNING: Removing unreachable block (ram,0x0e5b0a) */
/* WARNING: Type propagation algorithm not settling */
/* vec 0x15 CC5IC (P2.5 active-low, bank 0xFBEA): injector firing-idx 0 (cyl 1, base tooth 63, state
   0xF557, cut 0xFDD2.0, 13-state tbl 0x90B26) */

ushort inj_isr_cc5_cyl1(ushort param_1,ushort param_2,short param_3,ushort param_4,
                       ushort unaff_00000008)

{
  short sVar1;
  uint uVar2;
  ushort uVar3;
  short sVar4;
  ushort uVar5;
  undefined2 uVar6;
  undefined1 uVar7;
  byte bVar8;
  undefined1 *puVar9;
  undefined1 *puVar10;
  char cVar11;
  ushort in_r1;
  short sVar12;
  ushort uVar13;
  ushort in_r3;
  undefined1 uVar14;
  char cVar15;
  undefined2 uVar17;
  ushort uVar18;
  ushort in_r4;
  char cVar19;
  ushort in_r5;
  byte bVar20;
  ushort unaff_r6;
  undefined1 *unaff_r7;
  ushort unaff_r8;
  short unaff_r9;
  undefined2 in_MDH;
  undefined2 in_MDL;
  ushort unaff_CP;
  undefined2 in_MDC;
  byte bVar16;
  
  uVar13 = PSW;
  PSW = uVar13 & 0xfff | 0x7000;
  uVar13 = CCM1;
  CCM1 = uVar13 | 0xf0;
  uVar13 = *(ushort *)((uint3)v_inj_cyl_state + 0x90b26);
  cVar15 = (char)in_r4;
  cVar19 = (char)(in_r4 >> 8);
  cVar11 = (char)in_r5;
  bVar16 = (byte)param_1;
  bVar20 = (byte)&stack0xfffe;
  bVar8 = (byte)&stack0xfffe;
  switch(v_inj_cyl_state) {
  case 0:
    in_r4 = 0;
    uVar13 = DAT_00fda2;
    DAT_00fda2 = uVar13 & 0xefff;
    uVar13 = DAT_00fda2;
    DAT_00fda2 = uVar13 & 0xdfff;
    bVar20 = v_inj_start_tooth + 0x3f;
    if (0x48 < bVar20) {
      bVar20 = v_inj_start_tooth - 9;
    }
    CC5 = (ushort)bVar20;
    uVar13 = CCM1;
    CCM1 = uVar13 & 0xff9f | 0xf0;
    cVar11 = T0._0_1_;
    bVar20 = -('?' - cVar11);
    if ((char)bVar20 < '\0') {
      bVar20 = bVar20 + 0x48;
    }
    if (v_inj_start_tooth <= bVar20) {
      uVar13 = CC5IC;
      CC5IC = uVar13 | 0x80;
    }
    v_inj_cyl_state = 2;
    break;
  case 1:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 2:
    puVar9 = (undefined1 *)v_inj_skip_pattern;
    uVar13 = DAT_00f8fe;
    if (puVar9 != (undefined1 *)uVar13) {
      if (((ushort)puVar9 & 0x8000) != 0) {
        puVar9 = (undefined1 *)((ushort)puVar9 & 0x7fff);
        v_inj_skip_pattern = puVar9;
        v_inj_skip_rot = 8;
      }
      DAT_00f8fe = puVar9;
    }
    uVar18 = v_inj_skip_rot;
    uVar13 = uVar18 >> 1;
    if (1 < (uVar18 & 1)) {
      uVar13 = uVar13 | 8;
    }
    v_inj_skip_rot = uVar13;
    uVar13 = DAT_00fda2;
    if (((uVar13 & 0x200) != 0) || (uVar13 = DAT_00f8fe, (uVar18 & uVar13) != 0)) {
      v_inj_cyl_state = 0;
      return in_r4;
    }
    v_inj_cyl_state = 4;
  case 4:
    uVar13 = Ram00fdd2;
    if ((uVar13 & 1) == 0) {
      uVar13 = v_inj_fired_flags;
      v_inj_fired_flags = uVar13 | 1;
      uVar13 = DAT_00fda2;
      if ((uVar13 & 0x100) == 0) {
        in_r4 = v_inj_pulse_req;
        uVar18 = Ram00f8ea;
        uVar13 = in_r4 + uVar18;
        if (CARRY2(in_r4,uVar18)) {
          uVar13 = 0xffff;
        }
        sVar12 = DAT_00f8e0;
        *(undefined2 *)(sVar12 + -2) = in_MDC;
        *(undefined2 *)(sVar12 + -4) = in_MDH;
        *(undefined2 *)(sVar12 + -6) = in_MDL;
        uVar2 = (uint)(sVar12 - 6) * (uint)uVar13;
        if (uVar2 < 0x10000000) {
          puVar9 = (undefined1 *)((short)(uVar2 >> 0x10) << 4 | (ushort)uVar2 >> 0xc);
        }
        else {
          puVar9 = (undefined1 *)0xffff;
        }
        uVar13 = v_inj_dead_time;
        puVar10 = puVar9 + uVar13;
        if (CARRY2((ushort)puVar9,uVar13)) {
          puVar10 = (undefined1 *)0xffff;
        }
        Ram00f8f2 = (ushort)puVar10 >> 1;
        __atomic(2);
        uVar13 = P2;
        P2 = uVar13 & 0xffdf;
        uVar17 = T1;
        CC5 = uVar17;
        sVar12 = CC5;
        CC5 = puVar10 + sVar12;
        uVar13 = CCM1;
        CCM1 = uVar13 & 0xff2f | 0xf0;
        if (((ushort)puVar10 & 0x8000) == 0) {
          sVar12 = T1;
          sVar1 = CC5;
          if ((sVar12 - sVar1 & 0x8000U) == 0) {
            uVar13 = CCM1;
            CCM1 = uVar13 | 0xf0;
            uVar13 = P2;
            P2 = uVar13 | 0x20;
            uVar13 = CC5IC;
            CC5IC = uVar13 | 0x80;
          }
        }
        v_inj_cyl_state = 6;
      }
      else {
        uVar18 = DAT_00f8de;
        uVar3 = v_inj_dead_time;
        uVar13 = uVar18 + (uVar3 >> 1);
        if (CARRY2(uVar18,uVar3 >> 1)) {
          uVar13 = 0xffff;
        }
        Ram00f8f2 = uVar13;
        if (uVar13 < 0x8000) {
          DAT_00f900 = 0;
          __atomic(3);
          sVar12 = T1;
          CC5 = uVar13 * 2 + sVar12;
          uVar13 = P2;
          P2 = uVar13 & 0xffdf;
          uVar13 = CCM1;
          CCM1 = uVar13 & 0xff2f | 0xf0;
          v_inj_cyl_state = 0x18;
        }
        else {
          DAT_00f900 = uVar13 + 0x8800;
          __atomic(3);
          sVar12 = T1;
          CC5 = sVar12 + -0x1000;
          uVar13 = P2;
          P2 = uVar13 & 0xffdf;
          uVar13 = CCM1;
          CCM1 = uVar13 & 0xff1f | 0xf0;
          v_inj_cyl_state = 0x14;
        }
      }
    }
    break;
  case 3:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 5:
    uVar13 = DAT_00fd92;
    if ((uVar13 & 0x200) != 0) {
      uVar13 = DAT_00fd92;
      DAT_00fd92 = uVar13 & 0xfdff;
      uVar13 = DAT_00fda2;
      DAT_00fda2 = uVar13 & 0xfdff;
    }
    if (in_r3 == 0) {
      in_r4 = v_crk_t5_ovf;
      uVar13 = CAPREL;
      if (((uVar13 & 0x8000) != 0) && (uVar18 = T5, (uVar18 & 0x8000) == 0)) {
        do {
          uVar18 = T5IC;
        } while ((uVar18 & 0x80) != 0);
        sVar12 = v_crk_t5_ovf;
        in_r4 = sVar12 - 1;
      }
      uVar3 = Ram00f99c;
      uVar18 = uVar13 - uVar3;
      Ram00f99c = uVar13;
      sVar12 = Ram00f99e;
      Ram00f99e = in_r4;
      if (in_r4 - sVar12 != (ushort)(uVar13 < uVar3)) {
        uVar18 = 0xffff;
        uVar13 = DAT_00fda8;
        DAT_00fda8 = uVar13 | 0x200;
      }
      uVar3 = Ram00f9b8;
      uVar13 = uVar18 + uVar3;
      if (CARRY2(uVar18,uVar3)) {
        uVar18 = (uVar13 >> 2) + 0x4000 + (ushort)(1 < (uVar13 & 2));
        Ram00f9b6 = uVar18;
        sVar12 = uVar13 - uVar18;
        if (uVar18 <= uVar13) {
          sVar12 = -1;
          uVar13 = DAT_00fda8;
          DAT_00fda8 = uVar13 | 0x200;
        }
      }
      else {
        sVar12 = (uVar13 >> 2) + (ushort)(1 < (uVar13 & 2));
        Ram00f9b6 = sVar12;
        sVar12 = uVar13 - sVar12;
      }
      Ram00f9be = sVar12;
    }
    else {
      uVar13 = DAT_00fda8;
      DAT_00fda8 = uVar13 & 0xfdff;
      uVar13 = DAT_00fda8;
      DAT_00fda8 = uVar13 & 0xfbff;
      uVar13 = DAT_00fda8;
      DAT_00fda8 = uVar13 & 0xefff;
      uVar13 = DAT_00fda8;
      DAT_00fda8 = uVar13 & 0xfeff;
    }
    uVar13 = v_sched_evt_en;
    v_sched_evt_en = uVar13 | 0x20;
    uVar18 = v_sched_evt_ovf;
    uVar13 = v_os_event_pend;
    uVar3 = v_sched_evt_ovf;
    v_sched_evt_ovf = uVar3 & 0xffdf | uVar18 & 0x20 | uVar13 & 0x20;
    uVar17 = v_os_event_pend;
    uVar18 = v_sched_evt_en;
    uVar13 = v_os_event_pend;
    v_os_event_pend = uVar13 & 0xffdf | uVar18 & 0x20;
    return in_r4;
  case 6:
  case 8:
    uVar13 = P2;
    P2 = uVar13 | 0x20;
    uVar13 = DAT_00fda2;
    if ((uVar13 & 0x1000) != 0) {
      uVar13 = CC5IC;
      CC5IC = uVar13 | 0x80;
      v_inj_cyl_state = 0;
      return in_r4;
    }
    uVar13 = DAT_00fda2;
    if ((uVar13 & 0x2000) != 0) {
      CC5 = 0x3f;
      uVar13 = CCM1;
      CCM1 = uVar13 & 0xff9f | 0xf0;
      cVar11 = T0._0_1_;
      bVar20 = -('\'' - cVar11);
      if ((char)bVar20 < '\0') {
        bVar20 = bVar20 + 0x48;
      }
      if (0x17 < bVar20) {
        uVar13 = CC5IC;
        CC5IC = uVar13 | 0x80;
        v_inj_cyl_state = 0;
        return in_r4;
      }
      v_inj_cyl_state = 0;
      return in_r4;
    }
    uVar18 = v_inj_pulse_req;
    uVar13 = uVar18 - in_r4;
    if (uVar13 != 0 && in_r4 <= uVar18) {
      uVar18 = DAT_00f8da;
      uVar3 = DAT_00f8da;
      if (uVar13 != uVar3 && uVar18 <= uVar13) {
        uVar18 = v_inj_pulse_req;
        __atomic(2);
        uVar3 = P2;
        P2 = uVar3 & 0xffdf;
        uVar17 = T1;
        CC5 = uVar17;
        sVar12 = CC5;
        CC5 = sVar12 + uVar13;
        uVar3 = CCM1;
        CCM1 = uVar3 & 0xff2f | 0xf0;
        if ((uVar13 & 0x8000) != 0) {
          v_inj_cyl_state = 8;
          return uVar18;
        }
        sVar12 = T1;
        sVar1 = CC5;
        if ((sVar12 - sVar1 & 0x8000U) == 0) {
          uVar13 = CCM1;
          CCM1 = uVar13 | 0xf0;
          uVar13 = P2;
          P2 = uVar13 | 0x20;
          uVar13 = CC5IC;
          CC5IC = uVar13 | 0x80;
          v_inj_cyl_state = 8;
          return uVar18;
        }
        v_inj_cyl_state = 8;
        return uVar18;
      }
    }
    v_inj_cyl_state = 0xc;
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
    bVar20 = v_inj_prime_mask;
    v_inj_prime_mask = bVar20 & 0xfe;
    uVar13 = DAT_00f8d8;
    uVar18 = v_inj_dead_time;
    puVar9 = (undefined1 *)(uVar13 + (uVar18 >> 2));
    if (CARRY2(uVar13,uVar18 >> 2)) {
      puVar9 = (undefined1 *)0xffff;
    }
    if ((undefined1 *)((short)&DAT_0f3ffe + 1U) < puVar9) {
      DAT_00f900 = puVar9 + -0x3c00;
      __atomic(3);
      sVar12 = T1;
      CC5 = sVar12 + -0x1000;
      uVar13 = P2;
      P2 = uVar13 & 0xffdf;
      uVar13 = CCM1;
      CCM1 = uVar13 & 0xff1f | 0xf0;
      v_inj_cyl_state = 0x16;
    }
    else {
      DAT_00f900 = 0;
      __atomic(3);
      sVar12 = T1;
      CC5 = (short)puVar9 * 4 + sVar12;
      uVar13 = P2;
      P2 = uVar13 & 0xffdf;
      uVar13 = CCM1;
      CCM1 = uVar13 & 0xff2f | 0xf0;
      v_inj_cyl_state = 0x10;
    }
    break;
  case 0xb:
  case 0x11:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xd:
    DAT_00f56b = DAT_00f56b + '\x01';
    return in_r4;
  case 0xe:
    uVar13 = P2;
    P2 = uVar13 | 0x20;
    break;
  case 0xf:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x10:
    uVar13 = P2;
    P2 = uVar13 | 0x20;
    DAT_00f900 = 0;
    v_inj_cyl_state = 0x12;
    break;
  case 0x13:
    return in_r4;
  case 0x14:
    uVar13 = DAT_00f900;
    sVar12 = CC5;
    if (uVar13 < 0x8000) {
      DAT_00f900 = 0;
      CC5 = uVar13 * 2 + sVar12;
      uVar13 = CCM1;
      CCM1 = uVar13 & 0xff2f | 0xf0;
      v_inj_cyl_state = 0x18;
    }
    else {
      DAT_00f900 = uVar13 + 0x8800;
      CC5 = sVar12 + -0x1000;
      uVar13 = CCM1;
      CCM1 = uVar13 & 0xff1f | 0xf0;
    }
    break;
  case 0x15:
    if (cVar15 == '\x02') {
      uVar17 = DAT_00d4da;
      uVar17 = sys_wdm_answer_2(uVar17);
      DAT_00d4d8 = uVar17;
    }
    else if (cVar15 == '\x03') {
      uVar17 = DAT_00d4da;
      uVar17 = sys_wdm_answer_3(uVar17);
      DAT_00d4d8 = uVar17;
    }
    goto LAB_0e72f8;
  case 0x16:
    uVar13 = DAT_00f900;
    sVar12 = CC5;
    if (uVar13 < 0x4000) {
      DAT_00f900 = 0;
      CC5 = uVar13 * 4 + sVar12;
      uVar13 = CCM1;
      CCM1 = uVar13 & 0xff2f | 0xf0;
      v_inj_cyl_state = 0x10;
    }
    else {
      DAT_00f900 = uVar13 + 0xc400;
      CC5 = sVar12 + -0x1000;
      uVar13 = CCM1;
      CCM1 = uVar13 & 0xff1f | 0xf0;
    }
    break;
  case 0x17:
    uVar17 = T0;
    DAT_00f98e = uVar17;
    DAT_00f990 = 0;
    return in_r4;
  case 0x18:
    DAT_00f900 = 0;
    uVar13 = P2;
    P2 = uVar13 | 0x20;
    uVar13 = CC5IC;
    CC5IC = uVar13 & 0xff7f;
    break;
  case 0x19:
    goto code_r0x0ed6b8;
  case 0x1a:
    uVar13 = DAT_00fda2;
    DAT_00fda2 = uVar13 & 0xbfff;
    uVar13 = DAT_00fda2;
    DAT_00fda2 = uVar13 & 0x7fff;
    bVar20 = v_inj_start_tooth + 9;
    if (0x48 < bVar20) {
      bVar20 = v_inj_start_tooth - 0x3f;
    }
    CC6 = (ushort)bVar20;
    uVar13 = CCM1;
    CCM1 = uVar13 & 0xf0ff | 0x600;
    cVar11 = T0._0_1_;
    bVar20 = -('\t' - cVar11);
    if ((char)bVar20 < '\0') {
      bVar20 = bVar20 + 0x48;
    }
    if (v_inj_start_tooth <= bVar20) {
      uVar13 = CC6IC;
      CC6IC = uVar13 | 0x80;
    }
    DAT_00f558 = 2;
    return in_r4;
  case 0x1b:
    goto code_r0x0e20b8;
  case 0x1c:
    puVar9 = (undefined1 *)v_inj_skip_pattern;
    uVar13 = DAT_00f8fe;
    if (puVar9 != (undefined1 *)uVar13) {
      if (((ushort)puVar9 & 0x8000) != 0) {
        puVar9 = (undefined1 *)((ushort)puVar9 & 0x7fff);
        v_inj_skip_pattern = puVar9;
        v_inj_skip_rot = 8;
      }
      DAT_00f8fe = puVar9;
    }
    uVar18 = v_inj_skip_rot;
    uVar13 = uVar18 >> 1;
    if (1 < (uVar18 & 1)) {
      uVar13 = uVar13 | 8;
    }
    v_inj_skip_rot = uVar13;
    uVar13 = DAT_00fda2;
    if (((uVar13 & 0x200) != 0) || (uVar13 = DAT_00f8fe, (uVar18 & uVar13) != 0)) {
      DAT_00f558 = 0;
      return in_r4;
    }
    DAT_00f558 = 4;
  case 0x1e:
    uVar13 = Ram00fdd2;
    if ((uVar13 & 2) != 0) {
      return in_r4;
    }
    uVar13 = v_inj_fired_flags;
    v_inj_fired_flags = uVar13 | 2;
    uVar13 = DAT_00fda2;
    if ((uVar13 & 0x100) == 0) {
      uVar18 = v_inj_pulse_req;
      uVar3 = Ram00f8ec;
      uVar13 = uVar18 + uVar3;
      if (CARRY2(uVar18,uVar3)) {
        uVar13 = 0xffff;
      }
      sVar12 = DAT_00f8e2;
      *(undefined2 *)(sVar12 + -2) = in_MDC;
      *(undefined2 *)(sVar12 + -4) = in_MDH;
      *(undefined2 *)(sVar12 + -6) = in_MDL;
      uVar2 = (uint)(sVar12 - 6) * (uint)uVar13;
      if (uVar2 < 0x10000000) {
        puVar9 = (undefined1 *)((short)(uVar2 >> 0x10) << 4 | (ushort)uVar2 >> 0xc);
      }
      else {
        puVar9 = (undefined1 *)0xffff;
      }
      uVar13 = v_inj_dead_time;
      puVar10 = puVar9 + uVar13;
      if (CARRY2((ushort)puVar9,uVar13)) {
        puVar10 = (undefined1 *)0xffff;
      }
      Ram00f8f4 = (ushort)puVar10 >> 1;
      __atomic(2);
      uVar13 = P2;
      P2 = uVar13 & 0xffbf;
      uVar17 = T1;
      CC6 = uVar17;
      sVar12 = CC6;
      CC6 = puVar10 + sVar12;
      uVar13 = CCM1;
      CCM1 = uVar13 & 0xf0ff | 0xd00;
      if (((ushort)puVar10 & 0x8000) == 0) {
        sVar12 = T1;
        sVar1 = CC6;
        if ((sVar12 - sVar1 & 0x8000U) == 0) {
          uVar13 = CCM1;
          CCM1 = uVar13 & 0xf0ff;
          uVar13 = P2;
          P2 = uVar13 | 0x40;
          uVar13 = CC6IC;
          CC6IC = uVar13 | 0x80;
        }
      }
      DAT_00f558 = 6;
      return in_r4;
    }
    uVar18 = DAT_00f8de;
    uVar3 = v_inj_dead_time;
    uVar13 = uVar18 + (uVar3 >> 1);
    if (CARRY2(uVar18,uVar3 >> 1)) {
      uVar13 = 0xffff;
    }
    Ram00f8f4 = uVar13;
    if (0x7fff < uVar13) {
      DAT_00f902 = uVar13 + 0x8800;
      __atomic(3);
      sVar12 = T1;
      CC6 = sVar12 + -0x1000;
      uVar13 = P2;
      P2 = uVar13 & 0xffbf;
      uVar13 = CCM1;
      CCM1 = uVar13 & 0xf0ff | 0xe00;
      DAT_00f558 = 0x14;
      return in_r4;
    }
    DAT_00f902 = 0;
    __atomic(3);
    sVar12 = T1;
    CC6 = uVar13 * 2 + sVar12;
    uVar13 = P2;
    P2 = uVar13 & 0xffbf;
    uVar13 = CCM1;
    CCM1 = uVar13 & 0xf0ff | 0xd00;
    DAT_00f558 = 0x18;
    return in_r4;
  case 0x1d:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x1f:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x20:
  case 0x22:
    uVar13 = P2;
    P2 = uVar13 | 0x40;
  case 0xe7:
    uVar17 = Ram00e06f;
    SSCEIC = uVar17;
    uVar13 = DAT_00fda2;
    if ((uVar13 & 0x4000) == 0) {
      uVar13 = DAT_00fda2;
      if ((uVar13 & 0x8000) == 0) {
        uVar18 = v_inj_pulse_req;
        uVar13 = uVar18 - in_r5;
        if (uVar13 != 0 && in_r5 <= uVar18) {
          uVar18 = DAT_00f8da;
          uVar3 = DAT_00f8da;
          if (uVar13 != uVar3 && uVar18 <= uVar13) {
            uVar17 = v_inj_pulse_req;
            __atomic(2);
            uVar18 = P2;
            P2 = uVar18 & 0xffbf;
            uVar17 = T1;
            CC6 = uVar17;
            sVar12 = CC6;
            CC6 = sVar12 + uVar13;
            uVar18 = CCM1;
            CCM1 = uVar18 & 0xf0ff | 0xd00;
            if ((uVar13 & 0x8000) != 0) {
              DAT_00f558 = 8;
              return in_r4;
            }
            sVar12 = T1;
            sVar1 = CC6;
            if ((sVar12 - sVar1 & 0x8000U) == 0) {
              uVar13 = CCM1;
              CCM1 = uVar13 & 0xf0ff;
              uVar13 = P2;
              P2 = uVar13 | 0x40;
              uVar13 = CC6IC;
              CC6IC = uVar13 | 0x80;
              DAT_00f558 = 8;
              return in_r4;
            }
            DAT_00f558 = 8;
            return in_r4;
          }
        }
        DAT_00f558 = 0xc;
code_r0x0ebb66:
      }
      else {
        DAT_00f558 = 0;
        CC6 = 9;
        uVar13 = CCM1;
        CCM1 = uVar13 & 0xf0ff | 0x600;
        cVar11 = T0._0_1_;
        bVar20 = -('9' - cVar11);
        if ((char)bVar20 < '\0') {
          bVar20 = bVar20 + 0x48;
        }
        if (0x17 < bVar20) {
          uVar13 = CC6IC;
          CC6IC = uVar13 | 0x80;
        }
      }
    }
    else {
      DAT_00f558 = 0;
      uVar13 = CC6IC;
      CC6IC = uVar13 | 0x80;
    }
    return in_r4;
  case 0x21:
    goto code_r0x0edcb8;
  case 0x23:
    goto code_r0x0e5cba;
  case 0x24:
    bVar20 = v_inj_prime_mask;
    v_inj_prime_mask = bVar20 & 0xfd;
    uVar13 = DAT_00f8d8;
    uVar18 = v_inj_dead_time;
    puVar9 = (undefined1 *)(uVar13 + (uVar18 >> 2));
    if (CARRY2(uVar13,uVar18 >> 2)) {
      puVar9 = (undefined1 *)0xffff;
    }
    if ((undefined1 *)((short)&DAT_0f3ffe + 1U) < puVar9) {
      DAT_00f902 = puVar9 + -0x3c00;
      __atomic(3);
      sVar12 = T1;
      CC6 = sVar12 + -0x1000;
      uVar13 = P2;
      P2 = uVar13 & 0xffbf;
      uVar13 = CCM1;
      CCM1 = uVar13 & 0xf0ff | 0xe00;
      DAT_00f558 = 0x16;
      return in_r4;
    }
    DAT_00f902 = 0;
    __atomic(3);
    sVar12 = T1;
    CC6 = (short)puVar9 * 4 + sVar12;
    uVar13 = P2;
    P2 = uVar13 & 0xffbf;
    uVar13 = CCM1;
    CCM1 = uVar13 & 0xf0ff | 0xd00;
    DAT_00f558 = 0x10;
    return in_r4;
  case 0x25:
  case 0x2b:
    if (bVar16 == 0) {
      CC5IC = 0;
      uVar13 = CCM1;
      CCM1 = uVar13 | 0xf0;
      uVar13 = DP2;
      DP2 = uVar13 & 0xffdf;
      uVar13 = P2;
      P2 = uVar13 | 0x20;
      uVar13 = DP2;
      DP2 = uVar13 | 0x20;
      CC5IC = 0x5c;
      uVar13 = P2;
      P2 = uVar13 & 0xffdf;
      sVar12 = T1;
      param_1 = sVar12 + param_2;
      CC5 = param_1;
      uVar13 = CCM1;
      CCM1 = uVar13 & 0xff2f | 0xf0;
      if (param_2 < 0x8000) {
        sVar12 = T1;
        sVar1 = CC5;
        param_1 = sVar12 - sVar1;
        if (param_1 < 0x8000) {
          uVar13 = CCM1;
          CCM1 = uVar13 | 0xf0;
          uVar13 = P2;
          P2 = uVar13 | 0x20;
        }
      }
    }
    else if (bVar16 == 1) {
      CC6IC = 0;
      uVar13 = CCM1;
      CCM1 = uVar13 & 0xf0ff;
      uVar13 = DP2;
      DP2 = uVar13 & 0xffbf;
      uVar13 = P2;
      P2 = uVar13 | 0x40;
      uVar13 = DP2;
      DP2 = uVar13 | 0x40;
      CC6IC = 0x5d;
      uVar13 = P2;
      P2 = uVar13 & 0xffbf;
      sVar12 = T1;
      param_1 = sVar12 + param_2;
      CC6 = param_1;
      uVar13 = CCM1;
      CCM1 = uVar13 & 0xf0ff | 0xd00;
      if (param_2 < 0x8000) {
        sVar12 = T1;
        sVar1 = CC6;
        param_1 = sVar12 - sVar1;
        if (param_1 < 0x8000) {
          uVar13 = CCM1;
          CCM1 = uVar13 & 0xf0ff;
          uVar13 = P2;
          P2 = uVar13 | 0x40;
          return param_1;
        }
      }
    }
    else if (bVar16 == 2) {
      CC1IC = 0;
      uVar13 = CCM0;
      CCM0 = uVar13 | 0xf0;
      uVar13 = DP2;
      DP2 = uVar13 & 0xfffd;
      uVar13 = P2;
      P2 = uVar13 | 2;
      uVar13 = DP2;
      DP2 = uVar13 | 2;
      CC1IC = 0x5e;
      uVar13 = P2;
      P2 = uVar13 & 0xfffd;
      sVar12 = T1;
      param_1 = sVar12 + param_2;
      CC1 = param_1;
      uVar13 = CCM0;
      CCM0 = uVar13 & 0xff2f | 0xf0;
      if (param_2 < 0x8000) {
        sVar12 = T1;
        sVar1 = CC1;
        param_1 = sVar12 - sVar1;
        if (param_1 < 0x8000) {
          uVar13 = CCM0;
          CCM0 = uVar13 | 0xf0;
          uVar13 = P2;
          P2 = uVar13 | 2;
          return param_1;
        }
      }
    }
    else if (bVar16 == 3) {
      CC4IC = 0;
      uVar13 = CCM1;
      CCM1 = uVar13 | 0xf;
      uVar13 = DP2;
      DP2 = uVar13 & 0xffef;
      uVar13 = P2;
      P2 = uVar13 | 0x10;
      uVar13 = DP2;
      DP2 = uVar13 | 0x10;
      CC4IC = 0x5f;
      uVar13 = P2;
      P2 = uVar13 & 0xffef;
      sVar12 = T1;
      param_1 = sVar12 + param_2;
      CC4 = param_1;
      uVar13 = CCM1;
      CCM1 = uVar13 & 0xfff2 | 0xf;
      if (param_2 < 0x8000) {
        sVar12 = T1;
        sVar1 = CC4;
        param_1 = sVar12 - sVar1;
        if (param_1 < 0x8000) {
          uVar13 = CCM1;
          CCM1 = uVar13 | 0xf;
          uVar13 = P2;
          P2 = uVar13 | 0x10;
          return param_1;
        }
      }
    }
    return param_1;
  case 0x26:
  case 0x2c:
    goto code_r0x0ebb66;
  case 0x27:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x28:
    uVar13 = P2;
    P2 = uVar13 | 0x40;
    return in_r4;
  case 0x29:
    cVar11 = T0._0_1_;
    bVar20 = -('\x15' - cVar11);
    if ((char)bVar20 < '\0') {
      bVar20 = bVar20 + 0x48;
    }
    if ((byte)&stack0xfffe <= bVar20) {
      uVar13 = CC4IC;
      CC4IC = uVar13 | 0x80;
    }
    uVar17 = v_inj_fired_flags;
    DAT_00f54a = DAT_00f54a & 0xf7 | (byte)uVar17 & 8;
    uVar13 = v_inj_fired_flags;
    v_inj_fired_flags = uVar13 & 0xfff7;
    return in_r4;
  case 0x2a:
    uVar13 = P2;
    P2 = uVar13 | 0x40;
    DAT_00f902 = 0;
    DAT_00f558 = 0x12;
    return in_r4;
  case 0x2d:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x2e:
    uVar13 = DAT_00f902;
    sVar12 = CC6;
    if (0x7fff < uVar13) {
      DAT_00f902 = uVar13 + 0x8800;
      CC6 = sVar12 + -0x1000;
      uVar13 = CCM1;
      CCM1 = uVar13 & 0xf0ff | 0xe00;
      return in_r4;
    }
    DAT_00f902 = 0;
    CC6 = uVar13 * 2 + sVar12;
    uVar13 = CCM1;
    CCM1 = uVar13 & 0xf0ff | 0xd00;
    DAT_00f558 = 0x18;
    return in_r4;
  case 0x2f:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x30:
    uVar13 = DAT_00f902;
    sVar12 = CC6;
    if (0x3fff < uVar13) {
      DAT_00f902 = uVar13 + 0xc400;
      CC6 = sVar12 + -0x1000;
      uVar13 = CCM1;
      CCM1 = uVar13 & 0xf0ff | 0xe00;
      return in_r4;
    }
    DAT_00f902 = 0;
    CC6 = uVar13 * 4 + sVar12;
    uVar13 = CCM1;
    CCM1 = uVar13 & 0xf0ff | 0xd00;
    DAT_00f558 = 0x10;
    return in_r4;
  case 0x31:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x32:
    DAT_00f902 = 0;
    uVar13 = P2;
    P2 = uVar13 | 0x40;
    uVar13 = CC6IC;
    CC6IC = uVar13 & 0xff7f;
    return in_r4;
  case 0x33:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x34:
    uVar13 = DAT_00fda4;
    DAT_00fda4 = uVar13 & 0xfffe;
    uVar13 = DAT_00fda4;
    DAT_00fda4 = uVar13 & 0xfffd;
    bVar20 = v_inj_start_tooth + 0x1b;
    if (0x48 < bVar20) {
      bVar20 = v_inj_start_tooth - 0x2d;
    }
    CC1 = (ushort)bVar20;
    uVar13 = CCM0;
    CCM0 = uVar13 & 0xff9f | 0xf0;
    cVar11 = T0._0_1_;
    bVar20 = -('\x1b' - cVar11);
    if ((char)bVar20 < '\0') {
      bVar20 = bVar20 + 0x48;
    }
    if (v_inj_start_tooth <= bVar20) {
      uVar13 = CC1IC;
      CC1IC = uVar13 | 0x80;
    }
    DAT_00f559 = 2;
    return in_r4;
  case 0x35:
    do {
      uVar13 = *(ushort *)((uint3)((ushort)unaff_r7 & 0x3fff) + 0xf0000);
      uVar13 = *(short *)((uint3)(*(ushort *)((uint3)((ushort)unaff_r7 & 0x3fff) + 0xf0000) & 0x3fff
                                 ) + 0xf0000) << 0xd |
               *(ushort *)((uint3)(uVar13 & 0x3fff) + 0xf0000) >> 3 |
               *(short *)((uint3)(uVar13 + 2 & 0x3fff) + 0xf0000) << 0xd;
      while( true ) {
        *(ushort *)((uint3)(unaff_r8 + 2 & 0x3fff) + 0xf0000) = uVar13;
        if ((*(ushort *)
              ((uint3)(*(short *)((uint3)((ushort)unaff_r7 & 0x3fff) + 0xf0000) + 2U & 0x3fff) +
              0xf0000) & 0x8000) == 0) {
          uVar13 = 0;
        }
        else {
          uVar13 = *(short *)((uint3)(*(ushort *)((uint3)((ushort)unaff_r7 & 0x3fff) + 0xf0000) &
                                     0x3fff) + 0xf0000) << 0xb |
                   (*(ushort *)
                     ((uint3)(*(ushort *)((uint3)((ushort)unaff_r7 & 0x3fff) + 0xf0000) & 0x3fff) +
                     0xf0000) & 0x1fff) >> 5;
        }
        *(ushort *)((uint3)(unaff_r8 + 4 & 0x3fff) + 0xf0000) = uVar13;
        *(byte *)((uint3)(unaff_r8 + 6 & 0x3fff) + 0xf0000) =
             (*(char *)((uint3)(unaff_CP + 5 & 0x3fff) + 0xf0000) << 2 |
              (byte)(((short)(*(byte *)((uint3)(in_r1 & 0x3fff) + 0xf0000) & 2) >> 1) << 1) |
             (byte)((ushort)*(undefined2 *)
                             ((uint3)(*(short *)((uint3)((ushort)unaff_r7 & 0x3fff) + 0xf0000) + 2U
                                     & 0x3fff) + 0xf0000) >> 0xf)) << 2;
        uVar13 = unaff_r6;
        uVar18 = unaff_r8;
        while( true ) {
          can_memcpy_thunk(uVar18 + 7,&stack0x0000,8);
          bVar20 = (char)uVar13 + 1;
          unaff_r6 = (ushort)bVar20;
          unaff_r8 = uVar18 + 0x10;
          if (0xf < bVar20) {
            DAT_0f2f00 = DAT_0f2f00 & 0xfffe;
            return DAT_0f2f00;
          }
          if ((unaff_00000008 >> (uVar13 & 0xff) & 1) != 0) break;
          if (bVar20 == 1) {
            *(undefined2 *)((uint3)(unaff_r8 & 0x3fff) + 0xf0000) = 0x55a5;
            *(undefined1 *)((uint3)(uVar18 + 0x16 & 0x3fff) + 0xf0000) = 8;
          }
          else {
            *(undefined2 *)((uint3)(unaff_r8 & 0x3fff) + 0xf0000) = 0x5555;
            *(undefined1 *)((uint3)(uVar18 + 0x16 & 0x3fff) + 0xf0000) = 0;
          }
          *(undefined2 *)((uint3)(uVar18 + 0x12 & 0x3fff) + 0xf0000) = 0xffff;
          *(undefined2 *)((uint3)(uVar18 + 0x14 & 0x3fff) + 0xf0000) = 0xffff;
          uVar13 = unaff_r6;
          uVar18 = unaff_r8;
        }
        unaff_r7 = *(undefined1 **)((uint3)bVar20 * 2 + 0x90698);
        unaff_CP = *(ushort *)((uint3)((ushort)(unaff_r7 + 4) & 0x3fff) + 0xf0000);
        in_r1 = unaff_CP + 1;
        if ((*(byte *)((uint3)(in_r1 & 0x3fff) + 0xf0000) & 2) == 2) {
          if (((*(char *)((uint3)((ushort)(unaff_r7 + 7) & 0x3fff) + 0xf0000) == '\0') &&
              (*(char *)((uint3)*(byte *)((uint3)(unaff_CP & 0x3fff) + 0xf0000) + 0x906b8) == -1))
             && (*(short *)((uint3)(unaff_CP + 10 & 0x3fff) + 0xf0000) == 0 &&
                 *(short *)((uint3)(unaff_CP + 0xc & 0x3fff) + 0xf0000) == 0)) {
            uVar17 = 0x5595;
          }
          else {
            uVar17 = 0x55a5;
          }
        }
        else {
          uVar17 = 0x5599;
        }
        *(undefined2 *)((uint3)(unaff_r8 & 0x3fff) + 0xf0000) = uVar17;
        if ((*(ushort *)
              ((uint3)(*(short *)((uint3)((ushort)unaff_r7 & 0x3fff) + 0xf0000) + 2U & 0x3fff) +
              0xf0000) & 0x8000) == 0) break;
        uVar13 = (*(ushort *)
                   ((uint3)(*(short *)((uint3)((ushort)unaff_r7 & 0x3fff) + 0xf0000) + 2U & 0x3fff)
                   + 0xf0000) & 0x1fff) >> 5 |
                 *(short *)((uint3)(*(short *)((uint3)((ushort)unaff_r7 & 0x3fff) + 0xf0000) + 2U &
                                   0x3fff) + 0xf0000) << 0xb |
                 (*(ushort *)
                   ((uint3)(*(ushort *)((uint3)((ushort)unaff_r7 & 0x3fff) + 0xf0000) & 0x3fff) +
                   0xf0000) & 0xe000) >> 5;
      }
    } while( true );
  case 0x36:
    puVar9 = (undefined1 *)v_inj_skip_pattern;
    uVar13 = DAT_00f8fe;
    if (puVar9 != (undefined1 *)uVar13) {
      if (((ushort)puVar9 & 0x8000) != 0) {
        puVar9 = (undefined1 *)((ushort)puVar9 & 0x7fff);
        v_inj_skip_pattern = puVar9;
        v_inj_skip_rot = 8;
      }
      DAT_00f8fe = puVar9;
    }
    uVar18 = v_inj_skip_rot;
    uVar13 = uVar18 >> 1;
    if (1 < (uVar18 & 1)) {
      uVar13 = uVar13 | 8;
    }
    v_inj_skip_rot = uVar13;
    uVar13 = DAT_00fda2;
    if (((uVar13 & 0x200) != 0) || (uVar13 = DAT_00f8fe, (uVar18 & uVar13) != 0)) {
      DAT_00f559 = 0;
      return in_r4;
    }
    DAT_00f559 = 4;
  case 0x38:
    uVar13 = Ram00fdd2;
    if ((uVar13 & 4) != 0) {
      return in_r4;
    }
    uVar13 = v_inj_fired_flags;
    v_inj_fired_flags = uVar13 | 4;
    uVar13 = DAT_00fda2;
    if ((uVar13 & 0x100) == 0) {
      uVar18 = v_inj_pulse_req;
      uVar3 = Ram00f8ee;
      uVar13 = uVar18 + uVar3;
      if (CARRY2(uVar18,uVar3)) {
        uVar13 = 0xffff;
      }
      sVar12 = DAT_00f8e4;
      *(undefined2 *)(sVar12 + -2) = in_MDC;
      *(undefined2 *)(sVar12 + -4) = in_MDH;
      *(undefined2 *)(sVar12 + -6) = in_MDL;
      uVar2 = (uint)(sVar12 - 6) * (uint)uVar13;
      if (uVar2 < 0x10000000) {
        puVar9 = (undefined1 *)((short)(uVar2 >> 0x10) << 4 | (ushort)uVar2 >> 0xc);
      }
      else {
        puVar9 = (undefined1 *)0xffff;
      }
      uVar13 = v_inj_dead_time;
      puVar10 = puVar9 + uVar13;
      if (CARRY2((ushort)puVar9,uVar13)) {
        puVar10 = (undefined1 *)0xffff;
      }
      Ram00f8f6 = (ushort)puVar10 >> 1;
      __atomic(2);
      uVar13 = P2;
      P2 = uVar13 & 0xfffd;
      uVar17 = T1;
      CC1 = uVar17;
      sVar12 = CC1;
      CC1 = puVar10 + sVar12;
      uVar13 = CCM0;
      CCM0 = uVar13 & 0xff2f | 0xf0;
      if (((ushort)puVar10 & 0x8000) == 0) {
        sVar12 = T1;
        sVar1 = CC1;
        if ((sVar12 - sVar1 & 0x8000U) == 0) {
          uVar13 = CCM0;
          CCM0 = uVar13 | 0xf0;
          uVar13 = P2;
          P2 = uVar13 | 2;
          uVar13 = CC1IC;
          CC1IC = uVar13 | 0x80;
        }
      }
      DAT_00f559 = 6;
      return in_r4;
    }
    uVar18 = DAT_00f8de;
    uVar3 = v_inj_dead_time;
    uVar13 = uVar18 + (uVar3 >> 1);
    if (CARRY2(uVar18,uVar3 >> 1)) {
      uVar13 = 0xffff;
    }
    Ram00f8f6 = uVar13;
    if (0x7fff < uVar13) {
      DAT_00f904 = uVar13 + 0x8800;
      __atomic(3);
      sVar12 = T1;
      CC1 = sVar12 + -0x1000;
      uVar13 = P2;
      P2 = uVar13 & 0xfffd;
      uVar13 = CCM0;
      CCM0 = uVar13 & 0xff1f | 0xf0;
      DAT_00f559 = 0x14;
      return in_r4;
    }
    DAT_00f904 = 0;
    __atomic(3);
    sVar12 = T1;
    CC1 = uVar13 * 2 + sVar12;
    uVar13 = P2;
    P2 = uVar13 & 0xfffd;
    uVar13 = CCM0;
    CCM0 = uVar13 & 0xff2f | 0xf0;
    DAT_00f559 = 0x18;
    return in_r4;
  case 0x37:
    return in_r4;
  case 0x39:
    goto code_r0x0e14bc;
  case 0x3a:
  case 0x3c:
    uVar13 = P2;
    P2 = uVar13 | 2;
    uVar13 = DAT_00fda4;
    if ((uVar13 & 1) != 0) {
      uVar13 = CC1IC;
      CC1IC = uVar13 | 0x80;
      DAT_00f559 = 0;
      return in_r4;
    }
    uVar13 = DAT_00fda4;
    if ((uVar13 & 2) != 0) {
      CC1 = 0x1b;
      uVar13 = CCM0;
      CCM0 = uVar13 & 0xff9f | 0xf0;
      cVar11 = T0._0_1_;
      bVar20 = -('\x03' - cVar11);
      if ((char)bVar20 < '\0') {
        bVar20 = bVar20 + 0x48;
      }
      if (0x17 < bVar20) {
        uVar13 = CC1IC;
        CC1IC = uVar13 | 0x80;
        DAT_00f559 = 0;
        return in_r4;
      }
      DAT_00f559 = 0;
      return in_r4;
    }
    uVar18 = v_inj_pulse_req;
    uVar13 = uVar18 - unaff_r6;
    if (uVar13 != 0 && unaff_r6 <= uVar18) {
      uVar18 = DAT_00f8da;
      uVar3 = DAT_00f8da;
      if (uVar13 != uVar3 && uVar18 <= uVar13) {
        uVar17 = v_inj_pulse_req;
        __atomic(2);
        uVar18 = P2;
        P2 = uVar18 & 0xfffd;
        uVar17 = T1;
        CC1 = uVar17;
        sVar12 = CC1;
        CC1 = sVar12 + uVar13;
        uVar18 = CCM0;
        CCM0 = uVar18 & 0xff2f | 0xf0;
        if ((uVar13 & 0x8000) != 0) {
          DAT_00f559 = 8;
          return in_r4;
        }
        sVar12 = T1;
        sVar1 = CC1;
        if ((sVar12 - sVar1 & 0x8000U) == 0) {
          uVar13 = CCM0;
          CCM0 = uVar13 | 0xf0;
          uVar13 = P2;
          P2 = uVar13 | 2;
          uVar13 = CC1IC;
          CC1IC = uVar13 | 0x80;
          DAT_00f559 = 8;
          return in_r4;
        }
        DAT_00f559 = 8;
        return in_r4;
      }
    }
    DAT_00f559 = 0xc;
    return in_r4;
  case 0x3b:
    goto code_r0x0e14be;
  case 0x3d:
    uVar18 = Ram00ffa8;
    if ((uVar18 & 1) == 0) {
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
    uVar18 = Ram00ffa8;
    Ram00ffa8 = uVar18 & 0xfffe;
    bVar20 = DAT_00f842._1_1_;
    DAT_00f842._1_1_ = bVar20 - (byte)uVar13;
    uVar18 = DAT_00fd96;
    DAT_00fd96 = uVar18 | 0x100;
    DAT_00f7cc = 0x3c;
    v_sched_q3_head = v_sched_q3_head + 1 & 0x1f;
    sRam0f083d = (sRam0f083d - in_r4) - (ushort)(bVar20 < (byte)uVar13);
    return 0x3c;
  case 0x3e:
    bVar20 = v_inj_prime_mask;
    v_inj_prime_mask = bVar20 & 0xfb;
    uVar13 = DAT_00f8d8;
    uVar18 = v_inj_dead_time;
    puVar9 = (undefined1 *)(uVar13 + (uVar18 >> 2));
    if (CARRY2(uVar13,uVar18 >> 2)) {
      puVar9 = (undefined1 *)0xffff;
    }
    if ((undefined1 *)((short)&DAT_0f3ffe + 1U) < puVar9) {
      DAT_00f904 = puVar9 + -0x3c00;
      __atomic(3);
      sVar12 = T1;
      CC1 = sVar12 + -0x1000;
      uVar13 = P2;
      P2 = uVar13 & 0xfffd;
      uVar13 = CCM0;
      CCM0 = uVar13 & 0xff1f | 0xf0;
      DAT_00f559 = 0x16;
      return in_r4;
    }
    DAT_00f904 = 0;
    __atomic(3);
    sVar12 = T1;
    CC1 = (short)puVar9 * 4 + sVar12;
    uVar13 = P2;
    P2 = uVar13 & 0xfffd;
    uVar13 = CCM0;
    CCM0 = uVar13 & 0xff2f | 0xf0;
    DAT_00f559 = 0x10;
    return in_r4;
  case 0x3f:
  case 0x45:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x40:
  case 0x46:
    return in_r4;
  case 0x41:
    goto code_r0x0e0ebe;
  case 0x42:
    uVar13 = P2;
    P2 = uVar13 | 2;
    return in_r4;
  case 0x43:
    if (in_r3 == 0xff00) {
      uVar13 = DAT_00fb82;
    }
    else {
      uVar13 = DAT_00fb82;
      in_r4 = DAT_00fb86;
      if (in_r3 < uVar13) {
        uVar13 = in_r3;
      }
    }
    sVar1 = CC11;
    sVar12 = CC11;
    CC11 = sVar12 + uVar13;
    uVar18 = CCM2;
    CCM2 = uVar18 & 0xfff | 0xe000;
    sVar12 = T1;
    if (uVar13 <= (ushort)(sVar12 - sVar1)) {
      __atomic(1);
      uVar13 = CC11IC;
      CC11IC = uVar13 & 0xff37 | 0xff;
    }
    return in_r4;
  case 0x44:
    uVar13 = P2;
    P2 = uVar13 | 2;
    DAT_00f904 = 0;
    DAT_00f559 = 0x12;
    return in_r4;
  case 0x47:
    return in_r4;
  case 0x48:
    uVar13 = DAT_00f904;
    sVar12 = CC1;
    if (0x7fff < uVar13) {
      DAT_00f904 = uVar13 + 0x8800;
      CC1 = sVar12 + -0x1000;
      uVar13 = CCM0;
      CCM0 = uVar13 & 0xff1f | 0xf0;
      return in_r4;
    }
    DAT_00f904 = 0;
    CC1 = uVar13 * 2 + sVar12;
    uVar13 = CCM0;
    CCM0 = uVar13 & 0xff2f | 0xf0;
    DAT_00f559 = 0x18;
    return in_r4;
  case 0x49:
    goto code_r0x0edebe;
  case 0x4a:
    uVar13 = DAT_00f904;
    sVar12 = CC1;
    if (0x3fff < uVar13) {
      DAT_00f904 = uVar13 + 0xc400;
      CC1 = sVar12 + -0x1000;
      uVar13 = CCM0;
      CCM0 = uVar13 & 0xff1f | 0xf0;
      return in_r4;
    }
    DAT_00f904 = 0;
    CC1 = uVar13 * 4 + sVar12;
    uVar13 = CCM0;
    CCM0 = uVar13 & 0xff2f | 0xf0;
    DAT_00f559 = 0x10;
    return in_r4;
  case 0x4b:
    goto code_r0x0e1ebe;
  case 0x4c:
    DAT_00f904 = 0;
    uVar13 = P2;
    P2 = uVar13 | 2;
    uVar13 = CC1IC;
    CC1IC = uVar13 & 0xff7f;
    return in_r4;
  case 0x4d:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x4e:
    uVar13 = DAT_00fda4;
    DAT_00fda4 = uVar13 & 0xfffb;
    uVar13 = DAT_00fda4;
    DAT_00fda4 = uVar13 & 0xfff7;
    bVar20 = v_inj_start_tooth + 0x2d;
    if (0x48 < bVar20) {
      bVar20 = v_inj_start_tooth - 0x1b;
    }
    CC4 = (ushort)bVar20;
    uVar13 = CCM1;
    CCM1 = uVar13 & 0xfff9 | 0xf;
    cVar11 = T0._0_1_;
    bVar20 = -('-' - cVar11);
    if ((char)bVar20 < '\0') {
      bVar20 = bVar20 + 0x48;
    }
    if (v_inj_start_tooth <= bVar20) {
      uVar13 = CC4IC;
      CC4IC = uVar13 | 0x80;
    }
    DAT_00f55a = 2;
    return in_r4;
  case 0x4f:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x50:
    puVar9 = (undefined1 *)v_inj_skip_pattern;
    uVar13 = DAT_00f8fe;
    if (puVar9 != (undefined1 *)uVar13) {
      if (((ushort)puVar9 & 0x8000) != 0) {
        puVar9 = (undefined1 *)((ushort)puVar9 & 0x7fff);
        v_inj_skip_pattern = puVar9;
        v_inj_skip_rot = 8;
      }
      DAT_00f8fe = puVar9;
    }
    uVar18 = v_inj_skip_rot;
    uVar13 = uVar18 >> 1;
    if (1 < (uVar18 & 1)) {
      uVar13 = uVar13 | 8;
    }
    v_inj_skip_rot = uVar13;
    uVar13 = DAT_00fda2;
    if (((uVar13 & 0x200) != 0) || (uVar13 = DAT_00f8fe, (uVar18 & uVar13) != 0)) {
      DAT_00f55a = 0;
      return in_r4;
    }
    DAT_00f55a = 4;
  case 0x52:
    uVar13 = Ram00fdd2;
    if ((uVar13 & 8) != 0) {
      return in_r4;
    }
    uVar13 = v_inj_fired_flags;
    v_inj_fired_flags = uVar13 | 8;
    uVar13 = DAT_00fda2;
    if ((uVar13 & 0x100) == 0) {
      uVar18 = v_inj_pulse_req;
      uVar3 = Ram00f8f0;
      uVar13 = uVar18 + uVar3;
      if (CARRY2(uVar18,uVar3)) {
        uVar13 = 0xffff;
      }
      sVar12 = DAT_00f8e6;
      *(undefined2 *)(sVar12 + -2) = in_MDC;
      *(undefined2 *)(sVar12 + -4) = in_MDH;
      *(undefined2 *)(sVar12 + -6) = in_MDL;
      uVar2 = (uint)(sVar12 - 6) * (uint)uVar13;
      if (uVar2 < 0x10000000) {
        puVar9 = (undefined1 *)((short)(uVar2 >> 0x10) << 4 | (ushort)uVar2 >> 0xc);
      }
      else {
        puVar9 = (undefined1 *)0xffff;
      }
      uVar13 = v_inj_dead_time;
      puVar10 = puVar9 + uVar13;
      if (CARRY2((ushort)puVar9,uVar13)) {
        puVar10 = (undefined1 *)0xffff;
      }
      Ram00f8f8 = (ushort)puVar10 >> 1;
      __atomic(2);
      uVar13 = P2;
      P2 = uVar13 & 0xffef;
      uVar17 = T1;
      CC4 = uVar17;
      sVar12 = CC4;
      CC4 = puVar10 + sVar12;
      uVar13 = CCM1;
      CCM1 = uVar13 & 0xfff2 | 0xf;
      if (((ushort)puVar10 & 0x8000) == 0) {
        sVar12 = T1;
        sVar1 = CC4;
        if ((sVar12 - sVar1 & 0x8000U) == 0) {
          uVar13 = CCM1;
          CCM1 = uVar13 | 0xf;
          uVar13 = P2;
          P2 = uVar13 | 0x10;
          uVar13 = CC4IC;
          CC4IC = uVar13 | 0x80;
        }
      }
      DAT_00f55a = 6;
      return in_r4;
    }
    uVar18 = DAT_00f8de;
    uVar3 = v_inj_dead_time;
    uVar13 = uVar18 + (uVar3 >> 1);
    if (CARRY2(uVar18,uVar3 >> 1)) {
      uVar13 = 0xffff;
    }
    Ram00f8f8 = uVar13;
    if (0x7fff < uVar13) {
      DAT_00f906 = uVar13 + 0x8800;
      __atomic(3);
      sVar12 = T1;
      CC4 = sVar12 + -0x1000;
      uVar13 = P2;
      P2 = uVar13 & 0xffef;
      uVar13 = CCM1;
      CCM1 = uVar13 & 0xfff1 | 0xf;
      DAT_00f55a = 0x14;
      return in_r4;
    }
    DAT_00f906 = 0;
    __atomic(3);
    sVar12 = T1;
    CC4 = uVar13 * 2 + sVar12;
    uVar13 = P2;
    P2 = uVar13 & 0xffef;
    uVar13 = CCM1;
    CCM1 = uVar13 & 0xfff2 | 0xf;
    DAT_00f55a = 0x18;
    return in_r4;
  case 0x51:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x53:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x54:
  case 0x56:
    uVar13 = P2;
    P2 = uVar13 | 0x10;
    uVar13 = DAT_00fda4;
    if ((uVar13 & 4) != 0) {
      uVar13 = CC4IC;
      CC4IC = uVar13 | 0x80;
      DAT_00f55a = 0;
      return in_r4;
    }
    uVar13 = DAT_00fda4;
    if ((uVar13 & 8) != 0) {
      CC4 = 0x2d;
      uVar13 = CCM1;
      CCM1 = uVar13 & 0xfff9 | 0xf;
      cVar11 = T0._0_1_;
      bVar20 = -('\x15' - cVar11);
      if ((char)bVar20 < '\0') {
        bVar20 = bVar20 + 0x48;
      }
      if (0x17 < bVar20) {
        uVar13 = CC4IC;
        CC4IC = uVar13 | 0x80;
        DAT_00f55a = 0;
        return in_r4;
      }
      DAT_00f55a = 0;
      return in_r4;
    }
    puVar9 = (undefined1 *)v_inj_pulse_req;
    uVar13 = (short)puVar9 - (short)unaff_r7;
    if (uVar13 != 0 && unaff_r7 <= puVar9) {
      uVar18 = DAT_00f8da;
      uVar3 = DAT_00f8da;
      if (uVar13 != uVar3 && uVar18 <= uVar13) {
        uVar17 = v_inj_pulse_req;
        __atomic(2);
        uVar18 = P2;
        P2 = uVar18 & 0xffef;
        uVar17 = T1;
        CC4 = uVar17;
        sVar12 = CC4;
        CC4 = sVar12 + uVar13;
        uVar18 = CCM1;
        CCM1 = uVar18 & 0xfff2 | 0xf;
        if ((uVar13 & 0x8000) != 0) {
          DAT_00f55a = 8;
          return in_r4;
        }
        sVar12 = T1;
        sVar1 = CC4;
        if ((sVar12 - sVar1 & 0x8000U) == 0) {
          uVar13 = CCM1;
          CCM1 = uVar13 | 0xf;
          uVar13 = P2;
          P2 = uVar13 | 0x10;
          uVar13 = CC4IC;
          CC4IC = uVar13 | 0x80;
          DAT_00f55a = 8;
          return in_r4;
        }
        DAT_00f55a = 8;
        return in_r4;
      }
    }
    DAT_00f55a = 0xc;
    return in_r4;
  case 0x55:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x57:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x58:
    bVar20 = v_inj_prime_mask;
    v_inj_prime_mask = bVar20 & 0xf7;
    uVar13 = DAT_00f8d8;
    uVar18 = v_inj_dead_time;
    puVar9 = (undefined1 *)(uVar13 + (uVar18 >> 2));
    if (CARRY2(uVar13,uVar18 >> 2)) {
      puVar9 = (undefined1 *)0xffff;
    }
    if ((undefined1 *)((short)&DAT_0f3ffe + 1U) < puVar9) {
      DAT_00f906 = puVar9 + -0x3c00;
      __atomic(3);
      sVar12 = T1;
      CC4 = sVar12 + -0x1000;
      uVar13 = P2;
      P2 = uVar13 & 0xffef;
      uVar13 = CCM1;
      CCM1 = uVar13 & 0xfff1 | 0xf;
      DAT_00f55a = 0x16;
      return in_r4;
    }
    DAT_00f906 = 0;
    __atomic(3);
    sVar12 = T1;
    CC4 = (short)puVar9 * 4 + sVar12;
    uVar13 = P2;
    P2 = uVar13 & 0xffef;
    uVar13 = CCM1;
    CCM1 = uVar13 & 0xfff2 | 0xf;
    DAT_00f55a = 0x10;
    return in_r4;
  case 0x59:
                    /* WARNING: Could not recover jumptable at 0x0ed4c4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    uVar13 = (*(code *)((uint3)*(ushort *)((uint3)in_r1 + 0x90bf6) | 0xe0000))();
    return uVar13;
  case 0x5a:
  case 0x60:
    return in_r4;
  case 0x5b:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x5c:
    uVar13 = P2;
    P2 = uVar13 | 0x10;
    return in_r4;
  case 0x5d:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x5e:
    uVar13 = P2;
    P2 = uVar13 | 0x10;
    DAT_00f906 = 0;
    DAT_00f55a = 0x12;
    return in_r4;
  case 0x5f:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x61:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x62:
    uVar13 = DAT_00f906;
    sVar12 = CC4;
    if (0x7fff < uVar13) {
      DAT_00f906 = uVar13 + 0x8800;
      CC4 = sVar12 + -0x1000;
      uVar13 = CCM1;
      CCM1 = uVar13 & 0xfff1 | 0xf;
      return in_r4;
    }
    DAT_00f906 = 0;
    CC4 = uVar13 * 2 + sVar12;
    uVar13 = CCM1;
    CCM1 = uVar13 & 0xfff2 | 0xf;
    DAT_00f55a = 0x18;
    return in_r4;
  case 99:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 100:
    uVar13 = DAT_00f906;
    sVar12 = CC4;
    if (0x3fff < uVar13) {
      DAT_00f906 = uVar13 + 0xc400;
      CC4 = sVar12 + -0x1000;
      uVar13 = CCM1;
      CCM1 = uVar13 & 0xfff1 | 0xf;
      return in_r4;
    }
    DAT_00f906 = 0;
    CC4 = uVar13 * 4 + sVar12;
    uVar13 = CCM1;
    CCM1 = uVar13 & 0xfff2 | 0xf;
    DAT_00f55a = 0x10;
    return in_r4;
  case 0x65:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x66:
    DAT_00f906 = 0;
    uVar13 = P2;
    P2 = uVar13 | 0x10;
    uVar13 = CC4IC;
    CC4IC = uVar13 & 0xff7f;
    return in_r4;
  case 0x67:
    DAT_00e3e8 = 0;
  case 0x75:
  case 0x77:
  case 0x7d:
  case 0x7f:
    DAT_00e3e9 = 0;
    DAT_00e3ea = 0;
    DAT_00e3eb = 0;
    DAT_00e3ec = 0;
    DAT_00e3ed = 0;
    DAT_00e3ee = 0;
    v_wdm_state = 0xcf;
    goto LAB_0e759a;
  default:
    goto LAB_0ec670;
  case 0x69:
    return in_r4;
  case 0x6a:
  case 0x6c:
code_r0x0ec544:
    cVar11 = T0._0_1_;
    bVar20 = cVar11 - 0x3f;
    if ((char)bVar20 < '\0') {
      bVar20 = cVar11 + 9;
    }
    if (bVar20 < 0x3d) {
      uVar13 = CCM1;
      CCM1 = uVar13 | 0xf0;
      bVar20 = v_inj_start_tooth + 0x3f;
      if (0x48 < bVar20) {
        bVar20 = v_inj_start_tooth - 9;
      }
      CC5 = (ushort)bVar20;
      uVar13 = CC5IC;
      CC5IC = uVar13 & 0xff7f;
      uVar13 = CCM1;
      CCM1 = uVar13 & 0xff9f | 0xf0;
      cVar11 = T0._0_1_;
      bVar20 = -('?' - cVar11);
      if ((char)bVar20 < '\0') {
        bVar20 = bVar20 + 0x48;
      }
      if (v_inj_start_tooth <= bVar20) {
        uVar13 = CC5IC;
        CC5IC = uVar13 | 0x80;
      }
    }
    else {
      v_inj_cyl_state = 0;
    }
    goto LAB_0ec670;
  case 0x6b:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x6d:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x6e:
    uVar13 = DAT_00fda2;
    if ((uVar13 & 0x2000) != 0) {
      uVar17 = T0;
      bVar20 = (char)uVar17 - 0x27;
      if ((char)bVar20 < '\0') {
        bVar20 = (char)uVar17 + 0x21;
      }
      uVar13 = DAT_00fda2;
      if (((uVar13 & 0x1000) != 0) || (0x17 < bVar20)) {
        uVar13 = DAT_00fda2;
        DAT_00fda2 = uVar13 | 0x1000;
        if (v_inj_start_tooth <= (byte)(bVar20 - 0x18)) {
          uVar13 = CCM1;
          CCM1 = uVar13 | 0xf0;
          uVar13 = CC5IC;
          CC5IC = uVar13 | 0x80;
          goto LAB_0ec670;
        }
      }
    }
  case 0x70:
    uVar13 = v_inj_pulse_req;
    uVar18 = v_inj_pulse_req;
    if (in_r4 != uVar18 && uVar13 <= in_r4) {
      __atomic(2);
      uVar13 = CCM1;
      CCM1 = uVar13 | 0xf0;
      sVar12 = T1;
      uVar13 = CC5IC;
      if ((uVar13 & 0x80) == 0) {
        uVar13 = P2;
        P2 = uVar13 & 0xffdf;
        sVar1 = CC5;
        CC5 = sVar1 - sVar12;
        sVar4 = v_inj_pulse_req;
        uVar13 = CC5;
        sVar1 = uVar13 - (in_r4 - sVar4);
        CC5 = sVar1;
        if (sVar1 == 0 || uVar13 < in_r4 - sVar4) {
          sVar12 = CC5;
          in_r4 = in_r4 - sVar12;
          uVar13 = P2;
          P2 = uVar13 | 0x20;
          uVar13 = CC5IC;
          CC5IC = uVar13 | 0x80;
        }
        else {
          in_r4 = v_inj_pulse_req;
          uVar13 = CC5;
          sVar1 = CC5;
          CC5 = sVar1 + sVar12;
          uVar18 = CCM1;
          CCM1 = uVar18 & 0xff2f | 0xf0;
          if ((uVar13 & 0x8000) == 0) {
            sVar1 = CC5;
            sVar12 = T1;
            if ((sVar1 == sVar12) || (sVar1 - sVar12 < 0)) {
              uVar13 = CCM1;
              CCM1 = uVar13 | 0xf0;
              uVar13 = P2;
              P2 = uVar13 | 0x20;
              uVar13 = CC5IC;
              CC5IC = uVar13 | 0x80;
            }
          }
        }
      }
    }
    goto LAB_0ec670;
  case 0x6f:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x71:
  case 0x7b:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x73:
    goto code_r0x0e26c6;
  case 0x74:
    uVar18 = v_inj_pulse_req;
    uVar13 = uVar18 - in_r4;
    if (uVar13 != 0 && in_r4 <= uVar18) {
      uVar18 = DAT_00f8da;
      uVar3 = DAT_00f8da;
      if (uVar13 != uVar3 && uVar18 <= uVar13) {
        v_inj_cyl_state = 8;
        in_r4 = v_inj_pulse_req;
        uVar18 = v_inj_dead_time;
        puVar9 = (undefined1 *)(uVar13 + uVar18);
        if (CARRY2(uVar13,uVar18)) {
          puVar9 = (undefined1 *)0xffff;
        }
        __atomic(2);
        uVar13 = P2;
        P2 = uVar13 & 0xffdf;
        uVar17 = T1;
        CC5 = uVar17;
        sVar12 = CC5;
        CC5 = puVar9 + sVar12;
        uVar13 = CCM1;
        CCM1 = uVar13 & 0xff2f | 0xf0;
        if (((ushort)puVar9 & 0x8000) == 0) {
          sVar12 = T1;
          sVar1 = CC5;
          if ((sVar12 - sVar1 & 0x8000U) == 0) {
            uVar13 = CCM1;
            CCM1 = uVar13 | 0xf0;
            uVar13 = P2;
            P2 = uVar13 | 0x20;
            uVar13 = CC5IC;
            CC5IC = uVar13 | 0x80;
          }
        }
      }
    }
    goto LAB_0ec670;
  case 0x79:
    goto code_r0x0e1cc6;
  case 0x7a:
    uVar17 = DAT_00fda2;
    uVar6 = DAT_00fda2;
    if ((bool)(((byte)((ushort)uVar17 >> 8) & 0x20 & (byte)((ushort)uVar6 >> 8) & 0x20) >> 5)) {
      uVar17 = T0;
      bVar20 = (char)uVar17 - 0x27;
      if ((char)bVar20 < '\0') {
        bVar20 = (char)uVar17 + 0x21;
      }
      if (0x18 < bVar20) {
        uVar13 = DAT_00fda2;
        DAT_00fda2 = uVar13 & 0xdfff;
        v_inj_cyl_state = 2;
        goto code_r0x0ec544;
      }
    }
LAB_0ec670:
    bVar20 = v_inj_cut_mask;
    if ((bVar20 & 2) == 0) {
                    /* WARNING: Could not recover jumptable at 0x0ec682. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      uVar13 = (*(code *)((uint3)*(ushort *)((uint3)DAT_00f558 + 0x90ba8) | 0xe0000))();
      return uVar13;
    }
    goto LAB_0ec7d6;
  case 0x81:
  case 0x95:
    goto code_r0x0ed6c6;
  case 0x82:
  case 0x8c:
  case 0x90:
  case 0x92:
  case 0x96:
  case 0x98:
  case 0x9a:
    goto LAB_0ec7d6;
  case 0x83:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x84:
  case 0x86:
code_r0x0ec6ac:
    cVar11 = T0._0_1_;
    bVar20 = cVar11 - 9;
    if ((char)bVar20 < '\0') {
      bVar20 = cVar11 + 0x3f;
    }
    if (bVar20 < 0x3d) {
      uVar13 = CCM1;
      CCM1 = uVar13 & 0xf0ff;
      bVar20 = v_inj_start_tooth;
      goto code_r0x0ec6ca;
    }
    DAT_00f558 = 0;
    goto LAB_0ec7d6;
  case 0x85:
    uVar18 = DAT_00f968;
    uVar13 = (ushort)v_cam_in_tooth * 0x10 +
             (short)(CONCAT22(uVar13 >> 0xc,in_r4 << 4) / (uint)uVar18);
    v_cam_in_angle = uVar13;
    uVar18 = v_crk_sync_flags;
    v_crk_sync_flags = uVar18 | 0x2000;
    return uVar13;
  case 0x87:
    param_4 = param_4 | 0x8000;
code_r0x0e0ebe:
    param_4 = param_4 | 0x8000;
code_r0x0e10c8:
    param_4 = param_4 | 0x8000;
code_r0x0e10d6:
    param_4 = param_4 | 0x8000;
code_r0x0e14bc:
    param_4 = param_4 | 0x8000;
code_r0x0e14be:
    param_4 = param_4 | 0x8000;
code_r0x0e14d8:
    param_4 = param_4 | 0x8000;
code_r0x0e14de:
    param_4 = param_4 | 0x8000;
code_r0x0e1cc6:
    param_4 = param_4 | 0x8000;
code_r0x0e1ebe:
    param_4 = param_4 | 0x8000;
code_r0x0e20b8:
    param_4 = param_4 | 0x8000;
code_r0x0e26c6:
    uVar13 = func_0x0001a4(param_4 | 0x8000);
    return uVar13;
  case 0x88:
    uVar13 = DAT_00fda2;
    if ((uVar13 & 0x8000) != 0) {
      uVar17 = T0;
      bVar20 = (char)uVar17 - 0x39;
      if ((char)bVar20 < '\0') {
        bVar20 = (char)uVar17 + 0xf;
      }
      uVar13 = DAT_00fda2;
      if (((uVar13 & 0x4000) != 0) || (0x17 < bVar20)) {
        uVar13 = DAT_00fda2;
        DAT_00fda2 = uVar13 | 0x4000;
        if (v_inj_start_tooth <= (byte)(bVar20 - 0x18)) {
          uVar13 = CCM1;
          CCM1 = uVar13 & 0xf0ff;
          uVar13 = CC6IC;
          CC6IC = uVar13 | 0x80;
          goto LAB_0ec7d6;
        }
      }
    }
  case 0x8a:
    uVar13 = v_inj_pulse_req;
    uVar18 = v_inj_pulse_req;
    if (in_r5 != uVar18 && uVar13 <= in_r5) {
      __atomic(2);
      uVar13 = CCM1;
      CCM1 = uVar13 & 0xf0ff;
      sVar12 = T1;
      uVar13 = CC6IC;
      if ((uVar13 & 0x80) == 0) {
        uVar13 = P2;
        P2 = uVar13 & 0xffbf;
        sVar1 = CC6;
        CC6 = sVar1 - sVar12;
        sVar4 = v_inj_pulse_req;
        uVar13 = CC6;
        sVar1 = uVar13 - (in_r5 - sVar4);
        CC6 = sVar1;
        if (sVar1 == 0 || uVar13 < in_r5 - sVar4) {
          uVar13 = P2;
          P2 = uVar13 | 0x40;
          uVar13 = CC6IC;
          CC6IC = uVar13 | 0x80;
        }
        else {
          uVar13 = CC6;
          sVar1 = CC6;
          CC6 = sVar1 + sVar12;
          uVar18 = CCM1;
          CCM1 = uVar18 & 0xf0ff | 0xd00;
          if ((uVar13 & 0x8000) == 0) {
            sVar1 = CC6;
            sVar12 = T1;
            if ((sVar1 == sVar12) || (sVar1 - sVar12 < 0)) {
              uVar13 = CCM1;
              CCM1 = uVar13 & 0xf0ff;
              uVar13 = P2;
              P2 = uVar13 | 0x40;
              uVar13 = CC6IC;
              CC6IC = uVar13 | 0x80;
            }
          }
        }
      }
    }
    goto LAB_0ec7d6;
  case 0x89:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x8b:
  case 0x8f:
  case 0x91:
  case 0x97:
  case 0x99:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x8d:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x8e:
    uVar18 = v_inj_pulse_req;
    uVar13 = uVar18 - in_r5;
    if (uVar13 != 0 && in_r5 <= uVar18) {
      uVar18 = DAT_00f8da;
      uVar3 = DAT_00f8da;
      if (uVar13 != uVar3 && uVar18 <= uVar13) {
        DAT_00f558 = 8;
        uVar18 = v_inj_dead_time;
        puVar9 = (undefined1 *)(uVar13 + uVar18);
        if (CARRY2(uVar13,uVar18)) {
          puVar9 = (undefined1 *)0xffff;
        }
        __atomic(2);
        uVar13 = P2;
        P2 = uVar13 & 0xffbf;
        uVar17 = T1;
        CC6 = uVar17;
        sVar12 = CC6;
        CC6 = puVar9 + sVar12;
        uVar13 = CCM1;
        CCM1 = uVar13 & 0xf0ff | 0xd00;
        if (((ushort)puVar9 & 0x8000) == 0) {
          sVar12 = T1;
          sVar1 = CC6;
          if ((sVar12 - sVar1 & 0x8000U) == 0) {
            uVar13 = CCM1;
            CCM1 = uVar13 & 0xf0ff;
            uVar13 = P2;
            P2 = uVar13 | 0x40;
            uVar13 = CC6IC;
            CC6IC = uVar13 | 0x80;
          }
        }
      }
    }
    goto LAB_0ec7d6;
  case 0x93:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x94:
    uVar17 = DAT_00fda2;
    uVar6 = DAT_00fda2;
    if ((bool)((byte)((byte)((ushort)uVar17 >> 8) & (byte)((ushort)uVar6 >> 8)) >> 7)) {
      uVar17 = T0;
      bVar20 = (char)uVar17 - 0x39;
      if ((char)bVar20 < '\0') {
        bVar20 = (char)uVar17 + 0xf;
      }
      if (0x18 < bVar20) {
        uVar13 = DAT_00fda2;
        DAT_00fda2 = uVar13 & 0x7fff;
        DAT_00f558 = 2;
        goto code_r0x0ec6ac;
      }
    }
    goto LAB_0ec7d6;
  case 0x9b:
  case 0xaf:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x9c:
  case 0xa6:
  case 0xaa:
  case 0xac:
  case 0xb0:
  case 0xb2:
  case 0xb4:
    goto LAB_0ec93a;
  case 0x9d:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x9e:
  case 0xa0:
code_r0x0ec810:
    cVar11 = T0._0_1_;
    bVar20 = cVar11 - 0x1b;
    if ((char)bVar20 < '\0') {
      bVar20 = cVar11 + 0x2d;
    }
    if (bVar20 < 0x3d) {
      uVar13 = CCM0;
      CCM0 = uVar13 | 0xf0;
      bVar20 = v_inj_start_tooth + 0x1b;
      if (0x48 < bVar20) {
        bVar20 = v_inj_start_tooth - 0x2d;
      }
      CC1 = (ushort)bVar20;
      uVar13 = CC1IC;
      CC1IC = uVar13 & 0xff7f;
      uVar13 = CCM0;
      CCM0 = uVar13 & 0xff9f | 0xf0;
      cVar11 = T0._0_1_;
      bVar20 = -('\x1b' - cVar11);
      if ((char)bVar20 < '\0') {
        bVar20 = bVar20 + 0x48;
      }
      if (v_inj_start_tooth <= bVar20) {
        uVar13 = CC1IC;
        CC1IC = uVar13 | 0x80;
      }
    }
    else {
      DAT_00f559 = 0;
    }
    goto LAB_0ec93a;
  case 0x9f:
    goto code_r0x0e10c8;
  case 0xa1:
    DAT_00f518 = 0x90;
    DAT_00f519 = bVar16 & 0xf | 0x20;
    DAT_00f51a = (byte)((param_1 & 0xf0) >> 4) | 0x30;
    bVar20 = (byte)(param_1 >> 8);
    DAT_00f51b = bVar20 & 0xf | 0x40;
    DAT_00f51c = bVar20 >> 4 | 0x50;
    uVar13 = v_mon_wdm_flags;
    if ((char)((uVar13 & 4) >> 2) == '\x01') {
      DAT_00f51d = DAT_00f508 >> 4 | 0xa0;
      uVar13 = (ushort)DAT_00f51d;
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
      uVar13 = 0xb;
      DAT_00f525 = 0xb;
    }
    else if (DAT_00f509 < 0xd) {
      uVar13 = 0xb0;
      DAT_00f51d = 0xb0;
      DAT_00f525 = 6;
    }
    else {
      DAT_00f509 = 0;
      DAT_00f51d = DAT_00f508 & 0xf | 0x10;
      DAT_00f51e = DAT_00f508 >> 4 | 0xa0;
      uVar13 = (ushort)DAT_00f51e;
      DAT_00f51f = 0x70;
      DAT_00f520 = 0xb0;
      DAT_00f525 = 9;
    }
    uVar18 = v_ssc_job_flags;
    v_ssc_job_flags = uVar18 & 0xffdf;
    uVar18 = v_ssc_job_flags;
    v_ssc_job_flags = uVar18 | 0x2000;
    __atomic(2);
    uVar18 = DAT_00fd98;
    if ((uVar18 & 0x800) == 0) {
      uVar18 = SSCTIC;
      SSCTIC = uVar18 & 0xff3f | 0xc0;
    }
    return uVar13;
  case 0xa2:
    uVar13 = DAT_00fda4;
    if ((uVar13 & 2) != 0) {
      uVar17 = T0;
      bVar20 = (char)uVar17 - 3;
      if ((char)bVar20 < '\0') {
        bVar20 = (char)uVar17 + 0x45;
      }
      uVar13 = DAT_00fda4;
      if (((uVar13 & 1) != 0) || (0x17 < bVar20)) {
        uVar13 = DAT_00fda4;
        DAT_00fda4 = uVar13 | 1;
        if (v_inj_start_tooth <= (byte)(bVar20 - 0x18)) {
          uVar13 = CCM0;
          CCM0 = uVar13 | 0xf0;
          uVar13 = CC1IC;
          CC1IC = uVar13 | 0x80;
          goto LAB_0ec93a;
        }
      }
    }
  case 0xa4:
    uVar13 = v_inj_pulse_req;
    uVar18 = v_inj_pulse_req;
    if (unaff_r6 != uVar18 && uVar13 <= unaff_r6) {
      __atomic(2);
      uVar13 = CCM0;
      CCM0 = uVar13 | 0xf0;
      sVar12 = T1;
      uVar13 = CC1IC;
      if ((uVar13 & 0x80) == 0) {
        uVar13 = P2;
        P2 = uVar13 & 0xfffd;
        sVar1 = CC1;
        CC1 = sVar1 - sVar12;
        sVar4 = v_inj_pulse_req;
        uVar13 = CC1;
        sVar1 = uVar13 - (unaff_r6 - sVar4);
        CC1 = sVar1;
        if (sVar1 == 0 || uVar13 < unaff_r6 - sVar4) {
          uVar13 = P2;
          P2 = uVar13 | 2;
          uVar13 = CC1IC;
          CC1IC = uVar13 | 0x80;
        }
        else {
          uVar13 = CC1;
          sVar1 = CC1;
          CC1 = sVar1 + sVar12;
          uVar18 = CCM0;
          CCM0 = uVar18 & 0xff2f | 0xf0;
          if ((uVar13 & 0x8000) == 0) {
            sVar1 = CC1;
            sVar12 = T1;
            if ((sVar1 == sVar12) || (sVar1 - sVar12 < 0)) {
              uVar13 = CCM0;
              CCM0 = uVar13 | 0xf0;
              uVar13 = P2;
              P2 = uVar13 | 2;
              uVar13 = CC1IC;
              CC1IC = uVar13 | 0x80;
            }
          }
        }
      }
    }
    goto LAB_0ec93a;
  case 0xa3:
    while ((in_r4 - unaff_r9 < 0x2ee && (uVar13 = v_ssc_job_flags, (uVar13 & 0x2000) != 0))) {
      in_r4 = T1;
    }
    uVar13 = PSW;
    PSW = uVar13 & 0xf7ff;
    sys_rst_fallback_clear();
    uVar13 = v_ram_blk_csum;
    v_ram_blk_csum = ~uVar13;
    return ~uVar13;
  case 0xa5:
  case 0xa9:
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
  case 0xa7:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xa8:
    uVar18 = v_inj_pulse_req;
    uVar13 = uVar18 - unaff_r6;
    if (uVar13 != 0 && unaff_r6 <= uVar18) {
      uVar18 = DAT_00f8da;
      uVar3 = DAT_00f8da;
      if (uVar13 != uVar3 && uVar18 <= uVar13) {
        DAT_00f559 = 8;
        uVar18 = v_inj_dead_time;
        puVar9 = (undefined1 *)(uVar13 + uVar18);
        if (CARRY2(uVar13,uVar18)) {
          puVar9 = (undefined1 *)0xffff;
        }
        __atomic(2);
        uVar13 = P2;
        P2 = uVar13 & 0xfffd;
        uVar17 = T1;
        CC1 = uVar17;
        sVar12 = CC1;
        CC1 = puVar9 + sVar12;
        uVar13 = CCM0;
        CCM0 = uVar13 & 0xff2f | 0xf0;
        if (((ushort)puVar9 & 0x8000) == 0) {
          sVar12 = T1;
          sVar1 = CC1;
          if ((sVar12 - sVar1 & 0x8000U) == 0) {
            uVar13 = CCM0;
            CCM0 = uVar13 | 0xf0;
            uVar13 = P2;
            P2 = uVar13 | 2;
            uVar13 = CC1IC;
            CC1IC = uVar13 | 0x80;
          }
        }
      }
    }
    goto LAB_0ec93a;
  case 0xab:
  case 0xb1:
  case 0xb3:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xad:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xae:
    uVar13 = DAT_00fda4;
    uVar18 = DAT_00fda4;
    if ((bool)((byte)((uVar13 & 2) >> 1) & (byte)((uVar18 & 2) >> 1))) {
      uVar17 = T0;
      bVar20 = (char)uVar17 - 3;
      if ((char)bVar20 < '\0') {
        bVar20 = (char)uVar17 + 0x45;
      }
      if (0x18 < bVar20) {
        uVar13 = DAT_00fda4;
        DAT_00fda4 = uVar13 & 0xfffd;
        DAT_00f559 = 2;
        goto code_r0x0ec810;
      }
    }
    goto LAB_0ec93a;
  case 0xb5:
  case 0xc9:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xb6:
  case 0xc0:
  case 0xc4:
  case 0xc6:
  case 0xca:
  case 0xcc:
  case 0xce:
    goto LAB_0ecaa4;
  case 0xb7:
    DAT_00e3c8 = cVar15;
    v_mon_flow_aux6 = 3;
    v_mon_flow_aux7 = 3;
    bVar20 = DAT_00e3ce;
    DAT_00e3cf = ~bVar20;
    uVar13 = sys_l2_romtest_init();
    return uVar13;
  case 0xb8:
  case 0xba:
    goto code_r0x0ec978;
  case 0xb9:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xbb:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xbc:
    uVar13 = DAT_00fda4;
    if ((uVar13 & 8) != 0) {
      uVar17 = T0;
      bVar20 = (char)uVar17 - 0x15;
      if ((char)bVar20 < '\0') {
        bVar20 = (char)uVar17 + 0x33;
      }
      uVar13 = DAT_00fda4;
      if (((uVar13 & 4) != 0) || (0x17 < bVar20)) {
        uVar13 = DAT_00fda4;
        DAT_00fda4 = uVar13 | 4;
        if (v_inj_start_tooth <= (byte)(bVar20 - 0x18)) {
          uVar13 = CCM1;
          CCM1 = uVar13 | 0xf;
          uVar13 = CC4IC;
          CC4IC = uVar13 | 0x80;
          return in_r4;
        }
      }
    }
  case 0xbe:
    puVar9 = (undefined1 *)v_inj_pulse_req;
    puVar10 = (undefined1 *)v_inj_pulse_req;
    if (unaff_r7 == puVar10 || unaff_r7 < puVar9) {
      return in_r4;
    }
    __atomic(2);
    uVar13 = CCM1;
    CCM1 = uVar13 | 0xf;
    sVar12 = T1;
    uVar13 = CC4IC;
    if ((uVar13 & 0x80) != 0) {
      return in_r4;
    }
    uVar13 = P2;
    P2 = uVar13 & 0xffef;
    sVar1 = CC4;
    CC4 = sVar1 - sVar12;
    sVar4 = v_inj_pulse_req;
    uVar13 = CC4;
    sVar1 = uVar13 - ((short)unaff_r7 - sVar4);
    CC4 = sVar1;
    if (sVar1 == 0 || uVar13 < (ushort)((short)unaff_r7 - sVar4)) {
      uVar17 = CC4;
      uVar13 = P2;
      P2 = uVar13 | 0x10;
      uVar13 = CC4IC;
      CC4IC = uVar13 | 0x80;
      return in_r4;
    }
    uVar13 = CC4;
    sVar1 = CC4;
    CC4 = sVar1 + sVar12;
    uVar18 = CCM1;
    CCM1 = uVar18 & 0xfff2 | 0xf;
    if ((uVar13 & 0x8000) == 0) {
      sVar1 = CC4;
      sVar12 = T1;
      if ((sVar1 != sVar12) && (-1 < sVar1 - sVar12)) {
        return in_r4;
      }
      uVar13 = CCM1;
      CCM1 = uVar13 | 0xf;
      uVar13 = P2;
      P2 = uVar13 | 0x10;
      uVar13 = CC4IC;
      CC4IC = uVar13 | 0x80;
      return in_r4;
    }
    return in_r4;
  case 0xbd:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xbf:
  case 0xc3:
  case 0xc5:
  case 0xcb:
  case 0xcd:
    uVar13 = v_crk_t5_ovf;
    uVar18 = CAPREL;
    if (((uVar18 & 0x8000) != 0) && (uVar3 = T5, (uVar3 & 0x8000) == 0)) {
      do {
        uVar13 = T5IC;
      } while ((uVar13 & 0x80) != 0);
      sVar12 = v_crk_t5_ovf;
      uVar13 = sVar12 - 1;
    }
    uVar3 = Ram00f99c;
    sVar12 = uVar18 - uVar3;
    Ram00f99c = uVar18;
    sVar1 = Ram00f99e;
    Ram00f99e = uVar13;
    if (uVar13 - sVar1 != (ushort)(uVar18 < uVar3)) {
      sVar12 = -1;
      uVar18 = DAT_00fda8;
      DAT_00fda8 = uVar18 | 0x200;
      uVar18 = DAT_00fda8;
      DAT_00fda8 = uVar18 | 0x400;
    }
    Ram00f9ba = sVar12;
    uVar17 = Ram00f9ba;
    DAT_00f9b4 = uVar17;
    uVar17 = DAT_00fda8;
    uVar18 = DAT_00fda8;
    uVar3 = DAT_00fda8;
    DAT_00fda8 = uVar3 & 0xffbf | ((uVar18 & 0x200) >> 9) << 6;
    uVar18 = DAT_00fda8;
    DAT_00fda8 = uVar18 & 0xfdff;
    uVar17 = DAT_00fda8;
    uVar18 = DAT_00fda8;
    uVar3 = DAT_00fda8;
    DAT_00fda8 = uVar3 & 0xff7f | ((uVar18 & 0x400) >> 10) << 7;
    uVar18 = DAT_00fda8;
    DAT_00fda8 = uVar18 & 0xfbff;
    uVar3 = v_sched_evt_ovf;
    uVar18 = v_os_event_pend;
    uVar5 = v_sched_evt_ovf;
    v_sched_evt_ovf = uVar5 & 0xff7f | uVar3 & 0x80 | uVar18 & 0x80;
    uVar17 = v_os_event_pend;
    uVar3 = v_sched_evt_en;
    uVar18 = v_os_event_pend;
    v_os_event_pend = uVar18 & 0xff7f | uVar3 & 0x80;
    return uVar13;
  case 0xc1:
    unaff_r6 = 0;
    bVar20 = 0;
    sVar12 = DAT_00f9ce;
    if (sVar12 == 0) {
      if (*(char *)((uint3)(unaff_r8 & 0x3fff) + 0xf0000) == '\x18') {
        DAT_00f9d4 = 0xf575;
        uVar13 = DAT_00f9d4;
        sVar12 = DAT_00f9d4;
        DAT_00f9d4 = sVar12 + 1;
        *(undefined1 *)((uint3)(uVar13 & 0x3fff) + 0xf0000) = 0;
        DAT_00f9ce = 0x20;
      }
      else {
        DAT_00f574 = DAT_00f574 + '\x01';
      }
      goto LAB_0e5d4e;
    }
    if (sVar12 == 0x20) {
      cVar11 = *(char *)((uint3)(unaff_r8 & 0x3fff) + 0xf0000);
      if (cVar11 == '\x19') {
        DAT_00f9ce = 0;
      }
      else if (cVar11 == '\x16') {
        if (*(char *)((uint3)(unaff_r8 + 2 & 0x3fff) + 0xf0000) == '\0') {
          DAT_00f9ce = 0x30;
        }
        else {
          DAT_00f574 = DAT_00f574 + '\x01';
        }
      }
      else if (cVar11 == '\x17') {
        DAT_00f9d4 = 0xf575;
        DAT_00f9d6 = unaff_r8 + 2;
        uVar18 = DAT_00f9d6;
        sVar12 = DAT_00f9d6;
        DAT_00f9d6 = sVar12 + 1;
        uVar13 = DAT_00f9d4;
        sVar12 = DAT_00f9d4;
        DAT_00f9d4 = sVar12 + 1;
        *(undefined1 *)((uint3)(uVar13 & 0x3fff) + 0xf0000) =
             *(undefined1 *)((uint3)(uVar18 & 0x3fff) + 0xf0000);
      }
      else if (cVar11 == '\"') {
        cVar11 = *(char *)((uint3)(unaff_r8 + 2 & 0x3fff) + 0xf0000);
        if (cVar11 == '\x03') {
          can_nm_busoff_cb(3);
          DAT_00f9d0 = 0x32;
          can_drv_process(0xf9d0);
        }
        else if (cVar11 == '\0') {
          can_nm_busoff_cb(0);
        }
        else if (cVar11 == '\x02') {
          can_nm_busoff_cb(2);
        }
        else if (cVar11 == '\x01') {
          can_nm_busoff_cb(1);
        }
        else {
          DAT_00f574 = DAT_00f574 + '\x01';
        }
      }
      else if (cVar11 == '0') {
        if (((ushort)*(byte *)((uint3)(*(byte *)((uint3)(unaff_r8 + 3 & 0x3fff) + 0xf0000) >> 3) +
                              0xf575) &
            1 << (*(byte *)((uint3)(unaff_r8 + 3 & 0x3fff) + 0xf0000) & 7)) != 0) {
          can_nm_noop_cb();
        }
      }
      else {
        DAT_00f574 = DAT_00f574 + '\x01';
      }
      goto LAB_0e5d4e;
    }
    if (sVar12 != 0x30) {
      DAT_00f574 = DAT_00f574 + '\x01';
      goto LAB_0e5d4e;
    }
    cVar11 = *(char *)((uint3)(unaff_r8 & 0x3fff) + 0xf0000);
    if (cVar11 == '\x19') {
      DAT_00f9ce = 0;
      goto LAB_0e5d4e;
    }
    if (cVar11 == '\x16') {
      if (*(char *)((uint3)(unaff_r8 + 2 & 0x3fff) + 0xf0000) == '\0') {
        DAT_00f9ce = 0x20;
      }
      else {
        DAT_00f574 = DAT_00f574 + '\x01';
      }
      goto LAB_0e5d4e;
    }
    if (cVar11 == '\x17') {
      DAT_00f9d4 = 0xf575;
      DAT_00f9d6 = unaff_r8 + 2;
      uVar18 = DAT_00f9d6;
      sVar12 = DAT_00f9d6;
      DAT_00f9d6 = sVar12 + 1;
      uVar13 = DAT_00f9d4;
      sVar12 = DAT_00f9d4;
      DAT_00f9d4 = sVar12 + 1;
      *(undefined1 *)((uint3)(uVar13 & 0x3fff) + 0xf0000) =
           *(undefined1 *)((uint3)(uVar18 & 0x3fff) + 0xf0000);
      goto LAB_0e5d4e;
    }
    if (cVar11 != '\"') {
      if (cVar11 == '0') {
        if (((ushort)*(byte *)((uint3)(*(byte *)((uint3)(unaff_r8 + 3 & 0x3fff) + 0xf0000) >> 3) +
                              0xf575) &
            1 << (*(byte *)((uint3)(unaff_r8 + 3 & 0x3fff) + 0xf0000) & 7)) != 0) {
          can_nm_rx_ok_cb(*(undefined1 *)((uint3)(unaff_r8 + 2 & 0x3fff) + 0xf0000));
        }
      }
      else if (cVar11 == '/') {
        if (((ushort)*(byte *)((uint3)(*(byte *)((uint3)(unaff_r8 + 3 & 0x3fff) + 0xf0000) >> 3) +
                              0xf575) &
            1 << (*(byte *)((uint3)(unaff_r8 + 3 & 0x3fff) + 0xf0000) & 7)) != 0) {
          can_nm_rx_timeout_cb(*(undefined1 *)((uint3)(unaff_r8 + 2 & 0x3fff) + 0xf0000));
        }
      }
      else {
        DAT_00f574 = DAT_00f574 + '\x01';
      }
      goto LAB_0e5d4e;
    }
    cVar11 = *(char *)((uint3)(unaff_r8 + 2 & 0x3fff) + 0xf0000);
    if (cVar11 != '\x03') {
      if (cVar11 == '\0') {
        can_nm_busoff_cb(0);
      }
      else if (cVar11 == '\x02') {
        can_nm_busoff_cb(2);
      }
      else if (cVar11 == '\x01') {
        can_nm_busoff_cb(1);
      }
      else {
        DAT_00f574 = DAT_00f574 + '\x01';
      }
      goto LAB_0e5d4e;
    }
    can_nm_busoff_cb(3);
    in_r4 = 0x29;
code_r0x0e5cba:
    bVar20 = (byte)unaff_r6;
    DAT_00f9d0 = (char)in_r4;
    can_drv_process(0xf9d0);
    DAT_00f802 = 10;
LAB_0e5d4e:
    return (ushort)bVar20;
  case 0xc2:
    puVar9 = (undefined1 *)v_inj_pulse_req;
    uVar13 = (short)puVar9 - (short)unaff_r7;
    if (uVar13 == 0 || puVar9 < unaff_r7) {
      return in_r4;
    }
    uVar18 = DAT_00f8da;
    uVar3 = DAT_00f8da;
    if (uVar13 != uVar3 && uVar18 <= uVar13) {
      uVar18 = v_inj_dead_time;
      puVar9 = (undefined1 *)(uVar13 + uVar18);
      if (CARRY2(uVar13,uVar18)) {
        puVar9 = (undefined1 *)0xffff;
      }
      __atomic(2);
      uVar13 = P2;
      P2 = uVar13 & 0xffef;
      uVar17 = T1;
      CC4 = uVar17;
      sVar12 = CC4;
      CC4 = puVar9 + sVar12;
      uVar13 = CCM1;
      CCM1 = uVar13 & 0xfff2 | 0xf;
      if (((ushort)puVar9 & 0x8000) == 0) {
        sVar12 = T1;
        sVar1 = CC4;
        if ((sVar12 - sVar1 & 0x8000U) == 0) {
          uVar13 = CCM1;
          CCM1 = uVar13 | 0xf;
          uVar13 = P2;
          P2 = uVar13 | 0x10;
          uVar13 = CC4IC;
          CC4IC = uVar13 | 0x80;
          DAT_00f55a = 8;
          return in_r4;
        }
        DAT_00f55a = 8;
        return in_r4;
      }
      DAT_00f55a = 8;
      return in_r4;
    }
    return in_r4;
  case 199:
    uVar13 = (short)&stack0xfffe << (short)&stack0xfffe |
             (ushort)&stack0xfffe >> 0x10 - (short)&stack0xfffe;
    can_memcpy_thunk(*(undefined1 *)((uint3)(in_r4 + 4 & 0x3fff) + 0xf0000));
    if ((*(char *)(uVar13 + 2) == '\0') &&
       (*(char *)((uint3)(*(short *)(uVar13 + 0xc) + 2U & 0x3fff) + 0xf0000) != '\0')) {
      uVar18 = v_sched_evt_ovf;
      uVar13 = v_os_event_pend;
      uVar3 = v_sched_evt_ovf;
      v_sched_evt_ovf = uVar3 & 0xfffb | uVar18 & 4 | uVar13 & 4;
      uVar17 = v_os_event_pend;
      uVar18 = v_sched_evt_en;
      uVar13 = v_os_event_pend;
      v_os_event_pend = uVar13 & 0xfffb | uVar18 & 4;
    }
    return (ushort)unaff_r7 & 0xff;
  case 200:
    uVar13 = DAT_00fda4;
    uVar18 = DAT_00fda4;
    if (!(bool)((byte)((uVar13 & 8) >> 3) & (byte)((uVar18 & 8) >> 3))) {
      return in_r4;
    }
    uVar17 = T0;
    bVar20 = (char)uVar17 - 0x15;
    if ((char)bVar20 < '\0') {
      bVar20 = (char)uVar17 + 0x33;
    }
    if (bVar20 < 0x19) {
      return in_r4;
    }
    uVar13 = DAT_00fda4;
    DAT_00fda4 = uVar13 & 0xfff7;
    DAT_00f55a = 2;
code_r0x0ec978:
    cVar11 = T0._0_1_;
    bVar20 = cVar11 - 0x2d;
    if ((char)bVar20 < '\0') {
      bVar20 = cVar11 + 0x1b;
    }
    if (0x3c < bVar20) {
      DAT_00f55a = 0;
      return in_r4;
    }
    uVar13 = CCM1;
    CCM1 = uVar13 | 0xf;
    bVar20 = v_inj_start_tooth + 0x2d;
    if (0x48 < bVar20) {
      bVar20 = v_inj_start_tooth - 0x1b;
    }
    CC4 = (ushort)bVar20;
    uVar13 = CC4IC;
    CC4IC = uVar13 & 0xff7f;
    uVar13 = CCM1;
    CCM1 = uVar13 & 0xfff9 | 0xf;
    cVar11 = T0._0_1_;
    bVar20 = -('-' - cVar11);
    if ((char)bVar20 < '\0') {
      bVar20 = bVar20 + 0x48;
    }
    if (v_inj_start_tooth <= bVar20) {
      uVar13 = CC4IC;
      CC4IC = uVar13 | 0x80;
      return in_r4;
    }
    return in_r4;
  case 0xcf:
code_r0x0ec6ca:
    bVar8 = bVar20 + 9;
    if (0x48 < bVar8) {
      bVar8 = bVar20 - 0x3f;
    }
    CC6 = (ushort)bVar8;
    uVar13 = CC6IC;
    CC6IC = uVar13 & 0xff7f;
    uVar13 = CCM1;
    CCM1 = uVar13 & 0xf0ff | 0x600;
    cVar11 = T0._0_1_;
    bVar20 = -('\t' - cVar11);
    if ((char)bVar20 < '\0') {
      bVar20 = bVar20 + 0x48;
    }
    if (v_inj_start_tooth <= bVar20) {
      uVar13 = CC6IC;
      CC6IC = uVar13 | 0x80;
    }
LAB_0ec7d6:
    bVar20 = v_inj_cut_mask;
    if ((bVar20 & 4) == 0) {
                    /* WARNING: Could not recover jumptable at 0x0ec7e8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      uVar13 = (*(code *)((uint3)*(ushort *)((uint3)DAT_00f559 + 0x90bc2) | 0xe0000))();
      return uVar13;
    }
LAB_0ec93a:
    bVar20 = v_inj_cut_mask;
    if ((bVar20 & 8) == 0) {
                    /* WARNING: Could not recover jumptable at 0x0ec94e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      uVar13 = (*(code *)((uint3)*(ushort *)((uint3)DAT_00f55a + 0x90bdc) | 0xe0000))();
      return uVar13;
    }
LAB_0ecaa4:
    return in_r4;
  case 0xd0:
    sVar1 = CC15;
    sVar12 = v_crk_prev_stamp;
    puVar9 = (undefined1 *)(sVar1 - sVar12);
    sVar12 = CC15;
    if ((sVar1 == sVar12) && ((undefined1 *)0x4b < puVar9)) {
      v_crk_tooth_per_sh = puVar9;
    }
    else {
      puVar9 = (undefined1 *)v_crk_tooth_per_sh;
    }
    uVar13 = v_ign_dwell_active;
    if (0x493e < uVar13) {
      uVar13 = 0x493e;
    }
    uVar13 = (ushort)(CONCAT22(uVar13 >> 8,uVar13 << 8) / ZEXT24(puVar9));
    uVar18 = PSW;
    if (((uVar18 & 4) != 0) || (0x11ff < uVar13)) {
      uVar13 = 0x1200;
    }
    bVar20 = (byte)((in_r4 + 0x1400) - uVar13 >> 8);
    if (in_r4 + 0x1400 < uVar13) {
      bVar20 = 0;
    }
    sVar12 = CC12;
    puVar9 = (undefined1 *)(sVar12 - in_r5);
    if ((short)puVar9 < 0) {
      puVar9 = puVar9 + 0x48;
    }
    bVar8 = bVar20 - (byte)puVar9;
    if (bVar8 != 0 && (byte)puVar9 <= bVar20) {
      sVar12 = CC12;
      sVar1 = CC12;
      if (bVar8 < 10) {
        uVar13 = v_crk_sync_flags;
        if ((uVar13 & 0x8000) == 0) {
          uVar18 = (ushort)bVar8;
          uVar13 = sVar1 + uVar18;
          v_ign_coil14_state = 2;
        }
        else {
          uVar18 = 1;
          uVar13 = sVar1 + 1;
          v_ign_coil14_state = 0x10;
        }
      }
      else {
        v_ign_coil14_state = 0;
        uVar18 = 10;
        uVar13 = sVar1 + 10;
      }
      if (0x48 < uVar13) {
        uVar13 = uVar13 - 0x48;
      }
      CC12 = uVar13;
      uVar13 = CCM3;
      CCM3 = uVar13 & 0xfff9 | 0xf;
      sVar1 = T0;
      uVar13 = -(sVar12 - sVar1);
      if ((short)uVar13 < 0) {
        uVar13 = uVar13 + 0x48;
      }
      if (uVar18 <= uVar13) {
        uVar13 = CC12IC;
        CC12IC = uVar13 | 0x80;
        return in_r4;
      }
      return in_r4;
    }
    goto code_r0x0ed63a;
  case 0xd1:
    goto code_r0x0e3ad4;
  case 0xd2:
    goto code_r0x0ed63a;
  case 0xd3:
    goto code_r0x0e10d6;
  case 0xd4:
    goto code_r0x0ed710;
  case 0xd5:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xd6:
    do {
      uVar17 = T0;
      CC12 = uVar17;
      sVar4 = CC15;
      sVar1 = CC12;
      sVar12 = T0;
    } while (sVar1 != sVar12);
    sVar12 = CC12;
    puVar9 = (undefined1 *)(sVar12 - in_r5);
    if ((short)puVar9 < 0) {
      puVar9 = puVar9 + 0x48;
    }
    if ((byte)puVar9 <= (byte)(cVar19 + 0x15U)) {
      sVar1 = CC15;
      sVar12 = v_crk_prev_stamp;
      uVar13 = sVar1 - sVar12;
      sVar12 = CC15;
      if ((sVar1 == sVar12) && (0x4b < uVar13)) {
        v_crk_tooth_per_sh = uVar13;
      }
      else {
        uVar13 = v_crk_tooth_per_sh;
      }
      if ((ushort)((uint)CONCAT11((cVar19 + 0x15U) - (byte)puVar9,cVar15) * (uint)uVar13 >> 0x10) <
          0x100) {
        uVar7 = DAT_00fe0f;
        uVar14 = MDH;
        sVar12 = CONCAT11(uVar14,uVar7);
      }
      else {
        sVar12 = -1;
      }
      CC12 = sVar12 + sVar4;
      uVar13 = DAT_00fda0;
      if ((uVar13 & 8) == 0) {
        uVar13 = CCM3;
        CCM3 = uVar13 & 0xfff2 | 0xf;
      }
      else {
        uVar13 = CCM3;
        CCM3 = uVar13 & 0xfff1 | 0xf;
      }
      sVar1 = CC12;
      sVar12 = T1;
      if ((sVar1 != sVar12) && (-1 < sVar1 - sVar12)) {
        v_ign_coil14_state = 8;
        return in_r4;
      }
    }
    uVar13 = CCM3;
    CCM3 = uVar13 | 0xf;
    uVar13 = DAT_00fda0;
    if ((uVar13 & 8) == 0) {
      __atomic(2);
      uVar17 = T1;
      CC12 = uVar17;
      uVar13 = P2;
      P2 = uVar13 & 0xefff;
    }
    else {
      uVar17 = T1;
      CC12 = uVar17;
    }
    uVar13 = CC12IC;
    CC12IC = uVar13 & 0xff7f;
  case 0xd8:
    uVar13 = P2;
    P2 = uVar13 & 0xefff;
    uVar13 = DAT_00fda0;
    if ((uVar13 & 4) != 0) {
      uVar17 = CC12;
      DAT_00f8aa = uVar17;
      uVar13 = DAT_00fda0;
      DAT_00fda0 = uVar13 & 0xfffb;
      uVar18 = (ushort)v_ign_queue_head;
      sVar12 = *(short *)(&DAT_00f8a4 + uVar18);
      uVar13 = uVar18;
      while (sVar12 != 0) {
        uVar13 = uVar13 + 2 & 3;
        uVar17 = *(undefined2 *)(&v_ign_queue_time + uVar13);
        *(undefined2 *)(&v_ign_queue_time + uVar13) = *(undefined2 *)(&v_ign_queue_time + uVar18);
        *(undefined2 *)(&v_ign_queue_time + uVar18) = uVar17;
        sVar12 = *(short *)(&DAT_00f8a4 + uVar13);
        *(undefined2 *)(&DAT_00f8a4 + uVar13) = *(undefined2 *)(&DAT_00f8a4 + uVar18);
        *(short *)(&DAT_00f8a4 + uVar18) = sVar12;
      }
      uVar17 = T1;
      *(undefined2 *)(&v_ign_queue_time + uVar18) = uVar17;
      uVar13 = CC8IC;
      CC8IC = uVar13 | 0x80;
    }
    uVar13 = DAT_00fda0;
    if (((uVar13 & 8) == 0) && (uVar13 = DAT_00fd9e, (uVar13 & 0x40) != 0)) {
      unaff_r7 = (undefined1 *)CC12;
      bRam00f53c = 0;
code_r0x0ed914:
      uVar13 = P2;
      P2 = uVar13 & 0xefff;
      uVar13 = DAT_00fd9e;
      if ((((uVar13 & 0x40) != 0) && (bRam00f53c = bRam00f53c + 1, bRam00f53c <= bRam00f52a)) &&
         (sVar12 = T1, (ushort)(sVar12 - (short)unaff_r7) < 0x57e4)) {
        bVar20 = bRam00f529;
        if (3 < bRam00f529) {
          bVar20 = 3;
        }
        cVar15 = T0._0_1_;
        bVar8 = -(cVar11 - cVar15);
        if ((char)bVar8 < '\0') {
          bVar8 = bVar8 + 0x48;
        }
        if (bVar8 < (byte)(bVar20 + 0x1c)) {
          uVar13 = DAT_00fda0;
          DAT_00fda0 = uVar13 | 0x800;
          sVar1 = CC12;
          sVar12 = Ram00f884;
          CC12 = sVar1 + sVar12;
          uVar13 = CCM3;
          CCM3 = uVar13 & 0xfff1 | 0xf;
          sVar1 = CC12;
          sVar12 = T1;
          if ((sVar1 != sVar12) && (-1 < sVar1 - sVar12)) {
            v_ign_coil14_state = 0xe;
            return in_r4;
          }
          uVar13 = CC12IC;
          CC12IC = uVar13 | 0x80;
          v_ign_coil14_state = 0xe;
          return in_r4;
        }
      }
    }
code_r0x0ed8f2:
    uVar13 = DAT_00fda0;
    DAT_00fda0 = uVar13 & 0xf7ff;
    uVar18 = DAT_00fda0;
    uVar13 = DAT_00fd9e;
    uVar3 = DAT_00fda0;
    DAT_00fda0 = uVar3 & 0xfffd | ((uVar18 & 2) >> 1 ^ (uVar13 & 0x20) >> 5) << 1;
    uVar13 = DAT_00fda0;
    DAT_00fda0 = uVar13 & 0xfff7;
    uVar13 = DAT_00fda0;
    if ((uVar13 & 2) == 0) {
      CC12 = 0x35;
    }
    else {
      CC12 = 0x11;
    }
    uVar13 = CCM3;
    CCM3 = uVar13 & 0xfff9 | 0xf;
    v_ign_coil14_state = 0;
    return in_r4;
  case 0xd7:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xd9:
    goto code_r0x0e14d8;
  case 0xda:
    goto code_r0x0ed914;
  case 0xdb:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xdc:
    goto code_r0x0ed8f2;
  case 0xdd:
    uVar17 = DP3;
    goto LAB_0e74d2;
  case 0xde:
    uVar13 = DAT_00fd9e;
    if (((uVar13 & 0x40) != 0) && (sVar12 = T1, (ushort)(sVar12 - (short)unaff_r7) < 0x57e4)) {
      bVar20 = bRam00f529;
      if (3 < bRam00f529) {
        bVar20 = 3;
      }
      cVar15 = T0._0_1_;
      bVar8 = -(cVar11 - cVar15);
      if ((char)bVar8 < '\0') {
        bVar8 = bVar8 + 0x48;
      }
      if (bVar8 < (byte)(bVar20 + 0x1c)) {
        uVar13 = P2;
        P2 = uVar13 | 0x1000;
        uVar13 = DAT_00fda0;
        DAT_00fda0 = uVar13 | 0x800;
        sVar1 = CC12;
        sVar12 = Ram00f882;
        CC12 = sVar1 + sVar12;
        uVar13 = CCM3;
        CCM3 = uVar13 & 0xfff2 | 0xf;
        sVar1 = CC12;
        sVar12 = T1;
        if ((sVar1 != sVar12) && (-1 < sVar1 - sVar12)) {
          v_ign_coil14_state = 10;
          return in_r4;
        }
        uVar13 = CC12IC;
        CC12IC = uVar13 | 0x80;
        v_ign_coil14_state = 10;
        return in_r4;
      }
    }
    uVar13 = P2;
    P2 = uVar13 & 0xefff;
    goto code_r0x0ed8f2;
  case 0xdf:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xe0:
    sVar1 = CC15;
    sVar12 = v_crk_prev_stamp;
    puVar9 = (undefined1 *)(sVar1 - sVar12);
    sVar12 = CC15;
    if ((sVar1 == sVar12) && ((undefined1 *)0x4b < puVar9)) {
      v_crk_tooth_per_sh = puVar9;
    }
    else {
      puVar9 = (undefined1 *)v_crk_tooth_per_sh;
    }
    uVar13 = v_ign_dwell_active;
    if (0x493e < uVar13) {
      uVar13 = 0x493e;
    }
    uVar13 = (ushort)(CONCAT22(uVar13 >> 8,uVar13 << 8) / ZEXT24(puVar9));
    uVar18 = PSW;
    if (((uVar18 & 4) != 0) || (0x11ff < uVar13)) {
      uVar13 = 0x1200;
    }
    sVar12 = CC12;
    puVar9 = (undefined1 *)(sVar12 - in_r5);
    if ((short)puVar9 < 0) {
      puVar9 = puVar9 + 0x48;
    }
    bVar20 = (byte)((in_r4 + 0x1400) - uVar13 >> 8);
    if (in_r4 + 0x1400 < uVar13) {
      bVar20 = 0;
    }
    if ((byte)puVar9 < bVar20) {
      sVar12 = CC12;
      sVar1 = CC12;
      uVar13 = sVar1 + 1;
      if (0x48 < uVar13) {
        uVar13 = sVar1 - 0x47;
      }
      CC12 = uVar13;
      uVar13 = CCM3;
      CCM3 = uVar13 & 0xfff9 | 0xf;
      sVar1 = T0;
      sVar12 = -(sVar12 - sVar1);
      if (sVar12 < 0) {
        sVar12 = sVar12 + 0x48;
      }
      if (sVar12 != 0) {
        uVar13 = CC12IC;
        CC12IC = uVar13 | 0x80;
        return in_r4;
      }
      return in_r4;
    }
code_r0x0ed63a:
    v_ign_coil14_state = '\x04';
    do {
      uVar17 = T0;
      CC12 = uVar17;
      uVar13 = CC15;
      sVar1 = CC12;
      sVar12 = T0;
    } while (sVar1 != sVar12);
    sVar1 = CC15;
    sVar12 = v_crk_prev_stamp;
    in_r3 = sVar1 - sVar12;
    sVar12 = CC15;
    if ((sVar1 == sVar12) && (0x4b < in_r3)) {
      v_crk_tooth_per_sh = in_r3;
    }
    else {
      in_r3 = v_crk_tooth_per_sh;
    }
    puVar9 = (undefined1 *)v_ign_dwell_active;
    if ((ushort)((uint)in_r3 * 0x1200 >> 0x10) < 0x100) {
      uVar7 = DAT_00fe0f;
      uVar14 = MDH;
      unaff_r7 = (undefined1 *)CONCAT11(uVar14,uVar7);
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
    sVar12 = CC12;
    puVar9 = (undefined1 *)(sVar12 - in_r5);
    if ((short)puVar9 < 0) {
      puVar9 = puVar9 + 0x48;
    }
    in_r1 = CONCAT11((cVar19 + 0x15U) - (byte)puVar9,cVar15);
    if ((byte)puVar9 <= (byte)(cVar19 + 0x15U)) {
code_r0x0ed6b8:
      if ((ushort)((uint)in_r1 * (uint)in_r3 >> 0x10) < 0x100) {
code_r0x0ed6c6:
        uVar7 = DAT_00fe0f;
        uVar14 = MDH;
        sVar12 = CONCAT11(uVar14,uVar7);
      }
      else {
        sVar12 = -1;
      }
      CC12 = (sVar12 - (short)unaff_r7) + uVar13;
      uVar13 = v_ign_coil_cut_lat;
      if ((uVar13 & 1) == 0) {
        uVar13 = CCM3;
        CCM3 = uVar13 & 0xfff2 | 0xf;
      }
      else {
        uVar13 = CCM3;
        CCM3 = uVar13 & 0xfff1 | 0xf;
        uVar13 = DAT_00fda0;
        DAT_00fda0 = uVar13 | 8;
      }
      sVar1 = CC12;
      sVar12 = T1;
      if ((sVar1 != sVar12) && (-1 < sVar1 - sVar12)) {
        return in_r4;
      }
    }
    uVar13 = CCM3;
    CCM3 = uVar13 | 0xf;
    uVar13 = DAT_00fda0;
    if ((uVar13 & 8) == 0) {
      __atomic(2);
      uVar17 = T1;
      CC12 = uVar17;
      uVar13 = P2;
      P2 = uVar13 | 0x1000;
    }
    else {
      uVar17 = T1;
      CC12 = uVar17;
    }
    uVar13 = CC12IC;
    CC12IC = uVar13 & 0xff7f;
    unaff_r7 = (undefined1 *)DAT_00f88c;
code_r0x0ed710:
    v_ign_coil14_state = 6;
    uVar13 = DAT_00fda0;
    if ((uVar13 & 8) == 0) {
      uVar13 = P2;
      P2 = uVar13 | 0x1000;
      uVar13 = DAT_00fda0;
      DAT_00fda0 = uVar13 | 4;
      uVar17 = CC12;
      DAT_00f8a8 = uVar17;
      uVar17 = CC12;
      DAT_00f8ce = uVar17;
    }
    sVar12 = T1;
    puVar9 = unaff_r7 + sVar12;
    uVar13 = (ushort)DAT_00f541;
    *(undefined2 *)(&DAT_00f8a4 + uVar13) = 0;
    *(undefined1 **)(&v_ign_queue_time + uVar13) = puVar9;
    while ((byte)uVar13 != v_ign_queue_head) {
      uVar18 = uVar13 - 2 & 3;
      if (*(short *)(&v_ign_queue_time + uVar18) - (short)puVar9 < 0) goto code_r0x0ed780;
      uVar17 = *(undefined2 *)(&v_ign_queue_time + uVar18);
      *(undefined1 **)(&v_ign_queue_time + uVar18) = puVar9;
      *(undefined2 *)(&v_ign_queue_time + uVar13) = uVar17;
      uVar17 = *(undefined2 *)(&DAT_00f8a4 + uVar18);
      *(undefined2 *)(&DAT_00f8a4 + uVar18) = *(undefined2 *)(&DAT_00f8a4 + uVar13);
      *(undefined2 *)(&DAT_00f8a4 + uVar13) = uVar17;
      puVar9 = *(undefined1 **)(&v_ign_queue_time + uVar18);
      uVar13 = uVar18;
    }
    Ram00fe90 = puVar9;
    uVar13 = CCM2;
    CCM2 = uVar13 & 0xfff1 | 0xf;
    sVar1 = Ram00fe90;
    sVar12 = T1;
    if ((sVar1 == sVar12) || (sVar1 - sVar12 < 0)) {
      uVar13 = CC8IC;
      CC8IC = uVar13 | 0x80;
    }
code_r0x0ed780:
    puVar9 = (undefined1 *)DAT_00f88a;
    sVar1 = CC15;
    sVar12 = v_crk_prev_stamp;
    uVar13 = sVar1 - sVar12;
    sVar12 = CC15;
    if ((sVar1 == sVar12) && (0x4b < uVar13)) {
      v_crk_tooth_per_sh = uVar13;
    }
    else {
      uVar13 = v_crk_tooth_per_sh;
    }
    if ((ushort)((uint)uVar13 * 0x1200 >> 0x10) < 0x100) {
      uVar7 = DAT_00fe0f;
      uVar14 = MDH;
      puVar10 = (undefined1 *)CONCAT11(uVar14,uVar7);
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
    sVar12 = CC12;
    CC12 = puVar10 + sVar12;
    uVar13 = CCM3;
    CCM3 = uVar13 & 0xfff1 | 0xf;
    sVar1 = CC12;
    sVar12 = T1;
    if ((sVar1 == sVar12) || (sVar1 - sVar12 < 0)) {
      uVar13 = CC12IC;
      CC12IC = uVar13 | 0x80;
    }
    DAT_00f541 = DAT_00f541 + 2 & 3;
    return in_r4;
  case 0xe1:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xe2:
    uVar13 = P2;
    P2 = uVar13 & 0xefff;
    return in_r4;
  case 0xe3:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xe4:
    uVar13 = P2;
    P2 = uVar13 & 0xefff;
    return in_r4;
  case 0xe5:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xe6:
    sVar1 = CC15;
    sVar12 = v_crk_prev_stamp;
    puVar9 = (undefined1 *)(sVar1 - sVar12);
    sVar12 = CC15;
    if ((sVar1 == sVar12) && ((undefined1 *)0x4b < puVar9)) {
      v_crk_tooth_per_sh = puVar9;
    }
    else {
      puVar9 = (undefined1 *)v_crk_tooth_per_sh;
    }
    uVar13 = v_ign_dwell_active;
    if (0x493e < uVar13) {
      uVar13 = 0x493e;
    }
    uVar13 = (ushort)(CONCAT22(uVar13 >> 8,uVar13 << 8) / ZEXT24(puVar9));
    uVar18 = PSW;
    if (((uVar18 & 4) != 0) || (0x11ff < uVar13)) {
      uVar13 = 0x1200;
    }
    bVar20 = (byte)((in_r4 + 0x1400) - uVar13 >> 8);
    if (in_r4 + 0x1400 < uVar13) {
      bVar20 = 0;
    }
    sVar12 = CC13;
    puVar9 = (undefined1 *)(sVar12 - in_r5);
    if ((short)puVar9 < 0) {
      puVar9 = puVar9 + 0x48;
    }
    bVar8 = bVar20 - (byte)puVar9;
    if (bVar8 != 0 && (byte)puVar9 <= bVar20) {
      sVar12 = CC13;
      sVar1 = CC13;
      if (bVar8 < 10) {
        uVar13 = v_crk_sync_flags;
        if ((uVar13 & 0x8000) == 0) {
          uVar18 = (ushort)bVar8;
          uVar13 = sVar1 + uVar18;
          v_ign_coil32_state = 2;
        }
        else {
          uVar18 = 1;
          uVar13 = sVar1 + 1;
          v_ign_coil32_state = 0x10;
        }
      }
      else {
        v_ign_coil32_state = 0;
        uVar18 = 10;
        uVar13 = sVar1 + 10;
      }
      if (0x48 < uVar13) {
        uVar13 = uVar13 - 0x48;
      }
      CC13 = uVar13;
      uVar13 = CCM3;
      CCM3 = uVar13 & 0xff9f | 0xf0;
      sVar1 = T0;
      uVar13 = -(sVar12 - sVar1);
      if ((short)uVar13 < 0) {
        uVar13 = uVar13 + 0x48;
      }
      if (uVar18 <= uVar13) {
        uVar13 = CC13IC;
        CC13IC = uVar13 | 0x80;
        return in_r4;
      }
      return in_r4;
    }
  case 0xe8:
    goto code_r0x0edbba;
  case 0xe9:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xea:
    goto code_r0x0edc90;
  case 0xeb:
    uVar13 = DP3;
    DP3 = uVar13 & 0xbfff;
    goto LAB_0e76de;
  case 0xec:
    do {
      uVar17 = T0;
      CC13 = uVar17;
      sVar4 = CC15;
      sVar1 = CC13;
      sVar12 = T0;
    } while (sVar1 != sVar12);
    sVar12 = CC13;
    puVar9 = (undefined1 *)(sVar12 - in_r5);
    if ((short)puVar9 < 0) {
      puVar9 = puVar9 + 0x48;
    }
    if ((byte)puVar9 <= (byte)(cVar19 + 0x15U)) {
      sVar1 = CC15;
      sVar12 = v_crk_prev_stamp;
      uVar13 = sVar1 - sVar12;
      sVar12 = CC15;
      if ((sVar1 == sVar12) && (0x4b < uVar13)) {
        v_crk_tooth_per_sh = uVar13;
      }
      else {
        uVar13 = v_crk_tooth_per_sh;
      }
      if ((ushort)((uint)CONCAT11((cVar19 + 0x15U) - (byte)puVar9,cVar15) * (uint)uVar13 >> 0x10) <
          0x100) {
        uVar7 = DAT_00fe0f;
        uVar14 = MDH;
        sVar12 = CONCAT11(uVar14,uVar7);
      }
      else {
        sVar12 = -1;
      }
      CC13 = sVar12 + sVar4;
      uVar13 = DAT_00fda0;
      if ((uVar13 & 0x40) == 0) {
        uVar13 = CCM3;
        CCM3 = uVar13 & 0xff2f | 0xf0;
      }
      else {
        uVar13 = CCM3;
        CCM3 = uVar13 & 0xff1f | 0xf0;
      }
      sVar1 = CC13;
      sVar12 = T1;
      if ((sVar1 != sVar12) && (-1 < sVar1 - sVar12)) {
        v_ign_coil32_state = 8;
        return in_r4;
      }
    }
    uVar13 = CCM3;
    CCM3 = uVar13 | 0xf0;
    uVar13 = DAT_00fda0;
    if ((uVar13 & 0x40) == 0) {
      __atomic(2);
      uVar17 = T1;
      CC13 = uVar17;
      uVar13 = P2;
      P2 = uVar13 & 0xdfff;
    }
    else {
      uVar17 = T1;
      CC13 = uVar17;
    }
    uVar13 = CC13IC;
    CC13IC = uVar13 & 0xff7f;
  case 0xee:
    uVar13 = P2;
    P2 = uVar13 & 0xdfff;
    uVar13 = DAT_00fda0;
    if ((uVar13 & 0x20) != 0) {
      uVar17 = CC13;
      DAT_00f8b0 = uVar17;
      uVar13 = DAT_00fda0;
      DAT_00fda0 = uVar13 & 0xffdf;
      uVar18 = (ushort)v_ign_queue_head;
      sVar12 = *(short *)(&DAT_00f8a4 + uVar18);
      uVar13 = uVar18;
      while (sVar12 != 2) {
        uVar13 = uVar13 + 2 & 3;
        uVar17 = *(undefined2 *)(&v_ign_queue_time + uVar13);
        *(undefined2 *)(&v_ign_queue_time + uVar13) = *(undefined2 *)(&v_ign_queue_time + uVar18);
        *(undefined2 *)(&v_ign_queue_time + uVar18) = uVar17;
        sVar12 = *(short *)(&DAT_00f8a4 + uVar13);
        *(undefined2 *)(&DAT_00f8a4 + uVar13) = *(undefined2 *)(&DAT_00f8a4 + uVar18);
        *(short *)(&DAT_00f8a4 + uVar18) = sVar12;
      }
      uVar17 = T1;
      *(undefined2 *)(&v_ign_queue_time + uVar18) = uVar17;
      uVar13 = CC8IC;
      CC8IC = uVar13 | 0x80;
    }
    uVar13 = DAT_00fda0;
    if (((uVar13 & 0x40) == 0) && (uVar13 = DAT_00fd9e, (uVar13 & 0x40) != 0)) {
      unaff_r8 = CC13;
      bRam00f53d = 0;
code_r0x0ede94:
      uVar13 = P2;
      P2 = uVar13 & 0xdfff;
      uVar13 = DAT_00fd9e;
      if ((((uVar13 & 0x40) != 0) && (bRam00f53d = bRam00f53d + 1, bRam00f53d <= bRam00f52a)) &&
         (sVar12 = T1, sVar12 - unaff_r8 < 0x57e4)) {
        bVar8 = bRam00f529;
        if (3 < bRam00f529) {
          bVar8 = 3;
        }
code_r0x0edebe:
        cVar15 = T0._0_1_;
        bVar20 = -(cVar11 - cVar15);
        if ((char)bVar20 < '\0') {
          bVar20 = bVar20 + 0x48;
        }
        if (bVar20 < (byte)(bVar8 + 0x1c)) {
          uVar13 = DAT_00fda2;
          DAT_00fda2 = uVar13 | 1;
          sVar1 = CC13;
          sVar12 = Ram00f884;
          CC13 = sVar1 + sVar12;
          uVar13 = CCM3;
          CCM3 = uVar13 & 0xff1f | 0xf0;
          sVar1 = CC13;
          sVar12 = T1;
          if ((sVar1 != sVar12) && (-1 < sVar1 - sVar12)) {
            v_ign_coil32_state = 0xe;
            return in_r4;
          }
          uVar13 = CC13IC;
          CC13IC = uVar13 | 0x80;
          v_ign_coil32_state = 0xe;
          return in_r4;
        }
      }
    }
code_r0x0ede72:
    uVar13 = DAT_00fda2;
    DAT_00fda2 = uVar13 & 0xfffe;
    uVar18 = DAT_00fda0;
    uVar13 = DAT_00fd9e;
    uVar3 = DAT_00fda0;
    DAT_00fda0 = uVar3 & 0xffef | ((uVar18 & 0x10) >> 4 ^ (uVar13 & 0x20) >> 5) << 4;
    uVar13 = DAT_00fda0;
    DAT_00fda0 = uVar13 & 0xffbf;
    uVar13 = DAT_00fda0;
    if ((uVar13 & 0x10) == 0) {
      CC13 = 0x47;
    }
    else {
      CC13 = 0x23;
    }
    uVar13 = CCM3;
    CCM3 = uVar13 & 0xff9f | 0xf0;
    v_ign_coil32_state = 0;
    return in_r4;
  case 0xed:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xef:
    uVar17 = DAT_00d4b4;
    uVar18 = nvm_eeprom_read_word(uVar17);
    uVar13 = v_fuel_tc_flags;
    if ((uVar13 & 0x4000) != 0) {
      *(undefined1 *)((uint3)DAT_00f435 + 0xf4d6) = 2;
      DAT_00f435 = DAT_00f435 + 1 & 0x1f;
      if (DAT_00f435 == v_sched_q3_head) {
        uVar13 = DAT_00fd96;
        DAT_00fd96 = uVar13 | 0x100;
        v_sched_q3_head = v_sched_q3_head + 1 & 0x1f;
      }
      uVar18 = 0x3c;
      DAT_00f7cc = 0x3c;
    }
    return uVar18;
  case 0xf0:
    goto code_r0x0ede94;
  case 0xf1:
    uVar17 = DAT_00d4da;
    uVar17 = sys_wdm_answer_0(uVar17);
    DAT_00d4d8 = uVar17;
LAB_0e72f8:
    cVar11 = DAT_00e3d9;
    if ((cVar11 == '\x02') && (cVar11 = DAT_00e3f3, cVar11 == '\0')) {
      uVar14 = DAT_00e3d8;
      DAT_00e3cb = uVar14;
      *(undefined1 *)((uint3)DAT_00f431 + 0xf436) = 0x48;
      DAT_00f431 = DAT_00f431 + 1 & 0x1f;
      if (DAT_00f431 == v_sched_q1_head) {
        uVar13 = DAT_00fd96;
        DAT_00fd96 = uVar13 | 0x40;
        v_sched_q1_head = v_sched_q1_head + 1 & 0x1f;
      }
    }
    cVar11 = DAT_00e3d9;
    if (cVar11 == '\x03') {
      bVar20 = DAT_00e3cb;
      sVar12 = DAT_00d4d8;
      DAT_00d4d8 = sVar12 - (ushort)bVar20;
      uVar17 = v_wdm_qa_result;
      uVar13 = sys_wdm_answer_idx(uVar17);
      sVar12 = DAT_00d4d8;
      DAT_00d4d8 = sVar12 + (uVar13 & 0xff);
      cVar11 = DAT_00e3f3;
      if (cVar11 != '\0') {
        *(undefined1 *)((uint3)DAT_00f431 + 0xf436) = 0x48;
        DAT_00f431 = DAT_00f431 + 1 & 0x1f;
        if (DAT_00f431 == v_sched_q1_head) {
          uVar13 = DAT_00fd96;
          DAT_00fd96 = uVar13 | 0x40;
          v_sched_q1_head = v_sched_q1_head + 1 & 0x1f;
        }
      }
    }
    cVar11 = DAT_00e3da;
    if (cVar11 == '\x1e') {
      cVar15 = DAT_00e3f3;
      cVar11 = DAT_00e3db;
      if (cVar15 == cVar11) {
        sys_wdm_err_count(0xe3d5,3,0xc,6);
        cVar11 = DAT_00e3da;
        DAT_00e3da = cVar11 + -1;
      }
      else {
        sys_wdm_err_heal(0xe3d5);
        DAT_00e3da = 0;
      }
    }
    else {
      cVar11 = DAT_00e3da;
      DAT_00e3da = cVar11 + '\x01';
    }
    cVar11 = DAT_00e3da;
    if (cVar11 == '\x1d') {
      cVar11 = DAT_00e3f3;
      if (cVar11 == '\0') {
        bVar20 = DAT_00e3d8;
        DAT_00d4d8 = *(undefined2 *)((uint3)bVar20 * 2 + 0x90722);
      }
      uVar14 = DAT_00e3f3;
      DAT_00e3db = uVar14;
    }
    cVar11 = DAT_00e3f3;
    cVar15 = (char)unaff_r6;
    if (cVar11 == '\0') {
      cVar11 = DAT_00e3dc;
      if (cVar15 == cVar11) {
        sys_wdm_err_heal(0xe3d6);
      }
      else {
        sys_wdm_err_count(0xe3d6,3,0xc,6);
      }
    }
    if (cVar15 == '\'') {
      DAT_00e3dc = 0;
    }
    else {
      DAT_00e3dc = cVar15 + '\x01';
    }
    uVar13 = v_mon_wdm_flags;
    if (((uVar13 & 0x100) != 0) || (uVar13 = DAT_00fd98, (uVar13 & 0x4000) != 0)) {
      bVar20 = DAT_00e3d8;
      DAT_00d4d8 = *(undefined2 *)((uint3)bVar20 * 2 + 0x90722);
    }
    uVar14 = DAT_00d4d8._1_1_;
    DAT_00e3e8 = uVar14;
    uVar14 = DAT_00d4d8._0_1_;
    DAT_00e3e9 = uVar14;
    bVar16 = DAT_00e3f2;
    uVar17 = v_mon_alive_bits;
    DAT_00d4da = uVar17;
    uVar14 = DAT_00d4da._0_1_;
    DAT_00e3ea = uVar14;
    bVar8 = DAT_00d4da._1_1_;
    bVar20 = DAT_00d4da._0_1_;
    DAT_00d4da._0_1_ = bVar20 & ~(bVar8 ^ bVar16);
    bVar20 = DAT_00d4da._0_1_;
    DAT_00d4da._0_1_ = bVar20 | (bVar8 ^ bVar16) & bVar16;
    DAT_00d4da._1_1_ = bVar16;
    uVar17 = DAT_00d4da;
    v_mon_alive_bits = uVar17;
    cVar11 = DAT_00e3de;
    if (cVar11 == '\a') {
      bVar20 = DAT_00e3dd;
      if ((bVar16 & 0x3e ^ bVar20 & 0x3e) == 0x3e) {
        sys_wdm_err_heal(0xe3d7);
      }
      else {
        sys_wdm_err_count(0xe3d7,3,0xc,7);
      }
      DAT_00e3dd = bVar16;
      DAT_00e3de = 0;
    }
    else {
      cVar11 = DAT_00e3de;
      DAT_00e3de = cVar11 + '\x01';
    }
LAB_0e74d2:
    DAT_00e3eb = 0;
    DAT_00e3ec = 0;
    DAT_00e3ed = 0;
    DAT_00e3ee = 0;
    DAT_00e3e7 = 0xad;
LAB_0e759a:
    bVar20 = v_wdm_srst_cnt;
    if ((bVar20 != 0) && (bVar20 < 8)) {
      cVar11 = DAT_00e3e3;
      if (cVar11 == -1) {
        uVar13 = v_crc_flags;
        if ((((uVar13 & 0x20) != 0) && (uVar13 = v_crc_flags, (uVar13 & 1) != 0)) &&
           (uVar13 = v_crc_flags, (uVar13 & 0x400) != 0)) {
          DAT_00e3e3 = 0;
          cVar11 = v_wdm_srst_cnt;
          v_wdm_srst_cnt = cVar11 + -1;
          uVar14 = v_wdm_srst_cnt;
          sys_pair8_write(0xe7d7,0xe7db,uVar14);
        }
      }
      else {
        cVar11 = DAT_00e3e3;
        DAT_00e3e3 = cVar11 + '\x01';
      }
    }
    cVar11 = v_wdm_state;
    if (cVar11 == ';') {
      uVar13 = v_mon_wdm_flags;
      v_mon_wdm_flags = uVar13 & 0xfffb;
      DAT_00e3e7 = 0x3b;
      uVar14 = v_wdm_last_fault;
      DAT_00e3e8 = uVar14;
      uVar14 = v_wdm_srst_cnt;
      DAT_00e3e9 = uVar14;
      cVar11 = DAT_00e3e6;
      if (cVar11 != -1) {
        DAT_00e3e6 = cVar11 + '\x01';
      }
      DAT_00e3eb = 0;
      DAT_00e3ec = 0;
      DAT_00e3ed = 0;
      DAT_00e3ee = 0;
    }
LAB_0e76de:
    uVar13 = DAT_00c0b6;
    if (((uVar13 & 0x1e) != 0) || (uVar13 = DAT_00c0b8, (uVar13 & 0x1e) != 0)) {
      sys_wdm_fault_reset(0xb);
    }
    uVar13 = v_mon_wdm_flags;
    if ((uVar13 & 0x20) != 0) {
      sys_wdm_fault_reset(10);
    }
    uVar13 = v_mon_wdm_flags;
    if (((uVar13 & 0x80) != 0) || (uVar13 = v_mon_cpl_bits_b, (uVar13 & 0x4000) == 0)) {
      sys_wdm_fault_reset(9);
    }
    bVar20 = v_wdm_srst_cnt;
    if (bVar20 < 2) {
      uVar13 = v_mon_wdm_flags;
      if ((uVar13 & 1) == 0) {
        uVar13 = v_mon_wdm_flags;
        v_mon_wdm_flags = uVar13 & 0xffef;
      }
    }
    else if (bVar20 < 8) {
      bVar20 = DAT_00e3e4;
      if (bVar20 < 0x33) {
        DAT_00e3e4 = bVar20 + 1;
        uVar13 = v_mon_wdm_flags;
        v_mon_wdm_flags = uVar13 | 0x10;
      }
      else {
        uVar13 = v_mon_wdm_flags;
        if ((uVar13 & 1) == 0) {
          uVar13 = v_mon_wdm_flags;
          v_mon_wdm_flags = uVar13 & 0xffef;
        }
      }
    }
    else {
      uVar13 = v_mon_wdm_flags;
      v_mon_wdm_flags = uVar13 | 8;
    }
    uVar14 = sys_wdm_frame_xor(0xe3e7);
    DAT_00e3ef = uVar14;
    uVar13 = sys_wdm_spi_kick();
    return uVar13;
  case 0xf2:
    goto code_r0x0ede72;
  case 0xf3:
    DAT_00f51b = (byte)in_r3 | 0x40;
    uVar17 = v_odrvA_out;
    DAT_00f51c = (byte)((ushort)uVar17 >> 0xc) | 0x50;
    DAT_00f51d = 0xb0;
    DAT_00f525 = 6;
    uVar13 = v_ssc_job_flags;
    v_ssc_job_flags = uVar13 & 0xffdf;
    uVar13 = v_ssc_job_flags;
    v_ssc_job_flags = uVar13 | 0x2000;
    __atomic(2);
    uVar13 = DAT_00fd98;
    if ((uVar13 & 0x800) == 0) {
      uVar13 = SSCTIC;
      SSCTIC = uVar13 & 0xff3f | 0xc0;
    }
    return CONCAT11(cVar19,0xb0);
  case 0xf4:
    uVar13 = DAT_00fd9e;
    if (((uVar13 & 0x40) != 0) && (sVar12 = T1, sVar12 - unaff_r8 < 0x57e4)) {
      bVar20 = bRam00f529;
      if (3 < bRam00f529) {
        bVar20 = 3;
      }
      cVar15 = T0._0_1_;
      bVar8 = -(cVar11 - cVar15);
      if ((char)bVar8 < '\0') {
        bVar8 = bVar8 + 0x48;
      }
      if (bVar8 < (byte)(bVar20 + 0x1c)) {
        uVar13 = P2;
        P2 = uVar13 | 0x2000;
        uVar13 = DAT_00fda2;
        DAT_00fda2 = uVar13 | 1;
        sVar1 = CC13;
        sVar12 = Ram00f882;
        CC13 = sVar1 + sVar12;
        uVar13 = CCM3;
        CCM3 = uVar13 & 0xff2f | 0xf0;
        sVar1 = CC13;
        sVar12 = T1;
        if ((sVar1 != sVar12) && (-1 < sVar1 - sVar12)) {
          v_ign_coil32_state = 10;
          return in_r4;
        }
        uVar13 = CC13IC;
        CC13IC = uVar13 | 0x80;
        v_ign_coil32_state = 10;
        return in_r4;
      }
    }
    uVar13 = P2;
    P2 = uVar13 & 0xdfff;
    goto code_r0x0ede72;
  case 0xf5:
    goto code_r0x0e14de;
  case 0xf6:
    sVar1 = CC15;
    sVar12 = v_crk_prev_stamp;
    puVar9 = (undefined1 *)(sVar1 - sVar12);
    sVar12 = CC15;
    if ((sVar1 == sVar12) && ((undefined1 *)0x4b < puVar9)) {
      v_crk_tooth_per_sh = puVar9;
    }
    else {
      puVar9 = (undefined1 *)v_crk_tooth_per_sh;
    }
    uVar13 = v_ign_dwell_active;
    if (0x493e < uVar13) {
      uVar13 = 0x493e;
    }
    uVar13 = (ushort)(CONCAT22(uVar13 >> 8,uVar13 << 8) / ZEXT24(puVar9));
    uVar18 = PSW;
    if (((uVar18 & 4) != 0) || (0x11ff < uVar13)) {
      uVar13 = 0x1200;
    }
    sVar12 = CC13;
    puVar9 = (undefined1 *)(sVar12 - in_r5);
    if ((short)puVar9 < 0) {
      puVar9 = puVar9 + 0x48;
    }
    bVar20 = (byte)((in_r4 + 0x1400) - uVar13 >> 8);
    if (in_r4 + 0x1400 < uVar13) {
      bVar20 = 0;
    }
    if ((byte)puVar9 < bVar20) {
      sVar12 = CC13;
      sVar1 = CC13;
      uVar13 = sVar1 + 1;
      if (0x48 < uVar13) {
        uVar13 = sVar1 - 0x47;
      }
      CC13 = uVar13;
      uVar13 = CCM3;
      CCM3 = uVar13 & 0xff9f | 0xf0;
      sVar1 = T0;
      sVar12 = -(sVar12 - sVar1);
      if (sVar12 < 0) {
        sVar12 = sVar12 + 0x48;
      }
      if (sVar12 != 0) {
        uVar13 = CC13IC;
        CC13IC = uVar13 | 0x80;
        return in_r4;
      }
      return in_r4;
    }
code_r0x0edbba:
    do {
      uVar17 = T0;
      CC13 = uVar17;
      sVar4 = CC15;
      sVar1 = CC13;
      sVar12 = T0;
    } while (sVar1 != sVar12);
    sVar1 = CC15;
    sVar12 = v_crk_prev_stamp;
    uVar13 = sVar1 - sVar12;
    sVar12 = CC15;
    if ((sVar1 == sVar12) && (0x4b < uVar13)) {
      v_crk_tooth_per_sh = uVar13;
    }
    else {
      uVar13 = v_crk_tooth_per_sh;
    }
    puVar9 = (undefined1 *)v_ign_dwell_active;
    if ((ushort)((uint)uVar13 * 0x1200 >> 0x10) < 0x100) {
      uVar7 = DAT_00fe0f;
      uVar14 = MDH;
      puVar10 = (undefined1 *)CONCAT11(uVar14,uVar7);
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
    sVar12 = CC13;
    puVar9 = (undefined1 *)(sVar12 - in_r5);
    if ((short)puVar9 < 0) {
      puVar9 = puVar9 + 0x48;
    }
    if ((byte)puVar9 <= (byte)(cVar19 + 0x15U)) {
      if ((ushort)((uint)CONCAT11((cVar19 + 0x15U) - (byte)puVar9,cVar15) * (uint)uVar13 >> 0x10) <
          0x100) {
        uVar7 = DAT_00fe0f;
        uVar14 = MDH;
        sVar12 = CONCAT11(uVar14,uVar7);
      }
      else {
        sVar12 = -1;
      }
      CC13 = (sVar12 - (short)puVar10) + sVar4;
      uVar13 = v_ign_coil_cut_lat;
      if ((uVar13 & 2) == 0) {
        uVar13 = CCM3;
        CCM3 = uVar13 & 0xff2f | 0xf0;
      }
      else {
        uVar13 = CCM3;
        CCM3 = uVar13 & 0xff1f | 0xf0;
        uVar13 = DAT_00fda0;
        DAT_00fda0 = uVar13 | 0x40;
      }
      sVar1 = CC13;
      sVar12 = T1;
      if ((sVar1 != sVar12) && (-1 < sVar1 - sVar12)) {
        v_ign_coil32_state = 4;
        return in_r4;
      }
    }
    uVar13 = CCM3;
    CCM3 = uVar13 | 0xf0;
    uVar13 = DAT_00fda0;
    if ((uVar13 & 0x40) == 0) {
      __atomic(2);
      uVar17 = T1;
      CC13 = uVar17;
      uVar13 = P2;
      P2 = uVar13 | 0x2000;
    }
    else {
      uVar17 = T1;
      CC13 = uVar17;
    }
    uVar13 = CC13IC;
    CC13IC = uVar13 & 0xff7f;
    unaff_r8 = DAT_00f88c;
code_r0x0edc90:
    v_ign_coil32_state = '\x06';
    uVar13 = DAT_00fda0;
    if ((uVar13 & 0x40) == 0) {
      uVar13 = P2;
      P2 = uVar13 | 0x2000;
      uVar13 = DAT_00fda0;
      DAT_00fda0 = uVar13 | 0x20;
      uVar17 = CC13;
      DAT_00f8ae = uVar17;
      uVar17 = CC13;
      DAT_00f8d6 = uVar17;
    }
    sVar12 = T1;
    unaff_r8 = unaff_r8 + sVar12;
    in_r1 = (ushort)DAT_00f541;
    *(undefined2 *)(&DAT_00f8a4 + in_r1) = 2;
    *(ushort *)(&v_ign_queue_time + in_r1) = unaff_r8;
code_r0x0edcb8:
    while ((byte)in_r1 != v_ign_queue_head) {
      uVar13 = in_r1 - 2 & 3;
      if ((short)(*(short *)(&v_ign_queue_time + uVar13) - unaff_r8) < 0) goto code_r0x0edd00;
      uVar17 = *(undefined2 *)(&v_ign_queue_time + uVar13);
      *(ushort *)(&v_ign_queue_time + uVar13) = unaff_r8;
      *(undefined2 *)(&v_ign_queue_time + in_r1) = uVar17;
      uVar17 = *(undefined2 *)(&DAT_00f8a4 + uVar13);
      *(undefined2 *)(&DAT_00f8a4 + uVar13) = *(undefined2 *)(&DAT_00f8a4 + in_r1);
      *(undefined2 *)(&DAT_00f8a4 + in_r1) = uVar17;
      unaff_r8 = *(ushort *)(&v_ign_queue_time + uVar13);
      in_r1 = uVar13;
    }
    Ram00fe90 = unaff_r8;
    uVar13 = CCM2;
    CCM2 = uVar13 & 0xfff1 | 0xf;
    sVar1 = Ram00fe90;
    sVar12 = T1;
    if ((sVar1 == sVar12) || (sVar1 - sVar12 < 0)) {
      uVar13 = CC8IC;
      CC8IC = uVar13 | 0x80;
    }
code_r0x0edd00:
    DAT_00f541 = DAT_00f541 + 2 & 3;
    puVar9 = (undefined1 *)DAT_00f88a;
    sVar1 = CC15;
    sVar12 = v_crk_prev_stamp;
    uVar13 = sVar1 - sVar12;
    sVar12 = CC15;
    if ((sVar1 == sVar12) && (0x4b < uVar13)) {
      v_crk_tooth_per_sh = uVar13;
    }
    else {
      uVar13 = v_crk_tooth_per_sh;
    }
    if ((ushort)((uint)uVar13 * 0x1200 >> 0x10) < 0x100) {
      uVar7 = DAT_00fe0f;
      uVar14 = MDH;
      puVar10 = (undefined1 *)CONCAT11(uVar14,uVar7);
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
    sVar12 = CC13;
    CC13 = puVar10 + sVar12;
    uVar13 = CCM3;
    CCM3 = uVar13 & 0xff1f | 0xf0;
    sVar1 = CC13;
    sVar12 = T1;
    if ((sVar1 != sVar12) && (-1 < sVar1 - sVar12)) {
      return in_r4;
    }
    uVar13 = CC13IC;
    CC13IC = uVar13 | 0x80;
    return in_r4;
  case 0xf7:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xf8:
    uVar13 = P2;
    P2 = uVar13 & 0xdfff;
    return in_r4;
  case 0xf9:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xfa:
    uVar13 = P2;
    P2 = uVar13 & 0xdfff;
    return in_r4;
  case 0xfb:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xfc:
    if ((char)in_r1 != v_ign_coil14_state) {
      uVar13 = CC12IC;
      CC12IC = uVar13 | 0x80;
      return in_r4;
    }
    return in_r4;
  case 0xfd:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xfe:
    if ((char)in_r1 != v_ign_coil32_state) {
      uVar13 = CC13IC;
      CC13IC = uVar13 | 0x80;
    }
    return in_r4;
  case 0xff:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  return in_r4;
}


/* ---- disassembly ----
0eb588  scxt 0xfe10,#0xfbea
0eb58c  bfldh 0xff10,#0xf0,#0x70
0eb590  bfldl 0xff54,#0x0,#0xf0
0eb594  movbz r2,0xf557
0eb598  mov r2,[r2+#0x4b26]
0eb59c  jmpi cc_UC,[r2]
*/
