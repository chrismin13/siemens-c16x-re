// cam_ex_park_unstick @ 0bcb84  (446 bytes)

/* 10ms exhaust-only lock-pin / park-release unstick state machine (enabled by 0xF2235=1, tol
   0xF187E=26 Focus / 11 Caterham) */

void cam_ex_park_unstick(void)

{
  short sVar1;
  undefined1 uVar2;
  short sVar3;
  short sVar4;
  char cVar5;
  byte bVar6;
  byte bVar7;
  byte bVar8;
  undefined2 uVar9;
  ushort uVar10;
  ushort uVar11;
  
  uVar2 = v_cam_ex_angle_act;
  bVar6 = lib_sub_sat_u8(c_cam_ex_park,uVar2);
  sVar1 = DAT_0f184d - 0xa0;
  if (((c_cam_ex_unstick_en != '\0') && (sVar3 = DAT_00ccc8, sVar3 == 1)) &&
     (bVar6 <= c_cam_ex_unstick_tol)) {
    sVar3 = DAT_00cccc;
    sVar4 = DAT_00cccc;
    if (sVar1 != sVar4 && sVar1 - sVar4 < 0 == SBORROW2(sVar1,sVar3)) {
      uVar10 = v_cam_flags_c;
      if ((uVar10 & 0x80) == 0) {
        uVar10 = v_cam_flags_c;
        v_cam_flags_c = uVar10 | 0x80;
        DAT_00f3ef = '\0';
        uVar10 = v_cam_flags_b;
        v_cam_flags_b = uVar10 & 0xdfff;
        uVar10 = v_cam_flags_c;
        v_cam_flags_c = uVar10 & 0xffef;
        DAT_00e1ae = 0;
        uVar10 = v_cam_flags_b;
        v_cam_flags_b = uVar10 & 0xefff;
        uVar10 = v_cam_flags_c;
        v_cam_flags_c = uVar10 & 0xffbf;
        uVar10 = v_cam_flags_c;
        v_cam_flags_c = uVar10 & 0xffdf;
      }
      if (DAT_00f3ef == '\0') {
        uVar2 = v_rpm_u8;
        lib_axis_set_a_u8(0x1328,0x3d,uVar2);
        bVar7 = lib_split1d_u8((short)&c_lam_trim_lean_lim,0x3f);
        bVar6 = DAT_00e2d4;
        bVar8 = DAT_00e2d4;
        if (bVar7 == bVar8 || bVar7 < bVar6) {
          bVar8 = lib_split1d_u8((short)&DAT_0f1b02,0x3f);
          bVar6 = DAT_00e2d4;
          if (bVar6 <= bVar8) {
            DAT_00f3ef = '\x01';
            cam_ex_unstick_reset_a();
            goto LAB_0bcc76;
          }
        }
        DAT_00f3ef = '\x02';
        cam_ex_unstick_reset_b();
      }
      else if (DAT_00f3ef == '\x01') {
        uVar10 = v_cam_flags_c;
        if ((uVar10 & 0x20) == 0) {
          DAT_00f3ef = '\0';
          uVar10 = v_cam_flags_b;
          v_cam_flags_b = uVar10 & 0xdfff;
        }
        else {
          uVar10 = v_cam_flags_c;
          if ((uVar10 & 0x10) != 0) {
            DAT_00f3ef = '\x02';
            cam_ex_unstick_reset_b();
          }
        }
      }
      else if (DAT_00f3ef == '\x02') {
        uVar10 = v_cam_flags_c;
        if ((uVar10 & 0x20) == 0) {
          DAT_00f3ef = '\0';
          uVar10 = v_cam_flags_b;
          v_cam_flags_b = uVar10 & 0xdfff;
        }
        else {
          uVar10 = v_cam_flags_b;
          if ((uVar10 & 0x1000) != 0) {
            DAT_00f3ef = '\x01';
            cam_ex_unstick_reset_a();
          }
        }
      }
      else {
        DAT_00f3ef = '\0';
      }
LAB_0bcc76:
      if (DAT_00f3ef == '\x01') {
        cVar5 = DAT_00e1ae;
        if (cVar5 != -1) {
          DAT_00e1ae = cVar5 + '\x01';
        }
        bVar6 = DAT_00e1ae;
        if (DAT_0f191e < bVar6) {
          uVar10 = v_cam_flags_b;
          v_cam_flags_b = uVar10 & 0xdfff;
          uVar10 = v_cam_flags_c;
          v_cam_flags_c = uVar10 | 0x10;
        }
        else {
          uVar10 = v_cam_flags_b;
          v_cam_flags_b = uVar10 | 0x2000;
        }
        uVar10 = v_cam_flags_c;
        if (((uVar10 & 0x100) == 0) && (uVar10 = v_cam_flags_a, (uVar10 & 0x100) != 0)) {
          DAT_00e1ae = 1;
        }
      }
      else if (DAT_00f3ef == '\x02') {
        uVar10 = v_cam_tick_10ms;
        uVar11 = DAT_00cb7c;
        if (uVar10 < uVar11) {
          sVar1 = DAT_00cb7c;
          uVar9 = v_cam_tick_10ms;
          uVar9 = lib_add_sat_u16(-1 - sVar1,uVar9);
          uVar10 = lib_add_sat_u16(1,uVar9);
        }
        else {
          sVar1 = DAT_00cb7c;
          uVar10 = uVar10 - sVar1;
        }
        uVar11 = v_cam_flags_c;
        if ((uVar11 & 0x40) == 0) {
          uVar2 = v_rpm_u8;
          uVar11 = lib_map1d_u8_x8(0x6fa8,uVar2);
          if ((uVar11 & 0xff) <= uVar10) {
            DAT_00f3f1 = v_cam_ex_angle_act;
            uVar10 = v_cam_flags_c;
            v_cam_flags_c = uVar10 | 0x40;
          }
        }
        uVar10 = v_cam_flags_c;
        if ((uVar10 & 0x40) != 0) {
          bVar6 = lib_sub_sat_u8(DAT_00f3f0,DAT_00f3f1);
          if (c_cam_ex_unstick_tol < bVar6) {
            uVar10 = v_cam_flags_c;
            v_cam_flags_c = uVar10 & 0xffdf;
            uVar10 = v_cam_flags_b;
            v_cam_flags_b = uVar10 & 0xefff;
            uVar10 = v_cam_flags_c;
            v_cam_flags_c = uVar10 & 0xffef;
            DAT_00e1ae = 0;
          }
          else {
            uVar10 = v_cam_flags_b;
            v_cam_flags_b = uVar10 | 0x1000;
          }
        }
      }
      goto LAB_0bcd36;
    }
  }
  uVar10 = v_cam_flags_c;
  v_cam_flags_c = uVar10 & 0xff7f;
  DAT_00f3ef = '\0';
  uVar10 = v_cam_flags_b;
  v_cam_flags_b = uVar10 & 0xdfff;
  uVar10 = v_cam_flags_b;
  v_cam_flags_b = uVar10 & 0xefff;
LAB_0bcd36:
  uVar9 = v_cam_flags_c;
  uVar10 = v_cam_flags_a;
  uVar11 = v_cam_flags_c;
  v_cam_flags_c = uVar11 & 0xfeff | uVar10 & 0x100;
  return;
}


