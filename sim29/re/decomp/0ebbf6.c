// inj_isr_cc1_cyl4 @ 0ebbf6  (22 bytes)

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Instruction at (ram,0x0ed6e7) overlaps instruction at (ram,0x0ed6e6)
    */
/* WARNING: Removing unreachable block (ram,0x0ee394) */
/* WARNING: Removing unreachable block (ram,0x0ee3a2) */
/* WARNING: Removing unreachable block (ram,0x0ee2d2) */
/* WARNING: Removing unreachable block (ram,0x0ee166) */
/* WARNING: Removing unreachable block (ram,0x0ee174) */
/* WARNING: Removing unreachable block (ram,0x0ee14c) */
/* WARNING: Removing unreachable block (ram,0x0ee37a) */
/* WARNING: Removing unreachable block (ram,0x0ec2e6) */
/* WARNING: Removing unreachable block (ram,0x0e5b90) */
/* WARNING: Removing unreachable block (ram,0x0e5b0a) */
/* WARNING: Removing unreachable block (ram,0x0e5c96) */
/* WARNING: Type propagation algorithm not settling */
/* vec 0x11 CC1IC (P2.1 active-low, bank 0xFBEA): injector firing-idx 2 (cyl 4, base tooth 27, state
   0xF559, cut 0xFDD2.2, 13-state tbl 0x90B5A) */

ushort inj_isr_cc1_cyl4(ushort param_1,ushort param_2,short param_3,ushort param_4,
                       ushort unaff_00000008)

