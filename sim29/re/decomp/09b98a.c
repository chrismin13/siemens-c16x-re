// misf_eval_rev @ 09b98a  (1528 bytes)

/* Per-rev (task 0x1B 0d279e): OBD-II Type A (400-seg/200-rev catalyst damage + per-cyl fuel-cut
   mask 0xE007) & Type B (2000-seg/1000-rev emissions) misfire evaluator -> fault bitmasks
   0xC886/0xC888/0xC88A & 0xFD0E.14/.15, 0xFD10.0..10 (S75 0c6b3a) */

void misf_eval_rev(void)

{
  byte bVar1;
  short sVar2;
  ushort uVar3;
  undefined2 uVar4;
  char cVar5;
  byte bVar6;
  byte bVar7;
  undefined1 uVar8;
  char cVar9;
  byte bVar10;
  undefined2 uVar11;
  ushort uVar12;
  ushort uVar13;
  ushort uVar14;
  ushort uVar15;
  
  uVar15 = v_obd_dc_mil_flags;
  if (((uVar15 & 1) != 0) && (c_misf_eval_dis == '\0')) {
    bVar10 = DAT_00e00c;
    if (DAT_0f1c13 <= bVar10) {
      if (DAT_0f223f != '\0') {
        bVar10 = v_misf_cut_cyl_mask;
        uVar15 = v_misf_cat_cyl_mask;
        v_misf_cat_cyl_mask = uVar15 & ~(ushort)bVar10;
        cVar5 = DAT_00e008;
        cVar9 = DAT_00e00d;
        DAT_00e00d = cVar9 - cVar5;
        if ((DAT_0f2240 != '\0') && (bVar10 = DAT_00e00d, bVar10 < DAT_0f1d2c)) {
          uVar15 = v_misf_cat_cyl_mask;
          v_misf_cat_cyl_mask = uVar15 & 0xdfff;
        }
        sVar2 = v_misf_cat_cyl_mask;
        if (sVar2 == 0) {
          uVar15 = v_thr_misf_flags;
          v_thr_misf_flags = uVar15 & 0xbfff;
          uVar15 = v_thr_misf_flags;
          v_thr_misf_flags = uVar15 & 0x7fff;
        }
      }
      v_misf_cut_cyl_mask = 0;
      DAT_00e008 = 0;
      DAT_00e00c = 0;
    }
    uVar15 = v_misf_flags_a;
    if ((uVar15 & 0x4000) != 0) {
      uVar15 = v_misf_flags_b;
      if ((uVar15 & 4) != 0) {
        uVar11 = v_misf_cat_tot_cnt;
        uVar8 = DAT_00e27b;
        uVar11 = lib_add_sat_u16(uVar11,uVar8);
        v_misf_cat_tot_cnt = uVar11;
        bVar10 = DAT_00e27b;
        bVar1 = v_misf_cyl_idx;
        uVar15 = (ushort)bVar1 * 2 + 0xc898;
        *(ushort *)((uint3)(uVar15 & 0x3fff) + 0xf0000) =
             *(short *)((uint3)(uVar15 & 0x3fff) + 0xf0000) + (ushort)bVar10;
        cVar5 = DAT_00e27c;
        if (cVar5 == '\0') {
          uVar11 = DAT_00c8a8;
          uVar8 = DAT_00e27b;
          uVar11 = lib_add_sat_u16(uVar11,uVar8);
          DAT_00c8a8 = uVar11;
        }
        else {
          uVar11 = DAT_00c8aa;
          uVar8 = DAT_00e27b;
          uVar11 = lib_add_sat_u16(uVar11,uVar8);
          DAT_00c8aa = uVar11;
        }
      }
      uVar15 = v_misf_cat_seg_cnt;
      if (uVar15 < 399) {
        v_misf_cat_seg_cnt = uVar15 + 1;
        uVar15 = v_misf_ubatt_flags;
        v_misf_ubatt_flags = uVar15 & 0xffef;
        uVar15 = v_misf_load_norm;
        if ((uVar15 < DAT_0f1b4a) && (uVar15 = v_rpm_u16, uVar15 < DAT_0f1d06)) {
          sVar2 = DAT_00c894;
          DAT_00c894 = sVar2 + 1;
        }
        bVar10 = v_misf_cyl_idx;
        if (c_misf_cat_cyl_burst <= (ushort)(&v_misf_cat_cyl_cnt)[bVar10]) {
          uVar4 = DAT_00c894;
          uVar11 = v_misf_cat_seg_cnt;
          bVar10 = lib_div_shl8_sat_u8(uVar4,uVar11);
          if (bVar10 < DAT_0f1db3) {
            bVar10 = v_misf_cyl_idx;
            uVar15 = v_misf_cat_cyl_mask;
            if ((1 << (ushort)bVar10 & uVar15) == 0) {
              uVar15 = v_misf_cat_cyl_mask;
              v_misf_cat_cyl_mask = uVar15 | 1 << (ushort)bVar10;
              cVar5 = DAT_00e00d;
              DAT_00e00d = cVar5 + '\x01';
            }
            uVar15 = v_thr_misf_flags;
            v_thr_misf_flags = uVar15 | 0x4000;
            uVar15 = v_thr_misf_flags;
            v_thr_misf_flags = uVar15 | 0x8000;
            uVar11 = v_misf_cat_tot_cnt;
            bVar10 = v_misf_cyl_idx;
            uVar11 = lib_sub_sat_u16(uVar11,(&v_misf_cat_cyl_cnt)[bVar10]);
            v_misf_cat_tot_cnt = uVar11;
            cVar5 = DAT_00e27c;
            if (cVar5 == '\0') {
              uVar11 = DAT_00c8a8;
              bVar10 = v_misf_cyl_idx;
              uVar11 = lib_sub_sat_u16(uVar11,(&v_misf_cat_cyl_cnt)[bVar10]);
              DAT_00c8a8 = uVar11;
            }
            else {
              uVar11 = DAT_00c8aa;
              bVar10 = v_misf_cyl_idx;
              uVar11 = lib_sub_sat_u16(uVar11,(&v_misf_cat_cyl_cnt)[bVar10]);
              DAT_00c8aa = uVar11;
            }
            bVar10 = v_misf_cyl_idx;
            (&v_misf_cat_cyl_cnt)[bVar10] = 0;
            if (DAT_0f2256 != '\0') {
              bVar10 = v_misf_cyl_idx;
              bVar10 = (byte)(1 << (ushort)bVar10);
              bVar1 = v_misf_cut_cyl_mask;
              if (((bVar10 & bVar1) == 0) && (bVar1 = DAT_00e008, bVar1 < c_misf_cut_max_cyl)) {
                bVar6 = v_misf_cut_cyl_mask;
                v_misf_cut_cyl_mask = bVar6 | bVar10;
                DAT_00e008 = bVar1 + 1;
                DAT_00e00c = 0;
              }
            }
          }
        }
      }
      else {
        v_misf_cat_cyl_mask = 0;
        DAT_00e00d = 0;
        uVar4 = DAT_00c894;
        uVar11 = v_misf_cat_seg_cnt;
        bVar10 = lib_div_shl8_sat_u8(uVar4,uVar11);
        if (bVar10 < DAT_0f1db4) {
          uVar15 = v_misf_ubatt_flags;
          v_misf_ubatt_flags = uVar15 & 0xfbff;
        }
        else {
          uVar15 = v_misf_ubatt_flags;
          v_misf_ubatt_flags = uVar15 | 0x400;
        }
        cVar5 = DAT_00e00a;
        if (cVar5 != -1) {
          DAT_00e00a = cVar5 + '\x01';
        }
        uVar15 = v_misf_cat_tot_cnt;
        if ((((uVar15 < c_misf_cat_tot_th) && (uVar15 = DAT_00c8a8, uVar15 < c_misf_cat_bank_th)) &&
            (uVar15 = DAT_00c8aa, uVar15 < c_misf_cat_bank_th)) &&
           ((DAT_0f223f == '\0' || (cVar5 = v_misf_cut_cyl_mask, cVar5 == '\0')))) {
          uVar15 = v_thr_misf_flags;
          v_thr_misf_flags = uVar15 & 0xbfff;
          uVar15 = v_thr_misf_flags;
          v_thr_misf_flags = uVar15 & 0x7fff;
        }
        else {
          uVar15 = v_thr_misf_flags;
          v_thr_misf_flags = uVar15 | 0x4000;
          if ((DAT_0f223f != '\0') && (bVar10 = v_misf_cut_cyl_mask, bVar10 != 0)) {
            uVar15 = v_misf_cat_cyl_mask;
            v_misf_cat_cyl_mask = uVar15 | bVar10;
            uVar15 = v_thr_misf_flags;
            v_thr_misf_flags = uVar15 | 0x8000;
            uVar8 = DAT_00e008;
            DAT_00e00d = uVar8;
          }
          cVar5 = DAT_00e006;
          if (cVar5 != -1) {
            DAT_00e006 = cVar5 + '\x01';
          }
          uVar15 = v_misf_ubatt_flags;
          if ((((uVar15 & 0x400) == 0) || (uVar15 = v_misf_flags_b, (uVar15 & 2) != 0)) &&
             (bVar10 = DAT_00e006, bVar10 < DAT_0f1d2e)) {
            DAT_00e006 = DAT_0f1d2e;
          }
          bVar10 = DAT_00e006;
          if (DAT_0f1d2e <= bVar10) {
            uVar15 = 0;
            uVar11 = v_misf_cat_tot_cnt;
            uVar12 = lib_mul_u16_u8_shr8(uVar11,DAT_0f1c0e);
            uVar14 = v_thr_misf_flags;
            v_thr_misf_flags = uVar14 | 0x8000;
            bVar10 = 0;
            do {
              uVar14 = (ushort)bVar10 * 2 + 0xc898;
              if (uVar12 < *(ushort *)((uint3)(uVar14 & 0x3fff) + 0xf0000)) {
                uVar13 = v_misf_cat_cyl_mask;
                v_misf_cat_cyl_mask = uVar13 | 1 << (ushort)bVar10;
                if (DAT_0f2257 != '\0') {
                  bVar1 = (byte)(1 << (ushort)bVar10);
                  bVar6 = v_misf_cut_cyl_mask;
                  if ((bVar1 & bVar6) == 0) {
                    cVar5 = DAT_00e00d;
                    DAT_00e00d = cVar5 + '\x01';
                    bVar6 = DAT_00e008;
                    if (bVar6 < c_misf_cut_max_cyl) {
                      bVar7 = v_misf_cut_cyl_mask;
                      v_misf_cut_cyl_mask = bVar7 | bVar1;
                      DAT_00e008 = bVar6 + 1;
                      DAT_00e00c = 0;
                    }
                  }
                  else if (DAT_0f223f == '\0') {
                    cVar5 = DAT_00e00d;
                    DAT_00e00d = cVar5 + '\x01';
                  }
                }
              }
              if (*(ushort *)((int3)&v_misf_cat_cyl_cnt + (uint3)(uVar15 << 1)) <
                  *(ushort *)((uint3)(uVar14 & 0x3fff) + 0xf0000)) {
                uVar15 = (ushort)bVar10;
              }
              bVar10 = bVar10 + 1;
            } while (bVar10 < 4);
            sVar2 = v_misf_cat_cyl_mask;
            if (sVar2 == 0) {
              if (DAT_0f2242 == '\0') {
                v_misf_cat_cyl_mask = 1 << uVar15;
                DAT_00e00d = 1;
              }
              else {
                uVar15 = v_misf_cat_cyl_mask;
                v_misf_cat_cyl_mask = uVar15 | 0x1000;
              }
            }
          }
        }
        uVar15 = v_misf_ubatt_flags;
        if ((((uVar15 & 0x400) == 0) || (bVar10 = DAT_00e006, DAT_0f1d2e <= bVar10)) ||
           (bVar10 = DAT_00e00a, DAT_0f1d2e <= bVar10)) {
          uVar15 = v_misf_ubatt_flags;
          v_misf_ubatt_flags = uVar15 | 0x20;
        }
        uVar15 = v_misf_ubatt_flags;
        v_misf_ubatt_flags = uVar15 | 0x10;
        v_misf_cat_seg_cnt = 0;
        bVar10 = 0;
        do {
          (&v_misf_cat_cyl_cnt)[bVar10] = 0;
          bVar10 = bVar10 + 1;
        } while (bVar10 < 4);
        DAT_00c8aa = 0;
        DAT_00c8a8 = 0;
        v_misf_cat_tot_cnt = 0;
        DAT_00c894 = 0;
      }
      bVar1 = v_inj_cut_mask;
      bVar10 = v_misf_cut_cyl_mask;
      if ((bVar10 & bVar1) == 0) {
        uVar15 = v_misf_ubatt_flags;
        v_misf_ubatt_flags = uVar15 & 0xfffe;
      }
      else {
        uVar15 = v_misf_ubatt_flags;
        v_misf_ubatt_flags = uVar15 | 1;
      }
      if ((DAT_0f2240 != '\0') && (bVar10 = DAT_00e00d, DAT_0f1d2c <= bVar10)) {
        uVar15 = v_misf_cat_cyl_mask;
        v_misf_cat_cyl_mask = uVar15 | 0x2000;
      }
    }
    uVar15 = v_misf_flags_a;
    if (((uVar15 & 0x8000) != 0) || (uVar15 = v_misf_flags_b, (uVar15 & 1) != 0)) {
      uVar15 = v_misf_flags_b;
      if ((uVar15 & 4) != 0) {
        sVar2 = v_misf_em_tot_cnt;
        v_misf_em_tot_cnt = sVar2 + 1;
        bVar10 = v_misf_cyl_idx;
        uVar15 = (ushort)bVar10 * 2 + 0xc8a0;
        *(short *)((uint3)(uVar15 & 0x3fff) + 0xf0000) =
             *(short *)((uint3)(uVar15 & 0x3fff) + 0xf0000) + 1;
        cVar5 = DAT_00e27c;
        if (cVar5 == '\0') {
          sVar2 = DAT_00c8ac;
          DAT_00c8ac = sVar2 + 1;
        }
        else {
          sVar2 = DAT_00c8ae;
          DAT_00c8ae = sVar2 + 1;
        }
      }
      uVar15 = v_misf_em_seg_cnt;
      if (uVar15 < 1999) {
        sVar2 = v_misf_em_seg_cnt;
        v_misf_em_seg_cnt = sVar2 + 1;
        uVar15 = v_misf_ubatt_flags;
        v_misf_ubatt_flags = uVar15 & 0xffbf;
        uVar15 = v_misf_ubatt_flags;
        v_misf_ubatt_flags = uVar15 & 0xfeff;
      }
      else {
        uVar15 = 0;
        uVar14 = v_misf_ubatt_flags;
        if ((uVar14 & 0x80) == 0) {
          v_misf_em1_cyl_mask = 0;
          uVar14 = v_sys_cfg_flags;
          uVar12 = c_misf_em1_at_th;
          if ((uVar14 & 8) == 0) {
            uVar12 = c_misf_em1_mt_th;
          }
          uVar14 = v_misf_em_tot_cnt;
          uVar13 = v_misf_em_tot_cnt;
          if (((uVar12 == uVar13 || uVar12 < uVar14) || (uVar14 = DAT_00c8ac, DAT_0f1c1a <= uVar14))
             || (uVar14 = DAT_00c8ae, DAT_0f1c1a <= uVar14)) {
            uVar11 = v_misf_em_tot_cnt;
            uVar13 = lib_mul_u16_u8_shr8(uVar11,DAT_0f1c0f);
            uVar14 = 0;
            uVar12 = v_misf_ubatt_flags;
            v_misf_ubatt_flags = uVar12 | 2;
            bVar10 = 0;
            do {
              uVar12 = (ushort)bVar10 * 2 + 0xc8a0;
              if (uVar13 < *(ushort *)((uint3)(uVar12 & 0x3fff) + 0xf0000)) {
                uVar3 = v_misf_em1_cyl_mask;
                v_misf_em1_cyl_mask = uVar3 | 1 << (ushort)bVar10;
                uVar15 = uVar15 + 1;
              }
              if (*(ushort *)((int3)&v_misf_em_cyl_cnt + (uint3)(uVar14 << 1)) <
                  *(ushort *)((uint3)(uVar12 & 0x3fff) + 0xf0000)) {
                uVar14 = (ushort)bVar10;
              }
              bVar10 = bVar10 + 1;
            } while (bVar10 < 4);
            sVar2 = v_misf_em1_cyl_mask;
            if (sVar2 == 0) {
              if (DAT_0f2243 == '\0') {
                v_misf_em1_cyl_mask = 1 << uVar14;
                uVar15 = 1;
              }
              else {
                uVar14 = v_misf_em1_cyl_mask;
                v_misf_em1_cyl_mask = uVar14 | 0x1000;
              }
            }
            if ((DAT_0f2241 != '\0') && (DAT_0f1d2d <= uVar15)) {
              uVar15 = v_misf_em1_cyl_mask;
              v_misf_em1_cyl_mask = uVar15 | 0x2000;
            }
          }
          else {
            uVar15 = v_misf_ubatt_flags;
            v_misf_ubatt_flags = uVar15 & 0xfffd;
          }
        }
        else {
          v_misf_em2_cyl_mask = 0;
          cVar5 = DAT_00e00b;
          if (cVar5 != -1) {
            DAT_00e00b = cVar5 + '\x01';
          }
          uVar14 = v_sys_cfg_flags;
          uVar12 = c_misf_em2_at_th;
          if ((uVar14 & 8) == 0) {
            uVar12 = c_misf_em2_mt_th;
          }
          uVar14 = v_misf_em_tot_cnt;
          uVar13 = v_misf_em_tot_cnt;
          if (((uVar12 == uVar13 || uVar12 < uVar14) || (uVar14 = DAT_00c8ac, DAT_0f1c20 <= uVar14))
             || (uVar14 = DAT_00c8ae, DAT_0f1c20 <= uVar14)) {
            cVar5 = DAT_00e009;
            if (cVar5 != -1) {
              DAT_00e009 = cVar5 + '\x01';
            }
            uVar14 = v_misf_ubatt_flags;
            v_misf_ubatt_flags = uVar14 | 8;
            bVar10 = DAT_00e009;
            if (bVar10 < DAT_0f1d2f) {
              uVar15 = v_misf_ubatt_flags;
              v_misf_ubatt_flags = uVar15 & 0xfffb;
            }
            else {
              uVar11 = v_misf_em_tot_cnt;
              uVar13 = lib_mul_u16_u8_shr8(uVar11,DAT_0f1c10);
              uVar14 = 0;
              uVar12 = v_misf_ubatt_flags;
              v_misf_ubatt_flags = uVar12 | 4;
              bVar10 = 0;
              do {
                uVar12 = (ushort)bVar10 * 2 + 0xc8a0;
                if (uVar13 < *(ushort *)((uint3)(uVar12 & 0x3fff) + 0xf0000)) {
                  uVar3 = v_misf_em2_cyl_mask;
                  v_misf_em2_cyl_mask = uVar3 | 1 << (ushort)bVar10;
                  uVar15 = uVar15 + 1;
                }
                if (*(ushort *)((int3)&v_misf_em_cyl_cnt + (uint3)(uVar14 << 1)) <
                    *(ushort *)((uint3)(uVar12 & 0x3fff) + 0xf0000)) {
                  uVar14 = (ushort)bVar10;
                }
                bVar10 = bVar10 + 1;
              } while (bVar10 < 4);
              sVar2 = v_misf_em2_cyl_mask;
              if (sVar2 == 0) {
                if (DAT_0f2243 == '\0') {
                  v_misf_em2_cyl_mask = 1 << uVar14;
                  uVar15 = 1;
                }
                else {
                  uVar14 = v_misf_em2_cyl_mask;
                  v_misf_em2_cyl_mask = uVar14 | 0x1000;
                }
              }
              if ((DAT_0f2241 != '\0') && (DAT_0f1d2d <= uVar15)) {
                uVar15 = v_misf_em2_cyl_mask;
                v_misf_em2_cyl_mask = uVar15 | 0x2000;
              }
            }
          }
          else {
            uVar15 = v_misf_ubatt_flags;
            v_misf_ubatt_flags = uVar15 & 0xfff7;
            uVar15 = v_misf_ubatt_flags;
            v_misf_ubatt_flags = uVar15 & 0xfffb;
          }
        }
        uVar15 = v_misf_ubatt_flags;
        if ((uVar15 & 0x80) == 0) {
          uVar15 = v_misf_ubatt_flags;
          v_misf_ubatt_flags = uVar15 | 0x80;
          uVar15 = v_misf_ubatt_flags;
          v_misf_ubatt_flags = uVar15 | 0x40;
        }
        else {
          uVar15 = v_misf_ubatt_flags;
          v_misf_ubatt_flags = uVar15 | 0x100;
          bVar10 = DAT_00e009;
          if ((DAT_0f1d2f <= bVar10) || (bVar10 = DAT_00e00b, DAT_0f1d2f <= bVar10)) {
            uVar15 = v_misf_ubatt_flags;
            v_misf_ubatt_flags = uVar15 | 0x200;
          }
        }
        v_misf_em_seg_cnt = 0;
        bVar10 = 0;
        do {
          (&v_misf_em_cyl_cnt)[bVar10] = 0;
          bVar10 = bVar10 + 1;
        } while (bVar10 < 4);
        DAT_00c8ae = 0;
        DAT_00c8ac = 0;
        v_misf_em_tot_cnt = 0;
      }
    }
  }
  return;
}


