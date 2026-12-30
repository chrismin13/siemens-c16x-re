// cool_thst_ctrl_100ms @ 0a058e  (580 bytes)

/* 100 ms Q2 (task 0x26 0d2992) electrically heated mapped-thermostat controller (states 0xC930 ECT,
   0xC932 RPM 0xE067, VSS 0xF1843 -> P7.7 / 0xFD1E.9); disabled on 1.6 Sigma via 0xF183F/0xF1841=253
   (141.75 C) */

void cool_thst_ctrl_100ms(void)

{
  short sVar1;
  byte bVar2;
  undefined1 uVar3;
  undefined1 uVar4;
  byte bVar5;
  byte bVar6;
  ushort uVar7;
  
  bVar5 = v_ect;
  bVar2 = DAT_00e105;
  bVar6 = DAT_00e105;
  if (bVar5 == bVar6 || bVar5 < bVar2) {
    bVar2 = DAT_00e105;
    uVar7 = lib_sub_sat_u16(bVar2 + 0x40,DAT_0f1842);
    bVar2 = v_ect;
    if (bVar2 < uVar7) {
      v_cool_thst_ect_ofs = DAT_0f183e;
      DAT_00c92e = 0;
    }
  }
  else {
    sVar1 = DAT_00c92e;
    DAT_00c92e = sVar1 + 10;
  }
  uVar7 = DAT_00c92e;
  if (DAT_0f1836 <= uVar7) {
    v_cool_thst_ect_ofs = 0x40;
    DAT_00c92e = 0;
  }
  sVar1 = v_cool_thst_ect_st;
  if (sVar1 == 2) {
    bVar2 = v_ect;
    if (c_cool_thst_ect_mid < bVar2) {
      v_cool_thst_ect_st = 1;
    }
  }
  else if (sVar1 == 1) {
    uVar7 = lib_sub_sat_u16(c_cool_thst_ect_mid + 0x40,DAT_0f1840);
    bVar2 = v_ect;
    if (bVar2 < uVar7) {
      v_cool_thst_ect_st = 2;
    }
    else {
      bVar2 = v_cool_thst_ect_ofs;
      bVar6 = v_ect;
      if ((ushort)c_cool_thst_ect_hi + (ushort)bVar2 < bVar6 + 0x40) {
        v_cool_thst_ect_st = 0;
      }
    }
  }
  else if (sVar1 == 0) {
    bVar2 = v_cool_thst_ect_ofs;
    uVar7 = lib_sub_sat_u16((ushort)c_cool_thst_ect_hi + (ushort)bVar2,DAT_0f1840);
    bVar2 = v_ect;
    if (bVar2 < uVar7) {
      v_cool_thst_ect_st = 1;
    }
  }
  else {
    v_cool_thst_ect_st = 2;
  }
  bVar6 = v_rpm_u8;
  bVar2 = v_cool_thst_rpm_filt;
  bVar5 = DAT_0f1a5e;
  if ((bVar2 <= bVar6) && (bVar5 = DAT_0f1a5f, DAT_0f183a <= bVar6)) {
    bVar5 = 0xff;
  }
  uVar4 = v_cool_thst_rpm_filt;
  uVar3 = v_rpm_u8;
  uVar4 = lib_lerp_u16(uVar4,uVar3,(ushort)bVar5 << 8);
  v_cool_thst_rpm_filt = uVar4;
  sVar1 = v_cool_thst_rpm_st;
  if (sVar1 == 2) {
    uVar7 = v_eng_state_flags;
    if ((uVar7 & 0x100) == 0) {
      v_cool_thst_rpm_st = 1;
    }
  }
  else if (sVar1 == 1) {
    uVar7 = v_eng_state_flags;
    if ((uVar7 & 0x100) == 0) {
      bVar2 = v_cool_thst_rpm_filt;
      if (DAT_0f183d <= bVar2) {
        v_cool_thst_rpm_st = 0;
      }
    }
    else {
      v_cool_thst_rpm_st = 2;
    }
  }
  else if (sVar1 == 0) {
    bVar5 = lib_sub_sat_u8(DAT_0f183d,DAT_0f183b);
    bVar2 = v_cool_thst_rpm_filt;
    bVar6 = v_cool_thst_rpm_filt;
    if (bVar5 != bVar6 && bVar2 <= bVar5) {
      v_cool_thst_rpm_st = 1;
    }
  }
  else {
    v_cool_thst_rpm_st = 1;
  }
  bVar2 = v_vss_kmh;
  if (bVar2 < DAT_0f1843) {
    uVar7 = v_eng_thst_flags;
    v_eng_thst_flags = uVar7 | 0x400;
  }
  else {
    uVar7 = v_eng_thst_flags;
    v_eng_thst_flags = uVar7 & 0xfbff;
  }
  bVar2 = v_cool_thst_rpm_filt;
  if (bVar2 < DAT_0f183a) {
    bVar6 = lib_sub_sat_u8(DAT_0f183a,DAT_0f183c);
    bVar2 = v_cool_thst_rpm_filt;
    if (bVar6 < bVar2) {
      uVar7 = v_eng_thst_flags;
      v_eng_thst_flags = uVar7 | 0x800;
      goto LAB_0a0724;
    }
  }
  uVar7 = v_eng_thst_flags;
  v_eng_thst_flags = uVar7 & 0xf7ff;
LAB_0a0724:
  uVar7 = v_air_charge;
  if (uVar7 < DAT_0f1838) {
    uVar7 = v_eng_thst_flags;
    v_eng_thst_flags = uVar7 | 0x1000;
  }
  else {
    uVar7 = v_eng_thst_flags;
    v_eng_thst_flags = uVar7 & 0xefff;
  }
  uVar7 = DAT_00caa2;
  if ((uVar7 & 0x80) == 0) {
    sVar1 = v_cool_thst_ect_st;
    if (((((sVar1 == 1) && (uVar7 = v_eng_thst_flags, (uVar7 & 0x800) != 0)) &&
         (uVar7 = v_eng_thst_flags, (uVar7 & 0x1000) != 0)) &&
        (uVar7 = v_eng_thst_flags, (uVar7 & 0x400) != 0)) ||
       (((sVar1 = v_cool_thst_ect_st, sVar1 == 0 &&
         (((uVar7 = v_eng_thst_flags, (uVar7 & 0x400) == 0 ||
           (uVar7 = v_eng_thst_flags, (uVar7 & 0x1000) == 0)) ||
          (sVar1 = v_cool_thst_rpm_st, sVar1 != 0)))) ||
        (((sVar1 = v_cool_thst_rpm_st, sVar1 == 1 && (sVar1 = v_cool_thst_ect_st, sVar1 == 2)) ||
         (((uVar7 = DAT_00fdaa, (uVar7 & 0x1000) == 0 ||
           (((uVar7 = DAT_00fd72, (uVar7 & 0x100) != 0 ||
             (uVar7 = v_mon_flags_fd2c, (uVar7 & 0x40) != 0)) ||
            (uVar7 = v_air_maf_fault_flags, (uVar7 & 0x100) != 0)))) ||
          (uVar7 = v_vss_tc_flags, (uVar7 & 0x10) != 0)))))))) {
      uVar7 = v_eng_thst_flags;
      v_eng_thst_flags = uVar7 & 0xfdff;
      uVar7 = CC14IC;
      CC14IC = uVar7 & 0xffbf;
      uVar7 = DAT_00fd9c;
      DAT_00fd9c = uVar7 & 0xf7ff;
      uVar7 = DAT_00fd9c;
      if ((uVar7 & 0x400) == 0) {
        uVar7 = P7;
        P7 = uVar7 & 0xff7f;
      }
    }
    else {
      uVar7 = v_eng_thst_flags;
      v_eng_thst_flags = uVar7 | 0x200;
      uVar7 = DAT_00fd9c;
      DAT_00fd9c = uVar7 | 0x800;
      uVar7 = DAT_00fd9c;
      if ((uVar7 & 0x400) == 0) {
        uVar7 = P7;
        P7 = uVar7 | 0x80;
      }
      uVar7 = CC14IC;
      CC14IC = uVar7 & 0xff7f;
      uVar7 = CC14IC;
      CC14IC = uVar7 | 0x40;
    }
  }
  else {
    sVar1 = DAT_00cad6;
    if (sVar1 == 0) {
      uVar7 = v_eng_thst_flags;
      v_eng_thst_flags = uVar7 & 0xfdff;
      uVar7 = CC14IC;
      CC14IC = uVar7 & 0xffbf;
      uVar7 = DAT_00fd9c;
      DAT_00fd9c = uVar7 & 0xf7ff;
      uVar7 = DAT_00fd9c;
      if ((uVar7 & 0x400) == 0) {
        uVar7 = P7;
        P7 = uVar7 & 0xff7f;
      }
    }
    else {
      uVar7 = v_eng_thst_flags;
      v_eng_thst_flags = uVar7 | 0x200;
      uVar7 = DAT_00fd9c;
      DAT_00fd9c = uVar7 | 0x800;
      uVar7 = DAT_00fd9c;
      if ((uVar7 & 0x400) == 0) {
        uVar7 = P7;
        P7 = uVar7 | 0x80;
      }
      uVar7 = CC14IC;
      CC14IC = uVar7 & 0xff7f;
      uVar7 = CC14IC;
      CC14IC = uVar7 | 0x40;
    }
  }
  return;
}


