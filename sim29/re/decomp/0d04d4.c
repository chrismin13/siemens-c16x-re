// sens_pedal_diag_10ms @ 0d04d4  (1086 bytes)

/* WARNING: Removing unreachable block (ram,0x0d08b0) */
/* WARNING: Removing unreachable block (ram,0x0d08bc) */
/* WARNING: Removing unreachable block (ram,0x0d08c2) */
/* WARNING: Removing unreachable block (ram,0x0d08b8) */
/* WARNING: Removing unreachable block (ram,0x0d084c) */
/* WARNING: Removing unreachable block (ram,0x0d0858) */
/* WARNING: Removing unreachable block (ram,0x0d085e) */
/* WARNING: Removing unreachable block (ram,0x0d0854) */
/* WARNING: Removing unreachable block (ram,0x0d07e8) */
/* WARNING: Removing unreachable block (ram,0x0d07f4) */
/* WARNING: Removing unreachable block (ram,0x0d07fa) */
/* WARNING: Removing unreachable block (ram,0x0d07f0) */
/* WARNING: Removing unreachable block (ram,0x0d0784) */
/* WARNING: Removing unreachable block (ram,0x0d0790) */
/* WARNING: Removing unreachable block (ram,0x0d0796) */
/* WARNING: Removing unreachable block (ram,0x0d078c) */
/* WARNING: Removing unreachable block (ram,0x0d0720) */
/* WARNING: Removing unreachable block (ram,0x0d072c) */
/* WARNING: Removing unreachable block (ram,0x0d0732) */
/* WARNING: Removing unreachable block (ram,0x0d0728) */
/* WARNING: Removing unreachable block (ram,0x0d06bc) */
/* WARNING: Removing unreachable block (ram,0x0d06c8) */
/* WARNING: Removing unreachable block (ram,0x0d06ce) */
/* WARNING: Removing unreachable block (ram,0x0d06c4) */
/* WARNING: Removing unreachable block (ram,0x0d06d0) */
/* WARNING: Removing unreachable block (ram,0x0d06d6) */
/* WARNING: Removing unreachable block (ram,0x0d06f4) */
/* WARNING: Removing unreachable block (ram,0x0d0734) */
/* WARNING: Removing unreachable block (ram,0x0d073a) */
/* WARNING: Removing unreachable block (ram,0x0d0758) */
/* WARNING: Removing unreachable block (ram,0x0d0798) */
/* WARNING: Removing unreachable block (ram,0x0d079e) */
/* WARNING: Removing unreachable block (ram,0x0d07bc) */
/* WARNING: Removing unreachable block (ram,0x0d07fc) */
/* WARNING: Removing unreachable block (ram,0x0d0802) */
/* WARNING: Removing unreachable block (ram,0x0d0820) */
/* WARNING: Removing unreachable block (ram,0x0d0860) */
/* WARNING: Removing unreachable block (ram,0x0d0866) */
/* WARNING: Removing unreachable block (ram,0x0d0884) */
/* WARNING: Removing unreachable block (ram,0x0d08c4) */
/* WARNING: Removing unreachable block (ram,0x0d08ca) */
/* WARNING: Removing unreachable block (ram,0x0d08e8) */
/* Task 0x15 (10 ms): orchestrates all 6 APP/brake diagnostics (0d117e, 0d0a44 DTC 0x2D, 0d0b1c DTC
   0x2C, 0d0bf4 DTC 0x2B, 0d0cda DTC 0x2F, 0d0e82 DTC 0x2E, 0d0fc2 DTC 0x2A), updates redundant
   fault latches 0xFDFE.7..9 & 0xE7BE..C3, maintains 5-sample slew histories 0xD228..3A */

ushort sens_pedal_diag_10ms(void)

