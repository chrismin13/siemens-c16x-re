// misf_per_rev_enable_and_thresh @ 0cc046  (1020 bytes)

/* WARNING: Removing unreachable block (ram,0x0cc068) */
/* Task 0x1B (per-rev): scales 2x 180 deg periods 0xF9B2 -> 0xD176[0..1], debounces overrun/cut
   blanking 0xFD56.8/.9, updates NVM unadapted flag 0xE798 (09aa26), blends 2D thresholds
   0xF6ED8/0xF6F7A -> 0xD182, per-cyl wheel offset 0xD168, evaluates enable bit 0xFD56.11 */

void misf_per_rev_enable_and_thresh(void)

{
  uint uVar1;
  undefined2 uVar2;
  undefined2 uVar3;
  short sVar4;
  short sVar5;
  undefined1 uVar6;
  char cVar7;
  undefined1 uVar8;
  byte bVar9;
  ushort uVar10;
  byte bVar11;
  byte bVar12;
  ushort uVar13;
  ushort uVar14;
  short sVar15;
  int iVar16;
  int iVar17;
  
  bVar11 = 0;
  do {
    (&v_misf_180deg_scaled)[bVar11] =
         (ushort)((uint)*(ushort *)(&UNK_00f9b2 + (uint3)bVar11 * 2) * 0x5555) >> 0xf |
         (short)((uint)*(ushort *)(&UNK_00f9b2 + (uint3)bVar11 * 2) * 0x5555 >> 0x10) << 1;
    bVar11 = bVar11 + 1;
  } while (bVar11 < 2);
  uVar13 = v_inj_cut_flags;
  if ((uVar13 & 0x20) == 0) {
    uVar13 = v_misf_flags_b;
    v_misf_flags_b = uVar13 & 0xfeff;
    DAT_00e289 = DAT_0f1d3a;
  }
  else {
    cVar7 = DAT_00e289;
    if (cVar7 == '\0') {
      uVar13 = v_misf_flags_b;
      v_misf_flags_b = uVar13 | 0x100;
    }
    else {
      uVar13 = v_misf_flags_b;
      v_misf_flags_b = uVar13 & 0xfeff;
      DAT_00e289 = cVar7 + -1;
    }
  }
  uVar13 = v_inj_cut_flags;
  if (((((uVar13 & 0x10) == 0) || (sVar15 = DAT_00f6ca, sVar15 != 0)) &&
      ((uVar13 = v_inj_cut_flags, (uVar13 & 0x10) == 0 ||
       ((sVar15 = DAT_00f6ca, sVar15 == 0 || (uVar13 = v_eng_state_flags, (uVar13 & 0x2000) == 0))))
      )) && ((uVar13 = v_eng_state_flags, (uVar13 & 0x1000) == 0 || (DAT_0f2299 == '\0')))) {
    cVar7 = DAT_00e28a;
    if (cVar7 == '\0') {
      uVar13 = v_misf_flags_b;
      v_misf_flags_b = uVar13 & 0xfdff;
    }
    else {
      uVar13 = v_misf_flags_b;
      v_misf_flags_b = uVar13 | 0x200;
      DAT_00e28a = cVar7 + -1;
    }
  }
  else {
    uVar13 = v_misf_flags_b;
    v_misf_flags_b = uVar13 | 0x200;
    DAT_00e28a = DAT_0f1d3b;
  }
  uVar13 = v_mon_enable_flags;
  if ((uVar13 & 0x20) == 0) {
    uVar13 = v_mon_enable_flags;
    v_mon_enable_flags = uVar13 | 0x20;
    cVar7 = v_misf_flywheel_unadapt;
    if ((cVar7 != '\0') && (DAT_0f2259 != '\0')) {
      uVar13 = v_mon_enable_flags;
      if ((uVar13 & 0x100) != 0) {
        DAT_00d186 = 0;
      }
      uVar13 = v_mon_flags_fd52;
      if (((uVar13 & 0x80) != 0) && (uVar13 = DAT_00d186, uVar13 < DAT_0f18fa)) {
        DAT_00d186 = uVar13 + 1;
      }
    }
  }
  else {
    uVar13 = v_mon_enable_flags;
    v_mon_enable_flags = uVar13 & 0xffdf;
  }
  uVar13 = v_eng_state_flags;
  if (((uVar13 & 0x2000) == 0) && (uVar13 = v_eng_state_flags, (uVar13 & 0x1000) == 0)) {
    if (DAT_0f2259 == '\0') {
      sys_ram_csum_write_u8(0xe798,0);
      DAT_00c354 = 0;
    }
    else {
      uVar13 = v_mon_enable_flags;
      if ((uVar13 & 0x100) != 0) {
        sys_ram_csum_write_u8(0xe798,1);
        DAT_00c354 = 0;
      }
      uVar13 = v_ign_coil_fault_flags;
      if ((((uVar13 & 0x1000) == 0) || (uVar13 = DAT_00c354, DAT_0f1d30 <= uVar13)) ||
         (uVar13 = v_mon_enable_flags, (uVar13 & 0x200) != 0)) {
        sys_ram_csum_write_u8(0xe798,1);
      }
      uVar13 = v_ign_coil_fault_flags;
      if ((((uVar13 & 0x1000) != 0) && (uVar13 = DAT_00d186, DAT_0f18fa <= uVar13)) &&
         (uVar13 = v_mon_enable_flags, (uVar13 & 0x200) == 0)) {
        sys_ram_csum_write_u8(0xe798,0);
        DAT_00c354 = 0;
        DAT_00d186 = 0;
      }
      uVar13 = PSW;
      uVar14 = PSW;
      PSW = uVar14 & 0xffbf | ((uVar13 & 8) >> 3 ^ 1) << 6;
      uVar13 = PSW;
      if ((((uVar13 & 0x40) != 0) && (uVar13 = v_mon_enable_flags, (uVar13 & 0x40) == 0)) &&
         (sVar15 = DAT_00c354, sVar15 != -1)) {
        DAT_00c354 = sVar15 + 1;
      }
      uVar2 = PSW;
      uVar13 = PSW;
      uVar14 = PSW;
      PSW = uVar14 & 0xffbf | ((uVar13 & 8) >> 3 ^ 1) << 6;
      uVar2 = v_mon_enable_flags;
      uVar14 = PSW;
      uVar13 = v_mon_enable_flags;
      v_mon_enable_flags = uVar13 & 0xffbf | uVar14 & 0x40;
    }
  }
  uVar2 = DAT_00d10a;
  lib_axis_set_a_u16(0x7a6,0x3d,uVar2);
  uVar2 = DAT_00d112;
  lib_axis_set_b_u16(0x322,0x3d,uVar2);
  uVar13 = lib_split2d_u16(0x2ed8,0x3d);
  uVar2 = DAT_00d10a;
  lib_axis_set_a_u16(0x7ba,0x3d,uVar2);
  uVar2 = DAT_00d112;
  lib_axis_set_b_u16(0x336,0x3d,uVar2);
  uVar14 = lib_split2d_u16(0x2f7a,0x3d);
  if ((DAT_0f2258 == '\0') || (uVar10 = v_mon_flags_fd22, (uVar10 & 0x80) == 0)) {
    bVar11 = DAT_00e272;
    cVar7 = DAT_00e272;
    uVar1 = (uint)uVar13 * (uint)bVar11 + (uint)(byte)(-cVar7 - 1) * (uint)uVar14 >> 8;
  }
  else {
    uVar1 = (uint)uVar13 * (uint)DAT_0f19ca >> 9;
    uVar6 = DAT_00e272;
    iVar16 = lib_mul_u32_u16_sat((short)uVar1,(short)(uVar1 >> 0x10),uVar6);
    uVar1 = (uint)uVar14 * (uint)DAT_0f19cc >> 9;
    bVar11 = DAT_00e272;
    iVar17 = lib_mul_u32_u16_sat((short)uVar1,(short)(uVar1 >> 0x10),0xff - (ushort)bVar11);
    uVar13 = (ushort)((uint)(iVar16 + iVar17) >> 0x10);
    uVar1 = CONCAT22(uVar13 >> 0xe,(ushort)(iVar16 + iVar17) >> 0xe | uVar13 * 4);
  }
  sVar15 = (short)uVar1;
  if ((short)(uVar1 >> 0x10) == 0) {
    uVar13 = (ushort)(sVar15 != -1) << 1 | (ushort)(sVar15 == -1) << 3;
  }
  else {
    uVar13 = 0;
  }
  if (!(bool)((byte)(uVar13 >> 3) | (byte)(uVar13 >> 1) & 1)) {
    sVar15 = -1;
  }
  v_misf_thresh_blend = sVar15;
  uVar6 = v_rpm_u8;
  lib_axis_set_a_u8(0x132d,0x3d,uVar6);
  if (v_crk_misf_cyl == '\0') {
    sVar15 = lib_split1d_u16(0x3c2e,0x3d);
    v_misf_cyl_wheel_off = sVar15 + -0x8000;
  }
  else if (v_crk_misf_cyl == '\x01') {
    sVar15 = lib_split1d_u16(0x3c3a,0x3d);
    v_misf_cyl_wheel_off = sVar15 + -0x8000;
  }
  else if (v_crk_misf_cyl == '\x02') {
    v_misf_cyl_wheel_off = 0;
  }
  else if (v_crk_misf_cyl == '\x03') {
    sVar15 = lib_split1d_u16(0x3c22,0x3d);
    v_misf_cyl_wheel_off = sVar15 + -0x8000;
  }
  else {
    v_misf_cyl_wheel_off = 0;
  }
  uVar2 = DAT_00d10a;
  lib_axis_set_a_u16(0x1430,0x3d,uVar2);
  uVar2 = DAT_00d112;
  lib_axis_set_b_u16(0x100c,0x3d,uVar2);
  uVar6 = v_misf_ign_hist;
  uVar8 = DAT_00e288;
  bVar11 = lib_absdiff_u8(uVar6,uVar8);
  uVar13 = v_eng_state_flags;
  if ((uVar13 & 0x400) == 0) {
LAB_0cc3be:
    uVar13 = v_eng_state_flags;
    if (((uVar13 & 0x400) == 0) && (bVar12 = lib_split2d_u8(0x339c,0x3d), bVar11 <= bVar12))
    goto LAB_0cc3d6;
  }
  else {
    bVar12 = v_misf_ign_step_thr;
    bVar9 = v_misf_ign_step_thr;
    if (bVar11 != bVar9 && bVar12 <= bVar11) goto LAB_0cc3be;
LAB_0cc3d6:
    uVar6 = v_ign_base_map_out;
    uVar8 = v_misf_ign_hist;
    bVar11 = lib_absdiff_u8(uVar6,uVar8);
    uVar2 = v_misf_seg_rpm;
    uVar3 = v_misf_load_norm;
    bVar12 = lib_map2d_u8_x16y16(0x7594,uVar2,uVar3);
    if ((bVar11 <= bVar12) &&
       ((((uVar13 = DAT_00fdaa, (uVar13 & 0x4000) != 0 &&
          (uVar13 = v_mon_enable_flags, (uVar13 & 0x10) == 0)) &&
         (bVar11 = v_iat, DAT_0f2010 < bVar11)) &&
        (uVar13 = v_mon_flags_fd5c, (uVar13 & 0x2000) == 0)))) {
      sVar15 = DAT_00c8d4;
      sVar4 = v_misf_min_load_thr;
      sVar5 = v_misf_min_load_thr;
      if ((sVar15 - sVar5 < 0 == SBORROW2(sVar15,sVar4)) &&
         (uVar13 = v_mon_flags_fd22, (uVar13 & 0x100) == 0)) {
        uVar13 = PSW;
        PSW = uVar13 | 0x40;
        goto LAB_0cc432;
      }
    }
  }
  uVar13 = PSW;
  PSW = uVar13 & 0xffbf;
LAB_0cc432:
  uVar2 = v_misf_flags_b;
  uVar14 = PSW;
  uVar13 = v_misf_flags_b;
  v_misf_flags_b = uVar13 & 0xf7ff | ((uVar14 & 0x40) >> 6) << 0xb;
  return;
}


