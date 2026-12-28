// ign_cyl_angle_final @ 0dbc5e  (1170 bytes)

/* CORRECTS ign_cyl_angle_final comment in 12_0d6.tsv: this is the cranking/after-start path: it
   computes only while FD82.11 is set (or FDBE.1 start), not an rpm >= 3008 path. Adds the
   after-start ramp CC30 */

void ign_cyl_angle_final(void)

{
  bool bVar1;
  byte bVar2;
  undefined1 uVar3;
  char cVar4;
  char cVar5;
  ushort uVar6;
  ushort uVar7;
  ushort uVar8;
  ushort uVar9;
  
  if ((DAT_00fd82 & 0x1000) == 0) {
    if (((v_tq_ctrl_flags & 2) != 0) && ((DAT_00fd82 & 0x2000) != 0)) {
      if ((v_eng_flags & 2) == 0) {
        if ((DAT_00fd82 & 0x800) != 0) {
          v_ign_cyl_cap = v_ign_tq_angle;
          if (v_ign_tq_angle <= v_ign_angle_latest) {
            v_ign_cyl_cap = v_ign_angle_latest;
          }
          uVar6 = lib_map1d_u16_x8(0xa862,v_ect);
          if (v_segs_since_start < uVar6) {
            DAT_00cc31 = v_ign_start_ramp;
          }
          else {
            if (DAT_00cc2a < v_ign_start_ramp) {
              uVar3 = lib_map1d_u8_x8(0xa852,v_ect);
              DAT_00e76c = lib_sub_sat_u16(DAT_00e76c,uVar3);
            }
            else {
              uVar3 = lib_map1d_u8_x8(0xa85a,v_ect);
              DAT_00e76c = lib_add_sat_u16(DAT_00e76c,uVar3);
              DAT_00e76c = lib_min_u16(DAT_00e76c,0x3fc);
            }
            v_ign_start_ramp = (byte)(DAT_00e76c >> 2);
          }
          if (c_ign_fixed_angle_en == '\0') {
            cVar4 = lib_add_sat_s8((short)(char)c_ign_ofs_cyl1,(short)DAT_07009b._1_1_);
            cVar5 = lib_add_sat_s8((short)v_knk_retard_cyl_s,(short)cVar4);
            DAT_00cc27 = lib_add_u8_s8_sat_u8(v_ign_adv,(short)cVar5);
            bVar2 = v_ign_angle_latest;
            if (v_ign_angle_latest <= DAT_00cc27) {
              bVar2 = DAT_00cc27;
            }
            DAT_00cc2a = DAT_00cc27;
            if ((cVar4 == '\0') && (DAT_00cc2a = bVar2, v_ign_cyl_cap <= bVar2)) {
              DAT_00cc2a = v_ign_cyl_cap;
            }
            if (((DAT_00cc31 < DAT_00cc2a) &&
                (uVar6 = lib_map1d_u16_x8(0xa86a,v_ect), uVar6 <= v_segs_since_start)) ||
               ((v_ign_cyl_cap < v_ign_start_ramp &&
                ((DAT_00cc31 < v_ign_start_ramp &&
                 (uVar6 = lib_map1d_u16_x8(0xa862,v_ect), uVar6 < v_segs_since_start)))))) {
              DAT_00fd82 = DAT_00fd82 & 0xf7ff;
              v_ign_cyl1 = DAT_00cc2a;
            }
            else {
              v_ign_cyl1 = v_ign_start_ramp;
            }
            uVar6 = (ushort)v_ign_cyl1;
            DAT_00cd2e = ~v_ign_cyl1;
            cVar4 = lib_add_sat_s8((short)c_ign_ofs_cyl1._1_1_,(short)DAT_07009b._1_1_);
            cVar5 = lib_add_sat_s8((short)DAT_00cb7c,(short)cVar4);
            DAT_00cc28 = lib_add_u8_s8_sat_u8(v_ign_adv,(short)cVar5);
            bVar2 = v_ign_angle_latest;
            if (v_ign_angle_latest <= DAT_00cc28) {
              bVar2 = DAT_00cc28;
            }
            DAT_00cc2b = DAT_00cc28;
            if ((cVar4 == '\0') && (DAT_00cc2b = bVar2, v_ign_cyl_cap <= bVar2)) {
              DAT_00cc2b = v_ign_cyl_cap;
            }
            if (((DAT_00cc31 < DAT_00cc2b) &&
                (uVar7 = lib_map1d_u16_x8(0xa86a,v_ect), uVar7 <= v_segs_since_start)) ||
               ((v_ign_cyl_cap < v_ign_start_ramp &&
                ((DAT_00cc31 < v_ign_start_ramp &&
                 (uVar7 = lib_map1d_u16_x8(0xa862,v_ect), uVar7 < v_segs_since_start)))))) {
              DAT_00fd82 = DAT_00fd82 & 0xf7ff;
              v_ign_cyl3_idx1 = DAT_00cc2b;
            }
            else {
              v_ign_cyl3_idx1 = v_ign_start_ramp;
            }
            uVar7 = (ushort)v_ign_cyl3_idx1;
            DAT_00cd2f = ~v_ign_cyl3_idx1;
            cVar4 = lib_add_sat_s8((short)c_ign_ofs_cyl4,(short)DAT_07009b._1_1_);
            cVar5 = lib_add_sat_s8((short)DAT_00cb7d,(short)cVar4);
            DAT_00cc29 = lib_add_u8_s8_sat_u8(v_ign_adv,(short)cVar5);
            bVar2 = v_ign_angle_latest;
            if (v_ign_angle_latest <= DAT_00cc29) {
              bVar2 = DAT_00cc29;
            }
            DAT_00cc2c = DAT_00cc29;
            if ((cVar4 == '\0') && (DAT_00cc2c = bVar2, v_ign_cyl_cap <= bVar2)) {
              DAT_00cc2c = v_ign_cyl_cap;
            }
            if (((DAT_00cc31 < DAT_00cc2c) &&
                (uVar8 = lib_map1d_u16_x8(0xa86a,v_ect), uVar8 <= v_segs_since_start)) ||
               ((v_ign_cyl_cap < v_ign_start_ramp &&
                ((DAT_00cc31 < v_ign_start_ramp &&
                 (uVar8 = lib_map1d_u16_x8(0xa862,v_ect), uVar8 < v_segs_since_start)))))) {
              DAT_00fd82 = DAT_00fd82 & 0xf7ff;
              v_ign_cyl4_idx2 = DAT_00cc2c;
            }
            else {
              v_ign_cyl4_idx2 = v_ign_start_ramp;
            }
            uVar8 = (ushort)v_ign_cyl4_idx2;
            DAT_00cd30 = ~v_ign_cyl4_idx2;
            cVar4 = lib_add_sat_s8((short)c_ign_ofs_cyl2,(short)DAT_07009b._1_1_);
            cVar5 = lib_add_sat_s8((short)DAT_00cb7e,(short)cVar4);
            DAT_00cc2e = lib_add_u8_s8_sat_u8(v_ign_adv,(short)cVar5);
            bVar2 = v_ign_angle_latest;
            if (v_ign_angle_latest <= DAT_00cc2e) {
              bVar2 = DAT_00cc2e;
            }
            DAT_00cc2f = DAT_00cc2e;
            if ((cVar4 == '\0') && (DAT_00cc2f = bVar2, v_ign_cyl_cap <= bVar2)) {
              DAT_00cc2f = v_ign_cyl_cap;
            }
            if (((DAT_00cc31 < DAT_00cc2f) &&
                (uVar9 = lib_map1d_u16_x8(0xa86a,v_ect), uVar9 <= v_segs_since_start)) ||
               ((v_ign_cyl_cap < v_ign_start_ramp &&
                ((DAT_00cc31 < v_ign_start_ramp &&
                 (uVar9 = lib_map1d_u16_x8(0xa862,v_ect), uVar9 < v_segs_since_start)))))) {
              DAT_00fd82 = DAT_00fd82 & 0xf7ff;
              v_ign_cyl2_idx3 = DAT_00cc2f;
            }
            else {
              v_ign_cyl2_idx3 = v_ign_start_ramp;
            }
            DAT_00cd31 = ~v_ign_cyl2_idx3;
            v_ign_angle_avg = (byte)(uVar6 + uVar7 + uVar8 + (ushort)v_ign_cyl2_idx3 >> 2);
          }
          else {
            DAT_00cc2a = c_ign_angle_fixed;
            if (c_ign_angle_fixed < v_ign_start_ramp) {
              v_ign_cyl4_idx2 = v_ign_start_ramp;
              v_ign_cyl3_idx1 = v_ign_start_ramp;
              v_ign_cyl1 = v_ign_start_ramp;
              v_ign_cyl2_idx3 = v_ign_start_ramp;
              v_ign_angle_avg = v_ign_start_ramp;
              uVar6 = 0;
              do {
                (&DAT_00cd2e)[uVar6] = ~v_ign_start_ramp;
                bVar1 = (short)uVar6 < 3;
                uVar6 = uVar6 + 1;
              } while (bVar1);
            }
            else {
              v_ign_cyl4_idx2 = c_ign_angle_fixed;
              v_ign_cyl3_idx1 = c_ign_angle_fixed;
              v_ign_cyl1 = c_ign_angle_fixed;
              v_ign_cyl2_idx3 = c_ign_angle_fixed;
              DAT_00fd82 = DAT_00fd82 & 0xf7ff;
              v_ign_angle_avg = c_ign_angle_fixed;
              uVar6 = 0;
              do {
                (&DAT_00cd2e)[uVar6] = ~c_ign_angle_fixed;
                bVar1 = (short)uVar6 < 3;
                uVar6 = uVar6 + 1;
              } while (bVar1);
            }
          }
        }
      }
      else {
        v_ign_cyl4_idx2 = v_ign_start;
        v_ign_cyl3_idx1 = v_ign_start;
        v_ign_cyl1 = v_ign_start;
        v_ign_cyl2_idx3 = v_ign_start;
        DAT_00fd82 = DAT_00fd82 | 0x800;
        v_ign_angle_avg = v_ign_start;
        uVar6 = 0;
        do {
          (&DAT_00cd2e)[uVar6] = ~v_ign_start;
          bVar1 = (short)uVar6 < 3;
          uVar6 = uVar6 + 1;
        } while (bVar1);
      }
    }
  }
  else if ((bRam09190d & v_eng_flags) == 0) {
    DAT_00d0cd = 3;
    DAT_00d0ce = 0;
    diag_devctl_abort_e3();
  }
  else {
    v_ign_cyl4_idx2 = DAT_00cc1d;
    v_ign_cyl3_idx1 = DAT_00cc1d;
    v_ign_cyl1 = DAT_00cc1d;
    v_ign_cyl2_idx3 = DAT_00cc1d;
    v_ign_angle_avg = DAT_00cc1d;
    uVar6 = 0;
    do {
      (&DAT_00cd2e)[uVar6] = ~DAT_00cc1d;
      bVar1 = (short)uVar6 < 3;
      uVar6 = uVar6 + 1;
    } while (bVar1);
  }
  return;
}


