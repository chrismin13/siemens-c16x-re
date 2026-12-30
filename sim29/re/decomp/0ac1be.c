// cool_thst_target_1s @ 0ac1be  (552 bytes)

/* 1 s thermal task (0x33): computes target ECT & mode request bits 0xFD2E.0..5 from
   ambient/IAT/baro/RPM/load maps 91f6a/91f76/91f7e/91f86/91f8e/91f96 */

void cool_thst_target_1s(void)

{
  byte bVar1;
  ushort uVar2;
  undefined2 uVar3;
  char cVar4;
  undefined1 uVar5;
  byte bVar6;
  char cVar7;
  char cVar8;
  byte bVar9;
  undefined1 uVar10;
  ushort uVar11;
  short sVar12;
  
  uVar2 = v_thst_fpump_flags;
  if ((uVar2 & 8) == 0) {
    bVar6 = lib_sub_sat_u8(DAT_0f1f52,DAT_0f1f45);
    bVar1 = v_ect;
    bVar9 = v_ect;
    if (bVar6 == bVar9 || bVar6 < bVar1) {
      bVar6 = lib_sub_sat_u8(DAT_0f2028,DAT_0f201f);
      bVar1 = DAT_00e2d4;
      bVar9 = DAT_00e2d4;
      if (bVar6 == bVar9 || bVar6 < bVar1) {
        cVar7 = lib_add_u8_s8_sat_s8(DAT_0f1f3b,(short)DAT_0f1f3c);
        cVar8 = DAT_00e104;
        cVar4 = DAT_00e104;
        if ((char)(cVar7 - cVar4) < '\0' == SBORROW1(cVar7,cVar8)) goto LAB_0ac220;
      }
    }
    uVar2 = v_thst_fpump_flags;
    v_thst_fpump_flags = uVar2 | 8;
  }
  else {
    bVar1 = v_ect;
    if (((DAT_0f1f52 < bVar1) && (bVar1 = DAT_00e2d4, DAT_0f2028 < bVar1)) &&
       (cVar8 = DAT_00e104, cVar8 < DAT_0f1f3c)) {
      uVar2 = v_thst_fpump_flags;
      v_thst_fpump_flags = uVar2 & 0xfff7;
    }
  }
LAB_0ac220:
  uVar2 = v_thst_fpump_flags;
  if ((uVar2 & 0x10) == 0) {
    bVar1 = v_ect;
    if (((bVar1 <= DAT_0f1f4a) && (bVar1 = DAT_00e2d4, bVar1 <= DAT_0f2022)) &&
       ((bVar1 = v_iat, bVar1 <= DAT_0f2008 && (uVar2 = v_air_p_ambient, DAT_0f1806 <= uVar2)))) {
      cVar7 = lib_sub_s8_u8_sat_s8((short)DAT_0f1f3e,DAT_0f1f3b);
      cVar8 = DAT_00e104;
      cVar4 = DAT_00e104;
      if (cVar7 == cVar4 || (char)(cVar7 - cVar4) < '\0' != SBORROW1(cVar7,cVar8)) goto LAB_0ac2b6;
    }
    uVar2 = v_thst_fpump_flags;
    v_thst_fpump_flags = uVar2 | 0x10;
  }
  else {
    bVar6 = lib_sub_sat_u8(DAT_0f1f4a,DAT_0f1f45);
    bVar1 = v_ect;
    bVar9 = v_ect;
    if (bVar6 != bVar9 && bVar1 <= bVar6) {
      bVar6 = lib_sub_sat_u8(DAT_0f2022,DAT_0f201f);
      bVar1 = DAT_00e2d4;
      bVar9 = DAT_00e2d4;
      if (bVar6 != bVar9 && bVar1 <= bVar6) {
        bVar6 = lib_sub_sat_u8(DAT_0f2008,DAT_0f2003);
        bVar1 = v_iat;
        bVar9 = v_iat;
        if (bVar6 != bVar9 && bVar1 <= bVar6) {
          uVar11 = lib_add_sat_u16(DAT_0f1806,DAT_0f17fc);
          uVar2 = v_air_p_ambient;
          if ((uVar11 < uVar2) && (cVar8 = DAT_00e104, DAT_0f1f3e < cVar8)) {
            uVar2 = v_thst_fpump_flags;
            v_thst_fpump_flags = uVar2 & 0xffef;
          }
        }
      }
    }
  }
LAB_0ac2b6:
  uVar2 = v_thst_fpump_flags;
  if (((uVar2 & 8) == 0) && (uVar2 = v_thst_fpump_flags, (uVar2 & 0x10) == 0)) {
    uVar2 = v_thst_fpump_flags;
    v_thst_fpump_flags = uVar2 | 0x20;
  }
  else {
    uVar2 = v_thst_fpump_flags;
    v_thst_fpump_flags = uVar2 & 0xffdf;
  }
  uVar2 = DAT_00fd72;
  if ((((uVar2 & 0x100) == 0) && (uVar2 = v_thst_fpump_flags, (uVar2 & 2) == 0)) &&
     (uVar2 = v_thst_fpump_flags, (uVar2 & 1) == 0)) {
    uVar2 = v_thst_fpump_flags;
    v_thst_fpump_flags = uVar2 & 0xfffb;
  }
  else {
    uVar2 = v_thst_fpump_flags;
    v_thst_fpump_flags = uVar2 | 4;
  }
  uVar2 = v_fan_flags_fd26;
  if (((uVar2 & 0x10) == 0) && (uVar2 = v_fan_flags_fd26, (uVar2 & 0x20) == 0)) {
    uVar2 = v_thst_fpump_flags;
    v_thst_fpump_flags = uVar2 & 0xffbf;
  }
  else {
    uVar2 = v_thst_fpump_flags;
    v_thst_fpump_flags = uVar2 | 0x40;
  }
  uVar10 = v_amb_temp;
  cVar8 = lib_mul_u8_u16_shr8_sat(uVar10,0xc0);
  bVar1 = cVar8 + 2;
  bVar9 = DAT_00e10f;
  if (bVar1 < bVar9) {
    uVar10 = DAT_00e10f;
    bVar9 = lib_sub_sat_u8(uVar10,DAT_0f1f1c);
    if (bVar1 < bVar9) {
      DAT_00e10f = bVar1;
    }
  }
  else {
    DAT_00e10f = bVar1;
  }
  bVar1 = DAT_00e110;
  cVar8 = v_knk_avg_ret;
  sVar12 = lib_mul_s16_u8_shr8((short)cVar8 - (bVar1 - 0x80),DAT_0f19f0);
  bVar1 = DAT_00e110;
  sVar12 = sVar12 + -0x80 + (ushort)bVar1;
  if (sVar12 < -0x7f) {
    DAT_00e110 = 0;
  }
  else if (sVar12 < 0) {
    DAT_00e110 = (char)sVar12 + -0x80;
  }
  else {
    DAT_00e110 = 0x80;
  }
  uVar10 = DAT_00e10f;
  uVar10 = lib_step1d_u8_x8(0x5f7e,uVar10);
  DAT_00e10d = uVar10;
  uVar5 = v_rpm_u8;
  uVar10 = v_tq_gear_act;
  bVar9 = lib_step2d_u8_x8y8(0x5f6a,uVar5,uVar10);
  uVar10 = DAT_00e10f;
  uVar10 = lib_step1d_u8_x8(0x5f76,uVar10);
  DAT_00e10e = uVar10;
  bVar1 = DAT_00e10e;
  if (bVar9 < bVar1) {
    DAT_00e10e = bVar9;
  }
  uVar10 = DAT_00e110;
  bVar9 = lib_map1d_u8_x8(0x5f86,uVar10);
  bVar1 = DAT_00e10e;
  if (bVar9 < bVar1) {
    DAT_00e10e = bVar9;
  }
  uVar10 = v_pedal_u8;
  bVar9 = lib_step1d_u8_x8(0x5f8e,uVar10);
  bVar1 = DAT_00e10e;
  if (bVar9 < bVar1) {
    DAT_00e10e = bVar9;
  }
  uVar3 = v_air_p_ambient;
  bVar9 = lib_map1d_u8_x16(0x5f96,uVar3);
  bVar1 = DAT_00e10e;
  if (bVar9 < bVar1) {
    DAT_00e10e = bVar9;
  }
  return;
}