/* ---- disassembly ----
0bcb84  mov [-r0],r9
0bcb86  mov [-r0],r8
0bcb88  mov [-r0],r6
0bcb8a  movbz r12,0x1863
0bcb8e  movbz r13,0xcca8
0bcb92  calls 0x099064
0bcb96  movb RL6,RL4
0bcb98  movbz r8,0x184d
0bcb9c  sub r8,#0xa0
0bcba0  movb RL4,0x2235
0bcba4  cmpb RL4,#0x0
0bcba6  jmpa cc_EQ,0x0bcd2c
0bcbaa  mov r4,0xccc8
0bcbae  cmp r4,#0x1
0bcbb0  jmpa cc_NE,0x0bcd2c
0bcbb4  cmpb RL6,0x187e
0bcbb8  jmpa cc_UGT,0x0bcd2c
0bcbbc  cmp r8,0xcccc
0bcbc0  jmpa cc_SLE,0x0bcd2c
0bcbc4  jb 0xfd44.0x7,0x0bcbdc
0bcbc8  bset 0xfd44.0x7
0bcbca  movb 0xf3ef,0xff1c
0bcbce  bclr 0xfd42.0xd
0bcbd0  bclr 0xfd44.0x4
0bcbd2  movb 0xe1ae,0xff1c
0bcbd6  bclr 0xfd42.0xc
0bcbd8  bclr 0xfd44.0x6
0bcbda  bclr 0xfd44.0x5
0bcbdc  LAB_0bcbdc: movb RL4,0xf3ef
0bcbe0  cmpb RL4,#0x0
0bcbe2  jmpr cc_EQ,0x0bcbee
0bcbe4  cmpb RL4,#0x1
0bcbe6  jmpr cc_EQ,0x0bcc3a
0bcbe8  cmpb RL4,#0x2
0bcbea  jmpr cc_EQ,0x0bcc56
0bcbec  jmpr cc_UC,0x0bcc72
0bcbee  LAB_0bcbee: mov r12,#0x1328
0bcbf2  mov r13,#0x3d
0bcbf6  movbz r14,0xe2c0
0bcbfa  calls 0x0973ea
0bcbfe  mov r12,#0x1b12
0bcc02  mov r13,#0x3f
0bcc06  calls 0x0975ec
0bcc0a  cmpb RL4,0xe2d4
0bcc0e  jmpr cc_UGT,0x0bcc2e
0bcc10  mov r12,#0x1b02
0bcc14  mov r13,#0x3f
0bcc18  calls 0x0975ec
0bcc1c  cmpb RL4,0xe2d4
0bcc20  jmpr cc_C,0x0bcc2e
0bcc22  movb RL4,#0x1
0bcc24  movb 0xf3ef,RL4
0bcc28  calls 0x0bcfae
0bcc2c  jmpr cc_UC,0x0bcc76
0bcc2e  LAB_0bcc2e: movb RL4,#0x2
0bcc30  movb 0xf3ef,RL4
0bcc34  calls 0x0bcfb8
0bcc38  jmpr cc_UC,0x0bcc76
0bcc3a  LAB_0bcc3a: jb 0xfd44.0x5,0x0bcc46
0bcc3e  movb 0xf3ef,0xff1c
0bcc42  bclr 0xfd42.0xd
0bcc44  jmpr cc_UC,0x0bcc76
0bcc46  LAB_0bcc46: jnb 0xfd44.0x4,0x0bcc76
0bcc4a  movb RL4,#0x2
0bcc4c  movb 0xf3ef,RL4
0bcc50  calls 0x0bcfb8
0bcc54  jmpr cc_UC,0x0bcc76
0bcc56  LAB_0bcc56: jb 0xfd44.0x5,0x0bcc62
0bcc5a  movb 0xf3ef,0xff1c
0bcc5e  bclr 0xfd42.0xd
0bcc60  jmpr cc_UC,0x0bcc76
0bcc62  LAB_0bcc62: jnb 0xfd42.0xc,0x0bcc76
0bcc66  movb RL4,#0x1
0bcc68  movb 0xf3ef,RL4
0bcc6c  calls 0x0bcfae
0bcc70  jmpr cc_UC,0x0bcc76
0bcc72  LAB_0bcc72: movb 0xf3ef,0xff1c
0bcc76  LAB_0bcc76: movb RL4,0xf3ef
0bcc7a  cmpb RL4,#0x1
0bcc7c  jmpr cc_EQ,0x0bcc84
0bcc7e  cmpb RL4,#0x2
0bcc80  jmpr cc_EQ,0x0bccb0
0bcc82  jmpr cc_UC,0x0bcd36
0bcc84  LAB_0bcc84: movb RL4,0xe1ae
0bcc88  cmpb RL4,#0xff
0bcc8c  jmpr cc_NC,0x0bcc94
0bcc8e  addb RL4,#0x1
0bcc90  movb 0xe1ae,RL4
0bcc94  LAB_0bcc94: movb RL4,0xe1ae
0bcc98  cmpb RL4,0x191e
0bcc9c  jmpr cc_UGT,0x0bcca2
0bcc9e  bset 0xfd42.0xd
0bcca0  jmpr cc_UC,0x0bcca6
0bcca2  LAB_0bcca2: bclr 0xfd42.0xd
0bcca4  bset 0xfd44.0x4
0bcca6  LAB_0bcca6: jb 0xfd44.0x8,0x0bcd36
0bccaa  jnb 0xfd40.0x8,0x0bcd36
0bccae  jmpr cc_UC,0x0bcd24
0bccb0  LAB_0bccb0: mov r4,0xcdae
0bccb4  cmp r4,0xcb7c
0bccb8  jmpr cc_C,0x0bccc2
0bccba  mov r9,r4
0bccbc  sub r9,0xcb7c
0bccc0  jmpr cc_UC,0x0bccdc
0bccc2  LAB_0bccc2: mov r12,#0xffff
0bccc6  sub r12,0xcb7c
0bccca  mov r13,0xcdae
0bccce  calls 0x09854e
0bccd2  mov r13,r4
0bccd4  mov r12,#0x1
0bccd6  calls 0x09854e
0bccda  mov r9,r4
0bccdc  LAB_0bccdc: jb 0xfd44.0x6,0x0bccfc
0bcce0  mov r12,#0x6fa8
0bcce4  movbz r13,0xe2c0
0bcce8  calls 0x0979ca
0bccec  movbz r4,RL4
0bccee  cmp r9,r4
0bccf0  jmpr cc_C,0x0bccfc
0bccf2  movb RL4,0xcca8
0bccf6  movb 0xf3f1,RL4
0bccfa  bset 0xfd44.0x6
0bccfc  LAB_0bccfc: jnb 0xfd44.0x6,0x0bcd36
0bcd00  movbz r12,0xf3f0
0bcd04  movbz r13,0xf3f1
0bcd08  calls 0x099064
0bcd0c  movb RL6,RL4
0bcd0e  cmpb RL6,0x187e
0bcd12  jmpr cc_ULE,0x0bcd20
0bcd14  bclr 0xfd44.0x5
0bcd16  bclr 0xfd42.0xc
0bcd18  bclr 0xfd44.0x4
0bcd1a  movb 0xe1ae,0xff1c
0bcd1e  jmpr cc_UC,0x0bcd36
0bcd20  LAB_0bcd20: bset 0xfd42.0xc
0bcd22  jmpr cc_UC,0x0bcd36
0bcd24  LAB_0bcd24: movb RL4,#0x1
0bcd26  movb 0xe1ae,RL4
0bcd2a  jmpr cc_UC,0x0bcd36
0bcd2c  LAB_0bcd2c: bclr 0xfd44.0x7
0bcd2e  movb 0xf3ef,0xff1c
0bcd32  bclr 0xfd42.0xd
0bcd34  bclr 0xfd42.0xc
0bcd36  LAB_0bcd36: bmov 0xfd44.0x8,0xfd40.0x8
0bcd3a  mov r6,[r0+]
0bcd3c  mov r8,[r0+]
0bcd3e  mov r9,[r0+]
0bcd40  rets
*/