/* ---- disassembly ----
0dbc5e  mov [-r0],r8
0dbc60  mov [-r0],r7
0dbc62  mov [-r0],r6
0dbc64  jnb 0xfd82.0xc,0x0dbc6c
0dbc68  jmpa cc_UC,0x0dc0a6
0dbc6c  LAB_0dbc6c: jb 0xfd6c.0x1,0x0dbc74
0dbc70  jmpa cc_UC,0x0dc0e8
0dbc74  LAB_0dbc74: jb 0xfd82.0xd,0x0dbc7c
0dbc78  jmpa cc_UC,0x0dc0e8
0dbc7c  LAB_0dbc7c: jnb 0xfdbe.0x1,0x0dbcae
0dbc80  movb RL1,0xc1be
0dbc84  movb 0xcc26,RL1
0dbc88  movb 0xcc25,RL1
0dbc8c  movb 0xcc24,RL1
0dbc90  movb 0xcc2d,RL1
0dbc94  bset 0xfd82.0xb
0dbc96  movb 0xcc1b,RL1
0dbc9a  mov r12,#0x0
0dbc9c  LAB_0dbc9c: movb RL6,0xc1be
0dbca0  cplb RL6
0dbca2  movb [r12+#0xcd2e],RL6
0dbca6  cmpi1 r12,#0x3
0dbca8  jmpr cc_SLT,0x0dbc9c
0dbcaa  jmpa cc_UC,0x0dc0e8
0dbcae  LAB_0dbcae: jb 0xfd82.0xb,0x0dbcb6
0dbcb2  jmpa cc_UC,0x0dc0e8
0dbcb6  LAB_0dbcb6: movb RL6,0xc927
0dbcba  cmpb RL6,0xc1b9
0dbcbe  jmpr cc_ULE,0x0dbcc6
0dbcc0  movb RL6,0xc927
0dbcc4  jmpr cc_UC,0x0dbcca
0dbcc6  LAB_0dbcc6: movb RL6,0xc1b9
0dbcca  LAB_0dbcca: movb 0xcc1e,RL6
0dbcce  mov r12,#0xa862
0dbcd2  movbz r13,0xcb55
0dbcd6  calls 0x0a35ae
0dbcda  cmp r4,0xe73a
0dbcde  jmpr cc_ULE,0x0dbcea
0dbce0  movb RL6,0xcc30
0dbce4  movb 0xcc31,RL6
0dbce8  jmpr cc_UC,0x0dbd44
0dbcea  LAB_0dbcea: movb RL6,0xcc2a
0dbcee  cmpb RL6,0xcc30
0dbcf2  jmpr cc_NC,0x0dbd10
0dbcf4  mov r12,#0xa852
0dbcf8  movbz r13,0xcb55
0dbcfc  calls 0x0a349a
0dbd00  movbz r13,RL4
0dbd02  mov r12,0xe76c
0dbd06  calls 0x0a4eb2
0dbd0a  mov 0xe76c,r4
0dbd0e  jmpr cc_UC,0x0dbd38
0dbd10  LAB_0dbd10: mov r12,#0xa85a
0dbd14  movbz r13,0xcb55
0dbd18  calls 0x0a349a
0dbd1c  movbz r13,RL4
0dbd1e  mov r12,0xe76c
0dbd22  calls 0x0a42e6
0dbd26  mov 0xe76c,r4
0dbd2a  mov r12,r4
0dbd2c  mov r13,#0x3fc
0dbd30  calls 0x0a4824
0dbd34  mov 0xe76c,r4
0dbd38  LAB_0dbd38: mov r8,0xe76c
0dbd3c  shr r8,#0x2
0dbd3e  mov r6,r8
0dbd40  movb 0xcc30,RL6
0dbd44  LAB_0dbd44: movb RL6,0x491
0dbd48  jmpa cc_NE,0x0dc046
0dbd4c  movbs r12,0x9d
0dbd50  movbs r13,0x9c
0dbd54  calls 0x0a4232
0dbd58  movb RL6,RL4
0dbd5a  movbs r12,0xcb7b
0dbd5e  movbs r13,RL6
0dbd60  calls 0x0a4232
0dbd64  movbs r13,RL4
0dbd66  movbz r12,0xc906
0dbd6a  calls 0x0a42b0
0dbd6e  movb 0xcc27,RL4
0dbd72  movb RL1,0xc1b9
0dbd76  cmpb RL1,0xcc27
0dbd7a  jmpr cc_ULE,0x0dbd82
0dbd7c  movb RL1,0xc1b9
0dbd80  jmpr cc_UC,0x0dbd86
0dbd82  LAB_0dbd82: movb RL1,0xcc27
0dbd86  LAB_0dbd86: movb RL7,RL1
0dbd88  cmpb RL6,#0x0
0dbd8a  jmpr cc_EQ,0x0dbd96
0dbd8c  movb RL6,0xcc27
0dbd90  movb 0xcc2a,RL6
0dbd94  jmpr cc_UC,0x0dbda6
0dbd96  LAB_0dbd96: cmpb RL7,0xcc1e
0dbd9a  jmpr cc_NC,0x0dbd9e
0dbd9c  jmpr cc_UC,0x0dbda2
0dbd9e  LAB_0dbd9e: movb RL7,0xcc1e
0dbda2  LAB_0dbda2: movb 0xcc2a,RL7
0dbda6  LAB_0dbda6: movb RL6,0xcc2a
0dbdaa  cmpb RL6,0xcc31
0dbdae  jmpr cc_ULE,0x0dbdc2
0dbdb0  mov r12,#0xa86a
0dbdb4  movbz r13,0xcb55
0dbdb8  calls 0x0a35ae
0dbdbc  cmp r4,0xe73a
0dbdc0  jmpr cc_ULE,0x0dbde4
0dbdc2  LAB_0dbdc2: movb RL6,0xcc30
0dbdc6  cmpb RL6,0xcc1e
0dbdca  jmpr cc_ULE,0x0dbdf0
0dbdcc  cmpb RL6,0xcc31
0dbdd0  jmpr cc_ULE,0x0dbdf0
0dbdd2  mov r12,#0xa862
0dbdd6  movbz r13,0xcb55
0dbdda  calls 0x0a35ae
0dbdde  cmp r4,0xe73a
0dbde2  jmpr cc_NC,0x0dbdf0
0dbde4  LAB_0dbde4: bclr 0xfd82.0xb
0dbde6  movb RL6,0xcc2a
0dbdea  movb 0xcc24,RL6
0dbdee  jmpr cc_UC,0x0dbdf8
0dbdf0  LAB_0dbdf0: movb RL6,0xcc30
0dbdf4  movb 0xcc24,RL6
0dbdf8  LAB_0dbdf8: movbz r8,0xcc24
0dbdfc  movb RL6,0xcc24
0dbe00  cplb RL6
0dbe02  movb 0xcd2e,RL6
0dbe06  movbs r12,0x9e
0dbe0a  movbs r13,0x9c
0dbe0e  calls 0x0a4232
0dbe12  movb RL6,RL4
0dbe14  movbs r12,0xcb7c
0dbe18  movbs r13,RL6
0dbe1a  calls 0x0a4232
0dbe1e  movbs r13,RL4
0dbe20  movbz r12,0xc906
0dbe24  calls 0x0a42b0
0dbe28  movb 0xcc28,RL4
0dbe2c  movb RL1,0xc1b9
0dbe30  cmpb RL1,0xcc28
0dbe34  jmpr cc_ULE,0x0dbe3c
0dbe36  movb RL1,0xc1b9
0dbe3a  jmpr cc_UC,0x0dbe40
0dbe3c  LAB_0dbe3c: movb RL1,0xcc28
0dbe40  LAB_0dbe40: movb RL7,RL1
0dbe42  cmpb RL6,#0x0
0dbe44  jmpr cc_EQ,0x0dbe50
0dbe46  movb RL6,0xcc28
0dbe4a  movb 0xcc2b,RL6
0dbe4e  jmpr cc_UC,0x0dbe60
0dbe50  LAB_0dbe50: cmpb RL7,0xcc1e
0dbe54  jmpr cc_NC,0x0dbe58
0dbe56  jmpr cc_UC,0x0dbe5c
0dbe58  LAB_0dbe58: movb RL7,0xcc1e
0dbe5c  LAB_0dbe5c: movb 0xcc2b,RL7
0dbe60  LAB_0dbe60: movb RL6,0xcc2b
0dbe64  cmpb RL6,0xcc31
0dbe68  jmpr cc_ULE,0x0dbe7c
0dbe6a  mov r12,#0xa86a
0dbe6e  movbz r13,0xcb55
0dbe72  calls 0x0a35ae
0dbe76  cmp r4,0xe73a
0dbe7a  jmpr cc_ULE,0x0dbe9e
0dbe7c  LAB_0dbe7c: movb RL6,0xcc30
0dbe80  cmpb RL6,0xcc1e
0dbe84  jmpr cc_ULE,0x0dbeaa
0dbe86  cmpb RL6,0xcc31
0dbe8a  jmpr cc_ULE,0x0dbeaa
0dbe8c  mov r12,#0xa862
0dbe90  movbz r13,0xcb55
0dbe94  calls 0x0a35ae
0dbe98  cmp r4,0xe73a
0dbe9c  jmpr cc_NC,0x0dbeaa
0dbe9e  LAB_0dbe9e: bclr 0xfd82.0xb
0dbea0  movb RL6,0xcc2b
0dbea4  movb 0xcc25,RL6
0dbea8  jmpr cc_UC,0x0dbeb2
0dbeaa  LAB_0dbeaa: movb RL6,0xcc30
0dbeae  movb 0xcc25,RL6
0dbeb2  LAB_0dbeb2: movbz r6,0xcc25
0dbeb6  add r8,r6
0dbeb8  movb RL6,0xcc25
0dbebc  cplb RL6
0dbebe  movb 0xcd2f,RL6
0dbec2  movbs r12,0x9f
0dbec6  movbs r13,0x9c
0dbeca  calls 0x0a4232
0dbece  movb RL6,RL4
0dbed0  movbs r12,0xcb7d
0dbed4  movbs r13,RL6
0dbed6  calls 0x0a4232
0dbeda  movbs r13,RL4
0dbedc  movbz r12,0xc906
0dbee0  calls 0x0a42b0
0dbee4  movb 0xcc29,RL4
0dbee8  movb RL1,0xc1b9
0dbeec  cmpb RL1,0xcc29
0dbef0  jmpr cc_ULE,0x0dbef8
0dbef2  movb RL1,0xc1b9
0dbef6  jmpr cc_UC,0x0dbefc
0dbef8  LAB_0dbef8: movb RL1,0xcc29
0dbefc  LAB_0dbefc: movb RL7,RL1
0dbefe  cmpb RL6,#0x0
0dbf00  jmpr cc_EQ,0x0dbf0c
0dbf02  movb RL6,0xcc29
0dbf06  movb 0xcc2c,RL6
0dbf0a  jmpr cc_UC,0x0dbf1c
0dbf0c  LAB_0dbf0c: cmpb RL7,0xcc1e
0dbf10  jmpr cc_NC,0x0dbf14
0dbf12  jmpr cc_UC,0x0dbf18
0dbf14  LAB_0dbf14: movb RL7,0xcc1e
0dbf18  LAB_0dbf18: movb 0xcc2c,RL7
0dbf1c  LAB_0dbf1c: movb RL6,0xcc2c
0dbf20  cmpb RL6,0xcc31
0dbf24  jmpr cc_ULE,0x0dbf38
0dbf26  mov r12,#0xa86a
0dbf2a  movbz r13,0xcb55
0dbf2e  calls 0x0a35ae
0dbf32  cmp r4,0xe73a
0dbf36  jmpr cc_ULE,0x0dbf5a
0dbf38  LAB_0dbf38: movb RL6,0xcc30
0dbf3c  cmpb RL6,0xcc1e
0dbf40  jmpr cc_ULE,0x0dbf66
0dbf42  cmpb RL6,0xcc31
0dbf46  jmpr cc_ULE,0x0dbf66
0dbf48  mov r12,#0xa862
0dbf4c  movbz r13,0xcb55
0dbf50  calls 0x0a35ae
0dbf54  cmp r4,0xe73a
0dbf58  jmpr cc_NC,0x0dbf66
0dbf5a  LAB_0dbf5a: bclr 0xfd82.0xb
0dbf5c  movb RL6,0xcc2c
0dbf60  movb 0xcc26,RL6
0dbf64  jmpr cc_UC,0x0dbf6e
0dbf66  LAB_0dbf66: movb RL6,0xcc30
0dbf6a  movb 0xcc26,RL6
0dbf6e  LAB_0dbf6e: movbz r6,0xcc26
0dbf72  add r8,r6
0dbf74  movb RL6,0xcc26
0dbf78  cplb RL6
0dbf7a  movb 0xcd30,RL6
0dbf7e  movbs r12,0xa0
0dbf82  movbs r13,0x9c
0dbf86  calls 0x0a4232
0dbf8a  movb RL6,RL4
0dbf8c  movbs r12,0xcb7e
0dbf90  movbs r13,RL6
0dbf92  calls 0x0a4232
0dbf96  movbs r13,RL4
0dbf98  movbz r12,0xc906
0dbf9c  calls 0x0a42b0
0dbfa0  movb 0xcc2e,RL4
0dbfa4  movb RL1,0xc1b9
0dbfa8  cmpb RL1,0xcc2e
0dbfac  jmpr cc_ULE,0x0dbfb4
0dbfae  movb RL1,0xc1b9
0dbfb2  jmpr cc_UC,0x0dbfb8
0dbfb4  LAB_0dbfb4: movb RL1,0xcc2e
0dbfb8  LAB_0dbfb8: movb RL7,RL1
0dbfba  cmpb RL6,#0x0
0dbfbc  jmpr cc_EQ,0x0dbfc8
0dbfbe  movb RL6,0xcc2e
0dbfc2  movb 0xcc2f,RL6
0dbfc6  jmpr cc_UC,0x0dbfd8
0dbfc8  LAB_0dbfc8: cmpb RL7,0xcc1e
0dbfcc  jmpr cc_NC,0x0dbfd0
0dbfce  jmpr cc_UC,0x0dbfd4
0dbfd0  LAB_0dbfd0: movb RL7,0xcc1e
0dbfd4  LAB_0dbfd4: movb 0xcc2f,RL7
0dbfd8  LAB_0dbfd8: movb RL6,0xcc2f
0dbfdc  cmpb RL6,0xcc31
0dbfe0  jmpr cc_ULE,0x0dbff4
0dbfe2  mov r12,#0xa86a
0dbfe6  movbz r13,0xcb55
0dbfea  calls 0x0a35ae
0dbfee  cmp r4,0xe73a
0dbff2  jmpr cc_ULE,0x0dc016
0dbff4  LAB_0dbff4: movb RL6,0xcc30
0dbff8  cmpb RL6,0xcc1e
0dbffc  jmpr cc_ULE,0x0dc022
0dbffe  cmpb RL6,0xcc31
0dc002  jmpr cc_ULE,0x0dc022
0dc004  mov r12,#0xa862
0dc008  movbz r13,0xcb55
0dc00c  calls 0x0a35ae
0dc010  cmp r4,0xe73a
0dc014  jmpr cc_NC,0x0dc022
0dc016  LAB_0dc016: bclr 0xfd82.0xb
0dc018  movb RL6,0xcc2f
0dc01c  movb 0xcc2d,RL6
0dc020  jmpr cc_UC,0x0dc02a
0dc022  LAB_0dc022: movb RL6,0xcc30
0dc026  movb 0xcc2d,RL6
0dc02a  LAB_0dc02a: movbz r6,0xcc2d
0dc02e  add r8,r6
0dc030  movb RL6,0xcc2d
0dc034  cplb RL6
0dc036  movb 0xcd31,RL6
0dc03a  shr r8,#0x2
0dc03c  mov r7,r8
0dc03e  movb 0xcc1b,RL7
0dc042  jmpa cc_UC,0x0dc0e8
0dc046  LAB_0dc046: movb RL6,0x1d2
0dc04a  movb 0xcc2a,RL6
0dc04e  cmpb RL6,0xcc30
0dc052  jmpr cc_C,0x0dc07c
0dc054  movb 0xcc26,RL6
0dc058  movb 0xcc25,RL6
0dc05c  movb 0xcc24,RL6
0dc060  movb 0xcc2d,RL6
0dc064  bclr 0xfd82.0xb
0dc066  movb 0xcc1b,RL6
0dc06a  mov r12,#0x0
0dc06c  LAB_0dc06c: movb RL6,0x1d2
0dc070  cplb RL6
0dc072  movb [r12+#0xcd2e],RL6
0dc076  cmpi1 r12,#0x3
0dc078  jmpr cc_SLT,0x0dc06c
0dc07a  jmpr cc_UC,0x0dc0e8
0dc07c  LAB_0dc07c: movb RL6,0xcc30
0dc080  movb 0xcc26,RL6
0dc084  movb 0xcc25,RL6
0dc088  movb 0xcc24,RL6
0dc08c  movb 0xcc2d,RL6
0dc090  movb 0xcc1b,RL6
0dc094  mov r12,#0x0
0dc096  LAB_0dc096: movb RL6,0xcc30
0dc09a  cplb RL6
0dc09c  movb [r12+#0xcd2e],RL6
0dc0a0  cmpi1 r12,#0x3
0dc0a2  jmpr cc_SLT,0x0dc096
0dc0a4  jmpr cc_UC,0x0dc0e8
0dc0a6  LAB_0dc0a6: movbz r8,0x990d
0dc0aa  and r8,0xfdbe
0dc0ae  jmpr cc_EQ,0x0dc0da
0dc0b0  movb RL6,0xcc1d
0dc0b4  movb 0xcc26,RL6
0dc0b8  movb 0xcc25,RL6
0dc0bc  movb 0xcc24,RL6
0dc0c0  movb 0xcc2d,RL6
0dc0c4  movb 0xcc1b,RL6
0dc0c8  mov r12,#0x0
0dc0ca  LAB_0dc0ca: movb RL6,0xcc1d
0dc0ce  cplb RL6
0dc0d0  movb [r12+#0xcd2e],RL6
0dc0d4  cmpi1 r12,#0x3
0dc0d6  jmpr cc_SLT,0x0dc0ca
0dc0d8  jmpr cc_UC,0x0dc0e8
0dc0da  LAB_0dc0da: movb RL6,#0x3
0dc0dc  movb 0xd0cd,RL6
0dc0e0  movb 0xd0ce,0xff1c
0dc0e4  calls 0x0ae094
0dc0e8  LAB_0dc0e8: mov r6,[r0+]
0dc0ea  mov r7,[r0+]
0dc0ec  mov r8,[r0+]
0dc0ee  rets
*/