/* ---- disassembly ----
0ac1be  mov [-r0],r9
0ac1c0  mov [-r0],r6
0ac1c2  jnb 0xfd2e.0x3,0x0ac1e8
0ac1c6  movb RL4,0xe30e
0ac1ca  cmpb RL4,0x1f52
0ac1ce  jmpr cc_ULE,0x0ac220
0ac1d0  movb RL5,0xe2d4
0ac1d4  cmpb RL5,0x2028
0ac1d8  jmpr cc_ULE,0x0ac220
0ac1da  movb RL3,0xe104
0ac1de  cmpb RL3,0x1f3c
0ac1e2  jmpr cc_SGE,0x0ac220
0ac1e4  bclr 0xfd2e.0x3
0ac1e6  jmpr cc_UC,0x0ac220
0ac1e8  LAB_0ac1e8: movbz r12,0x1f52
0ac1ec  movbz r13,0x1f45
0ac1f0  calls 0x099064
0ac1f4  cmpb RL4,0xe30e
0ac1f8  jmpr cc_UGT,0x0ac21e
0ac1fa  movbz r12,0x2028
0ac1fe  movbz r13,0x201f
0ac202  calls 0x099064
0ac206  cmpb RL4,0xe2d4
0ac20a  jmpr cc_UGT,0x0ac21e
0ac20c  movbz r12,0x1f3b
0ac210  movbs r13,0x1f3c
0ac214  calls 0x0984a0
0ac218  cmpb RL4,0xe104
0ac21c  jmpr cc_SGE,0x0ac220
0ac21e  LAB_0ac21e: bset 0xfd2e.0x3
0ac220  LAB_0ac220: jnb 0xfd2e.0x4,0x0ac27a
0ac224  movbz r12,0x1f4a
0ac228  movbz r13,0x1f45
0ac22c  calls 0x099064
0ac230  cmpb RL4,0xe30e
0ac234  jmpr cc_ULE,0x0ac2b6
0ac236  movbz r12,0x2022
0ac23a  movbz r13,0x201f
0ac23e  calls 0x099064
0ac242  cmpb RL4,0xe2d4
0ac246  jmpr cc_ULE,0x0ac2b6
0ac248  movbz r12,0x2008
0ac24c  movbz r13,0x2003
0ac250  calls 0x099064
0ac254  cmpb RL4,0xe311
0ac258  jmpr cc_ULE,0x0ac2b6
0ac25a  mov r12,0x1806
0ac25e  mov r13,0x17fc
0ac262  calls 0x09854e
0ac266  cmp r4,0xd0d8
0ac26a  jmpr cc_NC,0x0ac2b6
0ac26c  movb RL4,0xe104
0ac270  cmpb RL4,0x1f3e
0ac274  jmpr cc_SLE,0x0ac2b6
0ac276  bclr 0xfd2e.0x4
0ac278  jmpr cc_UC,0x0ac2b6
0ac27a  LAB_0ac27a: movb RL4,0xe30e
0ac27e  cmpb RL4,0x1f4a
0ac282  jmpr cc_UGT,0x0ac2b4
0ac284  movb RL5,0xe2d4
0ac288  cmpb RL5,0x2022
0ac28c  jmpr cc_UGT,0x0ac2b4
0ac28e  movb RL3,0xe311
0ac292  cmpb RL3,0x2008
0ac296  jmpr cc_UGT,0x0ac2b4
0ac298  mov r4,0xd0d8
0ac29c  cmp r4,0x1806
0ac2a0  jmpr cc_C,0x0ac2b4
0ac2a2  movbs r12,0x1f3e
0ac2a6  movbz r13,0x1f3b
0ac2aa  calls 0x09908c
0ac2ae  cmpb RL4,0xe104
0ac2b2  jmpr cc_SLE,0x0ac2b6
0ac2b4  LAB_0ac2b4: bset 0xfd2e.0x4
0ac2b6  LAB_0ac2b6: jb 0xfd2e.0x3,0x0ac2c2
0ac2ba  jb 0xfd2e.0x4,0x0ac2c2
0ac2be  bset 0xfd2e.0x5
0ac2c0  jmpr cc_UC,0x0ac2c4
0ac2c2  LAB_0ac2c2: bclr 0xfd2e.0x5
0ac2c4  LAB_0ac2c4: jb 0xfd72.0x8,0x0ac2d4
0ac2c8  jb 0xfd2e.0x1,0x0ac2d4
0ac2cc  jb 0xfd2e.0x0,0x0ac2d4
0ac2d0  bclr 0xfd2e.0x2
0ac2d2  jmpr cc_UC,0x0ac2d6
0ac2d4  LAB_0ac2d4: bset 0xfd2e.0x2
0ac2d6  LAB_0ac2d6: jb 0xfd26.0x4,0x0ac2de
0ac2da  jnb 0xfd26.0x5,0x0ac2e2
0ac2de  LAB_0ac2de: bset 0xfd2e.0x6
0ac2e0  jmpr cc_UC,0x0ac2e4
0ac2e2  LAB_0ac2e2: bclr 0xfd2e.0x6
0ac2e4  LAB_0ac2e4: movbz r12,0xe02f
0ac2e8  mov r13,#0xc0
0ac2ec  calls 0x098c96
0ac2f0  movb RL6,RL4
0ac2f2  addb RL6,#0x2
0ac2f4  cmpb RL6,0xe10f
0ac2f8  jmpr cc_C,0x0ac300
0ac2fa  movb 0xe10f,RL6
0ac2fe  jmpr cc_UC,0x0ac314
0ac300  LAB_0ac300: movbz r12,0xe10f
0ac304  movbz r13,0x1f1c
0ac308  calls 0x099064
0ac30c  cmpb RL6,RL4
0ac30e  jmpr cc_NC,0x0ac314
0ac310  movb 0xe10f,RL6
0ac314  LAB_0ac314: movbz r4,0xe110
0ac318  sub r4,#0x80
0ac31c  movbs r9,0xe1fe
0ac320  sub r9,r4
0ac322  mov r12,r9
0ac324  movbz r13,0x19f0
0ac328  calls 0x098e22
0ac32c  sub r4,#0x80
0ac330  movbz r5,0xe110
0ac334  add r4,r5
0ac336  mov r9,r4
0ac338  cmp r9,#0xff80
0ac33c  jmpr cc_SGT,0x0ac344
0ac33e  movb 0xe110,0xff1c
0ac342  jmpr cc_UC,0x0ac35c
0ac344  LAB_0ac344: cmp r9,#0x0
0ac346  jmpr cc_SLT,0x0ac352
0ac348  movb RL4,#0x80
0ac34c  movb 0xe110,RL4
0ac350  jmpr cc_UC,0x0ac35c
0ac352  LAB_0ac352: mov r4,r9
0ac354  sub r4,#0x80
0ac358  movb 0xe110,RL4
0ac35c  LAB_0ac35c: mov r12,#0x5f7e
0ac360  movbz r13,0xe10f
0ac364  calls 0x09836c
0ac368  movb 0xe10d,RL4
0ac36c  mov r12,#0x5f6a
0ac370  movbz r13,0xe2c0
0ac374  movbz r14,0xe013
0ac378  calls 0x0983a4
0ac37c  movb RL6,RL4
0ac37e  mov r12,#0x5f76
0ac382  movbz r13,0xe10f
0ac386  calls 0x09836c
0ac38a  movb 0xe10e,RL4
0ac38e  cmpb RL6,0xe10e
0ac392  jmpr cc_NC,0x0ac398
0ac394  movb 0xe10e,RL6
0ac398  LAB_0ac398: mov r12,#0x5f86
0ac39c  movbz r13,0xe110
0ac3a0  calls 0x0979ca
0ac3a4  movb RL6,RL4
0ac3a6  cmpb RL6,0xe10e
0ac3aa  jmpr cc_NC,0x0ac3b0
0ac3ac  movb 0xe10e,RL6
0ac3b0  LAB_0ac3b0: mov r12,#0x5f8e
0ac3b4  movbz r13,0xe2d7
0ac3b8  calls 0x09836c
0ac3bc  movb RL6,RL4
0ac3be  cmpb RL6,0xe10e
0ac3c2  jmpr cc_NC,0x0ac3c8
0ac3c4  movb 0xe10e,RL6
0ac3c8  LAB_0ac3c8: mov r12,#0x5f96
0ac3cc  mov r13,0xd0d8
0ac3d0  calls 0x098116
0ac3d4  movb RL6,RL4
0ac3d6  cmpb RL6,0xe10e
0ac3da  jmpr cc_NC,0x0ac3e0
0ac3dc  movb 0xe10e,RL6
0ac3e0  LAB_0ac3e0: mov r6,[r0+]
0ac3e2  mov r9,[r0+]
0ac3e4  rets
*/
