// cam_in_isr_cc22 @ 0eaa1c  (1310 bytes)

/* WARNING: Removing unreachable block (ram,0x0eaac8) */
/* WARNING: Removing unreachable block (ram,0x0eae0a) */
/* WARNING: Removing unreachable block (ram,0x0eab86) */
/* vec 0x36 CC22IC (P8.6, bank 0xFBB6): intake cam ISR + cam-only crank limp backup (0xFDA6.9 ->
   TRAP 0x60); T8 stamp, tooth 0xF567..69, fine angle 0xF972, event 5 */

void cam_in_isr_cc22(void)

{
  bool bVar1;
  short sVar2;
  undefined2 uVar3;
  uint uVar4;
  char cVar5;
  char cVar6;
  ushort uVar7;
  ushort uVar8;
  undefined1 *puVar9;
  undefined1 *puVar10;
  ushort in_r1;
  short sVar11;
  byte bVar12;
  ushort uVar13;
  undefined2 in_MDH;
  undefined2 in_MDL;
  ushort uVar14;
  undefined2 in_MDC;
  
  uVar13 = v_cam_crk_flags;
  if ((uVar13 & 0x200) == 0) {
    if ((in_r1 & 1) == 1) {
      if (DAT_00f572 == '\0') {
        uVar3 = v_crk_sync_flags;
        uVar13 = v_cam_crk_flags;
        v_cam_crk_flags = uVar13 | 4;
        DAT_00f572 = '\x01';
      }
      uVar13 = v_cam_crk_flags;
      uVar14 = P8;
      if ((bool)((byte)((uVar13 & 4) >> 2) ^ (byte)((uVar14 & 0x40) >> 6))) {
        uVar14 = P8;
        uVar13 = v_cam_crk_flags;
        v_cam_crk_flags = uVar13 & 0xfffb | ((uVar14 & 0x40) >> 6) << 2;
        sVar11 = DAT_00f974;
        DAT_00f974 = sVar11 + 1;
        sVar11 = v_sys_t8_ovf;
        uVar13 = CC22;
        if (((uVar13 & 0x8000) != 0) && (uVar14 = T8, (uVar14 & 0x8000) == 0)) {
          do {
            uVar14 = CC2IC;
          } while ((uVar14 & 0x80) != 0);
          sVar11 = v_sys_t8_ovf;
          sVar11 = sVar11 + -1;
        }
        DAT_00f96a = uVar13;
        DAT_00f96c = sVar11;
        uVar13 = v_cam_crk_flags;
        if ((uVar13 & 4) == 0) {
          sVar2 = CC15;
          sVar11 = v_crk_prev_stamp;
          uVar13 = sVar2 - sVar11;
          sVar11 = CC15;
          if ((sVar2 == sVar11) && (0x4b < uVar13)) {
            v_crk_tooth_per_sh = uVar13;
          }
          else {
            uVar13 = v_crk_tooth_per_sh;
          }
          puVar10 = (undefined1 *)T0;
          sVar11 = CC22;
          sVar2 = CC15;
          sVar11 = sVar11 - sVar2;
          if (sVar11 < 0) {
            sVar11 = sVar11 + uVar13;
            puVar9 = (undefined1 *)T0;
            if ((puVar10 == puVar9) &&
               (bVar1 = puVar10 == (undefined1 *)0x0, puVar10 = puVar10 + -1, bVar1)) {
              puVar10 = (undefined1 *)0x47;
            }
          }
          if (puVar10 == (undefined1 *)0x0) {
            puVar10 = (undefined1 *)0x48;
          }
          v_cam_in_tooth = (byte)puVar10;
          DAT_00f966 = sVar11;
          DAT_00f968 = uVar13;
          DAT_00f569 = v_cam_in_tooth;
          *(undefined2 *)(puVar10 + -2) = in_MDC;
          *(undefined2 *)(puVar10 + -4) = in_MDH;
          *(undefined2 *)(puVar10 + -6) = in_MDL;
          uVar13 = DAT_00f966;
          uVar14 = DAT_00f968;
          v_cam_in_angle =
               (ushort)v_cam_in_tooth * 0x10 +
               (short)(CONCAT22(uVar13 >> 0xc,uVar13 << 4) / (uint)uVar14);
        }
        else {
          sVar2 = CC15;
          sVar11 = v_crk_prev_stamp;
          uVar13 = sVar2 - sVar11;
          sVar11 = CC15;
          if ((sVar2 == sVar11) && (0x4b < uVar13)) {
            v_crk_tooth_per_sh = uVar13;
          }
          else {
            uVar13 = v_crk_tooth_per_sh;
          }
          puVar10 = (undefined1 *)T0;
          sVar11 = CC22;
          sVar2 = CC15;
          sVar11 = sVar11 - sVar2;
          if (sVar11 < 0) {
            sVar11 = sVar11 + uVar13;
            puVar9 = (undefined1 *)T0;
            if ((puVar10 == puVar9) &&
               (bVar1 = puVar10 == (undefined1 *)0x0, puVar10 = puVar10 + -1, bVar1)) {
              puVar10 = (undefined1 *)0x47;
            }
          }
          if (puVar10 == (undefined1 *)0x0) {
            puVar10 = (undefined1 *)0x48;
          }
          v_cam_in_tooth = (byte)puVar10;
          DAT_00f966 = sVar11;
          DAT_00f968 = uVar13;
          DAT_00f568 = v_cam_in_tooth;
          *(undefined2 *)(puVar10 + -2) = in_MDC;
          *(undefined2 *)(puVar10 + -4) = in_MDH;
          *(undefined2 *)(puVar10 + -6) = in_MDL;
          uVar13 = DAT_00f966;
          uVar14 = DAT_00f968;
          v_cam_in_angle =
               (ushort)v_cam_in_tooth * 0x10 +
               (short)(CONCAT22(uVar13 >> 0xc,uVar13 << 4) / (uint)uVar14);
        }
        uVar13 = v_crk_sync_flags;
        v_crk_sync_flags = uVar13 | 0x2000;
      }
    }
    else if (DAT_00f572 == '\0') {
      uVar14 = P8;
      uVar13 = v_cam_crk_flags;
      v_cam_crk_flags = uVar13 & 0xfffb | ((uVar14 & 0x40) >> 6) << 2;
      uVar13 = v_crk_sync_flags;
      v_crk_sync_flags = uVar13 | 8;
      uVar13 = T5CON;
      T5CON = uVar13 | 0x40;
      sVar11 = v_sys_t8_ovf;
      uVar13 = CC22;
      if (((uVar13 & 0x8000) != 0) && (uVar14 = T8, (uVar14 & 0x8000) == 0)) {
        do {
          uVar14 = CC2IC;
        } while ((uVar14 & 0x80) != 0);
        sVar11 = v_sys_t8_ovf;
        sVar11 = sVar11 + -1;
      }
      uVar14 = DAT_00f98a;
      sVar2 = DAT_00f98c;
      DAT_00f96e = uVar13 - uVar14;
      DAT_00f970 = (sVar11 - sVar2) - (ushort)(uVar13 < uVar14);
      DAT_00f98a = uVar13;
      DAT_00f98c = sVar11;
      DAT_00f572 = '\x01';
      uVar13 = DAT_00fda8;
      DAT_00fda8 = uVar13 & 0xffdf;
      uVar13 = DAT_00fda8;
      DAT_00fda8 = uVar13 & 0xffef;
    }
    else {
      uVar13 = v_cam_crk_flags;
      uVar14 = P8;
      if ((bool)((byte)((uVar13 & 4) >> 2) ^ (byte)((uVar14 & 0x40) >> 6))) {
        uVar14 = P8;
        uVar13 = v_cam_crk_flags;
        v_cam_crk_flags = uVar13 & 0xfffb | ((uVar14 & 0x40) >> 6) << 2;
        uVar13 = DAT_00fda8;
        DAT_00fda8 = uVar13 | 0x10;
        uVar13 = DAT_00fda8;
        if ((uVar13 & 0x10) != 0) {
          uVar13 = DAT_00f9a4;
          sVar11 = v_sys_t8_ovf;
          uVar14 = CC22;
          if (((uVar14 & 0x8000) != 0) && (uVar7 = T8, (uVar7 & 0x8000) == 0)) {
            do {
              uVar7 = CC2IC;
            } while ((uVar7 & 0x80) != 0);
            sVar11 = v_sys_t8_ovf;
            sVar11 = sVar11 + -1;
          }
          uVar7 = DAT_00f98a;
          sVar2 = DAT_00f98c;
          sVar2 = (sVar11 - sVar2) - (ushort)(uVar14 < uVar7);
          DAT_00f96e = uVar14 - uVar7;
          DAT_00f970 = sVar2;
          DAT_00f98a = uVar14;
          DAT_00f98c = sVar11;
          uVar8 = v_cam_crk_flags;
          if ((uVar8 & 4) == 0) {
            cVar5 = v_nvm_cam_in_tooth0;
            cVar6 = v_nvm_cam_in_tooth1;
            DAT_00f570 = cVar5 - cVar6;
          }
          else {
            cVar6 = v_nvm_cam_in_tooth1;
            cVar5 = v_nvm_cam_in_tooth0;
            DAT_00f570 = cVar6 - cVar5;
          }
          if ((char)DAT_00f570 < '\0') {
            DAT_00f570 = DAT_00f570 + 0x48;
          }
          DAT_00f56e = 0x48 - DAT_00f570;
          uVar3 = (undefined2)(CONCAT22(sVar2,uVar14 - uVar7) / (uint)DAT_00f570);
          DAT_00f9a2 = uVar3;
          DAT_00f9a4 = uVar3;
          uVar14 = v_crk_sync_flags;
          if ((uVar14 & 0x100) == 0) {
            uVar14 = DAT_00f9a4;
            uVar7 = v_crk_sync_flags;
            v_crk_sync_flags = uVar7 & 0x7fff;
            if (0x4e2 < uVar14) {
              uVar14 = v_crk_sync_flags;
              v_crk_sync_flags = uVar14 | 0x8000;
            }
          }
          uVar14 = DAT_00f96e;
          uVar7 = DAT_00f970;
          if ((((uVar7 != 0) || (0xab0 < uVar14)) && (uVar7 < 8)) &&
             ((uVar7 != 7 || (uVar14 < 0xb05a)))) {
            uVar14 = DAT_00fda8;
            if ((uVar14 & 0x20) == 0) {
              uVar14 = 0x100;
              uVar13 = DAT_00fda8;
              DAT_00fda8 = uVar13 | 0x20;
            }
            else {
              uVar14 = DAT_00f9a4;
              sVar11 = DAT_00f9a4;
              uVar4 = CONCAT22(uVar14 >> 8,sVar11 << 8) / (uint)uVar13;
              uVar14 = (ushort)uVar4;
              if (uVar13 == 0 || 0xffff < uVar4) {
                uVar14 = 0xffff;
              }
            }
            if ((uVar14 < 0x200) && (0x80 < uVar14)) {
              uVar13 = v_crk_sync_flags;
              v_crk_sync_flags = uVar13 | 8;
              DAT_00f572 = DAT_00f572 + 1;
              if ((3 < DAT_00f572) && (uVar13 = v_cam_crk_flags, (uVar13 & 0x800) == 0)) {
                uVar13 = v_cam_crk_flags;
                v_cam_crk_flags = uVar13 | 0x800;
                uVar13 = v_sched_evt_en;
                v_sched_evt_en = uVar13 | 0x20;
                uVar14 = v_sched_evt_ovf;
                uVar13 = v_os_event_pend;
                uVar7 = v_sched_evt_ovf;
                v_sched_evt_ovf = uVar7 & 0xffdf | uVar14 & 0x20 | uVar13 & 0x20;
                uVar3 = v_os_event_pend;
                uVar14 = v_sched_evt_en;
                uVar13 = v_os_event_pend;
                v_os_event_pend = uVar13 & 0xffdf | uVar14 & 0x20;
                return;
              }
              uVar13 = v_cam_crk_flags;
              if ((uVar13 & 0x400) == 0) {
                return;
              }
              uVar13 = v_sys_cfg_flags;
              if ((uVar13 & 0x80) != 0) {
                return;
              }
              uVar13 = CC15IC;
              CC15IC = uVar13 & 0xffbf;
              uVar13 = CRIC;
              CRIC = uVar13 & 0xffbf;
              uVar13 = T4IC;
              T4IC = uVar13 & 0xffbf;
              uVar13 = T4CON;
              T4CON = uVar13 & 0xffbf;
              uVar13 = T6CON;
              T6CON = uVar13 & 0xffbf;
              uVar13 = T01CON;
              T01CON = uVar13 & 0xffbf;
              uVar13 = T78CON;
              T78CON = uVar13 & 0xffbf;
              uVar13 = CCM3;
              CCM3 = uVar13 & 0x8fff;
              __atomic(1);
              uVar13 = T5CON;
              T5CON = uVar13 & 0xfffd | 0x9f;
              __atomic(1);
              uVar13 = T5CON;
              T5CON = uVar13 & 0xeff;
              T0 = 0xc000;
              T0 = 0xc000;
              uVar13 = v_cam_crk_flags;
              if ((uVar13 & 4) == 0) {
                DAT_00f571 = v_nvm_cam_in_tooth0;
              }
              else {
                DAT_00f571 = v_nvm_cam_in_tooth1;
              }
              bVar12 = -DAT_00f571 + 0x49;
              if (0x24 < bVar12) {
                bVar12 = -DAT_00f571 + 0x25;
              }
              CC24 = (ushort)bVar12;
              sVar11 = CC24;
              CC24 = sVar11 + -0x4000;
              uVar3 = DAT_00f9a2;
              CAPREL = uVar3;
              uVar3 = CAPREL;
              T6 = uVar3;
              __atomic(1);
              uVar13 = T01CON;
              T01CON = uVar13 & 0xfff7 | 0x4f;
              uVar13 = T78CON;
              T78CON = uVar13 & 0xfff7 | 0x4f;
              uVar13 = T78CON;
              T78CON = uVar13 | 0x40;
              T6CON = 0x8084;
              uVar13 = v_cam_crk_flags;
              v_cam_crk_flags = uVar13 | 0x200;
              DAT_00f56f = DAT_00f56e;
              FUN_000180();
              uVar13 = S0EIC;
              S0EIC = uVar13 & 0xff8d | 0xf;
              uVar13 = T6CON;
              T6CON = uVar13 | 0x40;
              uVar13 = v_crk_sync_flags;
              v_crk_sync_flags = uVar13 | 0x200;
              return;
            }
          }
          uVar13 = v_cam_crk_flags;
          v_cam_crk_flags = uVar13 | 0x100;
          uVar13 = S0EIC;
          S0EIC = uVar13 & 0xffbf;
          uVar13 = T6IC;
          T6IC = uVar13 & 0xffbf;
          uVar13 = S0TIC;
          S0TIC = uVar13 & 0xffbf;
          uVar13 = CC6IC;
          CC6IC = uVar13 & 0xffbf;
          uVar13 = CC15IC;
          CC15IC = uVar13 & 0xffbf;
          uVar13 = T5IC;
          T5IC = uVar13 & 0xffbf;
          uVar13 = T4IC;
          T4IC = uVar13 & 0xffbf;
          uVar13 = T4CON;
          T4CON = uVar13 & 0xffbf;
          uVar13 = T01CON;
          T01CON = uVar13 & 0xffbf;
          uVar13 = T78CON;
          T78CON = uVar13 & 0xffbf;
          uVar13 = v_crk_sync_flags;
          v_crk_sync_flags = uVar13 | 0x80;
          uVar13 = v_crk_sync_flags;
          v_crk_sync_flags = uVar13 | 0x40;
          sVar11 = DAT_00f99a;
          DAT_00f99a = sVar11 + 1;
        }
      }
    }
  }
  else {
    uVar13 = v_cam_crk_flags;
    uVar14 = P8;
    if ((bool)((byte)((uVar13 & 4) >> 2) ^ (byte)((uVar14 & 0x40) >> 6))) {
      uVar14 = P8;
      uVar13 = v_cam_crk_flags;
      v_cam_crk_flags = uVar13 & 0xfffb | ((uVar14 & 0x40) >> 6) << 2;
      uVar13 = T6CON;
      T6CON = uVar13 & 0xffbf;
      uVar13 = DAT_00f9a4;
      sVar11 = v_sys_t8_ovf;
      uVar14 = CC22;
      if (((uVar14 & 0x8000) != 0) && (uVar7 = T8, (uVar7 & 0x8000) == 0)) {
        do {
          uVar7 = CC2IC;
        } while ((uVar7 & 0x80) != 0);
        sVar11 = v_sys_t8_ovf;
        sVar11 = sVar11 + -1;
      }
      uVar7 = DAT_00f98a;
      sVar2 = DAT_00f98c;
      sVar2 = (sVar11 - sVar2) - (ushort)(uVar14 < uVar7);
      DAT_00f96e = uVar14 - uVar7;
      DAT_00f970 = sVar2;
      DAT_00f98a = uVar14;
      DAT_00f98c = sVar11;
      uVar8 = v_cam_crk_flags;
      if ((uVar8 & 4) == 0) {
        cVar5 = v_nvm_cam_in_tooth0;
        cVar6 = v_nvm_cam_in_tooth1;
        DAT_00f570 = cVar5 - cVar6;
      }
      else {
        cVar6 = v_nvm_cam_in_tooth1;
        cVar5 = v_nvm_cam_in_tooth0;
        DAT_00f570 = cVar6 - cVar5;
      }
      if ((char)DAT_00f570 < '\0') {
        DAT_00f570 = DAT_00f570 + 0x48;
      }
      DAT_00f56e = 0x48 - DAT_00f570;
      uVar3 = (undefined2)(CONCAT22(sVar2,uVar14 - uVar7) / (uint)DAT_00f570);
      DAT_00f9a2 = uVar3;
      DAT_00f9a4 = uVar3;
      uVar14 = DAT_00f96e;
      uVar7 = DAT_00f970;
      if ((((uVar7 != 0) || (0xab0 < uVar14)) && (uVar7 < 8)) && ((uVar7 != 7 || (uVar14 < 0xb05a)))
         ) {
        uVar14 = DAT_00f9a4;
        sVar11 = DAT_00f9a4;
        uVar4 = CONCAT22(uVar14 >> 8,sVar11 << 8) / (uint)uVar13;
        uVar14 = (ushort)uVar4;
        if (uVar13 == 0 || 0xffff < uVar4) {
          uVar14 = 0xffff;
        }
        if ((uVar14 < 0x200) && (0x33 < uVar14)) {
          if (DAT_00f56f == 0) {
            uVar3 = DAT_00f9a2;
            CAPREL = uVar3;
            DAT_00f56f = DAT_00f56e;
          }
          else {
            CAPREL = 0x4c;
            uVar13 = DAT_00fda8;
            DAT_00fda8 = uVar13 | 4;
            sVar11 = DAT_00f9a2;
            DAT_00f9a2 = sVar11 - (short)(((uint)(ushort)DAT_00f56f * 0x4c) / (uint)DAT_00f56e);
          }
          uVar3 = CAPREL;
          T6 = uVar3;
          uVar13 = T6CON;
          T6CON = uVar13 | 0x40;
          return;
        }
      }
      uVar13 = v_cam_crk_flags;
      v_cam_crk_flags = uVar13 | 0x100;
      uVar13 = S0EIC;
      S0EIC = uVar13 & 0xffbf;
      uVar13 = T6IC;
      T6IC = uVar13 & 0xffbf;
      uVar13 = S0TIC;
      S0TIC = uVar13 & 0xffbf;
      uVar13 = CC6IC;
      CC6IC = uVar13 & 0xffbf;
      uVar13 = CC15IC;
      CC15IC = uVar13 & 0xffbf;
      uVar13 = T5IC;
      T5IC = uVar13 & 0xffbf;
      uVar13 = T4IC;
      T4IC = uVar13 & 0xffbf;
      uVar13 = T4CON;
      T4CON = uVar13 & 0xffbf;
      uVar13 = T01CON;
      T01CON = uVar13 & 0xffbf;
      uVar13 = T78CON;
      T78CON = uVar13 & 0xffbf;
      uVar13 = v_crk_sync_flags;
      v_crk_sync_flags = uVar13 | 0x80;
      uVar13 = v_crk_sync_flags;
      v_crk_sync_flags = uVar13 | 0x40;
      sVar11 = DAT_00f99a;
      DAT_00f99a = sVar11 + 1;
    }
  }
  return;
}