/* ---- disassembly ----
0cc046  mov [-r0],r9
0cc048  mov [-r0],r8
0cc04a  mov [-r0],r7
0cc04c  mov [-r0],r6
0cc04e  sub r0,#0x4
0cc050  movb RL6,#0x0
0cc052  LAB_0cc052: mov r4,#0xf9b2
0cc056  movbz r5,RL6
0cc058  shl r5,#0x1
0cc05a  add r4,r5
0cc05c  mov r5,[r4]
0cc05e  mov r10,r5
0cc060  mov r11,#0x0
0cc062  sub r10,#0x7ffe
0cc066  subc r11,#0x1
0cc068  jmpr cc_UGT,0x0cc094
0cc06a  movbz r4,RL6
0cc06c  shl r4,#0x1
0cc06e  mov r5,[r4+#0xf9b2]
0cc072  mov r2,#0x5555
0cc076  mulu r5,r2
0cc078  mov r5,0xfe0c
0cc07c  mov r4,0xfe0e
0cc080  mov r2,r5
0cc082  shr r4,#0xf
0cc084  shr r5,#0xf
0cc086  shl r2,#0x1
0cc088  or r4,r2
0cc08a  movbz r5,RL6
0cc08c  shl r5,#0x1
0cc08e  mov [r5+#0xd176],r4
0cc092  jmpr cc_UC,0x0cc0a0
0cc094  LAB_0cc094: mov r4,#0xffff
0cc098  movbz r5,RL6
0cc09a  shl r5,#0x1
0cc09c  mov [r5+#0xd176],r4
0cc0a0  LAB_0cc0a0: addb RL6,#0x1
0cc0a2  movbz r4,RL6
0cc0a4  cmp r4,#0x1
0cc0a6  jmpr cc_SLE,0x0cc052
0cc0a8  jnb 0xfd3e.0x5,0x0cc0c2
0cc0ac  movb RL4,0xe289
0cc0b0  cmpb RL4,#0x0
0cc0b2  jmpr cc_EQ,0x0cc0be
0cc0b4  bclr 0xfd56.0x8
0cc0b6  subb RL4,#0x1
0cc0b8  movb 0xe289,RL4
0cc0bc  jmpr cc_UC,0x0cc0cc
0cc0be  LAB_0cc0be: bset 0xfd56.0x8
0cc0c0  jmpr cc_UC,0x0cc0cc
0cc0c2  LAB_0cc0c2: bclr 0xfd56.0x8
0cc0c4  movb RL4,0x1d3a
0cc0c8  movb 0xe289,RL4
0cc0cc  LAB_0cc0cc: jnb 0xfd3e.0x4,0x0cc0d8
0cc0d0  mov r4,0xf6ca
0cc0d4  cmp r4,#0x0
0cc0d6  jmpr cc_EQ,0x0cc0f4
0cc0d8  LAB_0cc0d8: jnb 0xfd3e.0x4,0x0cc0e8
0cc0dc  mov r4,0xf6ca
0cc0e0  cmp r4,#0x0
0cc0e2  jmpr cc_EQ,0x0cc0e8
0cc0e4  jb 0xfd30.0xd,0x0cc0f4
0cc0e8  LAB_0cc0e8: jnb 0xfd30.0xc,0x0cc100
0cc0ec  movb RL4,0x2299
0cc0f0  cmpb RL4,#0x0
0cc0f2  jmpr cc_EQ,0x0cc100
0cc0f4  LAB_0cc0f4: bset 0xfd56.0x9
0cc0f6  movb RL4,0x1d3b
0cc0fa  movb 0xe28a,RL4
0cc0fe  jmpr cc_UC,0x0cc114
0cc100  LAB_0cc100: movb RL4,0xe28a
0cc104  cmpb RL4,#0x0
0cc106  jmpr cc_EQ,0x0cc112
0cc108  bset 0xfd56.0x9
0cc10a  subb RL4,#0x1
0cc10c  movb 0xe28a,RL4
0cc110  jmpr cc_UC,0x0cc114
0cc112  LAB_0cc112: bclr 0xfd56.0x9
0cc114  LAB_0cc114: jb 0xfd58.0x5,0x0cc148
0cc118  bset 0xfd58.0x5
0cc11a  movb RL4,0xe798
0cc11e  cmpb RL4,#0x0
0cc120  jmpr cc_EQ,0x0cc14a
0cc122  movb RL5,0x2259
0cc126  cmpb RL5,#0x0
0cc128  jmpr cc_EQ,0x0cc14a
0cc12a  jnb 0xfd58.0x8,0x0cc132
0cc12e  mov 0xd186,0xff1c
0cc132  LAB_0cc132: jnb 0xfd52.0x7,0x0cc14a
0cc136  mov r4,0xd186
0cc13a  cmp r4,0x18fa
0cc13e  jmpr cc_NC,0x0cc14a
0cc140  add r4,#0x1
0cc142  mov 0xd186,r4
0cc146  jmpr cc_UC,0x0cc14a
0cc148  LAB_0cc148: bclr 0xfd58.0x5
0cc14a  LAB_0cc14a: jb 0xfd30.0xd,0x0cc1f8
0cc14e  jb 0xfd30.0xc,0x0cc1f8
0cc152  movb RL4,0x2259
0cc156  cmpb RL4,#0x0
0cc158  jmpr cc_EQ,0x0cc1ea
0cc15a  jnb 0xfd58.0x8,0x0cc16c
0cc15e  mov r12,#0xe798
0cc162  mov r13,#0x1
0cc164  calls 0x09aa26
0cc168  mov 0xc354,0xff1c
0cc16c  LAB_0cc16c: jnb 0xfdf6.0xc,0x0cc17e
0cc170  mov r4,0xc354
0cc174  cmp r4,0x1d30
0cc178  jmpr cc_NC,0x0cc17e
0cc17a  jnb 0xfd58.0x9,0x0cc188
0cc17e  LAB_0cc17e: mov r12,#0xe798
0cc182  mov r13,#0x1
0cc184  calls 0x09aa26
0cc188  LAB_0cc188: jnb 0xfdf6.0xc,0x0cc1ac
0cc18c  mov r4,0xd186
0cc190  cmp r4,0x18fa
0cc194  jmpr cc_C,0x0cc1ac
0cc196  jb 0xfd58.0x9,0x0cc1ac
0cc19a  mov r12,#0xe798
0cc19e  mov r13,#0x0
0cc1a0  calls 0x09aa26
0cc1a4  mov 0xc354,0xff1c
0cc1a8  mov 0xd186,0xff1c
0cc1ac  LAB_0cc1ac: mov r4,0x67d6
0cc1b0  mov r5,[r4]
0cc1b2  shr r5,#0x5
0cc1b4  and r5,#0x1
0cc1b6  cmp r5,#0x0
0cc1b8  bmovn 0xff10.0x6,0xff10.0x3
0cc1bc  jnb 0xff10.0x6,0x0cc1d4
0cc1c0  jb 0xfd58.0x6,0x0cc1d4
0cc1c4  mov r5,0xc354
0cc1c8  cmp r5,#0xffff
0cc1cc  jmpr cc_NC,0x0cc1d4
0cc1ce  add r5,#0x1
0cc1d0  mov 0xc354,r5
0cc1d4  LAB_0cc1d4: mov r4,0x67d6
0cc1d8  mov r5,[r4]
0cc1da  shr r5,#0x5
0cc1dc  and r5,#0x1
0cc1de  cmp r5,#0x0
0cc1e0  bmovn 0xff10.0x6,0xff10.0x3
0cc1e4  bmov 0xfd58.0x6,0xff10.0x6
0cc1e8  jmpr cc_UC,0x0cc1f8
0cc1ea  LAB_0cc1ea: mov r12,#0xe798
0cc1ee  mov r13,#0x0
0cc1f0  calls 0x09aa26
0cc1f4  mov 0xc354,0xff1c
0cc1f8  LAB_0cc1f8: mov r12,#0x7a6
0cc1fc  mov r13,#0x3d
0cc200  mov r14,0xd10a
0cc204  calls 0x09749e
0cc208  mov r12,#0x322
0cc20c  mov r13,#0x3d
0cc210  mov r14,0xd112
0cc214  calls 0x097440
0cc218  mov r12,#0x2ed8
0cc21c  mov r13,#0x3d
0cc220  calls 0x0974f2
0cc224  mov [r0],r4
0cc226  mov r12,#0x7ba
0cc22a  mov r13,#0x3d
0cc22e  mov r14,0xd10a
0cc232  calls 0x09749e
0cc236  mov r12,#0x336
0cc23a  mov r13,#0x3d
0cc23e  mov r14,0xd112
0cc242  calls 0x097440
0cc246  mov r12,#0x2f7a
0cc24a  mov r13,#0x3d
0cc24e  calls 0x0974f2
0cc252  mov [r0+#0x2],r4
0cc256  movb RL4,0x2258
0cc25a  cmpb RL4,#0x0
0cc25c  jmpr cc_EQ,0x0cc2c2
0cc25e  jnb 0xfd22.0x7,0x0cc2c2
0cc262  mov r12,[r0]
0cc264  mov r4,0x19ca
0cc268  mulu r12,r4
0cc26a  mov r13,0xfe0c
0cc26e  mov r12,0xfe0e
0cc272  mov r5,r13
0cc274  shr r12,#0x9
0cc276  shr r13,#0x9
0cc278  shl r5,#0x7
0cc27a  or r12,r5
0cc27c  movbz r14,0xe272
0cc280  calls 0x098e44
0cc284  mov r8,r4
0cc286  mov r9,r5
0cc288  mov r12,[r0+#0x2]
0cc28c  mov r4,0x19cc
0cc290  mulu r12,r4
0cc292  mov r13,0xfe0c
0cc296  mov r12,0xfe0e
0cc29a  mov r5,r13
0cc29c  shr r12,#0x9
0cc29e  shr r13,#0x9
0cc2a0  shl r5,#0x7
0cc2a2  or r12,r5
0cc2a4  movbz r5,0xe272
0cc2a8  mov r14,#0xff
0cc2ac  sub r14,r5
0cc2ae  calls 0x098e44
0cc2b2  add r8,r4
0cc2b4  addc r9,r5
0cc2b6  mov r4,r9
0cc2b8  shr r8,#0xe
0cc2ba  shr r9,#0xe
0cc2bc  shl r4,#0x2
0cc2be  or r8,r4
0cc2c0  jmpr cc_UC,0x0cc2f8
0cc2c2  LAB_0cc2c2: mov r8,[r0]
0cc2c4  movbz r4,0xe272
0cc2c8  mulu r8,r4
0cc2ca  mov r9,0xfe0c
0cc2ce  mov r8,0xfe0e
0cc2d2  movb RL4,#0xff
0cc2d6  subb RL4,0xe272
0cc2da  movbz r4,RL4
0cc2dc  mov r2,[r0+#0x2]
0cc2e0  mulu r4,r2
0cc2e2  mov r5,0xfe0c
0cc2e6  mov r4,0xfe0e
0cc2ea  add r8,r4
0cc2ec  addc r9,r5
0cc2ee  mov r3,r9
0cc2f0  shr r8,#0x8
0cc2f2  shr r9,#0x8
0cc2f4  shl r3,#0x8
0cc2f6  or r8,r3
0cc2f8  LAB_0cc2f8: cmp r9,#0x0
0cc2fa  jmpr cc_NE,0x0cc300
0cc2fc  cmp r8,#0xffff
0cc300  LAB_0cc300: jmpr cc_ULE,0x0cc30a
0cc302  jmpr cc_UC,0x0cc304
0cc304  LAB_0cc304: mov r4,#0xffff
0cc308  jmpr cc_UC,0x0cc30c
0cc30a  LAB_0cc30a: mov r4,r8
0cc30c  LAB_0cc30c: mov 0xd182,r4
0cc310  mov r12,#0x132d
0cc314  mov r13,#0x3d
0cc318  movbz r14,0xe2c0
0cc31c  calls 0x0973ea
0cc320  movb RL4,0xf573
0cc324  cmpb RL4,#0x0
0cc326  jmpr cc_EQ,0x0cc336
0cc328  cmpb RL4,#0x1
0cc32a  jmpr cc_EQ,0x0cc34c
0cc32c  cmpb RL4,#0x2
0cc32e  jmpr cc_EQ,0x0cc362
0cc330  cmpb RL4,#0x3
0cc332  jmpr cc_EQ,0x0cc368
0cc334  jmpr cc_UC,0x0cc37e
0cc336  LAB_0cc336: mov r12,#0x3c2e
0cc33a  mov r13,#0x3d
0cc33e  calls 0x0975b4
0cc342  add r4,#0x8000
0cc346  mov 0xd168,r4
0cc34a  jmpr cc_UC,0x0cc382
0cc34c  LAB_0cc34c: mov r12,#0x3c3a
0cc350  mov r13,#0x3d
0cc354  calls 0x0975b4
0cc358  add r4,#0x8000
0cc35c  mov 0xd168,r4
0cc360  jmpr cc_UC,0x0cc382
0cc362  LAB_0cc362: mov 0xd168,0xff1c
0cc366  jmpr cc_UC,0x0cc382
0cc368  LAB_0cc368: mov r12,#0x3c22
0cc36c  mov r13,#0x3d
0cc370  calls 0x0975b4
0cc374  add r4,#0x8000
0cc378  mov 0xd168,r4
0cc37c  jmpr cc_UC,0x0cc382
0cc37e  LAB_0cc37e: mov 0xd168,0xff1c
0cc382  LAB_0cc382: mov r12,#0x1430
0cc386  mov r13,#0x3d
0cc38a  mov r14,0xd10a
0cc38e  calls 0x09749e
0cc392  mov r12,#0x100c
0cc396  mov r13,#0x3d
0cc39a  mov r14,0xd112
0cc39e  calls 0x097440
0cc3a2  movbz r12,0xe286
0cc3a6  movbz r13,0xe288
0cc3aa  calls 0x0990e2
0cc3ae  movb RL7,RL4
0cc3b0  jnb 0xfd30.0xa,0x0cc3be
0cc3b4  jmpr cc_UC,0x0cc3b6
0cc3b6  LAB_0cc3b6: cmpb RL7,0xe28b
0cc3ba  jmpr cc_ULE,0x0cc3d6
0cc3bc  jmpr cc_UC,0x0cc3be
0cc3be  LAB_0cc3be: jnb 0xfd30.0xa,0x0cc3c4
0cc3c2  jmpr cc_UC,0x0cc430
0cc3c4  LAB_0cc3c4: mov r12,#0x339c
0cc3c8  mov r13,#0x3d
0cc3cc  calls 0x097624
0cc3d0  cmpb RL7,RL4
0cc3d2  jmpr cc_ULE,0x0cc3d6
0cc3d4  jmpr cc_UC,0x0cc430
0cc3d6  LAB_0cc3d6: movbz r12,0xe15c
0cc3da  movbz r13,0xe286
0cc3de  calls 0x0990e2
0cc3e2  mov [-r0],r4
0cc3e4  mov r12,#0x7594
0cc3e8  mov r13,0xd108
0cc3ec  mov r14,0xd17e
0cc3f0  calls 0x0981a0
0cc3f4  mov r5,[r0+]
0cc3f6  cmpb RL5,RL4
0cc3f8  jmpr cc_ULE,0x0cc3fc
0cc3fa  jmpr cc_UC,0x0cc430
0cc3fc  LAB_0cc3fc: jb 0xfdaa.0xe,0x0cc402
0cc400  jmpr cc_UC,0x0cc430
0cc402  LAB_0cc402: jb 0xfd58.0x4,0x0cc430
0cc406  jmpr cc_UC,0x0cc408
0cc408  LAB_0cc408: movb RL4,0xe311
0cc40c  cmpb RL4,0x2010
0cc410  jmpr cc_UGT,0x0cc414
0cc412  jmpr cc_UC,0x0cc430
0cc414  LAB_0cc414: jb 0xfd5c.0xd,0x0cc430
0cc418  jmpr cc_UC,0x0cc41a
0cc41a  LAB_0cc41a: mov r4,0xc8d4
0cc41e  cmp r4,0xd180
0cc422  jmpr cc_SGE,0x0cc426
0cc424  jmpr cc_UC,0x0cc430
0cc426  LAB_0cc426: jnb 0xfd22.0x8,0x0cc42c
0cc42a  jmpr cc_UC,0x0cc430
0cc42c  LAB_0cc42c: bset 0xff10.0x6
0cc42e  jmpr cc_UC,0x0cc432
0cc430  LAB_0cc430: bclr 0xff10.0x6
0cc432  LAB_0cc432: bmov 0xfd56.0xb,0xff10.0x6
0cc436  add r0,#0x4
0cc438  mov r6,[r0+]
0cc43a  mov r7,[r0+]
0cc43c  mov r8,[r0+]
0cc43e  mov r9,[r0+]
0cc440  rets
*/