{
  undefined2 uVar1;
  byte bVar2;
  ushort uVar3;
  ushort uVar4;
  bool bVar5;
  undefined2 uVar6;
  ushort uVar7;
  
  uVar7 = DAT_00fdaa;
  if (((uVar7 & 0x1000) == 0) || (bVar2 = v_rpm_u8, bVar2 < DAT_0f1d03)) {
    *(ushort *)((uint3)(DAT_0924d4 & 0x3fff) + 0xf0000) =
         *(ushort *)((uint3)(DAT_0924d4 & 0x3fff) + 0xf0000) & 0xffef;
    uVar7 = PSW;
    uVar3 = PSW;
    PSW = uVar3 & 0xffbf | ((uVar7 & 8) >> 3 ^ 1) << 6;
    uVar3 = PSW;
    uVar7 = v_pedal_flags_a;
    v_pedal_flags_a = uVar7 & 0xf7ff | ((uVar3 & 0x40) >> 6) << 0xb;
    *(ushort *)((uint3)(DAT_0924de & 0x3fff) + 0xf0000) =
         *(ushort *)((uint3)(DAT_0924de & 0x3fff) + 0xf0000) & 0xffef;
    uVar7 = PSW;
    uVar3 = PSW;
    PSW = uVar3 & 0xffbf | ((uVar7 & 8) >> 3 ^ 1) << 6;
    uVar3 = PSW;
    uVar7 = v_pedal_flags_a;
    v_pedal_flags_a = uVar7 & 0xfbff | ((uVar3 & 0x40) >> 6) << 10;
    *(ushort *)((uint3)(DAT_0924ca & 0x3fff) + 0xf0000) =
         *(ushort *)((uint3)(DAT_0924ca & 0x3fff) + 0xf0000) & 0xffef;
    uVar7 = PSW;
    uVar3 = PSW;
    PSW = uVar3 & 0xffbf | ((uVar7 & 8) >> 3 ^ 1) << 6;
    uVar3 = PSW;
    uVar7 = v_pedal_flags_a;
    v_pedal_flags_a = uVar7 & 0xefff | ((uVar3 & 0x40) >> 6) << 0xc;
    *(ushort *)((uint3)((ushort)PTR_DAT_0924f2 & 0x3fff) + 0xf0000) =
         *(ushort *)((uint3)((ushort)PTR_DAT_0924f2 & 0x3fff) + 0xf0000) & 0xffef;
    uVar7 = PSW;
    uVar3 = PSW;
    PSW = uVar3 & 0xffbf | ((uVar7 & 8) >> 3 ^ 1) << 6;
    uVar3 = PSW;
    uVar7 = v_pedal_flags_a;
    v_pedal_flags_a = uVar7 & 0xdfff | ((uVar3 & 0x40) >> 6) << 0xd;
    *(ushort *)((uint3)((ushort)PTR_DAT_0924e8 & 0x3fff) + 0xf0000) =
         *(ushort *)((uint3)((ushort)PTR_DAT_0924e8 & 0x3fff) + 0xf0000) & 0xffef;
    uVar7 = PSW;
    uVar3 = PSW;
    PSW = uVar3 & 0xffbf | ((uVar7 & 8) >> 3 ^ 1) << 6;
    uVar3 = PSW;
    uVar7 = v_pedal_flags_a;
    v_pedal_flags_a = uVar7 & 0xbfff | ((uVar3 & 0x40) >> 6) << 0xe;
    *(ushort *)((uint3)((ushort)PTR_DAT_0924c0 & 0x3fff) + 0xf0000) =
         *(ushort *)((uint3)((ushort)PTR_DAT_0924c0 & 0x3fff) + 0xf0000) & 0xffef;
    uVar7 = *(ushort *)((uint3)((ushort)PTR_DAT_0924c0 & 0x3fff) + 0xf0000) >> 8 & 1;
    uVar6 = PSW;
    uVar3 = PSW;
    uVar4 = PSW;
    PSW = uVar4 & 0xffbf | ((uVar3 & 8) >> 3 ^ 1) << 6;
    uVar6 = v_pedal_flags_a;
    uVar4 = PSW;
    uVar3 = v_pedal_flags_a;
    v_pedal_flags_a = uVar3 & 0x7fff | ((uVar4 & 0x40) >> 6) << 0xf;
    uVar3 = v_pedal_flags_b;
    v_pedal_flags_b = uVar3 & 0xdfff;
    uVar3 = v_pedal_flags_b;
    v_pedal_flags_b = uVar3 & 0xf7ff;
    uVar3 = v_pedal_flags_b;
    v_pedal_flags_b = uVar3 & 0xefff;
    uVar3 = v_pedal_flags_b;
    v_pedal_flags_b = uVar3 & 0xbfff;
    uVar3 = v_pedal_flags_b;
    v_pedal_flags_b = uVar3 & 0x7fff;
  }
  else {
    sens_pedal_brk_fault_upd();
    sens_app1_freq_diag();
    sens_app1_duty_diag();
    sens_app2_range_diag();
    uVar7 = v_pedal_flags_a;
    if (((uVar7 & 0x800) == 0) && (uVar7 = v_pedal_flags_a, (uVar7 & 0x400) == 0)) {
      bVar5 = false;
    }
    else {
      bVar5 = true;
    }
    if ((bVar5) && (uVar7 = v_mon_ped_flags, (uVar7 & 4) == 0)) {
      uVar7 = v_imm_sec_flags;
      v_imm_sec_flags = uVar7 | 0x80;
      v_app1_flt_mirror = 2;
      DAT_00e7bf = 3;
    }
    uVar3 = PSW;
    uVar7 = v_mon_ped_flags;
    v_mon_ped_flags = uVar7 & 0xfffb | ((uVar3 & 8) >> 3 ^ 1) << 2;
    uVar7 = v_pedal_flags_b;
    if (((uVar7 & 0x1000) == 0) && (uVar7 = v_pedal_flags_b, (uVar7 & 0x800) == 0)) {
      uVar7 = PSW;
      PSW = uVar7 & 0xffbf;
    }
    else {
      uVar7 = PSW;
      PSW = uVar7 | 0x40;
    }
    uVar3 = PSW;
    uVar7 = v_mon_ped_flags;
    v_mon_ped_flags = uVar7 & 0xfffe | (uVar3 & 0x40) >> 6;
    uVar7 = v_mon_ped_flags;
    if (((uVar7 & 0x400) == 0) && (uVar7 = v_pedal_flags_a, (uVar7 & 0x1000) == 0)) {
      bVar5 = false;
    }
    else {
      bVar5 = true;
    }
    if ((bVar5) && (uVar7 = v_mon_ped_flags, (uVar7 & 8) == 0)) {
      uVar7 = v_imm_sec_flags;
      v_imm_sec_flags = uVar7 | 0x100;
      v_app2_flt_mirror = 2;
      DAT_00e7c1 = 3;
    }
    uVar6 = v_mon_ped_flags;
    uVar3 = PSW;
    uVar7 = v_mon_ped_flags;
    v_mon_ped_flags = uVar7 & 0xfff7 | ((uVar3 & 8) >> 3 ^ 1) << 3;
    uVar7 = v_mon_ped_flags;
    if (((uVar7 & 0x800) == 0) && (uVar7 = v_pedal_flags_b, (uVar7 & 0x2000) == 0)) {
      uVar7 = PSW;
      PSW = uVar7 & 0xffbf;
    }
    else {
      uVar7 = PSW;
      PSW = uVar7 | 0x40;
    }
    uVar6 = v_mon_ped_flags;
    uVar3 = PSW;
    uVar7 = v_mon_ped_flags;
    v_mon_ped_flags = uVar7 & 0xfffd | ((uVar3 & 0x40) >> 6) << 1;
    uVar7 = v_mon_ped_flags;
    if (((((uVar7 & 0x800) == 0) && (uVar7 = v_imm_sec_flags, (uVar7 & 0x80) == 0)) &&
        (uVar7 = v_imm_sec_flags, (uVar7 & 0x100) == 0)) &&
       ((uVar7 = v_can_rx_flags_a, (uVar7 & 4) != 0 && (uVar7 = DAT_00fd94, (uVar7 & 0x40) != 0))))
    {
      uVar7 = PSW;
      PSW = uVar7 | 0x40;
    }
    else {
      uVar7 = PSW;
      PSW = uVar7 & 0xffbf;
    }
    uVar6 = v_mon_ped_flags;
    uVar3 = PSW;
    uVar7 = v_mon_ped_flags;
    v_mon_ped_flags = uVar7 & 0xff7f | ((uVar3 & 0x40) >> 6) << 7;
    uVar6 = DAT_00d22e;
    DAT_00d230 = uVar6;
    uVar6 = DAT_00d22c;
    DAT_00d22e = uVar6;
    uVar6 = DAT_00d22a;
    DAT_00d22c = uVar6;
    uVar6 = DAT_00d228;
    DAT_00d22a = uVar6;
    uVar6 = v_app1_raw_10b;
    uVar1 = DAT_00d23c;
    uVar6 = lib_absdiff_u16(uVar6,uVar1);
    DAT_00d228 = uVar6;
    DAT_00d224 = uVar6;
    uVar6 = v_app1_raw_10b;
    DAT_00d23c = uVar6;
    uVar6 = DAT_00d238;
    DAT_00d23a = uVar6;
    uVar6 = DAT_00d236;
    DAT_00d238 = uVar6;
    uVar6 = DAT_00d234;
    DAT_00d236 = uVar6;
    uVar6 = DAT_00d232;
    DAT_00d234 = uVar6;
    uVar6 = v_app2_raw_10b;
    uVar1 = DAT_00d23e;
    uVar6 = lib_absdiff_u16(uVar6,uVar1);
    DAT_00d232 = uVar6;
    DAT_00d226 = uVar6;
    uVar6 = v_app2_raw_10b;
    DAT_00d23e = uVar6;
    sens_pedal_corr_stat_diag();
    sens_pedal_corr_dyn_diag();
    uVar7 = v_pedal_flags_a;
    if (((uVar7 & 0x2000) == 0) && (uVar7 = v_pedal_flags_a, (uVar7 & 0x4000) == 0)) {
      bVar5 = false;
    }
    else {
      bVar5 = true;
    }
    if ((bVar5) && (uVar7 = v_mon_ped_flags, (uVar7 & 0x10) == 0)) {
      uVar7 = v_imm_sec_flags;
      v_imm_sec_flags = uVar7 | 0x200;
      v_app_corr_flt_mirror = 2;
      DAT_00e7c3 = 3;
    }
    uVar6 = v_mon_ped_flags;
    uVar3 = PSW;
    uVar7 = v_mon_ped_flags;
    v_mon_ped_flags = uVar7 & 0xffef | ((uVar3 & 8) >> 3 ^ 1) << 4;
    uVar7 = sens_pedal_brk_ovr_diag();
    uVar3 = v_pedal_flags_b;
    if (((((uVar3 & 0x4000) == 0) && (uVar3 = v_pedal_flags_b, (uVar3 & 0x8000) == 0)) &&
        (uVar3 = v_mon_ped_flags, (uVar3 & 1) == 0)) && (uVar3 = v_mon_ped_flags, (uVar3 & 2) == 0))
    {
      uVar3 = PSW;
      PSW = uVar3 & 0xffbf;
    }
    else {
      uVar3 = PSW;
      PSW = uVar3 | 0x40;
    }
    uVar6 = v_pedal_flags_a;
    uVar4 = PSW;
    uVar3 = v_pedal_flags_a;
    v_pedal_flags_a = uVar3 & 0xfeff | ((uVar4 & 0x40) >> 6) << 8;
    uVar3 = v_imm_sec_flags;
    if ((((uVar3 & 0x200) == 0) && (uVar3 = v_imm_sec_flags, (uVar3 & 0x80) == 0)) &&
       (uVar3 = v_imm_sec_flags, (uVar3 & 0x100) == 0)) {
      uVar3 = PSW;
      PSW = uVar3 & 0xffbf;
    }
    else {
      uVar3 = PSW;
      PSW = uVar3 | 0x40;
    }
    uVar6 = v_pedal_flags_a;
    uVar4 = PSW;
    uVar3 = v_pedal_flags_a;
    v_pedal_flags_a = uVar3 & 0xfdff | ((uVar4 & 0x40) >> 6) << 9;
    uVar6 = v_pedal_flags_b;
    uVar3 = v_pedal_flags_a;
    uVar4 = v_pedal_flags_b;
    v_pedal_flags_b = uVar4 & 0xffbf | ((uVar3 & 0x200) >> 9) << 6;
  }
  return uVar7;
}


