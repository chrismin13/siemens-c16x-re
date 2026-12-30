// ign_vct_corr @ 0b39fc  (1604 bytes)

/* 10 ms (0b30dc): Ti-VCT active spark-advance offsets 0xE16E (base) & 0xE16F (opt) across 4 VCT
   modes (0xFD40.7/.1, 0xFD44.12), ECT-blended & slew-limited by 0xF1B48 */

void ign_vct_corr(void)

{
  undefined1 uVar1;
  char cVar2;
  char cVar3;
  char cVar4;
  char cVar5;
  char cVar6;
  char cVar7;
  char cVar8;
  undefined1 uVar9;
  ushort uVar10;
  short sVar11;
  short sVar12;
  
  uVar10 = v_cam_flags_a;
  if ((uVar10 & 0x80) == 0) {
    cVar2 = v_ign_vct_ofs_opt;
    uVar10 = lib_abs_s16((short)cVar2);
    if (c_ign_vct_corr_slew < uVar10) {
      cVar2 = v_ign_vct_ofs_opt;
      if (cVar2 < '\x01') {
        cVar2 = v_ign_vct_ofs_opt;
        uVar9 = lib_add_u8_s8_sat_s8(c_ign_vct_corr_slew,(short)cVar2);
        v_ign_vct_ofs_opt = uVar9;
      }
      else {
        uVar9 = lib_sub_s8_u8_sat_s8((short)cVar2,c_ign_vct_corr_slew);
        v_ign_vct_ofs_opt = uVar9;
      }
    }
    else {
      v_ign_vct_ofs_opt = 0;
    }
    cVar2 = v_ign_vct_ofs_base;
    uVar10 = lib_abs_s16((short)cVar2);
    if (c_ign_vct_corr_slew < uVar10) {
      cVar2 = v_ign_vct_ofs_base;
      if (cVar2 < '\x01') {
        cVar2 = v_ign_vct_ofs_base;
        uVar9 = lib_add_u8_s8_sat_s8(c_ign_vct_corr_slew,(short)cVar2);
        v_ign_vct_ofs_base = uVar9;
      }
      else {
        uVar9 = lib_sub_s8_u8_sat_s8((short)cVar2,c_ign_vct_corr_slew);
        v_ign_vct_ofs_base = uVar9;
      }
    }
    else {
      v_ign_vct_ofs_base = 0;
    }
  }
  else {
    uVar10 = v_cam_flags_a;
    if ((uVar10 & 2) == 0) {
      uVar10 = v_cam_flags_c;
      if ((uVar10 & 0x1000) == 0) {
        v_ign_vct_mode = 1;
      }
      else {
        v_ign_vct_mode = 2;
      }
    }
    else {
      uVar10 = v_cam_flags_c;
      if ((uVar10 & 0x1000) == 0) {
        v_ign_vct_mode = 3;
      }
      else {
        v_ign_vct_mode = 4;
      }
    }
    cVar2 = v_ign_vct_mode;
    if (cVar2 == '\x01') {
      uVar9 = v_ect;
      uVar1 = v_ect_at_start;
      cVar2 = lib_map2d_u8_x8y8(0x6d94,uVar9,uVar1);
      uVar9 = v_rpm_u8;
      lib_axis_set_a_u8(0x1399,0x3d,uVar9);
      uVar9 = v_air_charge._1_1_;
      lib_axis_set_b_u8(0x10ce,0x3d,uVar9);
      cVar3 = lib_split2d_u8((short)&DAT_0f170a,0x3e);
      cVar4 = lib_split2d_u8((short)&DAT_0f180a,0x3e);
      uVar9 = v_rpm_u8;
      lib_axis_set_a_u8(0x1390,0x3d,uVar9);
      uVar9 = v_air_charge._1_1_;
      lib_axis_set_b_u8(0x10c5,0x3d,uVar9);
      cVar5 = lib_split2d_u8(0x16ca,0x3e);
      cVar6 = lib_split2d_u8((short)&DAT_0f17ca,0x3e);
      sVar11 = (((short)(char)(cVar5 + -0x80) - (short)(char)(cVar3 + -0x80)) *
                (short)(char)(cVar2 + -0x80) >> 6) + (short)(char)(cVar3 + -0x80);
      sVar12 = (((short)(char)(cVar6 + -0x80) - (short)(char)(cVar4 + -0x80)) *
                (short)(char)(cVar2 + -0x80) >> 6) + (short)(char)(cVar4 + -0x80);
      cVar2 = v_ign_vct_ofs_base;
      uVar10 = lib_absdiff_s16(sVar11,(short)cVar2);
      if (c_ign_vct_corr_slew < uVar10) {
        cVar2 = v_ign_vct_ofs_base;
        if (cVar2 < sVar11) {
          cVar2 = v_ign_vct_ofs_base;
          sVar11 = lib_add_sat_s16((short)cVar2,c_ign_vct_corr_slew);
        }
        else {
          cVar2 = v_ign_vct_ofs_base;
          sVar11 = lib_sub_sat_s16((short)cVar2,c_ign_vct_corr_slew);
        }
      }
      cVar2 = v_ign_vct_ofs_opt;
      uVar10 = lib_absdiff_s16(sVar12,(short)cVar2);
      if (c_ign_vct_corr_slew < uVar10) {
        cVar2 = v_ign_vct_ofs_opt;
        if (cVar2 < sVar12) {
          cVar2 = v_ign_vct_ofs_opt;
          sVar12 = lib_add_sat_s16((short)cVar2,c_ign_vct_corr_slew);
        }
        else {
          cVar2 = v_ign_vct_ofs_opt;
          sVar12 = lib_sub_sat_s16((short)cVar2,c_ign_vct_corr_slew);
        }
      }
      if (sVar11 < 0x80) {
        if (sVar11 < -0x80) {
          uVar9 = 0x80;
        }
        else {
          uVar9 = (undefined1)sVar11;
        }
      }
      else {
        uVar9 = 0x7f;
      }
      v_ign_vct_ofs_base = uVar9;
      if (sVar12 < 0x80) {
        if (sVar12 < -0x80) {
          uVar9 = 0x80;
        }
        else {
          uVar9 = (undefined1)sVar12;
        }
      }
      else {
        uVar9 = 0x7f;
      }
      v_ign_vct_ofs_opt = uVar9;
    }
    else if (cVar2 == '\x02') {
      uVar9 = v_rpm_u8;
      lib_axis_set_a_u8(4999,0x3d,uVar9);
      uVar9 = v_air_load_u8;
      lib_axis_set_b_u8(0x10bc,0x3d,uVar9);
      cVar2 = lib_split2d_u8(0x1c38,0x3e);
      sVar11 = (short)(char)(cVar2 + -0x80);
      cVar2 = lib_split2d_u8((short)&c_ac_rpm_lo_on,0x3e);
      sVar12 = (short)(char)(cVar2 + -0x80);
      cVar2 = v_ign_vct_ofs_base;
      uVar10 = lib_absdiff_s16(sVar11,(short)cVar2);
      if (c_ign_vct_corr_slew < uVar10) {
        cVar2 = v_ign_vct_ofs_base;
        if (cVar2 < sVar11) {
          cVar2 = v_ign_vct_ofs_base;
          sVar11 = lib_add_sat_s16((short)cVar2,c_ign_vct_corr_slew);
        }
        else {
          cVar2 = v_ign_vct_ofs_base;
          sVar11 = lib_sub_sat_s16((short)cVar2,c_ign_vct_corr_slew);
        }
      }
      cVar2 = v_ign_vct_ofs_opt;
      uVar10 = lib_absdiff_s16(sVar12,(short)cVar2);
      if (c_ign_vct_corr_slew < uVar10) {
        cVar2 = v_ign_vct_ofs_opt;
        if (cVar2 < sVar12) {
          cVar2 = v_ign_vct_ofs_opt;
          sVar12 = lib_add_sat_s16((short)cVar2,c_ign_vct_corr_slew);
        }
        else {
          cVar2 = v_ign_vct_ofs_opt;
          sVar12 = lib_sub_sat_s16((short)cVar2,c_ign_vct_corr_slew);
        }
      }
      if (sVar11 < 0x80) {
        if (sVar11 < -0x80) {
          uVar9 = 0x80;
        }
        else {
          uVar9 = (undefined1)sVar11;
        }
      }
      else {
        uVar9 = 0x7f;
      }
      v_ign_vct_ofs_base = uVar9;
      if (sVar12 < 0x80) {
        if (sVar12 < -0x80) {
          uVar9 = 0x80;
        }
        else {
          uVar9 = (undefined1)sVar12;
        }
      }
      else {
        uVar9 = 0x7f;
      }
      v_ign_vct_ofs_opt = uVar9;
    }
    else if (cVar2 == '\x03') {
      uVar9 = v_ect;
      uVar1 = v_ect_at_start;
      cVar2 = lib_map2d_u8_x8y8(0x6d94,uVar9,uVar1);
      uVar9 = v_rpm_u8;
      lib_axis_set_a_u8(0x1399,0x3d,uVar9);
      uVar9 = v_air_charge._1_1_;
      lib_axis_set_b_u8(0x10ce,0x3d,uVar9);
      cVar3 = lib_split2d_u8((short)&DAT_0f170a,0x3e);
      cVar4 = lib_split2d_u8((short)&DAT_0f180a,0x3e);
      uVar9 = v_rpm_u8;
      lib_axis_set_a_u8(0x1390,0x3d,uVar9);
      uVar9 = v_air_charge._1_1_;
      lib_axis_set_b_u8(0x10c5,0x3d,uVar9);
      cVar5 = lib_split2d_u8(0x16ca,0x3e);
      cVar6 = lib_split2d_u8((short)&DAT_0f17ca,0x3e);
      uVar9 = v_rpm_u8;
      lib_axis_set_a_u8(0x1334,0x3d,uVar9);
      uVar9 = v_air_load_u8;
      lib_axis_set_b_u8(0x10a3,0x3d,uVar9);
      cVar7 = lib_split2d_u8((short)&DAT_0f1b38,0x3e);
      cVar8 = lib_split2d_u8((short)&DAT_0f1b78,0x3e);
      sVar11 = (((short)(char)(cVar5 + -0x80) - (short)(char)(cVar3 + -0x80)) *
                (short)(char)(cVar2 + -0x80) >> 6) + (short)(char)(cVar3 + -0x80) +
               (short)(char)(cVar7 + -0x80);
      sVar12 = (((short)(char)(cVar6 + -0x80) - (short)(char)(cVar4 + -0x80)) *
                (short)(char)(cVar2 + -0x80) >> 6) + (short)(char)(cVar4 + -0x80) +
               (short)(char)(cVar8 + -0x80);
      cVar2 = v_ign_vct_ofs_base;
      uVar10 = lib_absdiff_s16(sVar11,(short)cVar2);
      if (c_ign_vct_corr_slew < uVar10) {
        cVar2 = v_ign_vct_ofs_base;
        if (cVar2 < sVar11) {
          cVar2 = v_ign_vct_ofs_base;
          sVar11 = lib_add_sat_s16((short)cVar2,c_ign_vct_corr_slew);
        }
        else {
          cVar2 = v_ign_vct_ofs_base;
          sVar11 = lib_sub_sat_s16((short)cVar2,c_ign_vct_corr_slew);
        }
      }
      cVar2 = v_ign_vct_ofs_opt;
      uVar10 = lib_absdiff_s16(sVar12,(short)cVar2);
      if (c_ign_vct_corr_slew < uVar10) {
        cVar2 = v_ign_vct_ofs_opt;
        if (cVar2 < sVar12) {
          cVar2 = v_ign_vct_ofs_opt;
          sVar12 = lib_add_sat_s16((short)cVar2,c_ign_vct_corr_slew);
        }
        else {
          cVar2 = v_ign_vct_ofs_opt;
          sVar12 = lib_sub_sat_s16((short)cVar2,c_ign_vct_corr_slew);
        }
      }
      if (sVar11 < 0x80) {
        if (sVar11 < -0x80) {
          uVar9 = 0x80;
        }
        else {
          uVar9 = (undefined1)sVar11;
        }
      }
      else {
        uVar9 = 0x7f;
      }
      v_ign_vct_ofs_base = uVar9;
      if (sVar12 < 0x80) {
        if (sVar12 < -0x80) {
          uVar9 = 0x80;
        }
        else {
          uVar9 = (undefined1)sVar12;
        }
      }
      else {
        uVar9 = 0x7f;
      }
      v_ign_vct_ofs_opt = uVar9;
    }
    else if (cVar2 == '\x04') {
      uVar9 = v_rpm_u8;
      lib_axis_set_a_u8(0x133d,0x3d,uVar9);
      uVar9 = v_air_load_u8;
      lib_axis_set_b_u8(0x10ac,0x3d,uVar9);
      cVar2 = lib_split2d_u8((short)&DAT_0f1bb8,0x3e);
      sVar11 = (short)(char)(cVar2 + -0x80);
      cVar2 = lib_split2d_u8((short)&DAT_0f1bf8,0x3e);
      sVar12 = (short)(char)(cVar2 + -0x80);
      cVar2 = v_ign_vct_ofs_base;
      uVar10 = lib_absdiff_s16(sVar11,(short)cVar2);
      if (c_ign_vct_corr_slew < uVar10) {
        cVar2 = v_ign_vct_ofs_base;
        if (cVar2 < sVar11) {
          cVar2 = v_ign_vct_ofs_base;
          sVar11 = lib_add_sat_s16((short)cVar2,c_ign_vct_corr_slew);
        }
        else {
          cVar2 = v_ign_vct_ofs_base;
          sVar11 = lib_sub_sat_s16((short)cVar2,c_ign_vct_corr_slew);
        }
      }
      cVar2 = v_ign_vct_ofs_opt;
      uVar10 = lib_absdiff_s16(sVar12,(short)cVar2);
      if (c_ign_vct_corr_slew < uVar10) {
        cVar2 = v_ign_vct_ofs_opt;
        if (cVar2 < sVar12) {
          cVar2 = v_ign_vct_ofs_opt;
          sVar12 = lib_add_sat_s16((short)cVar2,c_ign_vct_corr_slew);
        }
        else {
          cVar2 = v_ign_vct_ofs_opt;
          sVar12 = lib_sub_sat_s16((short)cVar2,c_ign_vct_corr_slew);
        }
      }
      if (sVar11 < 0x80) {
        if (sVar11 < -0x80) {
          uVar9 = 0x80;
        }
        else {
          uVar9 = (undefined1)sVar11;
        }
      }
      else {
        uVar9 = 0x7f;
      }
      v_ign_vct_ofs_base = uVar9;
      if (sVar12 < 0x80) {
        if (sVar12 < -0x80) {
          uVar9 = 0x80;
        }
        else {
          uVar9 = (undefined1)sVar12;
        }
      }
      else {
        uVar9 = 0x7f;
      }
      v_ign_vct_ofs_opt = uVar9;
    }
  }
  return;
}


