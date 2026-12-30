// inj_isr_cc6_cyl3 @ 0eb8c0  (22 bytes)

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Instruction at (ram,0x0ed2e7) overlaps instruction at (ram,0x0ed2e6)
    */
/* WARNING: Removing unreachable block (ram,0x0e5c96) */
/* WARNING: Removing unreachable block (ram,0x0e5b90) */
/* WARNING: Removing unreachable block (ram,0x0e5b0a) */
/* WARNING: Type propagation algorithm not settling */
/* vec 0x16 CC6IC (P2.6 active-low, bank 0xFBEA): injector firing-idx 1 (cyl 3, base tooth 9, state
   0xF558, cut 0xFDD2.1, 13-state tbl 0x90B40) */

ushort inj_isr_cc6_cyl3(ushort param_1,ushort param_2,short param_3,ushort param_4,
                       ushort unaff_00000008)

{
  short sVar1;
  uint uVar2;
  ushort uVar3;
  short sVar4;
  ushort uVar5;
  undefined2 uVar6;
  undefined1 uVar7;
  undefined1 uVar8;
  byte bVar9;
  undefined1 *puVar10;
  undefined1 *puVar11;
  byte *pbVar12;
  char cVar13;
  ushort in_r1;
  short sVar14;
  ushort in_r3;
  undefined1 uVar15;
  byte bVar16;
  ushort uVar17;
  undefined2 uVar18;
  ushort uVar19;
  ushort in_r4;
  char cVar20;
  ushort in_r5;
  byte bVar21;
  char cVar22;
  ushort unaff_r6;
  undefined1 *unaff_r7;
  ushort unaff_r8;
  short unaff_r9;
  undefined2 in_MDH;
  undefined2 in_MDL;
  ushort unaff_CP;
  undefined2 in_MDC;
  byte abStack_b03 [2815];
  undefined2 uStack_4;
  
  uVar17 = PSW;
  PSW = uVar17 & 0xfff | 0x7000;
  uVar17 = CCM1;
  CCM1 = uVar17 & 0xf0ff;
  uVar17 = *(ushort *)((uint3)DAT_00f558 + 0x90b40);
  cVar22 = (char)in_r1;
  uVar15 = (undefined1)in_r4;
  cVar20 = (char)(in_r4 >> 8);
  cVar13 = (char)in_r5;
  bVar16 = (byte)param_1;
  bVar21 = (byte)&stack0xfffe;
  bVar9 = (byte)&stack0xfffe;
  switch(DAT_00f558) {
  case 0:
    uVar17 = DAT_00fda2;
    DAT_00fda2 = uVar17 & 0xbfff;
    uVar17 = DAT_00fda2;
    DAT_00fda2 = uVar17 & 0x7fff;
    bVar21 = v_inj_start_tooth + 9;
    if (0x48 < bVar21) {
      bVar21 = v_inj_start_tooth - 0x3f;
    }
    CC6 = (ushort)bVar21;
    uVar17 = CCM1;
    CCM1 = uVar17 & 0xf0ff | 0x600;
    cVar13 = T0._0_1_;
    bVar21 = -('\t' - cVar13);
    if ((char)bVar21 < '\0') {
      bVar21 = bVar21 + 0x48;
    }
    if (v_inj_start_tooth <= bVar21) {
      uVar17 = CC6IC;
      CC6IC = uVar17 | 0x80;
    }
    DAT_00f558 = 2;
    break;
  case 1:
    goto code_r0x0e20b8;
  case 2:
    puVar10 = (undefined1 *)v_inj_skip_pattern;
    uVar17 = DAT_00f8fe;
    if (puVar10 != (undefined1 *)uVar17) {
      if (((ushort)puVar10 & 0x8000) != 0) {
        puVar10 = (undefined1 *)((ushort)puVar10 & 0x7fff);
        v_inj_skip_pattern = puVar10;
        v_inj_skip_rot = 8;
      }
      DAT_00f8fe = puVar10;
    }
    uVar19 = v_inj_skip_rot;
    uVar17 = uVar19 >> 1;
    if (1 < (uVar19 & 1)) {
      uVar17 = uVar17 | 8;
    }
    v_inj_skip_rot = uVar17;
    uVar17 = DAT_00fda2;
    if (((uVar17 & 0x200) != 0) || (uVar17 = DAT_00f8fe, (uVar19 & uVar17) != 0)) {
      DAT_00f558 = 0;
      return in_r4;
    }
    DAT_00f558 = 4;
  case 4:
    uVar17 = Ram00fdd2;
    if ((uVar17 & 2) == 0) {
      uVar17 = v_inj_fired_flags;
      v_inj_fired_flags = uVar17 | 2;
      uVar17 = DAT_00fda2;
      if ((uVar17 & 0x100) == 0) {
        uVar19 = v_inj_pulse_req;
        uVar3 = Ram00f8ec;
        uVar17 = uVar19 + uVar3;
        if (CARRY2(uVar19,uVar3)) {
          uVar17 = 0xffff;
        }
        sVar14 = DAT_00f8e2;
        *(undefined2 *)(sVar14 + -2) = in_MDC;
        *(undefined2 *)(sVar14 + -4) = in_MDH;
        *(undefined2 *)(sVar14 + -6) = in_MDL;
        uVar2 = (uint)(sVar14 - 6) * (uint)uVar17;
        if (uVar2 < 0x10000000) {
          puVar10 = (undefined1 *)((short)(uVar2 >> 0x10) << 4 | (ushort)uVar2 >> 0xc);
        }
        else {
          puVar10 = (undefined1 *)0xffff;
        }
        uVar17 = v_inj_dead_time;
        puVar11 = puVar10 + uVar17;
        if (CARRY2((ushort)puVar10,uVar17)) {
          puVar11 = (undefined1 *)0xffff;
        }
        Ram00f8f4 = (ushort)puVar11 >> 1;
        __atomic(2);
        uVar17 = P2;
        P2 = uVar17 & 0xffbf;
        uVar18 = T1;
        CC6 = uVar18;
        sVar14 = CC6;
        CC6 = puVar11 + sVar14;
        uVar17 = CCM1;
        CCM1 = uVar17 & 0xf0ff | 0xd00;
        if (((ushort)puVar11 & 0x8000) == 0) {
          sVar14 = T1;
          sVar1 = CC6;
          if ((sVar14 - sVar1 & 0x8000U) == 0) {
            uVar17 = CCM1;
            CCM1 = uVar17 & 0xf0ff;
            uVar17 = P2;
            P2 = uVar17 | 0x40;
            uVar17 = CC6IC;
            CC6IC = uVar17 | 0x80;
          }
        }
        DAT_00f558 = 6;
      }
      else {
        uVar19 = DAT_00f8de;
        uVar3 = v_inj_dead_time;
        uVar17 = uVar19 + (uVar3 >> 1);
        if (CARRY2(uVar19,uVar3 >> 1)) {
          uVar17 = 0xffff;
        }
        Ram00f8f4 = uVar17;
        if (uVar17 < 0x8000) {
          DAT_00f902 = 0;
          __atomic(3);
          sVar14 = T1;
          CC6 = uVar17 * 2 + sVar14;
          uVar17 = P2;
          P2 = uVar17 & 0xffbf;
          uVar17 = CCM1;
          CCM1 = uVar17 & 0xf0ff | 0xd00;
          DAT_00f558 = 0x18;
        }
        else {
          DAT_00f902 = uVar17 + 0x8800;
          __atomic(3);
          sVar14 = T1;
          CC6 = sVar14 + -0x1000;
          uVar17 = P2;
          P2 = uVar17 & 0xffbf;
          uVar17 = CCM1;
          CCM1 = uVar17 & 0xf0ff | 0xe00;
          DAT_00f558 = 0x14;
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
    uVar17 = P2;
    P2 = uVar17 | 0x40;
  case 0xcd:
    uVar18 = Ram00e06f;
    SSCEIC = uVar18;
    uVar17 = DAT_00fda2;
    if ((uVar17 & 0x4000) == 0) {
      uVar17 = DAT_00fda2;
      if ((uVar17 & 0x8000) == 0) {
        uVar19 = v_inj_pulse_req;
        uVar17 = uVar19 - in_r5;
        if (uVar17 != 0 && in_r5 <= uVar19) {
          uVar19 = DAT_00f8da;
          uVar3 = DAT_00f8da;
          if (uVar17 != uVar3 && uVar19 <= uVar17) {
            uVar18 = v_inj_pulse_req;
            __atomic(2);
            uVar19 = P2;
            P2 = uVar19 & 0xffbf;
            uVar18 = T1;
            CC6 = uVar18;
            sVar14 = CC6;
            CC6 = sVar14 + uVar17;
            uVar19 = CCM1;
            CCM1 = uVar19 & 0xf0ff | 0xd00;
            if ((uVar17 & 0x8000) != 0) {
              DAT_00f558 = 8;
              return in_r4;
            }
            sVar14 = T1;
            sVar1 = CC6;
            if ((sVar14 - sVar1 & 0x8000U) == 0) {
              uVar17 = CCM1;
              CCM1 = uVar17 & 0xf0ff;
              uVar17 = P2;
              P2 = uVar17 | 0x40;
              uVar17 = CC6IC;
              CC6IC = uVar17 | 0x80;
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
        uVar17 = CCM1;
        CCM1 = uVar17 & 0xf0ff | 0x600;
        cVar13 = T0._0_1_;
        bVar21 = -('9' - cVar13);
        if ((char)bVar21 < '\0') {
          bVar21 = bVar21 + 0x48;
        }
        if (0x17 < bVar21) {
          uVar17 = CC6IC;
          CC6IC = uVar17 | 0x80;
        }
      }
    }
    else {
      DAT_00f558 = 0;
      uVar17 = CC6IC;
      CC6IC = uVar17 | 0x80;
    }
    break;
  case 7:
    goto code_r0x0edcb8;
  case 9:
    goto code_r0x0e5cba;
  case 10:
    bVar21 = v_inj_prime_mask;
    v_inj_prime_mask = bVar21 & 0xfd;
    uVar17 = DAT_00f8d8;
    uVar19 = v_inj_dead_time;
    puVar10 = (undefined1 *)(uVar17 + (uVar19 >> 2));
    if (CARRY2(uVar17,uVar19 >> 2)) {
      puVar10 = (undefined1 *)0xffff;
    }
    if ((undefined1 *)((short)&DAT_0f3ffe + 1U) < puVar10) {
      DAT_00f902 = puVar10 + -0x3c00;
      __atomic(3);
      sVar14 = T1;
      CC6 = sVar14 + -0x1000;
      uVar17 = P2;
      P2 = uVar17 & 0xffbf;
      uVar17 = CCM1;
      CCM1 = uVar17 & 0xf0ff | 0xe00;
      DAT_00f558 = 0x16;
    }
    else {
      DAT_00f902 = 0;
      __atomic(3);
      sVar14 = T1;
      CC6 = (short)puVar10 * 4 + sVar14;
      uVar17 = P2;
      P2 = uVar17 & 0xffbf;
      uVar17 = CCM1;
      CCM1 = uVar17 & 0xf0ff | 0xd00;
      DAT_00f558 = 0x10;
    }
    break;
  case 0xb:
  case 0x11:
    if (bVar16 != 0) {
      if (bVar16 == 1) {
        CC6IC = 0;
        uVar17 = CCM1;
        CCM1 = uVar17 & 0xf0ff;
        uVar17 = DP2;
        DP2 = uVar17 & 0xffbf;
        uVar17 = P2;
        P2 = uVar17 | 0x40;
        uVar17 = DP2;
        DP2 = uVar17 | 0x40;
        CC6IC = 0x5d;
        uVar17 = P2;
        P2 = uVar17 & 0xffbf;
        sVar14 = T1;
        CC6 = sVar14 + param_2;
        uVar17 = CCM1;
        CCM1 = uVar17 & 0xf0ff | 0xd00;
        if (0x7fff < param_2) {
          return sVar14 + param_2;
        }
        sVar14 = T1;
        sVar1 = CC6;
        uVar17 = sVar14 - sVar1;
        if (uVar17 < 0x8000) {
          uVar19 = CCM1;
          CCM1 = uVar19 & 0xf0ff;
          uVar19 = P2;
          P2 = uVar19 | 0x40;
          return uVar17;
        }
        return uVar17;
      }
      if (bVar16 == 2) {
        CC1IC = 0;
        uVar17 = CCM0;
        CCM0 = uVar17 | 0xf0;
        uVar17 = DP2;
        DP2 = uVar17 & 0xfffd;
        uVar17 = P2;
        P2 = uVar17 | 2;
        uVar17 = DP2;
        DP2 = uVar17 | 2;
        CC1IC = 0x5e;
        uVar17 = P2;
        P2 = uVar17 & 0xfffd;
        sVar14 = T1;
        CC1 = sVar14 + param_2;
        uVar17 = CCM0;
        CCM0 = uVar17 & 0xff2f | 0xf0;
        if (0x7fff < param_2) {
          return sVar14 + param_2;
        }
        sVar14 = T1;
        sVar1 = CC1;
        uVar17 = sVar14 - sVar1;
        if (uVar17 < 0x8000) {
          uVar19 = CCM0;
          CCM0 = uVar19 | 0xf0;
          uVar19 = P2;
          P2 = uVar19 | 2;
          return uVar17;
        }
        return uVar17;
      }
      if (bVar16 != 3) {
        return param_1;
      }
      CC4IC = 0;
      uVar17 = CCM1;
      CCM1 = uVar17 | 0xf;
      uVar17 = DP2;
      DP2 = uVar17 & 0xffef;
      uVar17 = P2;
      P2 = uVar17 | 0x10;
      uVar17 = DP2;
      DP2 = uVar17 | 0x10;
      CC4IC = 0x5f;
      uVar17 = P2;
      P2 = uVar17 & 0xffef;
      sVar14 = T1;
      CC4 = sVar14 + param_2;
      uVar17 = CCM1;
      CCM1 = uVar17 & 0xfff2 | 0xf;
      if (param_2 < 0x8000) {
        sVar14 = T1;
        sVar1 = CC4;
        uVar17 = sVar14 - sVar1;
        if (uVar17 < 0x8000) {
          uVar19 = CCM1;
          CCM1 = uVar19 | 0xf;
          uVar19 = P2;
          P2 = uVar19 | 0x10;
          return uVar17;
        }
        return uVar17;
      }
      return sVar14 + param_2;
    }
    CC5IC = 0;
    uVar17 = CCM1;
    CCM1 = uVar17 | 0xf0;
    uVar17 = DP2;
    DP2 = uVar17 & 0xffdf;
    uVar17 = P2;
    P2 = uVar17 | 0x20;
    uVar17 = DP2;
    DP2 = uVar17 | 0x20;
    CC5IC = 0x5c;
    uVar17 = P2;
    P2 = uVar17 & 0xffdf;
  case 0xf5:
    sVar14 = T1;
    uVar17 = sVar14 + param_2;
    CC5 = uVar17;
    uVar19 = CCM1;
    CCM1 = uVar19 & 0xff2f | 0xf0;
    if (param_2 < 0x8000) {
      sVar14 = T1;
      sVar1 = CC5;
      uVar17 = sVar14 - sVar1;
      if (uVar17 < 0x8000) {
        uVar19 = CCM1;
        CCM1 = uVar19 | 0xf0;
        uVar19 = P2;
        P2 = uVar19 | 0x20;
      }
    }
    return uVar17;
  case 0xc:
  case 0x12:
    goto code_r0x0ebb66;
  case 0xd:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xe:
    uVar17 = P2;
    P2 = uVar17 | 0x40;
    break;
  case 0xf:
    cVar13 = T0._0_1_;
    bVar21 = -('\x15' - cVar13);
    if ((char)bVar21 < '\0') {
      bVar21 = bVar21 + 0x48;
    }
    if ((byte)&stack0xfffe <= bVar21) {
      uVar17 = CC4IC;
      CC4IC = uVar17 | 0x80;
    }
    uVar18 = v_inj_fired_flags;
    DAT_00f54a = DAT_00f54a & 0xf7 | (byte)uVar18 & 8;
    uVar17 = v_inj_fired_flags;
    v_inj_fired_flags = uVar17 & 0xfff7;
    return in_r4;
  case 0x10:
    uVar17 = P2;
    P2 = uVar17 | 0x40;
    DAT_00f902 = 0;
    DAT_00f558 = 0x12;
    break;
  case 0x13:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x14:
    uVar17 = DAT_00f902;
    sVar14 = CC6;
    if (uVar17 < 0x8000) {
      DAT_00f902 = 0;
      CC6 = uVar17 * 2 + sVar14;
      uVar17 = CCM1;
      CCM1 = uVar17 & 0xf0ff | 0xd00;
      DAT_00f558 = 0x18;
    }
    else {
      DAT_00f902 = uVar17 + 0x8800;
      CC6 = sVar14 + -0x1000;
      uVar17 = CCM1;
      CCM1 = uVar17 & 0xf0ff | 0xe00;
    }
    break;
  case 0x15:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x16:
    uVar17 = DAT_00f902;
    sVar14 = CC6;
    if (uVar17 < 0x4000) {
      DAT_00f902 = 0;
      CC6 = uVar17 * 4 + sVar14;
      uVar17 = CCM1;
      CCM1 = uVar17 & 0xf0ff | 0xd00;
      DAT_00f558 = 0x10;
    }
    else {
      DAT_00f902 = uVar17 + 0xc400;
      CC6 = sVar14 + -0x1000;
      uVar17 = CCM1;
      CCM1 = uVar17 & 0xf0ff | 0xe00;
    }
    break;
  case 0x17:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x18:
    DAT_00f902 = 0;
    uVar17 = P2;
    P2 = uVar17 | 0x40;
    uVar17 = CC6IC;
    CC6IC = uVar17 & 0xff7f;
    break;
  case 0x19:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x1a:
    uVar17 = DAT_00fda4;
    DAT_00fda4 = uVar17 & 0xfffe;
    uVar17 = DAT_00fda4;
    DAT_00fda4 = uVar17 & 0xfffd;
    bVar21 = v_inj_start_tooth + 0x1b;
    if (0x48 < bVar21) {
      bVar21 = v_inj_start_tooth - 0x2d;
    }
    CC1 = (ushort)bVar21;
    uVar17 = CCM0;
    CCM0 = uVar17 & 0xff9f | 0xf0;
    cVar13 = T0._0_1_;
    bVar21 = -('\x1b' - cVar13);
    if ((char)bVar21 < '\0') {
      bVar21 = bVar21 + 0x48;
    }
    if (v_inj_start_tooth <= bVar21) {
      uVar17 = CC1IC;
      CC1IC = uVar17 | 0x80;
    }
    DAT_00f559 = 2;
    return in_r4;
  case 0x1b:
    do {
      uVar17 = *(ushort *)((uint3)((ushort)unaff_r7 & 0x3fff) + 0xf0000);
      uVar17 = *(short *)((uint3)(*(ushort *)((uint3)((ushort)unaff_r7 & 0x3fff) + 0xf0000) & 0x3fff
                                 ) + 0xf0000) << 0xd |
               *(ushort *)((uint3)(uVar17 & 0x3fff) + 0xf0000) >> 3 |
               *(short *)((uint3)(uVar17 + 2 & 0x3fff) + 0xf0000) << 0xd;
      while( true ) {
        *(ushort *)((uint3)(unaff_r8 + 2 & 0x3fff) + 0xf0000) = uVar17;
        if ((*(ushort *)
              ((uint3)(*(short *)((uint3)((ushort)unaff_r7 & 0x3fff) + 0xf0000) + 2U & 0x3fff) +
              0xf0000) & 0x8000) == 0) {
          uVar17 = 0;
        }
        else {
          uVar17 = *(short *)((uint3)(*(ushort *)((uint3)((ushort)unaff_r7 & 0x3fff) + 0xf0000) &
                                     0x3fff) + 0xf0000) << 0xb |
                   (*(ushort *)
                     ((uint3)(*(ushort *)((uint3)((ushort)unaff_r7 & 0x3fff) + 0xf0000) & 0x3fff) +
                     0xf0000) & 0x1fff) >> 5;
        }
        *(ushort *)((uint3)(unaff_r8 + 4 & 0x3fff) + 0xf0000) = uVar17;
        *(byte *)((uint3)(unaff_r8 + 6 & 0x3fff) + 0xf0000) =
             (*(char *)((uint3)(unaff_CP + 5 & 0x3fff) + 0xf0000) << 2 |
              (byte)(((short)(*(byte *)((uint3)(in_r1 & 0x3fff) + 0xf0000) & 2) >> 1) << 1) |
             (byte)((ushort)*(undefined2 *)
                             ((uint3)(*(short *)((uint3)((ushort)unaff_r7 & 0x3fff) + 0xf0000) + 2U
                                     & 0x3fff) + 0xf0000) >> 0xf)) << 2;
        uVar17 = unaff_r6;
        uVar19 = unaff_r8;
        while( true ) {
          can_memcpy_thunk(uVar19 + 7,&stack0x0000,8);
          bVar21 = (char)uVar17 + 1;
          unaff_r6 = (ushort)bVar21;
          unaff_r8 = uVar19 + 0x10;
          if (0xf < bVar21) {
            DAT_0f2f00 = DAT_0f2f00 & 0xfffe;
            return DAT_0f2f00;
          }
          if ((unaff_00000008 >> (uVar17 & 0xff) & 1) != 0) break;
          if (bVar21 == 1) {
            *(undefined2 *)((uint3)(unaff_r8 & 0x3fff) + 0xf0000) = 0x55a5;
            *(undefined1 *)((uint3)(uVar19 + 0x16 & 0x3fff) + 0xf0000) = 8;
          }
          else {
            *(undefined2 *)((uint3)(unaff_r8 & 0x3fff) + 0xf0000) = 0x5555;
            *(undefined1 *)((uint3)(uVar19 + 0x16 & 0x3fff) + 0xf0000) = 0;
          }
          *(undefined2 *)((uint3)(uVar19 + 0x12 & 0x3fff) + 0xf0000) = 0xffff;
          *(undefined2 *)((uint3)(uVar19 + 0x14 & 0x3fff) + 0xf0000) = 0xffff;
          uVar17 = unaff_r6;
          uVar19 = unaff_r8;
        }
        unaff_r7 = *(undefined1 **)((uint3)bVar21 * 2 + 0x90698);
        unaff_CP = *(ushort *)((uint3)((ushort)(unaff_r7 + 4) & 0x3fff) + 0xf0000);
        in_r1 = unaff_CP + 1;
        if ((*(byte *)((uint3)(in_r1 & 0x3fff) + 0xf0000) & 2) == 2) {
          if (((*(char *)((uint3)((ushort)(unaff_r7 + 7) & 0x3fff) + 0xf0000) == '\0') &&
              (*(char *)((uint3)*(byte *)((uint3)(unaff_CP & 0x3fff) + 0xf0000) + 0x906b8) == -1))
             && (*(short *)((uint3)(unaff_CP + 10 & 0x3fff) + 0xf0000) == 0 &&
                 *(short *)((uint3)(unaff_CP + 0xc & 0x3fff) + 0xf0000) == 0)) {
            uVar18 = 0x5595;
          }
          else {
            uVar18 = 0x55a5;
          }
        }
        else {
          uVar18 = 0x5599;
        }
        *(undefined2 *)((uint3)(unaff_r8 & 0x3fff) + 0xf0000) = uVar18;
        if ((*(ushort *)
              ((uint3)(*(short *)((uint3)((ushort)unaff_r7 & 0x3fff) + 0xf0000) + 2U & 0x3fff) +
              0xf0000) & 0x8000) == 0) break;
        uVar17 = (*(ushort *)
                   ((uint3)(*(short *)((uint3)((ushort)unaff_r7 & 0x3fff) + 0xf0000) + 2U & 0x3fff)
                   + 0xf0000) & 0x1fff) >> 5 |
                 *(short *)((uint3)(*(short *)((uint3)((ushort)unaff_r7 & 0x3fff) + 0xf0000) + 2U &
                                   0x3fff) + 0xf0000) << 0xb |
                 (*(ushort *)
                   ((uint3)(*(ushort *)((uint3)((ushort)unaff_r7 & 0x3fff) + 0xf0000) & 0x3fff) +
                   0xf0000) & 0xe000) >> 5;
      }
    } while( true );
  case 0x1c:
    puVar10 = (undefined1 *)v_inj_skip_pattern;
    uVar17 = DAT_00f8fe;
    if (puVar10 != (undefined1 *)uVar17) {
      if (((ushort)puVar10 & 0x8000) != 0) {
        puVar10 = (undefined1 *)((ushort)puVar10 & 0x7fff);
        v_inj_skip_pattern = puVar10;
        v_inj_skip_rot = 8;
      }
      DAT_00f8fe = puVar10;
    }
    uVar19 = v_inj_skip_rot;
    uVar17 = uVar19 >> 1;
    if (1 < (uVar19 & 1)) {
      uVar17 = uVar17 | 8;
    }
    v_inj_skip_rot = uVar17;
    uVar17 = DAT_00fda2;
    if (((uVar17 & 0x200) != 0) || (uVar17 = DAT_00f8fe, (uVar19 & uVar17) != 0)) {
      DAT_00f559 = 0;
      return in_r4;
    }
    DAT_00f559 = 4;
  case 0x1e:
    uVar17 = Ram00fdd2;
    if ((uVar17 & 4) != 0) {
      return in_r4;
    }
    uVar17 = v_inj_fired_flags;
    v_inj_fired_flags = uVar17 | 4;
    uVar17 = DAT_00fda2;
    if ((uVar17 & 0x100) == 0) {
      uVar19 = v_inj_pulse_req;
      uVar3 = Ram00f8ee;
      uVar17 = uVar19 + uVar3;
      if (CARRY2(uVar19,uVar3)) {
        uVar17 = 0xffff;
      }
      sVar14 = DAT_00f8e4;
      *(undefined2 *)(sVar14 + -2) = in_MDC;
      *(undefined2 *)(sVar14 + -4) = in_MDH;
      *(undefined2 *)(sVar14 + -6) = in_MDL;
      uVar2 = (uint)(sVar14 - 6) * (uint)uVar17;
      if (uVar2 < 0x10000000) {
        puVar10 = (undefined1 *)((short)(uVar2 >> 0x10) << 4 | (ushort)uVar2 >> 0xc);
      }
      else {
        puVar10 = (undefined1 *)0xffff;
      }
      uVar17 = v_inj_dead_time;
      puVar11 = puVar10 + uVar17;
      if (CARRY2((ushort)puVar10,uVar17)) {
        puVar11 = (undefined1 *)0xffff;
      }
      Ram00f8f6 = (ushort)puVar11 >> 1;
      __atomic(2);
      uVar17 = P2;
      P2 = uVar17 & 0xfffd;
      uVar18 = T1;
      CC1 = uVar18;
      sVar14 = CC1;
      CC1 = puVar11 + sVar14;
      uVar17 = CCM0;
      CCM0 = uVar17 & 0xff2f | 0xf0;
      if (((ushort)puVar11 & 0x8000) == 0) {
        sVar14 = T1;
        sVar1 = CC1;
        if ((sVar14 - sVar1 & 0x8000U) == 0) {
          uVar17 = CCM0;
          CCM0 = uVar17 | 0xf0;
          uVar17 = P2;
          P2 = uVar17 | 2;
          uVar17 = CC1IC;
          CC1IC = uVar17 | 0x80;
        }
      }
      DAT_00f559 = 6;
      return in_r4;
    }
    uVar19 = DAT_00f8de;
    uVar3 = v_inj_dead_time;
    uVar17 = uVar19 + (uVar3 >> 1);
    if (CARRY2(uVar19,uVar3 >> 1)) {
      uVar17 = 0xffff;
    }
    Ram00f8f6 = uVar17;
    if (0x7fff < uVar17) {
      DAT_00f904 = uVar17 + 0x8800;
      __atomic(3);
      sVar14 = T1;
      CC1 = sVar14 + -0x1000;
      uVar17 = P2;
      P2 = uVar17 & 0xfffd;
      uVar17 = CCM0;
      CCM0 = uVar17 & 0xff1f | 0xf0;
      DAT_00f559 = 0x14;
      return in_r4;
    }
    DAT_00f904 = 0;
    __atomic(3);
    sVar14 = T1;
    CC1 = uVar17 * 2 + sVar14;
    uVar17 = P2;
    P2 = uVar17 & 0xfffd;
    uVar17 = CCM0;
    CCM0 = uVar17 & 0xff2f | 0xf0;
    DAT_00f559 = 0x18;
    return in_r4;
  case 0x1d:
    return in_r4;
  case 0x1f:
    goto code_r0x0e14bc;
  case 0x20:
  case 0x22:
    uVar17 = P2;
    P2 = uVar17 | 2;
    uVar17 = DAT_00fda4;
    if ((uVar17 & 1) != 0) {
      uVar17 = CC1IC;
      CC1IC = uVar17 | 0x80;
      DAT_00f559 = 0;
      return in_r4;
    }
    uVar17 = DAT_00fda4;
    if ((uVar17 & 2) != 0) {
      CC1 = 0x1b;
      uVar17 = CCM0;
      CCM0 = uVar17 & 0xff9f | 0xf0;
      cVar13 = T0._0_1_;
      bVar21 = -('\x03' - cVar13);
      if ((char)bVar21 < '\0') {
        bVar21 = bVar21 + 0x48;
      }
      if (0x17 < bVar21) {
        uVar17 = CC1IC;
        CC1IC = uVar17 | 0x80;
        DAT_00f559 = 0;
        return in_r4;
      }
      DAT_00f559 = 0;
      return in_r4;
    }
    uVar19 = v_inj_pulse_req;
    uVar17 = uVar19 - unaff_r6;
    if (uVar17 != 0 && unaff_r6 <= uVar19) {
      uVar19 = DAT_00f8da;
      uVar3 = DAT_00f8da;
      if (uVar17 != uVar3 && uVar19 <= uVar17) {
        uVar18 = v_inj_pulse_req;
        __atomic(2);
        uVar19 = P2;
        P2 = uVar19 & 0xfffd;
        uVar18 = T1;
        CC1 = uVar18;
        sVar14 = CC1;
        CC1 = sVar14 + uVar17;
        uVar19 = CCM0;
        CCM0 = uVar19 & 0xff2f | 0xf0;
        if ((uVar17 & 0x8000) != 0) {
          DAT_00f559 = 8;
          return in_r4;
        }
        sVar14 = T1;
        sVar1 = CC1;
        if ((sVar14 - sVar1 & 0x8000U) == 0) {
          uVar17 = CCM0;
          CCM0 = uVar17 | 0xf0;
          uVar17 = P2;
          P2 = uVar17 | 2;
          uVar17 = CC1IC;
          CC1IC = uVar17 | 0x80;
          DAT_00f559 = 8;
          return in_r4;
        }
        DAT_00f559 = 8;
        return in_r4;
      }
    }
    DAT_00f559 = 0xc;
    return in_r4;
  case 0x21:
    goto code_r0x0e14be;
  case 0x23:
    uVar19 = Ram00ffa8;
    if ((uVar19 & 1) == 0) {
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
    uVar19 = Ram00ffa8;
    Ram00ffa8 = uVar19 & 0xfffe;
    bVar21 = DAT_00f842._1_1_;
    DAT_00f842._1_1_ = bVar21 - (byte)uVar17;
    uVar19 = DAT_00fd96;
    DAT_00fd96 = uVar19 | 0x100;
    DAT_00f7cc = 0x3c;
    v_sched_q3_head = v_sched_q3_head + 1 & 0x1f;
    sRam0f083d = (sRam0f083d - in_r4) - (ushort)(bVar21 < (byte)uVar17);
    return 0x3c;
  case 0x24:
    bVar21 = v_inj_prime_mask;
    v_inj_prime_mask = bVar21 & 0xfb;
    uVar17 = DAT_00f8d8;
    uVar19 = v_inj_dead_time;
    puVar10 = (undefined1 *)(uVar17 + (uVar19 >> 2));
    if (CARRY2(uVar17,uVar19 >> 2)) {
      puVar10 = (undefined1 *)0xffff;
    }
    if ((undefined1 *)((short)&DAT_0f3ffe + 1U) < puVar10) {
      DAT_00f904 = puVar10 + -0x3c00;
      __atomic(3);
      sVar14 = T1;
      CC1 = sVar14 + -0x1000;
      uVar17 = P2;
      P2 = uVar17 & 0xfffd;
      uVar17 = CCM0;
      CCM0 = uVar17 & 0xff1f | 0xf0;
      DAT_00f559 = 0x16;
      return in_r4;
    }
    DAT_00f904 = 0;
    __atomic(3);
    sVar14 = T1;
    CC1 = (short)puVar10 * 4 + sVar14;
    uVar17 = P2;
    P2 = uVar17 & 0xfffd;
    uVar17 = CCM0;
    CCM0 = uVar17 & 0xff2f | 0xf0;
    DAT_00f559 = 0x10;
    return in_r4;
  case 0x25:
  case 0x2b:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x26:
  case 0x2c:
    return in_r4;
  case 0x27:
    goto code_r0x0e0ebe;
  case 0x28:
    uVar17 = P2;
    P2 = uVar17 | 2;
    return in_r4;
  case 0x29:
    if (in_r3 == 0xff00) {
      uVar17 = DAT_00fb82;
    }
    else {
      uVar17 = DAT_00fb82;
      in_r4 = DAT_00fb86;
      if (in_r3 < uVar17) {
        uVar17 = in_r3;
      }
    }
    sVar1 = CC11;
    sVar14 = CC11;
    CC11 = sVar14 + uVar17;
    uVar19 = CCM2;
    CCM2 = uVar19 & 0xfff | 0xe000;
    sVar14 = T1;
    if (uVar17 <= (ushort)(sVar14 - sVar1)) {
      __atomic(1);
      uVar17 = CC11IC;
      CC11IC = uVar17 & 0xff37 | 0xff;
    }
    return in_r4;
  case 0x2a:
    uVar17 = P2;
    P2 = uVar17 | 2;
    DAT_00f904 = 0;
    DAT_00f559 = 0x12;
    return in_r4;
  case 0x2d:
    return in_r4;
  case 0x2e:
    uVar17 = DAT_00f904;
    sVar14 = CC1;
    if (0x7fff < uVar17) {
      DAT_00f904 = uVar17 + 0x8800;
      CC1 = sVar14 + -0x1000;
      uVar17 = CCM0;
      CCM0 = uVar17 & 0xff1f | 0xf0;
      return in_r4;
    }
    DAT_00f904 = 0;
    CC1 = uVar17 * 2 + sVar14;
    uVar17 = CCM0;
    CCM0 = uVar17 & 0xff2f | 0xf0;
    DAT_00f559 = 0x18;
    return in_r4;
  case 0x2f:
    goto code_r0x0edebe;
  case 0x30:
    uVar17 = DAT_00f904;
    sVar14 = CC1;
    if (0x3fff < uVar17) {
      DAT_00f904 = uVar17 + 0xc400;
      CC1 = sVar14 + -0x1000;
      uVar17 = CCM0;
      CCM0 = uVar17 & 0xff1f | 0xf0;
      return in_r4;
    }
    DAT_00f904 = 0;
    CC1 = uVar17 * 4 + sVar14;
    uVar17 = CCM0;
    CCM0 = uVar17 & 0xff2f | 0xf0;
    DAT_00f559 = 0x10;
    return in_r4;
  case 0x31:
    goto code_r0x0e1ebe;
  case 0x32:
    DAT_00f904 = 0;
    uVar17 = P2;
    P2 = uVar17 | 2;
    uVar17 = CC1IC;
    CC1IC = uVar17 & 0xff7f;
    return in_r4;
  case 0x33:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x34:
    uVar17 = DAT_00fda4;
    DAT_00fda4 = uVar17 & 0xfffb;
    uVar17 = DAT_00fda4;
    DAT_00fda4 = uVar17 & 0xfff7;
    bVar21 = v_inj_start_tooth + 0x2d;
    if (0x48 < bVar21) {
      bVar21 = v_inj_start_tooth - 0x1b;
    }
    CC4 = (ushort)bVar21;
    uVar17 = CCM1;
    CCM1 = uVar17 & 0xfff9 | 0xf;
    cVar13 = T0._0_1_;
    bVar21 = -('-' - cVar13);
    if ((char)bVar21 < '\0') {
      bVar21 = bVar21 + 0x48;
    }
    if (v_inj_start_tooth <= bVar21) {
      uVar17 = CC4IC;
      CC4IC = uVar17 | 0x80;
    }
    DAT_00f55a = 2;
    return in_r4;
  case 0x35:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x36:
    puVar10 = (undefined1 *)v_inj_skip_pattern;
    uVar17 = DAT_00f8fe;
    if (puVar10 != (undefined1 *)uVar17) {
      if (((ushort)puVar10 & 0x8000) != 0) {
        puVar10 = (undefined1 *)((ushort)puVar10 & 0x7fff);
        v_inj_skip_pattern = puVar10;
        v_inj_skip_rot = 8;
      }
      DAT_00f8fe = puVar10;
    }
    uVar19 = v_inj_skip_rot;
    uVar17 = uVar19 >> 1;
    if (1 < (uVar19 & 1)) {
      uVar17 = uVar17 | 8;
    }
    v_inj_skip_rot = uVar17;
    uVar17 = DAT_00fda2;
    if (((uVar17 & 0x200) != 0) || (uVar17 = DAT_00f8fe, (uVar19 & uVar17) != 0)) {
      DAT_00f55a = 0;
      return in_r4;
    }
    DAT_00f55a = 4;
  case 0x38:
    uVar17 = Ram00fdd2;
    if ((uVar17 & 8) != 0) {
      return in_r4;
    }
    uVar17 = v_inj_fired_flags;
    v_inj_fired_flags = uVar17 | 8;
    uVar17 = DAT_00fda2;
    if ((uVar17 & 0x100) == 0) {
      uVar19 = v_inj_pulse_req;
      uVar3 = Ram00f8f0;
      uVar17 = uVar19 + uVar3;
      if (CARRY2(uVar19,uVar3)) {
        uVar17 = 0xffff;
      }
      sVar14 = DAT_00f8e6;
      *(undefined2 *)(sVar14 + -2) = in_MDC;
      *(undefined2 *)(sVar14 + -4) = in_MDH;
      *(undefined2 *)(sVar14 + -6) = in_MDL;
      uVar2 = (uint)(sVar14 - 6) * (uint)uVar17;
      if (uVar2 < 0x10000000) {
        puVar10 = (undefined1 *)((short)(uVar2 >> 0x10) << 4 | (ushort)uVar2 >> 0xc);
      }
      else {
        puVar10 = (undefined1 *)0xffff;
      }
      uVar17 = v_inj_dead_time;
      puVar11 = puVar10 + uVar17;
      if (CARRY2((ushort)puVar10,uVar17)) {
        puVar11 = (undefined1 *)0xffff;
      }
      Ram00f8f8 = (ushort)puVar11 >> 1;
      __atomic(2);
      uVar17 = P2;
      P2 = uVar17 & 0xffef;
      uVar18 = T1;
      CC4 = uVar18;
      sVar14 = CC4;
      CC4 = puVar11 + sVar14;
      uVar17 = CCM1;
      CCM1 = uVar17 & 0xfff2 | 0xf;
      if (((ushort)puVar11 & 0x8000) == 0) {
        sVar14 = T1;
        sVar1 = CC4;
        if ((sVar14 - sVar1 & 0x8000U) == 0) {
          uVar17 = CCM1;
          CCM1 = uVar17 | 0xf;
          uVar17 = P2;
          P2 = uVar17 | 0x10;
          uVar17 = CC4IC;
          CC4IC = uVar17 | 0x80;
        }
      }
      DAT_00f55a = 6;
      return in_r4;
    }
    uVar19 = DAT_00f8de;
    uVar3 = v_inj_dead_time;
    uVar17 = uVar19 + (uVar3 >> 1);
    if (CARRY2(uVar19,uVar3 >> 1)) {
      uVar17 = 0xffff;
    }
    Ram00f8f8 = uVar17;
    if (0x7fff < uVar17) {
      DAT_00f906 = uVar17 + 0x8800;
      __atomic(3);
      sVar14 = T1;
      CC4 = sVar14 + -0x1000;
      uVar17 = P2;
      P2 = uVar17 & 0xffef;
      uVar17 = CCM1;
      CCM1 = uVar17 & 0xfff1 | 0xf;
      DAT_00f55a = 0x14;
      return in_r4;
    }
    DAT_00f906 = 0;
    __atomic(3);
    sVar14 = T1;
    CC4 = uVar17 * 2 + sVar14;
    uVar17 = P2;
    P2 = uVar17 & 0xffef;
    uVar17 = CCM1;
    CCM1 = uVar17 & 0xfff2 | 0xf;
    DAT_00f55a = 0x18;
    return in_r4;
  case 0x37:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x39:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x3a:
  case 0x3c:
    uVar17 = P2;
    P2 = uVar17 | 0x10;
    uVar17 = DAT_00fda4;
    if ((uVar17 & 4) != 0) {
      uVar17 = CC4IC;
      CC4IC = uVar17 | 0x80;
      DAT_00f55a = 0;
      return in_r4;
    }
    uVar17 = DAT_00fda4;
    if ((uVar17 & 8) != 0) {
      CC4 = 0x2d;
      uVar17 = CCM1;
      CCM1 = uVar17 & 0xfff9 | 0xf;
      cVar13 = T0._0_1_;
      bVar21 = -('\x15' - cVar13);
      if ((char)bVar21 < '\0') {
        bVar21 = bVar21 + 0x48;
      }
      if (0x17 < bVar21) {
        uVar17 = CC4IC;
        CC4IC = uVar17 | 0x80;
        DAT_00f55a = 0;
        return in_r4;
      }
      DAT_00f55a = 0;
      return in_r4;
    }
    puVar10 = (undefined1 *)v_inj_pulse_req;
    uVar17 = (short)puVar10 - (short)unaff_r7;
    if (uVar17 != 0 && unaff_r7 <= puVar10) {
      uVar19 = DAT_00f8da;
      uVar3 = DAT_00f8da;
      if (uVar17 != uVar3 && uVar19 <= uVar17) {
        uVar18 = v_inj_pulse_req;
        __atomic(2);
        uVar19 = P2;
        P2 = uVar19 & 0xffef;
        uVar18 = T1;
        CC4 = uVar18;
        sVar14 = CC4;
        CC4 = sVar14 + uVar17;
        uVar19 = CCM1;
        CCM1 = uVar19 & 0xfff2 | 0xf;
        if ((uVar17 & 0x8000) != 0) {
          DAT_00f55a = 8;
          return in_r4;
        }
        sVar14 = T1;
        sVar1 = CC4;
        if ((sVar14 - sVar1 & 0x8000U) == 0) {
          uVar17 = CCM1;
          CCM1 = uVar17 | 0xf;
          uVar17 = P2;
          P2 = uVar17 | 0x10;
          uVar17 = CC4IC;
          CC4IC = uVar17 | 0x80;
          DAT_00f55a = 8;
          return in_r4;
        }
        DAT_00f55a = 8;
        return in_r4;
      }
    }
    DAT_00f55a = 0xc;
    return in_r4;
  case 0x3b:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x3d:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x3e:
    bVar21 = v_inj_prime_mask;
    v_inj_prime_mask = bVar21 & 0xf7;
    uVar17 = DAT_00f8d8;
    uVar19 = v_inj_dead_time;
    puVar10 = (undefined1 *)(uVar17 + (uVar19 >> 2));
    if (CARRY2(uVar17,uVar19 >> 2)) {
      puVar10 = (undefined1 *)0xffff;
    }
    if ((undefined1 *)((short)&DAT_0f3ffe + 1U) < puVar10) {
      DAT_00f906 = puVar10 + -0x3c00;
      __atomic(3);
      sVar14 = T1;
      CC4 = sVar14 + -0x1000;
      uVar17 = P2;
      P2 = uVar17 & 0xffef;
      uVar17 = CCM1;
      CCM1 = uVar17 & 0xfff1 | 0xf;
      DAT_00f55a = 0x16;
      return in_r4;
    }
    DAT_00f906 = 0;
    __atomic(3);
    sVar14 = T1;
    CC4 = (short)puVar10 * 4 + sVar14;
    uVar17 = P2;
    P2 = uVar17 & 0xffef;
    uVar17 = CCM1;
    CCM1 = uVar17 & 0xfff2 | 0xf;
    DAT_00f55a = 0x10;
    return in_r4;
  case 0x3f:
                    /* WARNING: Could not recover jumptable at 0x0ed4c4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    uVar17 = (*(code *)((uint3)*(ushort *)((uint3)in_r1 + 0x90bf6) | 0xe0000))();
    return uVar17;
  case 0x40:
  case 0x46:
    return in_r4;
  case 0x41:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x42:
    uVar17 = P2;
    P2 = uVar17 | 0x10;
    return in_r4;
  case 0x43:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x44:
    uVar17 = P2;
    P2 = uVar17 | 0x10;
    DAT_00f906 = 0;
    DAT_00f55a = 0x12;
    return in_r4;
  case 0x45:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x47:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x48:
    uVar17 = DAT_00f906;
    sVar14 = CC4;
    if (0x7fff < uVar17) {
      DAT_00f906 = uVar17 + 0x8800;
      CC4 = sVar14 + -0x1000;
      uVar17 = CCM1;
      CCM1 = uVar17 & 0xfff1 | 0xf;
      return in_r4;
    }
    DAT_00f906 = 0;
    CC4 = uVar17 * 2 + sVar14;
    uVar17 = CCM1;
    CCM1 = uVar17 & 0xfff2 | 0xf;
    DAT_00f55a = 0x18;
    return in_r4;
  case 0x49:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x4a:
    uVar17 = DAT_00f906;
    sVar14 = CC4;
    if (0x3fff < uVar17) {
      DAT_00f906 = uVar17 + 0xc400;
      CC4 = sVar14 + -0x1000;
      uVar17 = CCM1;
      CCM1 = uVar17 & 0xfff1 | 0xf;
      return in_r4;
    }
    DAT_00f906 = 0;
    CC4 = uVar17 * 4 + sVar14;
    uVar17 = CCM1;
    CCM1 = uVar17 & 0xfff2 | 0xf;
    DAT_00f55a = 0x10;
    return in_r4;
  case 0x4b:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x4c:
    DAT_00f906 = 0;
    uVar17 = P2;
    P2 = uVar17 | 0x10;
    uVar17 = CC4IC;
    CC4IC = uVar17 & 0xff7f;
    return in_r4;
  case 0x4d:
    DAT_00e3e8 = 0;
  case 0x5b:
  case 0x5d:
  case 99:
  case 0x65:
    DAT_00e3e9 = 0;
    DAT_00e3ea = 0;
    DAT_00e3eb = 0;
    DAT_00e3ec = 0;
    DAT_00e3ed = 0;
    DAT_00e3ee = 0;
    v_wdm_state = 0xcf;
LAB_0e759a:
    bVar21 = v_wdm_srst_cnt;
    if ((bVar21 != 0) && (bVar21 < 8)) {
      cVar13 = DAT_00e3e3;
      if (cVar13 == -1) {
        uVar17 = v_crc_flags;
        if ((((uVar17 & 0x20) != 0) && (uVar17 = v_crc_flags, (uVar17 & 1) != 0)) &&
           (uVar17 = v_crc_flags, (uVar17 & 0x400) != 0)) {
          DAT_00e3e3 = 0;
          cVar13 = v_wdm_srst_cnt;
          v_wdm_srst_cnt = cVar13 + -1;
          uVar15 = v_wdm_srst_cnt;
          sys_pair8_write(0xe7d7,0xe7db,uVar15);
        }
      }
      else {
        cVar13 = DAT_00e3e3;
        DAT_00e3e3 = cVar13 + '\x01';
      }
    }
    cVar13 = v_wdm_state;
    if (cVar13 == ';') {
      uVar17 = v_mon_wdm_flags;
      v_mon_wdm_flags = uVar17 & 0xfffb;
      DAT_00e3e7 = 0x3b;
      uVar15 = v_wdm_last_fault;
      DAT_00e3e8 = uVar15;
      uVar15 = v_wdm_srst_cnt;
      DAT_00e3e9 = uVar15;
      cVar13 = DAT_00e3e6;
      if (cVar13 != -1) {
        DAT_00e3e6 = cVar13 + '\x01';
      }
      DAT_00e3eb = 0;
      DAT_00e3ec = 0;
      DAT_00e3ed = 0;
      DAT_00e3ee = 0;
    }
LAB_0e76de:
    uVar17 = DAT_00c0b6;
    if (((uVar17 & 0x1e) != 0) || (uVar17 = DAT_00c0b8, (uVar17 & 0x1e) != 0)) {
      sys_wdm_fault_reset(0xb);
    }
    uVar17 = v_mon_wdm_flags;
    if ((uVar17 & 0x20) != 0) {
      sys_wdm_fault_reset(10);
    }
    uVar17 = v_mon_wdm_flags;
    if (((uVar17 & 0x80) != 0) || (uVar17 = v_mon_cpl_bits_b, (uVar17 & 0x4000) == 0)) {
      sys_wdm_fault_reset(9);
    }
    bVar21 = v_wdm_srst_cnt;
    if (bVar21 < 2) {
      uVar17 = v_mon_wdm_flags;
      if ((uVar17 & 1) == 0) {
        uVar17 = v_mon_wdm_flags;
        v_mon_wdm_flags = uVar17 & 0xffef;
      }
    }
    else if (bVar21 < 8) {
      bVar21 = DAT_00e3e4;
      if (bVar21 < 0x33) {
        DAT_00e3e4 = bVar21 + 1;
        uVar17 = v_mon_wdm_flags;
        v_mon_wdm_flags = uVar17 | 0x10;
      }
      else {
        uVar17 = v_mon_wdm_flags;
        if ((uVar17 & 1) == 0) {
          uVar17 = v_mon_wdm_flags;
          v_mon_wdm_flags = uVar17 & 0xffef;
        }
      }
    }
    else {
      uVar17 = v_mon_wdm_flags;
      v_mon_wdm_flags = uVar17 | 8;
    }
    uVar15 = sys_wdm_frame_xor(0xe3e7);
    DAT_00e3ef = uVar15;
    uVar17 = sys_wdm_spi_kick();
    return uVar17;
  default:
    goto LAB_0ec670;
  case 0x4f:
    return in_r4;
  case 0x50:
  case 0x52:
code_r0x0ec544:
    cVar13 = T0._0_1_;
    bVar21 = cVar13 - 0x3f;
    if ((char)bVar21 < '\0') {
      bVar21 = cVar13 + 9;
    }
    if (bVar21 < 0x3d) {
      uVar17 = CCM1;
      CCM1 = uVar17 | 0xf0;
      bVar21 = v_inj_start_tooth + 0x3f;
      if (0x48 < bVar21) {
        bVar21 = v_inj_start_tooth - 9;
      }
      CC5 = (ushort)bVar21;
      uVar17 = CC5IC;
      CC5IC = uVar17 & 0xff7f;
      uVar17 = CCM1;
      CCM1 = uVar17 & 0xff9f | 0xf0;
      cVar13 = T0._0_1_;
      bVar21 = -('?' - cVar13);
      if ((char)bVar21 < '\0') {
        bVar21 = bVar21 + 0x48;
      }
      if (v_inj_start_tooth <= bVar21) {
        uVar17 = CC5IC;
        CC5IC = uVar17 | 0x80;
      }
    }
    else {
      v_inj_cyl_state = 0;
    }
    goto LAB_0ec670;
  case 0x51:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x53:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x54:
    uVar17 = DAT_00fda2;
    if ((uVar17 & 0x2000) != 0) {
      uVar18 = T0;
      bVar21 = (char)uVar18 - 0x27;
      if ((char)bVar21 < '\0') {
        bVar21 = (char)uVar18 + 0x21;
      }
      uVar17 = DAT_00fda2;
      if (((uVar17 & 0x1000) != 0) || (0x17 < bVar21)) {
        uVar17 = DAT_00fda2;
        DAT_00fda2 = uVar17 | 0x1000;
        if (v_inj_start_tooth <= (byte)(bVar21 - 0x18)) {
          uVar17 = CCM1;
          CCM1 = uVar17 | 0xf0;
          uVar17 = CC5IC;
          CC5IC = uVar17 | 0x80;
          goto LAB_0ec670;
        }
      }
    }
  case 0x56:
    uVar17 = v_inj_pulse_req;
    uVar19 = v_inj_pulse_req;
    if (in_r4 != uVar19 && uVar17 <= in_r4) {
      __atomic(2);
      uVar17 = CCM1;
      CCM1 = uVar17 | 0xf0;
      sVar14 = T1;
      uVar17 = CC5IC;
      if ((uVar17 & 0x80) == 0) {
        uVar17 = P2;
        P2 = uVar17 & 0xffdf;
        sVar1 = CC5;
        CC5 = sVar1 - sVar14;
        sVar4 = v_inj_pulse_req;
        uVar17 = CC5;
        sVar1 = uVar17 - (in_r4 - sVar4);
        CC5 = sVar1;
        if (sVar1 == 0 || uVar17 < in_r4 - sVar4) {
          sVar14 = CC5;
          in_r4 = in_r4 - sVar14;
          uVar17 = P2;
          P2 = uVar17 | 0x20;
          uVar17 = CC5IC;
          CC5IC = uVar17 | 0x80;
        }
        else {
          in_r4 = v_inj_pulse_req;
          uVar17 = CC5;
          sVar1 = CC5;
          CC5 = sVar1 + sVar14;
          uVar19 = CCM1;
          CCM1 = uVar19 & 0xff2f | 0xf0;
          if ((uVar17 & 0x8000) == 0) {
            sVar1 = CC5;
            sVar14 = T1;
            if ((sVar1 == sVar14) || (sVar1 - sVar14 < 0)) {
              uVar17 = CCM1;
              CCM1 = uVar17 | 0xf0;
              uVar17 = P2;
              P2 = uVar17 | 0x20;
              uVar17 = CC5IC;
              CC5IC = uVar17 | 0x80;
            }
          }
        }
      }
    }
    goto LAB_0ec670;
  case 0x55:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x57:
  case 0x61:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x59:
    goto code_r0x0e26c6;
  case 0x5a:
    uVar19 = v_inj_pulse_req;
    uVar17 = uVar19 - in_r4;
    if (uVar17 != 0 && in_r4 <= uVar19) {
      uVar19 = DAT_00f8da;
      uVar3 = DAT_00f8da;
      if (uVar17 != uVar3 && uVar19 <= uVar17) {
        v_inj_cyl_state = 8;
        in_r4 = v_inj_pulse_req;
        uVar19 = v_inj_dead_time;
        puVar10 = (undefined1 *)(uVar17 + uVar19);
        if (CARRY2(uVar17,uVar19)) {
          puVar10 = (undefined1 *)0xffff;
        }
        __atomic(2);
        uVar17 = P2;
        P2 = uVar17 & 0xffdf;
        uVar18 = T1;
        CC5 = uVar18;
        sVar14 = CC5;
        CC5 = puVar10 + sVar14;
        uVar17 = CCM1;
        CCM1 = uVar17 & 0xff2f | 0xf0;
        if (((ushort)puVar10 & 0x8000) == 0) {
          sVar14 = T1;
          sVar1 = CC5;
          if ((sVar14 - sVar1 & 0x8000U) == 0) {
            uVar17 = CCM1;
            CCM1 = uVar17 | 0xf0;
            uVar17 = P2;
            P2 = uVar17 | 0x20;
            uVar17 = CC5IC;
            CC5IC = uVar17 | 0x80;
          }
        }
      }
    }
    goto LAB_0ec670;
  case 0x5f:
    goto code_r0x0e1cc6;
  case 0x60:
    uVar18 = DAT_00fda2;
    uVar6 = DAT_00fda2;
    if ((bool)(((byte)((ushort)uVar18 >> 8) & 0x20 & (byte)((ushort)uVar6 >> 8) & 0x20) >> 5)) {
      uVar18 = T0;
      bVar21 = (char)uVar18 - 0x27;
      if ((char)bVar21 < '\0') {
        bVar21 = (char)uVar18 + 0x21;
      }
      if (0x18 < bVar21) {
        uVar17 = DAT_00fda2;
        DAT_00fda2 = uVar17 & 0xdfff;
        v_inj_cyl_state = 2;
        goto code_r0x0ec544;
      }
    }
LAB_0ec670:
    bVar21 = v_inj_cut_mask;
    if ((bVar21 & 2) == 0) {
                    /* WARNING: Could not recover jumptable at 0x0ec682. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      uVar17 = (*(code *)((uint3)*(ushort *)((uint3)DAT_00f558 + 0x90ba8) | 0xe0000))();
      return uVar17;
    }
    goto LAB_0ec7d6;
  case 0x67:
  case 0x7b:
    goto code_r0x0ed6c6;
  case 0x68:
  case 0x72:
  case 0x76:
  case 0x78:
  case 0x7c:
  case 0x7e:
  case 0x80:
    goto LAB_0ec7d6;
  case 0x69:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x6a:
  case 0x6c:
code_r0x0ec6ac:
    cVar13 = T0._0_1_;
    bVar21 = cVar13 - 9;
    if ((char)bVar21 < '\0') {
      bVar21 = cVar13 + 0x3f;
    }
    if (bVar21 < 0x3d) {
      uVar17 = CCM1;
      CCM1 = uVar17 & 0xf0ff;
      bVar21 = v_inj_start_tooth;
      goto code_r0x0ec6ca;
    }
    DAT_00f558 = 0;
    goto LAB_0ec7d6;
  case 0x6b:
    uVar19 = DAT_00f968;
    in_r4 = (ushort)v_cam_in_tooth * 0x10 +
            (short)(CONCAT22(uVar17 >> 0xc,in_r4 << 4) / (uint)uVar19);
    v_cam_in_angle = in_r4;
  case 0xff:
    uVar17 = v_crk_sync_flags;
    v_crk_sync_flags = uVar17 | 0x2000;
    return in_r4;
  case 0x6d:
    goto code_r0x0e04c6;
  case 0x6e:
    uVar17 = DAT_00fda2;
    if ((uVar17 & 0x8000) != 0) {
      uVar18 = T0;
      bVar21 = (char)uVar18 - 0x39;
      if ((char)bVar21 < '\0') {
        bVar21 = (char)uVar18 + 0xf;
      }
      uVar17 = DAT_00fda2;
      if (((uVar17 & 0x4000) != 0) || (0x17 < bVar21)) {
        uVar17 = DAT_00fda2;
        DAT_00fda2 = uVar17 | 0x4000;
        if (v_inj_start_tooth <= (byte)(bVar21 - 0x18)) {
          uVar17 = CCM1;
          CCM1 = uVar17 & 0xf0ff;
          uVar17 = CC6IC;
          CC6IC = uVar17 | 0x80;
          goto LAB_0ec7d6;
        }
      }
    }
  case 0x70:
    uVar17 = v_inj_pulse_req;
    uVar19 = v_inj_pulse_req;
    if (in_r5 != uVar19 && uVar17 <= in_r5) {
      __atomic(2);
      uVar17 = CCM1;
      CCM1 = uVar17 & 0xf0ff;
      sVar14 = T1;
      uVar17 = CC6IC;
      if ((uVar17 & 0x80) == 0) {
        uVar17 = P2;
        P2 = uVar17 & 0xffbf;
        sVar1 = CC6;
        CC6 = sVar1 - sVar14;
        sVar4 = v_inj_pulse_req;
        uVar17 = CC6;
        sVar1 = uVar17 - (in_r5 - sVar4);
        CC6 = sVar1;
        if (sVar1 == 0 || uVar17 < in_r5 - sVar4) {
          uVar17 = P2;
          P2 = uVar17 | 0x40;
          uVar17 = CC6IC;
          CC6IC = uVar17 | 0x80;
        }
        else {
          uVar17 = CC6;
          sVar1 = CC6;
          CC6 = sVar1 + sVar14;
          uVar19 = CCM1;
          CCM1 = uVar19 & 0xf0ff | 0xd00;
          if ((uVar17 & 0x8000) == 0) {
            sVar1 = CC6;
            sVar14 = T1;
            if ((sVar1 == sVar14) || (sVar1 - sVar14 < 0)) {
              uVar17 = CCM1;
              CCM1 = uVar17 & 0xf0ff;
              uVar17 = P2;
              P2 = uVar17 | 0x40;
              uVar17 = CC6IC;
              CC6IC = uVar17 | 0x80;
            }
          }
        }
      }
    }
    goto LAB_0ec7d6;
  case 0x6f:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x71:
  case 0x75:
  case 0x77:
  case 0x7d:
  case 0x7f:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x73:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x74:
    uVar19 = v_inj_pulse_req;
    uVar17 = uVar19 - in_r5;
    if (uVar17 != 0 && in_r5 <= uVar19) {
      uVar19 = DAT_00f8da;
      uVar3 = DAT_00f8da;
      if (uVar17 != uVar3 && uVar19 <= uVar17) {
        DAT_00f558 = 8;
        uVar19 = v_inj_dead_time;
        puVar10 = (undefined1 *)(uVar17 + uVar19);
        if (CARRY2(uVar17,uVar19)) {
          puVar10 = (undefined1 *)0xffff;
        }
        __atomic(2);
        uVar17 = P2;
        P2 = uVar17 & 0xffbf;
        uVar18 = T1;
        CC6 = uVar18;
        sVar14 = CC6;
        CC6 = puVar10 + sVar14;
        uVar17 = CCM1;
        CCM1 = uVar17 & 0xf0ff | 0xd00;
        if (((ushort)puVar10 & 0x8000) == 0) {
          sVar14 = T1;
          sVar1 = CC6;
          if ((sVar14 - sVar1 & 0x8000U) == 0) {
            uVar17 = CCM1;
            CCM1 = uVar17 & 0xf0ff;
            uVar17 = P2;
            P2 = uVar17 | 0x40;
            uVar17 = CC6IC;
            CC6IC = uVar17 | 0x80;
          }
        }
      }
    }
    goto LAB_0ec7d6;
  case 0x79:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x7a:
    uVar18 = DAT_00fda2;
    uVar6 = DAT_00fda2;
    if ((bool)((byte)((byte)((ushort)uVar18 >> 8) & (byte)((ushort)uVar6 >> 8)) >> 7)) {
      uVar18 = T0;
      bVar21 = (char)uVar18 - 0x39;
      if ((char)bVar21 < '\0') {
        bVar21 = (char)uVar18 + 0xf;
      }
      if (0x18 < bVar21) {
        uVar17 = DAT_00fda2;
        DAT_00fda2 = uVar17 & 0x7fff;
        DAT_00f558 = 2;
        goto code_r0x0ec6ac;
      }
    }
    goto LAB_0ec7d6;
  case 0x81:
  case 0x95:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x82:
  case 0x8c:
  case 0x90:
  case 0x92:
  case 0x96:
  case 0x98:
  case 0x9a:
    goto LAB_0ec93a;
  case 0x83:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x84:
  case 0x86:
code_r0x0ec810:
    cVar13 = T0._0_1_;
    bVar21 = cVar13 - 0x1b;
    if ((char)bVar21 < '\0') {
      bVar21 = cVar13 + 0x2d;
    }
    if (bVar21 < 0x3d) {
      uVar17 = CCM0;
      CCM0 = uVar17 | 0xf0;
      bVar21 = v_inj_start_tooth + 0x1b;
      if (0x48 < bVar21) {
        bVar21 = v_inj_start_tooth - 0x2d;
      }
      CC1 = (ushort)bVar21;
      uVar17 = CC1IC;
      CC1IC = uVar17 & 0xff7f;
      uVar17 = CCM0;
      CCM0 = uVar17 & 0xff9f | 0xf0;
      cVar13 = T0._0_1_;
      bVar21 = -('\x1b' - cVar13);
      if ((char)bVar21 < '\0') {
        bVar21 = bVar21 + 0x48;
      }
      if (v_inj_start_tooth <= bVar21) {
        uVar17 = CC1IC;
        CC1IC = uVar17 | 0x80;
      }
    }
    else {
      DAT_00f559 = 0;
    }
    goto LAB_0ec93a;
  case 0x85:
    goto code_r0x0e10c8;
  case 0x87:
    DAT_00f518 = 0x90;
    DAT_00f519 = bVar16 & 0xf | 0x20;
    DAT_00f51a = (byte)((param_1 & 0xf0) >> 4) | 0x30;
    bVar21 = (byte)(param_1 >> 8);
    DAT_00f51b = bVar21 & 0xf | 0x40;
    DAT_00f51c = bVar21 >> 4 | 0x50;
    uVar17 = v_mon_wdm_flags;
    if ((char)((uVar17 & 4) >> 2) == '\x01') {
      DAT_00f51d = DAT_00f508 >> 4 | 0xa0;
      uVar17 = (ushort)DAT_00f51d;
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
      uVar17 = 0xb;
      DAT_00f525 = 0xb;
    }
    else if (DAT_00f509 < 0xd) {
      uVar17 = 0xb0;
      DAT_00f51d = 0xb0;
      DAT_00f525 = 6;
    }
    else {
      DAT_00f509 = 0;
      DAT_00f51d = DAT_00f508 & 0xf | 0x10;
      DAT_00f51e = DAT_00f508 >> 4 | 0xa0;
      uVar17 = (ushort)DAT_00f51e;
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
    return uVar17;
  case 0x88:
    uVar17 = DAT_00fda4;
    if ((uVar17 & 2) != 0) {
      uVar18 = T0;
      bVar21 = (char)uVar18 - 3;
      if ((char)bVar21 < '\0') {
        bVar21 = (char)uVar18 + 0x45;
      }
      uVar17 = DAT_00fda4;
      if (((uVar17 & 1) != 0) || (0x17 < bVar21)) {
        uVar17 = DAT_00fda4;
        DAT_00fda4 = uVar17 | 1;
        if (v_inj_start_tooth <= (byte)(bVar21 - 0x18)) {
          uVar17 = CCM0;
          CCM0 = uVar17 | 0xf0;
          uVar17 = CC1IC;
          CC1IC = uVar17 | 0x80;
          goto LAB_0ec93a;
        }
      }
    }
  case 0x8a:
    uVar17 = v_inj_pulse_req;
    uVar19 = v_inj_pulse_req;
    if (unaff_r6 != uVar19 && uVar17 <= unaff_r6) {
      __atomic(2);
      uVar17 = CCM0;
      CCM0 = uVar17 | 0xf0;
      sVar14 = T1;
      uVar17 = CC1IC;
      if ((uVar17 & 0x80) == 0) {
        uVar17 = P2;
        P2 = uVar17 & 0xfffd;
        sVar1 = CC1;
        CC1 = sVar1 - sVar14;
        sVar4 = v_inj_pulse_req;
        uVar17 = CC1;
        sVar1 = uVar17 - (unaff_r6 - sVar4);
        CC1 = sVar1;
        if (sVar1 == 0 || uVar17 < unaff_r6 - sVar4) {
          uVar17 = P2;
          P2 = uVar17 | 2;
          uVar17 = CC1IC;
          CC1IC = uVar17 | 0x80;
        }
        else {
          uVar17 = CC1;
          sVar1 = CC1;
          CC1 = sVar1 + sVar14;
          uVar19 = CCM0;
          CCM0 = uVar19 & 0xff2f | 0xf0;
          if ((uVar17 & 0x8000) == 0) {
            sVar1 = CC1;
            sVar14 = T1;
            if ((sVar1 == sVar14) || (sVar1 - sVar14 < 0)) {
              uVar17 = CCM0;
              CCM0 = uVar17 | 0xf0;
              uVar17 = P2;
              P2 = uVar17 | 2;
              uVar17 = CC1IC;
              CC1IC = uVar17 | 0x80;
            }
          }
        }
      }
    }
    goto LAB_0ec93a;
  case 0x89:
    while ((in_r4 - unaff_r9 < 0x2ee && (uVar17 = v_ssc_job_flags, (uVar17 & 0x2000) != 0))) {
      in_r4 = T1;
    }
    uVar17 = PSW;
    PSW = uVar17 & 0xf7ff;
    sys_rst_fallback_clear();
    uVar17 = v_ram_blk_csum;
    v_ram_blk_csum = ~uVar17;
    return ~uVar17;
  case 0x8b:
  case 0x8f:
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
  case 0x8d:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x8e:
    uVar19 = v_inj_pulse_req;
    uVar17 = uVar19 - unaff_r6;
    if (uVar17 != 0 && unaff_r6 <= uVar19) {
      uVar19 = DAT_00f8da;
      uVar3 = DAT_00f8da;
      if (uVar17 != uVar3 && uVar19 <= uVar17) {
        DAT_00f559 = 8;
        uVar19 = v_inj_dead_time;
        puVar10 = (undefined1 *)(uVar17 + uVar19);
        if (CARRY2(uVar17,uVar19)) {
          puVar10 = (undefined1 *)0xffff;
        }
        __atomic(2);
        uVar17 = P2;
        P2 = uVar17 & 0xfffd;
        uVar18 = T1;
        CC1 = uVar18;
        sVar14 = CC1;
        CC1 = puVar10 + sVar14;
        uVar17 = CCM0;
        CCM0 = uVar17 & 0xff2f | 0xf0;
        if (((ushort)puVar10 & 0x8000) == 0) {
          sVar14 = T1;
          sVar1 = CC1;
          if ((sVar14 - sVar1 & 0x8000U) == 0) {
            uVar17 = CCM0;
            CCM0 = uVar17 | 0xf0;
            uVar17 = P2;
            P2 = uVar17 | 2;
            uVar17 = CC1IC;
            CC1IC = uVar17 | 0x80;
          }
        }
      }
    }
    goto LAB_0ec93a;
  case 0x91:
  case 0x97:
  case 0x99:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x93:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x94:
    uVar17 = DAT_00fda4;
    uVar19 = DAT_00fda4;
    if ((bool)((byte)((uVar17 & 2) >> 1) & (byte)((uVar19 & 2) >> 1))) {
      uVar18 = T0;
      bVar21 = (char)uVar18 - 3;
      if ((char)bVar21 < '\0') {
        bVar21 = (char)uVar18 + 0x45;
      }
      if (0x18 < bVar21) {
        uVar17 = DAT_00fda4;
        DAT_00fda4 = uVar17 & 0xfffd;
        DAT_00f559 = 2;
        goto code_r0x0ec810;
      }
    }
    goto LAB_0ec93a;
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
    goto LAB_0ecaa4;
  case 0x9d:
    DAT_00e3c8 = uVar15;
    v_mon_flow_aux6 = 3;
    v_mon_flow_aux7 = 3;
    bVar21 = DAT_00e3ce;
    DAT_00e3cf = ~bVar21;
    uVar17 = sys_l2_romtest_init();
    return uVar17;
  case 0x9e:
  case 0xa0:
    goto code_r0x0ec978;
  case 0x9f:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xa1:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xa2:
    uVar17 = DAT_00fda4;
    if ((uVar17 & 8) != 0) {
      uVar18 = T0;
      bVar21 = (char)uVar18 - 0x15;
      if ((char)bVar21 < '\0') {
        bVar21 = (char)uVar18 + 0x33;
      }
      uVar17 = DAT_00fda4;
      if (((uVar17 & 4) != 0) || (0x17 < bVar21)) {
        uVar17 = DAT_00fda4;
        DAT_00fda4 = uVar17 | 4;
        if (v_inj_start_tooth <= (byte)(bVar21 - 0x18)) {
          uVar17 = CCM1;
          CCM1 = uVar17 | 0xf;
          uVar17 = CC4IC;
          CC4IC = uVar17 | 0x80;
          return in_r4;
        }
      }
    }
  case 0xa4:
    puVar10 = (undefined1 *)v_inj_pulse_req;
    puVar11 = (undefined1 *)v_inj_pulse_req;
    if (unaff_r7 == puVar11 || unaff_r7 < puVar10) {
      return in_r4;
    }
    __atomic(2);
    uVar17 = CCM1;
    CCM1 = uVar17 | 0xf;
    sVar14 = T1;
    uVar17 = CC4IC;
    if ((uVar17 & 0x80) != 0) {
      return in_r4;
    }
    uVar17 = P2;
    P2 = uVar17 & 0xffef;
    sVar1 = CC4;
    CC4 = sVar1 - sVar14;
    sVar4 = v_inj_pulse_req;
    uVar17 = CC4;
    sVar1 = uVar17 - ((short)unaff_r7 - sVar4);
    CC4 = sVar1;
    if (sVar1 == 0 || uVar17 < (ushort)((short)unaff_r7 - sVar4)) {
      uVar18 = CC4;
      uVar17 = P2;
      P2 = uVar17 | 0x10;
      uVar17 = CC4IC;
      CC4IC = uVar17 | 0x80;
      return in_r4;
    }
    uVar17 = CC4;
    sVar1 = CC4;
    CC4 = sVar1 + sVar14;
    uVar19 = CCM1;
    CCM1 = uVar19 & 0xfff2 | 0xf;
    if ((uVar17 & 0x8000) == 0) {
      sVar1 = CC4;
      sVar14 = T1;
      if ((sVar1 != sVar14) && (-1 < sVar1 - sVar14)) {
        return in_r4;
      }
      uVar17 = CCM1;
      CCM1 = uVar17 | 0xf;
      uVar17 = P2;
      P2 = uVar17 | 0x10;
      uVar17 = CC4IC;
      CC4IC = uVar17 | 0x80;
      return in_r4;
    }
    return in_r4;
  case 0xa3:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xa5:
  case 0xa9:
  case 0xab:
  case 0xb1:
  case 0xb3:
    uVar17 = v_crk_t5_ovf;
    uVar19 = CAPREL;
    if (((uVar19 & 0x8000) != 0) && (uVar3 = T5, (uVar3 & 0x8000) == 0)) {
      do {
        uVar17 = T5IC;
      } while ((uVar17 & 0x80) != 0);
      sVar14 = v_crk_t5_ovf;
      uVar17 = sVar14 - 1;
    }
    uVar3 = Ram00f99c;
    sVar14 = uVar19 - uVar3;
    Ram00f99c = uVar19;
    sVar1 = Ram00f99e;
    Ram00f99e = uVar17;
    if (uVar17 - sVar1 != (ushort)(uVar19 < uVar3)) {
      sVar14 = -1;
      uVar19 = DAT_00fda8;
      DAT_00fda8 = uVar19 | 0x200;
      uVar19 = DAT_00fda8;
      DAT_00fda8 = uVar19 | 0x400;
    }
    Ram00f9ba = sVar14;
    uVar18 = Ram00f9ba;
    DAT_00f9b4 = uVar18;
    uVar18 = DAT_00fda8;
    uVar19 = DAT_00fda8;
    uVar3 = DAT_00fda8;
    DAT_00fda8 = uVar3 & 0xffbf | ((uVar19 & 0x200) >> 9) << 6;
    uVar19 = DAT_00fda8;
    DAT_00fda8 = uVar19 & 0xfdff;
    uVar18 = DAT_00fda8;
    uVar19 = DAT_00fda8;
    uVar3 = DAT_00fda8;
    DAT_00fda8 = uVar3 & 0xff7f | ((uVar19 & 0x400) >> 10) << 7;
    uVar19 = DAT_00fda8;
    DAT_00fda8 = uVar19 & 0xfbff;
    uVar3 = v_sched_evt_ovf;
    uVar19 = v_os_event_pend;
    uVar5 = v_sched_evt_ovf;
    v_sched_evt_ovf = uVar5 & 0xff7f | uVar3 & 0x80 | uVar19 & 0x80;
    uVar18 = v_os_event_pend;
    uVar3 = v_sched_evt_en;
    uVar19 = v_os_event_pend;
    v_os_event_pend = uVar19 & 0xff7f | uVar3 & 0x80;
    return uVar17;
  case 0xa7:
    unaff_r6 = 0;
    bVar21 = 0;
    sVar14 = DAT_00f9ce;
    if (sVar14 == 0) {
      if (*(char *)((uint3)(unaff_r8 & 0x3fff) + 0xf0000) == '\x18') {
        DAT_00f9d4 = 0xf575;
        uVar17 = DAT_00f9d4;
        sVar14 = DAT_00f9d4;
        DAT_00f9d4 = sVar14 + 1;
        *(undefined1 *)((uint3)(uVar17 & 0x3fff) + 0xf0000) = 0;
        DAT_00f9ce = 0x20;
      }
      else {
        DAT_00f574 = DAT_00f574 + '\x01';
      }
      goto LAB_0e5d4e;
    }
    if (sVar14 == 0x20) {
      cVar13 = *(char *)((uint3)(unaff_r8 & 0x3fff) + 0xf0000);
      if (cVar13 == '\x19') {
        DAT_00f9ce = 0;
      }
      else if (cVar13 == '\x16') {
        if (*(char *)((uint3)(unaff_r8 + 2 & 0x3fff) + 0xf0000) == '\0') {
          DAT_00f9ce = 0x30;
        }
        else {
          DAT_00f574 = DAT_00f574 + '\x01';
        }
      }
      else if (cVar13 == '\x17') {
        DAT_00f9d4 = 0xf575;
        DAT_00f9d6 = unaff_r8 + 2;
        uVar19 = DAT_00f9d6;
        sVar14 = DAT_00f9d6;
        DAT_00f9d6 = sVar14 + 1;
        uVar17 = DAT_00f9d4;
        sVar14 = DAT_00f9d4;
        DAT_00f9d4 = sVar14 + 1;
        *(undefined1 *)((uint3)(uVar17 & 0x3fff) + 0xf0000) =
             *(undefined1 *)((uint3)(uVar19 & 0x3fff) + 0xf0000);
      }
      else if (cVar13 == '\"') {
        cVar13 = *(char *)((uint3)(unaff_r8 + 2 & 0x3fff) + 0xf0000);
        if (cVar13 == '\x03') {
          can_nm_busoff_cb(3);
          DAT_00f9d0 = 0x32;
          can_drv_process(0xf9d0);
        }
        else if (cVar13 == '\0') {
          can_nm_busoff_cb(0);
        }
        else if (cVar13 == '\x02') {
          can_nm_busoff_cb(2);
        }
        else if (cVar13 == '\x01') {
          can_nm_busoff_cb(1);
        }
        else {
          DAT_00f574 = DAT_00f574 + '\x01';
        }
      }
      else if (cVar13 == '0') {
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
    if (sVar14 != 0x30) {
      DAT_00f574 = DAT_00f574 + '\x01';
      goto LAB_0e5d4e;
    }
    cVar13 = *(char *)((uint3)(unaff_r8 & 0x3fff) + 0xf0000);
    if (cVar13 == '\x19') {
      DAT_00f9ce = 0;
      goto LAB_0e5d4e;
    }
    if (cVar13 == '\x16') {
      if (*(char *)((uint3)(unaff_r8 + 2 & 0x3fff) + 0xf0000) == '\0') {
        DAT_00f9ce = 0x20;
      }
      else {
        DAT_00f574 = DAT_00f574 + '\x01';
      }
      goto LAB_0e5d4e;
    }
    if (cVar13 == '\x17') {
      DAT_00f9d4 = 0xf575;
      DAT_00f9d6 = unaff_r8 + 2;
      uVar19 = DAT_00f9d6;
      sVar14 = DAT_00f9d6;
      DAT_00f9d6 = sVar14 + 1;
      uVar17 = DAT_00f9d4;
      sVar14 = DAT_00f9d4;
      DAT_00f9d4 = sVar14 + 1;
      *(undefined1 *)((uint3)(uVar17 & 0x3fff) + 0xf0000) =
           *(undefined1 *)((uint3)(uVar19 & 0x3fff) + 0xf0000);
      goto LAB_0e5d4e;
    }
    if (cVar13 != '\"') {
      if (cVar13 == '0') {
        if (((ushort)*(byte *)((uint3)(*(byte *)((uint3)(unaff_r8 + 3 & 0x3fff) + 0xf0000) >> 3) +
                              0xf575) &
            1 << (*(byte *)((uint3)(unaff_r8 + 3 & 0x3fff) + 0xf0000) & 7)) != 0) {
          can_nm_rx_ok_cb(*(undefined1 *)((uint3)(unaff_r8 + 2 & 0x3fff) + 0xf0000));
        }
      }
      else if (cVar13 == '/') {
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
    cVar13 = *(char *)((uint3)(unaff_r8 + 2 & 0x3fff) + 0xf0000);
    if (cVar13 != '\x03') {
      if (cVar13 == '\0') {
        can_nm_busoff_cb(0);
      }
      else if (cVar13 == '\x02') {
        can_nm_busoff_cb(2);
      }
      else if (cVar13 == '\x01') {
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
    bVar21 = (byte)unaff_r6;
    DAT_00f9d0 = (char)in_r4;
    can_drv_process(0xf9d0);
    DAT_00f802 = 10;
LAB_0e5d4e:
    return (ushort)bVar21;
  case 0xa8:
    puVar10 = (undefined1 *)v_inj_pulse_req;
    uVar17 = (short)puVar10 - (short)unaff_r7;
    if (uVar17 == 0 || puVar10 < unaff_r7) {
      return in_r4;
    }
    uVar19 = DAT_00f8da;
    uVar3 = DAT_00f8da;
    if (uVar17 != uVar3 && uVar19 <= uVar17) {
      uVar19 = v_inj_dead_time;
      puVar10 = (undefined1 *)(uVar17 + uVar19);
      if (CARRY2(uVar17,uVar19)) {
        puVar10 = (undefined1 *)0xffff;
      }
      __atomic(2);
      uVar17 = P2;
      P2 = uVar17 & 0xffef;
      uVar18 = T1;
      CC4 = uVar18;
      sVar14 = CC4;
      CC4 = puVar10 + sVar14;
      uVar17 = CCM1;
      CCM1 = uVar17 & 0xfff2 | 0xf;
      if (((ushort)puVar10 & 0x8000) == 0) {
        sVar14 = T1;
        sVar1 = CC4;
        if ((sVar14 - sVar1 & 0x8000U) == 0) {
          uVar17 = CCM1;
          CCM1 = uVar17 | 0xf;
          uVar17 = P2;
          P2 = uVar17 | 0x10;
          uVar17 = CC4IC;
          CC4IC = uVar17 | 0x80;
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
  case 0xad:
    uVar17 = (short)&stack0xfffe << (short)&stack0xfffe |
             (ushort)&stack0xfffe >> 0x10 - (short)&stack0xfffe;
    can_memcpy_thunk(*(undefined1 *)((uint3)(in_r4 + 4 & 0x3fff) + 0xf0000));
    if ((*(char *)(uVar17 + 2) == '\0') &&
       (*(char *)((uint3)(*(short *)(uVar17 + 0xc) + 2U & 0x3fff) + 0xf0000) != '\0')) {
      uVar19 = v_sched_evt_ovf;
      uVar17 = v_os_event_pend;
      uVar3 = v_sched_evt_ovf;
      v_sched_evt_ovf = uVar3 & 0xfffb | uVar19 & 4 | uVar17 & 4;
      uVar18 = v_os_event_pend;
      uVar19 = v_sched_evt_en;
      uVar17 = v_os_event_pend;
      v_os_event_pend = uVar17 & 0xfffb | uVar19 & 4;
    }
    return (ushort)unaff_r7 & 0xff;
  case 0xae:
    uVar17 = DAT_00fda4;
    uVar19 = DAT_00fda4;
    if (!(bool)((byte)((uVar17 & 8) >> 3) & (byte)((uVar19 & 8) >> 3))) {
      return in_r4;
    }
    uVar18 = T0;
    bVar21 = (char)uVar18 - 0x15;
    if ((char)bVar21 < '\0') {
      bVar21 = (char)uVar18 + 0x33;
    }
    if (bVar21 < 0x19) {
      return in_r4;
    }
    uVar17 = DAT_00fda4;
    DAT_00fda4 = uVar17 & 0xfff7;
    DAT_00f55a = 2;
code_r0x0ec978:
    cVar13 = T0._0_1_;
    bVar21 = cVar13 - 0x2d;
    if ((char)bVar21 < '\0') {
      bVar21 = cVar13 + 0x1b;
    }
    if (0x3c < bVar21) {
      DAT_00f55a = 0;
      return in_r4;
    }
    uVar17 = CCM1;
    CCM1 = uVar17 | 0xf;
    bVar21 = v_inj_start_tooth + 0x2d;
    if (0x48 < bVar21) {
      bVar21 = v_inj_start_tooth - 0x1b;
    }
    CC4 = (ushort)bVar21;
    uVar17 = CC4IC;
    CC4IC = uVar17 & 0xff7f;
    uVar17 = CCM1;
    CCM1 = uVar17 & 0xfff9 | 0xf;
    cVar13 = T0._0_1_;
    bVar21 = -('-' - cVar13);
    if ((char)bVar21 < '\0') {
      bVar21 = bVar21 + 0x48;
    }
    if (v_inj_start_tooth <= bVar21) {
      uVar17 = CC4IC;
      CC4IC = uVar17 | 0x80;
      return in_r4;
    }
    return in_r4;
  case 0xb5:
code_r0x0ec6ca:
    bVar9 = bVar21 + 9;
    if (0x48 < bVar9) {
      bVar9 = bVar21 - 0x3f;
    }
    CC6 = (ushort)bVar9;
    uVar17 = CC6IC;
    CC6IC = uVar17 & 0xff7f;
    uVar17 = CCM1;
    CCM1 = uVar17 & 0xf0ff | 0x600;
    cVar13 = T0._0_1_;
    bVar21 = -('\t' - cVar13);
    if ((char)bVar21 < '\0') {
      bVar21 = bVar21 + 0x48;
    }
    if (v_inj_start_tooth <= bVar21) {
      uVar17 = CC6IC;
      CC6IC = uVar17 | 0x80;
    }
LAB_0ec7d6:
    bVar21 = v_inj_cut_mask;
    if ((bVar21 & 4) == 0) {
                    /* WARNING: Could not recover jumptable at 0x0ec7e8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      uVar17 = (*(code *)((uint3)*(ushort *)((uint3)DAT_00f559 + 0x90bc2) | 0xe0000))();
      return uVar17;
    }
LAB_0ec93a:
    bVar21 = v_inj_cut_mask;
    if ((bVar21 & 8) == 0) {
                    /* WARNING: Could not recover jumptable at 0x0ec94e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      uVar17 = (*(code *)((uint3)*(ushort *)((uint3)DAT_00f55a + 0x90bdc) | 0xe0000))();
      return uVar17;
    }
LAB_0ecaa4:
    return in_r4;
  case 0xb6:
    sVar1 = CC15;
    sVar14 = v_crk_prev_stamp;
    puVar10 = (undefined1 *)(sVar1 - sVar14);
    sVar14 = CC15;
    if ((sVar1 == sVar14) && ((undefined1 *)0x4b < puVar10)) {
      v_crk_tooth_per_sh = puVar10;
    }
    else {
      puVar10 = (undefined1 *)v_crk_tooth_per_sh;
    }
    uVar17 = v_ign_dwell_active;
    if (0x493e < uVar17) {
      uVar17 = 0x493e;
    }
    uVar17 = (ushort)(CONCAT22(uVar17 >> 8,uVar17 << 8) / ZEXT24(puVar10));
    uVar19 = PSW;
    if (((uVar19 & 4) != 0) || (0x11ff < uVar17)) {
      uVar17 = 0x1200;
    }
    bVar21 = (byte)((in_r4 + 0x1400) - uVar17 >> 8);
    if (in_r4 + 0x1400 < uVar17) {
      bVar21 = 0;
    }
    sVar14 = CC12;
    puVar10 = (undefined1 *)(sVar14 - in_r5);
    if ((short)puVar10 < 0) {
      puVar10 = puVar10 + 0x48;
    }
    bVar9 = bVar21 - (byte)puVar10;
    if (bVar9 != 0 && (byte)puVar10 <= bVar21) {
      sVar14 = CC12;
      sVar1 = CC12;
      if (bVar9 < 10) {
        uVar17 = v_crk_sync_flags;
        if ((uVar17 & 0x8000) == 0) {
          uVar19 = (ushort)bVar9;
          uVar17 = sVar1 + uVar19;
          v_ign_coil14_state = 2;
        }
        else {
          uVar19 = 1;
          uVar17 = sVar1 + 1;
          v_ign_coil14_state = 0x10;
        }
      }
      else {
        v_ign_coil14_state = 0;
        uVar19 = 10;
        uVar17 = sVar1 + 10;
      }
      if (0x48 < uVar17) {
        uVar17 = uVar17 - 0x48;
      }
      CC12 = uVar17;
      uVar17 = CCM3;
      CCM3 = uVar17 & 0xfff9 | 0xf;
      sVar1 = T0;
      uVar17 = -(sVar14 - sVar1);
      if ((short)uVar17 < 0) {
        uVar17 = uVar17 + 0x48;
      }
      if (uVar19 <= uVar17) {
        uVar17 = CC12IC;
        CC12IC = uVar17 | 0x80;
        return in_r4;
      }
      return in_r4;
    }
    goto code_r0x0ed63a;
  case 0xb7:
    goto code_r0x0e3ad4;
  case 0xb8:
    goto code_r0x0ed63a;
  case 0xb9:
    goto code_r0x0e10d6;
  case 0xba:
    goto code_r0x0ed710;
  case 0xbb:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xbc:
    do {
      uVar18 = T0;
      CC12 = uVar18;
      sVar4 = CC15;
      sVar1 = CC12;
      sVar14 = T0;
    } while (sVar1 != sVar14);
    sVar14 = CC12;
    puVar10 = (undefined1 *)(sVar14 - in_r5);
    if ((short)puVar10 < 0) {
      puVar10 = puVar10 + 0x48;
    }
    if ((byte)puVar10 <= (byte)(cVar20 + 0x15U)) {
      sVar1 = CC15;
      sVar14 = v_crk_prev_stamp;
      uVar17 = sVar1 - sVar14;
      sVar14 = CC15;
      if ((sVar1 == sVar14) && (0x4b < uVar17)) {
        v_crk_tooth_per_sh = uVar17;
      }
      else {
        uVar17 = v_crk_tooth_per_sh;
      }
      if ((ushort)((uint)CONCAT11((cVar20 + 0x15U) - (byte)puVar10,uVar15) * (uint)uVar17 >> 0x10) <
          0x100) {
        uVar7 = DAT_00fe0f;
        uVar15 = MDH;
        sVar14 = CONCAT11(uVar15,uVar7);
      }
      else {
        sVar14 = -1;
      }
      CC12 = sVar14 + sVar4;
      uVar17 = DAT_00fda0;
      if ((uVar17 & 8) == 0) {
        uVar17 = CCM3;
        CCM3 = uVar17 & 0xfff2 | 0xf;
      }
      else {
        uVar17 = CCM3;
        CCM3 = uVar17 & 0xfff1 | 0xf;
      }
      sVar1 = CC12;
      sVar14 = T1;
      if ((sVar1 != sVar14) && (-1 < sVar1 - sVar14)) {
        v_ign_coil14_state = 8;
        return in_r4;
      }
    }
    uVar17 = CCM3;
    CCM3 = uVar17 | 0xf;
    uVar17 = DAT_00fda0;
    if ((uVar17 & 8) == 0) {
      __atomic(2);
      uVar18 = T1;
      CC12 = uVar18;
      uVar17 = P2;
      P2 = uVar17 & 0xefff;
    }
    else {
      uVar18 = T1;
      CC12 = uVar18;
    }
    uVar17 = CC12IC;
    CC12IC = uVar17 & 0xff7f;
  case 0xbe:
    uVar17 = P2;
    P2 = uVar17 & 0xefff;
    uVar17 = DAT_00fda0;
    if ((uVar17 & 4) != 0) {
      uVar18 = CC12;
      DAT_00f8aa = uVar18;
      uVar17 = DAT_00fda0;
      DAT_00fda0 = uVar17 & 0xfffb;
      uVar19 = (ushort)v_ign_queue_head;
      sVar14 = *(short *)(&DAT_00f8a4 + uVar19);
      uVar17 = uVar19;
      while (sVar14 != 0) {
        uVar17 = uVar17 + 2 & 3;
        uVar18 = *(undefined2 *)(&v_ign_queue_time + uVar17);
        *(undefined2 *)(&v_ign_queue_time + uVar17) = *(undefined2 *)(&v_ign_queue_time + uVar19);
        *(undefined2 *)(&v_ign_queue_time + uVar19) = uVar18;
        sVar14 = *(short *)(&DAT_00f8a4 + uVar17);
        *(undefined2 *)(&DAT_00f8a4 + uVar17) = *(undefined2 *)(&DAT_00f8a4 + uVar19);
        *(short *)(&DAT_00f8a4 + uVar19) = sVar14;
      }
      uVar18 = T1;
      *(undefined2 *)(&v_ign_queue_time + uVar19) = uVar18;
      uVar17 = CC8IC;
      CC8IC = uVar17 | 0x80;
    }
    uVar17 = DAT_00fda0;
    if (((uVar17 & 8) == 0) && (uVar17 = DAT_00fd9e, (uVar17 & 0x40) != 0)) {
      unaff_r7 = (undefined1 *)CC12;
      bRam00f53c = 0;
code_r0x0ed914:
      uVar17 = P2;
      P2 = uVar17 & 0xefff;
      uVar17 = DAT_00fd9e;
      if ((((uVar17 & 0x40) != 0) && (bRam00f53c = bRam00f53c + 1, bRam00f53c <= bRam00f52a)) &&
         (sVar14 = T1, (ushort)(sVar14 - (short)unaff_r7) < 0x57e4)) {
        bVar21 = bRam00f529;
        if (3 < bRam00f529) {
          bVar21 = 3;
        }
        cVar22 = T0._0_1_;
        bVar9 = -(cVar13 - cVar22);
        if ((char)bVar9 < '\0') {
          bVar9 = bVar9 + 0x48;
        }
        if (bVar9 < (byte)(bVar21 + 0x1c)) {
          uVar17 = DAT_00fda0;
          DAT_00fda0 = uVar17 | 0x800;
          sVar1 = CC12;
          sVar14 = Ram00f884;
          CC12 = sVar1 + sVar14;
          uVar17 = CCM3;
          CCM3 = uVar17 & 0xfff1 | 0xf;
          sVar1 = CC12;
          sVar14 = T1;
          if ((sVar1 != sVar14) && (-1 < sVar1 - sVar14)) {
            v_ign_coil14_state = 0xe;
            return in_r4;
          }
          uVar17 = CC12IC;
          CC12IC = uVar17 | 0x80;
          v_ign_coil14_state = 0xe;
          return in_r4;
        }
      }
    }
code_r0x0ed8f2:
    uVar17 = DAT_00fda0;
    DAT_00fda0 = uVar17 & 0xf7ff;
    uVar19 = DAT_00fda0;
    uVar17 = DAT_00fd9e;
    uVar3 = DAT_00fda0;
    DAT_00fda0 = uVar3 & 0xfffd | ((uVar19 & 2) >> 1 ^ (uVar17 & 0x20) >> 5) << 1;
    uVar17 = DAT_00fda0;
    DAT_00fda0 = uVar17 & 0xfff7;
    uVar17 = DAT_00fda0;
    if ((uVar17 & 2) == 0) {
      CC12 = 0x35;
    }
    else {
      CC12 = 0x11;
    }
    uVar17 = CCM3;
    CCM3 = uVar17 & 0xfff9 | 0xf;
    v_ign_coil14_state = 0;
    return in_r4;
  case 0xbd:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xbf:
    goto code_r0x0e14d8;
  case 0xc0:
    goto code_r0x0ed914;
  case 0xc1:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xc2:
    goto code_r0x0ed8f2;
  case 0xc3:
    uVar18 = DP3;
    goto LAB_0e74d2;
  case 0xc4:
    uVar17 = DAT_00fd9e;
    if (((uVar17 & 0x40) != 0) && (sVar14 = T1, (ushort)(sVar14 - (short)unaff_r7) < 0x57e4)) {
      bVar21 = bRam00f529;
      if (3 < bRam00f529) {
        bVar21 = 3;
      }
      cVar22 = T0._0_1_;
      bVar9 = -(cVar13 - cVar22);
      if ((char)bVar9 < '\0') {
        bVar9 = bVar9 + 0x48;
      }
      if (bVar9 < (byte)(bVar21 + 0x1c)) {
        uVar17 = P2;
        P2 = uVar17 | 0x1000;
        uVar17 = DAT_00fda0;
        DAT_00fda0 = uVar17 | 0x800;
        sVar1 = CC12;
        sVar14 = Ram00f882;
        CC12 = sVar1 + sVar14;
        uVar17 = CCM3;
        CCM3 = uVar17 & 0xfff2 | 0xf;
        sVar1 = CC12;
        sVar14 = T1;
        if ((sVar1 != sVar14) && (-1 < sVar1 - sVar14)) {
          v_ign_coil14_state = 10;
          return in_r4;
        }
        uVar17 = CC12IC;
        CC12IC = uVar17 | 0x80;
        v_ign_coil14_state = 10;
        return in_r4;
      }
    }
    uVar17 = P2;
    P2 = uVar17 & 0xefff;
    goto code_r0x0ed8f2;
  case 0xc5:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xc6:
    sVar1 = CC15;
    sVar14 = v_crk_prev_stamp;
    puVar10 = (undefined1 *)(sVar1 - sVar14);
    sVar14 = CC15;
    if ((sVar1 == sVar14) && ((undefined1 *)0x4b < puVar10)) {
      v_crk_tooth_per_sh = puVar10;
    }
    else {
      puVar10 = (undefined1 *)v_crk_tooth_per_sh;
    }
    uVar17 = v_ign_dwell_active;
    if (0x493e < uVar17) {
      uVar17 = 0x493e;
    }
    uVar17 = (ushort)(CONCAT22(uVar17 >> 8,uVar17 << 8) / ZEXT24(puVar10));
    uVar19 = PSW;
    if (((uVar19 & 4) != 0) || (0x11ff < uVar17)) {
      uVar17 = 0x1200;
    }
    sVar14 = CC12;
    puVar10 = (undefined1 *)(sVar14 - in_r5);
    if ((short)puVar10 < 0) {
      puVar10 = puVar10 + 0x48;
    }
    bVar21 = (byte)((in_r4 + 0x1400) - uVar17 >> 8);
    if (in_r4 + 0x1400 < uVar17) {
      bVar21 = 0;
    }
    if ((byte)puVar10 < bVar21) {
      sVar14 = CC12;
      sVar1 = CC12;
      uVar17 = sVar1 + 1;
      if (0x48 < uVar17) {
        uVar17 = sVar1 - 0x47;
      }
      CC12 = uVar17;
      uVar17 = CCM3;
      CCM3 = uVar17 & 0xfff9 | 0xf;
      sVar1 = T0;
      sVar14 = -(sVar14 - sVar1);
      if (sVar14 < 0) {
        sVar14 = sVar14 + 0x48;
      }
      if (sVar14 != 0) {
        uVar17 = CC12IC;
        CC12IC = uVar17 | 0x80;
        return in_r4;
      }
      return in_r4;
    }
code_r0x0ed63a:
    v_ign_coil14_state = '\x04';
    do {
      uVar18 = T0;
      CC12 = uVar18;
      uVar17 = CC15;
      sVar1 = CC12;
      sVar14 = T0;
    } while (sVar1 != sVar14);
    sVar1 = CC15;
    sVar14 = v_crk_prev_stamp;
    uVar19 = sVar1 - sVar14;
    sVar14 = CC15;
    if ((sVar1 == sVar14) && (0x4b < uVar19)) {
      v_crk_tooth_per_sh = uVar19;
    }
    else {
      uVar19 = v_crk_tooth_per_sh;
    }
    puVar10 = (undefined1 *)v_ign_dwell_active;
    if ((ushort)((uint)uVar19 * 0x1200 >> 0x10) < 0x100) {
      uVar8 = DAT_00fe0f;
      uVar7 = MDH;
      unaff_r7 = (undefined1 *)CONCAT11(uVar7,uVar8);
    }
    else {
      unaff_r7 = (undefined1 *)0xffff;
    }
    if ((undefined1 *)0x493e < unaff_r7) {
      unaff_r7 = (undefined1 *)0x493e;
    }
    if (puVar10 <= unaff_r7) {
      unaff_r7 = puVar10;
    }
    sVar14 = CC12;
    puVar10 = (undefined1 *)(sVar14 - in_r5);
    if ((short)puVar10 < 0) {
      puVar10 = puVar10 + 0x48;
    }
    if ((byte)puVar10 <= (byte)(cVar20 + 0x15U)) {
      if ((ushort)((uint)CONCAT11((cVar20 + 0x15U) - (byte)puVar10,uVar15) * (uint)uVar19 >> 0x10) <
          0x100) {
code_r0x0ed6c6:
        uVar7 = DAT_00fe0f;
        uVar15 = MDH;
        sVar14 = CONCAT11(uVar15,uVar7);
      }
      else {
        sVar14 = -1;
      }
      CC12 = (sVar14 - (short)unaff_r7) + uVar17;
      uVar17 = v_ign_coil_cut_lat;
      if ((uVar17 & 1) == 0) {
        uVar17 = CCM3;
        CCM3 = uVar17 & 0xfff2 | 0xf;
      }
      else {
        uVar17 = CCM3;
        CCM3 = uVar17 & 0xfff1 | 0xf;
        uVar17 = DAT_00fda0;
        DAT_00fda0 = uVar17 | 8;
      }
      sVar1 = CC12;
      sVar14 = T1;
      if ((sVar1 != sVar14) && (-1 < sVar1 - sVar14)) {
        return in_r4;
      }
    }
    uVar17 = CCM3;
    CCM3 = uVar17 | 0xf;
    uVar17 = DAT_00fda0;
    if ((uVar17 & 8) == 0) {
      __atomic(2);
      uVar18 = T1;
      CC12 = uVar18;
      uVar17 = P2;
      P2 = uVar17 | 0x1000;
    }
    else {
      uVar18 = T1;
      CC12 = uVar18;
    }
    uVar17 = CC12IC;
    CC12IC = uVar17 & 0xff7f;
    unaff_r7 = (undefined1 *)DAT_00f88c;
code_r0x0ed710:
    v_ign_coil14_state = 6;
    uVar17 = DAT_00fda0;
    if ((uVar17 & 8) == 0) {
      uVar17 = P2;
      P2 = uVar17 | 0x1000;
      uVar17 = DAT_00fda0;
      DAT_00fda0 = uVar17 | 4;
      uVar18 = CC12;
      DAT_00f8a8 = uVar18;
      uVar18 = CC12;
      DAT_00f8ce = uVar18;
    }
    sVar14 = T1;
    puVar10 = unaff_r7 + sVar14;
    uVar17 = (ushort)DAT_00f541;
    *(undefined2 *)(&DAT_00f8a4 + uVar17) = 0;
    *(undefined1 **)(&v_ign_queue_time + uVar17) = puVar10;
    while ((byte)uVar17 != v_ign_queue_head) {
      uVar19 = uVar17 - 2 & 3;
      if (*(short *)(&v_ign_queue_time + uVar19) - (short)puVar10 < 0) goto code_r0x0ed780;
      uVar18 = *(undefined2 *)(&v_ign_queue_time + uVar19);
      *(undefined1 **)(&v_ign_queue_time + uVar19) = puVar10;
      *(undefined2 *)(&v_ign_queue_time + uVar17) = uVar18;
      uVar18 = *(undefined2 *)(&DAT_00f8a4 + uVar19);
      *(undefined2 *)(&DAT_00f8a4 + uVar19) = *(undefined2 *)(&DAT_00f8a4 + uVar17);
      *(undefined2 *)(&DAT_00f8a4 + uVar17) = uVar18;
      puVar10 = *(undefined1 **)(&v_ign_queue_time + uVar19);
      uVar17 = uVar19;
    }
    Ram00fe90 = puVar10;
    uVar17 = CCM2;
    CCM2 = uVar17 & 0xfff1 | 0xf;
    sVar1 = Ram00fe90;
    sVar14 = T1;
    if ((sVar1 == sVar14) || (sVar1 - sVar14 < 0)) {
      uVar17 = CC8IC;
      CC8IC = uVar17 | 0x80;
    }
code_r0x0ed780:
    puVar10 = (undefined1 *)DAT_00f88a;
    sVar1 = CC15;
    sVar14 = v_crk_prev_stamp;
    uVar17 = sVar1 - sVar14;
    sVar14 = CC15;
    if ((sVar1 == sVar14) && (0x4b < uVar17)) {
      v_crk_tooth_per_sh = uVar17;
    }
    else {
      uVar17 = v_crk_tooth_per_sh;
    }
    if ((ushort)((uint)uVar17 * 0x1200 >> 0x10) < 0x100) {
      uVar7 = DAT_00fe0f;
      uVar15 = MDH;
      puVar11 = (undefined1 *)CONCAT11(uVar15,uVar7);
    }
    else {
      puVar11 = (undefined1 *)0xffff;
    }
    if ((undefined1 *)0x493e < puVar11) {
      puVar11 = (undefined1 *)0x493e;
    }
    if (puVar10 <= puVar11) {
      puVar11 = puVar10;
    }
    sVar14 = CC12;
    CC12 = puVar11 + sVar14;
    uVar17 = CCM3;
    CCM3 = uVar17 & 0xfff1 | 0xf;
    sVar1 = CC12;
    sVar14 = T1;
    if ((sVar1 == sVar14) || (sVar1 - sVar14 < 0)) {
      uVar17 = CC12IC;
      CC12IC = uVar17 | 0x80;
    }
    DAT_00f541 = DAT_00f541 + 2 & 3;
    return in_r4;
  case 199:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 200:
    uVar17 = P2;
    P2 = uVar17 & 0xefff;
    return in_r4;
  case 0xc9:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xca:
    uVar17 = P2;
    P2 = uVar17 & 0xefff;
    return in_r4;
  case 0xcb:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xcc:
    sVar1 = CC15;
    sVar14 = v_crk_prev_stamp;
    puVar10 = (undefined1 *)(sVar1 - sVar14);
    sVar14 = CC15;
    if ((sVar1 == sVar14) && ((undefined1 *)0x4b < puVar10)) {
      v_crk_tooth_per_sh = puVar10;
    }
    else {
      puVar10 = (undefined1 *)v_crk_tooth_per_sh;
    }
    uVar17 = v_ign_dwell_active;
    if (0x493e < uVar17) {
      uVar17 = 0x493e;
    }
    uVar17 = (ushort)(CONCAT22(uVar17 >> 8,uVar17 << 8) / ZEXT24(puVar10));
    uVar19 = PSW;
    if (((uVar19 & 4) != 0) || (0x11ff < uVar17)) {
      uVar17 = 0x1200;
    }
    bVar21 = (byte)((in_r4 + 0x1400) - uVar17 >> 8);
    if (in_r4 + 0x1400 < uVar17) {
      bVar21 = 0;
    }
    sVar14 = CC13;
    puVar10 = (undefined1 *)(sVar14 - in_r5);
    if ((short)puVar10 < 0) {
      puVar10 = puVar10 + 0x48;
    }
    bVar9 = bVar21 - (byte)puVar10;
    if (bVar9 != 0 && (byte)puVar10 <= bVar21) {
      sVar14 = CC13;
      sVar1 = CC13;
      if (bVar9 < 10) {
        uVar17 = v_crk_sync_flags;
        if ((uVar17 & 0x8000) == 0) {
          uVar19 = (ushort)bVar9;
          uVar17 = sVar1 + uVar19;
          v_ign_coil32_state = 2;
        }
        else {
          uVar19 = 1;
          uVar17 = sVar1 + 1;
          v_ign_coil32_state = 0x10;
        }
      }
      else {
        v_ign_coil32_state = 0;
        uVar19 = 10;
        uVar17 = sVar1 + 10;
      }
      if (0x48 < uVar17) {
        uVar17 = uVar17 - 0x48;
      }
      CC13 = uVar17;
      uVar17 = CCM3;
      CCM3 = uVar17 & 0xff9f | 0xf0;
      sVar1 = T0;
      uVar17 = -(sVar14 - sVar1);
      if ((short)uVar17 < 0) {
        uVar17 = uVar17 + 0x48;
      }
      if (uVar19 <= uVar17) {
        uVar17 = CC13IC;
        CC13IC = uVar17 | 0x80;
        return in_r4;
      }
      return in_r4;
    }
  case 0xce:
    goto code_r0x0edbba;
  case 0xcf:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xd0:
    goto code_r0x0edc90;
  case 0xd1:
    uVar17 = DP3;
    DP3 = uVar17 & 0xbfff;
    goto LAB_0e76de;
  case 0xd2:
    do {
      uVar18 = T0;
      CC13 = uVar18;
      sVar4 = CC15;
      sVar1 = CC13;
      sVar14 = T0;
    } while (sVar1 != sVar14);
    sVar14 = CC13;
    puVar10 = (undefined1 *)(sVar14 - in_r5);
    if ((short)puVar10 < 0) {
      puVar10 = puVar10 + 0x48;
    }
    if ((byte)puVar10 <= (byte)(cVar20 + 0x15U)) {
      sVar1 = CC15;
      sVar14 = v_crk_prev_stamp;
      uVar17 = sVar1 - sVar14;
      sVar14 = CC15;
      if ((sVar1 == sVar14) && (0x4b < uVar17)) {
        v_crk_tooth_per_sh = uVar17;
      }
      else {
        uVar17 = v_crk_tooth_per_sh;
      }
      if ((ushort)((uint)CONCAT11((cVar20 + 0x15U) - (byte)puVar10,uVar15) * (uint)uVar17 >> 0x10) <
          0x100) {
        uVar7 = DAT_00fe0f;
        uVar15 = MDH;
        sVar14 = CONCAT11(uVar15,uVar7);
      }
      else {
        sVar14 = -1;
      }
      CC13 = sVar14 + sVar4;
      uVar17 = DAT_00fda0;
      if ((uVar17 & 0x40) == 0) {
        uVar17 = CCM3;
        CCM3 = uVar17 & 0xff2f | 0xf0;
      }
      else {
        uVar17 = CCM3;
        CCM3 = uVar17 & 0xff1f | 0xf0;
      }
      sVar1 = CC13;
      sVar14 = T1;
      if ((sVar1 != sVar14) && (-1 < sVar1 - sVar14)) {
        v_ign_coil32_state = 8;
        return in_r4;
      }
    }
    uVar17 = CCM3;
    CCM3 = uVar17 | 0xf0;
    uVar17 = DAT_00fda0;
    if ((uVar17 & 0x40) == 0) {
      __atomic(2);
      uVar18 = T1;
      CC13 = uVar18;
      uVar17 = P2;
      P2 = uVar17 & 0xdfff;
    }
    else {
      uVar18 = T1;
      CC13 = uVar18;
    }
    uVar17 = CC13IC;
    CC13IC = uVar17 & 0xff7f;
  case 0xd4:
    uVar17 = P2;
    P2 = uVar17 & 0xdfff;
    uVar17 = DAT_00fda0;
    if ((uVar17 & 0x20) != 0) {
      uVar18 = CC13;
      DAT_00f8b0 = uVar18;
      uVar17 = DAT_00fda0;
      DAT_00fda0 = uVar17 & 0xffdf;
      uVar19 = (ushort)v_ign_queue_head;
      sVar14 = *(short *)(&DAT_00f8a4 + uVar19);
      uVar17 = uVar19;
      while (sVar14 != 2) {
        uVar17 = uVar17 + 2 & 3;
        uVar18 = *(undefined2 *)(&v_ign_queue_time + uVar17);
        *(undefined2 *)(&v_ign_queue_time + uVar17) = *(undefined2 *)(&v_ign_queue_time + uVar19);
        *(undefined2 *)(&v_ign_queue_time + uVar19) = uVar18;
        sVar14 = *(short *)(&DAT_00f8a4 + uVar17);
        *(undefined2 *)(&DAT_00f8a4 + uVar17) = *(undefined2 *)(&DAT_00f8a4 + uVar19);
        *(short *)(&DAT_00f8a4 + uVar19) = sVar14;
      }
      uVar18 = T1;
      *(undefined2 *)(&v_ign_queue_time + uVar19) = uVar18;
      uVar17 = CC8IC;
      CC8IC = uVar17 | 0x80;
    }
    uVar17 = DAT_00fda0;
    if (((uVar17 & 0x40) == 0) && (uVar17 = DAT_00fd9e, (uVar17 & 0x40) != 0)) {
      unaff_r8 = CC13;
      bRam00f53d = 0;
code_r0x0ede94:
      uVar17 = P2;
      P2 = uVar17 & 0xdfff;
      uVar17 = DAT_00fd9e;
      if ((((uVar17 & 0x40) != 0) && (bRam00f53d = bRam00f53d + 1, bRam00f53d <= bRam00f52a)) &&
         (sVar14 = T1, sVar14 - unaff_r8 < 0x57e4)) {
        bVar9 = bRam00f529;
        if (3 < bRam00f529) {
          bVar9 = 3;
        }
code_r0x0edebe:
        cVar22 = T0._0_1_;
        bVar21 = -(cVar13 - cVar22);
        if ((char)bVar21 < '\0') {
          bVar21 = bVar21 + 0x48;
        }
        if (bVar21 < (byte)(bVar9 + 0x1c)) {
          uVar17 = DAT_00fda2;
          DAT_00fda2 = uVar17 | 1;
          v_ign_coil32_state = '\x0e';
          sVar1 = CC13;
          sVar14 = Ram00f884;
          CC13 = sVar1 + sVar14;
          uVar17 = CCM3;
          CCM3 = uVar17 & 0xff1f | 0xf0;
code_r0x0edee8:
          sVar1 = CC13;
          sVar14 = T1;
          if ((sVar1 != sVar14) && (-1 < sVar1 - sVar14)) {
            return in_r4;
          }
          uVar17 = CC13IC;
          CC13IC = uVar17 | 0x80;
          return in_r4;
        }
      }
    }
code_r0x0ede72:
    uVar17 = DAT_00fda2;
    DAT_00fda2 = uVar17 & 0xfffe;
    uVar19 = DAT_00fda0;
    uVar17 = DAT_00fd9e;
    uVar3 = DAT_00fda0;
    DAT_00fda0 = uVar3 & 0xffef | ((uVar19 & 0x10) >> 4 ^ (uVar17 & 0x20) >> 5) << 4;
    uVar17 = DAT_00fda0;
    DAT_00fda0 = uVar17 & 0xffbf;
    uVar17 = DAT_00fda0;
    if ((uVar17 & 0x10) == 0) {
      CC13 = 0x47;
    }
    else {
      CC13 = 0x23;
    }
    uVar17 = CCM3;
    CCM3 = uVar17 & 0xff9f | 0xf0;
    v_ign_coil32_state = 0;
    return in_r4;
  case 0xd3:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xd5:
    uVar18 = DAT_00d4b4;
    uVar19 = nvm_eeprom_read_word(uVar18);
    uVar17 = v_fuel_tc_flags;
    if ((uVar17 & 0x4000) != 0) {
      *(undefined1 *)((uint3)DAT_00f435 + 0xf4d6) = 2;
      DAT_00f435 = DAT_00f435 + 1 & 0x1f;
      if (DAT_00f435 == v_sched_q3_head) {
        uVar17 = DAT_00fd96;
        DAT_00fd96 = uVar17 | 0x100;
        v_sched_q3_head = v_sched_q3_head + 1 & 0x1f;
      }
      uVar19 = 0x3c;
      DAT_00f7cc = 0x3c;
    }
    return uVar19;
  case 0xd6:
    goto code_r0x0ede94;
  case 0xd7:
    uVar18 = DAT_00d4da;
    uVar18 = sys_wdm_answer_0(uVar18);
    DAT_00d4d8 = uVar18;
    cVar13 = DAT_00e3d9;
    if ((cVar13 == '\x02') && (cVar13 = DAT_00e3f3, cVar13 == '\0')) {
      uVar15 = DAT_00e3d8;
      DAT_00e3cb = uVar15;
      *(undefined1 *)((uint3)DAT_00f431 + 0xf436) = 0x48;
      DAT_00f431 = DAT_00f431 + 1 & 0x1f;
      if (DAT_00f431 == v_sched_q1_head) {
        uVar17 = DAT_00fd96;
        DAT_00fd96 = uVar17 | 0x40;
        v_sched_q1_head = v_sched_q1_head + 1 & 0x1f;
      }
    }
    cVar13 = DAT_00e3d9;
    if (cVar13 == '\x03') {
      bVar21 = DAT_00e3cb;
      sVar14 = DAT_00d4d8;
      DAT_00d4d8 = sVar14 - (ushort)bVar21;
      uVar18 = v_wdm_qa_result;
      uVar17 = sys_wdm_answer_idx(uVar18);
      sVar14 = DAT_00d4d8;
      DAT_00d4d8 = sVar14 + (uVar17 & 0xff);
      cVar13 = DAT_00e3f3;
      if (cVar13 != '\0') {
        *(undefined1 *)((uint3)DAT_00f431 + 0xf436) = 0x48;
        DAT_00f431 = DAT_00f431 + 1 & 0x1f;
        if (DAT_00f431 == v_sched_q1_head) {
          uVar17 = DAT_00fd96;
          DAT_00fd96 = uVar17 | 0x40;
          v_sched_q1_head = v_sched_q1_head + 1 & 0x1f;
        }
      }
    }
    cVar13 = DAT_00e3da;
    if (cVar13 == '\x1e') {
      cVar22 = DAT_00e3f3;
      cVar13 = DAT_00e3db;
      if (cVar22 == cVar13) {
        sys_wdm_err_count(0xe3d5,3,0xc,6);
        cVar13 = DAT_00e3da;
        DAT_00e3da = cVar13 + -1;
      }
      else {
        sys_wdm_err_heal(0xe3d5);
        DAT_00e3da = 0;
      }
    }
    else {
      cVar13 = DAT_00e3da;
      DAT_00e3da = cVar13 + '\x01';
    }
    cVar13 = DAT_00e3da;
    if (cVar13 == '\x1d') {
      cVar13 = DAT_00e3f3;
      if (cVar13 == '\0') {
        bVar21 = DAT_00e3d8;
        DAT_00d4d8 = *(undefined2 *)((uint3)bVar21 * 2 + 0x90722);
      }
      uVar15 = DAT_00e3f3;
      DAT_00e3db = uVar15;
    }
    cVar13 = DAT_00e3f3;
    cVar22 = (char)unaff_r6;
    if (cVar13 == '\0') {
      cVar13 = DAT_00e3dc;
      if (cVar22 == cVar13) {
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
    uVar17 = v_mon_wdm_flags;
    if (((uVar17 & 0x100) != 0) || (uVar17 = DAT_00fd98, (uVar17 & 0x4000) != 0)) {
      bVar21 = DAT_00e3d8;
      DAT_00d4d8 = *(undefined2 *)((uint3)bVar21 * 2 + 0x90722);
    }
    uVar15 = DAT_00d4d8._1_1_;
    DAT_00e3e8 = uVar15;
    uVar15 = DAT_00d4d8._0_1_;
    DAT_00e3e9 = uVar15;
    bVar16 = DAT_00e3f2;
    uVar18 = v_mon_alive_bits;
    DAT_00d4da = uVar18;
    uVar15 = DAT_00d4da._0_1_;
    DAT_00e3ea = uVar15;
    bVar9 = DAT_00d4da._1_1_;
    bVar21 = DAT_00d4da._0_1_;
    DAT_00d4da._0_1_ = bVar21 & ~(bVar9 ^ bVar16);
    bVar21 = DAT_00d4da._0_1_;
    DAT_00d4da._0_1_ = bVar21 | (bVar9 ^ bVar16) & bVar16;
    DAT_00d4da._1_1_ = bVar16;
    uVar18 = DAT_00d4da;
    v_mon_alive_bits = uVar18;
    cVar13 = DAT_00e3de;
    if (cVar13 == '\a') {
      bVar21 = DAT_00e3dd;
      if ((bVar16 & 0x3e ^ bVar21 & 0x3e) == 0x3e) {
        sys_wdm_err_heal(0xe3d7);
      }
      else {
        sys_wdm_err_count(0xe3d7,3,0xc,7);
      }
      DAT_00e3dd = bVar16;
      DAT_00e3de = 0;
    }
    else {
      cVar13 = DAT_00e3de;
      DAT_00e3de = cVar13 + '\x01';
    }
LAB_0e74d2:
    DAT_00e3eb = 0;
    DAT_00e3ec = 0;
    DAT_00e3ed = 0;
    DAT_00e3ee = 0;
    DAT_00e3e7 = 0xad;
    goto LAB_0e759a;
  case 0xd8:
    goto code_r0x0ede72;
  case 0xd9:
    DAT_00f51b = (byte)in_r3 | 0x40;
    uVar18 = v_odrvA_out;
    DAT_00f51c = (byte)((ushort)uVar18 >> 0xc) | 0x50;
    DAT_00f51d = 0xb0;
    DAT_00f525 = 6;
    uVar17 = v_ssc_job_flags;
    v_ssc_job_flags = uVar17 & 0xffdf;
    uVar17 = v_ssc_job_flags;
    v_ssc_job_flags = uVar17 | 0x2000;
    __atomic(2);
    uVar17 = DAT_00fd98;
    if ((uVar17 & 0x800) == 0) {
      uVar17 = SSCTIC;
      SSCTIC = uVar17 & 0xff3f | 0xc0;
    }
    return CONCAT11(cVar20,0xb0);
  case 0xda:
    uVar17 = DAT_00fd9e;
    if (((uVar17 & 0x40) != 0) && (sVar14 = T1, sVar14 - unaff_r8 < 0x57e4)) {
      bVar21 = bRam00f529;
      if (3 < bRam00f529) {
        bVar21 = 3;
      }
      cVar22 = T0._0_1_;
      bVar9 = -(cVar13 - cVar22);
      if ((char)bVar9 < '\0') {
        bVar9 = bVar9 + 0x48;
      }
      if (bVar9 < (byte)(bVar21 + 0x1c)) {
        uVar17 = P2;
        P2 = uVar17 | 0x2000;
        uVar17 = DAT_00fda2;
        DAT_00fda2 = uVar17 | 1;
        sVar1 = CC13;
        sVar14 = Ram00f882;
        CC13 = sVar1 + sVar14;
        uVar17 = CCM3;
        CCM3 = uVar17 & 0xff2f | 0xf0;
        sVar1 = CC13;
        sVar14 = T1;
        if ((sVar1 != sVar14) && (-1 < sVar1 - sVar14)) {
          v_ign_coil32_state = 10;
          return in_r4;
        }
        uVar17 = CC13IC;
        CC13IC = uVar17 | 0x80;
        v_ign_coil32_state = 10;
        return in_r4;
      }
    }
    uVar17 = P2;
    P2 = uVar17 & 0xdfff;
    goto code_r0x0ede72;
  case 0xdb:
    goto code_r0x0e14de;
  case 0xdc:
    sVar1 = CC15;
    sVar14 = v_crk_prev_stamp;
    puVar10 = (undefined1 *)(sVar1 - sVar14);
    sVar14 = CC15;
    if ((sVar1 == sVar14) && ((undefined1 *)0x4b < puVar10)) {
      v_crk_tooth_per_sh = puVar10;
    }
    else {
      puVar10 = (undefined1 *)v_crk_tooth_per_sh;
    }
    uVar17 = v_ign_dwell_active;
    if (0x493e < uVar17) {
      uVar17 = 0x493e;
    }
    uVar17 = (ushort)(CONCAT22(uVar17 >> 8,uVar17 << 8) / ZEXT24(puVar10));
    uVar19 = PSW;
    if (((uVar19 & 4) != 0) || (0x11ff < uVar17)) {
      uVar17 = 0x1200;
    }
    sVar14 = CC13;
    puVar10 = (undefined1 *)(sVar14 - in_r5);
    if ((short)puVar10 < 0) {
      puVar10 = puVar10 + 0x48;
    }
    bVar21 = (byte)((in_r4 + 0x1400) - uVar17 >> 8);
    if (in_r4 + 0x1400 < uVar17) {
      bVar21 = 0;
    }
    if ((byte)puVar10 < bVar21) {
      sVar14 = CC13;
      sVar1 = CC13;
      uVar17 = sVar1 + 1;
      if (0x48 < uVar17) {
        uVar17 = sVar1 - 0x47;
      }
      CC13 = uVar17;
      uVar17 = CCM3;
      CCM3 = uVar17 & 0xff9f | 0xf0;
      sVar1 = T0;
      sVar14 = -(sVar14 - sVar1);
      if (sVar14 < 0) {
        sVar14 = sVar14 + 0x48;
      }
      if (sVar14 != 0) {
        uVar17 = CC13IC;
        CC13IC = uVar17 | 0x80;
        return in_r4;
      }
      return in_r4;
    }
code_r0x0edbba:
    do {
      uVar18 = T0;
      CC13 = uVar18;
      sVar4 = CC15;
      sVar1 = CC13;
      sVar14 = T0;
    } while (sVar1 != sVar14);
    sVar1 = CC15;
    sVar14 = v_crk_prev_stamp;
    uVar17 = sVar1 - sVar14;
    sVar14 = CC15;
    if ((sVar1 == sVar14) && (0x4b < uVar17)) {
      v_crk_tooth_per_sh = uVar17;
    }
    else {
      uVar17 = v_crk_tooth_per_sh;
    }
    puVar10 = (undefined1 *)v_ign_dwell_active;
    if ((ushort)((uint)uVar17 * 0x1200 >> 0x10) < 0x100) {
      uVar8 = DAT_00fe0f;
      uVar7 = MDH;
      puVar11 = (undefined1 *)CONCAT11(uVar7,uVar8);
    }
    else {
      puVar11 = (undefined1 *)0xffff;
    }
    if ((undefined1 *)0x493e < puVar11) {
      puVar11 = (undefined1 *)0x493e;
    }
    if (puVar10 <= puVar11) {
      puVar11 = puVar10;
    }
    sVar14 = CC13;
    puVar10 = (undefined1 *)(sVar14 - in_r5);
    if ((short)puVar10 < 0) {
      puVar10 = puVar10 + 0x48;
    }
    if ((byte)puVar10 <= (byte)(cVar20 + 0x15U)) {
      if ((ushort)((uint)CONCAT11((cVar20 + 0x15U) - (byte)puVar10,uVar15) * (uint)uVar17 >> 0x10) <
          0x100) {
        uVar7 = DAT_00fe0f;
        uVar15 = MDH;
        sVar14 = CONCAT11(uVar15,uVar7);
      }
      else {
        sVar14 = -1;
      }
      CC13 = (sVar14 - (short)puVar11) + sVar4;
      uVar17 = v_ign_coil_cut_lat;
      if ((uVar17 & 2) == 0) {
        uVar17 = CCM3;
        CCM3 = uVar17 & 0xff2f | 0xf0;
      }
      else {
        uVar17 = CCM3;
        CCM3 = uVar17 & 0xff1f | 0xf0;
        uVar17 = DAT_00fda0;
        DAT_00fda0 = uVar17 | 0x40;
      }
      sVar1 = CC13;
      sVar14 = T1;
      if ((sVar1 != sVar14) && (-1 < sVar1 - sVar14)) {
        v_ign_coil32_state = 4;
        return in_r4;
      }
    }
    uVar17 = CCM3;
    CCM3 = uVar17 | 0xf0;
    uVar17 = DAT_00fda0;
    if ((uVar17 & 0x40) == 0) {
      __atomic(2);
      uVar18 = T1;
      CC13 = uVar18;
      uVar17 = P2;
      P2 = uVar17 | 0x2000;
    }
    else {
      uVar18 = T1;
      CC13 = uVar18;
    }
    uVar17 = CC13IC;
    CC13IC = uVar17 & 0xff7f;
    unaff_r8 = DAT_00f88c;
code_r0x0edc90:
    v_ign_coil32_state = '\x06';
    uVar17 = DAT_00fda0;
    if ((uVar17 & 0x40) == 0) {
      uVar17 = P2;
      P2 = uVar17 | 0x2000;
      uVar17 = DAT_00fda0;
      DAT_00fda0 = uVar17 | 0x20;
      uVar18 = CC13;
      DAT_00f8ae = uVar18;
      uVar18 = CC13;
      DAT_00f8d6 = uVar18;
    }
    sVar14 = T1;
    unaff_r8 = unaff_r8 + sVar14;
    in_r1 = (ushort)DAT_00f541;
    *(undefined2 *)(&DAT_00f8a4 + in_r1) = 2;
    *(ushort *)(&v_ign_queue_time + in_r1) = unaff_r8;
code_r0x0edcb8:
    while ((byte)in_r1 != v_ign_queue_head) {
      uVar17 = in_r1 - 2 & 3;
      if ((short)(*(short *)(&v_ign_queue_time + uVar17) - unaff_r8) < 0) goto code_r0x0edd00;
      uVar18 = *(undefined2 *)(&v_ign_queue_time + uVar17);
      *(ushort *)(&v_ign_queue_time + uVar17) = unaff_r8;
      *(undefined2 *)(&v_ign_queue_time + in_r1) = uVar18;
      uVar18 = *(undefined2 *)(&DAT_00f8a4 + uVar17);
      *(undefined2 *)(&DAT_00f8a4 + uVar17) = *(undefined2 *)(&DAT_00f8a4 + in_r1);
      *(undefined2 *)(&DAT_00f8a4 + in_r1) = uVar18;
      unaff_r8 = *(ushort *)(&v_ign_queue_time + uVar17);
      in_r1 = uVar17;
    }
    Ram00fe90 = unaff_r8;
    uVar17 = CCM2;
    CCM2 = uVar17 & 0xfff1 | 0xf;
    sVar1 = Ram00fe90;
    sVar14 = T1;
    if ((sVar1 == sVar14) || (sVar1 - sVar14 < 0)) {
      uVar17 = CC8IC;
      CC8IC = uVar17 | 0x80;
    }
code_r0x0edd00:
    DAT_00f541 = DAT_00f541 + 2 & 3;
    puVar10 = (undefined1 *)DAT_00f88a;
    sVar1 = CC15;
    sVar14 = v_crk_prev_stamp;
    uVar17 = sVar1 - sVar14;
    sVar14 = CC15;
    if ((sVar1 == sVar14) && (0x4b < uVar17)) {
      v_crk_tooth_per_sh = uVar17;
    }
    else {
      uVar17 = v_crk_tooth_per_sh;
    }
    if ((ushort)((uint)uVar17 * 0x1200 >> 0x10) < 0x100) {
      uVar7 = DAT_00fe0f;
      uVar15 = MDH;
      puVar11 = (undefined1 *)CONCAT11(uVar15,uVar7);
    }
    else {
      puVar11 = (undefined1 *)0xffff;
    }
    if ((undefined1 *)0x493e < puVar11) {
      puVar11 = (undefined1 *)0x493e;
    }
    if (puVar10 <= puVar11) {
      puVar11 = puVar10;
    }
    sVar14 = CC13;
    CC13 = puVar11 + sVar14;
    uVar17 = CCM3;
    CCM3 = uVar17 & 0xff1f | 0xf0;
    sVar1 = CC13;
    sVar14 = T1;
    if ((sVar1 != sVar14) && (-1 < sVar1 - sVar14)) {
      return in_r4;
    }
    uVar17 = CC13IC;
    CC13IC = uVar17 | 0x80;
    return in_r4;
  case 0xdd:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xde:
    uVar17 = P2;
    P2 = uVar17 & 0xdfff;
    return in_r4;
  case 0xdf:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xe0:
    uVar17 = P2;
    P2 = uVar17 & 0xdfff;
    return in_r4;
  case 0xe1:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xe2:
    if (cVar22 != v_ign_coil14_state) {
      uVar17 = CC12IC;
      CC12IC = uVar17 | 0x80;
      return in_r4;
    }
    return in_r4;
  case 0xe3:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xe4:
    if (cVar22 != v_ign_coil32_state) {
      uVar17 = CC13IC;
      CC13IC = uVar17 | 0x80;
    }
    return in_r4;
  case 0xe5:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xe6:
  case 0xe8:
    goto code_r0x0e0100;
  case 0xe7:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xe9:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xea:
    uVar17 = DAT_00fda0;
    if ((uVar17 & 4) != 0) {
      uVar17 = CCM3;
      CCM3 = uVar17 | 0xf;
      __atomic(2);
      uVar18 = T1;
      CC12 = uVar18;
      uVar17 = P2;
      P2 = uVar17 & 0xefff;
      uVar18 = CC12;
      DAT_00f8aa = uVar18;
      uVar17 = DAT_00fda0;
      DAT_00fda0 = uVar17 & 0xfffb;
      v_ign_coil14_state = '\b';
      uVar17 = CC12IC;
      CC12IC = uVar17 | 0x80;
    }
    goto code_r0x0edfe4;
  case 0xeb:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xec:
    uVar17 = DAT_00fda0;
    if ((uVar17 & 0x20) != 0) {
      uVar17 = CCM3;
      CCM3 = uVar17 | 0xf0;
      __atomic(2);
      uVar18 = T1;
      CC13 = uVar18;
      uVar17 = P2;
      P2 = uVar17 & 0xdfff;
      uVar18 = CC13;
      DAT_00f8b0 = uVar18;
      uVar17 = DAT_00fda0;
      DAT_00fda0 = uVar17 & 0xffdf;
      v_ign_coil32_state = '\b';
      uVar17 = CC13IC;
      CC13IC = uVar17 | 0x80;
    }
code_r0x0edfe4:
    __atomic(1);
    uVar17 = CC8IC;
    CC8IC = uVar17 | 0x80;
    uVar17 = v_ign_queue_head + 2 & 3;
    v_ign_queue_head = (byte)uVar17;
    if (v_ign_queue_head != DAT_00f541) {
      Ram00fe90 = *(undefined2 *)(uVar17 - 0x760);
      uVar17 = CCM2;
      CCM2 = uVar17 & 0xfff1 | 0xf;
      sVar1 = Ram00fe90;
      sVar14 = T1;
      if ((sVar1 == sVar14) || (sVar1 - sVar14 < 0)) {
        uVar17 = CC8IC;
        CC8IC = uVar17 | 0x80;
      }
    }
    return in_r4;
  case 0xed:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xee:
    pbVar12 = (byte *)&uStack_4;
    uStack_4 = 0xfbea;
    uVar17 = DAT_00fd96;
    if ((uVar17 & 0x1000) != 0) {
      uVar17 = DAT_00fd96;
      DAT_00fd96 = uVar17 & 0xefff;
      pbVar12 = (undefined1 *)0xf4fd;
      uVar17 = SSCEIC;
      SSCEIC = uVar17 & 0xffbf;
      uVar17 = SSCCON;
      SSCCON = uVar17 & 0x7fff;
      Ram00feb4 = 0x17;
      uVar17 = SSCCON;
      SSCCON = uVar17 & 0xffe8 | 0x7f;
      uVar17 = SSCCON;
      SSCCON = uVar17 & 0xf0ff | 0xf000;
      uVar17 = SSCCON;
      SSCCON = uVar17 | 0x8000;
      uVar17 = SSCEIC;
      SSCEIC = uVar17 | 0x40;
    }
    uVar17 = DAT_00fd98;
    DAT_00fd98 = uVar17 | 0x800;
    uVar17 = P6;
    P6 = uVar17 & 0xff7f;
    Ram00f0b0 = (ushort)*pbVar12;
    return in_r4;
  case 0xef:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xf0:
    uVar17 = SSCEIC;
    SSCEIC = uVar17 & 0xffbf;
    uVar17 = SSCCON;
    SSCCON = uVar17 & 0x7fff;
    uVar17 = DP3;
    DP3 = uVar17 & 0xdfff;
    uVar17 = DP3;
    DP3 = uVar17 & 0xfdff;
    uVar17 = P3;
    P3 = uVar17 | 0x100;
    uVar17 = DP3;
    DP3 = uVar17 | 0x100;
    Ram00feb4 = 0x2f;
    __atomic(1);
    uVar17 = SSCCON;
    SSCCON = uVar17 & 0xffb8 | 0x7f;
    __atomic(1);
    uVar17 = SSCCON;
    SSCCON = uVar17 & 0x20ff | 0x1f00;
    uVar18 = DAT_00fd98;
    uVar19 = SSCCON;
    uVar17 = DAT_00fd98;
    DAT_00fd98 = uVar17 & 0xefff | ((uVar19 & 0x40) >> 6 ^ 1) << 0xc;
    uVar17 = DAT_00fd98;
    DAT_00fd98 = uVar17 | 0x800;
    Ram00fcf4 = 0xe3e7;
    Ram00fcf2 = 0xe3f0;
    Ram00feca = 0x509;
    Ram00fec8 = 0x309;
    SSCTIC = 0x7d;
    SSCRIC = 0x7c;
    uVar17 = SSCCON;
    SSCCON = uVar17 | 0x8000;
    uVar17 = SSCEIC;
    SSCEIC = uVar17 | 0x40;
    uVar17 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar17 | 0x200;
    uVar17 = SSCTIC;
    SSCTIC = uVar17 | 0x80;
    uVar17 = P3;
    P3 = uVar17 & 0xfff7;
    uVar17 = DAT_00d4ea;
    DAT_00e3d1 = (char)((uVar17 & 0x3ff) >> 2);
    return in_r4;
  case 0xf1:
    goto code_r0x0edee8;
  case 0xf2:
    uVar17 = SSCEIC;
    SSCEIC = uVar17 & 0xffbf;
    uVar17 = SSCCON;
    SSCCON = uVar17 & 0x7fff;
    Ram00feb4 = 0x17;
    uVar17 = SSCCON;
    SSCCON = uVar17 & 0xfff8 | 0x7f;
    uVar17 = SSCCON;
    SSCCON = uVar17 & 0xf0ff | 0xf000;
    uVar17 = SSCCON;
    SSCCON = uVar17 | 0x8000;
    uVar17 = SSCEIC;
    SSCEIC = uVar17 | 0x40;
    uVar17 = DAT_00fd98;
    DAT_00fd98 = uVar17 | 0x800;
    uVar17 = P6;
    P6 = uVar17 & 0xffef;
    Ram00f0b0 = (ushort)bRam0f3518;
    return in_r4;
  case 0xf3:
  case 0xf9:
    puVar10 = (undefined1 *)(DAT_00f56b - in_r3);
    if ((short)puVar10 < 0) {
      puVar10 = puVar10 + 0x48;
    }
    sVar14 = CC1;
    puVar11 = (undefined1 *)(sVar14 - in_r3);
    if ((short)puVar11 < 0) {
      puVar11 = puVar11 + 0x48;
    }
    if (puVar11 <= puVar10) {
      uVar17 = CC1IC;
      CC1IC = uVar17 | 0x80;
    }
    if (DAT_00f55a == 10) {
      uVar6 = v_cam_crk_flags;
      uVar18 = DAT_00fda2;
      if ((bool)((byte)((ushort)uVar6 >> 0xf) ^ ((byte)((ushort)uVar18 >> 8) & 8) >> 3)) {
        puVar10 = (undefined1 *)(DAT_00f555 + 0x2d);
        if (0x48 < puVar10) {
          puVar10 = (undefined1 *)(DAT_00f555 - 0x1b);
        }
        CC4 = puVar10;
        puVar10 = (undefined1 *)(DAT_00f56b - 0x2d);
        if ((short)puVar10 < 0) {
          puVar10 = (undefined1 *)(DAT_00f56b + 0x1b);
        }
        sVar14 = CC4;
        puVar11 = (undefined1 *)((ushort)DAT_00f56b - sVar14);
        if ((short)puVar11 < 0) {
          puVar11 = puVar11 + 0x48;
        }
        if (puVar11 <= puVar10) {
          puVar10 = (undefined1 *)-(short)puVar10;
          if (puVar10 != (undefined1 *)0x0) {
            if ((short)puVar10 < 0) {
              puVar10 = puVar10 + 0x48;
            }
            uVar17 = v_crk_tooth_per_sh;
            uVar2 = ZEXT24(puVar10) * (uint)uVar17;
            if ((uVar2 < 0x40000) &&
               (uVar17 = DAT_00f8d8, ((ushort)uVar2 >> 2 | (short)(uVar2 >> 0x10) << 0xe) < uVar17))
            goto LAB_0ed448;
          }
          uVar17 = CC4IC;
          CC4IC = uVar17 | 0x80;
        }
      }
      else {
        puVar10 = (undefined1 *)(DAT_00f56b - in_r3);
        if ((short)puVar10 < 0) {
          puVar10 = puVar10 + 0x48;
        }
        sVar14 = CC4;
        puVar11 = (undefined1 *)(sVar14 - in_r3);
        if ((short)puVar11 < 0) {
          puVar11 = puVar11 + 0x48;
        }
        if (puVar11 <= puVar10) {
          uVar17 = CC4IC;
          CC4IC = uVar17 | 0x80;
        }
      }
    }
    else {
      uVar17 = v_cam_crk_flags;
      if (((uVar17 & 0x8000) != 0) &&
         (((DAT_00f55a == 0x10 || (DAT_00f55a == 0x16)) || (DAT_00f55a == 0x12)))) {
        puVar10 = (undefined1 *)(DAT_00f56b - in_r3);
        if ((short)puVar10 < 0) {
          puVar10 = puVar10 + 0x48;
        }
        puVar11 = (undefined1 *)(-in_r3 + 0x2d);
        if ((short)puVar11 < 0) {
          puVar11 = (undefined1 *)(-in_r3 + 0x75);
        }
        if (puVar11 <= puVar10) {
          uVar17 = DAT_00fda4;
          DAT_00fda4 = uVar17 | 8;
          if ((DAT_00f54c != '\0') && ((DAT_00f55a == 0x10 || (DAT_00f55a == 0x16)))) {
            uVar17 = CC4IC;
            CC4IC = uVar17 | 0x80;
          }
        }
      }
    }
LAB_0ed448:
    uVar18 = DAT_00fda2;
    uVar19 = v_cam_crk_flags;
    uVar17 = DAT_00fda2;
    DAT_00fda2 = uVar17 & 0xf7ff | (uVar19 >> 0xf) << 0xb;
    return in_r4;
  case 0xf4:
  case 0xf8:
  case 0xfa:
    do {
    } while( true );
  case 0xf6:
    uVar17 = SSCEIC;
    SSCEIC = uVar17 & 0xffbf;
    uVar17 = SSCCON;
    SSCCON = uVar17 & 0x7fff;
    Ram00feb4 = 0x17;
    uVar17 = SSCCON;
    SSCCON = uVar17 & 0xfff8 | 0x7f;
    uVar17 = SSCCON;
    SSCCON = uVar17 & 0xf0ff | 0xf000;
    uVar17 = SSCCON;
    SSCCON = uVar17 | 0x8000;
    uVar17 = SSCEIC;
    SSCEIC = uVar17 | 0x40;
    uVar17 = DAT_00fd98;
    DAT_00fd98 = uVar17 | 0x800;
    uVar17 = P6;
    P6 = uVar17 & 0xfff7;
    Ram00feb0 = 0x96;
    return in_r4;
  case 0xf7:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xfb:
    param_4 = param_4 | 0x8000;
code_r0x0e0100:
    param_4 = param_4 | 0x8000;
code_r0x0e04c6:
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
    uVar17 = func_0x0001a4(param_4 | 0x8000);
    return uVar17;
  case 0xfc:
    uVar17 = SSCEIC;
    SSCEIC = uVar17 & 0xffbf;
    uVar17 = SSCCON;
    SSCCON = uVar17 & 0x7fff;
    Ram00feb4 = 0x17;
    uVar17 = SSCCON;
    SSCCON = uVar17 & 0xffc0 | 0x7f;
    uVar17 = SSCCON;
    SSCCON = uVar17 & 0xf0ff | 0xf000;
    uVar17 = SSCCON;
    SSCCON = uVar17 | 0x8000;
    uVar17 = SSCEIC;
    SSCEIC = uVar17 | 0x40;
    uVar17 = DAT_00fd98;
    DAT_00fd98 = uVar17 | 0x800;
    uVar17 = P8;
    P8 = uVar17 | 1;
    sVar14 = T1;
    do {
      sVar1 = T1;
    } while ((ushort)(sVar1 - sVar14) < 2);
    uVar17 = DAT_00fdaa;
    if (((uVar17 & 0x100) == 0) || (uVar17 = P3, (uVar17 & 0x100) != 0)) {
      uVar18 = DAT_00fdaa;
      uVar17 = DAT_00fdaa;
      uVar19 = DAT_00fdaa;
      DAT_00fdaa = uVar19 & 0xfeff | ((uVar17 & 0x80) >> 7) << 8;
      uVar18 = DAT_00fb4a;
      Ram00feb0 = uVar18;
    }
    else {
      uVar17 = v_ssc_job_flags;
      v_ssc_job_flags = uVar17 & 0xfeff;
      uVar17 = v_ssc_job_flags;
      v_ssc_job_flags = uVar17 | 1;
      uVar17 = P8;
      P8 = uVar17 & 0xfffe;
      uVar17 = DAT_00fd98;
      DAT_00fd98 = uVar17 & 0xf7ff;
    }
    return in_r4;
  case 0xfd:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xfe:
    cVar13 = SSCRB;
    if (cVar13 == cVar22) {
      if (&stack0x0000 == (undefined1 *)0xf505) {
        uVar17 = v_ssc_job_flags;
        v_ssc_job_flags = uVar17 & 0x7fff;
      }
    }
    else {
      uVar17 = v_ssc_job_flags;
      v_ssc_job_flags = uVar17 | 0x80;
      uVar17 = v_ssc_job_flags;
      v_ssc_job_flags = uVar17 & 0x7fff;
    }
    uVar17 = P6;
    P6 = uVar17 | 0x80;
    uVar17 = DAT_00fd98;
    DAT_00fd98 = uVar17 & 0xf7ff;
    return in_r4;
  }
  return in_r4;
}


/* ---- disassembly ----
0eb8c0  scxt 0xfe10,#0xfbea
0eb8c4  bfldh 0xff10,#0xf0,#0x70
0eb8c8  bfldh 0xff54,#0xf,#0x0
0eb8cc  movbz r2,0xf558
0eb8d0  mov r2,[r2+#0x4b40]
0eb8d4  jmpi cc_UC,[r2]
*/
