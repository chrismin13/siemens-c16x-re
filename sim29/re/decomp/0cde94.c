// cat_diag_eval_sm @ 0cde94  (1060 bytes)

/* Called by lam_task_1f_ctrl_adapt (0c4a30): 5-state OBD catalyst efficiency monitor (P0420, DTC
   0x71 via 0ae4fc): measures downstream O2 oscillation over 0xF1DE2 cycles normalized by
   0x93672(MT)/0x93666(AT) vs threshold 0xF188F */

void cat_diag_eval_sm(void)

{
  ushort uVar1;
  short sVar2;
  byte bVar3;
  undefined1 uVar4;
  undefined1 uVar5;
  ushort uVar6;
  undefined2 uVar7;
  ushort uVar8;
  ushort uVar9;
  
  sVar2 = v_lam_bank_ptr;
  uVar9 = 0;
  uVar1 = v_obd_dc_mil_flags;
  if ((uVar1 & 1) != 0) {
    uVar1 = PSW;
    uVar8 = PSW;
    PSW = uVar8 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
    uVar1 = PSW;
    if ((uVar1 & 0x40) == 0) {
      *(undefined2 *)((uint3)(sVar2 + 0x170U & 0x3fff) + 0xf0000) = 0;
    }
    else {
      uVar1 = v_lam_sw_flags;
      if (((uVar1 & 0x200) != 0) && (uVar1 = v_lam_adapt_flags, (uVar1 & 0x40) == 0)) {
        *(ushort *)((uint3)(sVar2 + 0x170U & 0x3fff) + 0xf0000) =
             (ushort)*(byte *)((uint3)(sVar2 + 0x86U & 0x3fff) + 0xf0000) +
             (ushort)*(byte *)((uint3)(sVar2 + 0x88U & 0x3fff) + 0xf0000);
      }
    }
    uVar1 = v_lam_flags_a;
    if (((uVar1 & 8) == 0) && (uVar1 = v_mon_flags_fd5c, (uVar1 & 0x100) != 0)) {
      uVar1 = sVar2 + 0x152;
      switch(*(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0xf0000)) {
      case 0:
        bVar3 = v_rpm_u8;
        if (((bVar3 < DAT_0f1c74) && (uVar8 = v_lam_purge_flags, (uVar8 & 0x80) != 0)) &&
           (uVar8 = v_lam_purge_flags, (uVar8 & 0x20) == 0)) {
          *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0xf0000) = 1;
          *(undefined1 *)((uint3)(sVar2 + 0x151U & 0x3fff) + 0xf0000) = 1;
          uVar8 = v_lam_purge_flags;
          v_lam_purge_flags = uVar8 | 1;
          *(undefined2 *)((uint3)(sVar2 + 0x158U & 0x3fff) + 0xf0000) = 0;
        }
        break;
      case 1:
        uVar8 = v_lam_purge_flags;
        if ((((uVar8 & 0x80) == 0) || (uVar8 = v_lam_purge_flags, (uVar8 & 0x20) != 0)) ||
           (bVar3 = v_rpm_u8, DAT_0f1c74 < bVar3)) {
          *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0xf0000) = 0;
          *(undefined1 *)((uint3)(sVar2 + 0x151U & 0x3fff) + 0xf0000) = 0;
        }
        else {
          uVar8 = v_lam_sw_flags;
          if ((((uVar8 & 0x200) != 0) && (uVar8 = v_lam_adapt_flags, (uVar8 & 0x40) == 0)) &&
             (uVar8 = v_lam_purge_flags, (uVar8 & 0x40) != 0)) {
            *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0xf0000) = 2;
            *(undefined1 *)((uint3)(sVar2 + 0x151U & 0x3fff) + 0xf0000) = 2;
          }
        }
        break;
      case 2:
        if (*(ushort *)((uint3)(sVar2 + 0x15eU & 0x3fff) + 0xf0000) < c_cat_diag_cycles) {
          uVar8 = v_lam_purge_flags;
          if ((((uVar8 & 0x80) == 0) || (uVar8 = v_lam_purge_flags, (uVar8 & 0x20) != 0)) ||
             ((bVar3 = v_rpm_u8, DAT_0f1c74 < bVar3 ||
              (uVar8 = v_lam_purge_flags, (uVar8 & 0x40) == 0)))) {
            *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0xf0000) = 0;
            *(undefined1 *)((uint3)(sVar2 + 0x151U & 0x3fff) + 0xf0000) = 0;
            *(undefined2 *)((uint3)(sVar2 + 0x156U & 0x3fff) + 0xf0000) = 0;
            *(undefined2 *)((uint3)(sVar2 + 0x154U & 0x3fff) + 0xf0000) = 0;
            uVar8 = v_lam_purge_flags;
            v_lam_purge_flags = uVar8 & 0xfffd;
            uVar8 = v_lam_purge_flags;
            v_lam_purge_flags = uVar8 | 4;
          }
          else {
            uVar8 = v_lam_sw_flags;
            if ((uVar8 & 0x200) == 0) {
              *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0xf0000) = 3;
              *(undefined1 *)((uint3)(sVar2 + 0x151U & 0x3fff) + 0xf0000) = 3;
            }
          }
        }
        else {
          *(char *)((uint3)(sVar2 + 0x150U & 0x3fff) + 0xf0000) =
               (char)(*(ushort *)((uint3)(sVar2 + 0x162U & 0x3fff) + 0xf0000) >> 2);
          uVar5 = lib_add_sat_u8(*(undefined1 *)((uint3)(sVar2 + 0x164U & 0x3fff) + 0xf0000),1);
          *(undefined1 *)((uint3)(sVar2 + 0x164U & 0x3fff) + 0xf0000) = uVar5;
          if (c_cat_diag_score_max < *(byte *)((uint3)(sVar2 + 0x150U & 0x3fff) + 0xf0000)) {
            uVar9 = 0x72;
          }
          else {
            uVar9 = 0xb0;
          }
          *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0xf0000) = 4;
          *(undefined1 *)((uint3)(sVar2 + 0x151U & 0x3fff) + 0xf0000) = 0xff;
          uVar8 = v_lam_purge_flags;
          v_lam_purge_flags = uVar8 & 0xfffe;
          uVar8 = v_lam_purge_flags;
          v_lam_purge_flags = uVar8 & 0xfffd;
          uVar8 = v_lam_purge_flags;
          v_lam_purge_flags = uVar8 & 0xfffb;
        }
        break;
      case 3:
        uVar8 = v_lam_purge_flags;
        if (((((uVar8 & 0x80) == 0) || (uVar8 = v_lam_purge_flags, (uVar8 & 0x20) != 0)) ||
            (bVar3 = v_rpm_u8, DAT_0f1c74 < bVar3)) ||
           (uVar8 = v_lam_purge_flags, (uVar8 & 0x40) == 0)) {
          *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0xf0000) = 0;
          *(undefined1 *)((uint3)(sVar2 + 0x151U & 0x3fff) + 0xf0000) = 0;
          *(undefined2 *)((uint3)(sVar2 + 0x156U & 0x3fff) + 0xf0000) = 0;
          *(undefined2 *)((uint3)(sVar2 + 0x154U & 0x3fff) + 0xf0000) = 0;
          uVar8 = v_lam_purge_flags;
          v_lam_purge_flags = uVar8 & 0xfffd;
          uVar8 = v_lam_purge_flags;
          v_lam_purge_flags = uVar8 | 4;
        }
        else {
          uVar8 = v_lam_sw_flags;
          if ((uVar8 & 0x200) != 0) {
            if (*(short *)((uint3)(sVar2 + 0x170U & 0x3fff) + 0xf0000) == 0) {
              uVar8 = 0x3ff;
            }
            else {
              uVar8 = *(ushort *)((uint3)(sVar2 + 0x156U & 0x3fff) + 0xf0000);
              uVar8 = lib_div_u32_u16_rnd_sat
                                (uVar8 * 4,
                                 CARRY2(uVar8,uVar8) * '\x02' + CARRY2(uVar8 * 2,uVar8 * 2),
                                 *(undefined2 *)((uint3)(sVar2 + 0x170U & 0x3fff) + 0xf0000));
            }
            if (0x3ff < uVar8) {
              uVar8 = 0x3ff;
            }
            if (*(short *)((uint3)(sVar2 + 0x158U & 0x3fff) + 0xf0000) == 0) {
              *(ushort *)((uint3)(sVar2 + 0x158U & 0x3fff) + 0xf0000) = uVar8;
            }
            else {
              uVar6 = *(ushort *)((uint3)(sVar2 + 0x154U & 0x3fff) + 0xf0000);
              uVar7 = lib_div_u32_u16_rnd_sat
                                (uVar6 << 3,uVar6 >> 0xd,
                                 *(undefined2 *)((uint3)(sVar2 + 0x170U & 0x3fff) + 0xf0000));
              *(undefined2 *)((uint3)(sVar2 + 0x15aU & 0x3fff) + 0xf0000) = uVar7;
              if (0xfff < *(ushort *)((uint3)(sVar2 + 0x15aU & 0x3fff) + 0xf0000)) {
                *(undefined2 *)((uint3)(sVar2 + 0x15aU & 0x3fff) + 0xf0000) = 0xfff;
              }
              uVar6 = v_lam_purge_flags;
              if (((uVar6 & 2) == 0) &&
                 (((uVar6 = v_lam_purge_flags, (uVar6 & 4) == 0 || (uVar8 <= DAT_0f218a)) ||
                  ((DAT_0f2188 <= uVar8 ||
                   (uVar6 = lib_absdiff_u16(uVar8,*(undefined2 *)
                                                   ((uint3)(sVar2 + 0x158U & 0x3fff) + 0xf0000)),
                   DAT_0f2186 <= uVar6)))))) {
                uVar6 = v_lam_purge_flags;
                v_lam_purge_flags = uVar6 & 0xfff7;
                *(ushort *)((uint3)(sVar2 + 0x158U & 0x3fff) + 0xf0000) = uVar8;
              }
              else {
                uVar6 = v_lam_purge_flags;
                v_lam_purge_flags = uVar6 | 8;
                *(ushort *)((uint3)(sVar2 + 0x158U & 0x3fff) + 0xf0000) = uVar8;
                uVar8 = v_sys_cfg_flags;
                if ((uVar8 & 8) == 0) {
                  uVar4 = v_rpm_u8;
                  uVar5 = v_air_charge._1_1_;
                  uVar7 = lib_map2d_u16_x8y8(0x7672,uVar4,uVar5);
                }
                else {
                  uVar4 = v_rpm_u8;
                  uVar5 = v_air_charge._1_1_;
                  uVar7 = lib_map2d_u16_x8y8(0x7666,uVar4,uVar5);
                }
                uVar8 = *(ushort *)((uint3)(sVar2 + 0x15aU & 0x3fff) + 0xf0000);
                uVar7 = lib_div_u32_u16_rnd_sat(uVar8 << 6,uVar8 >> 10,uVar7);
                *(undefined2 *)((uint3)(sVar2 + 0x15cU & 0x3fff) + 0xf0000) = uVar7;
                if (0x1ff < *(ushort *)((uint3)(sVar2 + 0x15cU & 0x3fff) + 0xf0000)) {
                  *(undefined2 *)((uint3)(sVar2 + 0x15cU & 0x3fff) + 0xf0000) = 0x1ff;
                }
                uVar7 = lib_add_sat_u16(*(undefined2 *)((uint3)(sVar2 + 0x160U & 0x3fff) + 0xf0000),
                                        *(undefined2 *)((uint3)(sVar2 + 0x15cU & 0x3fff) + 0xf0000))
                ;
                *(undefined2 *)((uint3)(sVar2 + 0x160U & 0x3fff) + 0xf0000) = uVar7;
                if (*(ushort *)((uint3)(sVar2 + 0x15eU & 0x3fff) + 0xf0000) < 0x1ff) {
                  *(short *)((uint3)(sVar2 + 0x15eU & 0x3fff) + 0xf0000) =
                       *(short *)((uint3)(sVar2 + 0x15eU & 0x3fff) + 0xf0000) + 1;
                }
                uVar7 = lib_div_u32_u16_rnd_sat
                                  (*(undefined2 *)((uint3)(sVar2 + 0x160U & 0x3fff) + 0xf0000),0,
                                   *(undefined2 *)((uint3)(sVar2 + 0x15eU & 0x3fff) + 0xf0000));
                uVar8 = sVar2 + 0x162;
                *(undefined2 *)((uint3)(uVar8 & 0x3fff) + 0xf0000) = uVar7;
                if (0x1ff < *(ushort *)((uint3)(uVar8 & 0x3fff) + 0xf0000)) {
                  *(undefined2 *)((uint3)(uVar8 & 0x3fff) + 0xf0000) = 0x1ff;
                }
              }
            }
            *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0xf0000) = 2;
            *(undefined1 *)((uint3)(sVar2 + 0x151U & 0x3fff) + 0xf0000) = 2;
            *(undefined2 *)((uint3)(sVar2 + 0x156U & 0x3fff) + 0xf0000) = 0;
            *(undefined2 *)((uint3)(sVar2 + 0x154U & 0x3fff) + 0xf0000) = 0;
            uVar8 = v_lam_purge_flags;
            v_lam_purge_flags = uVar8 & 0xfffd;
            uVar8 = v_lam_purge_flags;
            v_lam_purge_flags = uVar8 | 4;
            *(undefined2 *)((uint3)(sVar2 + 0x166U & 0x3fff) + 0xf0000) =
                 *(undefined2 *)((uint3)(sVar2 + 0xb8U & 0x3fff) + 0xf0000);
          }
        }
        break;
      case 4:
        break;
      default:
        *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0xf0000) = 4;
      }
      switch(*(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0xf0000)) {
      case 0:
        *(undefined1 *)((uint3)(sVar2 + 0x151U & 0x3fff) + 0xf0000) = 0;
        break;
      case 1:
        uVar9 = uVar9 | 0x10;
        *(undefined2 *)((uint3)(sVar2 + 0x156U & 0x3fff) + 0xf0000) = 0;
        *(undefined2 *)((uint3)(sVar2 + 0x154U & 0x3fff) + 0xf0000) = 0;
        break;
      case 2:
      case 3:
        uVar9 = uVar9 | 0x10;
        uVar1 = sVar2 + 0xb8;
        uVar7 = lib_add_sat_u16(*(undefined2 *)((uint3)(sVar2 + 0x156U & 0x3fff) + 0xf0000),
                                *(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000) >> 1);
        *(undefined2 *)((uint3)(sVar2 + 0x156U & 0x3fff) + 0xf0000) = uVar7;
        if (*(short *)((uint3)(sVar2 + 0x158U & 0x3fff) + 0xf0000) != 0) {
          uVar8 = lib_absdiff_u16(*(undefined2 *)((uint3)(sVar2 + 0x158U & 0x3fff) + 0xf0000),
                                  *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0xf0000));
          if (*(ushort *)((uint3)(sVar2 + 0x158U & 0x3fff) + 0xf0000) <
              *(ushort *)((uint3)(sVar2 + 0x166U & 0x3fff) + 0xf0000)) {
            if (*(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000) <
                *(ushort *)((uint3)(sVar2 + 0x158U & 0x3fff) + 0xf0000)) {
              uVar1 = v_lam_purge_flags;
              v_lam_purge_flags = uVar1 | 2;
            }
          }
          else if (*(ushort *)((uint3)(sVar2 + 0x158U & 0x3fff) + 0xf0000) <
                   *(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000)) {
            uVar1 = v_lam_purge_flags;
            v_lam_purge_flags = uVar1 | 2;
          }
          uVar7 = lib_add_sat_u16(*(undefined2 *)((uint3)(sVar2 + 0x154U & 0x3fff) + 0xf0000),uVar8)
          ;
          *(undefined2 *)((uint3)(sVar2 + 0x154U & 0x3fff) + 0xf0000) = uVar7;
          if (DAT_0f2184 < uVar8) {
            uVar1 = v_lam_purge_flags;
            v_lam_purge_flags = uVar1 & 0xfffb;
          }
        }
        break;
      case 4:
        break;
      default:
        *(undefined2 *)((uint3)(sVar2 + 0x152U & 0x3fff) + 0xf0000) = 4;
      }
      uVar1 = v_lam_flags_a;
      if ((uVar1 & 8) == 0) {
        obd_fault_report_imm(0x71,uVar9,1);
        uVar7 = v_lam_purge_flags;
        uVar1 = PSW;
        uVar9 = v_lam_purge_flags;
        v_lam_purge_flags = uVar9 & 0xffef | ((uVar1 & 0x40) >> 6) << 4;
      }
    }
    uVar9 = v_mon_flags_fd5c;
    uVar1 = v_mon_flags_fd5c;
    v_mon_flags_fd5c = uVar1 & 0xfeff | ((uVar9 & 0x100) >> 8 ^ 1) << 8;
  }
  return;
}