/* ---- disassembly ----
0b39fc  mov [-r0],r9
0b39fe  mov [-r0],r8
0b3a00  mov [-r0],r7
0b3a02  mov [-r0],r6
0b3a04  sub r0,#0x4
0b3a06  jb 0xfd40.0x7,0x0b3a0e
0b3a0a  jmpa cc_UC,0x0b3fb8
0b3a0e  LAB_0b3a0e: jnb 0xfd40.0x1,0x0b3a26
0b3a12  jnb 0xfd44.0xc,0x0b3a1e
0b3a16  movb RL4,#0x4
0b3a18  movb 0xe170,RL4
0b3a1c  jmpr cc_UC,0x0b3a38
0b3a1e  LAB_0b3a1e: movb RL4,#0x3
0b3a20  movb 0xe170,RL4
0b3a24  jmpr cc_UC,0x0b3a38
0b3a26  LAB_0b3a26: jnb 0xfd44.0xc,0x0b3a32
0b3a2a  movb RL4,#0x2
0b3a2c  movb 0xe170,RL4
0b3a30  jmpr cc_UC,0x0b3a38
0b3a32  LAB_0b3a32: movb RL4,#0x1
0b3a34  movb 0xe170,RL4
0b3a38  LAB_0b3a38: movb RL4,0xe170
0b3a3c  cmpb RL4,#0x1
0b3a3e  jmpr cc_EQ,0x0b3a56
0b3a40  cmpb RL4,#0x2
0b3a42  jmpa cc_EQ,0x0b3b92
0b3a46  cmpb RL4,#0x3
0b3a48  jmpa cc_EQ,0x0b3c8e
0b3a4c  cmpb RL4,#0x4
0b3a4e  jmpa cc_EQ,0x0b3e68
0b3a52  jmpa cc_UC,0x0b4034
0b3a56  LAB_0b3a56: mov r12,#0x6d94
0b3a5a  movbz r13,0xe30e
0b3a5e  movbz r14,0xe310
0b3a62  calls 0x0978a6
0b3a66  movb RL6,RL4
0b3a68  subb RL6,#0x80
0b3a6c  mov r12,#0x1399
0b3a70  mov r13,#0x3d
0b3a74  movbz r14,0xe2c0
0b3a78  calls 0x0973ea
0b3a7c  mov r12,#0x10ce
0b3a80  mov r13,#0x3d
0b3a84  movbz r14,0xd047
0b3a88  calls 0x09738c
0b3a8c  mov r12,#0x170a
0b3a90  mov r13,#0x3e
0b3a94  calls 0x097624
0b3a98  subb RL4,#0x80
0b3a9c  movb [r0+#0x1],RL4
0b3aa0  mov r12,#0x180a
0b3aa4  mov r13,#0x3e
0b3aa8  calls 0x097624
0b3aac  subb RL4,#0x80
0b3ab0  movb [r0+#0x2],RL4
0b3ab4  mov r12,#0x1390
0b3ab8  mov r13,#0x3d
0b3abc  movbz r14,0xe2c0
0b3ac0  calls 0x0973ea
0b3ac4  mov r12,#0x10c5
0b3ac8  mov r13,#0x3d
0b3acc  movbz r14,0xd047
0b3ad0  calls 0x09738c
0b3ad4  mov r12,#0x16ca
0b3ad8  mov r13,#0x3e
0b3adc  calls 0x097624
0b3ae0  movb RL7,RL4
0b3ae2  subb RL7,#0x80
0b3ae6  mov r12,#0x17ca
0b3aea  mov r13,#0x3e
0b3aee  calls 0x097624
0b3af2  subb RL4,#0x80
0b3af6  movb [r0],RL4
0b3af8  movb RL5,[r0+#0x1]
0b3afc  movbs r4,RL5
0b3afe  movbs r8,RL7
0b3b00  sub r8,r4
0b3b02  movb RL4,[r0]
0b3b04  movbs r9,RL4
0b3b06  movb RL3,[r0+#0x2]
0b3b0a  movbs r4,RL3
0b3b0c  sub r9,r4
0b3b0e  movbs r4,RL6
0b3b10  mul r8,r4
0b3b12  mov r8,0xfe0e
0b3b16  movbs r4,RL6
0b3b18  mul r9,r4
0b3b1a  mov r9,0xfe0e
0b3b1e  ashr r8,#0x6
0b3b20  ashr r9,#0x6
0b3b22  movbs r4,RL5
0b3b24  add r8,r4
0b3b26  movbs r4,RL3
0b3b28  add r9,r4
0b3b2a  mov r12,r8
0b3b2c  movbs r13,0xe16e
0b3b30  calls 0x09905a
0b3b34  movbz r5,0x1b48
0b3b38  cmp r4,r5
0b3b3a  jmpr cc_ULE,0x0b3b62
0b3b3c  movbs r4,0xe16e
0b3b40  cmp r8,r4
0b3b42  jmpr cc_SLE,0x0b3b54
0b3b44  movbs r12,0xe16e
0b3b48  movbz r13,0x1b48
0b3b4c  calls 0x0984b2
0b3b50  mov r8,r4
0b3b52  jmpr cc_UC,0x0b3b62
0b3b54  LAB_0b3b54: movbs r12,0xe16e
0b3b58  movbz r13,0x1b48
0b3b5c  calls 0x09904a
0b3b60  mov r8,r4
0b3b62  LAB_0b3b62: mov r12,r9
0b3b64  movbs r13,0xe16f
0b3b68  calls 0x09905a
0b3b6c  movbz r5,0x1b48
0b3b70  cmp r4,r5
0b3b72  jmpa cc_ULE,0x0b3f72
0b3b76  movbs r4,0xe16f
0b3b7a  cmp r9,r4
0b3b7c  jmpa cc_SLE,0x0b3f64
0b3b80  movbs r12,0xe16f
0b3b84  movbz r13,0x1b48
0b3b88  calls 0x0984b2
0b3b8c  mov r9,r4
0b3b8e  jmpa cc_UC,0x0b3f72
0b3b92  LAB_0b3b92: mov r12,#0x1387
0b3b96  mov r13,#0x3d
0b3b9a  movbz r14,0xe2c0
0b3b9e  calls 0x0973ea
0b3ba2  mov r12,#0x10bc
0b3ba6  mov r13,#0x3d
0b3baa  movbz r14,0xe254
0b3bae  calls 0x09738c
0b3bb2  mov r12,#0x1c38
0b3bb6  mov r13,#0x3e
0b3bba  calls 0x097624
0b3bbe  subb RL4,#0x80
0b3bc2  movbs r8,RL4
0b3bc4  mov r12,#0x1c78
0b3bc8  mov r13,#0x3e
0b3bcc  calls 0x097624
0b3bd0  subb RL4,#0x80
0b3bd4  movbs r9,RL4
0b3bd6  mov r12,r8
0b3bd8  movbs r13,0xe16e
0b3bdc  calls 0x09905a
0b3be0  movbz r5,0x1b48
0b3be4  cmp r4,r5
0b3be6  jmpr cc_ULE,0x0b3c0e
0b3be8  movbs r4,0xe16e
0b3bec  cmp r8,r4
0b3bee  jmpr cc_SLE,0x0b3c00
0b3bf0  movbs r12,0xe16e
0b3bf4  movbz r13,0x1b48
0b3bf8  calls 0x0984b2
0b3bfc  mov r8,r4
0b3bfe  jmpr cc_UC,0x0b3c0e
0b3c00  LAB_0b3c00: movbs r12,0xe16e
0b3c04  movbz r13,0x1b48
0b3c08  calls 0x09904a
0b3c0c  mov r8,r4
0b3c0e  LAB_0b3c0e: mov r12,r9
0b3c10  movbs r13,0xe16f
0b3c14  calls 0x09905a
0b3c18  movbz r5,0x1b48
0b3c1c  cmp r4,r5
0b3c1e  jmpr cc_ULE,0x0b3c46
0b3c20  movbs r4,0xe16f
0b3c24  cmp r9,r4
0b3c26  jmpr cc_SLE,0x0b3c38
0b3c28  movbs r12,0xe16f
0b3c2c  movbz r13,0x1b48
0b3c30  calls 0x0984b2
0b3c34  mov r9,r4
0b3c36  jmpr cc_UC,0x0b3c46
0b3c38  LAB_0b3c38: movbs r12,0xe16f
0b3c3c  movbz r13,0x1b48
0b3c40  calls 0x09904a
0b3c44  mov r9,r4
0b3c46  LAB_0b3c46: cmp r8,#0x7f
0b3c4a  jmpr cc_SLE,0x0b3c54
0b3c4c  jmpr cc_UC,0x0b3c4e
0b3c4e  LAB_0b3c4e: mov r4,#0x7f
0b3c52  jmpr cc_UC,0x0b3c64
0b3c54  LAB_0b3c54: cmp r8,#0xff80
0b3c58  jmpr cc_SGE,0x0b3c62
0b3c5a  jmpr cc_UC,0x0b3c5c
0b3c5c  LAB_0b3c5c: mov r4,#0xff80
0b3c60  jmpr cc_UC,0x0b3c64
0b3c62  LAB_0b3c62: mov r4,r8
0b3c64  LAB_0b3c64: movb 0xe16e,RL4
0b3c68  cmp r9,#0x7f
0b3c6c  jmpr cc_SLE,0x0b3c76
0b3c6e  jmpr cc_UC,0x0b3c70
0b3c70  LAB_0b3c70: mov r4,#0x7f
0b3c74  jmpr cc_UC,0x0b3c86
0b3c76  LAB_0b3c76: cmp r9,#0xff80
0b3c7a  jmpr cc_SGE,0x0b3c84
0b3c7c  jmpr cc_UC,0x0b3c7e
0b3c7e  LAB_0b3c7e: mov r4,#0xff80
0b3c82  jmpr cc_UC,0x0b3c86
0b3c84  LAB_0b3c84: mov r4,r9
0b3c86  LAB_0b3c86: movb 0xe16f,RL4
0b3c8a  jmpa cc_UC,0x0b4034
0b3c8e  LAB_0b3c8e: mov r12,#0x6d94
0b3c92  movbz r13,0xe30e
0b3c96  movbz r14,0xe310
0b3c9a  calls 0x0978a6
0b3c9e  movb RL6,RL4
0b3ca0  subb RL6,#0x80
0b3ca4  mov r12,#0x1399
0b3ca8  mov r13,#0x3d
0b3cac  movbz r14,0xe2c0
0b3cb0  calls 0x0973ea
0b3cb4  mov r12,#0x10ce
0b3cb8  mov r13,#0x3d
0b3cbc  movbz r14,0xd047
0b3cc0  calls 0x09738c
0b3cc4  mov r12,#0x170a
0b3cc8  mov r13,#0x3e
0b3ccc  calls 0x097624
0b3cd0  subb RL4,#0x80
0b3cd4  movb [r0+#0x1],RL4
0b3cd8  mov r12,#0x180a
0b3cdc  mov r13,#0x3e
0b3ce0  calls 0x097624
0b3ce4  subb RL4,#0x80
0b3ce8  movb [r0+#0x2],RL4
0b3cec  mov r12,#0x1390
0b3cf0  mov r13,#0x3d
0b3cf4  movbz r14,0xe2c0
0b3cf8  calls 0x0973ea
0b3cfc  mov r12,#0x10c5
0b3d00  mov r13,#0x3d
0b3d04  movbz r14,0xd047
0b3d08  calls 0x09738c
0b3d0c  mov r12,#0x16ca
0b3d10  mov r13,#0x3e
0b3d14  calls 0x097624
0b3d18  movb RL7,RL4
0b3d1a  subb RL7,#0x80
0b3d1e  mov r12,#0x17ca
0b3d22  mov r13,#0x3e
0b3d26  calls 0x097624
0b3d2a  subb RL4,#0x80
0b3d2e  movb [r0],RL4
0b3d30  movb RL5,[r0+#0x1]
0b3d34  movbs r4,RL5
0b3d36  movbs r8,RL7
0b3d38  sub r8,r4
0b3d3a  movb RL4,[r0]
0b3d3c  movbs r9,RL4
0b3d3e  movb RL3,[r0+#0x2]
0b3d42  movbs r4,RL3
0b3d44  sub r9,r4
0b3d46  movbs r4,RL6
0b3d48  mul r8,r4
0b3d4a  mov r8,0xfe0e
0b3d4e  movbs r4,RL6
0b3d50  mul r9,r4
0b3d52  mov r9,0xfe0e
0b3d56  ashr r8,#0x6
0b3d58  ashr r9,#0x6
0b3d5a  movbs r4,RL5
0b3d5c  add r8,r4
0b3d5e  movbs r4,RL3
0b3d60  add r9,r4
0b3d62  mov r12,#0x1334
0b3d66  mov r13,#0x3d
0b3d6a  movbz r14,0xe2c0
0b3d6e  calls 0x0973ea
0b3d72  mov r12,#0x10a3
0b3d76  mov r13,#0x3d
0b3d7a  movbz r14,0xe254
0b3d7e  calls 0x09738c
0b3d82  mov r12,#0x1b38
0b3d86  mov r13,#0x3e
0b3d8a  calls 0x097624
0b3d8e  movb RL7,RL4
0b3d90  subb RL7,#0x80
0b3d94  mov r12,#0x1b78
0b3d98  mov r13,#0x3e
0b3d9c  calls 0x097624
0b3da0  subb RL4,#0x80
0b3da4  movb [r0],RL4
0b3da6  movbs r4,RL7
0b3da8  add r8,r4
0b3daa  movb RL4,[r0]
0b3dac  movbs r4,RL4
0b3dae  add r9,r4
0b3db0  mov r12,r8
0b3db2  movbs r13,0xe16e
0b3db6  calls 0x09905a
0b3dba  movbz r5,0x1b48
0b3dbe  cmp r4,r5
0b3dc0  jmpr cc_ULE,0x0b3de8
0b3dc2  movbs r4,0xe16e
0b3dc6  cmp r8,r4
0b3dc8  jmpr cc_SLE,0x0b3dda
0b3dca  movbs r12,0xe16e
0b3dce  movbz r13,0x1b48
0b3dd2  calls 0x0984b2
0b3dd6  mov r8,r4
0b3dd8  jmpr cc_UC,0x0b3de8
0b3dda  LAB_0b3dda: movbs r12,0xe16e
0b3dde  movbz r13,0x1b48
0b3de2  calls 0x09904a
0b3de6  mov r8,r4
0b3de8  LAB_0b3de8: mov r12,r9
0b3dea  movbs r13,0xe16f
0b3dee  calls 0x09905a
0b3df2  movbz r5,0x1b48
0b3df6  cmp r4,r5
0b3df8  jmpr cc_ULE,0x0b3e20
0b3dfa  movbs r4,0xe16f
0b3dfe  cmp r9,r4
0b3e00  jmpr cc_SLE,0x0b3e12
0b3e02  movbs r12,0xe16f
0b3e06  movbz r13,0x1b48
0b3e0a  calls 0x0984b2
0b3e0e  mov r9,r4
0b3e10  jmpr cc_UC,0x0b3e20
0b3e12  LAB_0b3e12: movbs r12,0xe16f
0b3e16  movbz r13,0x1b48
0b3e1a  calls 0x09904a
0b3e1e  mov r9,r4
0b3e20  LAB_0b3e20: cmp r8,#0x7f
0b3e24  jmpr cc_SLE,0x0b3e2e
0b3e26  jmpr cc_UC,0x0b3e28
0b3e28  LAB_0b3e28: mov r4,#0x7f
0b3e2c  jmpr cc_UC,0x0b3e3e
0b3e2e  LAB_0b3e2e: cmp r8,#0xff80
0b3e32  jmpr cc_SGE,0x0b3e3c
0b3e34  jmpr cc_UC,0x0b3e36
0b3e36  LAB_0b3e36: mov r4,#0xff80
0b3e3a  jmpr cc_UC,0x0b3e3e
0b3e3c  LAB_0b3e3c: mov r4,r8
0b3e3e  LAB_0b3e3e: movb 0xe16e,RL4
0b3e42  cmp r9,#0x7f
0b3e46  jmpr cc_SLE,0x0b3e50
0b3e48  jmpr cc_UC,0x0b3e4a
0b3e4a  LAB_0b3e4a: mov r4,#0x7f
0b3e4e  jmpr cc_UC,0x0b3e60
0b3e50  LAB_0b3e50: cmp r9,#0xff80
0b3e54  jmpr cc_SGE,0x0b3e5e
0b3e56  jmpr cc_UC,0x0b3e58
0b3e58  LAB_0b3e58: mov r4,#0xff80
0b3e5c  jmpr cc_UC,0x0b3e60
0b3e5e  LAB_0b3e5e: mov r4,r9
0b3e60  LAB_0b3e60: movb 0xe16f,RL4
0b3e64  jmpa cc_UC,0x0b4034
0b3e68  LAB_0b3e68: mov r12,#0x133d
0b3e6c  mov r13,#0x3d
0b3e70  movbz r14,0xe2c0
0b3e74  calls 0x0973ea
0b3e78  mov r12,#0x10ac
0b3e7c  mov r13,#0x3d
0b3e80  movbz r14,0xe254
0b3e84  calls 0x09738c
0b3e88  mov r12,#0x1bb8
0b3e8c  mov r13,#0x3e
0b3e90  calls 0x097624
0b3e94  subb RL4,#0x80
0b3e98  movbs r8,RL4
0b3e9a  mov r12,#0x1bf8
0b3e9e  mov r13,#0x3e
0b3ea2  calls 0x097624
0b3ea6  subb RL4,#0x80
0b3eaa  movbs r9,RL4
0b3eac  mov r12,r8
0b3eae  movbs r13,0xe16e
0b3eb2  calls 0x09905a
0b3eb6  movbz r5,0x1b48
0b3eba  cmp r4,r5
0b3ebc  jmpr cc_ULE,0x0b3ee4
0b3ebe  movbs r4,0xe16e
0b3ec2  cmp r8,r4
0b3ec4  jmpr cc_SLE,0x0b3ed6
0b3ec6  movbs r12,0xe16e
0b3eca  movbz r13,0x1b48
0b3ece  calls 0x0984b2
0b3ed2  mov r8,r4
0b3ed4  jmpr cc_UC,0x0b3ee4
0b3ed6  LAB_0b3ed6: movbs r12,0xe16e
0b3eda  movbz r13,0x1b48
0b3ede  calls 0x09904a
0b3ee2  mov r8,r4
0b3ee4  LAB_0b3ee4: mov r12,r9
0b3ee6  movbs r13,0xe16f
0b3eea  calls 0x09905a
0b3eee  movbz r5,0x1b48
0b3ef2  cmp r4,r5
0b3ef4  jmpr cc_ULE,0x0b3f1c
0b3ef6  movbs r4,0xe16f
0b3efa  cmp r9,r4
0b3efc  jmpr cc_SLE,0x0b3f0e
0b3efe  movbs r12,0xe16f
0b3f02  movbz r13,0x1b48
0b3f06  calls 0x0984b2
0b3f0a  mov r9,r4
0b3f0c  jmpr cc_UC,0x0b3f1c
0b3f0e  LAB_0b3f0e: movbs r12,0xe16f
0b3f12  movbz r13,0x1b48
0b3f16  calls 0x09904a
0b3f1a  mov r9,r4
0b3f1c  LAB_0b3f1c: cmp r8,#0x7f
0b3f20  jmpr cc_SLE,0x0b3f2a
0b3f22  jmpr cc_UC,0x0b3f24
0b3f24  LAB_0b3f24: mov r4,#0x7f
0b3f28  jmpr cc_UC,0x0b3f3a
0b3f2a  LAB_0b3f2a: cmp r8,#0xff80
0b3f2e  jmpr cc_SGE,0x0b3f38
0b3f30  jmpr cc_UC,0x0b3f32
0b3f32  LAB_0b3f32: mov r4,#0xff80
0b3f36  jmpr cc_UC,0x0b3f3a
0b3f38  LAB_0b3f38: mov r4,r8
0b3f3a  LAB_0b3f3a: movb 0xe16e,RL4
0b3f3e  cmp r9,#0x7f
0b3f42  jmpr cc_SLE,0x0b3f4c
0b3f44  jmpr cc_UC,0x0b3f46
0b3f46  LAB_0b3f46: mov r4,#0x7f
0b3f4a  jmpr cc_UC,0x0b3f5c
0b3f4c  LAB_0b3f4c: cmp r9,#0xff80
0b3f50  jmpr cc_SGE,0x0b3f5a
0b3f52  jmpr cc_UC,0x0b3f54
0b3f54  LAB_0b3f54: mov r4,#0xff80
0b3f58  jmpr cc_UC,0x0b3f5c
0b3f5a  LAB_0b3f5a: mov r4,r9
0b3f5c  LAB_0b3f5c: movb 0xe16f,RL4
0b3f60  jmpa cc_UC,0x0b4034
0b3f64  LAB_0b3f64: movbs r12,0xe16f
0b3f68  movbz r13,0x1b48
0b3f6c  calls 0x09904a
0b3f70  mov r9,r4
0b3f72  LAB_0b3f72: cmp r8,#0x7f
0b3f76  jmpr cc_SLE,0x0b3f80
0b3f78  jmpr cc_UC,0x0b3f7a
0b3f7a  LAB_0b3f7a: mov r4,#0x7f
0b3f7e  jmpr cc_UC,0x0b3f90
0b3f80  LAB_0b3f80: cmp r8,#0xff80
0b3f84  jmpr cc_SGE,0x0b3f8e
0b3f86  jmpr cc_UC,0x0b3f88
0b3f88  LAB_0b3f88: mov r4,#0xff80
0b3f8c  jmpr cc_UC,0x0b3f90
0b3f8e  LAB_0b3f8e: mov r4,r8
0b3f90  LAB_0b3f90: movb 0xe16e,RL4
0b3f94  cmp r9,#0x7f
0b3f98  jmpr cc_SLE,0x0b3fa2
0b3f9a  jmpr cc_UC,0x0b3f9c
0b3f9c  LAB_0b3f9c: mov r4,#0x7f
0b3fa0  jmpr cc_UC,0x0b3fb2
0b3fa2  LAB_0b3fa2: cmp r9,#0xff80
0b3fa6  jmpr cc_SGE,0x0b3fb0
0b3fa8  jmpr cc_UC,0x0b3faa
0b3faa  LAB_0b3faa: mov r4,#0xff80
0b3fae  jmpr cc_UC,0x0b3fb2
0b3fb0  LAB_0b3fb0: mov r4,r9
0b3fb2  LAB_0b3fb2: movb 0xe16f,RL4
0b3fb6  jmpr cc_UC,0x0b4034
0b3fb8  LAB_0b3fb8: movbs r12,0xe16f
0b3fbc  calls 0x098f44
0b3fc0  movbz r5,0x1b48
0b3fc4  cmp r4,r5
0b3fc6  jmpr cc_UGT,0x0b3fce
0b3fc8  movb 0xe16f,0xff1c
0b3fcc  jmpr cc_UC,0x0b3ff6
0b3fce  LAB_0b3fce: movb RL4,0xe16f
0b3fd2  cmpb RL4,#0x0
0b3fd4  jmpr cc_SLE,0x0b3fe6
0b3fd6  movbs r12,RL4
0b3fd8  movbz r13,0x1b48
0b3fdc  calls 0x09908c
0b3fe0  movb 0xe16f,RL4
0b3fe4  jmpr cc_UC,0x0b3ff6
0b3fe6  LAB_0b3fe6: movbz r12,0x1b48
0b3fea  movbs r13,0xe16f
0b3fee  calls 0x0984a0
0b3ff2  movb 0xe16f,RL4
0b3ff6  LAB_0b3ff6: movbs r12,0xe16e
0b3ffa  calls 0x098f44
0b3ffe  movbz r5,0x1b48
0b4002  cmp r4,r5
0b4004  jmpr cc_UGT,0x0b400c
0b4006  movb 0xe16e,0xff1c
0b400a  jmpr cc_UC,0x0b4034
0b400c  LAB_0b400c: movb RL4,0xe16e
0b4010  cmpb RL4,#0x0
0b4012  jmpr cc_SLE,0x0b4024
0b4014  movbs r12,RL4
0b4016  movbz r13,0x1b48
0b401a  calls 0x09908c
0b401e  movb 0xe16e,RL4
0b4022  jmpr cc_UC,0x0b4034
0b4024  LAB_0b4024: movbz r12,0x1b48
0b4028  movbs r13,0xe16e
0b402c  calls 0x0984a0
0b4030  movb 0xe16e,RL4
0b4034  LAB_0b4034: add r0,#0x4
0b4036  mov r6,[r0+]
0b4038  mov r7,[r0+]
0b403a  mov r8,[r0+]
0b403c  mov r9,[r0+]
0b403e  rets
*/