/* ---- disassembly ----
0eaa1c  scxt 0xfe10,#0xfbb6
0eaa20  jb 0xfda6.0x9,0x0eaa28
0eaa24  jmpa cc_UC,0x0eab74
0eaa28  LAB_0eaa28: scxt 0xff0e,#0x0
0eaa2c  push 0xfe0c
0eaa2e  push 0xfe0e
0eaa30  bcmp 0xfda6.0x2,0xffd4.0x6
0eaa34  jmpa cc_NN,0x0eab6a
0eaa38  bmov 0xfda6.0x2,0xffd4.0x6
0eaa3c  bclr 0xff48.0x6
0eaa3e  mov r4,0xf9a4
0eaa42  mov r2,0xf7c8
0eaa46  mov r1,0xfe6c
0eaa4a  jnb r1.0xf,0x0eaa64
0eaa4e  mov r3,0xf052
0eaa52  jb r3.0xf,0x0eaa64
0eaa56  LAB_0eaa56: extr #0x1
0eaa58  jb 0xff7c.0x7,0x0eaa56
0eaa5c  mov r2,0xf7c8
0eaa60  add r2,0xff1e
0eaa64  LAB_0eaa64: mov 0xfe0e,r1
0eaa68  sub 0xfe0e,0xf98a
0eaa6c  mov 0xfe0c,r2
0eaa70  subc 0xfe0c,0xf98c
0eaa74  mov 0xf96e,0xfe0e
0eaa78  mov 0xf970,0xfe0c
0eaa7c  mov 0xf98a,r1
0eaa80  mov 0xf98c,r2
0eaa84  jnb 0xfda6.0x2,0x0eaa92
0eaa88  movb RL1,0xc27c
0eaa8c  subb RL1,0xc27b
0eaa90  jmpr cc_UC,0x0eaa9a
0eaa92  LAB_0eaa92: movb RL1,0xc27b
0eaa96  subb RL1,0xc27c
0eaa9a  LAB_0eaa9a: jmpr cc_NN,0x0eaaa0
0eaa9c  addb RL1,#0x48
0eaaa0  LAB_0eaaa0: movb 0xf570,RL1
0eaaa4  movb RL1,#0x48
0eaaa8  subb RL1,0xf570
0eaaac  movb 0xf56e,RL1
0eaab0  movbz r1,0xf570
0eaab4  divlu r1
0eaab6  mov 0xf9a2,0xfe0e
0eaaba  mov 0xf9a4,0xfe0e
0eaabe  mov r1,0xf96e
0eaac2  mov r2,0xf970
0eaac6  cmp r2,#0x0
0eaac8  jmpr cc_C,0x0eab44
0eaaca  jmpr cc_NE,0x0eaad2
0eaacc  cmp r1,#0xab0
0eaad0  jmpr cc_ULE,0x0eab44
0eaad2  LAB_0eaad2: cmp r2,#0x7
0eaad4  jmpr cc_UGT,0x0eab44
0eaad6  jmpr cc_NE,0x0eaade
0eaad8  cmp r1,#0xb05a
0eaadc  jmpr cc_NC,0x0eab44
0eaade  LAB_0eaade: mov r1,0xf9a4
0eaae2  shr r1,#0x8
0eaae4  mov 0xfe0c,r1
0eaae8  mov r1,0xf9a4
0eaaec  shl r1,#0x8
0eaaee  mov 0xfe0e,r1
0eaaf2  divlu r4
0eaaf4  jmpr cc_NV,0x0eaafa
0eaaf6  mov 0xfe0e,0xff1e
0eaafa  LAB_0eaafa: mov r1,0xfe0e
0eaafe  cmp r1,#0x200
0eab02  jmpr cc_NC,0x0eab44
0eab04  cmp r1,#0x33
0eab08  jmpr cc_ULE,0x0eab44
0eab0a  movbz r1,0xf56f
0eab0e  jmpr cc_NE,0x0eab1e
0eab10  mov 0xfe4a,0xf9a2
0eab14  movb RL1,0xf56e
0eab18  movb 0xf56f,RL1
0eab1c  jmpr cc_UC,0x0eab3c
0eab1e  LAB_0eab1e: mov 0xfe4a,#0x4c
0eab22  bset 0xfda8.0x2
0eab24  mov r3,0xf9a2
0eab28  mov r2,#0x4c
0eab2c  mulu r1,r2
0eab2e  movbz r1,0xf56e
0eab32  divlu r1
0eab34  sub r3,0xfe0e
0eab38  mov 0xf9a2,r3
0eab3c  LAB_0eab3c: mov 0xfe48,0xfe4a
0eab40  bset 0xff48.0x6
0eab42  jmpr cc_UC,0x0eab6a
0eab44  LAB_0eab44: bset 0xfda6.0x8
0eab46  extr #0x1
0eab48  bclr 0xff70.0x6
0eab4a  bclr 0xff68.0x6
0eab4c  extr #0x1
0eab4e  bclr 0xff6c.0x6
0eab50  extr #0x1
0eab52  bclr 0xff84.0x6
0eab54  bclr 0xff96.0x6
0eab56  bclr 0xff66.0x6
0eab58  bclr 0xff64.0x6
0eab5a  bclr 0xff44.0x6
0eab5c  bclr 0xff50.0x6
0eab5e  bclr 0xff20.0x6
0eab60  bset 0xfdd4.0x7
0eab62  bset 0xfdd4.0x6
0eab64  sub 0xf99a,0xff1e
0eab68  jmpr cc_UC,0x0eab6a
0eab6a  LAB_0eab6a: pop 0xfe0e
0eab6c  pop 0xfe0c
0eab6e  pop 0xff0e
0eab70  jmpa cc_UC,0x0eaf36
0eab74  LAB_0eab74: bmov r1.0x0,0xfdd4.0x9
0eab78  jmpa cc_EQ,0x0eacf6
0eab7c  movb RL1,0xf572
0eab80  jmpr cc_NE,0x0eab94
0eab82  bmov r1.0x0,0xfdd4.0xe
0eab86  jmpr cc_NE,0x0eab8c
0eab88  bset 0xfda6.0x2
0eab8a  jmpr cc_UC,0x0eab8e
0eab8c  LAB_0eab8c: bclr 0xfda6.0x2
0eab8e  LAB_0eab8e: subb 0xf572,0xff1e
0eab92  jmpr cc_UC,0x0eab94
0eab94  LAB_0eab94: bcmp 0xfda6.0x2,0xffd4.0x6
0eab98  jmpa cc_NN,0x0eacf2
0eab9c  bmov 0xfda6.0x2,0xffd4.0x6
0eaba0  sub 0xf974,0xff1e
0eaba4  mov r3,0xf7c8
0eaba8  mov r1,0xfe6c
0eabac  jnb r1.0xf,0x0eabc6
0eabb0  mov r4,0xf052
0eabb4  jb r4.0xf,0x0eabc6
0eabb8  LAB_0eabb8: extr #0x1
0eabba  jb 0xff7c.0x7,0x0eabb8
0eabbe  mov r3,0xf7c8
0eabc2  add r3,0xff1e
0eabc6  LAB_0eabc6: mov 0xf96a,r1
0eabca  mov 0xf96c,r3
0eabce  jnb 0xfda6.0x2,0x0eac62
0eabd2  mov r4,0xfe9e
0eabd6  mov r2,r4
0eabd8  nop
0eabda  nop
0eabdc  sub r2,0xd508
0eabe0  sub r4,0xfe9e
0eabe4  jmpr cc_NE,0x0eabf2
0eabe6  cmp r2,#0x4c
0eabea  jmpr cc_C,0x0eabf2
0eabec  mov 0xf984,r2
0eabf0  jmpr cc_UC,0x0eabf6
0eabf2  LAB_0eabf2: mov r2,0xf984
0eabf6  LAB_0eabf6: mov r0,0xfe50
0eabfa  mov r1,0xfe6c
0eabfe  sub r1,0xfe9e
0eac02  jmpr cc_NN,0x0eac14
0eac04  add r1,r2
0eac06  cmp r0,0xfe50
0eac0a  jmpr cc_NE,0x0eac14
0eac0c  sub r0,#0x1
0eac0e  jmpr cc_NC,0x0eac14
0eac10  mov r0,#0x47
0eac14  LAB_0eac14: cmp r0,#0x0
0eac16  jmpr cc_NE,0x0eac1c
0eac18  mov r0,#0x48
0eac1c  LAB_0eac1c: movb 0xf567,RL0
0eac20  movb 0xf568,RL0
0eac24  mov 0xf966,r1
0eac28  mov 0xf968,r2
0eac2c  scxt 0xff0e,#0x0
0eac30  push 0xfe0c
0eac32  push 0xfe0e
0eac34  mov r4,0xf966
0eac38  mov r2,r4
0eac3a  shl r4,#0x4
0eac3c  shr r2,#0xc
0eac3e  mov 0xfe0c,r2
0eac42  mov 0xfe0e,r4
0eac46  mov r4,0xf968
0eac4a  divlu r4
0eac4c  movbz r4,0xf567
0eac50  shl r4,#0x4
0eac52  add r4,0xfe0e
0eac56  mov 0xf972,r4
0eac5a  pop 0xfe0e
0eac5c  pop 0xfe0c
0eac5e  pop 0xff0e
0eac60  jmpr cc_UC,0x0eacf0
0eac62  LAB_0eac62: mov r4,0xfe9e
0eac66  mov r2,r4
0eac68  nop
0eac6a  nop
0eac6c  sub r2,0xd508
0eac70  sub r4,0xfe9e
0eac74  jmpr cc_NE,0x0eac82
0eac76  cmp r2,#0x4c
0eac7a  jmpr cc_C,0x0eac82
0eac7c  mov 0xf984,r2
0eac80  jmpr cc_UC,0x0eac86
0eac82  LAB_0eac82: mov r2,0xf984
0eac86  LAB_0eac86: mov r0,0xfe50
0eac8a  mov r1,0xfe6c
0eac8e  sub r1,0xfe9e
0eac92  jmpr cc_NN,0x0eaca4
0eac94  add r1,r2
0eac96  cmp r0,0xfe50
0eac9a  jmpr cc_NE,0x0eaca4
0eac9c  sub r0,#0x1
0eac9e  jmpr cc_NC,0x0eaca4
0eaca0  mov r0,#0x47
0eaca4  LAB_0eaca4: cmp r0,#0x0
0eaca6  jmpr cc_NE,0x0eacac
0eaca8  mov r0,#0x48
0eacac  LAB_0eacac: movb 0xf567,RL0
0eacb0  movb 0xf569,RL0
0eacb4  mov 0xf966,r1
0eacb8  mov 0xf968,r2
0eacbc  scxt 0xff0e,#0x0
0eacc0  push 0xfe0c
0eacc2  push 0xfe0e
0eacc4  mov r4,0xf966
0eacc8  mov r2,r4
0eacca  shl r4,#0x4
0eaccc  shr r2,#0xc
0eacce  mov 0xfe0c,r2
0eacd2  mov 0xfe0e,r4
0eacd6  mov r4,0xf968
0eacda  divlu r4
0eacdc  movbz r4,0xf567
0eace0  shl r4,#0x4
0eace2  add r4,0xfe0e
0eace6  mov 0xf972,r4
0eacea  pop 0xfe0e
0eacec  pop 0xfe0c
0eacee  pop 0xff0e
0eacf0  LAB_0eacf0: bset 0xfdd4.0xd
0eacf2  LAB_0eacf2: jmpa cc_UC,0x0eaf36
0eacf6  LAB_0eacf6: movb RL1,0xf572
0eacfa  jmpr cc_NE,0x0ead50
0eacfc  bmov 0xfda6.0x2,0xffd4.0x6
0ead00  bset 0xfdd4.0x3
0ead02  bset 0xff46.0x6
0ead04  mov r2,0xf7c8
0ead08  mov r1,0xfe6c
0ead0c  jnb r1.0xf,0x0ead26
0ead10  mov r3,0xf052
0ead14  jb r3.0xf,0x0ead26
0ead18  LAB_0ead18: extr #0x1
0ead1a  jb 0xff7c.0x7,0x0ead18
0ead1e  mov r2,0xf7c8
0ead22  add r2,0xff1e
0ead26  LAB_0ead26: mov r3,r1
0ead28  mov r4,r2
0ead2a  sub r3,0xf98a
0ead2e  subc r4,0xf98c
0ead32  mov 0xf96e,r3
0ead36  mov 0xf970,r4
0ead3a  mov 0xf98a,r1
0ead3e  mov 0xf98c,r2
0ead42  movb RL0,#0x1
0ead44  subb 0xf572,0xff1e
0ead48  bclr 0xfda8.0x5
0ead4a  bclr 0xfda8.0x4
0ead4c  jmpa cc_UC,0x0eaf36
0ead50  LAB_0ead50: scxt 0xff0e,#0x0
0ead54  push 0xfe0c
0ead56  push 0xfe0e
0ead58  bcmp 0xfda6.0x2,0xffd4.0x6
0ead5c  jmpa cc_NN,0x0eaf30
0ead60  bmov 0xfda6.0x2,0xffd4.0x6
0ead64  bset 0xfda8.0x4
0ead66  jb 0xfda8.0x4,0x0ead6e
0ead6a  jmpa cc_UC,0x0eaf30
0ead6e  LAB_0ead6e: mov r4,0xf9a4
0ead72  mov r2,0xf7c8
0ead76  mov r1,0xfe6c
0ead7a  jnb r1.0xf,0x0ead94
0ead7e  mov r3,0xf052
0ead82  jb r3.0xf,0x0ead94
0ead86  LAB_0ead86: extr #0x1
0ead88  jb 0xff7c.0x7,0x0ead86
0ead8c  mov r2,0xf7c8
0ead90  add r2,0xff1e
0ead94  LAB_0ead94: mov 0xfe0e,r1
0ead98  sub 0xfe0e,0xf98a
0ead9c  mov 0xfe0c,r2
0eada0  subc 0xfe0c,0xf98c
0eada4  mov 0xf96e,0xfe0e
0eada8  mov 0xf970,0xfe0c
0eadac  mov 0xf98a,r1
0eadb0  mov 0xf98c,r2
0eadb4  jnb 0xfda6.0x2,0x0eadc2
0eadb8  movb RL1,0xc27c
0eadbc  subb RL1,0xc27b
0eadc0  jmpr cc_UC,0x0eadca
0eadc2  LAB_0eadc2: movb RL1,0xc27b
0eadc6  subb RL1,0xc27c
0eadca  LAB_0eadca: jmpr cc_NN,0x0eadd0
0eadcc  addb RL1,#0x48
0eadd0  LAB_0eadd0: movb 0xf570,RL1
0eadd4  movb RL1,#0x48
0eadd8  subb RL1,0xf570
0eaddc  movb 0xf56e,RL1
0eade0  movbz r1,0xf570
0eade4  divlu r1
0eade6  mov 0xf9a2,0xfe0e
0eadea  mov 0xf9a4,0xfe0e
0eadee  jb 0xfdd4.0x8,0x0eae00
0eadf2  mov r1,0xf9a4
0eadf6  bclr 0xfdd4.0xf
0eadf8  cmp r1,#0x4e2
0eadfc  jmpr cc_ULE,0x0eae00
0eadfe  bset 0xfdd4.0xf
0eae00  LAB_0eae00: mov r1,0xf96e
0eae04  mov r2,0xf970
0eae08  cmp r2,#0x0
0eae0a  jmpa cc_C,0x0eaf0a
0eae0e  jmpr cc_NE,0x0eae18
0eae10  cmp r1,#0xab0
0eae14  jmpa cc_ULE,0x0eaf0a
0eae18  LAB_0eae18: cmp r2,#0x7
0eae1a  jmpa cc_UGT,0x0eaf0a
0eae1e  jmpr cc_NE,0x0eae26
0eae20  cmp r1,#0xb05a
0eae24  jmpr cc_NC,0x0eaf0a
0eae26  LAB_0eae26: jb 0xfda8.0x5,0x0eae32
0eae2a  mov r1,#0x100
0eae2e  bset 0xfda8.0x5
0eae30  jmpr cc_UC,0x0eae52
0eae32  LAB_0eae32: mov r1,0xf9a4
0eae36  shr r1,#0x8
0eae38  mov 0xfe0c,r1
0eae3c  mov r1,0xf9a4
0eae40  shl r1,#0x8
0eae42  mov 0xfe0e,r1
0eae46  divlu r4
0eae48  jmpr cc_NV,0x0eae4e
0eae4a  mov 0xfe0e,0xff1e
0eae4e  LAB_0eae4e: mov r1,0xfe0e
0eae52  LAB_0eae52: cmp r1,#0x200
0eae56  jmpr cc_NC,0x0eaf0a
0eae58  cmp r1,#0x80
0eae5c  jmpr cc_ULE,0x0eaf0a
0eae5e  bset 0xfdd4.0x3
0eae60  subb 0xf572,0xff1e
0eae64  movb RL1,0xf572
0eae68  cmpb RL1,#0x4
0eae6a  jmpr cc_C,0x0eae7e
0eae6c  jb 0xfda6.0xb,0x0eae7e
0eae70  bset 0xfda6.0xb
0eae72  bset 0xfd02.0x5
0eae74  bor 0xfd04.0x5,0xfd00.0x5
0eae78  bmov 0xfd00.0x5,0xfd02.0x5
0eae7c  jmpr cc_UC,0x0eaf30
0eae7e  LAB_0eae7e: jnb 0xfda6.0xa,0x0eaf08
0eae82  jb 0xfdf4.0x7,0x0eaf08
0eae86  bclr 0xff96.0x6
0eae88  bclr 0xff6a.0x6
0eae8a  bclr 0xff64.0x6
0eae8c  bclr 0xff44.0x6
0eae8e  bclr 0xff48.0x6
0eae90  bclr 0xff50.0x6
0eae92  bclr 0xff20.0x6
0eae94  bfldh 0xff58,#0x70,#0x0
0eae98  atomic #0x1
0eae9a  bfldl 0xff46,#0x2,#0x9f
0eae9e  atomic #0x1
0eaea0  bfldh 0xff46,#0xf1,#0x0
0eaea4  mov 0xfe50,#0xc000
0eaea8  extr #0x1
0eaeaa  mov 0xfe50,#0xc000
0eaeae  jnb 0xfda6.0x2,0x0eaeb8
0eaeb2  movbz r1,0xc27c
0eaeb6  jmpr cc_UC,0x0eaebc
0eaeb8  LAB_0eaeb8: movbz r1,0xc27b
0eaebc  LAB_0eaebc: movb 0xf571,RL1
0eaec0  movb RL2,#0x49
0eaec4  subb RL2,RL1
0eaec6  cmpb RL2,#0x24
0eaeca  jmpr cc_ULE,0x0eaed0
0eaecc  subb RL2,#0x24
0eaed0  LAB_0eaed0: movbz r2,RL2
0eaed2  mov 0xfe70,r2
0eaed6  add 0xfe70,#0xc000
0eaeda  mov 0xfe4a,0xf9a2
0eaede  mov 0xfe48,0xfe4a
0eaee2  movb RL1,0xf56e
0eaee6  movb 0xf56f,RL1
0eaeea  atomic #0x1
0eaeec  bfldl 0xff50,#0x8,#0x4f
0eaef0  bfldl 0xff20,#0x8,#0x4f
0eaef4  bset 0xff20.0x6
0eaef6  mov 0xff48,#0x8084
0eaefa  bset 0xfda6.0x9
0eaefc  trap #0x000180
0eaefe  extr #0x1
0eaf00  bfldl 0xff70,#0x72,#0xf
0eaf04  bset 0xff48.0x6
0eaf06  bset 0xfdd4.0x9
0eaf08  LAB_0eaf08: jmpr cc_UC,0x0eaf30
0eaf0a  LAB_0eaf0a: bset 0xfda6.0x8
0eaf0c  extr #0x1
0eaf0e  bclr 0xff70.0x6
0eaf10  bclr 0xff68.0x6
0eaf12  extr #0x1
0eaf14  bclr 0xff6c.0x6
0eaf16  extr #0x1
0eaf18  bclr 0xff84.0x6
0eaf1a  bclr 0xff96.0x6
0eaf1c  bclr 0xff66.0x6
0eaf1e  bclr 0xff64.0x6
0eaf20  bclr 0xff44.0x6
0eaf22  bclr 0xff50.0x6
0eaf24  bclr 0xff20.0x6
0eaf26  bset 0xfdd4.0x7
0eaf28  bset 0xfdd4.0x6
0eaf2a  sub 0xf99a,0xff1e
0eaf2e  jmpr cc_UC,0x0eaf30
0eaf30  LAB_0eaf30: pop 0xfe0e
0eaf32  pop 0xfe0c
0eaf34  pop 0xff0e
0eaf36  LAB_0eaf36: pop 0xfe10
0eaf38  reti
*/