{
  short sVar1;
  uint uVar2;
  uint uVar3;
  byte bVar4;
  ushort uVar5;
  short sVar6;
  ushort uVar7;
  undefined2 uVar8;
  undefined1 uVar9;
  undefined1 uVar10;
  byte bVar11;
  undefined1 *puVar12;
  undefined1 *puVar13;
  byte *pbVar14;
  char cVar15;
  ushort in_r1;
  short sVar16;
  byte bVar17;
  ushort in_r3;
  undefined1 uVar18;
  ushort uVar19;
  undefined2 uVar20;
  ushort in_r4;
  char cVar21;
  ushort in_r5;
  char cVar22;
  ushort unaff_r6;
  undefined1 *unaff_r7;
  ushort unaff_r8;
  short unaff_r9;
  undefined2 in_MDH;
  ushort uVar23;
  undefined2 in_MDL;
  ushort unaff_CP;
  undefined2 in_MDC;
  byte abStack_b03 [2815];
  undefined2 uStack_4;
  
  uVar19 = PSW;
  PSW = uVar19 & 0xfff | 0x7000;
  uVar19 = CCM0;
  CCM0 = uVar19 | 0xf0;
  uVar19 = *(ushort *)((uint3)DAT_00f559 + 0x90b5a);
  cVar22 = (char)in_r1;
  uVar18 = (undefined1)in_r4;
  cVar21 = (char)(in_r4 >> 8);
  cVar15 = (char)in_r5;
  bVar17 = (byte)&stack0xfffe;
  bVar11 = (byte)&stack0xfffe;
  switch(DAT_00f559) {
  case 0:
    uVar19 = DAT_00fda4;
    DAT_00fda4 = uVar19 & 0xfffe;
    uVar19 = DAT_00fda4;
    DAT_00fda4 = uVar19 & 0xfffd;
    bVar17 = v_inj_start_tooth + 0x1b;
    if (0x48 < bVar17) {
      bVar17 = v_inj_start_tooth - 0x2d;
    }
    CC1 = (ushort)bVar17;
    uVar19 = CCM0;
    CCM0 = uVar19 & 0xff9f | 0xf0;
    cVar15 = T0._0_1_;
    bVar17 = -('\x1b' - cVar15);
    if ((char)bVar17 < '\0') {
      bVar17 = bVar17 + 0x48;
    }
    if (v_inj_start_tooth <= bVar17) {
      uVar19 = CC1IC;
      CC1IC = uVar19 | 0x80;
    }
    DAT_00f559 = 2;
    break;
  case 1:
    do {
      uVar19 = *(ushort *)((uint3)((ushort)unaff_r7 & 0x3fff) + 0xf0000);
      uVar19 = *(short *)((uint3)(*(ushort *)((uint3)((ushort)unaff_r7 & 0x3fff) + 0xf0000) & 0x3fff
                                 ) + 0xf0000) << 0xd |
               *(ushort *)((uint3)(uVar19 & 0x3fff) + 0xf0000) >> 3 |
               *(short *)((uint3)(uVar19 + 2 & 0x3fff) + 0xf0000) << 0xd;
      while( true ) {
        *(ushort *)((uint3)(unaff_r8 + 2 & 0x3fff) + 0xf0000) = uVar19;
        if ((*(ushort *)
              ((uint3)(*(short *)((uint3)((ushort)unaff_r7 & 0x3fff) + 0xf0000) + 2U & 0x3fff) +
              0xf0000) & 0x8000) == 0) {
          uVar19 = 0;
        }
        else {
          uVar19 = *(short *)((uint3)(*(ushort *)((uint3)((ushort)unaff_r7 & 0x3fff) + 0xf0000) &
                                     0x3fff) + 0xf0000) << 0xb |
                   (*(ushort *)
                     ((uint3)(*(ushort *)((uint3)((ushort)unaff_r7 & 0x3fff) + 0xf0000) & 0x3fff) +
                     0xf0000) & 0x1fff) >> 5;
        }
        *(ushort *)((uint3)(unaff_r8 + 4 & 0x3fff) + 0xf0000) = uVar19;
        *(byte *)((uint3)(unaff_r8 + 6 & 0x3fff) + 0xf0000) =
             (*(char *)((uint3)(unaff_CP + 5 & 0x3fff) + 0xf0000) << 2 |
              (byte)(((short)(*(byte *)((uint3)(in_r1 & 0x3fff) + 0xf0000) & 2) >> 1) << 1) |
             (byte)((ushort)*(undefined2 *)
                             ((uint3)(*(short *)((uint3)((ushort)unaff_r7 & 0x3fff) + 0xf0000) + 2U
                                     & 0x3fff) + 0xf0000) >> 0xf)) << 2;
        uVar19 = unaff_r6;
        uVar23 = unaff_r8;
        while( true ) {
          can_memcpy_thunk(uVar23 + 7,&stack0x0000,8);
          bVar17 = (char)uVar19 + 1;
          unaff_r6 = (ushort)bVar17;
          unaff_r8 = uVar23 + 0x10;
          if (0xf < bVar17) {
            DAT_0f2f00 = DAT_0f2f00 & 0xfffe;
            return DAT_0f2f00;
          }
          if ((unaff_00000008 >> (uVar19 & 0xff) & 1) != 0) break;
          if (bVar17 == 1) {
            *(undefined2 *)((uint3)(unaff_r8 & 0x3fff) + 0xf0000) = 0x55a5;
            *(undefined1 *)((uint3)(uVar23 + 0x16 & 0x3fff) + 0xf0000) = 8;
          }
          else {
            *(undefined2 *)((uint3)(unaff_r8 & 0x3fff) + 0xf0000) = 0x5555;
            *(undefined1 *)((uint3)(uVar23 + 0x16 & 0x3fff) + 0xf0000) = 0;
          }
          *(undefined2 *)((uint3)(uVar23 + 0x12 & 0x3fff) + 0xf0000) = 0xffff;
          *(undefined2 *)((uint3)(uVar23 + 0x14 & 0x3fff) + 0xf0000) = 0xffff;
          uVar19 = unaff_r6;
          uVar23 = unaff_r8;
        }
        unaff_r7 = *(undefined1 **)((uint3)bVar17 * 2 + 0x90698);
        unaff_CP = *(ushort *)((uint3)((ushort)(unaff_r7 + 4) & 0x3fff) + 0xf0000);
        in_r1 = unaff_CP + 1;
        if ((*(byte *)((uint3)(in_r1 & 0x3fff) + 0xf0000) & 2) == 2) {
          if (((*(char *)((uint3)((ushort)(unaff_r7 + 7) & 0x3fff) + 0xf0000) == '\0') &&
              (*(char *)((uint3)*(byte *)((uint3)(unaff_CP & 0x3fff) + 0xf0000) + 0x906b8) == -1))
             && (*(short *)((uint3)(unaff_CP + 10 & 0x3fff) + 0xf0000) == 0 &&
                 *(short *)((uint3)(unaff_CP + 0xc & 0x3fff) + 0xf0000) == 0)) {
            uVar20 = 0x5595;
          }
          else {
            uVar20 = 0x55a5;
          }
        }
        else {
          uVar20 = 0x5599;
        }
        *(undefined2 *)((uint3)(unaff_r8 & 0x3fff) + 0xf0000) = uVar20;
        if ((*(ushort *)
              ((uint3)(*(short *)((uint3)((ushort)unaff_r7 & 0x3fff) + 0xf0000) + 2U & 0x3fff) +
              0xf0000) & 0x8000) == 0) break;
        uVar19 = (*(ushort *)
                   ((uint3)(*(short *)((uint3)((ushort)unaff_r7 & 0x3fff) + 0xf0000) + 2U & 0x3fff)
                   + 0xf0000) & 0x1fff) >> 5 |
                 *(short *)((uint3)(*(short *)((uint3)((ushort)unaff_r7 & 0x3fff) + 0xf0000) + 2U &
                                   0x3fff) + 0xf0000) << 0xb |
                 (*(ushort *)
                   ((uint3)(*(ushort *)((uint3)((ushort)unaff_r7 & 0x3fff) + 0xf0000) & 0x3fff) +
                   0xf0000) & 0xe000) >> 5;
      }
    } while( true );
  case 2:
    puVar12 = (undefined1 *)v_inj_skip_pattern;
    uVar19 = DAT_00f8fe;
    if (puVar12 != (undefined1 *)uVar19) {
      if (((ushort)puVar12 & 0x8000) != 0) {
        puVar12 = (undefined1 *)((ushort)puVar12 & 0x7fff);
        v_inj_skip_pattern = puVar12;
        v_inj_skip_rot = 8;
      }
      DAT_00f8fe = puVar12;
    }
    uVar23 = v_inj_skip_rot;
    uVar19 = uVar23 >> 1;
    if (1 < (uVar23 & 1)) {
      uVar19 = uVar19 | 8;
    }
    v_inj_skip_rot = uVar19;
    uVar19 = DAT_00fda2;
    if (((uVar19 & 0x200) != 0) || (uVar19 = DAT_00f8fe, (uVar23 & uVar19) != 0)) {
      DAT_00f559 = 0;
      return in_r4;
    }
    DAT_00f559 = 4;
  case 4:
    uVar19 = Ram00fdd2;
    if ((uVar19 & 4) == 0) {
      uVar19 = v_inj_fired_flags;
      v_inj_fired_flags = uVar19 | 4;
      uVar19 = DAT_00fda2;
      if ((uVar19 & 0x100) == 0) {
        uVar23 = v_inj_pulse_req;
        uVar5 = Ram00f8ee;
        uVar19 = uVar23 + uVar5;
        if (CARRY2(uVar23,uVar5)) {
          uVar19 = 0xffff;
        }
        sVar16 = DAT_00f8e4;
        *(undefined2 *)(sVar16 + -2) = in_MDC;
        *(undefined2 *)(sVar16 + -4) = in_MDH;
        *(undefined2 *)(sVar16 + -6) = in_MDL;
        uVar2 = (uint)(sVar16 - 6) * (uint)uVar19;
        if (uVar2 < 0x10000000) {
          puVar12 = (undefined1 *)((short)(uVar2 >> 0x10) << 4 | (ushort)uVar2 >> 0xc);
        }
        else {
          puVar12 = (undefined1 *)0xffff;
        }
        uVar19 = v_inj_dead_time;
        puVar13 = puVar12 + uVar19;
        if (CARRY2((ushort)puVar12,uVar19)) {
          puVar13 = (undefined1 *)0xffff;
        }
        Ram00f8f6 = (ushort)puVar13 >> 1;
        __atomic(2);
        uVar19 = P2;
        P2 = uVar19 & 0xfffd;
        uVar20 = T1;
        CC1 = uVar20;
        sVar16 = CC1;
        CC1 = puVar13 + sVar16;
        uVar19 = CCM0;
        CCM0 = uVar19 & 0xff2f | 0xf0;
        if (((ushort)puVar13 & 0x8000) == 0) {
          sVar16 = T1;
          sVar1 = CC1;
          if ((sVar16 - sVar1 & 0x8000U) == 0) {
            uVar19 = CCM0;
            CCM0 = uVar19 | 0xf0;
            uVar19 = P2;
            P2 = uVar19 | 2;
            uVar19 = CC1IC;
            CC1IC = uVar19 | 0x80;
          }
        }
        DAT_00f559 = 6;
      }
      else {
        uVar23 = DAT_00f8de;
        uVar5 = v_inj_dead_time;
        uVar19 = uVar23 + (uVar5 >> 1);
        if (CARRY2(uVar23,uVar5 >> 1)) {
          uVar19 = 0xffff;
        }
        Ram00f8f6 = uVar19;
        if (uVar19 < 0x8000) {
          DAT_00f904 = 0;
          __atomic(3);
          sVar16 = T1;
          CC1 = uVar19 * 2 + sVar16;
          uVar19 = P2;
          P2 = uVar19 & 0xfffd;
          uVar19 = CCM0;
          CCM0 = uVar19 & 0xff2f | 0xf0;
          DAT_00f559 = 0x18;
        }
        else {
          DAT_00f904 = uVar19 + 0x8800;
          __atomic(3);
          sVar16 = T1;
          CC1 = sVar16 + -0x1000;
          uVar19 = P2;
          P2 = uVar19 & 0xfffd;
          uVar19 = CCM0;
          CCM0 = uVar19 & 0xff1f | 0xf0;
          DAT_00f559 = 0x14;
        }
      }
    }
    break;
  case 3:
    return in_r4;
  case 5:
    goto code_r0x0e14bc;
  case 6:
  case 8:
    uVar19 = P2;
    P2 = uVar19 | 2;
    uVar19 = DAT_00fda4;
    if ((uVar19 & 1) != 0) {
      uVar19 = CC1IC;
      CC1IC = uVar19 | 0x80;
      DAT_00f559 = 0;
      return in_r4;
    }
    uVar19 = DAT_00fda4;
    if ((uVar19 & 2) != 0) {
      CC1 = 0x1b;
      uVar19 = CCM0;
      CCM0 = uVar19 & 0xff9f | 0xf0;
      cVar15 = T0._0_1_;
      bVar17 = -('\x03' - cVar15);
      if ((char)bVar17 < '\0') {
        bVar17 = bVar17 + 0x48;
      }
      if (0x17 < bVar17) {
        uVar19 = CC1IC;
        CC1IC = uVar19 | 0x80;
        DAT_00f559 = 0;
        return in_r4;
      }
      DAT_00f559 = 0;
      return in_r4;
    }
    uVar23 = v_inj_pulse_req;
    uVar19 = uVar23 - unaff_r6;
    if (uVar19 != 0 && unaff_r6 <= uVar23) {
      uVar23 = DAT_00f8da;
      uVar5 = DAT_00f8da;
      if (uVar19 != uVar5 && uVar23 <= uVar19) {
        uVar20 = v_inj_pulse_req;
        __atomic(2);
        uVar23 = P2;
        P2 = uVar23 & 0xfffd;
        uVar20 = T1;
        CC1 = uVar20;
        sVar16 = CC1;
        CC1 = sVar16 + uVar19;
        uVar23 = CCM0;
        CCM0 = uVar23 & 0xff2f | 0xf0;
        if ((uVar19 & 0x8000) != 0) {
          DAT_00f559 = 8;
          return in_r4;
        }
        sVar16 = T1;
        sVar1 = CC1;
        if ((sVar16 - sVar1 & 0x8000U) == 0) {
          uVar19 = CCM0;
          CCM0 = uVar19 | 0xf0;
          uVar19 = P2;
          P2 = uVar19 | 2;
          uVar19 = CC1IC;
          CC1IC = uVar19 | 0x80;
          DAT_00f559 = 8;
          return in_r4;
        }
        DAT_00f559 = 8;
        return in_r4;
      }
    }
    DAT_00f559 = 0xc;
  case 0xc:
  case 0x12:
    break;
  case 7:
    goto code_r0x0e14be;
  case 9:
    uVar23 = Ram00ffa8;
    if ((uVar23 & 1) == 0) {
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
    uVar23 = Ram00ffa8;
    Ram00ffa8 = uVar23 & 0xfffe;
    bVar17 = DAT_00f842._1_1_;
    DAT_00f842._1_1_ = bVar17 - (byte)uVar19;
    uVar23 = DAT_00fd96;
    DAT_00fd96 = uVar23 | 0x100;
    DAT_00f7cc = 0x3c;
    v_sched_q3_head = v_sched_q3_head + 1 & 0x1f;
    sRam0f083d = (sRam0f083d - in_r4) - (ushort)(bVar17 < (byte)uVar19);
    return 0x3c;
  case 10:
    bVar17 = v_inj_prime_mask;
    v_inj_prime_mask = bVar17 & 0xfb;
    uVar19 = DAT_00f8d8;
    uVar23 = v_inj_dead_time;
    puVar12 = (undefined1 *)(uVar19 + (uVar23 >> 2));
    if (CARRY2(uVar19,uVar23 >> 2)) {
      puVar12 = (undefined1 *)0xffff;
    }
    if ((undefined1 *)((short)&DAT_0f3ffe + 1U) < puVar12) {
      DAT_00f904 = puVar12 + -0x3c00;
      __atomic(3);
      sVar16 = T1;
      CC1 = sVar16 + -0x1000;
      uVar19 = P2;
      P2 = uVar19 & 0xfffd;
      uVar19 = CCM0;
      CCM0 = uVar19 & 0xff1f | 0xf0;
      DAT_00f559 = 0x16;
    }
    else {
      DAT_00f904 = 0;
      __atomic(3);
      sVar16 = T1;
      CC1 = (short)puVar12 * 4 + sVar16;
      uVar19 = P2;
      P2 = uVar19 & 0xfffd;
      uVar19 = CCM0;
      CCM0 = uVar19 & 0xff2f | 0xf0;
      DAT_00f559 = 0x10;
    }
    break;
  case 0xb:
  case 0x11:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xd:
    goto code_r0x0e0ebe;
  case 0xe:
    uVar19 = P2;
    P2 = uVar19 | 2;
    break;
  case 0xf:
    if (in_r3 == 0xff00) {
      uVar19 = DAT_00fb82;
    }
    else {
      uVar19 = DAT_00fb82;
      in_r4 = DAT_00fb86;
      if (in_r3 < uVar19) {
        uVar19 = in_r3;
      }
    }
    sVar1 = CC11;
    sVar16 = CC11;
    CC11 = sVar16 + uVar19;
    uVar23 = CCM2;
    CCM2 = uVar23 & 0xfff | 0xe000;
    sVar16 = T1;
    if (uVar19 <= (ushort)(sVar16 - sVar1)) {
      __atomic(1);
      uVar19 = CC11IC;
      CC11IC = uVar19 & 0xff37 | 0xff;
    }
    return in_r4;
  case 0x10:
    uVar19 = P2;
    P2 = uVar19 | 2;
    DAT_00f904 = 0;
    DAT_00f559 = 0x12;
    break;
  case 0x13:
    return in_r4;
  case 0x14:
    uVar19 = DAT_00f904;
    sVar16 = CC1;
    if (uVar19 < 0x8000) {
      DAT_00f904 = 0;
      CC1 = uVar19 * 2 + sVar16;
      uVar19 = CCM0;
      CCM0 = uVar19 & 0xff2f | 0xf0;
      DAT_00f559 = 0x18;
    }
    else {
      DAT_00f904 = uVar19 + 0x8800;
      CC1 = sVar16 + -0x1000;
      uVar19 = CCM0;
      CCM0 = uVar19 & 0xff1f | 0xf0;
    }
    break;
  case 0x15:
    goto code_r0x0edebe;
  case 0x16:
    uVar19 = DAT_00f904;
    sVar16 = CC1;
    if (uVar19 < 0x4000) {
      DAT_00f904 = 0;
      CC1 = uVar19 * 4 + sVar16;
      uVar19 = CCM0;
      CCM0 = uVar19 & 0xff2f | 0xf0;
      DAT_00f559 = 0x10;
    }
    else {
      DAT_00f904 = uVar19 + 0xc400;
      CC1 = sVar16 + -0x1000;
      uVar19 = CCM0;
      CCM0 = uVar19 & 0xff1f | 0xf0;
    }
    break;
  case 0x17:
    goto code_r0x0e1ebe;
  case 0x18:
    DAT_00f904 = 0;
    uVar19 = P2;
    P2 = uVar19 | 2;
    uVar19 = CC1IC;
    CC1IC = uVar19 & 0xff7f;
    break;
  case 0x19:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x1a:
    uVar19 = DAT_00fda4;
    DAT_00fda4 = uVar19 & 0xfffb;
    uVar19 = DAT_00fda4;
    DAT_00fda4 = uVar19 & 0xfff7;
    bVar17 = v_inj_start_tooth + 0x2d;
    if (0x48 < bVar17) {
      bVar17 = v_inj_start_tooth - 0x1b;
    }
    CC4 = (ushort)bVar17;
    uVar19 = CCM1;
    CCM1 = uVar19 & 0xfff9 | 0xf;
    cVar15 = T0._0_1_;
    bVar17 = -('-' - cVar15);
    if ((char)bVar17 < '\0') {
      bVar17 = bVar17 + 0x48;
    }
    if (v_inj_start_tooth <= bVar17) {
      uVar19 = CC4IC;
      CC4IC = uVar19 | 0x80;
    }
    DAT_00f55a = 2;
    return in_r4;
  case 0x1b:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x1c:
    puVar12 = (undefined1 *)v_inj_skip_pattern;
    uVar19 = DAT_00f8fe;
    if (puVar12 != (undefined1 *)uVar19) {
      if (((ushort)puVar12 & 0x8000) != 0) {
        puVar12 = (undefined1 *)((ushort)puVar12 & 0x7fff);
        v_inj_skip_pattern = puVar12;
        v_inj_skip_rot = 8;
      }
      DAT_00f8fe = puVar12;
    }
    uVar23 = v_inj_skip_rot;
    uVar19 = uVar23 >> 1;
    if (1 < (uVar23 & 1)) {
      uVar19 = uVar19 | 8;
    }
    v_inj_skip_rot = uVar19;
    uVar19 = DAT_00fda2;
    if (((uVar19 & 0x200) != 0) || (uVar19 = DAT_00f8fe, (uVar23 & uVar19) != 0)) {
      DAT_00f55a = 0;
      return in_r4;
    }
    DAT_00f55a = 4;
  case 0x1e:
    uVar19 = Ram00fdd2;
    if ((uVar19 & 8) != 0) {
      return in_r4;
    }
    uVar19 = v_inj_fired_flags;
    v_inj_fired_flags = uVar19 | 8;
    uVar19 = DAT_00fda2;
    if ((uVar19 & 0x100) == 0) {
      uVar23 = v_inj_pulse_req;
      uVar5 = Ram00f8f0;
      uVar19 = uVar23 + uVar5;
      if (CARRY2(uVar23,uVar5)) {
        uVar19 = 0xffff;
      }
      sVar16 = DAT_00f8e6;
      *(undefined2 *)(sVar16 + -2) = in_MDC;
      *(undefined2 *)(sVar16 + -4) = in_MDH;
      *(undefined2 *)(sVar16 + -6) = in_MDL;
      uVar2 = (uint)(sVar16 - 6) * (uint)uVar19;
      if (uVar2 < 0x10000000) {
        puVar12 = (undefined1 *)((short)(uVar2 >> 0x10) << 4 | (ushort)uVar2 >> 0xc);
      }
      else {
        puVar12 = (undefined1 *)0xffff;
      }
      uVar19 = v_inj_dead_time;
      puVar13 = puVar12 + uVar19;
      if (CARRY2((ushort)puVar12,uVar19)) {
        puVar13 = (undefined1 *)0xffff;
      }
      Ram00f8f8 = (ushort)puVar13 >> 1;
      __atomic(2);
      uVar19 = P2;
      P2 = uVar19 & 0xffef;
      uVar20 = T1;
      CC4 = uVar20;
      sVar16 = CC4;
      CC4 = puVar13 + sVar16;
      uVar19 = CCM1;
      CCM1 = uVar19 & 0xfff2 | 0xf;
      if (((ushort)puVar13 & 0x8000) == 0) {
        sVar16 = T1;
        sVar1 = CC4;
        if ((sVar16 - sVar1 & 0x8000U) == 0) {
          uVar19 = CCM1;
          CCM1 = uVar19 | 0xf;
          uVar19 = P2;
          P2 = uVar19 | 0x10;
          uVar19 = CC4IC;
          CC4IC = uVar19 | 0x80;
        }
      }
      DAT_00f55a = 6;
      return in_r4;
    }
    uVar23 = DAT_00f8de;
    uVar5 = v_inj_dead_time;
    uVar19 = uVar23 + (uVar5 >> 1);
    if (CARRY2(uVar23,uVar5 >> 1)) {
      uVar19 = 0xffff;
    }
    Ram00f8f8 = uVar19;
    if (0x7fff < uVar19) {
      DAT_00f906 = uVar19 + 0x8800;
      __atomic(3);
      sVar16 = T1;
      CC4 = sVar16 + -0x1000;
      uVar19 = P2;
      P2 = uVar19 & 0xffef;
      uVar19 = CCM1;
      CCM1 = uVar19 & 0xfff1 | 0xf;
      DAT_00f55a = 0x14;
      return in_r4;
    }
    DAT_00f906 = 0;
    __atomic(3);
    sVar16 = T1;
    CC4 = uVar19 * 2 + sVar16;
    uVar19 = P2;
    P2 = uVar19 & 0xffef;
    uVar19 = CCM1;
    CCM1 = uVar19 & 0xfff2 | 0xf;
    DAT_00f55a = 0x18;
    return in_r4;
  case 0x1d:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x1f:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x20:
  case 0x22:
    uVar19 = P2;
    P2 = uVar19 | 0x10;
    uVar19 = DAT_00fda4;
    if ((uVar19 & 4) != 0) {
      uVar19 = CC4IC;
      CC4IC = uVar19 | 0x80;
      DAT_00f55a = 0;
      return in_r4;
    }
    uVar19 = DAT_00fda4;
    if ((uVar19 & 8) != 0) {
      CC4 = 0x2d;
      uVar19 = CCM1;
      CCM1 = uVar19 & 0xfff9 | 0xf;
      cVar15 = T0._0_1_;
      bVar17 = -('\x15' - cVar15);
      if ((char)bVar17 < '\0') {
        bVar17 = bVar17 + 0x48;
      }
      if (0x17 < bVar17) {
        uVar19 = CC4IC;
        CC4IC = uVar19 | 0x80;
        DAT_00f55a = 0;
        return in_r4;
      }
      DAT_00f55a = 0;
      return in_r4;
    }
    puVar12 = (undefined1 *)v_inj_pulse_req;
    uVar19 = (short)puVar12 - (short)unaff_r7;
    if (uVar19 != 0 && unaff_r7 <= puVar12) {
      uVar23 = DAT_00f8da;
      uVar5 = DAT_00f8da;
      if (uVar19 != uVar5 && uVar23 <= uVar19) {
        uVar20 = v_inj_pulse_req;
        __atomic(2);
        uVar23 = P2;
        P2 = uVar23 & 0xffef;
        uVar20 = T1;
        CC4 = uVar20;
        sVar16 = CC4;
        CC4 = sVar16 + uVar19;
        uVar23 = CCM1;
        CCM1 = uVar23 & 0xfff2 | 0xf;
        if ((uVar19 & 0x8000) != 0) {
          DAT_00f55a = 8;
          return in_r4;
        }
        sVar16 = T1;
        sVar1 = CC4;
        if ((sVar16 - sVar1 & 0x8000U) == 0) {
          uVar19 = CCM1;
          CCM1 = uVar19 | 0xf;
          uVar19 = P2;
          P2 = uVar19 | 0x10;
          uVar19 = CC4IC;
          CC4IC = uVar19 | 0x80;
          DAT_00f55a = 8;
          return in_r4;
        }
        DAT_00f55a = 8;
        return in_r4;
      }
    }
    DAT_00f55a = 0xc;
    return in_r4;
  case 0x21:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x23:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x24:
    bVar17 = v_inj_prime_mask;
    v_inj_prime_mask = bVar17 & 0xf7;
    uVar19 = DAT_00f8d8;
    uVar23 = v_inj_dead_time;
    puVar12 = (undefined1 *)(uVar19 + (uVar23 >> 2));
    if (CARRY2(uVar19,uVar23 >> 2)) {
      puVar12 = (undefined1 *)0xffff;
    }
    if ((undefined1 *)((short)&DAT_0f3ffe + 1U) < puVar12) {
      DAT_00f906 = puVar12 + -0x3c00;
      __atomic(3);
      sVar16 = T1;
      CC4 = sVar16 + -0x1000;
      uVar19 = P2;
      P2 = uVar19 & 0xffef;
      uVar19 = CCM1;
      CCM1 = uVar19 & 0xfff1 | 0xf;
      DAT_00f55a = 0x16;
      return in_r4;
    }
    DAT_00f906 = 0;
    __atomic(3);
    sVar16 = T1;
    CC4 = (short)puVar12 * 4 + sVar16;
    uVar19 = P2;
    P2 = uVar19 & 0xffef;
    uVar19 = CCM1;
    CCM1 = uVar19 & 0xfff2 | 0xf;
    DAT_00f55a = 0x10;
    return in_r4;
  case 0x25:
                    /* WARNING: Could not recover jumptable at 0x0ed4c4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    uVar19 = (*(code *)((uint3)*(ushort *)((uint3)in_r1 + 0x90bf6) | 0xe0000))();
    return uVar19;
  case 0x26:
  case 0x2c:
    return in_r4;
  case 0x27:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x28:
    uVar19 = P2;
    P2 = uVar19 | 0x10;
    return in_r4;
  case 0x29:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x2a:
    uVar19 = P2;
    P2 = uVar19 | 0x10;
    DAT_00f906 = 0;
    DAT_00f55a = 0x12;
    return in_r4;
  case 0x2b:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x2d:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x2e:
    uVar19 = DAT_00f906;
    sVar16 = CC4;
    if (0x7fff < uVar19) {
      DAT_00f906 = uVar19 + 0x8800;
      CC4 = sVar16 + -0x1000;
      uVar19 = CCM1;
      CCM1 = uVar19 & 0xfff1 | 0xf;
      return in_r4;
    }
    DAT_00f906 = 0;
    CC4 = uVar19 * 2 + sVar16;
    uVar19 = CCM1;
    CCM1 = uVar19 & 0xfff2 | 0xf;
    DAT_00f55a = 0x18;
    return in_r4;
  case 0x2f:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x30:
    uVar19 = DAT_00f906;
    sVar16 = CC4;
    if (0x3fff < uVar19) {
      DAT_00f906 = uVar19 + 0xc400;
      CC4 = sVar16 + -0x1000;
      uVar19 = CCM1;
      CCM1 = uVar19 & 0xfff1 | 0xf;
      return in_r4;
    }
    DAT_00f906 = 0;
    CC4 = uVar19 * 4 + sVar16;
    uVar19 = CCM1;
    CCM1 = uVar19 & 0xfff2 | 0xf;
    DAT_00f55a = 0x10;
    return in_r4;
  case 0x31:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x32:
    DAT_00f906 = 0;
    uVar19 = P2;
    P2 = uVar19 | 0x10;
    uVar19 = CC4IC;
    CC4IC = uVar19 & 0xff7f;
    return in_r4;
  case 0x33:
    DAT_00e3e8 = 0;
  case 0x41:
  case 0x43:
  case 0x49:
  case 0x4b:
    DAT_00e3e9 = 0;
    DAT_00e3ea = 0;
    DAT_00e3eb = 0;
    DAT_00e3ec = 0;
    DAT_00e3ed = 0;
    DAT_00e3ee = 0;
    v_wdm_state = 0xcf;
LAB_0e759a:
    bVar17 = v_wdm_srst_cnt;
    if ((bVar17 != 0) && (bVar17 < 8)) {
      cVar15 = DAT_00e3e3;
      if (cVar15 == -1) {
        uVar19 = v_crc_flags;
        if ((((uVar19 & 0x20) != 0) && (uVar19 = v_crc_flags, (uVar19 & 1) != 0)) &&
           (uVar19 = v_crc_flags, (uVar19 & 0x400) != 0)) {
          DAT_00e3e3 = 0;
          cVar15 = v_wdm_srst_cnt;
          v_wdm_srst_cnt = cVar15 + -1;
          uVar18 = v_wdm_srst_cnt;
          sys_pair8_write(0xe7d7,0xe7db,uVar18);
        }
      }
      else {
        cVar15 = DAT_00e3e3;
        DAT_00e3e3 = cVar15 + '\x01';
      }
    }
    cVar15 = v_wdm_state;
    if (cVar15 == ';') {
      uVar19 = v_mon_wdm_flags;
      v_mon_wdm_flags = uVar19 & 0xfffb;
      DAT_00e3e7 = 0x3b;
      uVar18 = v_wdm_last_fault;
      DAT_00e3e8 = uVar18;
      uVar18 = v_wdm_srst_cnt;
      DAT_00e3e9 = uVar18;
      cVar15 = DAT_00e3e6;
      if (cVar15 != -1) {
        DAT_00e3e6 = cVar15 + '\x01';
      }
      DAT_00e3eb = 0;
      DAT_00e3ec = 0;
      DAT_00e3ed = 0;
      DAT_00e3ee = 0;
    }
LAB_0e76de:
    uVar19 = DAT_00c0b6;
    if (((uVar19 & 0x1e) != 0) || (uVar19 = DAT_00c0b8, (uVar19 & 0x1e) != 0)) {
      sys_wdm_fault_reset(0xb);
    }
    uVar19 = v_mon_wdm_flags;
    if ((uVar19 & 0x20) != 0) {
      sys_wdm_fault_reset(10);
    }
    uVar19 = v_mon_wdm_flags;
    if (((uVar19 & 0x80) != 0) || (uVar19 = v_mon_cpl_bits_b, (uVar19 & 0x4000) == 0)) {
      sys_wdm_fault_reset(9);
    }
    bVar17 = v_wdm_srst_cnt;
    if (bVar17 < 2) {
      uVar19 = v_mon_wdm_flags;
      if ((uVar19 & 1) == 0) {
        uVar19 = v_mon_wdm_flags;
        v_mon_wdm_flags = uVar19 & 0xffef;
      }
    }
    else if (bVar17 < 8) {
      bVar17 = DAT_00e3e4;
      if (bVar17 < 0x33) {
        DAT_00e3e4 = bVar17 + 1;
        uVar19 = v_mon_wdm_flags;
        v_mon_wdm_flags = uVar19 | 0x10;
      }
      else {
        uVar19 = v_mon_wdm_flags;
        if ((uVar19 & 1) == 0) {
          uVar19 = v_mon_wdm_flags;
          v_mon_wdm_flags = uVar19 & 0xffef;
        }
      }
    }
    else {
      uVar19 = v_mon_wdm_flags;
      v_mon_wdm_flags = uVar19 | 8;
    }
    uVar18 = sys_wdm_frame_xor(0xe3e7);
    DAT_00e3ef = uVar18;
    uVar19 = sys_wdm_spi_kick();
    return uVar19;
  default:
    goto LAB_0ec670;
  case 0x35:
    return in_r4;
  case 0x36:
  case 0x38:
code_r0x0ec544:
    cVar15 = T0._0_1_;
    bVar17 = cVar15 - 0x3f;
    if ((char)bVar17 < '\0') {
      bVar17 = cVar15 + 9;
    }
    if (bVar17 < 0x3d) {
      uVar19 = CCM1;
      CCM1 = uVar19 | 0xf0;
      bVar17 = v_inj_start_tooth + 0x3f;
      if (0x48 < bVar17) {
        bVar17 = v_inj_start_tooth - 9;
      }
      CC5 = (ushort)bVar17;
      uVar19 = CC5IC;
      CC5IC = uVar19 & 0xff7f;
      uVar19 = CCM1;
      CCM1 = uVar19 & 0xff9f | 0xf0;
      cVar15 = T0._0_1_;
      bVar17 = -('?' - cVar15);
      if ((char)bVar17 < '\0') {
        bVar17 = bVar17 + 0x48;
      }
      if (v_inj_start_tooth <= bVar17) {
        uVar19 = CC5IC;
        CC5IC = uVar19 | 0x80;
      }
    }
    else {
      v_inj_cyl_state = 0;
    }
    goto LAB_0ec670;
  case 0x37:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x39:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x3a:
    uVar19 = DAT_00fda2;
    if ((uVar19 & 0x2000) != 0) {
      uVar20 = T0;
      bVar17 = (char)uVar20 - 0x27;
      if ((char)bVar17 < '\0') {
        bVar17 = (char)uVar20 + 0x21;
      }
      uVar19 = DAT_00fda2;
      if (((uVar19 & 0x1000) != 0) || (0x17 < bVar17)) {
        uVar19 = DAT_00fda2;
        DAT_00fda2 = uVar19 | 0x1000;
        if (v_inj_start_tooth <= (byte)(bVar17 - 0x18)) {
          uVar19 = CCM1;
          CCM1 = uVar19 | 0xf0;
          uVar19 = CC5IC;
          CC5IC = uVar19 | 0x80;
          goto LAB_0ec670;
        }
      }
    }
  case 0x3c:
    uVar19 = v_inj_pulse_req;
    uVar23 = v_inj_pulse_req;
    if (in_r4 != uVar23 && uVar19 <= in_r4) {
      __atomic(2);
      uVar19 = CCM1;
      CCM1 = uVar19 | 0xf0;
      sVar16 = T1;
      uVar19 = CC5IC;
      if ((uVar19 & 0x80) == 0) {
        uVar19 = P2;
        P2 = uVar19 & 0xffdf;
        sVar1 = CC5;
        CC5 = sVar1 - sVar16;
        sVar6 = v_inj_pulse_req;
        uVar19 = CC5;
        sVar1 = uVar19 - (in_r4 - sVar6);
        CC5 = sVar1;
        if (sVar1 == 0 || uVar19 < in_r4 - sVar6) {
          sVar16 = CC5;
          in_r4 = in_r4 - sVar16;
          uVar19 = P2;
          P2 = uVar19 | 0x20;
          uVar19 = CC5IC;
          CC5IC = uVar19 | 0x80;
        }
        else {
          in_r4 = v_inj_pulse_req;
          uVar19 = CC5;
          sVar1 = CC5;
          CC5 = sVar1 + sVar16;
          uVar23 = CCM1;
          CCM1 = uVar23 & 0xff2f | 0xf0;
          if ((uVar19 & 0x8000) == 0) {
            sVar1 = CC5;
            sVar16 = T1;
            if ((sVar1 == sVar16) || (sVar1 - sVar16 < 0)) {
              uVar19 = CCM1;
              CCM1 = uVar19 | 0xf0;
              uVar19 = P2;
              P2 = uVar19 | 0x20;
              uVar19 = CC5IC;
              CC5IC = uVar19 | 0x80;
            }
          }
        }
      }
    }
    goto LAB_0ec670;
  case 0x3b:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x3d:
  case 0x47:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x3f:
    goto code_r0x0e26c6;
  case 0x40:
    uVar23 = v_inj_pulse_req;
    uVar19 = uVar23 - in_r4;
    if (uVar19 != 0 && in_r4 <= uVar23) {
      uVar23 = DAT_00f8da;
      uVar5 = DAT_00f8da;
      if (uVar19 != uVar5 && uVar23 <= uVar19) {
        v_inj_cyl_state = 8;
        in_r4 = v_inj_pulse_req;
        uVar23 = v_inj_dead_time;
        puVar12 = (undefined1 *)(uVar19 + uVar23);
        if (CARRY2(uVar19,uVar23)) {
          puVar12 = (undefined1 *)0xffff;
        }
        __atomic(2);
        uVar19 = P2;
        P2 = uVar19 & 0xffdf;
        uVar20 = T1;
        CC5 = uVar20;
        sVar16 = CC5;
        CC5 = puVar12 + sVar16;
        uVar19 = CCM1;
        CCM1 = uVar19 & 0xff2f | 0xf0;
        if (((ushort)puVar12 & 0x8000) == 0) {
          sVar16 = T1;
          sVar1 = CC5;
          if ((sVar16 - sVar1 & 0x8000U) == 0) {
            uVar19 = CCM1;
            CCM1 = uVar19 | 0xf0;
            uVar19 = P2;
            P2 = uVar19 | 0x20;
            uVar19 = CC5IC;
            CC5IC = uVar19 | 0x80;
          }
        }
      }
    }
    goto LAB_0ec670;
  case 0x45:
    goto code_r0x0e1cc6;
  case 0x46:
    uVar20 = DAT_00fda2;
    uVar8 = DAT_00fda2;
    if ((bool)(((byte)((ushort)uVar20 >> 8) & 0x20 & (byte)((ushort)uVar8 >> 8) & 0x20) >> 5)) {
      uVar20 = T0;
      bVar17 = (char)uVar20 - 0x27;
      if ((char)bVar17 < '\0') {
        bVar17 = (char)uVar20 + 0x21;
      }
      if (0x18 < bVar17) {
        uVar19 = DAT_00fda2;
        DAT_00fda2 = uVar19 & 0xdfff;
        v_inj_cyl_state = 2;
        goto code_r0x0ec544;
      }
    }
LAB_0ec670:
    bVar17 = v_inj_cut_mask;
    if ((bVar17 & 2) == 0) {
                    /* WARNING: Could not recover jumptable at 0x0ec682. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      uVar19 = (*(code *)((uint3)*(ushort *)((uint3)DAT_00f558 + 0x90ba8) | 0xe0000))();
      return uVar19;
    }
    goto LAB_0ec7d6;
  case 0x4d:
  case 0x61:
    goto code_r0x0ed6c6;
  case 0x4e:
  case 0x58:
  case 0x5c:
  case 0x5e:
  case 0x62:
  case 100:
  case 0x66:
    goto LAB_0ec7d6;
  case 0x4f:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x50:
  case 0x52:
code_r0x0ec6ac:
    cVar15 = T0._0_1_;
    bVar17 = cVar15 - 9;
    if ((char)bVar17 < '\0') {
      bVar17 = cVar15 + 0x3f;
    }
    if (bVar17 < 0x3d) {
      uVar19 = CCM1;
      CCM1 = uVar19 & 0xf0ff;
      bVar17 = v_inj_start_tooth;
      goto code_r0x0ec6ca;
    }
    DAT_00f558 = 0;
    goto LAB_0ec7d6;
  case 0x51:
    uVar23 = DAT_00f968;
    in_r4 = (ushort)v_cam_in_tooth * 0x10 +
            (short)(CONCAT22(uVar19 >> 0xc,in_r4 << 4) / (uint)uVar23);
    v_cam_in_angle = in_r4;
  case 0xe5:
    uVar19 = v_crk_sync_flags;
    v_crk_sync_flags = uVar19 | 0x2000;
    return in_r4;
  case 0x53:
    goto code_r0x0e04c6;
  case 0x54:
    uVar19 = DAT_00fda2;
    if ((uVar19 & 0x8000) != 0) {
      uVar20 = T0;
      bVar17 = (char)uVar20 - 0x39;
      if ((char)bVar17 < '\0') {
        bVar17 = (char)uVar20 + 0xf;
      }
      uVar19 = DAT_00fda2;
      if (((uVar19 & 0x4000) != 0) || (0x17 < bVar17)) {
        uVar19 = DAT_00fda2;
        DAT_00fda2 = uVar19 | 0x4000;
        if (v_inj_start_tooth <= (byte)(bVar17 - 0x18)) {
          uVar19 = CCM1;
          CCM1 = uVar19 & 0xf0ff;
          uVar19 = CC6IC;
          CC6IC = uVar19 | 0x80;
          goto LAB_0ec7d6;
        }
      }
    }
  case 0x56:
    uVar19 = v_inj_pulse_req;
    uVar23 = v_inj_pulse_req;
    if (in_r5 != uVar23 && uVar19 <= in_r5) {
      __atomic(2);
      uVar19 = CCM1;
      CCM1 = uVar19 & 0xf0ff;
      sVar16 = T1;
      uVar19 = CC6IC;
      if ((uVar19 & 0x80) == 0) {
        uVar19 = P2;
        P2 = uVar19 & 0xffbf;
        sVar1 = CC6;
        CC6 = sVar1 - sVar16;
        sVar6 = v_inj_pulse_req;
        uVar19 = CC6;
        sVar1 = uVar19 - (in_r5 - sVar6);
        CC6 = sVar1;
        if (sVar1 == 0 || uVar19 < in_r5 - sVar6) {
          uVar19 = P2;
          P2 = uVar19 | 0x40;
          uVar19 = CC6IC;
          CC6IC = uVar19 | 0x80;
        }
        else {
          uVar19 = CC6;
          sVar1 = CC6;
          CC6 = sVar1 + sVar16;
          uVar23 = CCM1;
          CCM1 = uVar23 & 0xf0ff | 0xd00;
          if ((uVar19 & 0x8000) == 0) {
            sVar1 = CC6;
            sVar16 = T1;
            if ((sVar1 == sVar16) || (sVar1 - sVar16 < 0)) {
              uVar19 = CCM1;
              CCM1 = uVar19 & 0xf0ff;
              uVar19 = P2;
              P2 = uVar19 | 0x40;
              uVar19 = CC6IC;
              CC6IC = uVar19 | 0x80;
            }
          }
        }
      }
    }
    goto LAB_0ec7d6;
  case 0x55:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x57:
  case 0x5b:
  case 0x5d:
  case 99:
  case 0x65:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x59:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x5a:
    uVar23 = v_inj_pulse_req;
    uVar19 = uVar23 - in_r5;
    if (uVar19 != 0 && in_r5 <= uVar23) {
      uVar23 = DAT_00f8da;
      uVar5 = DAT_00f8da;
      if (uVar19 != uVar5 && uVar23 <= uVar19) {
        DAT_00f558 = 8;
        uVar23 = v_inj_dead_time;
        puVar12 = (undefined1 *)(uVar19 + uVar23);
        if (CARRY2(uVar19,uVar23)) {
          puVar12 = (undefined1 *)0xffff;
        }
        __atomic(2);
        uVar19 = P2;
        P2 = uVar19 & 0xffbf;
        uVar20 = T1;
        CC6 = uVar20;
        sVar16 = CC6;
        CC6 = puVar12 + sVar16;
        uVar19 = CCM1;
        CCM1 = uVar19 & 0xf0ff | 0xd00;
        if (((ushort)puVar12 & 0x8000) == 0) {
          sVar16 = T1;
          sVar1 = CC6;
          if ((sVar16 - sVar1 & 0x8000U) == 0) {
            uVar19 = CCM1;
            CCM1 = uVar19 & 0xf0ff;
            uVar19 = P2;
            P2 = uVar19 | 0x40;
            uVar19 = CC6IC;
            CC6IC = uVar19 | 0x80;
          }
        }
      }
    }
    goto LAB_0ec7d6;
  case 0x5f:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x60:
    uVar20 = DAT_00fda2;
    uVar8 = DAT_00fda2;
    if ((bool)((byte)((byte)((ushort)uVar20 >> 8) & (byte)((ushort)uVar8 >> 8)) >> 7)) {
      uVar20 = T0;
      bVar17 = (char)uVar20 - 0x39;
      if ((char)bVar17 < '\0') {
        bVar17 = (char)uVar20 + 0xf;
      }
      if (0x18 < bVar17) {
        uVar19 = DAT_00fda2;
        DAT_00fda2 = uVar19 & 0x7fff;
        DAT_00f558 = 2;
        goto code_r0x0ec6ac;
      }
    }
    goto LAB_0ec7d6;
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
    goto LAB_0ec93a;
  case 0x69:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x6a:
  case 0x6c:
code_r0x0ec810:
    cVar15 = T0._0_1_;
    bVar17 = cVar15 - 0x1b;
    if ((char)bVar17 < '\0') {
      bVar17 = cVar15 + 0x2d;
    }
    if (bVar17 < 0x3d) {
      uVar19 = CCM0;
      CCM0 = uVar19 | 0xf0;
      bVar17 = v_inj_start_tooth + 0x1b;
      if (0x48 < bVar17) {
        bVar17 = v_inj_start_tooth - 0x2d;
      }
      CC1 = (ushort)bVar17;
      uVar19 = CC1IC;
      CC1IC = uVar19 & 0xff7f;
      uVar19 = CCM0;
      CCM0 = uVar19 & 0xff9f | 0xf0;
      cVar15 = T0._0_1_;
      bVar17 = -('\x1b' - cVar15);
      if ((char)bVar17 < '\0') {
        bVar17 = bVar17 + 0x48;
      }
      if (v_inj_start_tooth <= bVar17) {
        uVar19 = CC1IC;
        CC1IC = uVar19 | 0x80;
      }
    }
    else {
      DAT_00f559 = 0;
    }
    goto LAB_0ec93a;
  case 0x6b:
    goto code_r0x0e10c8;
  case 0x6d:
    DAT_00f518 = 0x90;
    DAT_00f519 = (byte)param_1 & 0xf | 0x20;
    DAT_00f51a = (byte)((param_1 & 0xf0) >> 4) | 0x30;
    bVar17 = (byte)(param_1 >> 8);
    DAT_00f51b = bVar17 & 0xf | 0x40;
    DAT_00f51c = bVar17 >> 4 | 0x50;
    uVar19 = v_mon_wdm_flags;
    if ((char)((uVar19 & 4) >> 2) == '\x01') {
      DAT_00f51d = DAT_00f508 >> 4 | 0xa0;
      uVar19 = (ushort)DAT_00f51d;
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
      uVar19 = 0xb;
      DAT_00f525 = 0xb;
    }
    else if (DAT_00f509 < 0xd) {
      uVar19 = 0xb0;
      DAT_00f51d = 0xb0;
      DAT_00f525 = 6;
    }
    else {
      DAT_00f509 = 0;
      DAT_00f51d = DAT_00f508 & 0xf | 0x10;
      DAT_00f51e = DAT_00f508 >> 4 | 0xa0;
      uVar19 = (ushort)DAT_00f51e;
      DAT_00f51f = 0x70;
      DAT_00f520 = 0xb0;
      DAT_00f525 = 9;
    }
    uVar23 = v_ssc_job_flags;
    v_ssc_job_flags = uVar23 & 0xffdf;
    uVar23 = v_ssc_job_flags;
    v_ssc_job_flags = uVar23 | 0x2000;
    __atomic(2);
    uVar23 = DAT_00fd98;
    if ((uVar23 & 0x800) == 0) {
      uVar23 = SSCTIC;
      SSCTIC = uVar23 & 0xff3f | 0xc0;
    }
    return uVar19;
  case 0x6e:
    uVar19 = DAT_00fda4;
    if ((uVar19 & 2) != 0) {
      uVar20 = T0;
      bVar17 = (char)uVar20 - 3;
      if ((char)bVar17 < '\0') {
        bVar17 = (char)uVar20 + 0x45;
      }
      uVar19 = DAT_00fda4;
      if (((uVar19 & 1) != 0) || (0x17 < bVar17)) {
        uVar19 = DAT_00fda4;
        DAT_00fda4 = uVar19 | 1;
        if (v_inj_start_tooth <= (byte)(bVar17 - 0x18)) {
          uVar19 = CCM0;
          CCM0 = uVar19 | 0xf0;
          uVar19 = CC1IC;
          CC1IC = uVar19 | 0x80;
          goto LAB_0ec93a;
        }
      }
    }
  case 0x70:
    uVar19 = v_inj_pulse_req;
    uVar23 = v_inj_pulse_req;
    if (unaff_r6 != uVar23 && uVar19 <= unaff_r6) {
      __atomic(2);
      uVar19 = CCM0;
      CCM0 = uVar19 | 0xf0;
      sVar16 = T1;
      uVar19 = CC1IC;
      if ((uVar19 & 0x80) == 0) {
        uVar19 = P2;
        P2 = uVar19 & 0xfffd;
        sVar1 = CC1;
        CC1 = sVar1 - sVar16;
        sVar6 = v_inj_pulse_req;
        uVar19 = CC1;
        sVar1 = uVar19 - (unaff_r6 - sVar6);
        CC1 = sVar1;
        if (sVar1 == 0 || uVar19 < unaff_r6 - sVar6) {
          uVar19 = P2;
          P2 = uVar19 | 2;
          uVar19 = CC1IC;
          CC1IC = uVar19 | 0x80;
        }
        else {
          uVar19 = CC1;
          sVar1 = CC1;
          CC1 = sVar1 + sVar16;
          uVar23 = CCM0;
          CCM0 = uVar23 & 0xff2f | 0xf0;
          if ((uVar19 & 0x8000) == 0) {
            sVar1 = CC1;
            sVar16 = T1;
            if ((sVar1 == sVar16) || (sVar1 - sVar16 < 0)) {
              uVar19 = CCM0;
              CCM0 = uVar19 | 0xf0;
              uVar19 = P2;
              P2 = uVar19 | 2;
              uVar19 = CC1IC;
              CC1IC = uVar19 | 0x80;
            }
          }
        }
      }
    }
    goto LAB_0ec93a;
  case 0x6f:
    while ((in_r4 - unaff_r9 < 0x2ee && (uVar19 = v_ssc_job_flags, (uVar19 & 0x2000) != 0))) {
      in_r4 = T1;
    }
    uVar19 = PSW;
    PSW = uVar19 & 0xf7ff;
    sys_rst_fallback_clear();
    uVar19 = v_ram_blk_csum;
    v_ram_blk_csum = ~uVar19;
    return ~uVar19;
  case 0x71:
  case 0x75:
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
  case 0x73:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x74:
    uVar23 = v_inj_pulse_req;
    uVar19 = uVar23 - unaff_r6;
    if (uVar19 != 0 && unaff_r6 <= uVar23) {
      uVar23 = DAT_00f8da;
      uVar5 = DAT_00f8da;
      if (uVar19 != uVar5 && uVar23 <= uVar19) {
        DAT_00f559 = 8;
        uVar23 = v_inj_dead_time;
        puVar12 = (undefined1 *)(uVar19 + uVar23);
        if (CARRY2(uVar19,uVar23)) {
          puVar12 = (undefined1 *)0xffff;
        }
        __atomic(2);
        uVar19 = P2;
        P2 = uVar19 & 0xfffd;
        uVar20 = T1;
        CC1 = uVar20;
        sVar16 = CC1;
        CC1 = puVar12 + sVar16;
        uVar19 = CCM0;
        CCM0 = uVar19 & 0xff2f | 0xf0;
        if (((ushort)puVar12 & 0x8000) == 0) {
          sVar16 = T1;
          sVar1 = CC1;
          if ((sVar16 - sVar1 & 0x8000U) == 0) {
            uVar19 = CCM0;
            CCM0 = uVar19 | 0xf0;
            uVar19 = P2;
            P2 = uVar19 | 2;
            uVar19 = CC1IC;
            CC1IC = uVar19 | 0x80;
          }
        }
      }
    }
    goto LAB_0ec93a;
  case 0x77:
  case 0x7d:
  case 0x7f:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x79:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x7a:
    uVar19 = DAT_00fda4;
    uVar23 = DAT_00fda4;
    if ((bool)((byte)((uVar19 & 2) >> 1) & (byte)((uVar23 & 2) >> 1))) {
      uVar20 = T0;
      bVar17 = (char)uVar20 - 3;
      if ((char)bVar17 < '\0') {
        bVar17 = (char)uVar20 + 0x45;
      }
      if (0x18 < bVar17) {
        uVar19 = DAT_00fda4;
        DAT_00fda4 = uVar19 & 0xfffd;
        DAT_00f559 = 2;
        goto code_r0x0ec810;
      }
    }
    goto LAB_0ec93a;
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
    goto LAB_0ecaa4;
  case 0x83:
    DAT_00e3c8 = uVar18;
    v_mon_flow_aux6 = 3;
    v_mon_flow_aux7 = 3;
    bVar17 = DAT_00e3ce;
    DAT_00e3cf = ~bVar17;
    uVar19 = sys_l2_romtest_init();
    return uVar19;
  case 0x84:
  case 0x86:
    goto code_r0x0ec978;
  case 0x85:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x87:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x88:
    uVar19 = DAT_00fda4;
    if ((uVar19 & 8) != 0) {
      uVar20 = T0;
      bVar17 = (char)uVar20 - 0x15;
      if ((char)bVar17 < '\0') {
        bVar17 = (char)uVar20 + 0x33;
      }
      uVar19 = DAT_00fda4;
      if (((uVar19 & 4) != 0) || (0x17 < bVar17)) {
        uVar19 = DAT_00fda4;
        DAT_00fda4 = uVar19 | 4;
        if (v_inj_start_tooth <= (byte)(bVar17 - 0x18)) {
          uVar19 = CCM1;
          CCM1 = uVar19 | 0xf;
          uVar19 = CC4IC;
          CC4IC = uVar19 | 0x80;
          return in_r4;
        }
      }
    }
  case 0x8a:
    puVar12 = (undefined1 *)v_inj_pulse_req;
    puVar13 = (undefined1 *)v_inj_pulse_req;
    if (unaff_r7 == puVar13 || unaff_r7 < puVar12) {
      return in_r4;
    }
    __atomic(2);
    uVar19 = CCM1;
    CCM1 = uVar19 | 0xf;
    sVar16 = T1;
    uVar19 = CC4IC;
    if ((uVar19 & 0x80) != 0) {
      return in_r4;
    }
    uVar19 = P2;
    P2 = uVar19 & 0xffef;
    sVar1 = CC4;
    CC4 = sVar1 - sVar16;
    sVar6 = v_inj_pulse_req;
    uVar19 = CC4;
    sVar1 = uVar19 - ((short)unaff_r7 - sVar6);
    CC4 = sVar1;
    if (sVar1 == 0 || uVar19 < (ushort)((short)unaff_r7 - sVar6)) {
      uVar20 = CC4;
      uVar19 = P2;
      P2 = uVar19 | 0x10;
      uVar19 = CC4IC;
      CC4IC = uVar19 | 0x80;
      return in_r4;
    }
    uVar19 = CC4;
    sVar1 = CC4;
    CC4 = sVar1 + sVar16;
    uVar23 = CCM1;
    CCM1 = uVar23 & 0xfff2 | 0xf;
    if ((uVar19 & 0x8000) == 0) {
      sVar1 = CC4;
      sVar16 = T1;
      if ((sVar1 != sVar16) && (-1 < sVar1 - sVar16)) {
        return in_r4;
      }
      uVar19 = CCM1;
      CCM1 = uVar19 | 0xf;
      uVar19 = P2;
      P2 = uVar19 | 0x10;
      uVar19 = CC4IC;
      CC4IC = uVar19 | 0x80;
      return in_r4;
    }
    return in_r4;
  case 0x89:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x8b:
  case 0x8f:
  case 0x91:
  case 0x97:
  case 0x99:
    uVar19 = v_crk_t5_ovf;
    uVar23 = CAPREL;
    if (((uVar23 & 0x8000) != 0) && (uVar5 = T5, (uVar5 & 0x8000) == 0)) {
      do {
        uVar19 = T5IC;
      } while ((uVar19 & 0x80) != 0);
      sVar16 = v_crk_t5_ovf;
      uVar19 = sVar16 - 1;
    }
    uVar5 = Ram00f99c;
    sVar16 = uVar23 - uVar5;
    Ram00f99c = uVar23;
    sVar1 = Ram00f99e;
    Ram00f99e = uVar19;
    if (uVar19 - sVar1 != (ushort)(uVar23 < uVar5)) {
      sVar16 = -1;
      uVar23 = DAT_00fda8;
      DAT_00fda8 = uVar23 | 0x200;
      uVar23 = DAT_00fda8;
      DAT_00fda8 = uVar23 | 0x400;
    }
    Ram00f9ba = sVar16;
    uVar20 = Ram00f9ba;
    DAT_00f9b4 = uVar20;
    uVar20 = DAT_00fda8;
    uVar23 = DAT_00fda8;
    uVar5 = DAT_00fda8;
    DAT_00fda8 = uVar5 & 0xffbf | ((uVar23 & 0x200) >> 9) << 6;
    uVar23 = DAT_00fda8;
    DAT_00fda8 = uVar23 & 0xfdff;
    uVar20 = DAT_00fda8;
    uVar23 = DAT_00fda8;
    uVar5 = DAT_00fda8;
    DAT_00fda8 = uVar5 & 0xff7f | ((uVar23 & 0x400) >> 10) << 7;
    uVar23 = DAT_00fda8;
    DAT_00fda8 = uVar23 & 0xfbff;
    uVar5 = v_sched_evt_ovf;
    uVar23 = v_os_event_pend;
    uVar7 = v_sched_evt_ovf;
    v_sched_evt_ovf = uVar7 & 0xff7f | uVar5 & 0x80 | uVar23 & 0x80;
    uVar20 = v_os_event_pend;
    uVar5 = v_sched_evt_en;
    uVar23 = v_os_event_pend;
    v_os_event_pend = uVar23 & 0xff7f | uVar5 & 0x80;
    return uVar19;
  case 0x8d:
    sVar16 = DAT_00f9ce;
    if (sVar16 == 0) {
      if (*(char *)((uint3)(unaff_r8 & 0x3fff) + 0xf0000) == '\x18') {
        DAT_00f9d4 = 0xf575;
        uVar19 = DAT_00f9d4;
        sVar16 = DAT_00f9d4;
        DAT_00f9d4 = sVar16 + 1;
        *(undefined1 *)((uint3)(uVar19 & 0x3fff) + 0xf0000) = 0;
        DAT_00f9ce = 0x20;
      }
      else {
        DAT_00f574 = DAT_00f574 + '\x01';
      }
    }
    else if (sVar16 == 0x20) {
      cVar15 = *(char *)((uint3)(unaff_r8 & 0x3fff) + 0xf0000);
      if (cVar15 == '\x19') {
        DAT_00f9ce = 0;
      }
      else if (cVar15 == '\x16') {
        if (*(char *)((uint3)(unaff_r8 + 2 & 0x3fff) + 0xf0000) == '\0') {
          DAT_00f9ce = 0x30;
        }
        else {
          DAT_00f574 = DAT_00f574 + '\x01';
        }
      }
      else if (cVar15 == '\x17') {
        DAT_00f9d4 = 0xf575;
        DAT_00f9d6 = unaff_r8 + 2;
        uVar23 = DAT_00f9d6;
        sVar16 = DAT_00f9d6;
        DAT_00f9d6 = sVar16 + 1;
        uVar19 = DAT_00f9d4;
        sVar16 = DAT_00f9d4;
        DAT_00f9d4 = sVar16 + 1;
        *(undefined1 *)((uint3)(uVar19 & 0x3fff) + 0xf0000) =
             *(undefined1 *)((uint3)(uVar23 & 0x3fff) + 0xf0000);
      }
      else if (cVar15 == '\"') {
        cVar15 = *(char *)((uint3)(unaff_r8 + 2 & 0x3fff) + 0xf0000);
        if (cVar15 == '\x03') {
          can_nm_busoff_cb(3);
          DAT_00f9d0 = 0x32;
          can_drv_process(0xf9d0);
        }
        else if (cVar15 == '\0') {
          can_nm_busoff_cb(0);
        }
        else if (cVar15 == '\x02') {
          can_nm_busoff_cb(2);
        }
        else if (cVar15 == '\x01') {
          can_nm_busoff_cb(1);
        }
        else {
          DAT_00f574 = DAT_00f574 + '\x01';
        }
      }
      else if (cVar15 == '0') {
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
    else if (sVar16 == 0x30) {
      cVar15 = *(char *)((uint3)(unaff_r8 & 0x3fff) + 0xf0000);
      if (cVar15 == '\x19') {
        DAT_00f9ce = 0;
      }
      else if (cVar15 == '\x16') {
        if (*(char *)((uint3)(unaff_r8 + 2 & 0x3fff) + 0xf0000) == '\0') {
          DAT_00f9ce = 0x20;
        }
        else {
          DAT_00f574 = DAT_00f574 + '\x01';
        }
      }
      else if (cVar15 == '\x17') {
        DAT_00f9d4 = 0xf575;
        DAT_00f9d6 = unaff_r8 + 2;
        uVar23 = DAT_00f9d6;
        sVar16 = DAT_00f9d6;
        DAT_00f9d6 = sVar16 + 1;
        uVar19 = DAT_00f9d4;
        sVar16 = DAT_00f9d4;
        DAT_00f9d4 = sVar16 + 1;
        *(undefined1 *)((uint3)(uVar19 & 0x3fff) + 0xf0000) =
             *(undefined1 *)((uint3)(uVar23 & 0x3fff) + 0xf0000);
      }
      else if (cVar15 == '\"') {
        cVar15 = *(char *)((uint3)(unaff_r8 + 2 & 0x3fff) + 0xf0000);
        if (cVar15 == '\x03') {
          can_nm_busoff_cb(3);
          DAT_00f9d0 = 0x29;
          can_drv_process(0xf9d0);
          DAT_00f802 = 10;
        }
        else if (cVar15 == '\0') {
          can_nm_busoff_cb(0);
        }
        else if (cVar15 == '\x02') {
          can_nm_busoff_cb(2);
        }
        else if (cVar15 == '\x01') {
          can_nm_busoff_cb(1);
        }
        else {
          DAT_00f574 = DAT_00f574 + '\x01';
        }
      }
      else if (cVar15 == '0') {
        if (((ushort)*(byte *)((uint3)(*(byte *)((uint3)(unaff_r8 + 3 & 0x3fff) + 0xf0000) >> 3) +
                              0xf575) &
            1 << (*(byte *)((uint3)(unaff_r8 + 3 & 0x3fff) + 0xf0000) & 7)) != 0) {
          can_nm_rx_ok_cb(*(undefined1 *)((uint3)(unaff_r8 + 2 & 0x3fff) + 0xf0000));
        }
      }
      else if (cVar15 == '/') {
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
  case 0x8e:
    puVar12 = (undefined1 *)v_inj_pulse_req;
    uVar19 = (short)puVar12 - (short)unaff_r7;
    if (uVar19 == 0 || puVar12 < unaff_r7) {
      return in_r4;
    }
    uVar23 = DAT_00f8da;
    uVar5 = DAT_00f8da;
    if (uVar19 != uVar5 && uVar23 <= uVar19) {
      uVar23 = v_inj_dead_time;
      puVar12 = (undefined1 *)(uVar19 + uVar23);
      if (CARRY2(uVar19,uVar23)) {
        puVar12 = (undefined1 *)0xffff;
      }
      __atomic(2);
      uVar19 = P2;
      P2 = uVar19 & 0xffef;
      uVar20 = T1;
      CC4 = uVar20;
      sVar16 = CC4;
      CC4 = puVar12 + sVar16;
      uVar19 = CCM1;
      CCM1 = uVar19 & 0xfff2 | 0xf;
      if (((ushort)puVar12 & 0x8000) == 0) {
        sVar16 = T1;
        sVar1 = CC4;
        if ((sVar16 - sVar1 & 0x8000U) == 0) {
          uVar19 = CCM1;
          CCM1 = uVar19 | 0xf;
          uVar19 = P2;
          P2 = uVar19 | 0x10;
          uVar19 = CC4IC;
          CC4IC = uVar19 | 0x80;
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
  case 0x93:
    uVar19 = (short)&stack0xfffe << (short)&stack0xfffe |
             (ushort)&stack0xfffe >> 0x10 - (short)&stack0xfffe;
    can_memcpy_thunk(*(undefined1 *)((uint3)(in_r4 + 4 & 0x3fff) + 0xf0000));
    if ((*(char *)(uVar19 + 2) == '\0') &&
       (*(char *)((uint3)(*(short *)(uVar19 + 0xc) + 2U & 0x3fff) + 0xf0000) != '\0')) {
      uVar23 = v_sched_evt_ovf;
      uVar19 = v_os_event_pend;
      uVar5 = v_sched_evt_ovf;
      v_sched_evt_ovf = uVar5 & 0xfffb | uVar23 & 4 | uVar19 & 4;
      uVar20 = v_os_event_pend;
      uVar23 = v_sched_evt_en;
      uVar19 = v_os_event_pend;
      v_os_event_pend = uVar19 & 0xfffb | uVar23 & 4;
    }
    return (ushort)unaff_r7 & 0xff;
  case 0x94:
    uVar19 = DAT_00fda4;
    uVar23 = DAT_00fda4;
    if (!(bool)((byte)((uVar19 & 8) >> 3) & (byte)((uVar23 & 8) >> 3))) {
      return in_r4;
    }
    uVar20 = T0;
    bVar17 = (char)uVar20 - 0x15;
    if ((char)bVar17 < '\0') {
      bVar17 = (char)uVar20 + 0x33;
    }
    if (bVar17 < 0x19) {
      return in_r4;
    }
    uVar19 = DAT_00fda4;
    DAT_00fda4 = uVar19 & 0xfff7;
    DAT_00f55a = 2;
code_r0x0ec978:
    cVar15 = T0._0_1_;
    bVar17 = cVar15 - 0x2d;
    if ((char)bVar17 < '\0') {
      bVar17 = cVar15 + 0x1b;
    }
    if (0x3c < bVar17) {
      DAT_00f55a = 0;
      return in_r4;
    }
    uVar19 = CCM1;
    CCM1 = uVar19 | 0xf;
    bVar17 = v_inj_start_tooth + 0x2d;
    if (0x48 < bVar17) {
      bVar17 = v_inj_start_tooth - 0x1b;
    }
    CC4 = (ushort)bVar17;
    uVar19 = CC4IC;
    CC4IC = uVar19 & 0xff7f;
    uVar19 = CCM1;
    CCM1 = uVar19 & 0xfff9 | 0xf;
    cVar15 = T0._0_1_;
    bVar17 = -('-' - cVar15);
    if ((char)bVar17 < '\0') {
      bVar17 = bVar17 + 0x48;
    }
    if (v_inj_start_tooth <= bVar17) {
      uVar19 = CC4IC;
      CC4IC = uVar19 | 0x80;
      return in_r4;
    }
    return in_r4;
  case 0x9b:
code_r0x0ec6ca:
    bVar11 = bVar17 + 9;
    if (0x48 < bVar11) {
      bVar11 = bVar17 - 0x3f;
    }
    CC6 = (ushort)bVar11;
    uVar19 = CC6IC;
    CC6IC = uVar19 & 0xff7f;
    uVar19 = CCM1;
    CCM1 = uVar19 & 0xf0ff | 0x600;
    cVar15 = T0._0_1_;
    bVar17 = -('\t' - cVar15);
    if ((char)bVar17 < '\0') {
      bVar17 = bVar17 + 0x48;
    }
    if (v_inj_start_tooth <= bVar17) {
      uVar19 = CC6IC;
      CC6IC = uVar19 | 0x80;
    }
LAB_0ec7d6:
    bVar17 = v_inj_cut_mask;
    if ((bVar17 & 4) == 0) {
                    /* WARNING: Could not recover jumptable at 0x0ec7e8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      uVar19 = (*(code *)((uint3)*(ushort *)((uint3)DAT_00f559 + 0x90bc2) | 0xe0000))();
      return uVar19;
    }
LAB_0ec93a:
    bVar17 = v_inj_cut_mask;
    if ((bVar17 & 8) == 0) {
                    /* WARNING: Could not recover jumptable at 0x0ec94e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      uVar19 = (*(code *)((uint3)*(ushort *)((uint3)DAT_00f55a + 0x90bdc) | 0xe0000))();
      return uVar19;
    }
LAB_0ecaa4:
    return in_r4;
  case 0x9c:
    sVar1 = CC15;
    sVar16 = v_crk_prev_stamp;
    puVar12 = (undefined1 *)(sVar1 - sVar16);
    sVar16 = CC15;
    if ((sVar1 == sVar16) && ((undefined1 *)0x4b < puVar12)) {
      v_crk_tooth_per_sh = puVar12;
    }
    else {
      puVar12 = (undefined1 *)v_crk_tooth_per_sh;
    }
    uVar19 = v_ign_dwell_active;
    if (0x493e < uVar19) {
      uVar19 = 0x493e;
    }
    uVar19 = (ushort)(CONCAT22(uVar19 >> 8,uVar19 << 8) / ZEXT24(puVar12));
    uVar23 = PSW;
    if (((uVar23 & 4) != 0) || (0x11ff < uVar19)) {
      uVar19 = 0x1200;
    }
    bVar17 = (byte)((in_r4 + 0x1400) - uVar19 >> 8);
    if (in_r4 + 0x1400 < uVar19) {
      bVar17 = 0;
    }
    sVar16 = CC12;
    puVar12 = (undefined1 *)(sVar16 - in_r5);
    if ((short)puVar12 < 0) {
      puVar12 = puVar12 + 0x48;
    }
    bVar11 = bVar17 - (byte)puVar12;
    if (bVar11 != 0 && (byte)puVar12 <= bVar17) {
      sVar16 = CC12;
      sVar1 = CC12;
      if (bVar11 < 10) {
        uVar19 = v_crk_sync_flags;
        if ((uVar19 & 0x8000) == 0) {
          uVar23 = (ushort)bVar11;
          uVar19 = sVar1 + uVar23;
          v_ign_coil14_state = 2;
        }
        else {
          uVar23 = 1;
          uVar19 = sVar1 + 1;
          v_ign_coil14_state = 0x10;
        }
      }
      else {
        v_ign_coil14_state = 0;
        uVar23 = 10;
        uVar19 = sVar1 + 10;
      }
      if (0x48 < uVar19) {
        uVar19 = uVar19 - 0x48;
      }
      CC12 = uVar19;
      uVar19 = CCM3;
      CCM3 = uVar19 & 0xfff9 | 0xf;
      sVar1 = T0;
      uVar19 = -(sVar16 - sVar1);
      if ((short)uVar19 < 0) {
        uVar19 = uVar19 + 0x48;
      }
      if (uVar23 <= uVar19) {
        uVar19 = CC12IC;
        CC12IC = uVar19 | 0x80;
        return in_r4;
      }
      return in_r4;
    }
    goto code_r0x0ed63a;
  case 0x9d:
    goto code_r0x0e3ad4;
  case 0x9e:
    goto code_r0x0ed63a;
  case 0x9f:
    goto code_r0x0e10d6;
  case 0xa0:
    goto code_r0x0ed710;
  case 0xa1:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xa2:
    do {
      uVar20 = T0;
      CC12 = uVar20;
      sVar6 = CC15;
      sVar1 = CC12;
      sVar16 = T0;
    } while (sVar1 != sVar16);
    sVar16 = CC12;
    puVar12 = (undefined1 *)(sVar16 - in_r5);
    if ((short)puVar12 < 0) {
      puVar12 = puVar12 + 0x48;
    }
    if ((byte)puVar12 <= (byte)(cVar21 + 0x15U)) {
      sVar1 = CC15;
      sVar16 = v_crk_prev_stamp;
      uVar19 = sVar1 - sVar16;
      sVar16 = CC15;
      if ((sVar1 == sVar16) && (0x4b < uVar19)) {
        v_crk_tooth_per_sh = uVar19;
      }
      else {
        uVar19 = v_crk_tooth_per_sh;
      }
      if ((ushort)((uint)CONCAT11((cVar21 + 0x15U) - (byte)puVar12,uVar18) * (uint)uVar19 >> 0x10) <
          0x100) {
        uVar9 = DAT_00fe0f;
        uVar18 = MDH;
        sVar16 = CONCAT11(uVar18,uVar9);
      }
      else {
        sVar16 = -1;
      }
      CC12 = sVar16 + sVar6;
      uVar19 = DAT_00fda0;
      if ((uVar19 & 8) == 0) {
        uVar19 = CCM3;
        CCM3 = uVar19 & 0xfff2 | 0xf;
      }
      else {
        uVar19 = CCM3;
        CCM3 = uVar19 & 0xfff1 | 0xf;
      }
      sVar1 = CC12;
      sVar16 = T1;
      if ((sVar1 != sVar16) && (-1 < sVar1 - sVar16)) {
        v_ign_coil14_state = 8;
        return in_r4;
      }
    }
    uVar19 = CCM3;
    CCM3 = uVar19 | 0xf;
    uVar19 = DAT_00fda0;
    if ((uVar19 & 8) == 0) {
      __atomic(2);
      uVar20 = T1;
      CC12 = uVar20;
      uVar19 = P2;
      P2 = uVar19 & 0xefff;
    }
    else {
      uVar20 = T1;
      CC12 = uVar20;
    }
    uVar19 = CC12IC;
    CC12IC = uVar19 & 0xff7f;
  case 0xa4:
    uVar19 = P2;
    P2 = uVar19 & 0xefff;
    uVar19 = DAT_00fda0;
    if ((uVar19 & 4) != 0) {
      uVar20 = CC12;
      DAT_00f8aa = uVar20;
      uVar19 = DAT_00fda0;
      DAT_00fda0 = uVar19 & 0xfffb;
      uVar23 = (ushort)v_ign_queue_head;
      sVar16 = *(short *)(&DAT_00f8a4 + uVar23);
      uVar19 = uVar23;
      while (sVar16 != 0) {
        uVar19 = uVar19 + 2 & 3;
        uVar20 = *(undefined2 *)(&v_ign_queue_time + uVar19);
        *(undefined2 *)(&v_ign_queue_time + uVar19) = *(undefined2 *)(&v_ign_queue_time + uVar23);
        *(undefined2 *)(&v_ign_queue_time + uVar23) = uVar20;
        sVar16 = *(short *)(&DAT_00f8a4 + uVar19);
        *(undefined2 *)(&DAT_00f8a4 + uVar19) = *(undefined2 *)(&DAT_00f8a4 + uVar23);
        *(short *)(&DAT_00f8a4 + uVar23) = sVar16;
      }
      uVar20 = T1;
      *(undefined2 *)(&v_ign_queue_time + uVar23) = uVar20;
      uVar19 = CC8IC;
      CC8IC = uVar19 | 0x80;
    }
    uVar19 = DAT_00fda0;
    if (((uVar19 & 8) == 0) && (uVar19 = DAT_00fd9e, (uVar19 & 0x40) != 0)) {
      unaff_r7 = (undefined1 *)CC12;
      bRam00f53c = 0;
code_r0x0ed914:
      uVar19 = P2;
      P2 = uVar19 & 0xefff;
      uVar19 = DAT_00fd9e;
      if ((((uVar19 & 0x40) != 0) && (bRam00f53c = bRam00f53c + 1, bRam00f53c <= bRam00f52a)) &&
         (sVar16 = T1, (ushort)(sVar16 - (short)unaff_r7) < 0x57e4)) {
        bVar17 = bRam00f529;
        if (3 < bRam00f529) {
          bVar17 = 3;
        }
        cVar22 = T0._0_1_;
        bVar11 = -(cVar15 - cVar22);
        if ((char)bVar11 < '\0') {
          bVar11 = bVar11 + 0x48;
        }
        if (bVar11 < (byte)(bVar17 + 0x1c)) {
          uVar19 = DAT_00fda0;
          DAT_00fda0 = uVar19 | 0x800;
          sVar1 = CC12;
          sVar16 = Ram00f884;
          CC12 = sVar1 + sVar16;
          uVar19 = CCM3;
          CCM3 = uVar19 & 0xfff1 | 0xf;
          sVar1 = CC12;
          sVar16 = T1;
          if ((sVar1 != sVar16) && (-1 < sVar1 - sVar16)) {
            v_ign_coil14_state = 0xe;
            return in_r4;
          }
          uVar19 = CC12IC;
          CC12IC = uVar19 | 0x80;
          v_ign_coil14_state = 0xe;
          return in_r4;
        }
      }
    }
code_r0x0ed8f2:
    uVar19 = DAT_00fda0;
    DAT_00fda0 = uVar19 & 0xf7ff;
    uVar23 = DAT_00fda0;
    uVar19 = DAT_00fd9e;
    uVar5 = DAT_00fda0;
    DAT_00fda0 = uVar5 & 0xfffd | ((uVar23 & 2) >> 1 ^ (uVar19 & 0x20) >> 5) << 1;
    uVar19 = DAT_00fda0;
    DAT_00fda0 = uVar19 & 0xfff7;
    uVar19 = DAT_00fda0;
    if ((uVar19 & 2) == 0) {
      CC12 = 0x35;
    }
    else {
      CC12 = 0x11;
    }
    uVar19 = CCM3;
    CCM3 = uVar19 & 0xfff9 | 0xf;
    v_ign_coil14_state = 0;
    return in_r4;
  case 0xa3:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xa5:
    goto code_r0x0e14d8;
  case 0xa6:
    goto code_r0x0ed914;
  case 0xa7:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xa8:
    goto code_r0x0ed8f2;
  case 0xa9:
    uVar20 = DP3;
    goto LAB_0e74d2;
  case 0xaa:
    uVar19 = DAT_00fd9e;
    if (((uVar19 & 0x40) != 0) && (sVar16 = T1, (ushort)(sVar16 - (short)unaff_r7) < 0x57e4)) {
      bVar17 = bRam00f529;
      if (3 < bRam00f529) {
        bVar17 = 3;
      }
      cVar22 = T0._0_1_;
      bVar11 = -(cVar15 - cVar22);
      if ((char)bVar11 < '\0') {
        bVar11 = bVar11 + 0x48;
      }
      if (bVar11 < (byte)(bVar17 + 0x1c)) {
        uVar19 = P2;
        P2 = uVar19 | 0x1000;
        uVar19 = DAT_00fda0;
        DAT_00fda0 = uVar19 | 0x800;
        sVar1 = CC12;
        sVar16 = Ram00f882;
        CC12 = sVar1 + sVar16;
        uVar19 = CCM3;
        CCM3 = uVar19 & 0xfff2 | 0xf;
        sVar1 = CC12;
        sVar16 = T1;
        if ((sVar1 != sVar16) && (-1 < sVar1 - sVar16)) {
          v_ign_coil14_state = 10;
          return in_r4;
        }
        uVar19 = CC12IC;
        CC12IC = uVar19 | 0x80;
        v_ign_coil14_state = 10;
        return in_r4;
      }
    }
    uVar19 = P2;
    P2 = uVar19 & 0xefff;
    goto code_r0x0ed8f2;
  case 0xab:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xac:
    sVar1 = CC15;
    sVar16 = v_crk_prev_stamp;
    puVar12 = (undefined1 *)(sVar1 - sVar16);
    sVar16 = CC15;
    if ((sVar1 == sVar16) && ((undefined1 *)0x4b < puVar12)) {
      v_crk_tooth_per_sh = puVar12;
    }
    else {
      puVar12 = (undefined1 *)v_crk_tooth_per_sh;
    }
    uVar19 = v_ign_dwell_active;
    if (0x493e < uVar19) {
      uVar19 = 0x493e;
    }
    uVar19 = (ushort)(CONCAT22(uVar19 >> 8,uVar19 << 8) / ZEXT24(puVar12));
    uVar23 = PSW;
    if (((uVar23 & 4) != 0) || (0x11ff < uVar19)) {
      uVar19 = 0x1200;
    }
    sVar16 = CC12;
    puVar12 = (undefined1 *)(sVar16 - in_r5);
    if ((short)puVar12 < 0) {
      puVar12 = puVar12 + 0x48;
    }
    bVar17 = (byte)((in_r4 + 0x1400) - uVar19 >> 8);
    if (in_r4 + 0x1400 < uVar19) {
      bVar17 = 0;
    }
    if ((byte)puVar12 < bVar17) {
      sVar16 = CC12;
      sVar1 = CC12;
      uVar19 = sVar1 + 1;
      if (0x48 < uVar19) {
        uVar19 = sVar1 - 0x47;
      }
      CC12 = uVar19;
      uVar19 = CCM3;
      CCM3 = uVar19 & 0xfff9 | 0xf;
      sVar1 = T0;
      sVar16 = -(sVar16 - sVar1);
      if (sVar16 < 0) {
        sVar16 = sVar16 + 0x48;
      }
      if (sVar16 != 0) {
        uVar19 = CC12IC;
        CC12IC = uVar19 | 0x80;
        return in_r4;
      }
      return in_r4;
    }
code_r0x0ed63a:
    v_ign_coil14_state = '\x04';
    do {
      uVar20 = T0;
      CC12 = uVar20;
      uVar19 = CC15;
      sVar1 = CC12;
      sVar16 = T0;
    } while (sVar1 != sVar16);
    sVar1 = CC15;
    sVar16 = v_crk_prev_stamp;
    uVar23 = sVar1 - sVar16;
    sVar16 = CC15;
    if ((sVar1 == sVar16) && (0x4b < uVar23)) {
      v_crk_tooth_per_sh = uVar23;
    }
    else {
      uVar23 = v_crk_tooth_per_sh;
    }
    puVar12 = (undefined1 *)v_ign_dwell_active;
    if ((ushort)((uint)uVar23 * 0x1200 >> 0x10) < 0x100) {
      uVar10 = DAT_00fe0f;
      uVar9 = MDH;
      unaff_r7 = (undefined1 *)CONCAT11(uVar9,uVar10);
    }
    else {
      unaff_r7 = (undefined1 *)0xffff;
    }
    if ((undefined1 *)0x493e < unaff_r7) {
      unaff_r7 = (undefined1 *)0x493e;
    }
    if (puVar12 <= unaff_r7) {
      unaff_r7 = puVar12;
    }
    sVar16 = CC12;
    puVar12 = (undefined1 *)(sVar16 - in_r5);
    if ((short)puVar12 < 0) {
      puVar12 = puVar12 + 0x48;
    }
    if ((byte)puVar12 <= (byte)(cVar21 + 0x15U)) {
      if ((ushort)((uint)CONCAT11((cVar21 + 0x15U) - (byte)puVar12,uVar18) * (uint)uVar23 >> 0x10) <
          0x100) {
code_r0x0ed6c6:
        uVar9 = DAT_00fe0f;
        uVar18 = MDH;
        sVar16 = CONCAT11(uVar18,uVar9);
      }
      else {
        sVar16 = -1;
      }
      CC12 = (sVar16 - (short)unaff_r7) + uVar19;
      uVar19 = v_ign_coil_cut_lat;
      if ((uVar19 & 1) == 0) {
        uVar19 = CCM3;
        CCM3 = uVar19 & 0xfff2 | 0xf;
      }
      else {
        uVar19 = CCM3;
        CCM3 = uVar19 & 0xfff1 | 0xf;
        uVar19 = DAT_00fda0;
        DAT_00fda0 = uVar19 | 8;
      }
code_r0x0ed6e6:
      sVar1 = CC12;
      sVar16 = T1;
      if ((sVar1 != sVar16) && (-1 < sVar1 - sVar16)) {
        return in_r4;
      }
    }
    uVar19 = CCM3;
    CCM3 = uVar19 | 0xf;
    uVar19 = DAT_00fda0;
    if ((uVar19 & 8) == 0) {
      __atomic(2);
      uVar20 = T1;
      CC12 = uVar20;
      uVar19 = P2;
      P2 = uVar19 | 0x1000;
    }
    else {
      uVar20 = T1;
      CC12 = uVar20;
    }
    uVar19 = CC12IC;
    CC12IC = uVar19 & 0xff7f;
    unaff_r7 = (undefined1 *)DAT_00f88c;
code_r0x0ed710:
    v_ign_coil14_state = 6;
    uVar19 = DAT_00fda0;
    if ((uVar19 & 8) == 0) {
      uVar19 = P2;
      P2 = uVar19 | 0x1000;
      uVar19 = DAT_00fda0;
      DAT_00fda0 = uVar19 | 4;
      uVar20 = CC12;
      DAT_00f8a8 = uVar20;
      uVar20 = CC12;
      DAT_00f8ce = uVar20;
    }
    sVar16 = T1;
    puVar12 = unaff_r7 + sVar16;
    uVar19 = (ushort)DAT_00f541;
    *(undefined2 *)(&DAT_00f8a4 + uVar19) = 0;
    *(undefined1 **)(&v_ign_queue_time + uVar19) = puVar12;
    while ((byte)uVar19 != v_ign_queue_head) {
      uVar23 = uVar19 - 2 & 3;
      if (*(short *)(&v_ign_queue_time + uVar23) - (short)puVar12 < 0) goto code_r0x0ed780;
      uVar20 = *(undefined2 *)(&v_ign_queue_time + uVar23);
      *(undefined1 **)(&v_ign_queue_time + uVar23) = puVar12;
      *(undefined2 *)(&v_ign_queue_time + uVar19) = uVar20;
      uVar20 = *(undefined2 *)(&DAT_00f8a4 + uVar23);
      *(undefined2 *)(&DAT_00f8a4 + uVar23) = *(undefined2 *)(&DAT_00f8a4 + uVar19);
      *(undefined2 *)(&DAT_00f8a4 + uVar19) = uVar20;
      puVar12 = *(undefined1 **)(&v_ign_queue_time + uVar23);
      uVar19 = uVar23;
    }
    Ram00fe90 = puVar12;
    uVar19 = CCM2;
    CCM2 = uVar19 & 0xfff1 | 0xf;
    sVar1 = Ram00fe90;
    sVar16 = T1;
    if ((sVar1 == sVar16) || (sVar1 - sVar16 < 0)) {
      uVar19 = CC8IC;
      CC8IC = uVar19 | 0x80;
    }
code_r0x0ed780:
    puVar12 = (undefined1 *)DAT_00f88a;
    sVar1 = CC15;
    sVar16 = v_crk_prev_stamp;
    uVar19 = sVar1 - sVar16;
    sVar16 = CC15;
    if ((sVar1 == sVar16) && (0x4b < uVar19)) {
      v_crk_tooth_per_sh = uVar19;
    }
    else {
      uVar19 = v_crk_tooth_per_sh;
    }
    if ((ushort)((uint)uVar19 * 0x1200 >> 0x10) < 0x100) {
      uVar9 = DAT_00fe0f;
      uVar18 = MDH;
      puVar13 = (undefined1 *)CONCAT11(uVar18,uVar9);
    }
    else {
      puVar13 = (undefined1 *)0xffff;
    }
    if ((undefined1 *)0x493e < puVar13) {
      puVar13 = (undefined1 *)0x493e;
    }
    if (puVar12 <= puVar13) {
      puVar13 = puVar12;
    }
    sVar16 = CC12;
    CC12 = puVar13 + sVar16;
    uVar19 = CCM3;
    CCM3 = uVar19 & 0xfff1 | 0xf;
    sVar1 = CC12;
    sVar16 = T1;
    if ((sVar1 == sVar16) || (sVar1 - sVar16 < 0)) {
      uVar19 = CC12IC;
      CC12IC = uVar19 | 0x80;
    }
    DAT_00f541 = DAT_00f541 + 2 & 3;
    return in_r4;
  case 0xad:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xae:
    uVar19 = P2;
    P2 = uVar19 & 0xefff;
    return in_r4;
  case 0xaf:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xb0:
    uVar19 = P2;
    P2 = uVar19 & 0xefff;
    return in_r4;
  case 0xb1:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xb2:
    sVar1 = CC15;
    sVar16 = v_crk_prev_stamp;
    puVar12 = (undefined1 *)(sVar1 - sVar16);
    sVar16 = CC15;
    if ((sVar1 == sVar16) && ((undefined1 *)0x4b < puVar12)) {
      v_crk_tooth_per_sh = puVar12;
    }
    else {
      puVar12 = (undefined1 *)v_crk_tooth_per_sh;
    }
    uVar19 = v_ign_dwell_active;
    if (0x493e < uVar19) {
      uVar19 = 0x493e;
    }
    uVar19 = (ushort)(CONCAT22(uVar19 >> 8,uVar19 << 8) / ZEXT24(puVar12));
    uVar23 = PSW;
    if (((uVar23 & 4) != 0) || (0x11ff < uVar19)) {
      uVar19 = 0x1200;
    }
    bVar17 = (byte)((in_r4 + 0x1400) - uVar19 >> 8);
    if (in_r4 + 0x1400 < uVar19) {
      bVar17 = 0;
    }
    sVar16 = CC13;
    puVar12 = (undefined1 *)(sVar16 - in_r5);
    if ((short)puVar12 < 0) {
      puVar12 = puVar12 + 0x48;
    }
    bVar11 = bVar17 - (byte)puVar12;
    if (bVar11 != 0 && (byte)puVar12 <= bVar17) {
      sVar16 = CC13;
      sVar1 = CC13;
      if (bVar11 < 10) {
        uVar19 = v_crk_sync_flags;
        if ((uVar19 & 0x8000) == 0) {
          uVar23 = (ushort)bVar11;
          uVar19 = sVar1 + uVar23;
          v_ign_coil32_state = 2;
        }
        else {
          uVar23 = 1;
          uVar19 = sVar1 + 1;
          v_ign_coil32_state = 0x10;
        }
      }
      else {
        v_ign_coil32_state = 0;
        uVar23 = 10;
        uVar19 = sVar1 + 10;
      }
      if (0x48 < uVar19) {
        uVar19 = uVar19 - 0x48;
      }
      CC13 = uVar19;
      uVar19 = CCM3;
      CCM3 = uVar19 & 0xff9f | 0xf0;
      sVar1 = T0;
      uVar19 = -(sVar16 - sVar1);
      if ((short)uVar19 < 0) {
        uVar19 = uVar19 + 0x48;
      }
      if (uVar23 <= uVar19) {
        uVar19 = CC13IC;
        CC13IC = uVar19 | 0x80;
        return in_r4;
      }
      return in_r4;
    }
    goto code_r0x0edbba;
  case 0xb3:
    uVar20 = Ram00e06f;
    SSCEIC = uVar20;
    uVar19 = DAT_00fda2;
    if ((uVar19 & 0x4000) == 0) {
      uVar19 = DAT_00fda2;
      if ((uVar19 & 0x8000) == 0) {
        uVar23 = v_inj_pulse_req;
        uVar19 = uVar23 - in_r5;
        if (uVar19 != 0 && in_r5 <= uVar23) {
          uVar23 = DAT_00f8da;
          uVar5 = DAT_00f8da;
          if (uVar19 != uVar5 && uVar23 <= uVar19) {
            uVar20 = v_inj_pulse_req;
            __atomic(2);
            uVar23 = P2;
            P2 = uVar23 & 0xffbf;
            uVar20 = T1;
            CC6 = uVar20;
            sVar16 = CC6;
            CC6 = sVar16 + uVar19;
            uVar23 = CCM1;
            CCM1 = uVar23 & 0xf0ff | 0xd00;
            if ((uVar19 & 0x8000) != 0) {
              DAT_00f558 = 8;
              return in_r4;
            }
            sVar16 = T1;
            sVar1 = CC6;
            if ((sVar16 - sVar1 & 0x8000U) == 0) {
              uVar19 = CCM1;
              CCM1 = uVar19 & 0xf0ff;
              uVar19 = P2;
              P2 = uVar19 | 0x40;
              uVar19 = CC6IC;
              CC6IC = uVar19 | 0x80;
              DAT_00f558 = 8;
              return in_r4;
            }
            DAT_00f558 = 8;
            return in_r4;
          }
        }
        DAT_00f558 = 0xc;
      }
      else {
        DAT_00f558 = 0;
        CC6 = 9;
        uVar19 = CCM1;
        CCM1 = uVar19 & 0xf0ff | 0x600;
        cVar15 = T0._0_1_;
        bVar17 = -('9' - cVar15);
        if ((char)bVar17 < '\0') {
          bVar17 = bVar17 + 0x48;
        }
        if (0x17 < bVar17) {
          uVar19 = CC6IC;
          CC6IC = uVar19 | 0x80;
        }
      }
    }
    else {
      DAT_00f558 = 0;
      uVar19 = CC6IC;
      CC6IC = uVar19 | 0x80;
    }
    return in_r4;
  case 0xb4:
    goto code_r0x0edbba;
  case 0xb5:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xb6:
    goto code_r0x0edc90;
  case 0xb7:
    uVar19 = DP3;
    DP3 = uVar19 & 0xbfff;
    goto LAB_0e76de;
  case 0xb8:
    do {
      uVar20 = T0;
      CC13 = uVar20;
      sVar6 = CC15;
      sVar1 = CC13;
      sVar16 = T0;
    } while (sVar1 != sVar16);
    sVar16 = CC13;
    puVar12 = (undefined1 *)(sVar16 - in_r5);
    if ((short)puVar12 < 0) {
      puVar12 = puVar12 + 0x48;
    }
    if ((byte)puVar12 <= (byte)(cVar21 + 0x15U)) {
      sVar1 = CC15;
      sVar16 = v_crk_prev_stamp;
      uVar19 = sVar1 - sVar16;
      sVar16 = CC15;
      if ((sVar1 == sVar16) && (0x4b < uVar19)) {
        v_crk_tooth_per_sh = uVar19;
      }
      else {
        uVar19 = v_crk_tooth_per_sh;
      }
      if ((ushort)((uint)CONCAT11((cVar21 + 0x15U) - (byte)puVar12,uVar18) * (uint)uVar19 >> 0x10) <
          0x100) {
        uVar9 = DAT_00fe0f;
        uVar18 = MDH;
        sVar16 = CONCAT11(uVar18,uVar9);
      }
      else {
        sVar16 = -1;
      }
      CC13 = sVar16 + sVar6;
      uVar19 = DAT_00fda0;
      if ((uVar19 & 0x40) == 0) {
        uVar19 = CCM3;
        CCM3 = uVar19 & 0xff2f | 0xf0;
      }
      else {
        uVar19 = CCM3;
        CCM3 = uVar19 & 0xff1f | 0xf0;
      }
      sVar1 = CC13;
      sVar16 = T1;
      if ((sVar1 != sVar16) && (-1 < sVar1 - sVar16)) {
        v_ign_coil32_state = 8;
        return in_r4;
      }
    }
    uVar19 = CCM3;
    CCM3 = uVar19 | 0xf0;
    uVar19 = DAT_00fda0;
    if ((uVar19 & 0x40) == 0) {
      __atomic(2);
      uVar20 = T1;
      CC13 = uVar20;
      uVar19 = P2;
      P2 = uVar19 & 0xdfff;
    }
    else {
      uVar20 = T1;
      CC13 = uVar20;
    }
    uVar19 = CC13IC;
    CC13IC = uVar19 & 0xff7f;
  case 0xba:
    uVar19 = P2;
    P2 = uVar19 & 0xdfff;
    uVar19 = DAT_00fda0;
    if ((uVar19 & 0x20) != 0) {
      uVar20 = CC13;
      DAT_00f8b0 = uVar20;
      uVar19 = DAT_00fda0;
      DAT_00fda0 = uVar19 & 0xffdf;
      uVar23 = (ushort)v_ign_queue_head;
      sVar16 = *(short *)(&DAT_00f8a4 + uVar23);
      uVar19 = uVar23;
      while (sVar16 != 2) {
        uVar19 = uVar19 + 2 & 3;
        uVar20 = *(undefined2 *)(&v_ign_queue_time + uVar19);
        *(undefined2 *)(&v_ign_queue_time + uVar19) = *(undefined2 *)(&v_ign_queue_time + uVar23);
        *(undefined2 *)(&v_ign_queue_time + uVar23) = uVar20;
        sVar16 = *(short *)(&DAT_00f8a4 + uVar19);
        *(undefined2 *)(&DAT_00f8a4 + uVar19) = *(undefined2 *)(&DAT_00f8a4 + uVar23);
        *(short *)(&DAT_00f8a4 + uVar23) = sVar16;
      }
      uVar20 = T1;
      *(undefined2 *)(&v_ign_queue_time + uVar23) = uVar20;
      uVar19 = CC8IC;
      CC8IC = uVar19 | 0x80;
    }
    uVar19 = DAT_00fda0;
    if (((uVar19 & 0x40) == 0) && (uVar19 = DAT_00fd9e, (uVar19 & 0x40) != 0)) {
      unaff_r8 = CC13;
      bRam00f53d = 0;
code_r0x0ede94:
      uVar19 = P2;
      P2 = uVar19 & 0xdfff;
      uVar19 = DAT_00fd9e;
      if ((((uVar19 & 0x40) != 0) && (bRam00f53d = bRam00f53d + 1, bRam00f53d <= bRam00f52a)) &&
         (sVar16 = T1, sVar16 - unaff_r8 < 0x57e4)) {
        bVar11 = bRam00f529;
        if (3 < bRam00f529) {
          bVar11 = 3;
        }
code_r0x0edebe:
        cVar22 = T0._0_1_;
        bVar17 = -(cVar15 - cVar22);
        if ((char)bVar17 < '\0') {
          bVar17 = bVar17 + 0x48;
        }
        if (bVar17 < (byte)(bVar11 + 0x1c)) {
          uVar19 = DAT_00fda2;
          DAT_00fda2 = uVar19 | 1;
          v_ign_coil32_state = '\x0e';
          sVar1 = CC13;
          sVar16 = Ram00f884;
          CC13 = sVar1 + sVar16;
          uVar19 = CCM3;
          CCM3 = uVar19 & 0xff1f | 0xf0;
code_r0x0edee8:
          sVar1 = CC13;
          sVar16 = T1;
          if ((sVar1 != sVar16) && (-1 < sVar1 - sVar16)) {
            return in_r4;
          }
          uVar19 = CC13IC;
          CC13IC = uVar19 | 0x80;
          return in_r4;
        }
      }
    }
code_r0x0ede72:
    uVar19 = DAT_00fda2;
    DAT_00fda2 = uVar19 & 0xfffe;
    uVar23 = DAT_00fda0;
    uVar19 = DAT_00fd9e;
    uVar5 = DAT_00fda0;
    DAT_00fda0 = uVar5 & 0xffef | ((uVar23 & 0x10) >> 4 ^ (uVar19 & 0x20) >> 5) << 4;
    uVar19 = DAT_00fda0;
    DAT_00fda0 = uVar19 & 0xffbf;
    uVar19 = DAT_00fda0;
    if ((uVar19 & 0x10) == 0) {
      CC13 = 0x47;
    }
    else {
      CC13 = 0x23;
    }
    uVar19 = CCM3;
    CCM3 = uVar19 & 0xff9f | 0xf0;
    v_ign_coil32_state = 0;
    return in_r4;
  case 0xb9:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xbb:
    uVar20 = DAT_00d4b4;
    uVar23 = nvm_eeprom_read_word(uVar20);
    uVar19 = v_fuel_tc_flags;
    if ((uVar19 & 0x4000) != 0) {
      *(undefined1 *)((uint3)DAT_00f435 + 0xf4d6) = 2;
      DAT_00f435 = DAT_00f435 + 1 & 0x1f;
      if (DAT_00f435 == v_sched_q3_head) {
        uVar19 = DAT_00fd96;
        DAT_00fd96 = uVar19 | 0x100;
        v_sched_q3_head = v_sched_q3_head + 1 & 0x1f;
      }
      uVar23 = 0x3c;
      DAT_00f7cc = 0x3c;
    }
    return uVar23;
  case 0xbc:
    goto code_r0x0ede94;
  case 0xbd:
    uVar20 = DAT_00d4da;
    uVar20 = sys_wdm_answer_0(uVar20);
    DAT_00d4d8 = uVar20;
    cVar15 = DAT_00e3d9;
    if ((cVar15 == '\x02') && (cVar15 = DAT_00e3f3, cVar15 == '\0')) {
      uVar18 = DAT_00e3d8;
      DAT_00e3cb = uVar18;
      *(undefined1 *)((uint3)DAT_00f431 + 0xf436) = 0x48;
      DAT_00f431 = DAT_00f431 + 1 & 0x1f;
      if (DAT_00f431 == v_sched_q1_head) {
        uVar19 = DAT_00fd96;
        DAT_00fd96 = uVar19 | 0x40;
        v_sched_q1_head = v_sched_q1_head + 1 & 0x1f;
      }
    }
    cVar15 = DAT_00e3d9;
    if (cVar15 == '\x03') {
      bVar17 = DAT_00e3cb;
      sVar16 = DAT_00d4d8;
      DAT_00d4d8 = sVar16 - (ushort)bVar17;
      uVar20 = v_wdm_qa_result;
      uVar19 = sys_wdm_answer_idx(uVar20);
      sVar16 = DAT_00d4d8;
      DAT_00d4d8 = sVar16 + (uVar19 & 0xff);
      cVar15 = DAT_00e3f3;
      if (cVar15 != '\0') {
        *(undefined1 *)((uint3)DAT_00f431 + 0xf436) = 0x48;
        DAT_00f431 = DAT_00f431 + 1 & 0x1f;
        if (DAT_00f431 == v_sched_q1_head) {
          uVar19 = DAT_00fd96;
          DAT_00fd96 = uVar19 | 0x40;
          v_sched_q1_head = v_sched_q1_head + 1 & 0x1f;
        }
      }
    }
    cVar15 = DAT_00e3da;
    if (cVar15 == '\x1e') {
      cVar22 = DAT_00e3f3;
      cVar15 = DAT_00e3db;
      if (cVar22 == cVar15) {
        sys_wdm_err_count(0xe3d5,3,0xc,6);
        cVar15 = DAT_00e3da;
        DAT_00e3da = cVar15 + -1;
      }
      else {
        sys_wdm_err_heal(0xe3d5);
        DAT_00e3da = 0;
      }
    }
    else {
      cVar15 = DAT_00e3da;
      DAT_00e3da = cVar15 + '\x01';
    }
    cVar15 = DAT_00e3da;
    if (cVar15 == '\x1d') {
      cVar15 = DAT_00e3f3;
      if (cVar15 == '\0') {
        bVar17 = DAT_00e3d8;
        DAT_00d4d8 = *(undefined2 *)((uint3)bVar17 * 2 + 0x90722);
      }
      uVar18 = DAT_00e3f3;
      DAT_00e3db = uVar18;
    }
    cVar15 = DAT_00e3f3;
    cVar22 = (char)unaff_r6;
    if (cVar15 == '\0') {
      cVar15 = DAT_00e3dc;
      if (cVar22 == cVar15) {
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
    uVar19 = v_mon_wdm_flags;
    if (((uVar19 & 0x100) != 0) || (uVar19 = DAT_00fd98, (uVar19 & 0x4000) != 0)) {
      bVar17 = DAT_00e3d8;
      DAT_00d4d8 = *(undefined2 *)((uint3)bVar17 * 2 + 0x90722);
    }
    uVar18 = DAT_00d4d8._1_1_;
    DAT_00e3e8 = uVar18;
    uVar18 = DAT_00d4d8._0_1_;
    DAT_00e3e9 = uVar18;
    bVar4 = DAT_00e3f2;
    uVar20 = v_mon_alive_bits;
    DAT_00d4da = uVar20;
    uVar18 = DAT_00d4da._0_1_;
    DAT_00e3ea = uVar18;
    bVar11 = DAT_00d4da._1_1_;
    bVar17 = DAT_00d4da._0_1_;
    DAT_00d4da._0_1_ = bVar17 & ~(bVar11 ^ bVar4);
    bVar17 = DAT_00d4da._0_1_;
    DAT_00d4da._0_1_ = bVar17 | (bVar11 ^ bVar4) & bVar4;
    DAT_00d4da._1_1_ = bVar4;
    uVar20 = DAT_00d4da;
    v_mon_alive_bits = uVar20;
    cVar15 = DAT_00e3de;
    if (cVar15 == '\a') {
      bVar17 = DAT_00e3dd;
      if ((bVar4 & 0x3e ^ bVar17 & 0x3e) == 0x3e) {
        sys_wdm_err_heal(0xe3d7);
      }
      else {
        sys_wdm_err_count(0xe3d7,3,0xc,7);
      }
      DAT_00e3dd = bVar4;
      DAT_00e3de = 0;
    }
    else {
      cVar15 = DAT_00e3de;
      DAT_00e3de = cVar15 + '\x01';
    }
LAB_0e74d2:
    DAT_00e3eb = 0;
    DAT_00e3ec = 0;
    DAT_00e3ed = 0;
    DAT_00e3ee = 0;
    DAT_00e3e7 = 0xad;
    goto LAB_0e759a;
  case 0xbe:
    goto code_r0x0ede72;
  case 0xbf:
    DAT_00f51b = (byte)in_r3 | 0x40;
    uVar20 = v_odrvA_out;
    DAT_00f51c = (byte)((ushort)uVar20 >> 0xc) | 0x50;
    DAT_00f51d = 0xb0;
    DAT_00f525 = 6;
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
    return CONCAT11(cVar21,0xb0);
  case 0xc0:
    uVar19 = DAT_00fd9e;
    if (((uVar19 & 0x40) != 0) && (sVar16 = T1, sVar16 - unaff_r8 < 0x57e4)) {
      bVar17 = bRam00f529;
      if (3 < bRam00f529) {
        bVar17 = 3;
      }
      cVar22 = T0._0_1_;
      bVar11 = -(cVar15 - cVar22);
      if ((char)bVar11 < '\0') {
        bVar11 = bVar11 + 0x48;
      }
      if (bVar11 < (byte)(bVar17 + 0x1c)) {
        uVar19 = P2;
        P2 = uVar19 | 0x2000;
        uVar19 = DAT_00fda2;
        DAT_00fda2 = uVar19 | 1;
        sVar1 = CC13;
        sVar16 = Ram00f882;
        CC13 = sVar1 + sVar16;
        uVar19 = CCM3;
        CCM3 = uVar19 & 0xff2f | 0xf0;
        sVar1 = CC13;
        sVar16 = T1;
        if ((sVar1 != sVar16) && (-1 < sVar1 - sVar16)) {
          v_ign_coil32_state = 10;
          return in_r4;
        }
        uVar19 = CC13IC;
        CC13IC = uVar19 | 0x80;
        v_ign_coil32_state = 10;
        return in_r4;
      }
    }
    uVar19 = P2;
    P2 = uVar19 & 0xdfff;
    goto code_r0x0ede72;
  case 0xc1:
    goto code_r0x0e14de;
  case 0xc2:
    sVar1 = CC15;
    sVar16 = v_crk_prev_stamp;
    puVar12 = (undefined1 *)(sVar1 - sVar16);
    sVar16 = CC15;
    if ((sVar1 == sVar16) && ((undefined1 *)0x4b < puVar12)) {
      v_crk_tooth_per_sh = puVar12;
    }
    else {
      puVar12 = (undefined1 *)v_crk_tooth_per_sh;
    }
    uVar19 = v_ign_dwell_active;
    if (0x493e < uVar19) {
      uVar19 = 0x493e;
    }
    uVar19 = (ushort)(CONCAT22(uVar19 >> 8,uVar19 << 8) / ZEXT24(puVar12));
    uVar23 = PSW;
    if (((uVar23 & 4) != 0) || (0x11ff < uVar19)) {
      uVar19 = 0x1200;
    }
    sVar16 = CC13;
    puVar12 = (undefined1 *)(sVar16 - in_r5);
    if ((short)puVar12 < 0) {
      puVar12 = puVar12 + 0x48;
    }
    bVar17 = (byte)((in_r4 + 0x1400) - uVar19 >> 8);
    if (in_r4 + 0x1400 < uVar19) {
      bVar17 = 0;
    }
    if ((byte)puVar12 < bVar17) {
      sVar16 = CC13;
      sVar1 = CC13;
      uVar19 = sVar1 + 1;
      if (0x48 < uVar19) {
        uVar19 = sVar1 - 0x47;
      }
      CC13 = uVar19;
      uVar19 = CCM3;
      CCM3 = uVar19 & 0xff9f | 0xf0;
      sVar1 = T0;
      sVar16 = -(sVar16 - sVar1);
      if (sVar16 < 0) {
        sVar16 = sVar16 + 0x48;
      }
      if (sVar16 != 0) {
        uVar19 = CC13IC;
        CC13IC = uVar19 | 0x80;
        return in_r4;
      }
      return in_r4;
    }
code_r0x0edbba:
    do {
      uVar20 = T0;
      CC13 = uVar20;
      sVar6 = CC15;
      sVar1 = CC13;
      sVar16 = T0;
    } while (sVar1 != sVar16);
    sVar1 = CC15;
    sVar16 = v_crk_prev_stamp;
    uVar19 = sVar1 - sVar16;
    sVar16 = CC15;
    if ((sVar1 == sVar16) && (0x4b < uVar19)) {
      v_crk_tooth_per_sh = uVar19;
    }
    else {
      uVar19 = v_crk_tooth_per_sh;
    }
    puVar12 = (undefined1 *)v_ign_dwell_active;
    if ((ushort)((uint)uVar19 * 0x1200 >> 0x10) < 0x100) {
      uVar10 = DAT_00fe0f;
      uVar9 = MDH;
      puVar13 = (undefined1 *)CONCAT11(uVar9,uVar10);
    }
    else {
      puVar13 = (undefined1 *)0xffff;
    }
    if ((undefined1 *)0x493e < puVar13) {
      puVar13 = (undefined1 *)0x493e;
    }
    if (puVar12 <= puVar13) {
      puVar13 = puVar12;
    }
    sVar16 = CC13;
    puVar12 = (undefined1 *)(sVar16 - in_r5);
    if ((short)puVar12 < 0) {
      puVar12 = puVar12 + 0x48;
    }
    if ((byte)puVar12 <= (byte)(cVar21 + 0x15U)) {
      if ((ushort)((uint)CONCAT11((cVar21 + 0x15U) - (byte)puVar12,uVar18) * (uint)uVar19 >> 0x10) <
          0x100) {
        uVar9 = DAT_00fe0f;
        uVar18 = MDH;
        sVar16 = CONCAT11(uVar18,uVar9);
      }
      else {
        sVar16 = -1;
      }
      CC13 = (sVar16 - (short)puVar13) + sVar6;
      uVar19 = v_ign_coil_cut_lat;
      if ((uVar19 & 2) == 0) {
        uVar19 = CCM3;
        CCM3 = uVar19 & 0xff2f | 0xf0;
      }
      else {
        uVar19 = CCM3;
        CCM3 = uVar19 & 0xff1f | 0xf0;
        uVar19 = DAT_00fda0;
        DAT_00fda0 = uVar19 | 0x40;
      }
      sVar1 = CC13;
      sVar16 = T1;
      if ((sVar1 != sVar16) && (-1 < sVar1 - sVar16)) {
        v_ign_coil32_state = 4;
        return in_r4;
      }
    }
    uVar19 = CCM3;
    CCM3 = uVar19 | 0xf0;
    uVar19 = DAT_00fda0;
    if ((uVar19 & 0x40) == 0) {
      __atomic(2);
      uVar20 = T1;
      CC13 = uVar20;
      uVar19 = P2;
      P2 = uVar19 | 0x2000;
    }
    else {
      uVar20 = T1;
      CC13 = uVar20;
    }
    uVar19 = CC13IC;
    CC13IC = uVar19 & 0xff7f;
    unaff_r8 = DAT_00f88c;
code_r0x0edc90:
    v_ign_coil32_state = 6;
    uVar19 = DAT_00fda0;
    if ((uVar19 & 0x40) == 0) {
      uVar19 = P2;
      P2 = uVar19 | 0x2000;
      uVar19 = DAT_00fda0;
      DAT_00fda0 = uVar19 | 0x20;
      uVar20 = CC13;
      DAT_00f8ae = uVar20;
      uVar20 = CC13;
      DAT_00f8d6 = uVar20;
    }
    sVar16 = T1;
    sVar16 = unaff_r8 + sVar16;
    uVar19 = (ushort)DAT_00f541;
    *(undefined2 *)(&DAT_00f8a4 + uVar19) = 2;
    *(short *)(&v_ign_queue_time + uVar19) = sVar16;
    while ((byte)uVar19 != v_ign_queue_head) {
      uVar23 = uVar19 - 2 & 3;
      if (*(short *)(&v_ign_queue_time + uVar23) - sVar16 < 0) goto code_r0x0edd00;
      uVar20 = *(undefined2 *)(&v_ign_queue_time + uVar23);
      *(short *)(&v_ign_queue_time + uVar23) = sVar16;
      *(undefined2 *)(&v_ign_queue_time + uVar19) = uVar20;
      uVar20 = *(undefined2 *)(&DAT_00f8a4 + uVar23);
      *(undefined2 *)(&DAT_00f8a4 + uVar23) = *(undefined2 *)(&DAT_00f8a4 + uVar19);
      *(undefined2 *)(&DAT_00f8a4 + uVar19) = uVar20;
      sVar16 = *(short *)(&v_ign_queue_time + uVar23);
      uVar19 = uVar23;
    }
    Ram00fe90 = sVar16;
    uVar19 = CCM2;
    CCM2 = uVar19 & 0xfff1 | 0xf;
    sVar1 = Ram00fe90;
    sVar16 = T1;
    if ((sVar1 == sVar16) || (sVar1 - sVar16 < 0)) {
      uVar19 = CC8IC;
      CC8IC = uVar19 | 0x80;
    }
code_r0x0edd00:
    DAT_00f541 = DAT_00f541 + 2 & 3;
    puVar12 = (undefined1 *)DAT_00f88a;
    sVar1 = CC15;
    sVar16 = v_crk_prev_stamp;
    uVar19 = sVar1 - sVar16;
    sVar16 = CC15;
    if ((sVar1 == sVar16) && (0x4b < uVar19)) {
      v_crk_tooth_per_sh = uVar19;
    }
    else {
      uVar19 = v_crk_tooth_per_sh;
    }
    if ((ushort)((uint)uVar19 * 0x1200 >> 0x10) < 0x100) {
      uVar9 = DAT_00fe0f;
      uVar18 = MDH;
      puVar13 = (undefined1 *)CONCAT11(uVar18,uVar9);
    }
    else {
      puVar13 = (undefined1 *)0xffff;
    }
    if ((undefined1 *)0x493e < puVar13) {
      puVar13 = (undefined1 *)0x493e;
    }
    if (puVar12 <= puVar13) {
      puVar13 = puVar12;
    }
    sVar16 = CC13;
    CC13 = puVar13 + sVar16;
    uVar19 = CCM3;
    CCM3 = uVar19 & 0xff1f | 0xf0;
    sVar1 = CC13;
    sVar16 = T1;
    if ((sVar1 != sVar16) && (-1 < sVar1 - sVar16)) {
      return in_r4;
    }
    uVar19 = CC13IC;
    CC13IC = uVar19 | 0x80;
    return in_r4;
  case 0xc3:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xc4:
    uVar19 = P2;
    P2 = uVar19 & 0xdfff;
    return in_r4;
  case 0xc5:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xc6:
    uVar19 = P2;
    P2 = uVar19 & 0xdfff;
    return in_r4;
  case 199:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 200:
    if (cVar22 != v_ign_coil14_state) {
      uVar19 = CC12IC;
      CC12IC = uVar19 | 0x80;
      return in_r4;
    }
    return in_r4;
  case 0xc9:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xca:
    if (cVar22 != v_ign_coil32_state) {
      uVar19 = CC13IC;
      CC13IC = uVar19 | 0x80;
    }
    return in_r4;
  case 0xcb:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xcc:
  case 0xce:
    goto code_r0x0e0100;
  case 0xcd:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xcf:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xd0:
    uVar19 = DAT_00fda0;
    if ((uVar19 & 4) != 0) {
      uVar19 = CCM3;
      CCM3 = uVar19 | 0xf;
      __atomic(2);
      uVar20 = T1;
      CC12 = uVar20;
      uVar19 = P2;
      P2 = uVar19 & 0xefff;
      uVar20 = CC12;
      DAT_00f8aa = uVar20;
      uVar19 = DAT_00fda0;
      DAT_00fda0 = uVar19 & 0xfffb;
      v_ign_coil14_state = '\b';
      uVar19 = CC12IC;
      CC12IC = uVar19 | 0x80;
    }
    goto code_r0x0edfe4;
  case 0xd1:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xd2:
    uVar19 = DAT_00fda0;
    if ((uVar19 & 0x20) != 0) {
      uVar19 = CCM3;
      CCM3 = uVar19 | 0xf0;
      __atomic(2);
      uVar20 = T1;
      CC13 = uVar20;
      uVar19 = P2;
      P2 = uVar19 & 0xdfff;
      uVar20 = CC13;
      DAT_00f8b0 = uVar20;
      uVar19 = DAT_00fda0;
      DAT_00fda0 = uVar19 & 0xffdf;
      v_ign_coil32_state = '\b';
      uVar19 = CC13IC;
      CC13IC = uVar19 | 0x80;
    }
code_r0x0edfe4:
    __atomic(1);
    uVar19 = CC8IC;
    CC8IC = uVar19 | 0x80;
    uVar19 = v_ign_queue_head + 2 & 3;
    v_ign_queue_head = (byte)uVar19;
    if (v_ign_queue_head != DAT_00f541) {
      Ram00fe90 = *(undefined2 *)(uVar19 - 0x760);
      uVar19 = CCM2;
      CCM2 = uVar19 & 0xfff1 | 0xf;
      sVar1 = Ram00fe90;
      sVar16 = T1;
      if ((sVar1 == sVar16) || (sVar1 - sVar16 < 0)) {
        uVar19 = CC8IC;
        CC8IC = uVar19 | 0x80;
      }
    }
    return in_r4;
  case 0xd3:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xd4:
    pbVar14 = (byte *)&uStack_4;
    uStack_4 = 0xfbea;
    uVar19 = DAT_00fd96;
    if ((uVar19 & 0x1000) != 0) {
      uVar19 = DAT_00fd96;
      DAT_00fd96 = uVar19 & 0xefff;
      pbVar14 = (undefined1 *)0xf4fd;
      uVar19 = SSCEIC;
      SSCEIC = uVar19 & 0xffbf;
      uVar19 = SSCCON;
      SSCCON = uVar19 & 0x7fff;
      Ram00feb4 = 0x17;
      uVar19 = SSCCON;
      SSCCON = uVar19 & 0xffe8 | 0x7f;
      uVar19 = SSCCON;
      SSCCON = uVar19 & 0xf0ff | 0xf000;
      uVar19 = SSCCON;
      SSCCON = uVar19 | 0x8000;
      uVar19 = SSCEIC;
      SSCEIC = uVar19 | 0x40;
    }
    uVar19 = DAT_00fd98;
    DAT_00fd98 = uVar19 | 0x800;
    uVar19 = P6;
    P6 = uVar19 & 0xff7f;
    Ram00f0b0 = (ushort)*pbVar14;
    return in_r4;
  case 0xd5:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xd6:
    uVar19 = SSCEIC;
    SSCEIC = uVar19 & 0xffbf;
    uVar19 = SSCCON;
    SSCCON = uVar19 & 0x7fff;
    uVar19 = DP3;
    DP3 = uVar19 & 0xdfff;
    uVar19 = DP3;
    DP3 = uVar19 & 0xfdff;
    uVar19 = P3;
    P3 = uVar19 | 0x100;
    uVar19 = DP3;
    DP3 = uVar19 | 0x100;
    Ram00feb4 = 0x2f;
    __atomic(1);
    uVar19 = SSCCON;
    SSCCON = uVar19 & 0xffb8 | 0x7f;
    __atomic(1);
    uVar19 = SSCCON;
    SSCCON = uVar19 & 0x20ff | 0x1f00;
    uVar20 = DAT_00fd98;
    uVar23 = SSCCON;
    uVar19 = DAT_00fd98;
    DAT_00fd98 = uVar19 & 0xefff | ((uVar23 & 0x40) >> 6 ^ 1) << 0xc;
    uVar19 = DAT_00fd98;
    DAT_00fd98 = uVar19 | 0x800;
    Ram00fcf4 = 0xe3e7;
    Ram00fcf2 = 0xe3f0;
    Ram00feca = 0x509;
    Ram00fec8 = 0x309;
    SSCTIC = 0x7d;
    SSCRIC = 0x7c;
    uVar19 = SSCCON;
    SSCCON = uVar19 | 0x8000;
    uVar19 = SSCEIC;
    SSCEIC = uVar19 | 0x40;
    uVar19 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar19 | 0x200;
    uVar19 = SSCTIC;
    SSCTIC = uVar19 | 0x80;
    uVar19 = P3;
    P3 = uVar19 & 0xfff7;
    uVar19 = DAT_00d4ea;
    DAT_00e3d1 = (char)((uVar19 & 0x3ff) >> 2);
    return in_r4;
  case 0xd7:
    goto code_r0x0edee8;
  case 0xd8:
    uVar19 = SSCEIC;
    SSCEIC = uVar19 & 0xffbf;
    uVar19 = SSCCON;
    SSCCON = uVar19 & 0x7fff;
    Ram00feb4 = 0x17;
    uVar19 = SSCCON;
    SSCCON = uVar19 & 0xfff8 | 0x7f;
    uVar19 = SSCCON;
    SSCCON = uVar19 & 0xf0ff | 0xf000;
    uVar19 = SSCCON;
    SSCCON = uVar19 | 0x8000;
    uVar19 = SSCEIC;
    SSCEIC = uVar19 | 0x40;
    uVar19 = DAT_00fd98;
    DAT_00fd98 = uVar19 | 0x800;
    uVar19 = P6;
    P6 = uVar19 & 0xffef;
    Ram00f0b0 = (ushort)bRam0f3518;
    return in_r4;
  case 0xd9:
  case 0xdf:
    puVar12 = (undefined1 *)(DAT_00f56b - in_r3);
    if ((short)puVar12 < 0) {
      puVar12 = puVar12 + 0x48;
    }
    sVar16 = CC1;
    puVar13 = (undefined1 *)(sVar16 - in_r3);
    if ((short)puVar13 < 0) {
      puVar13 = puVar13 + 0x48;
    }
    if (puVar13 <= puVar12) {
      uVar19 = CC1IC;
      CC1IC = uVar19 | 0x80;
    }
    if (DAT_00f55a == 10) {
      uVar8 = v_cam_crk_flags;
      uVar20 = DAT_00fda2;
      if ((bool)((byte)((ushort)uVar8 >> 0xf) ^ ((byte)((ushort)uVar20 >> 8) & 8) >> 3)) {
        puVar12 = (undefined1 *)(DAT_00f555 + 0x2d);
        if (0x48 < puVar12) {
          puVar12 = (undefined1 *)(DAT_00f555 - 0x1b);
        }
        CC4 = puVar12;
        puVar12 = (undefined1 *)(DAT_00f56b - 0x2d);
        if ((short)puVar12 < 0) {
          puVar12 = (undefined1 *)(DAT_00f56b + 0x1b);
        }
        sVar16 = CC4;
        puVar13 = (undefined1 *)((ushort)DAT_00f56b - sVar16);
        if ((short)puVar13 < 0) {
          puVar13 = puVar13 + 0x48;
        }
        if (puVar13 <= puVar12) {
          puVar12 = (undefined1 *)-(short)puVar12;
          if (puVar12 != (undefined1 *)0x0) {
            if ((short)puVar12 < 0) {
              puVar12 = puVar12 + 0x48;
            }
            uVar19 = v_crk_tooth_per_sh;
            uVar2 = ZEXT24(puVar12) * (uint)uVar19;
            if ((uVar2 < 0x40000) &&
               (uVar19 = DAT_00f8d8, ((ushort)uVar2 >> 2 | (short)(uVar2 >> 0x10) << 0xe) < uVar19))
            goto LAB_0ed448;
          }
          uVar19 = CC4IC;
          CC4IC = uVar19 | 0x80;
        }
      }
      else {
        puVar12 = (undefined1 *)(DAT_00f56b - in_r3);
        if ((short)puVar12 < 0) {
          puVar12 = puVar12 + 0x48;
        }
        sVar16 = CC4;
        puVar13 = (undefined1 *)(sVar16 - in_r3);
        if ((short)puVar13 < 0) {
          puVar13 = puVar13 + 0x48;
        }
        if (puVar13 <= puVar12) {
          uVar19 = CC4IC;
          CC4IC = uVar19 | 0x80;
        }
      }
    }
    else {
      uVar19 = v_cam_crk_flags;
      if (((uVar19 & 0x8000) != 0) &&
         (((DAT_00f55a == 0x10 || (DAT_00f55a == 0x16)) || (DAT_00f55a == 0x12)))) {
        puVar12 = (undefined1 *)(DAT_00f56b - in_r3);
        if ((short)puVar12 < 0) {
          puVar12 = puVar12 + 0x48;
        }
        puVar13 = (undefined1 *)(-in_r3 + 0x2d);
        if ((short)puVar13 < 0) {
          puVar13 = (undefined1 *)(-in_r3 + 0x75);
        }
        if (puVar13 <= puVar12) {
          uVar19 = DAT_00fda4;
          DAT_00fda4 = uVar19 | 8;
          if ((DAT_00f54c != '\0') && ((DAT_00f55a == 0x10 || (DAT_00f55a == 0x16)))) {
            uVar19 = CC4IC;
            CC4IC = uVar19 | 0x80;
          }
        }
      }
    }
LAB_0ed448:
    uVar20 = DAT_00fda2;
    uVar23 = v_cam_crk_flags;
    uVar19 = DAT_00fda2;
    DAT_00fda2 = uVar19 & 0xf7ff | (uVar23 >> 0xf) << 0xb;
    return in_r4;
  case 0xda:
  case 0xde:
  case 0xe0:
    do {
    } while( true );
  case 0xdb:
    sVar16 = T1;
    uVar19 = sVar16 + param_2;
    CC5 = uVar19;
    uVar23 = CCM1;
    CCM1 = uVar23 & 0xff2f | 0xf0;
    if (param_2 < 0x8000) {
      sVar16 = T1;
      sVar1 = CC5;
      uVar19 = sVar16 - sVar1;
      if (uVar19 < 0x8000) {
        uVar23 = CCM1;
        CCM1 = uVar23 | 0xf0;
        uVar23 = P2;
        P2 = uVar23 | 0x20;
      }
    }
    return uVar19;
  case 0xdc:
    uVar19 = SSCEIC;
    SSCEIC = uVar19 & 0xffbf;
    uVar19 = SSCCON;
    SSCCON = uVar19 & 0x7fff;
    Ram00feb4 = 0x17;
    uVar19 = SSCCON;
    SSCCON = uVar19 & 0xfff8 | 0x7f;
    uVar19 = SSCCON;
    SSCCON = uVar19 & 0xf0ff | 0xf000;
    uVar19 = SSCCON;
    SSCCON = uVar19 | 0x8000;
    uVar19 = SSCEIC;
    SSCEIC = uVar19 | 0x40;
    uVar19 = DAT_00fd98;
    DAT_00fd98 = uVar19 | 0x800;
    uVar19 = P6;
    P6 = uVar19 & 0xfff7;
    Ram00feb0 = 0x96;
    return in_r4;
  case 0xdd:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xe1:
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
code_r0x0e16e8:
    param_4 = param_4 | 0x8000;
code_r0x0e1cc6:
    param_4 = param_4 | 0x8000;
code_r0x0e1ebe:
    param_4 = param_4 | 0x8000;
code_r0x0e26c6:
    uVar19 = func_0x0001a4(param_4 | 0x8000);
    return uVar19;
  case 0xe2:
    uVar19 = SSCEIC;
    SSCEIC = uVar19 & 0xffbf;
    uVar19 = SSCCON;
    SSCCON = uVar19 & 0x7fff;
    Ram00feb4 = 0x17;
    uVar19 = SSCCON;
    SSCCON = uVar19 & 0xffc0 | 0x7f;
    uVar19 = SSCCON;
    SSCCON = uVar19 & 0xf0ff | 0xf000;
    uVar19 = SSCCON;
    SSCCON = uVar19 | 0x8000;
    uVar19 = SSCEIC;
    SSCEIC = uVar19 | 0x40;
    uVar19 = DAT_00fd98;
    DAT_00fd98 = uVar19 | 0x800;
    uVar19 = P8;
    P8 = uVar19 | 1;
    sVar16 = T1;
    do {
      sVar1 = T1;
    } while ((ushort)(sVar1 - sVar16) < 2);
    uVar19 = DAT_00fdaa;
    if (((uVar19 & 0x100) == 0) || (uVar19 = P3, (uVar19 & 0x100) != 0)) {
      uVar20 = DAT_00fdaa;
      uVar19 = DAT_00fdaa;
      uVar23 = DAT_00fdaa;
      DAT_00fdaa = uVar23 & 0xfeff | ((uVar19 & 0x80) >> 7) << 8;
      uVar20 = DAT_00fb4a;
      Ram00feb0 = uVar20;
    }
    else {
      uVar19 = v_ssc_job_flags;
      v_ssc_job_flags = uVar19 & 0xfeff;
      uVar19 = v_ssc_job_flags;
      v_ssc_job_flags = uVar19 | 1;
      uVar19 = P8;
      P8 = uVar19 & 0xfffe;
      uVar19 = DAT_00fd98;
      DAT_00fd98 = uVar19 & 0xf7ff;
    }
    return in_r4;
  case 0xe3:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xe4:
    cVar15 = SSCRB;
    if (cVar15 == cVar22) {
      if (&stack0x0000 == (undefined1 *)0xf505) {
        uVar19 = v_ssc_job_flags;
        v_ssc_job_flags = uVar19 & 0x7fff;
      }
    }
    else {
      uVar19 = v_ssc_job_flags;
      v_ssc_job_flags = uVar19 | 0x80;
      uVar19 = v_ssc_job_flags;
      v_ssc_job_flags = uVar19 & 0x7fff;
    }
    uVar19 = P6;
    P6 = uVar19 | 0x80;
    uVar19 = DAT_00fd98;
    DAT_00fd98 = uVar19 & 0xf7ff;
    return in_r4;
  case 0xe6:
    uVar19 = SSCCON;
    if ((uVar19 & 0x4000) == 0) {
      uVar19 = v_mon_wdm_flags;
      v_mon_wdm_flags = uVar19 & 0xfdff;
      uVar19 = SSCEIC;
      SSCEIC = uVar19 & 0xffbf;
      uVar19 = SSCCON;
      SSCCON = uVar19 & 0x7fff;
      SSCCON = 0x4617;
      uVar19 = SSCCON;
      SSCCON = uVar19 | 0x8000;
      uVar19 = SSCEIC;
      SSCEIC = uVar19 | 0x40;
      Ram00f0b0 = 0xffff;
    }
    else {
      uVar19 = v_ssc_job_flags;
      v_ssc_job_flags = uVar19 & 0xbfff;
      uVar19 = P3;
      P3 = uVar19 | 0x2000;
      uVar19 = DP3;
      DP3 = uVar19 | 0x2000;
      uVar19 = P3;
      P3 = uVar19 | 0x200;
      uVar19 = DP3;
      DP3 = uVar19 | 0x200;
      uVar19 = DP3;
      DP3 = uVar19 & 0xfeff;
      uVar19 = P3;
      P3 = uVar19 | 8;
      uVar19 = DAT_00fd98;
      DAT_00fd98 = uVar19 & 0xf7ff;
    }
    return in_r4;
  case 0xe7:
    goto code_r0x0e16e8;
  case 0xe8:
    uVar23 = P6;
    P6 = uVar23 | 0x10;
    uVar18 = SSCRB;
    *(undefined1 *)((uint3)(uVar19 & 0x3fff) + 0xf0000) = uVar18;
    if (uVar19 + 1 == DAT_00f525 - 0xaf5) {
      uVar19 = v_ssc_job_flags;
      v_ssc_job_flags = uVar19 & 0xdfff;
      uVar19 = DAT_00fd98;
      DAT_00fd98 = uVar19 & 0xf7ff;
      uVar19 = DAT_00fd98;
      if ((uVar19 & 8) != 0) {
        uVar19 = T2IC;
        T2IC = uVar19 & 0xff3f | 0xc0;
      }
    }
    else {
      uVar19 = P6;
      P6 = uVar19 & 0xffef;
      Ram00f0b0 = (ushort)*(byte *)((uint3)(in_r1 + 1 & 0x3fff) + 0xf0000);
    }
    return in_r4;
  case 0xe9:
  case 0xed:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xea:
  case 0xee:
  case 0xf0:
    do {
    } while( true );
  case 0xeb:
    sVar1 = CC15;
    sVar16 = v_crk_prev_stamp;
    uVar19 = sVar1 - sVar16;
    if (uVar19 < 0x5162) {
      if (0x4b < uVar19) {
        uVar2 = ((uint)in_r4 * (uint)in_r4) / (uint)unaff_r6;
        uVar3 = CONCAT22(uVar19 >> 8,uVar19 * 0x100) / (uVar2 & 0xffff);
        uVar23 = (ushort)uVar3;
        if ((short)uVar2 == 0 || 0xffff < uVar3) {
          uVar23 = 0xffff;
        }
        Ram00f998 = uVar23;
        in_r4 = uVar19;
        if ((uVar23 < 0x181) && (0x7f < uVar23)) {
          uVar20 = P8;
          if (in_r3 != 1) {
            return uVar19;
          }
          uVar23 = v_crk_sync_flags;
          v_crk_sync_flags = uVar23 | 0x100;
          uVar23 = v_cam_crk_flags;
          v_cam_crk_flags = uVar23 | 0x2000;
          uVar23 = v_crk_sync_flags;
          v_crk_sync_flags = uVar23 | 0x20;
          uVar23 = v_crk_sync_flags;
          v_crk_sync_flags = uVar23 & 0x7fff;
          if (0x4e2 < uVar19) {
            uVar23 = v_crk_sync_flags;
            v_crk_sync_flags = uVar23 | 0x8000;
            return uVar19;
          }
          return uVar19;
        }
      }
      uVar19 = T78CON;
      T78CON = uVar19 & 0xffbf;
      uVar19 = v_crk_sync_flags;
      v_crk_sync_flags = uVar19 | 0x20;
      uVar19 = v_crk_sync_flags;
      v_crk_sync_flags = uVar19 | 0x40;
      CC24 = 0x8002;
      T7 = 0x8001;
      uVar19 = S0EIC;
      S0EIC = uVar19 & 0xff7f;
      uVar19 = T78CON;
      T78CON = uVar19 | 0x40;
    }
    else {
      uVar19 = S0EIC;
      S0EIC = uVar19 & 0xffbf;
      uVar19 = T6IC;
      T6IC = uVar19 & 0xffbf;
      uVar19 = S0TIC;
      S0TIC = uVar19 & 0xffbf;
      uVar19 = CC6IC;
      CC6IC = uVar19 & 0xffbf;
      uVar19 = CC15IC;
      CC15IC = uVar19 & 0xffbf;
      uVar19 = T5IC;
      T5IC = uVar19 & 0xffbf;
      uVar19 = T4IC;
      T4IC = uVar19 & 0xffbf;
      uVar19 = T4CON;
      T4CON = uVar19 & 0xffbf;
      uVar19 = T01CON;
      T01CON = uVar19 & 0xffbf;
      uVar19 = T78CON;
      T78CON = uVar19 & 0xffbf;
      uVar19 = v_crk_sync_flags;
      v_crk_sync_flags = uVar19 | 0x80;
      uVar19 = v_crk_sync_flags;
      v_crk_sync_flags = uVar19 | 0x40;
      sVar16 = DAT_00f99a;
      DAT_00f99a = sVar16 + 1;
    }
    return in_r4;
  case 0xec:
    uVar18 = SSCRB;
    if (&stack0x0000 == (undefined1 *)0xf52b) {
      uVar19 = v_ssc_job_flags;
      v_ssc_job_flags = uVar19 & 0xf7ff;
      uVar19 = P6;
      P6 = uVar19 | 8;
      uVar19 = DAT_00fd98;
      DAT_00fd98 = uVar19 & 0xf7ff;
    }
    else {
      Ram00feb0 = 0xffff;
    }
    return in_r4;
  case 0xef:
    goto code_r0x0ed6e6;
  case 0xf1:
    bVar17 = CC4IC._0_1_;
    bRam0fcf25 = bRam0fcf25 ^ bVar17;
    uVar19 = CC4IC;
    CC4IC = uVar19 ^ 0xf8f3;
    uVar19 = CC4IC;
    CC4IC = uVar19 ^ 0x8349;
    if ((uVar19 ^ 0x8349) == 0) {
      can_isotp_send_fc();
      DAT_00c056 = 0;
    }
    return unaff_r8;
  case 0xf2:
    uVar20 = Ram00feb2;
    DAT_00fb48 = uVar20;
    uVar19 = DAT_00fdaa;
    if ((uVar19 & 0x40) == 0) {
      uVar19 = v_ssc_job_flags;
      v_ssc_job_flags = uVar19 & 0xfeff;
      uVar19 = P8;
      P8 = uVar19 & 0xfffe;
      uVar19 = DAT_00fd98;
      DAT_00fd98 = uVar19 & 0xf7ff;
    }
    else {
      uVar19 = DAT_00fdaa;
      DAT_00fdaa = uVar19 & 0xffbf;
      uVar19 = DAT_00fdaa;
      if ((uVar19 & 0x20) != 0) {
        uVar19 = DAT_00fdaa;
        DAT_00fdaa = uVar19 & 0xffdf;
        uVar19 = SSCEIC;
        SSCEIC = uVar19 & 0xffbf;
        uVar19 = P3;
        P3 = uVar19 & 0xdfff;
        uVar19 = SSCCON;
        SSCCON = uVar19 & 0x7fff;
        Ram00feb4 = 0x17;
        uVar19 = SSCCON;
        SSCCON = uVar19 & 0xffe0 | 0x7f;
        uVar19 = SSCCON;
        SSCCON = uVar19 & 0xf0ff | 0xf000;
        uVar19 = SSCCON;
        SSCCON = uVar19 | 0x8000;
        uVar19 = P3;
        P3 = uVar19 | 0x2000;
        uVar19 = SSCEIC;
        SSCEIC = uVar19 | 0x40;
      }
      uVar20 = DAT_00fb4c;
      Ram00feb0 = uVar20;
    }
    return in_r4;
  case 0xf3:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xf4:
    uVar19 = v_ssc_job_flags;
    v_ssc_job_flags = uVar19 | 0x80;
    uVar19 = v_ssc_job_flags;
    v_ssc_job_flags = uVar19 & 0x7fff;
    uVar19 = P6;
    P6 = uVar19 | 0x80;
    uVar19 = DAT_00fd98;
    DAT_00fd98 = uVar19 & 0xf7ff;
    return in_r4;
  case 0xf5:
    DAT_00f89e = uVar19;
    uVar19 = DAT_00fd9e;
    DAT_00fd9e = uVar19 | 0x100;
    DAT_00c28b = cVar22 + 0x7fU;
    if ((byte)(cVar22 + 0x7fU) < 0x80) {
      uVar19 = v_ign_coil_diag_cut;
      v_ign_coil_diag_cut = uVar19 & 0xfffe;
    }
    else {
      uVar19 = v_ign_coil_diag_cut;
      v_ign_coil_diag_cut = uVar19 | 1;
    }
    uVar19 = DAT_00fda0;
    DAT_00fda0 = uVar19 & 0xfeff;
    uVar19 = DAT_00fda0;
    if (((uVar19 & 0x200) != 0) || (uVar19 = P2, (uVar19 & 0x1000) != 0)) {
      sVar1 = DAT_00f8a8;
      sVar16 = DAT_00f88e;
      sVar6 = v_adc_scan_t1;
      if (sVar1 + sVar16 == sVar6 || (sVar1 + sVar16) - sVar6 < 0) {
        uVar19 = v_crk_sync_flags;
        if ((uVar19 & 0x10) == 0) {
          sVar16 = Ram00f95c;
          uVar19 = Ram00f95a;
          if ((sVar16 == 0) && (uVar19 < 0x2bf2)) {
            uVar19 = DAT_00fd9e;
            if ((uVar19 & 0x20) == 0) {
              uVar23 = P2;
              uVar19 = PSW;
              PSW = uVar19 & 0xfffd | ((uVar23 & 0x2000) >> 0xd) << 1;
            }
            sVar16 = DAT_00f8b0;
            sVar1 = v_adc_scan_t1;
            if (-1 < sVar16 - sVar1) goto LAB_0ee18e;
            uVar23 = P2;
            uVar19 = PSW;
            PSW = uVar19 & 0xfffd | ((uVar23 & 0x2000) >> 0xd) << 1;
          }
        }
        sVar16 = DAT_00f850;
        if (sVar16 == -1) {
          DAT_00f8ac = in_r3;
          uVar19 = DAT_00fda0;
          DAT_00fda0 = uVar19 | 0x400;
        }
      }
    }
LAB_0ee18e:
    uVar19 = DAT_00fda0;
    if (((uVar19 & 0x200) != 0) && (uVar19 = DAT_00fda0, (uVar19 & 0x400) != 0)) {
      uVar19 = DAT_00f8ac;
      DAT_00f8b8 = uVar19;
      uVar23 = DAT_00f8ba;
      if (uVar19 < uVar23) {
        DAT_00f8ba = uVar19;
      }
      uVar23 = DAT_00f8ac;
      uVar19 = DAT_00f892;
      if (uVar23 < uVar19) {
        uVar19 = DAT_00f896;
        DAT_00f896 = uVar19 | 1;
        uVar19 = DAT_00f89e;
        DAT_00f89e = uVar19 & 0xfffe;
        uVar19 = DAT_00f898;
        DAT_00f898 = uVar19 | 1;
        DAT_00f544 = '\x10';
        uVar19 = DAT_00f89e;
        DAT_00f89e = uVar19 & 0xfffe;
        cVar15 = DAT_00c28c;
        DAT_00c28c = cVar15 + '\x01';
        uVar19 = DAT_00fd9e;
        DAT_00fd9e = uVar19 | 0x100;
      }
      uVar19 = DAT_00fda0;
      DAT_00fda0 = uVar19 & 0xfdff;
      uVar19 = DAT_00fda0;
      DAT_00fda0 = uVar19 & 0xfeff;
      uVar19 = DAT_00fda0;
      DAT_00fda0 = uVar19 & 0xfbff;
    }
    uVar5 = DAT_00f89a;
    uVar23 = DAT_00f898;
    uVar19 = DAT_00f896;
    DAT_00f89c = uVar5 | uVar23 | uVar19;
    if (DAT_00f543 == '\0') {
      uVar19 = DAT_00f89c;
      if ((uVar19 & 1) == 0) {
        if (DAT_00f544 == '\0') {
          uVar19 = DAT_00f89e;
          DAT_00f89e = uVar19 & 0xfffe;
        }
        else {
          DAT_00f544 = DAT_00f544 + -1;
          uVar19 = DAT_00f89e;
          DAT_00f89e = uVar19 | 1;
        }
      }
      else {
        DAT_00f544 = '\x10';
        uVar19 = DAT_00f89e;
        DAT_00f89e = uVar19 & 0xfffe;
      }
    }
    uVar19 = v_ign_coil_diag_cut;
    if ((uVar19 & 2) != 0) {
      uVar19 = DAT_00fda0;
      DAT_00fda0 = uVar19 & 0xefff;
      uVar19 = DAT_00fda0;
      DAT_00fda0 = uVar19 & 0xdfff;
      uVar19 = DAT_00fda0;
      DAT_00fda0 = uVar19 & 0xbfff;
      uVar19 = DAT_00fda0;
      DAT_00fda0 = uVar19 & 0x7fff;
      uVar19 = DAT_00fd9e;
      DAT_00fd9e = uVar19 | 0x200;
      goto LAB_0ee48e;
    }
    uVar19 = P2;
    if (((uVar19 & 0x2000) == 0) || (uVar19 = DAT_00fda2, (uVar19 & 1) != 0)) {
      uVar19 = DAT_00fda0;
      if ((uVar19 & 0x1000) == 0) {
        uVar19 = DAT_00fda0;
        DAT_00fda0 = uVar19 & 0xdfff;
        uVar19 = DAT_00fda0;
        DAT_00fda0 = uVar19 & 0xbfff;
      }
      else {
        uVar19 = DAT_00fda0;
        DAT_00fda0 = uVar19 & 0xefff;
        uVar19 = DAT_00fda0;
        DAT_00fda0 = uVar19 | 0x4000;
      }
    }
    else {
      uVar19 = DAT_00fda0;
      if ((uVar19 & 0x1000) == 0) {
        uVar19 = DAT_00fda0;
        DAT_00fda0 = uVar19 | 0x1000;
        uVar19 = DAT_00fda0;
        DAT_00fda0 = uVar19 | 0x2000;
      }
    }
    uVar19 = DAT_00fda0;
    if ((uVar19 & 0x1000) == 0) {
      sVar1 = v_adc_scan_t1;
      sVar16 = DAT_00f8b0;
      if (sVar1 + 0x4b == sVar16 || (sVar1 + 0x4b) - sVar16 < 0) goto LAB_0ee29e;
    }
    else {
LAB_0ee29e:
      uVar19 = DAT_00fda0;
      if ((uVar19 & 0x2000) != 0) {
        sVar16 = DAT_00f8ae;
        sVar1 = v_adc_scan_t1;
        if (sVar16 + 0x12 == sVar1 || (sVar16 + 0x12) - sVar1 < 0) {
          uVar19 = v_crk_sync_flags;
          if ((uVar19 & 0x10) == 0) {
            sVar16 = Ram00f95c;
            uVar19 = Ram00f95a;
            if ((sVar16 == 0) && (uVar19 < 0x2bf2)) {
              uVar23 = P2;
              uVar19 = PSW;
              PSW = uVar19 & 0xfffd | ((uVar23 & 0x1000) >> 0xc) << 1;
              sVar1 = DAT_00f8aa;
              sVar16 = DAT_00f890;
              sVar6 = v_adc_scan_t1;
              if (sVar1 + sVar16 != sVar6 && -1 < (sVar1 + sVar16) - sVar6) goto LAB_0ee33e;
            }
          }
          DAT_00f8b4 = in_r3;
          uVar19 = DAT_00f8b6;
          uVar23 = DAT_00f8b6;
          if (in_r3 != uVar23 && uVar19 <= in_r3) {
            DAT_00f8b6 = in_r3;
          }
          cVar15 = DAT_00c28d;
          uVar19 = DAT_00f894;
          uVar23 = DAT_00f894;
          if (in_r3 == uVar23 || in_r3 < uVar19) {
            bVar17 = cVar15 - 1;
            if (cVar15 == '\0') {
              bVar17 = 0;
            }
          }
          else {
            uVar19 = DAT_00f89a;
            DAT_00f89a = uVar19 | 2;
            DAT_00f545 = '\x10';
            uVar19 = DAT_00f89e;
            DAT_00f89e = uVar19 & 0xfffd;
            bVar17 = cVar15 + 0x7f;
            uVar19 = DAT_00fd9e;
            DAT_00fd9e = uVar19 | 0x200;
          }
          DAT_00c28d = bVar17;
          if (bVar17 < 0x80) {
            uVar19 = v_ign_coil_diag_cut;
            v_ign_coil_diag_cut = uVar19 & 0xfffd;
          }
          else {
            uVar19 = v_ign_coil_diag_cut;
            v_ign_coil_diag_cut = uVar19 | 2;
          }
          uVar19 = DAT_00fda0;
          DAT_00fda0 = uVar19 & 0xdfff;
        }
      }
LAB_0ee33e:
      uVar19 = DAT_00fda0;
      if (((uVar19 & 0x4000) != 0) || (uVar19 = P2, (uVar19 & 0x2000) != 0)) {
        sVar1 = DAT_00f8ae;
        sVar16 = DAT_00f88e;
        sVar6 = v_adc_scan_t1;
        if (sVar1 + sVar16 == sVar6 || (sVar1 + sVar16) - sVar6 < 0) {
          uVar19 = v_crk_sync_flags;
          if ((uVar19 & 0x10) == 0) {
            sVar16 = Ram00f95c;
            uVar19 = Ram00f95a;
            if ((sVar16 == 0) && (uVar19 < 0x2bf2)) {
              uVar19 = DAT_00fd9e;
              if ((uVar19 & 0x20) == 0) {
                uVar23 = P2;
                uVar19 = PSW;
                PSW = uVar19 & 0xfffd | ((uVar23 & 0x1000) >> 0xc) << 1;
              }
              sVar16 = DAT_00f8aa;
              sVar1 = v_adc_scan_t1;
              if (-1 < sVar16 - sVar1) goto LAB_0ee3bc;
              uVar23 = P2;
              uVar19 = PSW;
              PSW = uVar19 & 0xfffd | ((uVar23 & 0x1000) >> 0xc) << 1;
            }
          }
          sVar16 = DAT_00f850;
          if (sVar16 == -1) {
            DAT_00f8b2 = in_r3;
            uVar19 = DAT_00fda0;
            DAT_00fda0 = uVar19 | 0x8000;
          }
        }
      }
    }
LAB_0ee3bc:
    uVar19 = DAT_00fda0;
    if (((uVar19 & 0x4000) != 0) && (uVar19 = DAT_00fda0, (uVar19 & 0x8000) != 0)) {
      uVar19 = DAT_00f8b2;
      DAT_00f8b8 = uVar19;
      uVar23 = DAT_00f8ba;
      if (uVar19 < uVar23) {
        DAT_00f8ba = uVar19;
      }
      uVar23 = DAT_00f8b2;
      uVar19 = DAT_00f892;
      if (uVar23 < uVar19) {
        uVar19 = DAT_00f896;
        DAT_00f896 = uVar19 | 2;
        uVar19 = DAT_00f89e;
        DAT_00f89e = uVar19 & 0xfffd;
        uVar19 = DAT_00f898;
        DAT_00f898 = uVar19 | 2;
        DAT_00f545 = '\x10';
        uVar19 = DAT_00f89e;
        DAT_00f89e = uVar19 & 0xfffd;
        cVar15 = DAT_00c28e;
        DAT_00c28e = cVar15 + '\x01';
        uVar19 = DAT_00fd9e;
        DAT_00fd9e = uVar19 | 0x200;
      }
      uVar19 = DAT_00fda0;
      DAT_00fda0 = uVar19 & 0xbfff;
      uVar19 = DAT_00fda0;
      DAT_00fda0 = uVar19 & 0xdfff;
      uVar19 = DAT_00fda0;
      DAT_00fda0 = uVar19 & 0x7fff;
    }
    uVar5 = DAT_00f89a;
    uVar23 = DAT_00f898;
    uVar19 = DAT_00f896;
    DAT_00f89c = uVar5 | uVar23 | uVar19;
    if (DAT_00f543 == '\0') {
      uVar19 = DAT_00f89c;
      if ((uVar19 & 2) == 0) {
        if (DAT_00f545 == '\0') {
          uVar19 = DAT_00f89e;
          DAT_00f89e = uVar19 & 0xfffd;
        }
        else {
          DAT_00f545 = DAT_00f545 + -1;
          uVar19 = DAT_00f89e;
          DAT_00f89e = uVar19 | 2;
        }
      }
      else {
        DAT_00f545 = '\x10';
        uVar19 = DAT_00f89e;
        DAT_00f89e = uVar19 & 0xfffd;
      }
    }
LAB_0ee48e:
    if (DAT_00f543 == '\0') {
      DAT_00f543 = '@';
    }
    return in_r4;
  case 0xf6:
    uVar19 = v_ssc_job_flags;
    v_ssc_job_flags = uVar19 | 0x40;
    uVar20 = SSCCON;
    bVar17 = (byte)((ushort)uVar20 >> 8) & 0xf;
    v_wdm_spi_err = bVar17;
    UNK_00e7da = bVar17 + 0x6d;
    return in_r4;
  case 0xf7:
    return in_r4;
  case 0xf8:
    uVar19 = v_ssc_job_flags;
    v_ssc_job_flags = uVar19 | 0x20;
    uVar19 = v_ssc_job_flags;
    v_ssc_job_flags = uVar19 & 0xdfff;
    uVar19 = P6;
    P6 = uVar19 | 0x10;
    uVar19 = DAT_00fd98;
    DAT_00fd98 = uVar19 & 0xf7ff;
    return in_r4;
  case 0xf9:
  case 0xfd:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xfa:
  case 0xfe:
    do {
    } while( true );
  case 0xfb:
    uVar19 = CC5IC;
    CC5IC = uVar19 | 0x80;
    uVar20 = v_inj_fired_flags;
    DAT_00f54a = DAT_00f54a & 0xfe | (byte)uVar20 & 1;
    uVar19 = v_inj_fired_flags;
    v_inj_fired_flags = uVar19 & 0xfffe;
    return in_r4;
  case 0xfc:
    uVar19 = v_ssc_job_flags;
    v_ssc_job_flags = uVar19 | 8;
    uVar19 = v_ssc_job_flags;
    v_ssc_job_flags = uVar19 & 0xf7ff;
    uVar19 = P6;
    P6 = uVar19 | 8;
    uVar19 = DAT_00fd98;
    DAT_00fd98 = uVar19 & 0xf7ff;
    return in_r4;
  case 0xff:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  return in_r4;
}


/* ---- disassembly ----
0ebbf6  scxt 0xfe10,#0xfbea
0ebbfa  bfldh 0xff10,#0xf0,#0x70
0ebbfe  bfldl 0xff52,#0x0,#0xf0
0ebc02  movbz r2,0xf559
0ebc06  mov r2,[r2+#0x4b5a]
0ebc0a  jmpi cc_UC,[r2]
*/