/* ---- disassembly ----
09b98a  mov [-r0],r9
09b98c  mov [-r0],r8
09b98e  mov [-r0],r7
09b990  mov [-r0],r6
09b992  jb 0xfd36.0x0,0x09b99a
09b996  jmpa cc_UC,0x09bf78
09b99a  LAB_09b99a: movb RL4,0x2293
09b99e  cmpb RL4,#0x0
09b9a0  jmpa cc_NE,0x09bf78
09b9a4  movb RL5,0xe00c
09b9a8  cmpb RL5,0x1c13
09b9ac  jmpr cc_C,0x09b9fa
09b9ae  movb RL3,0x223f
09b9b2  cmpb RL3,#0x0
09b9b4  jmpr cc_EQ,0x09b9ee
09b9b6  movbz r4,0xe007
09b9ba  cpl r4
09b9bc  and 0xc886,r4
09b9c0  movb RL4,0xe008
09b9c4  subb 0xe00d,RL4
09b9c8  movb RL2,0x2240
09b9cc  cmpb RL2,#0x0
09b9ce  jmpr cc_EQ,0x09b9e2
09b9d0  movb RL1,0xe00d
09b9d4  cmpb RL1,0x1d2c
09b9d8  jmpr cc_NC,0x09b9e2
09b9da  mov r4,#0xdfff
09b9de  and 0xc886,r4
09b9e2  LAB_09b9e2: mov r4,0xc886
09b9e6  cmp r4,#0x0
09b9e8  jmpr cc_NE,0x09b9ee
09b9ea  bclr 0xfd0e.0xe
09b9ec  bclr 0xfd0e.0xf
09b9ee  LAB_09b9ee: movb 0xe007,0xff1c
09b9f2  movb 0xe008,0xff1c
09b9f6  movb 0xe00c,0xff1c
09b9fa  LAB_09b9fa: jb 0xfd54.0xe,0x09ba02
09b9fe  jmpa cc_UC,0x09bd40
09ba02  LAB_09ba02: jnb 0xfd56.0x2,0x09ba56
09ba06  mov r12,0xc88c
09ba0a  movbz r13,0xe27b
09ba0e  calls 0x09854e
09ba12  mov 0xc88c,r4
09ba16  movbz r5,0xe27b
09ba1a  mov r2,#0xc898
09ba1e  movbz r3,0xe284
09ba22  shl r3,#0x1
09ba24  add r2,r3
09ba26  mov r3,[r2]
09ba28  add r3,r5
09ba2a  mov [r2],r3
09ba2c  movb RL4,0xe27c
09ba30  cmpb RL4,#0x0
09ba32  jmpr cc_NE,0x09ba46
09ba34  mov r12,0xc8a8
09ba38  movbz r13,0xe27b
09ba3c  calls 0x09854e
09ba40  mov 0xc8a8,r4
09ba44  jmpr cc_UC,0x09ba56
09ba46  LAB_09ba46: mov r12,0xc8aa
09ba4a  movbz r13,0xe27b
09ba4e  calls 0x09854e
09ba52  mov 0xc8aa,r4
09ba56  LAB_09ba56: mov r4,0xc890
09ba5a  cmp r4,#0x18f
09ba5e  jmpa cc_NC,0x09bb5e
09ba62  add r4,#0x1
09ba64  mov 0xc890,r4
09ba68  bclr 0xfd10.0x4
09ba6a  mov r5,0xd17e
09ba6e  cmp r5,0x1b4a
09ba72  jmpr cc_NC,0x09ba82
09ba74  mov r2,0xd198
09ba78  cmp r2,0x1d06
09ba7c  jmpr cc_NC,0x09ba82
09ba7e  sub 0xc894,0xff1e
09ba82  LAB_09ba82: movbz r4,0xe284
09ba86  shl r4,#0x1
09ba88  mov r5,[r4+#0xc898]
09ba8c  cmp r5,0x1c0c
09ba90  jmpa cc_C,0x09bd10
09ba94  mov r12,0xc894
09ba98  mov r13,0xc890
09ba9c  calls 0x098842
09baa0  movb RL6,RL4
09baa2  cmpb RL6,0x1db3
09baa6  jmpa cc_NC,0x09bd10
09baaa  movbz r4,0xe284
09baae  mov r1,#0x1
09bab0  shl r1,r4
09bab2  mov r4,r1
09bab4  and r4,0xc886
09bab8  cmp r4,#0x0
09baba  jmpr cc_NE,0x09bac4
09babc  or 0xc886,r1
09bac0  subb 0xe00d,0xff1e
09bac4  LAB_09bac4: bset 0xfd0e.0xe
09bac6  bset 0xfd0e.0xf
09bac8  mov r12,0xc88c
09bacc  movbz r4,0xe284
09bad0  shl r4,#0x1
09bad2  mov r13,[r4+#0xc898]
09bad6  calls 0x09909e
09bada  mov 0xc88c,r4
09bade  movb RL4,0xe27c
09bae2  cmpb RL4,#0x0
09bae4  jmpr cc_EQ,0x09bafe
09bae6  mov r12,0xc8aa
09baea  movbz r4,0xe284
09baee  shl r4,#0x1
09baf0  mov r13,[r4+#0xc898]
09baf4  calls 0x09909e
09baf8  mov 0xc8aa,r4
09bafc  jmpr cc_UC,0x09bb14
09bafe  LAB_09bafe: mov r12,0xc8a8
09bb02  movbz r4,0xe284
09bb06  shl r4,#0x1
09bb08  mov r13,[r4+#0xc898]
09bb0c  calls 0x09909e
09bb10  mov 0xc8a8,r4
09bb14  LAB_09bb14: mov r4,#0x0
09bb16  movbz r5,0xe284
09bb1a  shl r5,#0x1
09bb1c  mov [r5+#0xc898],r4
09bb20  movb RL4,0x2256
09bb24  cmpb RL4,#0x0
09bb26  jmpa cc_EQ,0x09bd10
09bb2a  movbz r4,0xe284
09bb2e  mov r5,#0x1
09bb30  shl r5,r4
09bb32  movb RL1,RL5
09bb34  movb RL4,RL1
09bb36  andb RL4,0xe007
09bb3a  cmpb RL4,#0x0
09bb3c  jmpa cc_NE,0x09bd10
09bb40  movb RL4,0xe008
09bb44  cmpb RL4,0x1c12
09bb48  jmpa cc_NC,0x09bd10
09bb4c  orb 0xe007,RL1
09bb50  addb RL4,#0x1
09bb52  movb 0xe008,RL4
09bb56  movb 0xe00c,0xff1c
09bb5a  jmpa cc_UC,0x09bd10
09bb5e  LAB_09bb5e: mov 0xc886,0xff1c
09bb62  movb 0xe00d,0xff1c
09bb66  mov r12,0xc894
09bb6a  mov r13,0xc890
09bb6e  calls 0x098842
09bb72  movb RL6,RL4
09bb74  cmpb RL6,0x1db4
09bb78  jmpr cc_C,0x09bb7e
09bb7a  bset 0xfd10.0xa
09bb7c  jmpr cc_UC,0x09bb80
09bb7e  LAB_09bb7e: bclr 0xfd10.0xa
09bb80  LAB_09bb80: movb RL4,0xe00a
09bb84  cmpb RL4,#0xff
09bb88  jmpr cc_NC,0x09bb90
09bb8a  addb RL4,#0x1
09bb8c  movb 0xe00a,RL4
09bb90  LAB_09bb90: mov r4,0xc88c
09bb94  cmp r4,0x1c18
09bb98  jmpr cc_NC,0x09bbc2
09bb9a  mov r5,0xc8a8
09bb9e  cmp r5,0x1c16
09bba2  jmpr cc_NC,0x09bbc2
09bba4  mov r2,0xc8aa
09bba8  cmp r2,0x1c16
09bbac  jmpr cc_NC,0x09bbc2
09bbae  movb RL4,0x223f
09bbb2  cmpb RL4,#0x0
09bbb4  jmpa cc_EQ,0x09bcca
09bbb8  movb RL5,0xe007
09bbbc  cmpb RL5,#0x0
09bbbe  jmpa cc_EQ,0x09bcca
09bbc2  LAB_09bbc2: bset 0xfd0e.0xe
09bbc4  movb RL4,0x223f
09bbc8  cmpb RL4,#0x0
09bbca  jmpr cc_EQ,0x09bbe4
09bbcc  movb RL5,0xe007
09bbd0  cmpb RL5,#0x0
09bbd2  jmpr cc_EQ,0x09bbe4
09bbd4  movbz r4,RL5
09bbd6  or 0xc886,r4
09bbda  bset 0xfd0e.0xf
09bbdc  movb RL4,0xe008
09bbe0  movb 0xe00d,RL4
09bbe4  LAB_09bbe4: movb RL4,0xe006
09bbe8  cmpb RL4,#0xff
09bbec  jmpr cc_NC,0x09bbf4
09bbee  addb RL4,#0x1
09bbf0  movb 0xe006,RL4
09bbf4  LAB_09bbf4: jnb 0xfd10.0xa,0x09bbfc
09bbf8  jnb 0xfd56.0x1,0x09bc0e
09bbfc  LAB_09bbfc: movb RL4,0xe006
09bc00  cmpb RL4,0x1d2e
09bc04  jmpr cc_NC,0x09bc0e
09bc06  movb RL5,0x1d2e
09bc0a  movb 0xe006,RL5
09bc0e  LAB_09bc0e: movb RL4,0xe006
09bc12  cmpb RL4,0x1d2e
09bc16  jmpr cc_C,0x09bcce
09bc18  mov r8,#0x0
09bc1a  mov r12,0xc88c
09bc1e  movbz r13,0x1c0e
09bc22  calls 0x098bee
09bc26  mov r7,r4
09bc28  bset 0xfd0e.0xf
09bc2a  movb RL6,#0x0
09bc2c  LAB_09bc2c: mov r1,#0xc898
09bc30  movbz r4,RL6
09bc32  shl r4,#0x1
09bc34  add r1,r4
09bc36  mov r4,[r1]
09bc38  cmp r4,r7
09bc3a  jmpr cc_ULE,0x09bc8a
09bc3c  movbz r4,RL6
09bc3e  mov r5,#0x1
09bc40  shl r5,r4
09bc42  or 0xc886,r5
09bc46  movb RL4,0x2257
09bc4a  cmpb RL4,#0x0
09bc4c  jmpr cc_EQ,0x09bc8a
09bc4e  movbz r4,RL6
09bc50  mov r5,#0x1
09bc52  shl r5,r4
09bc54  movb RL2,RL5
09bc56  movb RL4,RL2
09bc58  andb RL4,0xe007
09bc5c  cmpb RL4,#0x0
09bc5e  jmpr cc_NE,0x09bc7e
09bc60  subb 0xe00d,0xff1e
09bc64  movb RL4,0xe008
09bc68  cmpb RL4,0x1c12
09bc6c  jmpr cc_NC,0x09bc8a
09bc6e  orb 0xe007,RL2
09bc72  addb RL4,#0x1
09bc74  movb 0xe008,RL4
09bc78  movb 0xe00c,0xff1c
09bc7c  jmpr cc_UC,0x09bc8a
09bc7e  LAB_09bc7e: movb RL4,0x223f
09bc82  cmpb RL4,#0x0
09bc84  jmpr cc_NE,0x09bc8a
09bc86  subb 0xe00d,0xff1e
09bc8a  LAB_09bc8a: mov r4,[r1]
09bc8c  mov r5,r8
09bc8e  shl r5,#0x1
09bc90  mov r2,[r5+#0xc898]
09bc94  cmp r4,r2
09bc96  jmpr cc_ULE,0x09bc9a
09bc98  movbz r8,RL6
09bc9a  LAB_09bc9a: addb RL6,#0x1
09bc9c  cmpb RL6,#0x4
09bc9e  jmpr cc_C,0x09bc2c
09bca0  mov r4,0xc886
09bca4  cmp r4,#0x0
09bca6  jmpr cc_NE,0x09bcce
09bca8  movb RL4,0x2242
09bcac  cmpb RL4,#0x0
09bcae  jmpr cc_NE,0x09bcc0
09bcb0  mov r4,#0x1
09bcb2  shl r4,r8
09bcb4  mov 0xc886,r4
09bcb8  movb RL4,#0x1
09bcba  movb 0xe00d,RL4
09bcbe  jmpr cc_UC,0x09bcce
09bcc0  LAB_09bcc0: mov r4,#0x1000
09bcc4  or 0xc886,r4
09bcc8  jmpr cc_UC,0x09bcce
09bcca  LAB_09bcca: bclr 0xfd0e.0xe
09bccc  bclr 0xfd0e.0xf
09bcce  LAB_09bcce: jnb 0xfd10.0xa,0x09bce6
09bcd2  movb RL4,0xe006
09bcd6  cmpb RL4,0x1d2e
09bcda  jmpr cc_NC,0x09bce6
09bcdc  movb RL5,0xe00a
09bce0  cmpb RL5,0x1d2e
09bce4  jmpr cc_C,0x09bce8
09bce6  LAB_09bce6: bset 0xfd10.0x5
09bce8  LAB_09bce8: bset 0xfd10.0x4
09bcea  mov 0xc890,0xff1c
09bcee  movb RL6,#0x0
09bcf0  LAB_09bcf0: mov r4,#0x0
09bcf2  movbz r5,RL6
09bcf4  shl r5,#0x1
09bcf6  mov [r5+#0xc898],r4
09bcfa  addb RL6,#0x1
09bcfc  cmpb RL6,#0x4
09bcfe  jmpr cc_C,0x09bcf0
09bd00  mov 0xc8aa,0xff1c
09bd04  mov 0xc8a8,0xff1c
09bd08  mov 0xc88c,0xff1c
09bd0c  mov 0xc894,0xff1c
09bd10  LAB_09bd10: movb RL6,0xfdd2
09bd14  movbz r4,0xe007
09bd18  movbz r5,RL6
09bd1a  and r4,r5
09bd1c  cmp r4,#0x0
09bd1e  jmpr cc_EQ,0x09bd24
09bd20  bset 0xfd10.0x0
09bd22  jmpr cc_UC,0x09bd26
09bd24  LAB_09bd24: bclr 0xfd10.0x0
09bd26  LAB_09bd26: movb RL4,0x2240
09bd2a  cmpb RL4,#0x0
09bd2c  jmpr cc_EQ,0x09bd40
09bd2e  movb RL5,0xe00d
09bd32  cmpb RL5,0x1d2c
09bd36  jmpr cc_C,0x09bd40
09bd38  mov r4,#0x2000
09bd3c  or 0xc886,r4
09bd40  LAB_09bd40: jb 0xfd54.0xf,0x09bd4c
09bd44  jb 0xfd56.0x0,0x09bd4c
09bd48  jmpa cc_UC,0x09bf78
09bd4c  LAB_09bd4c: jnb 0xfd56.0x2,0x09bd78
09bd50  sub 0xc88e,0xff1e
09bd54  mov r4,#0xc8a0
09bd58  movbz r5,0xe284
09bd5c  shl r5,#0x1
09bd5e  add r4,r5
09bd60  mov r5,[r4]
09bd62  add r5,#0x1
09bd64  mov [r4],r5
09bd66  movb RL4,0xe27c
09bd6a  cmpb RL4,#0x0
09bd6c  jmpr cc_NE,0x09bd74
09bd6e  sub 0xc8ac,0xff1e
09bd72  jmpr cc_UC,0x09bd78
09bd74  LAB_09bd74: sub 0xc8ae,0xff1e
09bd78  LAB_09bd78: mov r4,0xc892
09bd7c  cmp r4,#0x7cf
09bd80  jmpa cc_C,0x09bf70
09bd84  mov r9,#0x0
09bd86  jb 0xfd10.0x7,0x09be46
09bd8a  mov 0xc888,0xff1c
09bd8e  jnb 0xfdf4.0x3,0x09bd98
09bd92  mov r8,0x1c1c
09bd96  jmpr cc_UC,0x09bd9c
09bd98  LAB_09bd98: mov r8,0x1c1e
09bd9c  LAB_09bd9c: cmp r8,0xc88e
09bda0  jmpr cc_ULE,0x09bdb6
09bda2  mov r4,0xc8ac
09bda6  cmp r4,0x1c1a
09bdaa  jmpr cc_NC,0x09bdb6
09bdac  mov r5,0xc8ae
09bdb0  cmp r5,0x1c1a
09bdb4  jmpr cc_C,0x09be40
09bdb6  LAB_09bdb6: mov r12,0xc88e
09bdba  movbz r13,0x1c0f
09bdbe  calls 0x098bee
09bdc2  mov r7,r4
09bdc4  mov r8,#0x0
09bdc6  bset 0xfd10.0x1
09bdc8  movb RL6,#0x0
09bdca  LAB_09bdca: mov r1,#0xc8a0
09bdce  movbz r4,RL6
09bdd0  shl r4,#0x1
09bdd2  add r1,r4
09bdd4  mov r4,[r1]
09bdd6  cmp r4,r7
09bdd8  jmpr cc_ULE,0x09bde6
09bdda  movbz r4,RL6
09bddc  mov r5,#0x1
09bdde  shl r5,r4
09bde0  or 0xc888,r5
09bde4  add r9,#0x1
09bde6  LAB_09bde6: mov r4,[r1]
09bde8  mov r5,r8
09bdea  shl r5,#0x1
09bdec  mov r2,[r5+#0xc8a0]
09bdf0  cmp r4,r2
09bdf2  jmpr cc_ULE,0x09bdf6
09bdf4  movbz r8,RL6
09bdf6  LAB_09bdf6: addb RL6,#0x1
09bdf8  cmpb RL6,#0x4
09bdfa  jmpr cc_C,0x09bdca
09bdfc  mov r4,0xc888
09be00  cmp r4,#0x0
09be02  jmpr cc_NE,0x09be20
09be04  movb RL4,0x2243
09be08  cmpb RL4,#0x0
09be0a  jmpr cc_NE,0x09be18
09be0c  mov r4,#0x1
09be0e  shl r4,r8
09be10  mov 0xc888,r4
09be14  mov r9,#0x1
09be16  jmpr cc_UC,0x09be20
09be18  LAB_09be18: mov r4,#0x1000
09be1c  or 0xc888,r4
09be20  LAB_09be20: movb RL4,0x2241
09be24  cmpb RL4,#0x0
09be26  jmpa cc_EQ,0x09bf2a
09be2a  movbz r4,0x1d2d
09be2e  cmp r9,r4
09be30  jmpa cc_C,0x09bf2a
09be34  mov r4,#0x2000
09be38  or 0xc888,r4
09be3c  jmpa cc_UC,0x09bf2a
09be40  LAB_09be40: bclr 0xfd10.0x1
09be42  jmpa cc_UC,0x09bf2a
09be46  LAB_09be46: mov 0xc88a,0xff1c
09be4a  movb RL4,0xe00b
09be4e  cmpb RL4,#0xff
09be52  jmpr cc_NC,0x09be5a
09be54  addb RL4,#0x1
09be56  movb 0xe00b,RL4
09be5a  LAB_09be5a: jnb 0xfdf4.0x3,0x09be64
09be5e  mov r8,0x1c22
09be62  jmpr cc_UC,0x09be68
09be64  LAB_09be64: mov r8,0x1c24
09be68  LAB_09be68: cmp r8,0xc88e
09be6c  jmpr cc_ULE,0x09be82
09be6e  mov r4,0xc8ac
09be72  cmp r4,0x1c20
09be76  jmpr cc_NC,0x09be82
09be78  mov r5,0xc8ae
09be7c  cmp r5,0x1c20
09be80  jmpr cc_C,0x09bf26
09be82  LAB_09be82: movb RL4,0xe009
09be86  cmpb RL4,#0xff
09be8a  jmpr cc_NC,0x09be92
09be8c  addb RL4,#0x1
09be8e  movb 0xe009,RL4
09be92  LAB_09be92: bset 0xfd10.0x3
09be94  movb RL4,0xe009
09be98  cmpb RL4,0x1d2f
09be9c  jmpr cc_C,0x09bf22
09be9e  mov r12,0xc88e
09bea2  movbz r13,0x1c10
09bea6  calls 0x098bee
09beaa  mov r7,r4
09beac  mov r8,#0x0
09beae  bset 0xfd10.0x2
09beb0  movb RL6,#0x0
09beb2  LAB_09beb2: mov r1,#0xc8a0
09beb6  movbz r4,RL6
09beb8  shl r4,#0x1
09beba  add r1,r4
09bebc  mov r4,[r1]
09bebe  cmp r4,r7
09bec0  jmpr cc_ULE,0x09bece
09bec2  movbz r4,RL6
09bec4  mov r5,#0x1
09bec6  shl r5,r4
09bec8  or 0xc88a,r5
09becc  add r9,#0x1
09bece  LAB_09bece: mov r4,[r1]
09bed0  mov r5,r8
09bed2  shl r5,#0x1
09bed4  mov r2,[r5+#0xc8a0]
09bed8  cmp r4,r2
09beda  jmpr cc_ULE,0x09bede
09bedc  movbz r8,RL6
09bede  LAB_09bede: addb RL6,#0x1
09bee0  cmpb RL6,#0x4
09bee2  jmpr cc_C,0x09beb2
09bee4  mov r4,0xc88a
09bee8  cmp r4,#0x0
09beea  jmpr cc_NE,0x09bf08
09beec  movb RL4,0x2243
09bef0  cmpb RL4,#0x0
09bef2  jmpr cc_NE,0x09bf00
09bef4  mov r4,#0x1
09bef6  shl r4,r8
09bef8  mov 0xc88a,r4
09befc  mov r9,#0x1
09befe  jmpr cc_UC,0x09bf08
09bf00  LAB_09bf00: mov r4,#0x1000
09bf04  or 0xc88a,r4
09bf08  LAB_09bf08: movb RL4,0x2241
09bf0c  cmpb RL4,#0x0
09bf0e  jmpr cc_EQ,0x09bf2a
09bf10  movbz r4,0x1d2d
09bf14  cmp r9,r4
09bf16  jmpr cc_C,0x09bf2a
09bf18  mov r4,#0x2000
09bf1c  or 0xc88a,r4
09bf20  jmpr cc_UC,0x09bf2a
09bf22  LAB_09bf22: bclr 0xfd10.0x2
09bf24  jmpr cc_UC,0x09bf2a
09bf26  LAB_09bf26: bclr 0xfd10.0x3
09bf28  bclr 0xfd10.0x2
09bf2a  LAB_09bf2a: jb 0xfd10.0x7,0x09bf34
09bf2e  bset 0xfd10.0x7
09bf30  bset 0xfd10.0x6
09bf32  jmpr cc_UC,0x09bf4c
09bf34  LAB_09bf34: bset 0xfd10.0x8
09bf36  movb RL4,0xe009
09bf3a  cmpb RL4,0x1d2f
09bf3e  jmpr cc_NC,0x09bf4a
09bf40  movb RL5,0xe00b
09bf44  cmpb RL5,0x1d2f
09bf48  jmpr cc_C,0x09bf4c
09bf4a  LAB_09bf4a: bset 0xfd10.0x9
09bf4c  LAB_09bf4c: mov 0xc892,0xff1c
09bf50  movb RL6,#0x0
09bf52  LAB_09bf52: mov r4,#0x0
09bf54  movbz r5,RL6
09bf56  shl r5,#0x1
09bf58  mov [r5+#0xc8a0],r4
09bf5c  addb RL6,#0x1
09bf5e  cmpb RL6,#0x4
09bf60  jmpr cc_C,0x09bf52
09bf62  mov 0xc8ae,0xff1c
09bf66  mov 0xc8ac,0xff1c
09bf6a  mov 0xc88e,0xff1c
09bf6e  jmpr cc_UC,0x09bf78
09bf70  LAB_09bf70: sub 0xc892,0xff1e
09bf74  bclr 0xfd10.0x6
09bf76  bclr 0xfd10.0x8
09bf78  LAB_09bf78: mov r6,[r0+]
09bf7a  mov r7,[r0+]
09bf7c  mov r8,[r0+]
09bf7e  mov r9,[r0+]
09bf80  rets
*/
