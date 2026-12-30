// ign_trap7e_coil_diag @ 0ee016  (1162 bytes)

/* WARNING: Removing unreachable block (ram,0x0ee394) */
/* WARNING: Removing unreachable block (ram,0x0ee3a2) */
/* WARNING: Removing unreachable block (ram,0x0ee14c) */
/* WARNING: Removing unreachable block (ram,0x0ee0a4) */
/* WARNING: Removing unreachable block (ram,0x0ee166) */
/* WARNING: Removing unreachable block (ram,0x0ee174) */
/* WARNING: Removing unreachable block (ram,0x0ee2d2) */
/* WARNING: Removing unreachable block (ram,0x0ee37a) */
/* vec 0x7E TRAP 0x7E (bank 0xFBFA): 1 ms wasted-spark coil A/B primary current diagnostic (ADC
   0xD4E0 vs 0xF894/0xF892, debounce 0xC28B..E, cut 0xFDCE.0/1) */

void ign_trap7e_coil_diag(void)

{
  ushort uVar1;
  char cVar2;
  short sVar3;
  ushort uVar4;
  ushort uVar5;
  ushort uVar6;
  short sVar7;
  short sVar8;
  byte bVar9;
  
  uVar1 = PSW;
  PSW = uVar1 & 0xfff | 0x9000;
  if (DAT_00f543 != '\0') {
    DAT_00f543 = DAT_00f543 + -1;
  }
  uVar1 = v_adc_buf;
  uVar1 = uVar1 & 0x3ff;
  uVar4 = v_ign_coil_diag_cut;
  if ((uVar4 & 1) == 0) {
    uVar4 = P2;
    if (((uVar4 & 0x1000) == 0) || (uVar4 = DAT_00fda0, (uVar4 & 0x800) != 0)) {
      uVar4 = DAT_00fda0;
      if ((uVar4 & 0x80) == 0) {
        uVar4 = DAT_00fda0;
        DAT_00fda0 = uVar4 & 0xfeff;
        uVar4 = DAT_00fda0;
        DAT_00fda0 = uVar4 & 0xfdff;
      }
      else {
        uVar4 = DAT_00fda0;
        DAT_00fda0 = uVar4 & 0xff7f;
        uVar4 = DAT_00fda0;
        DAT_00fda0 = uVar4 | 0x200;
      }
    }
    else {
      uVar4 = DAT_00fda0;
      if ((uVar4 & 0x80) == 0) {
        uVar4 = DAT_00fda0;
        DAT_00fda0 = uVar4 | 0x80;
        uVar4 = DAT_00fda0;
        DAT_00fda0 = uVar4 | 0x100;
      }
    }
    uVar4 = DAT_00fda0;
    if ((uVar4 & 0x80) == 0) {
      sVar7 = v_adc_scan_t1;
      sVar3 = DAT_00f8aa;
      if (sVar7 + 0x4b == sVar3 || (sVar7 + 0x4b) - sVar3 < 0) goto LAB_0ee070;
    }
    else {
LAB_0ee070:
      uVar4 = DAT_00fda0;
      if ((uVar4 & 0x100) != 0) {
        sVar3 = DAT_00f8a8;
        sVar7 = v_adc_scan_t1;
        if (sVar3 + 0x12 == sVar7 || (sVar3 + 0x12) - sVar7 < 0) {
          uVar4 = v_crk_sync_flags;
          if ((uVar4 & 0x10) == 0) {
            sVar3 = Ram00f95c;
            uVar4 = Ram00f95a;
            if ((sVar3 == 0) && (uVar4 < 0x2bf2)) {
              uVar5 = P2;
              uVar4 = PSW;
              PSW = uVar4 & 0xfffd | ((uVar5 & 0x2000) >> 0xd) << 1;
              sVar7 = DAT_00f8b0;
              sVar3 = DAT_00f890;
              sVar8 = v_adc_scan_t1;
              if (sVar7 + sVar3 != sVar8 && -1 < (sVar7 + sVar3) - sVar8) goto LAB_0ee110;
            }
          }
          DAT_00f8b4 = uVar1;
          uVar4 = DAT_00f8b6;
          uVar5 = DAT_00f8b6;
          if (uVar1 != uVar5 && uVar4 <= uVar1) {
            DAT_00f8b6 = uVar1;
          }
          cVar2 = DAT_00c28b;
          uVar4 = DAT_00f894;
          uVar5 = DAT_00f894;
          if (uVar1 == uVar5 || uVar1 < uVar4) {
            bVar9 = cVar2 - 1;
            if (cVar2 == '\0') {
              bVar9 = 0;
            }
          }
          else {
            uVar4 = DAT_00f89a;
            DAT_00f89a = uVar4 | 1;
            DAT_00f544 = '\x10';
            uVar4 = DAT_00f89e;
            DAT_00f89e = uVar4 & 0xfffe;
            bVar9 = cVar2 + 0x7f;
            uVar4 = DAT_00fd9e;
            DAT_00fd9e = uVar4 | 0x100;
          }
          DAT_00c28b = bVar9;
          if (bVar9 < 0x80) {
            uVar4 = v_ign_coil_diag_cut;
            v_ign_coil_diag_cut = uVar4 & 0xfffe;
          }
          else {
            uVar4 = v_ign_coil_diag_cut;
            v_ign_coil_diag_cut = uVar4 | 1;
          }
          uVar4 = DAT_00fda0;
          DAT_00fda0 = uVar4 & 0xfeff;
        }
      }
LAB_0ee110:
      uVar4 = DAT_00fda0;
      if (((uVar4 & 0x200) != 0) || (uVar4 = P2, (uVar4 & 0x1000) != 0)) {
        sVar7 = DAT_00f8a8;
        sVar3 = DAT_00f88e;
        sVar8 = v_adc_scan_t1;
        if (sVar7 + sVar3 == sVar8 || (sVar7 + sVar3) - sVar8 < 0) {
          uVar4 = v_crk_sync_flags;
          if ((uVar4 & 0x10) == 0) {
            sVar3 = Ram00f95c;
            uVar4 = Ram00f95a;
            if ((sVar3 == 0) && (uVar4 < 0x2bf2)) {
              uVar4 = DAT_00fd9e;
              if ((uVar4 & 0x20) == 0) {
                uVar5 = P2;
                uVar4 = PSW;
                PSW = uVar4 & 0xfffd | ((uVar5 & 0x2000) >> 0xd) << 1;
              }
              sVar3 = DAT_00f8b0;
              sVar7 = v_adc_scan_t1;
              if (-1 < sVar3 - sVar7) goto LAB_0ee18e;
              uVar5 = P2;
              uVar4 = PSW;
              PSW = uVar4 & 0xfffd | ((uVar5 & 0x2000) >> 0xd) << 1;
            }
          }
          sVar3 = DAT_00f850;
          if (sVar3 == -1) {
            DAT_00f8ac = uVar1;
            uVar4 = DAT_00fda0;
            DAT_00fda0 = uVar4 | 0x400;
          }
        }
      }
    }
LAB_0ee18e:
    uVar4 = DAT_00fda0;
    if (((uVar4 & 0x200) != 0) && (uVar4 = DAT_00fda0, (uVar4 & 0x400) != 0)) {
      uVar4 = DAT_00f8ac;
      DAT_00f8b8 = uVar4;
      uVar5 = DAT_00f8ba;
      if (uVar4 < uVar5) {
        DAT_00f8ba = uVar4;
      }
      uVar5 = DAT_00f8ac;
      uVar4 = DAT_00f892;
      if (uVar5 < uVar4) {
        uVar4 = DAT_00f896;
        DAT_00f896 = uVar4 | 1;
        uVar4 = DAT_00f89e;
        DAT_00f89e = uVar4 & 0xfffe;
        uVar4 = DAT_00f898;
        DAT_00f898 = uVar4 | 1;
        DAT_00f544 = '\x10';
        uVar4 = DAT_00f89e;
        DAT_00f89e = uVar4 & 0xfffe;
        cVar2 = DAT_00c28c;
        DAT_00c28c = cVar2 + '\x01';
        uVar4 = DAT_00fd9e;
        DAT_00fd9e = uVar4 | 0x100;
      }
      uVar4 = DAT_00fda0;
      DAT_00fda0 = uVar4 & 0xfdff;
      uVar4 = DAT_00fda0;
      DAT_00fda0 = uVar4 & 0xfeff;
      uVar4 = DAT_00fda0;
      DAT_00fda0 = uVar4 & 0xfbff;
    }
    uVar6 = DAT_00f89a;
    uVar5 = DAT_00f898;
    uVar4 = DAT_00f896;
    DAT_00f89c = uVar6 | uVar5 | uVar4;
    if (DAT_00f543 == '\0') {
      uVar4 = DAT_00f89c;
      if ((uVar4 & 1) == 0) {
        if (DAT_00f544 == '\0') {
          uVar4 = DAT_00f89e;
          DAT_00f89e = uVar4 & 0xfffe;
        }
        else {
          DAT_00f544 = DAT_00f544 + -1;
          uVar4 = DAT_00f89e;
          DAT_00f89e = uVar4 | 1;
        }
      }
      else {
        DAT_00f544 = '\x10';
        uVar4 = DAT_00f89e;
        DAT_00f89e = uVar4 & 0xfffe;
      }
    }
  }
  else {
    uVar4 = DAT_00fda0;
    DAT_00fda0 = uVar4 & 0xff7f;
    uVar4 = DAT_00fda0;
    DAT_00fda0 = uVar4 & 0xfeff;
    uVar4 = DAT_00fda0;
    DAT_00fda0 = uVar4 & 0xfdff;
    uVar4 = DAT_00fda0;
    DAT_00fda0 = uVar4 & 0xfbff;
    uVar4 = DAT_00fd9e;
    DAT_00fd9e = uVar4 | 0x100;
  }
  uVar4 = v_ign_coil_diag_cut;
  if ((uVar4 & 2) != 0) {
    uVar1 = DAT_00fda0;
    DAT_00fda0 = uVar1 & 0xefff;
    uVar1 = DAT_00fda0;
    DAT_00fda0 = uVar1 & 0xdfff;
    uVar1 = DAT_00fda0;
    DAT_00fda0 = uVar1 & 0xbfff;
    uVar1 = DAT_00fda0;
    DAT_00fda0 = uVar1 & 0x7fff;
    uVar1 = DAT_00fd9e;
    DAT_00fd9e = uVar1 | 0x200;
    goto LAB_0ee48e;
  }
  uVar4 = P2;
  if (((uVar4 & 0x2000) == 0) || (uVar4 = DAT_00fda2, (uVar4 & 1) != 0)) {
    uVar4 = DAT_00fda0;
    if ((uVar4 & 0x1000) == 0) {
      uVar4 = DAT_00fda0;
      DAT_00fda0 = uVar4 & 0xdfff;
      uVar4 = DAT_00fda0;
      DAT_00fda0 = uVar4 & 0xbfff;
    }
    else {
      uVar4 = DAT_00fda0;
      DAT_00fda0 = uVar4 & 0xefff;
      uVar4 = DAT_00fda0;
      DAT_00fda0 = uVar4 | 0x4000;
    }
  }
  else {
    uVar4 = DAT_00fda0;
    if ((uVar4 & 0x1000) == 0) {
      uVar4 = DAT_00fda0;
      DAT_00fda0 = uVar4 | 0x1000;
      uVar4 = DAT_00fda0;
      DAT_00fda0 = uVar4 | 0x2000;
    }
  }
  uVar4 = DAT_00fda0;
  if ((uVar4 & 0x1000) == 0) {
    sVar7 = v_adc_scan_t1;
    sVar3 = DAT_00f8b0;
    if (sVar7 + 0x4b == sVar3 || (sVar7 + 0x4b) - sVar3 < 0) goto LAB_0ee29e;
  }
  else {
LAB_0ee29e:
    uVar4 = DAT_00fda0;
    if ((uVar4 & 0x2000) != 0) {
      sVar3 = DAT_00f8ae;
      sVar7 = v_adc_scan_t1;
      if (sVar3 + 0x12 == sVar7 || (sVar3 + 0x12) - sVar7 < 0) {
        uVar4 = v_crk_sync_flags;
        if ((uVar4 & 0x10) == 0) {
          sVar3 = Ram00f95c;
          uVar4 = Ram00f95a;
          if ((sVar3 == 0) && (uVar4 < 0x2bf2)) {
            uVar5 = P2;
            uVar4 = PSW;
            PSW = uVar4 & 0xfffd | ((uVar5 & 0x1000) >> 0xc) << 1;
            sVar7 = DAT_00f8aa;
            sVar3 = DAT_00f890;
            sVar8 = v_adc_scan_t1;
            if (sVar7 + sVar3 != sVar8 && -1 < (sVar7 + sVar3) - sVar8) goto LAB_0ee33e;
          }
        }
        DAT_00f8b4 = uVar1;
        uVar4 = DAT_00f8b6;
        uVar5 = DAT_00f8b6;
        if (uVar1 != uVar5 && uVar4 <= uVar1) {
          DAT_00f8b6 = uVar1;
        }
        cVar2 = DAT_00c28d;
        uVar4 = DAT_00f894;
        uVar5 = DAT_00f894;
        if (uVar1 == uVar5 || uVar1 < uVar4) {
          bVar9 = cVar2 - 1;
          if (cVar2 == '\0') {
            bVar9 = 0;
          }
        }
        else {
          uVar4 = DAT_00f89a;
          DAT_00f89a = uVar4 | 2;
          DAT_00f545 = '\x10';
          uVar4 = DAT_00f89e;
          DAT_00f89e = uVar4 & 0xfffd;
          bVar9 = cVar2 + 0x7f;
          uVar4 = DAT_00fd9e;
          DAT_00fd9e = uVar4 | 0x200;
        }
        DAT_00c28d = bVar9;
        if (bVar9 < 0x80) {
          uVar4 = v_ign_coil_diag_cut;
          v_ign_coil_diag_cut = uVar4 & 0xfffd;
        }
        else {
          uVar4 = v_ign_coil_diag_cut;
          v_ign_coil_diag_cut = uVar4 | 2;
        }
        uVar4 = DAT_00fda0;
        DAT_00fda0 = uVar4 & 0xdfff;
      }
    }
LAB_0ee33e:
    uVar4 = DAT_00fda0;
    if (((uVar4 & 0x4000) != 0) || (uVar4 = P2, (uVar4 & 0x2000) != 0)) {
      sVar7 = DAT_00f8ae;
      sVar3 = DAT_00f88e;
      sVar8 = v_adc_scan_t1;
      if (sVar7 + sVar3 == sVar8 || (sVar7 + sVar3) - sVar8 < 0) {
        uVar4 = v_crk_sync_flags;
        if ((uVar4 & 0x10) == 0) {
          sVar3 = Ram00f95c;
          uVar4 = Ram00f95a;
          if ((sVar3 == 0) && (uVar4 < 0x2bf2)) {
            uVar4 = DAT_00fd9e;
            if ((uVar4 & 0x20) == 0) {
              uVar5 = P2;
              uVar4 = PSW;
              PSW = uVar4 & 0xfffd | ((uVar5 & 0x1000) >> 0xc) << 1;
            }
            sVar3 = DAT_00f8aa;
            sVar7 = v_adc_scan_t1;
            if (-1 < sVar3 - sVar7) goto LAB_0ee3bc;
            uVar5 = P2;
            uVar4 = PSW;
            PSW = uVar4 & 0xfffd | ((uVar5 & 0x1000) >> 0xc) << 1;
          }
        }
        sVar3 = DAT_00f850;
        if (sVar3 == -1) {
          DAT_00f8b2 = uVar1;
          uVar1 = DAT_00fda0;
          DAT_00fda0 = uVar1 | 0x8000;
        }
      }
    }
  }
LAB_0ee3bc:
  uVar1 = DAT_00fda0;
  if (((uVar1 & 0x4000) != 0) && (uVar1 = DAT_00fda0, (uVar1 & 0x8000) != 0)) {
    uVar1 = DAT_00f8b2;
    DAT_00f8b8 = uVar1;
    uVar4 = DAT_00f8ba;
    if (uVar1 < uVar4) {
      DAT_00f8ba = uVar1;
    }
    uVar4 = DAT_00f8b2;
    uVar1 = DAT_00f892;
    if (uVar4 < uVar1) {
      uVar1 = DAT_00f896;
      DAT_00f896 = uVar1 | 2;
      uVar1 = DAT_00f89e;
      DAT_00f89e = uVar1 & 0xfffd;
      uVar1 = DAT_00f898;
      DAT_00f898 = uVar1 | 2;
      DAT_00f545 = '\x10';
      uVar1 = DAT_00f89e;
      DAT_00f89e = uVar1 & 0xfffd;
      cVar2 = DAT_00c28e;
      DAT_00c28e = cVar2 + '\x01';
      uVar1 = DAT_00fd9e;
      DAT_00fd9e = uVar1 | 0x200;
    }
    uVar1 = DAT_00fda0;
    DAT_00fda0 = uVar1 & 0xbfff;
    uVar1 = DAT_00fda0;
    DAT_00fda0 = uVar1 & 0xdfff;
    uVar1 = DAT_00fda0;
    DAT_00fda0 = uVar1 & 0x7fff;
  }
  uVar5 = DAT_00f89a;
  uVar4 = DAT_00f898;
  uVar1 = DAT_00f896;
  DAT_00f89c = uVar5 | uVar4 | uVar1;
  if (DAT_00f543 == '\0') {
    uVar1 = DAT_00f89c;
    if ((uVar1 & 2) == 0) {
      if (DAT_00f545 == '\0') {
        uVar1 = DAT_00f89e;
        DAT_00f89e = uVar1 & 0xfffd;
      }
      else {
        DAT_00f545 = DAT_00f545 + -1;
        uVar1 = DAT_00f89e;
        DAT_00f89e = uVar1 | 2;
      }
    }
    else {
      DAT_00f545 = '\x10';
      uVar1 = DAT_00f89e;
      DAT_00f89e = uVar1 & 0xfffd;
    }
  }
LAB_0ee48e:
  if (DAT_00f543 == '\0') {
    DAT_00f543 = '@';
  }
  return;
}