/* ---- disassembly ----
0d04d4  mov [-r0],r9
0d04d6  mov [-r0],r6
0d04d8  jb 0xfdaa.0xc,0x0d04e0
0d04dc  jmpa cc_UC,0x0d06a8
0d04e0  LAB_0d04e0: movb RL4,0xe2c0
0d04e4  cmpb RL4,0x1d03
0d04e8  jmpa cc_C,0x0d06a8
0d04ec  calls 0x0d117e
0d04f0  calla cc_UC,0x0d0a44
0d04f4  calla cc_UC,0x0d0b1c
0d04f8  calla cc_UC,0x0d0bf4
0d04fc  jb 0xfd60.0xb,0x0d0508
0d0500  jmpr cc_UC,0x0d0502
0d0502  LAB_0d0502: jb 0xfd60.0xa,0x0d0508
0d0506  jmpr cc_UC,0x0d050c
0d0508  LAB_0d0508: movb RL6,#0x1
0d050a  jmpr cc_UC,0x0d050e
0d050c  LAB_0d050c: movb RL6,#0x0
0d050e  LAB_0d050e: cmpb RL6,#0x0
0d0510  jmpr cc_EQ,0x0d0524
0d0512  jb 0xfd64.0x2,0x0d0524
0d0516  bset 0xfdfe.0x7
0d0518  movb RL4,#0x2
0d051a  movb 0xe7be,RL4
0d051e  movb RL5,#0x3
0d0520  movb 0xe7bf,RL5
0d0524  LAB_0d0524: cmpb RL6,#0x0
0d0526  bmovn 0xfd64.0x2,0xff10.0x3
0d052a  jb 0xfd62.0xc,0x0d0536
0d052e  jmpr cc_UC,0x0d0530
0d0530  LAB_0d0530: jb 0xfd62.0xb,0x0d0536
0d0534  jmpr cc_UC,0x0d053a
0d0536  LAB_0d0536: bset 0xff10.0x6
0d0538  jmpr cc_UC,0x0d053c
0d053a  LAB_0d053a: bclr 0xff10.0x6
0d053c  LAB_0d053c: bmov 0xfd64.0x0,0xff10.0x6
0d0540  jb 0xfd64.0xa,0x0d054c
0d0544  jmpr cc_UC,0x0d0546
0d0546  LAB_0d0546: jb 0xfd60.0xc,0x0d054c
0d054a  jmpr cc_UC,0x0d0550
0d054c  LAB_0d054c: movb RL6,#0x1
0d054e  jmpr cc_UC,0x0d0552
0d0550  LAB_0d0550: movb RL6,#0x0
0d0552  LAB_0d0552: cmpb RL6,#0x0
0d0554  jmpr cc_EQ,0x0d0568
0d0556  jb 0xfd64.0x3,0x0d0568
0d055a  bset 0xfdfe.0x8
0d055c  movb RL4,#0x2
0d055e  movb 0xe7c0,RL4
0d0562  movb RL5,#0x3
0d0564  movb 0xe7c1,RL5
0d0568  LAB_0d0568: cmpb RL6,#0x0
0d056a  bmovn 0xfd64.0x3,0xff10.0x3
0d056e  jb 0xfd64.0xb,0x0d057a
0d0572  jmpr cc_UC,0x0d0574
0d0574  LAB_0d0574: jb 0xfd62.0xd,0x0d057a
0d0578  jmpr cc_UC,0x0d057e
0d057a  LAB_0d057a: bset 0xff10.0x6
0d057c  jmpr cc_UC,0x0d0580
0d057e  LAB_0d057e: bclr 0xff10.0x6
0d0580  LAB_0d0580: bmov 0xfd64.0x1,0xff10.0x6
0d0584  jnb 0xfd64.0xb,0x0d058a
0d0588  jmpr cc_UC,0x0d05aa
0d058a  LAB_0d058a: jb 0xfdfe.0x7,0x0d05aa
0d058e  jmpr cc_UC,0x0d0590
0d0590  LAB_0d0590: jb 0xfdfe.0x8,0x0d05aa
0d0594  jmpr cc_UC,0x0d0596
0d0596  LAB_0d0596: mov r4,0xc946
0d059a  jb r4.0x2,0x0d05a0
0d059e  jmpr cc_UC,0x0d05aa
0d05a0  LAB_0d05a0: jnb 0xfd94.0x6,0x0d05aa
0d05a4  jmpr cc_UC,0x0d05a6
0d05a6  LAB_0d05a6: bset 0xff10.0x6
0d05a8  jmpr cc_UC,0x0d05ac
0d05aa  LAB_0d05aa: bclr 0xff10.0x6
0d05ac  LAB_0d05ac: bmov 0xfd64.0x7,0xff10.0x6
0d05b0  mov r4,0xd22e
0d05b4  mov 0xd230,r4
0d05b8  mov r5,0xd22c
0d05bc  mov 0xd22e,r5
0d05c0  mov r2,0xd22a
0d05c4  mov 0xd22c,r2
0d05c8  mov r3,0xd228
0d05cc  mov 0xd22a,r3
0d05d0  mov r12,0xd1fe
0d05d4  mov r13,0xd23c
0d05d8  calls 0x099070
0d05dc  mov 0xd228,r4
0d05e0  mov 0xd224,r4
0d05e4  mov r5,0xd1fe
0d05e8  mov 0xd23c,r5
0d05ec  mov r2,0xd238
0d05f0  mov 0xd23a,r2
0d05f4  mov r3,0xd236
0d05f8  mov 0xd238,r3
0d05fc  mov r1,0xd234
0d0600  mov 0xd236,r1
0d0604  mov r2,0xd232
0d0608  mov 0xd234,r2
0d060c  mov r12,0xd200
0d0610  mov r13,0xd23e
0d0614  calls 0x099070
0d0618  mov 0xd232,r4
0d061c  mov 0xd226,r4
0d0620  mov r5,0xd200
0d0624  mov 0xd23e,r5
0d0628  calla cc_UC,0x0d0cda
0d062c  calla cc_UC,0x0d0e82
0d0630  jb 0xfd60.0xd,0x0d063c
0d0634  jmpr cc_UC,0x0d0636
0d0636  LAB_0d0636: jb 0xfd60.0xe,0x0d063c
0d063a  jmpr cc_UC,0x0d0640
0d063c  LAB_0d063c: movb RL6,#0x1
0d063e  jmpr cc_UC,0x0d0642
0d0640  LAB_0d0640: movb RL6,#0x0
0d0642  LAB_0d0642: cmpb RL6,#0x0
0d0644  jmpr cc_EQ,0x0d0658
0d0646  jb 0xfd64.0x4,0x0d0658
0d064a  bset 0xfdfe.0x9
0d064c  movb RL4,#0x2
0d064e  movb 0xe7c2,RL4
0d0652  movb RL5,#0x3
0d0654  movb 0xe7c3,RL5
0d0658  LAB_0d0658: cmpb RL6,#0x0
0d065a  bmovn 0xfd64.0x4,0xff10.0x3
0d065e  calla cc_UC,0x0d0fc2
0d0662  jb 0xfd62.0xe,0x0d067a
0d0666  jmpr cc_UC,0x0d0668
0d0668  LAB_0d0668: jb 0xfd62.0xf,0x0d067a
0d066c  jmpr cc_UC,0x0d066e
0d066e  LAB_0d066e: jb 0xfd64.0x0,0x0d067a
0d0672  jmpr cc_UC,0x0d0674
0d0674  LAB_0d0674: jb 0xfd64.0x1,0x0d067a
0d0678  jmpr cc_UC,0x0d067e
0d067a  LAB_0d067a: bset 0xff10.0x6
0d067c  jmpr cc_UC,0x0d0680
0d067e  LAB_0d067e: bclr 0xff10.0x6
0d0680  LAB_0d0680: bmov 0xfd60.0x8,0xff10.0x6
0d0684  jb 0xfdfe.0x9,0x0d0696
0d0688  jmpr cc_UC,0x0d068a
0d068a  LAB_0d068a: jb 0xfdfe.0x7,0x0d0696
0d068e  jmpr cc_UC,0x0d0690
0d0690  LAB_0d0690: jb 0xfdfe.0x8,0x0d0696
0d0694  jmpr cc_UC,0x0d069a
0d0696  LAB_0d0696: bset 0xff10.0x6
0d0698  jmpr cc_UC,0x0d069c
0d069a  LAB_0d069a: bclr 0xff10.0x6
0d069c  LAB_0d069c: bmov 0xfd60.0x9,0xff10.0x6
0d06a0  bmov 0xfd62.0x6,0xfd60.0x9
0d06a4  jmpa cc_UC,0x0d090c
0d06a8  LAB_0d06a8: mov r9,#0x0
0d06aa  mov r4,0x64d4
0d06ae  mov r5,[r4]
0d06b0  and r5,#0xffef
0d06b4  mov [r4],r5
0d06b6  mov r4,#0x0
0d06b8  cmp r4,#0x0
0d06ba  jmpr cc_EQ,0x0d06f8
0d06bc  jmpr cc_UC,0x0d06be
0d06be  LAB_0d06be: mov r4,0x64d4
0d06c2  mov r5,[r4]
0d06c4  jnb r5.0x9,0x0d06d6
0d06c8  jmpr cc_UC,0x0d06ca
0d06ca  LAB_0d06ca: mov r4,#0x1
0d06cc  cmp r4,#0x0
0d06ce  jmpr cc_NE,0x0d06d2
0d06d0  jmpr cc_UC,0x0d06d6
0d06d2  LAB_0d06d2: movb RL4,#0x0
0d06d4  jmpr cc_UC,0x0d06f4
0d06d6  LAB_0d06d6: mov r4,#0x1
0d06d8  mov [-r0],r4
0d06da  mov r12,#0x2c
0d06de  mov r13,r9
0d06e0  movbz r14,0x173a
0d06e4  movbz r15,0x1790
0d06e8  calls 0x0ae28c
0d06ec  add r0,#0x2
0d06ee  movb RL4,#0x0
0d06f0  bmov r4.0x0,0xff10.0x6
0d06f4  LAB_0d06f4: movbs r4,RL4
0d06f6  jmpr cc_UC,0x0d0704
0d06f8  LAB_0d06f8: mov r4,0x64d4
0d06fc  mov r5,[r4]
0d06fe  shr r5,#0x8
0d0700  and r5,#0x1
0d0702  mov r4,r5
0d0704  LAB_0d0704: cmp r4,#0x0
0d0706  bmovn 0xff10.0x6,0xff10.0x3
0d070a  bmov 0xfd60.0xb,0xff10.0x6
0d070e  mov r4,0x64de
0d0712  mov r5,[r4]
0d0714  and r5,#0xffef
0d0718  mov [r4],r5
0d071a  mov r4,#0x0
0d071c  cmp r4,#0x0
0d071e  jmpr cc_EQ,0x0d075c
0d0720  jmpr cc_UC,0x0d0722
0d0722  LAB_0d0722: mov r4,0x64de
0d0726  mov r5,[r4]
0d0728  jnb r5.0x9,0x0d073a
0d072c  jmpr cc_UC,0x0d072e
0d072e  LAB_0d072e: mov r4,#0x1
0d0730  cmp r4,#0x0
0d0732  jmpr cc_NE,0x0d0736
0d0734  jmpr cc_UC,0x0d073a
0d0736  LAB_0d0736: movb RL4,#0x0
0d0738  jmpr cc_UC,0x0d0758
0d073a  LAB_0d073a: mov r4,#0x1
0d073c  mov [-r0],r4
0d073e  mov r12,#0x2d
0d0742  mov r13,r9
0d0744  movbz r14,0x173b
0d0748  movbz r15,0x1791
0d074c  calls 0x0ae28c
0d0750  add r0,#0x2
0d0752  movb RL4,#0x0
0d0754  bmov r4.0x0,0xff10.0x6
0d0758  LAB_0d0758: movbs r4,RL4
0d075a  jmpr cc_UC,0x0d0768
0d075c  LAB_0d075c: mov r4,0x64de
0d0760  mov r5,[r4]
0d0762  shr r5,#0x8
0d0764  and r5,#0x1
0d0766  mov r4,r5
0d0768  LAB_0d0768: cmp r4,#0x0
0d076a  bmovn 0xff10.0x6,0xff10.0x3
0d076e  bmov 0xfd60.0xa,0xff10.0x6
0d0772  mov r4,0x64ca
0d0776  mov r5,[r4]
0d0778  and r5,#0xffef
0d077c  mov [r4],r5
0d077e  mov r4,#0x0
0d0780  cmp r4,#0x0
0d0782  jmpr cc_EQ,0x0d07c0
0d0784  jmpr cc_UC,0x0d0786
0d0786  LAB_0d0786: mov r4,0x64ca
0d078a  mov r5,[r4]
0d078c  jnb r5.0x9,0x0d079e
0d0790  jmpr cc_UC,0x0d0792
0d0792  LAB_0d0792: mov r4,#0x1
0d0794  cmp r4,#0x0
0d0796  jmpr cc_NE,0x0d079a
0d0798  jmpr cc_UC,0x0d079e
0d079a  LAB_0d079a: movb RL4,#0x0
0d079c  jmpr cc_UC,0x0d07bc
0d079e  LAB_0d079e: mov r4,#0x1
0d07a0  mov [-r0],r4
0d07a2  mov r12,#0x2b
0d07a6  mov r13,r9
0d07a8  movbz r14,0x1739
0d07ac  movbz r15,0x178f
0d07b0  calls 0x0ae28c
0d07b4  add r0,#0x2
0d07b6  movb RL4,#0x0
0d07b8  bmov r4.0x0,0xff10.0x6
0d07bc  LAB_0d07bc: movbs r4,RL4
0d07be  jmpr cc_UC,0x0d07cc
0d07c0  LAB_0d07c0: mov r4,0x64ca
0d07c4  mov r5,[r4]
0d07c6  shr r5,#0x8
0d07c8  and r5,#0x1
0d07ca  mov r4,r5
0d07cc  LAB_0d07cc: cmp r4,#0x0
0d07ce  bmovn 0xff10.0x6,0xff10.0x3
0d07d2  bmov 0xfd60.0xc,0xff10.0x6
0d07d6  mov r4,0x64f2
0d07da  mov r5,[r4]
0d07dc  and r5,#0xffef
0d07e0  mov [r4],r5
0d07e2  mov r4,#0x0
0d07e4  cmp r4,#0x0
0d07e6  jmpr cc_EQ,0x0d0824
0d07e8  jmpr cc_UC,0x0d07ea
0d07ea  LAB_0d07ea: mov r4,0x64f2
0d07ee  mov r5,[r4]
0d07f0  jnb r5.0x9,0x0d0802
0d07f4  jmpr cc_UC,0x0d07f6
0d07f6  LAB_0d07f6: mov r4,#0x1
0d07f8  cmp r4,#0x0
0d07fa  jmpr cc_NE,0x0d07fe
0d07fc  jmpr cc_UC,0x0d0802
0d07fe  LAB_0d07fe: movb RL4,#0x0
0d0800  jmpr cc_UC,0x0d0820
0d0802  LAB_0d0802: mov r4,#0x1
0d0804  mov [-r0],r4
0d0806  mov r12,#0x2f
0d080a  mov r13,r9
0d080c  movbz r14,0x173d
0d0810  movbz r15,0x1793
0d0814  calls 0x0ae28c
0d0818  add r0,#0x2
0d081a  movb RL4,#0x0
0d081c  bmov r4.0x0,0xff10.0x6
0d0820  LAB_0d0820: movbs r4,RL4
0d0822  jmpr cc_UC,0x0d0830
0d0824  LAB_0d0824: mov r4,0x64f2
0d0828  mov r5,[r4]
0d082a  shr r5,#0x8
0d082c  and r5,#0x1
0d082e  mov r4,r5
0d0830  LAB_0d0830: cmp r4,#0x0
0d0832  bmovn 0xff10.0x6,0xff10.0x3
0d0836  bmov 0xfd60.0xd,0xff10.0x6
0d083a  mov r4,0x64e8
0d083e  mov r5,[r4]
0d0840  and r5,#0xffef
0d0844  mov [r4],r5
0d0846  mov r4,#0x0
0d0848  cmp r4,#0x0
0d084a  jmpr cc_EQ,0x0d0888
0d084c  jmpr cc_UC,0x0d084e
0d084e  LAB_0d084e: mov r4,0x64e8
0d0852  mov r5,[r4]
0d0854  jnb r5.0x9,0x0d0866
0d0858  jmpr cc_UC,0x0d085a
0d085a  LAB_0d085a: mov r4,#0x1
0d085c  cmp r4,#0x0
0d085e  jmpr cc_NE,0x0d0862
0d0860  jmpr cc_UC,0x0d0866
0d0862  LAB_0d0862: movb RL4,#0x0
0d0864  jmpr cc_UC,0x0d0884
0d0866  LAB_0d0866: mov r4,#0x1
0d0868  mov [-r0],r4
0d086a  mov r12,#0x2e
0d086e  mov r13,r9
0d0870  movbz r14,0x173c
0d0874  movbz r15,0x1792
0d0878  calls 0x0ae28c
0d087c  add r0,#0x2
0d087e  movb RL4,#0x0
0d0880  bmov r4.0x0,0xff10.0x6
0d0884  LAB_0d0884: movbs r4,RL4
0d0886  jmpr cc_UC,0x0d0894
0d0888  LAB_0d0888: mov r4,0x64e8
0d088c  mov r5,[r4]
0d088e  shr r5,#0x8
0d0890  and r5,#0x1
0d0892  mov r4,r5
0d0894  LAB_0d0894: cmp r4,#0x0
0d0896  bmovn 0xff10.0x6,0xff10.0x3
0d089a  bmov 0xfd60.0xe,0xff10.0x6
0d089e  mov r4,0x64c0
0d08a2  mov r5,[r4]
0d08a4  and r5,#0xffef
0d08a8  mov [r4],r5
0d08aa  mov r4,#0x0
0d08ac  cmp r4,#0x0
0d08ae  jmpr cc_EQ,0x0d08ec
0d08b0  jmpr cc_UC,0x0d08b2
0d08b2  LAB_0d08b2: mov r4,0x64c0
0d08b6  mov r5,[r4]
0d08b8  jnb r5.0x9,0x0d08ca
0d08bc  jmpr cc_UC,0x0d08be
0d08be  LAB_0d08be: mov r4,#0x1
0d08c0  cmp r4,#0x0
0d08c2  jmpr cc_NE,0x0d08c6
0d08c4  jmpr cc_UC,0x0d08ca
0d08c6  LAB_0d08c6: movb RL4,#0x0
0d08c8  jmpr cc_UC,0x0d08e8
0d08ca  LAB_0d08ca: mov r4,#0x1
0d08cc  mov [-r0],r4
0d08ce  mov r12,#0x2a
0d08d2  mov r13,r9
0d08d4  movbz r14,0x1738
0d08d8  movbz r15,0x178e
0d08dc  calls 0x0ae28c
0d08e0  add r0,#0x2
0d08e2  movb RL4,#0x0
0d08e4  bmov r4.0x0,0xff10.0x6
0d08e8  LAB_0d08e8: movbs r4,RL4
0d08ea  jmpr cc_UC,0x0d08f8
0d08ec  LAB_0d08ec: mov r4,0x64c0
0d08f0  mov r5,[r4]
0d08f2  shr r5,#0x8
0d08f4  and r5,#0x1
0d08f6  mov r4,r5
0d08f8  LAB_0d08f8: cmp r4,#0x0
0d08fa  bmovn 0xff10.0x6,0xff10.0x3
0d08fe  bmov 0xfd60.0xf,0xff10.0x6
0d0902  bclr 0xfd62.0xd
0d0904  bclr 0xfd62.0xb
0d0906  bclr 0xfd62.0xc
0d0908  bclr 0xfd62.0xe
0d090a  bclr 0xfd62.0xf
0d090c  LAB_0d090c: mov r6,[r0+]
0d090e  mov r9,[r0+]
0d0910  rets
*/