/* ---- disassembly ----
0a058e  mov [-r0],r6
0a0590  movb RL4,0xe30e
0a0594  cmpb RL4,0xe105
0a0598  jmpr cc_ULE,0x0a05a2
0a059a  mov r4,#0xa
0a059c  add 0xc92e,r4
0a05a0  jmpr cc_UC,0x0a05c6
0a05a2  LAB_0a05a2: movbz r12,0xe105
0a05a6  add r12,#0x40
0a05aa  movbz r13,0x1842
0a05ae  calls 0x09909e
0a05b2  movbz r5,0xe30e
0a05b6  cmp r5,r4
0a05b8  jmpr cc_NC,0x0a05c6
0a05ba  movb RL4,0x183e
0a05be  movb 0xe068,RL4
0a05c2  mov 0xc92e,0xff1c
0a05c6  LAB_0a05c6: mov r4,0xc92e
0a05ca  cmp r4,0x1836
0a05ce  jmpr cc_C,0x0a05dc
0a05d0  movb RL4,#0x40
0a05d4  movb 0xe068,RL4
0a05d8  mov 0xc92e,0xff1c
0a05dc  LAB_0a05dc: mov r4,0xc930
0a05e0  cmp r4,#0x2
0a05e2  jmpr cc_EQ,0x0a05ee
0a05e4  cmp r4,#0x1
0a05e6  jmpr cc_EQ,0x0a0600
0a05e8  cmp r4,#0x0
0a05ea  jmpr cc_EQ,0x0a063c
0a05ec  jmpr cc_UC,0x0a065e
0a05ee  LAB_0a05ee: movb RL4,0xe30e
0a05f2  cmpb RL4,0x1841
0a05f6  jmpr cc_ULE,0x0a0664
0a05f8  mov r4,#0x1
0a05fa  mov 0xc930,r4
0a05fe  jmpr cc_UC,0x0a0664
0a0600  LAB_0a0600: movbz r12,0x1841
0a0604  add r12,#0x40
0a0608  movbz r13,0x1840
0a060c  calls 0x09909e
0a0610  movbz r5,0xe30e
0a0614  cmp r5,r4
0a0616  jmpr cc_NC,0x0a0620
0a0618  mov r4,#0x2
0a061a  mov 0xc930,r4
0a061e  jmpr cc_UC,0x0a0664
0a0620  LAB_0a0620: movbz r4,0x183f
0a0624  movbz r5,0xe068
0a0628  add r4,r5
0a062a  movbz r5,0xe30e
0a062e  add r5,#0x40
0a0632  cmp r5,r4
0a0634  jmpr cc_ULE,0x0a0664
0a0636  mov 0xc930,0xff1c
0a063a  jmpr cc_UC,0x0a0664
0a063c  LAB_0a063c: movbz r12,0x183f
0a0640  movbz r4,0xe068
0a0644  add r12,r4
0a0646  movbz r13,0x1840
0a064a  calls 0x09909e
0a064e  movbz r5,0xe30e
0a0652  cmp r5,r4
0a0654  jmpr cc_NC,0x0a0664
0a0656  mov r4,#0x1
0a0658  mov 0xc930,r4
0a065c  jmpr cc_UC,0x0a0664
0a065e  LAB_0a065e: mov r4,#0x2
0a0660  mov 0xc930,r4
0a0664  LAB_0a0664: movb RL4,0xe2c0
0a0668  cmpb RL4,0xe067
0a066c  jmpr cc_C,0x0a0680
0a066e  cmpb RL4,0x183a
0a0672  jmpr cc_C,0x0a067a
0a0674  movb RL6,#0xff
0a0678  jmpr cc_UC,0x0a0684
0a067a  LAB_0a067a: movb RL6,0x1a5f
0a067e  jmpr cc_UC,0x0a0684
0a0680  LAB_0a0680: movb RL6,0x1a5e
0a0684  LAB_0a0684: movbz r12,0xe067
0a0688  movbz r13,0xe2c0
0a068c  movbz r14,RL6
0a068e  shl r14,#0x8
0a0690  calls 0x098580
0a0694  movb 0xe067,RL4
0a0698  mov r4,0xc932
0a069c  cmp r4,#0x2
0a069e  jmpr cc_EQ,0x0a06aa
0a06a0  cmp r4,#0x1
0a06a2  jmpr cc_EQ,0x0a06b6
0a06a4  cmp r4,#0x0
0a06a6  jmpr cc_EQ,0x0a06d2
0a06a8  jmpr cc_UC,0x0a06ec
0a06aa  LAB_0a06aa: jb 0xfd30.0x8,0x0a06f2
0a06ae  mov r4,#0x1
0a06b0  mov 0xc932,r4
0a06b4  jmpr cc_UC,0x0a06f2
0a06b6  LAB_0a06b6: jnb 0xfd30.0x8,0x0a06c2
0a06ba  mov r4,#0x2
0a06bc  mov 0xc932,r4
0a06c0  jmpr cc_UC,0x0a06f2
0a06c2  LAB_0a06c2: movb RL4,0xe067
0a06c6  cmpb RL4,0x183d
0a06ca  jmpr cc_C,0x0a06f2
0a06cc  mov 0xc932,0xff1c
0a06d0  jmpr cc_UC,0x0a06f2
0a06d2  LAB_0a06d2: movbz r12,0x183d
0a06d6  movbz r13,0x183b
0a06da  calls 0x099064
0a06de  cmpb RL4,0xe067
0a06e2  jmpr cc_ULE,0x0a06f2
0a06e4  mov r4,#0x1
0a06e6  mov 0xc932,r4
0a06ea  jmpr cc_UC,0x0a06f2
0a06ec  LAB_0a06ec: mov r4,#0x1
0a06ee  mov 0xc932,r4
0a06f2  LAB_0a06f2: movb RL4,0xe39e
0a06f6  cmpb RL4,0x1843
0a06fa  jmpr cc_NC,0x0a0700
0a06fc  bset 0xfd1e.0xa
0a06fe  jmpr cc_UC,0x0a0702
0a0700  LAB_0a0700: bclr 0xfd1e.0xa
0a0702  LAB_0a0702: movb RL4,0xe067
0a0706  cmpb RL4,0x183a
0a070a  jmpr cc_NC,0x0a0722
0a070c  movbz r12,0x183a
0a0710  movbz r13,0x183c
0a0714  calls 0x099064
0a0718  cmpb RL4,0xe067
0a071c  jmpr cc_NC,0x0a0722
0a071e  bset 0xfd1e.0xb
0a0720  jmpr cc_UC,0x0a0724
0a0722  LAB_0a0722: bclr 0xfd1e.0xb
0a0724  LAB_0a0724: mov r4,0xd046
0a0728  cmp r4,0x1838
0a072c  jmpr cc_NC,0x0a0732
0a072e  bset 0xfd1e.0xc
0a0730  jmpr cc_UC,0x0a0734
0a0732  LAB_0a0732: bclr 0xfd1e.0xc
0a0734  LAB_0a0734: mov r4,0xcaa2
0a0738  jb r4.0x7,0x0a07aa
0a073c  mov r5,0xc930
0a0740  cmp r5,#0x1
0a0742  jmpr cc_NE,0x0a0750
0a0744  jnb 0xfd1e.0xb,0x0a0750
0a0748  jnb 0xfd1e.0xc,0x0a0750
0a074c  jb 0xfd1e.0xa,0x0a078c
0a0750  LAB_0a0750: mov r4,0xc930
0a0754  cmp r4,#0x0
0a0756  jmpr cc_NE,0x0a0768
0a0758  jnb 0xfd1e.0xa,0x0a078c
0a075c  jnb 0xfd1e.0xc,0x0a078c
0a0760  mov r5,0xc932
0a0764  cmp r5,#0x0
0a0766  jmpr cc_NE,0x0a078c
0a0768  LAB_0a0768: mov r4,0xc932
0a076c  cmp r4,#0x1
0a076e  jmpr cc_NE,0x0a0778
0a0770  mov r5,0xc930
0a0774  cmp r5,#0x2
0a0776  jmpr cc_EQ,0x0a078c
0a0778  LAB_0a0778: jnb 0xfdaa.0xc,0x0a078c
0a077c  jb 0xfd72.0x8,0x0a078c
0a0780  jb 0xfd2c.0x6,0x0a078c
0a0784  jb 0xfd50.0x8,0x0a078c
0a0788  jnb 0xfd8c.0x4,0x0a079a
0a078c  LAB_0a078c: bclr 0xfd1e.0x9
0a078e  bclr 0xff94.0x6
0a0790  bclr 0xfd9c.0xb
0a0792  jb 0xfd9c.0xa,0x0a07ce
0a0796  bclr 0xffd0.0x7
0a0798  jmpr cc_UC,0x0a07ce
0a079a  LAB_0a079a: bset 0xfd1e.0x9
0a079c  bset 0xfd9c.0xb
0a079e  jb 0xfd9c.0xa,0x0a07a4
0a07a2  bset 0xffd0.0x7
0a07a4  LAB_0a07a4: bclr 0xff94.0x7
0a07a6  bset 0xff94.0x6
0a07a8  jmpr cc_UC,0x0a07ce
0a07aa  LAB_0a07aa: mov r4,0xcad6
0a07ae  cmp r4,#0x0
0a07b0  jmpr cc_EQ,0x0a07c2
0a07b2  bset 0xfd1e.0x9
0a07b4  bset 0xfd9c.0xb
0a07b6  jb 0xfd9c.0xa,0x0a07bc
0a07ba  bset 0xffd0.0x7
0a07bc  LAB_0a07bc: bclr 0xff94.0x7
0a07be  bset 0xff94.0x6
0a07c0  jmpr cc_UC,0x0a07ce
0a07c2  LAB_0a07c2: bclr 0xfd1e.0x9
0a07c4  bclr 0xff94.0x6
0a07c6  bclr 0xfd9c.0xb
0a07c8  jb 0xfd9c.0xa,0x0a07ce
0a07cc  bclr 0xffd0.0x7
0a07ce  LAB_0a07ce: mov r6,[r0+]
0a07d0  rets
*/