/* ---- disassembly ----
0ee016  bfldh 0xff10,#0xf0,#0x90
0ee01a  scxt 0xfe10,#0xfbfa
0ee01e  nop
0ee020  movb RL1,0xf543
0ee024  jmpr cc_EQ,0x0ee02a
0ee026  addb 0xf543,0xff1e
0ee02a  LAB_0ee02a: mov r3,0xd4e0
0ee02e  and r3,#0x3ff
0ee032  jnb 0xfdce.0x0,0x0ee03a
0ee036  jmpa cc_UC,0x0ee256
0ee03a  LAB_0ee03a: jnb 0xffc0.0xc,0x0ee04c
0ee03e  jb 0xfda0.0xb,0x0ee04c
0ee042  jb 0xfda0.0x7,0x0ee04a
0ee046  bset 0xfda0.0x7
0ee048  bset 0xfda0.0x8
0ee04a  LAB_0ee04a: jmpr cc_UC,0x0ee05a
0ee04c  LAB_0ee04c: jnb 0xfda0.0x7,0x0ee056
0ee050  bclr 0xfda0.0x7
0ee052  bset 0xfda0.0x9
0ee054  jmpr cc_UC,0x0ee05a
0ee056  LAB_0ee056: bclr 0xfda0.0x8
0ee058  bclr 0xfda0.0x9
0ee05a  LAB_0ee05a: jb 0xfda0.0x7,0x0ee070
0ee05e  mov r1,0xf926
0ee062  add r1,#0x4b
0ee066  sub r1,0xf8aa
0ee06a  cmp r1,#0x0
0ee06c  jmpa cc_SGT,0x0ee18e
0ee070  LAB_0ee070: jnb 0xfda0.0x8,0x0ee110
0ee074  mov r1,0xf8a8
0ee078  add r1,#0x12
0ee07c  sub r1,0xf926
0ee080  cmp r1,#0x0
0ee082  jmpr cc_SGT,0x0ee110
0ee084  jb 0xfdd4.0x4,0x0ee0b6
0ee088  mov r1,0xf95c
0ee08c  mov r2,0xf95a
0ee090  cmp r1,#0x0
0ee092  jmpr cc_UGT,0x0ee0b6
0ee094  cmp r2,#0x2bf2
0ee098  jmpr cc_NC,0x0ee0b6
0ee09a  mov r1,#0x0
0ee09c  bmov 0xff10.0x1,0xffc0.0xd
0ee0a0  addc r1,#0x0
0ee0a2  cmp r1,#0x1
0ee0a4  jmpr cc_EQ,0x0ee110
0ee0a6  mov r1,0xf8b0
0ee0aa  add r1,0xf890
0ee0ae  sub r1,0xf926
0ee0b2  cmp r1,#0x0
0ee0b4  jmpr cc_SGT,0x0ee110
0ee0b6  LAB_0ee0b6: mov 0xf8b4,r3
0ee0ba  cmp r3,0xf8b6
0ee0be  jmpr cc_ULE,0x0ee0c4
0ee0c0  mov 0xf8b6,r3
0ee0c4  LAB_0ee0c4: movb RL1,0xc28b
0ee0c8  cmp r3,0xf894
0ee0cc  jmpr cc_ULE,0x0ee0f4
0ee0ce  mov r2,0xf89a
0ee0d2  or r2,#0x1
0ee0d4  mov 0xf89a,r2
0ee0d8  movb RL2,#0x10
0ee0dc  movb 0xf544,RL2
0ee0e0  mov r2,0xf89e
0ee0e4  and r2,#0xfffe
0ee0e8  mov 0xf89e,r2
0ee0ec  addb RL1,#0x7f
0ee0f0  bset 0xfd9e.0x8
0ee0f2  jmpr cc_UC,0x0ee0fa
0ee0f4  LAB_0ee0f4: subb RL1,#0x1
0ee0f6  jmpr cc_NC,0x0ee0fa
0ee0f8  movb RL1,#0x0
0ee0fa  LAB_0ee0fa: movb 0xc28b,RL1
0ee0fe  cmpb RL1,#0x80
0ee102  jmpr cc_C,0x0ee108
0ee104  bset 0xfdce.0x0
0ee106  jmpr cc_UC,0x0ee10a
0ee108  LAB_0ee108: bclr 0xfdce.0x0
0ee10a  LAB_0ee10a: jmpr cc_UC,0x0ee10c
0ee10c  LAB_0ee10c: bclr 0xfda0.0x8
0ee10e  jmpr cc_UC,0x0ee110
0ee110  LAB_0ee110: jb 0xfda0.0x9,0x0ee118
0ee114  jnb 0xffc0.0xc,0x0ee18e
0ee118  LAB_0ee118: mov r1,0xf8a8
0ee11c  add r1,0xf88e
0ee120  sub r1,0xf926
0ee124  cmp r1,#0x0
0ee126  jmpr cc_SGT,0x0ee18c
0ee128  jb 0xfdd4.0x4,0x0ee176
0ee12c  mov r1,0xf95c
0ee130  mov r2,0xf95a
0ee134  cmp r1,#0x0
0ee136  jmpr cc_UGT,0x0ee176
0ee138  cmp r2,#0x2bf2
0ee13c  jmpr cc_NC,0x0ee176
0ee13e  jb 0xfd9e.0x5,0x0ee14e
0ee142  mov r1,#0x0
0ee144  bmov 0xff10.0x1,0xffc0.0xd
0ee148  addc r1,#0x0
0ee14a  cmp r1,#0x1
0ee14c  jmpr cc_EQ,0x0ee18c
0ee14e  LAB_0ee14e: mov r1,0xf8b0
0ee152  sub r1,0xf926
0ee156  cmp r1,#0x0
0ee158  jmpr cc_SGE,0x0ee18c
0ee15a  mov r1,#0x0
0ee15c  bmov 0xff10.0x1,0xffc0.0xd
0ee160  addc r1,#0x0
0ee162  cmp r1,#0x1
0ee164  jmpr cc_NE,0x0ee176
0ee166  mov r1,0xf926
0ee16a  add r1,#0x4b
0ee16e  sub r1,0xf8ae
0ee172  cmp r1,#0x0
0ee174  jmpr cc_SGE,0x0ee18c
0ee176  LAB_0ee176: mov r1,0xf850
0ee17a  and r1,#0xffff
0ee17e  cmp r1,#0xffff
0ee182  jmpr cc_NE,0x0ee18c
0ee184  mov 0xf8ac,r3
0ee188  bset 0xfda0.0xa
0ee18a  jmpr cc_UC,0x0ee18c
0ee18c  LAB_0ee18c: jmpr cc_UC,0x0ee18e
0ee18e  LAB_0ee18e: jnb 0xfda0.0x9,0x0ee1fc
0ee192  jnb 0xfda0.0xa,0x0ee1fc
0ee196  mov r1,0xf8ac
0ee19a  mov 0xf8b8,r1
0ee19e  cmp r1,0xf8ba
0ee1a2  jmpr cc_NC,0x0ee1a8
0ee1a4  mov 0xf8ba,r1
0ee1a8  LAB_0ee1a8: mov r1,0xf8ac
0ee1ac  cmp r1,0xf892
0ee1b0  jmpr cc_NC,0x0ee1f4
0ee1b2  mov r1,0xf896
0ee1b6  or r1,#0x1
0ee1b8  mov 0xf896,r1
0ee1bc  movb RL1,#0x10
0ee1c0  movb 0xf544,RL1
0ee1c4  mov r1,0xf89e
0ee1c8  and r1,#0xfffe
0ee1cc  mov 0xf89e,r1
0ee1d0  mov r1,0xf898
0ee1d4  or r1,#0x1
0ee1d6  mov 0xf898,r1
0ee1da  movb RL1,#0x10
0ee1de  movb 0xf544,RL1
0ee1e2  mov r1,0xf89e
0ee1e6  and r1,#0xfffe
0ee1ea  mov 0xf89e,r1
0ee1ee  subb 0xc28c,0xff1e
0ee1f2  bset 0xfd9e.0x8
0ee1f4  LAB_0ee1f4: bclr 0xfda0.0x9
0ee1f6  bclr 0xfda0.0x8
0ee1f8  bclr 0xfda0.0xa
0ee1fa  jmpr cc_UC,0x0ee1fc
0ee1fc  LAB_0ee1fc: mov r1,0xf89a
0ee200  or r1,0xf898
0ee204  or r1,0xf896
0ee208  mov 0xf89c,r1
0ee20c  movb RL1,0xf543
0ee210  jmpr cc_NE,0x0ee254
0ee212  mov r1,0xf89c
0ee216  and r1,#0x1
0ee218  jmpr cc_NE,0x0ee240
0ee21a  movb RL2,0xf544
0ee21e  jmpr cc_EQ,0x0ee232
0ee220  subb RL2,#0x1
0ee222  movb 0xf544,RL2
0ee226  mov r1,0xf89e
0ee22a  or r1,#0x1
0ee22c  mov 0xf89e,r1
0ee230  jmpr cc_UC,0x0ee23e
0ee232  LAB_0ee232: mov r1,0xf89e
0ee236  and r1,#0xfffe
0ee23a  mov 0xf89e,r1
0ee23e  LAB_0ee23e: jmpr cc_UC,0x0ee254
0ee240  LAB_0ee240: movb RL2,#0x10
0ee244  movb 0xf544,RL2
0ee248  mov r1,0xf89e
0ee24c  and r1,#0xfffe
0ee250  mov 0xf89e,r1
0ee254  LAB_0ee254: jmpr cc_UC,0x0ee260
0ee256  LAB_0ee256: bclr 0xfda0.0x7
0ee258  bclr 0xfda0.0x8
0ee25a  bclr 0xfda0.0x9
0ee25c  bclr 0xfda0.0xa
0ee25e  bset 0xfd9e.0x8
0ee260  LAB_0ee260: jnb 0xfdce.0x1,0x0ee268
0ee264  jmpa cc_UC,0x0ee484
0ee268  LAB_0ee268: jnb 0xffc0.0xd,0x0ee27a
0ee26c  jb 0xfda2.0x0,0x0ee27a
0ee270  jb 0xfda0.0xc,0x0ee278
0ee274  bset 0xfda0.0xc
0ee276  bset 0xfda0.0xd
0ee278  LAB_0ee278: jmpr cc_UC,0x0ee288
0ee27a  LAB_0ee27a: jnb 0xfda0.0xc,0x0ee284
0ee27e  bclr 0xfda0.0xc
0ee280  bset 0xfda0.0xe
0ee282  jmpr cc_UC,0x0ee288
0ee284  LAB_0ee284: bclr 0xfda0.0xd
0ee286  bclr 0xfda0.0xe
0ee288  LAB_0ee288: jb 0xfda0.0xc,0x0ee29e
0ee28c  mov r1,0xf926
0ee290  add r1,#0x4b
0ee294  sub r1,0xf8b0
0ee298  cmp r1,#0x0
0ee29a  jmpa cc_SGT,0x0ee3bc
0ee29e  LAB_0ee29e: jnb 0xfda0.0xd,0x0ee33e
0ee2a2  mov r1,0xf8ae
0ee2a6  add r1,#0x12
0ee2aa  sub r1,0xf926
0ee2ae  cmp r1,#0x0
0ee2b0  jmpr cc_SGT,0x0ee33e
0ee2b2  jb 0xfdd4.0x4,0x0ee2e4
0ee2b6  mov r1,0xf95c
0ee2ba  mov r2,0xf95a
0ee2be  cmp r1,#0x0
0ee2c0  jmpr cc_UGT,0x0ee2e4
0ee2c2  cmp r2,#0x2bf2
0ee2c6  jmpr cc_NC,0x0ee2e4
0ee2c8  mov r1,#0x0
0ee2ca  bmov 0xff10.0x1,0xffc0.0xc
0ee2ce  addc r1,#0x0
0ee2d0  cmp r1,#0x1
0ee2d2  jmpr cc_EQ,0x0ee33e
0ee2d4  mov r1,0xf8aa
0ee2d8  add r1,0xf890
0ee2dc  sub r1,0xf926
0ee2e0  cmp r1,#0x0
0ee2e2  jmpr cc_SGT,0x0ee33e
0ee2e4  LAB_0ee2e4: mov 0xf8b4,r3
0ee2e8  cmp r3,0xf8b6
0ee2ec  jmpr cc_ULE,0x0ee2f2
0ee2ee  mov 0xf8b6,r3
0ee2f2  LAB_0ee2f2: movb RL1,0xc28d
0ee2f6  cmp r3,0xf894
0ee2fa  jmpr cc_ULE,0x0ee322
0ee2fc  mov r2,0xf89a
0ee300  or r2,#0x2
0ee302  mov 0xf89a,r2
0ee306  movb RL2,#0x10
0ee30a  movb 0xf545,RL2
0ee30e  mov r2,0xf89e
0ee312  and r2,#0xfffd
0ee316  mov 0xf89e,r2
0ee31a  addb RL1,#0x7f
0ee31e  bset 0xfd9e.0x9
0ee320  jmpr cc_UC,0x0ee328
0ee322  LAB_0ee322: subb RL1,#0x1
0ee324  jmpr cc_NC,0x0ee328
0ee326  movb RL1,#0x0
0ee328  LAB_0ee328: movb 0xc28d,RL1
0ee32c  cmpb RL1,#0x80
0ee330  jmpr cc_C,0x0ee336
0ee332  bset 0xfdce.0x1
0ee334  jmpr cc_UC,0x0ee338
0ee336  LAB_0ee336: bclr 0xfdce.0x1
0ee338  LAB_0ee338: jmpr cc_UC,0x0ee33a
0ee33a  LAB_0ee33a: bclr 0xfda0.0xd
0ee33c  jmpr cc_UC,0x0ee33e
0ee33e  LAB_0ee33e: jb 0xfda0.0xe,0x0ee346
0ee342  jnb 0xffc0.0xd,0x0ee3bc
0ee346  LAB_0ee346: mov r1,0xf8ae
0ee34a  add r1,0xf88e
0ee34e  sub r1,0xf926
0ee352  cmp r1,#0x0
0ee354  jmpr cc_SGT,0x0ee3ba
0ee356  jb 0xfdd4.0x4,0x0ee3a4
0ee35a  mov r1,0xf95c
0ee35e  mov r2,0xf95a
0ee362  cmp r1,#0x0
0ee364  jmpr cc_UGT,0x0ee3a4
0ee366  cmp r2,#0x2bf2
0ee36a  jmpr cc_NC,0x0ee3a4
0ee36c  jb 0xfd9e.0x5,0x0ee37c
0ee370  mov r1,#0x0
0ee372  bmov 0xff10.0x1,0xffc0.0xc
0ee376  addc r1,#0x0
0ee378  cmp r1,#0x1
0ee37a  jmpr cc_EQ,0x0ee3ba
0ee37c  LAB_0ee37c: mov r1,0xf8aa
0ee380  sub r1,0xf926
0ee384  cmp r1,#0x0
0ee386  jmpr cc_SGE,0x0ee3ba
0ee388  mov r1,#0x0
0ee38a  bmov 0xff10.0x1,0xffc0.0xc
0ee38e  addc r1,#0x0
0ee390  cmp r1,#0x1
0ee392  jmpr cc_NE,0x0ee3a4
0ee394  mov r1,0xf926
0ee398  add r1,#0x4b
0ee39c  sub r1,0xf8a8
0ee3a0  cmp r1,#0x0
0ee3a2  jmpr cc_SGE,0x0ee3ba
0ee3a4  LAB_0ee3a4: mov r1,0xf850
0ee3a8  and r1,#0xffff
0ee3ac  cmp r1,#0xffff
0ee3b0  jmpr cc_NE,0x0ee3ba
0ee3b2  mov 0xf8b2,r3
0ee3b6  bset 0xfda0.0xf
0ee3b8  jmpr cc_UC,0x0ee3ba
0ee3ba  LAB_0ee3ba: jmpr cc_UC,0x0ee3bc
0ee3bc  LAB_0ee3bc: jnb 0xfda0.0xe,0x0ee42a
0ee3c0  jnb 0xfda0.0xf,0x0ee42a
0ee3c4  mov r1,0xf8b2
0ee3c8  mov 0xf8b8,r1
0ee3cc  cmp r1,0xf8ba
0ee3d0  jmpr cc_NC,0x0ee3d6
0ee3d2  mov 0xf8ba,r1
0ee3d6  LAB_0ee3d6: mov r1,0xf8b2
0ee3da  cmp r1,0xf892
0ee3de  jmpr cc_NC,0x0ee422
0ee3e0  mov r1,0xf896
0ee3e4  or r1,#0x2
0ee3e6  mov 0xf896,r1
0ee3ea  movb RL1,#0x10
0ee3ee  movb 0xf545,RL1
0ee3f2  mov r1,0xf89e
0ee3f6  and r1,#0xfffd
0ee3fa  mov 0xf89e,r1
0ee3fe  mov r1,0xf898
0ee402  or r1,#0x2
0ee404  mov 0xf898,r1
0ee408  movb RL1,#0x10
0ee40c  movb 0xf545,RL1
0ee410  mov r1,0xf89e
0ee414  and r1,#0xfffd
0ee418  mov 0xf89e,r1
0ee41c  subb 0xc28e,0xff1e
0ee420  bset 0xfd9e.0x9
0ee422  LAB_0ee422: bclr 0xfda0.0xe
0ee424  bclr 0xfda0.0xd
0ee426  bclr 0xfda0.0xf
0ee428  jmpr cc_UC,0x0ee42a
0ee42a  LAB_0ee42a: mov r1,0xf89a
0ee42e  or r1,0xf898
0ee432  or r1,0xf896
0ee436  mov 0xf89c,r1
0ee43a  movb RL1,0xf543
0ee43e  jmpr cc_NE,0x0ee482
0ee440  mov r1,0xf89c
0ee444  and r1,#0x2
0ee446  jmpr cc_NE,0x0ee46e
0ee448  movb RL2,0xf545
0ee44c  jmpr cc_EQ,0x0ee460
0ee44e  subb RL2,#0x1
0ee450  movb 0xf545,RL2
0ee454  mov r1,0xf89e
0ee458  or r1,#0x2
0ee45a  mov 0xf89e,r1
0ee45e  jmpr cc_UC,0x0ee46c
0ee460  LAB_0ee460: mov r1,0xf89e
0ee464  and r1,#0xfffd
0ee468  mov 0xf89e,r1
0ee46c  LAB_0ee46c: jmpr cc_UC,0x0ee482
0ee46e  LAB_0ee46e: movb RL2,#0x10
0ee472  movb 0xf545,RL2
0ee476  mov r1,0xf89e
0ee47a  and r1,#0xfffd
0ee47e  mov 0xf89e,r1
0ee482  LAB_0ee482: jmpr cc_UC,0x0ee48e
0ee484  LAB_0ee484: bclr 0xfda0.0xc
0ee486  bclr 0xfda0.0xd
0ee488  bclr 0xfda0.0xe
0ee48a  bclr 0xfda0.0xf
0ee48c  bset 0xfd9e.0x9
0ee48e  LAB_0ee48e: movb RL1,0xf543
0ee492  jmpr cc_NE,0x0ee49c
0ee494  movb RL1,#0x40
0ee498  movb 0xf543,RL1
0ee49c  LAB_0ee49c: pop 0xfe10
0ee49e  reti
*/