/* ---- disassembly ----
0cde94  mov [-r0],r9
0cde96  mov [-r0],r8
0cde98  mov [-r0],r7
0cde9a  mov [-r0],r6
0cde9c  mov r9,0xd008
0cdea0  mov r7,#0x0
0cdea2  jb 0xfd36.0x0,0x0cdeaa
0cdea6  jmpa cc_UC,0x0ce2ae
0cdeaa  LAB_0cdeaa: mov r4,0x6786
0cdeae  mov r5,[r4]
0cdeb0  shr r5,#0x4
0cdeb2  and r5,#0x1
0cdeb4  cmp r5,#0x0
0cdeb6  bmovn 0xff10.0x6,0xff10.0x3
0cdeba  jnb 0xff10.0x6,0x0cdeda
0cdebe  jnb 0xfdb2.0x9,0x0cdee0
0cdec2  jb 0xfdb6.0x6,0x0cdee0
0cdec6  movb RL4,[r9+#0x86]
0cdeca  movbz r4,RL4
0cdecc  movb RL5,[r9+#0x88]
0cded0  movbz r5,RL5
0cded2  add r4,r5
0cded4  mov [r9+#0x170],r4
0cded8  jmpr cc_UC,0x0cdee0
0cdeda  LAB_0cdeda: mov r4,#0x0
0cdedc  mov [r9+#0x170],r4
0cdee0  LAB_0cdee0: jnb 0xfd4a.0x3,0x0cdee8
0cdee4  jmpa cc_UC,0x0ce2aa
0cdee8  LAB_0cdee8: jb 0xfd5c.0x8,0x0cdef0
0cdeec  jmpa cc_UC,0x0ce2aa
0cdef0  LAB_0cdef0: mov r6,r9
0cdef2  add r6,#0x152
0cdef6  mov r4,[r6]
0cdef8  cmp r4,#0x4
0cdefa  default: jmpa cc_UGT,0x0ce1ea
0cdefe  shl r4,#0x1
0cdf00  add r4,#0x767e
0cdf04  mov r4,[r4]
0cdf06  switchD: jmpi cc_UC,[r4]
0cdf08  caseD_0: movb RL4,0xe2c0
0cdf0c  cmpb RL4,0x1c74
0cdf10  jmpa cc_NC,0x0ce1ee
0cdf14  jb 0xfdb4.0x7,0x0cdf1c
0cdf18  jmpa cc_UC,0x0ce1ee
0cdf1c  LAB_0cdf1c: jnb 0xfdb4.0x5,0x0cdf24
0cdf20  jmpa cc_UC,0x0ce1ee
0cdf24  LAB_0cdf24: mov r4,#0x1
0cdf26  mov [r6],r4
0cdf28  movb RL4,#0x1
0cdf2a  movb [r9+#0x151],RL4
0cdf2e  bset 0xfdb4.0x0
0cdf30  mov r4,#0x0
0cdf32  mov [r9+#0x158],r4
0cdf36  jmpa cc_UC,0x0ce1ee
0cdf3a  caseD_1: jnb 0xfdb4.0x7,0x0cdf4c
0cdf3e  jb 0xfdb4.0x5,0x0cdf4c
0cdf42  movb RL4,0xe2c0
0cdf46  cmpb RL4,0x1c74
0cdf4a  jmpr cc_ULE,0x0cdf5a
0cdf4c  LAB_0cdf4c: mov r4,#0x0
0cdf4e  mov [r6],r4
0cdf50  movb RL4,#0x0
0cdf52  movb [r9+#0x151],RL4
0cdf56  jmpa cc_UC,0x0ce1ee
0cdf5a  LAB_0cdf5a: jb 0xfdb2.0x9,0x0cdf62
0cdf5e  jmpa cc_UC,0x0ce1ee
0cdf62  LAB_0cdf62: jnb 0xfdb6.0x6,0x0cdf6a
0cdf66  jmpa cc_UC,0x0ce1ee
0cdf6a  LAB_0cdf6a: jb 0xfdb4.0x6,0x0cdf72
0cdf6e  jmpa cc_UC,0x0ce1ee
0cdf72  LAB_0cdf72: mov r4,#0x2
0cdf74  mov [r6],r4
0cdf76  movb RL4,#0x2
0cdf78  movb [r9+#0x151],RL4
0cdf7c  jmpa cc_UC,0x0ce1ee
0cdf80  caseD_2: mov r4,[r9+#0x15e]
0cdf84  cmp r4,0x1de2
0cdf88  jmpr cc_C,0x0cdfda
0cdf8a  mov r4,[r9+#0x162]
0cdf8e  shr r4,#0x2
0cdf90  mov r5,r9
0cdf92  add r5,#0x150
0cdf96  movb [r5],RL4
0cdf98  mov r4,r9
0cdf9a  add r4,#0x164
0cdf9e  movb RL5,[r4]
0cdfa0  movbz r12,RL5
0cdfa2  mov r13,#0x1
0cdfa4  calls 0x09853e
0cdfa8  mov r5,r9
0cdfaa  add r5,#0x164
0cdfae  movb [r5],RL4
0cdfb0  movb RL4,[r9+#0x150]
0cdfb4  cmpb RL4,0x188f
0cdfb8  jmpr cc_ULE,0x0cdfc0
0cdfba  mov r7,#0x72
0cdfbe  jmpr cc_UC,0x0cdfc4
0cdfc0  LAB_0cdfc0: mov r7,#0xb0
0cdfc4  LAB_0cdfc4: mov r4,#0x4
0cdfc6  mov [r6],r4
0cdfc8  movb RL4,#0xff
0cdfcc  movb [r9+#0x151],RL4
0cdfd0  bclr 0xfdb4.0x0
0cdfd2  bclr 0xfdb4.0x1
0cdfd4  bclr 0xfdb4.0x2
0cdfd6  jmpa cc_UC,0x0ce1ee
0cdfda  LAB_0cdfda: jnb 0xfdb4.0x7,0x0cdff0
0cdfde  jb 0xfdb4.0x5,0x0cdff0
0cdfe2  movb RL4,0xe2c0
0cdfe6  cmpb RL4,0x1c74
0cdfea  jmpr cc_UGT,0x0cdff0
0cdfec  jb 0xfdb4.0x6,0x0ce00c
0cdff0  LAB_0cdff0: mov r4,#0x0
0cdff2  mov [r6],r4
0cdff4  movb RL4,#0x0
0cdff6  movb [r9+#0x151],RL4
0cdffa  mov r4,#0x0
0cdffc  mov [r9+#0x156],r4
0ce000  mov [r9+#0x154],r4
0ce004  bclr 0xfdb4.0x1
0ce006  bset 0xfdb4.0x2
0ce008  jmpa cc_UC,0x0ce1ee
0ce00c  LAB_0ce00c: jnb 0xfdb2.0x9,0x0ce014
0ce010  jmpa cc_UC,0x0ce1ee
0ce014  LAB_0ce014: mov r4,#0x3
0ce016  mov [r6],r4
0ce018  movb RL4,#0x3
0ce01a  movb [r9+#0x151],RL4
0ce01e  jmpa cc_UC,0x0ce1ee
0ce022  caseD_3: jnb 0xfdb4.0x7,0x0ce038
0ce026  jb 0xfdb4.0x5,0x0ce038
0ce02a  movb RL4,0xe2c0
0ce02e  cmpb RL4,0x1c74
0ce032  jmpr cc_UGT,0x0ce038
0ce034  jb 0xfdb4.0x6,0x0ce054
0ce038  LAB_0ce038: mov r4,#0x0
0ce03a  mov [r6],r4
0ce03c  movb RL4,#0x0
0ce03e  movb [r9+#0x151],RL4
0ce042  mov r4,#0x0
0ce044  mov [r9+#0x156],r4
0ce048  mov [r9+#0x154],r4
0ce04c  bclr 0xfdb4.0x1
0ce04e  bset 0xfdb4.0x2
0ce050  jmpa cc_UC,0x0ce1ee
0ce054  LAB_0ce054: jb 0xfdb2.0x9,0x0ce05c
0ce058  jmpa cc_UC,0x0ce1ee
0ce05c  LAB_0ce05c: mov r4,r9
0ce05e  add r4,#0x170
0ce062  mov r5,[r4]
0ce064  cmp r5,#0x0
0ce066  jmpr cc_ULE,0x0ce086
0ce068  mov r4,[r9+#0x156]
0ce06c  mov r5,#0x0
0ce06e  mov r12,r4
0ce070  mov r13,r5
0ce072  add r12,r12
0ce074  addc r13,r13
0ce076  add r12,r12
0ce078  addc r13,r13
0ce07a  mov r14,[r9+#0x170]
0ce07e  calls 0x09888e
0ce082  mov r8,r4
0ce084  jmpr cc_UC,0x0ce08a
0ce086  LAB_0ce086: mov r8,#0x3ff
0ce08a  LAB_0ce08a: cmp r8,#0x3ff
0ce08e  jmpr cc_ULE,0x0ce094
0ce090  mov r8,#0x3ff
0ce094  LAB_0ce094: mov r4,r9
0ce096  add r4,#0x158
0ce09a  mov r5,[r4]
0ce09c  cmp r5,#0x0
0ce09e  jmpa cc_EQ,0x0ce1c4
0ce0a2  mov r4,[r9+#0x154]
0ce0a6  mov r5,#0x0
0ce0a8  mov r12,r4
0ce0aa  mov r13,r5
0ce0ac  mov r4,r12
0ce0ae  shl r12,#0x3
0ce0b0  shl r13,#0x3
0ce0b2  shr r4,#0xd
0ce0b4  or r13,r4
0ce0b6  mov r14,[r9+#0x170]
0ce0ba  calls 0x09888e
0ce0be  mov r5,r9
0ce0c0  add r5,#0x15a
0ce0c4  mov [r5],r4
0ce0c6  mov r4,[r9+#0x15a]
0ce0ca  cmp r4,#0xfff
0ce0ce  jmpr cc_ULE,0x0ce0d8
0ce0d0  mov r4,#0xfff
0ce0d4  mov [r9+#0x15a],r4
0ce0d8  LAB_0ce0d8: jb 0xfdb4.0x1,0x0ce0fc
0ce0dc  jnb 0xfdb4.0x2,0x0ce1bc
0ce0e0  cmp r8,0x218a
0ce0e4  jmpr cc_ULE,0x0ce1bc
0ce0e6  cmp r8,0x2188
0ce0ea  jmpr cc_NC,0x0ce1bc
0ce0ec  mov r12,r8
0ce0ee  mov r13,[r9+#0x158]
0ce0f2  calls 0x099070
0ce0f6  cmp r4,0x2186
0ce0fa  jmpr cc_NC,0x0ce1bc
0ce0fc  LAB_0ce0fc: bset 0xfdb4.0x3
0ce0fe  mov [r9+#0x158],r8
0ce102  jnb 0xfdf4.0x3,0x0ce11a
0ce106  mov r12,#0x7666
0ce10a  movbz r13,0xe2c0
0ce10e  movbz r14,0xd047
0ce112  calls 0x097e3e
0ce116  mov r8,r4
0ce118  jmpr cc_UC,0x0ce12c
0ce11a  LAB_0ce11a: mov r12,#0x7672
0ce11e  movbz r13,0xe2c0
0ce122  movbz r14,0xd047
0ce126  calls 0x097e3e
0ce12a  mov r8,r4
0ce12c  LAB_0ce12c: mov r4,[r9+#0x15a]
0ce130  mov r5,#0x0
0ce132  mov r12,r4
0ce134  mov r13,r5
0ce136  mov r4,r12
0ce138  shl r12,#0x6
0ce13a  shl r13,#0x6
0ce13c  shr r4,#0xa
0ce13e  or r13,r4
0ce140  mov r14,r8
0ce142  calls 0x09888e
0ce146  mov r5,r9
0ce148  add r5,#0x15c
0ce14c  mov [r5],r4
0ce14e  mov r4,[r9+#0x15c]
0ce152  cmp r4,#0x1ff
0ce156  jmpr cc_ULE,0x0ce160
0ce158  mov r4,#0x1ff
0ce15c  mov [r9+#0x15c],r4
0ce160  LAB_0ce160: mov r4,r9
0ce162  add r4,#0x160
0ce166  mov r12,[r4]
0ce168  mov r13,[r9+#0x15c]
0ce16c  calls 0x09854e
0ce170  mov r5,r9
0ce172  add r5,#0x160
0ce176  mov [r5],r4
0ce178  mov r4,r9
0ce17a  add r4,#0x15e
0ce17e  mov r5,[r4]
0ce180  cmp r5,#0x1ff
0ce184  jmpr cc_NC,0x0ce192
0ce186  mov r4,r9
0ce188  add r4,#0x15e
0ce18c  mov r5,[r4]
0ce18e  add r5,#0x1
0ce190  mov [r4],r5
0ce192  LAB_0ce192: mov r4,[r9+#0x160]
0ce196  mov r5,#0x0
0ce198  mov r12,r4
0ce19a  mov r13,r5
0ce19c  mov r14,[r9+#0x15e]
0ce1a0  calls 0x09888e
0ce1a4  mov r1,r9
0ce1a6  add r1,#0x162
0ce1aa  mov [r1],r4
0ce1ac  mov r4,[r1]
0ce1ae  cmp r4,#0x1ff
0ce1b2  jmpr cc_ULE,0x0ce1c8
0ce1b4  mov r4,#0x1ff
0ce1b8  mov [r1],r4
0ce1ba  jmpr cc_UC,0x0ce1c8
0ce1bc  LAB_0ce1bc: bclr 0xfdb4.0x3
0ce1be  mov [r9+#0x158],r8
0ce1c2  jmpr cc_UC,0x0ce1c8
0ce1c4  LAB_0ce1c4: mov [r9+#0x158],r8
0ce1c8  LAB_0ce1c8: mov r4,#0x2
0ce1ca  mov [r6],r4
0ce1cc  movb RL4,#0x2
0ce1ce  movb [r9+#0x151],RL4
0ce1d2  mov r4,#0x0
0ce1d4  mov [r9+#0x156],r4
0ce1d8  mov [r9+#0x154],r4
0ce1dc  bclr 0xfdb4.0x1
0ce1de  bset 0xfdb4.0x2
0ce1e0  mov r4,[r9+#0xb8]
0ce1e4  mov [r9+#0x166],r4
0ce1e8  jmpr cc_UC,0x0ce1ee
0ce1ea  LAB_0ce1ea: mov r4,#0x4
0ce1ec  mov [r6],r4
0ce1ee  caseD_4: mov r4,[r6]
0ce1f0  cmp r4,#0x4
0ce1f2  default: jmpr cc_UGT,0x0ce290
0ce1f4  shl r4,#0x1
0ce1f6  add r4,#0x7688
0ce1fa  mov r4,[r4]
0ce1fc  switchD: jmpi cc_UC,[r4]
0ce1fe  caseD_0: movb RL4,#0x0
0ce200  movb [r9+#0x151],RL4
0ce204  jmpr cc_UC,0x0ce296
0ce206  caseD_1: or r7,#0x10
0ce20a  mov r4,#0x0
0ce20c  mov [r9+#0x156],r4
0ce210  mov [r9+#0x154],r4
0ce214  jmpr cc_UC,0x0ce296
0ce216  caseD_2: or r7,#0x10
0ce21a  mov r4,r9
0ce21c  add r4,#0x156
0ce220  mov r12,[r4]
0ce222  mov r6,r9
0ce224  add r6,#0xb8
0ce228  mov r13,[r6]
0ce22a  shr r13,#0x1
0ce22c  calls 0x09854e
0ce230  mov r5,r9
0ce232  add r5,#0x156
0ce236  mov [r5],r4
0ce238  mov r4,r9
0ce23a  add r4,#0x158
0ce23e  mov r5,[r4]
0ce240  cmp r5,#0x0
0ce242  jmpr cc_ULE,0x0ce296
0ce244  mov r12,[r9+#0x158]
0ce248  mov r13,[r6]
0ce24a  calls 0x099070
0ce24e  mov r8,r4
0ce250  mov r4,[r9+#0x166]
0ce254  mov r5,[r9+#0x158]
0ce258  cmp r4,r5
0ce25a  jmpr cc_ULE,0x0ce26a
0ce25c  mov r4,[r6]
0ce25e  mov r5,[r9+#0x158]
0ce262  cmp r4,r5
0ce264  jmpr cc_NC,0x0ce276
0ce266  bset 0xfdb4.0x1
0ce268  jmpr cc_UC,0x0ce276
0ce26a  LAB_0ce26a: mov r4,[r6]
0ce26c  mov r5,[r9+#0x158]
0ce270  cmp r4,r5
0ce272  jmpr cc_ULE,0x0ce276
0ce274  bset 0xfdb4.0x1
0ce276  LAB_0ce276: mov r6,r9
0ce278  add r6,#0x154
0ce27c  mov r12,[r6]
0ce27e  mov r13,r8
0ce280  calls 0x09854e
0ce284  mov [r6],r4
0ce286  cmp r8,0x2184
0ce28a  jmpr cc_ULE,0x0ce296
0ce28c  bclr 0xfdb4.0x2
0ce28e  jmpr cc_UC,0x0ce296
0ce290  LAB_0ce290: mov r4,#0x4
0ce292  mov [r9+#0x152],r4
0ce296  caseD_4: jb 0xfd4a.0x3,0x0ce2aa
0ce29a  mov r12,#0x71
0ce29e  mov r13,r7
0ce2a0  mov r14,#0x1
0ce2a2  calls 0x0ae4fc
0ce2a6  bmov 0xfdb4.0x4,0xff10.0x6
0ce2aa  LAB_0ce2aa: bxor 0xfd5c.0x8,0xfd1e.0x0
0ce2ae  LAB_0ce2ae: mov r6,[r0+]
0ce2b0  mov r7,[r0+]
0ce2b2  mov r8,[r0+]
0ce2b4  mov r9,[r0+]
0ce2b6  rets
*/
