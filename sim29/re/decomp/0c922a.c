// air_maf_diag_10ms @ 0c922a  (1358 bytes)

/* 10 ms (0d27fa, 1358B): diagnoses MAF (0xF764) & area trims (0xC33A/0xC33E) across 6 DTCs
   (0x4E..0x53); on MAF fault 0xFD50.8 synthesizes fallback airflow 0xD0F2 from 20x20 u8 map 0xF142A
   (386/400B diff in 7M51BGA) or 20-pt limp curve 0xF1416 */

void air_maf_diag_10ms(void)

{
  short sVar1;
  byte bVar2;
  undefined1 uVar3;
  ushort uVar4;
  ushort uVar5;
  undefined2 uVar6;
  ushort uVar7;
  ushort uVar8;
  ushort uVar9;
  ushort uVar10;
  ushort local_a;
  
  local_a = 0;
  uVar7 = v_baro_hist_flags;
  if (((uVar7 & 2) == 0) || (uVar7 = v_air_maf_fault_flags, (uVar7 & 0x800) != 0)) {
    uVar9 = 0;
  }
  else {
    uVar9 = 0x10;
    uVar7 = DAT_00f764;
    if (DAT_0f1bac < uVar7) {
      uVar9 = 0x11;
    }
  }
  *(ushort *)((uint3)(DAT_092632 & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)(DAT_092632 & 0x3fff) + 0xf0000) & 0xffef | (uVar9 >> 4) << 4;
  if ((uVar9 >> 4 != 0) &&
     (((*(ushort *)((uint3)(DAT_092632 & 0x3fff) + 0xf0000) & 0x200) == 0 || ((uVar9 & 0xf) != 0))))
  {
    obd_fault_report_deb(0x4f,uVar9,DAT_0f172d,DAT_0f1783,1);
  }
  uVar7 = PSW;
  uVar9 = PSW;
  PSW = uVar9 & 0xffbf | ((uVar7 & 8) >> 3 ^ 1) << 6;
  uVar9 = PSW;
  uVar7 = v_air_maf_fault_flags;
  v_air_maf_fault_flags = uVar7 & 0xfffd | ((uVar9 & 0x40) >> 6) << 1;
  uVar7 = v_baro_hist_flags;
  if ((uVar7 & 4) == 0) {
    local_a = 0;
    uVar10 = 0;
    uVar7 = 0;
    uVar9 = 0;
    uVar8 = 0;
    goto LAB_0c943a;
  }
  sVar1 = DAT_00d0f6;
  if (sVar1 == 0) {
    uVar7 = v_air_maf_fault_flags;
    if (((((uVar7 & 0x1000) == 0) && (bVar2 = v_rpm_u8, bVar2 < DAT_0f1c81)) &&
        (uVar7 = DAT_00f6e2, uVar7 < DAT_0f2054)) &&
       (uVar7 = v_mon_flags_fd2c, (uVar7 & 0x2000) != 0)) {
      uVar8 = 0x10;
      uVar7 = DAT_00f764;
      if (DAT_0f1bb0 < uVar7) {
        uVar8 = 0x11;
      }
    }
    else {
      uVar8 = 0;
    }
    uVar7 = v_air_maf_fault_flags;
    if ((((uVar7 & 0x2000) == 0) && (bVar2 = v_rpm_u8, bVar2 < DAT_0f1c82)) &&
       ((uVar7 = DAT_00f6e2, DAT_0f2056 < uVar7 && (uVar7 = v_mon_flags_fd2c, (uVar7 & 0x2000) == 0)
        ))) {
      uVar9 = 0x10;
      uVar7 = DAT_00f764;
      if (uVar7 < DAT_0f1bb2) {
        uVar9 = 0x11;
      }
    }
    else {
      uVar9 = 0;
    }
    uVar7 = v_air_maf_fault_flags;
    if ((((uVar7 & 0x4000) == 0) && (bVar2 = v_rpm_u8, DAT_0f1c80 < bVar2)) &&
       ((uVar7 = DAT_00f6e2, uVar7 < DAT_0f2052 && (uVar7 = v_mon_flags_fd2c, (uVar7 & 0x2000) != 0)
        ))) {
      uVar7 = 0x10;
      uVar10 = DAT_00f764;
      if (DAT_0f1bae < uVar10) {
        uVar7 = 0x11;
      }
    }
    else {
      uVar7 = 0;
    }
  }
  else {
    uVar7 = 0;
    uVar9 = 0;
    uVar8 = 0;
  }
  uVar10 = v_air_maf_fault_flags;
  if ((uVar10 & 0x80) != 0) {
    uVar10 = v_mon_flags_fd52;
    if ((((uVar10 & 2) == 0) && (bVar2 = v_rpm_u8, DAT_0f1c7f < bVar2)) &&
       (uVar10 = DAT_00f6e2, DAT_0f2050 < uVar10)) {
      local_a = 0x10;
      uVar10 = DAT_00f764;
      if (DAT_0f1b8c < uVar10) {
        local_a = 0x11;
      }
      else {
        uVar10 = DAT_00f764;
        if (uVar10 < DAT_0f1b90) {
          local_a = 0x12;
        }
      }
    }
    else {
      local_a = 0;
    }
  }
  uVar10 = v_air_maf_fault_flags;
  if (((uVar10 & 0x8000) != 0) || (sVar1 = DAT_00d0f8, sVar1 != 0)) {
    uVar10 = 0;
    goto LAB_0c943a;
  }
  uVar10 = 0x10;
  uVar3 = v_rpm_u8;
  lib_axis_set_a_u8(0x129f,0x3d,uVar3);
  uVar4 = v_air_flags;
  if ((uVar4 & 2) == 0) {
LAB_0c9404:
    uVar4 = v_air_flags;
    if ((uVar4 & 4) == 0) goto LAB_0c943a;
    uVar6 = v_air_area_mult_nvm;
    uVar4 = lib_abs_s16(uVar6);
    uVar5 = lib_split1d_u16(0x2498,0x3d);
    if (uVar4 <= uVar5) goto LAB_0c943a;
  }
  else {
    uVar6 = v_air_area_add_nvm;
    uVar4 = lib_abs_s16(uVar6);
    uVar5 = lib_split1d_u16(0x247e,0x3d);
    if (uVar4 <= uVar5) goto LAB_0c9404;
  }
  uVar10 = 0x11;
LAB_0c943a:
  uVar4 = v_air_maf_fault_flags;
  if ((uVar4 & 0x80) != 0) {
    *(ushort *)((uint3)(DAT_092628 & 0x3fff) + 0xf0000) =
         *(ushort *)((uint3)(DAT_092628 & 0x3fff) + 0xf0000) & 0xffef | (local_a >> 4) << 4;
    if ((local_a >> 4 != 0) &&
       (((*(ushort *)((uint3)(DAT_092628 & 0x3fff) + 0xf0000) & 0x200) == 0 ||
        ((local_a & 0xf) != 0)))) {
      obd_fault_report_deb(0x4e,local_a,DAT_0f172c,DAT_0f1782,1);
    }
    uVar4 = PSW;
    uVar5 = PSW;
    PSW = uVar5 & 0xffbf | ((uVar4 & 8) >> 3 ^ 1) << 6;
    uVar5 = PSW;
    uVar4 = v_air_maf_fault_flags;
    v_air_maf_fault_flags = uVar4 & 0xfffe | (uVar5 & 0x40) >> 6;
  }
  *(ushort *)((uint3)(DAT_09263c & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)(DAT_09263c & 0x3fff) + 0xf0000) & 0xffef | (uVar8 >> 4) << 4;
  if ((uVar8 >> 4 != 0) &&
     (((*(ushort *)((uint3)(DAT_09263c & 0x3fff) + 0xf0000) & 0x200) == 0 || ((uVar8 & 0xf) != 0))))
  {
    obd_fault_report_deb(0x50,uVar8,DAT_0f172f,DAT_0f1785,1);
  }
  uVar8 = PSW;
  uVar4 = PSW;
  PSW = uVar4 & 0xffbf | ((uVar8 & 8) >> 3 ^ 1) << 6;
  uVar4 = PSW;
  uVar8 = v_air_maf_fault_flags;
  v_air_maf_fault_flags = uVar8 & 0xfffb | ((uVar4 & 0x40) >> 6) << 2;
  *(ushort *)((uint3)(DAT_092646 & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)(DAT_092646 & 0x3fff) + 0xf0000) & 0xffef | (uVar9 >> 4) << 4;
  if ((uVar9 >> 4 != 0) &&
     (((*(ushort *)((uint3)(DAT_092646 & 0x3fff) + 0xf0000) & 0x200) == 0 || ((uVar9 & 0xf) != 0))))
  {
    obd_fault_report_deb(0x51,uVar9,DAT_0f1730,DAT_0f1786,1);
  }
  uVar9 = PSW;
  uVar8 = PSW;
  PSW = uVar8 & 0xffbf | ((uVar9 & 8) >> 3 ^ 1) << 6;
  uVar8 = PSW;
  uVar9 = v_air_maf_fault_flags;
  v_air_maf_fault_flags = uVar9 & 0xfff7 | ((uVar8 & 0x40) >> 6) << 3;
  *(ushort *)((uint3)(DAT_092650 & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)(DAT_092650 & 0x3fff) + 0xf0000) & 0xffef | (uVar7 >> 4) << 4;
  if ((uVar7 >> 4 != 0) &&
     (((*(ushort *)((uint3)(DAT_092650 & 0x3fff) + 0xf0000) & 0x200) == 0 || ((uVar7 & 0xf) != 0))))
  {
    obd_fault_report_deb(0x52,uVar7,DAT_0f172e,DAT_0f1784,1);
  }
  uVar7 = PSW;
  uVar9 = PSW;
  PSW = uVar9 & 0xffbf | ((uVar7 & 8) >> 3 ^ 1) << 6;
  uVar9 = PSW;
  uVar7 = v_air_maf_fault_flags;
  v_air_maf_fault_flags = uVar7 & 0xffef | ((uVar9 & 0x40) >> 6) << 4;
  *(ushort *)((uint3)(DAT_09265a & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)(DAT_09265a & 0x3fff) + 0xf0000) & 0xffef | (uVar10 >> 4) << 4;
  if ((uVar10 >> 4 != 0) &&
     (((*(ushort *)((uint3)(DAT_09265a & 0x3fff) + 0xf0000) & 0x200) == 0 || ((uVar10 & 0xf) != 0)))
     ) {
    obd_fault_report_deb(0x53,uVar10,DAT_0f1729,DAT_0f177f,1);
    uVar6 = PSW;
  }
  uVar6 = PSW;
  uVar7 = PSW;
  uVar9 = PSW;
  PSW = uVar9 & 0xffbf | ((uVar7 & 8) >> 3 ^ 1) << 6;
  uVar6 = v_air_maf_fault_flags;
  uVar9 = PSW;
  uVar7 = v_air_maf_fault_flags;
  v_air_maf_fault_flags = uVar7 & 0xffdf | ((uVar9 & 0x40) >> 6) << 5;
  uVar7 = v_air_maf_fault_flags;
  if ((uVar7 & 0x100) == 0) {
    DAT_00d0f4 = 0;
    v_air_maf_fallback = 0;
    uVar7 = v_air_maf_fault_flags;
    v_air_maf_fault_flags = uVar7 & 0xffbf;
  }
  else {
    DAT_00d0f4 = DAT_0f1812;
    uVar7 = v_air_maf_fault_flags;
    v_air_maf_fault_flags = uVar7 | 0x40;
    uVar7 = v_eng_state_flags;
    if ((uVar7 & 0x100) == 0) {
      uVar7 = DAT_00fd78;
      if ((uVar7 & 0x800) == 0) {
        uVar6 = DAT_00f6e2;
        lib_axis_set_a_u16(0x16e6,0x3d,uVar6);
        uVar6 = v_rpm_u16;
        lib_axis_set_b_u16(0x11e0,0x3d,uVar6);
        uVar7 = lib_split2d_u8((short)&m_air_maf_fallback_data,0x3c);
        uVar6 = lib_mul_u16_shr8_sat(c_air_maf_fallback_scale,(uVar7 & 0xff) << 2);
        v_air_maf_fallback = uVar6;
      }
      else {
        uVar6 = v_rpm_u16;
        lib_axis_set_a_u16(0x11e0,0x3d,uVar6);
        uVar7 = lib_split1d_u8((short)&m_air_maf_limp_data,0x3c);
        uVar6 = lib_mul_u16_shr8_sat(c_air_maf_fallback_scale,(uVar7 & 0xff) << 2);
        v_air_maf_fallback = uVar6;
      }
    }
    else {
      v_air_maf_fallback = 0;
    }
  }
  uVar6 = v_air_thr_rate;
  uVar7 = lib_abs_s16(uVar6);
  if (uVar7 < DAT_0f203c) {
    sVar1 = DAT_00d0f6;
    if (sVar1 != 0) {
      DAT_00d0f6 = sVar1 + -1;
    }
  }
  else {
    DAT_00d0f6 = DAT_0f1f06;
  }
  uVar6 = v_air_thr_rate;
  uVar7 = lib_abs_s16(uVar6);
  if (uVar7 < DAT_0f203a) {
    sVar1 = DAT_00d0f8;
    if (sVar1 != 0) {
      DAT_00d0f8 = sVar1 + -1;
    }
  }
  else {
    DAT_00d0f8 = DAT_0f1f08;
  }
  uVar7 = v_air_maf_fault_flags;
  uVar9 = v_air_maf_fault_flags;
  v_air_maf_fault_flags = uVar9 & 0xff7f | ((uVar7 & 0x80) >> 7 ^ 1) << 7;
  return;
}


/* ---- disassembly ----
0c922a  mov [-r0],r9
0c922c  mov [-r0],r8
0c922e  mov [-r0],r7
0c9230  mov [-r0],r6
0c9232  sub r0,#0x2
0c9234  mov r4,#0x0
0c9236  mov [r0],r4
0c9238  jnb 0xfd1c.0x1,0x0c9254
0c923c  jb 0xfd50.0xb,0x0c9254
0c9240  mov r9,#0x10
0c9244  mov r5,0xf764
0c9248  cmp r5,0x1bac
0c924c  jmpr cc_ULE,0x0c9256
0c924e  mov r9,#0x11
0c9252  jmpr cc_UC,0x0c9256
0c9254  LAB_0c9254: mov r9,#0x0
0c9256  LAB_0c9256: mov r4,#0x10
0c925a  and r4,r9
0c925c  shr r4,#0x4
0c925e  mov r5,0x6632
0c9262  and r4,#0x1
0c9264  shl r4,#0x4
0c9266  mov r2,[r5]
0c9268  and r2,#0xffef
0c926c  or r2,r4
0c926e  shr r4,#0x4
0c9270  mov [r5],r2
0c9272  cmp r4,#0x0
0c9274  jmpr cc_EQ,0x0c92b4
0c9276  jmpr cc_UC,0x0c9278
0c9278  LAB_0c9278: mov r4,0x6632
0c927c  mov r5,[r4]
0c927e  jnb r5.0x9,0x0c9292
0c9282  jmpr cc_UC,0x0c9284
0c9284  LAB_0c9284: mov r4,#0xf
0c9286  and r4,r9
0c9288  cmp r4,#0x0
0c928a  jmpr cc_NE,0x0c9292
0c928c  jmpr cc_UC,0x0c928e
0c928e  LAB_0c928e: movb RL4,#0x0
0c9290  jmpr cc_UC,0x0c92b0
0c9292  LAB_0c9292: mov r4,#0x1
0c9294  mov [-r0],r4
0c9296  mov r12,#0x4f
0c929a  mov r13,r9
0c929c  movbz r14,0x172d
0c92a0  movbz r15,0x1783
0c92a4  calls 0x0ae28c
0c92a8  add r0,#0x2
0c92aa  movb RL4,#0x0
0c92ac  bmov r4.0x0,0xff10.0x6
0c92b0  LAB_0c92b0: movbs r4,RL4
0c92b2  jmpr cc_UC,0x0c92c0
0c92b4  LAB_0c92b4: mov r4,0x6632
0c92b8  mov r5,[r4]
0c92ba  shr r5,#0x8
0c92bc  and r5,#0x1
0c92be  mov r4,r5
0c92c0  LAB_0c92c0: cmp r4,#0x0
0c92c2  bmovn 0xff10.0x6,0xff10.0x3
0c92c6  bmov 0xfd50.0x1,0xff10.0x6
0c92ca  jb 0xfd1c.0x2,0x0c92d2
0c92ce  jmpa cc_UC,0x0c942e
0c92d2  LAB_0c92d2: mov r4,0xd0f6
0c92d6  cmp r4,#0x0
0c92d8  jmpr cc_NE,0x0c9372
0c92da  jb 0xfd50.0xc,0x0c930a
0c92de  movb RL4,0xe2c0
0c92e2  cmpb RL4,0x1c81
0c92e6  jmpr cc_NC,0x0c930a
0c92e8  mov r4,0xf6e2
0c92ec  cmp r4,0x2054
0c92f0  jmpr cc_NC,0x0c930a
0c92f2  jnb 0xfd2c.0xd,0x0c930a
0c92f6  mov r8,#0x10
0c92fa  mov r5,0xf764
0c92fe  cmp r5,0x1bb0
0c9302  jmpr cc_ULE,0x0c930c
0c9304  mov r8,#0x11
0c9308  jmpr cc_UC,0x0c930c
0c930a  LAB_0c930a: mov r8,#0x0
0c930c  LAB_0c930c: jb 0xfd50.0xd,0x0c933c
0c9310  movb RL4,0xe2c0
0c9314  cmpb RL4,0x1c82
0c9318  jmpr cc_NC,0x0c933c
0c931a  mov r4,0xf6e2
0c931e  cmp r4,0x2056
0c9322  jmpr cc_ULE,0x0c933c
0c9324  jb 0xfd2c.0xd,0x0c933c
0c9328  mov r7,#0x10
0c932c  mov r5,0xf764
0c9330  cmp r5,0x1bb2
0c9334  jmpr cc_NC,0x0c933e
0c9336  mov r7,#0x11
0c933a  jmpr cc_UC,0x0c933e
0c933c  LAB_0c933c: mov r7,#0x0
0c933e  LAB_0c933e: jb 0xfd50.0xe,0x0c936e
0c9342  movb RL4,0xe2c0
0c9346  cmpb RL4,0x1c80
0c934a  jmpr cc_ULE,0x0c936e
0c934c  mov r4,0xf6e2
0c9350  cmp r4,0x2052
0c9354  jmpr cc_NC,0x0c936e
0c9356  jnb 0xfd2c.0xd,0x0c936e
0c935a  mov r6,#0x10
0c935e  mov r5,0xf764
0c9362  cmp r5,0x1bae
0c9366  jmpr cc_ULE,0x0c937a
0c9368  mov r6,#0x11
0c936c  jmpr cc_UC,0x0c937a
0c936e  LAB_0c936e: mov r6,#0x0
0c9370  jmpr cc_UC,0x0c937a
0c9372  LAB_0c9372: mov r4,#0x0
0c9374  mov r6,r4
0c9376  mov r7,r4
0c9378  mov r8,r4
0c937a  LAB_0c937a: jnb 0xfd50.0x7,0x0c93c4
0c937e  jb 0xfd52.0x1,0x0c93b8
0c9382  movb RL4,0xe2c0
0c9386  cmpb RL4,0x1c7f
0c938a  jmpr cc_ULE,0x0c93b8
0c938c  mov r4,0xf6e2
0c9390  cmp r4,0x2050
0c9394  jmpr cc_ULE,0x0c93b8
0c9396  mov r5,#0x10
0c939a  mov [r0],r5
0c939c  mov r2,0xf764
0c93a0  cmp r2,0x1b8c
0c93a4  jmpr cc_UGT,0x0c93be
0c93a6  mov r2,0xf764
0c93aa  cmp r2,0x1b90
0c93ae  jmpr cc_NC,0x0c93c4
0c93b0  mov r2,#0x12
0c93b4  mov [r0],r2
0c93b6  jmpr cc_UC,0x0c93c4
0c93b8  LAB_0c93b8: mov r4,#0x0
0c93ba  mov [r0],r4
0c93bc  jmpr cc_UC,0x0c93c4
0c93be  LAB_0c93be: mov r4,#0x11
0c93c2  mov [r0],r4
0c93c4  LAB_0c93c4: jb 0xfd50.0xf,0x0c942a
0c93c8  mov r4,0xd0f8
0c93cc  cmp r4,#0x0
0c93ce  jmpr cc_NE,0x0c942a
0c93d0  mov r9,#0x10
0c93d4  mov r12,#0x129f
0c93d8  mov r13,#0x3d
0c93dc  movbz r14,0xe2c0
0c93e0  calls 0x0973ea
0c93e4  jnb 0xfd4e.0x1,0x0c9404
0c93e8  mov r12,0xc33a
0c93ec  calls 0x098f44
0c93f0  mov [-r0],r4
0c93f2  mov r12,#0x247e
0c93f6  mov r13,#0x3d
0c93fa  calls 0x0975b4
0c93fe  mov r5,[r0+]
0c9400  cmp r5,r4
0c9402  jmpr cc_UGT,0x0c9424
0c9404  LAB_0c9404: jnb 0xfd4e.0x2,0x0c943a
0c9408  mov r12,0xc33e
0c940c  calls 0x098f44
0c9410  mov [-r0],r4
0c9412  mov r12,#0x2498
0c9416  mov r13,#0x3d
0c941a  calls 0x0975b4
0c941e  mov r5,[r0+]
0c9420  cmp r5,r4
0c9422  jmpr cc_ULE,0x0c943a
0c9424  LAB_0c9424: mov r9,#0x11
0c9428  jmpr cc_UC,0x0c943a
0c942a  LAB_0c942a: mov r9,#0x0
0c942c  jmpr cc_UC,0x0c943a
0c942e  LAB_0c942e: mov r4,#0x0
0c9430  mov [r0],r4
0c9432  mov r9,r4
0c9434  mov r6,r4
0c9436  mov r7,r4
0c9438  mov r8,r4
0c943a  LAB_0c943a: jnb 0xfd50.0x7,0x0c94b6
0c943e  mov r4,[r0]
0c9440  and r4,#0x10
0c9444  shr r4,#0x4
0c9446  mov r5,0x6628
0c944a  and r4,#0x1
0c944c  shl r4,#0x4
0c944e  mov r2,[r5]
0c9450  and r2,#0xffef
0c9454  or r2,r4
0c9456  shr r4,#0x4
0c9458  mov [r5],r2
0c945a  cmp r4,#0x0
0c945c  jmpr cc_EQ,0x0c94a0
0c945e  jmpr cc_UC,0x0c9460
0c9460  LAB_0c9460: mov r4,0x6628
0c9464  mov r5,[r4]
0c9466  jnb r5.0x9,0x0c947c
0c946a  jmpr cc_UC,0x0c946c
0c946c  LAB_0c946c: mov r4,[r0]
0c946e  and r4,#0xf
0c9472  cmp r4,#0x0
0c9474  jmpr cc_NE,0x0c947c
0c9476  jmpr cc_UC,0x0c9478
0c9478  LAB_0c9478: movb RL4,#0x0
0c947a  jmpr cc_UC,0x0c949c
0c947c  LAB_0c947c: mov r4,#0x1
0c947e  mov [-r0],r4
0c9480  mov r12,#0x4e
0c9484  mov r13,[r0+#0x2]
0c9488  movbz r14,0x172c
0c948c  movbz r15,0x1782
0c9490  calls 0x0ae28c
0c9494  add r0,#0x2
0c9496  movb RL4,#0x0
0c9498  bmov r4.0x0,0xff10.0x6
0c949c  LAB_0c949c: movbs r4,RL4
0c949e  jmpr cc_UC,0x0c94ac
0c94a0  LAB_0c94a0: mov r4,0x6628
0c94a4  mov r5,[r4]
0c94a6  shr r5,#0x8
0c94a8  and r5,#0x1
0c94aa  mov r4,r5
0c94ac  LAB_0c94ac: cmp r4,#0x0
0c94ae  bmovn 0xff10.0x6,0xff10.0x3
0c94b2  bmov 0xfd50.0x0,0xff10.0x6
0c94b6  LAB_0c94b6: mov r4,#0x10
0c94ba  and r4,r8
0c94bc  shr r4,#0x4
0c94be  mov r5,0x663c
0c94c2  and r4,#0x1
0c94c4  shl r4,#0x4
0c94c6  mov r2,[r5]
0c94c8  and r2,#0xffef
0c94cc  or r2,r4
0c94ce  shr r4,#0x4
0c94d0  mov [r5],r2
0c94d2  cmp r4,#0x0
0c94d4  jmpr cc_EQ,0x0c9514
0c94d6  jmpr cc_UC,0x0c94d8
0c94d8  LAB_0c94d8: mov r4,0x663c
0c94dc  mov r5,[r4]
0c94de  jnb r5.0x9,0x0c94f2
0c94e2  jmpr cc_UC,0x0c94e4
0c94e4  LAB_0c94e4: mov r4,#0xf
0c94e6  and r4,r8
0c94e8  cmp r4,#0x0
0c94ea  jmpr cc_NE,0x0c94f2
0c94ec  jmpr cc_UC,0x0c94ee
0c94ee  LAB_0c94ee: movb RL4,#0x0
0c94f0  jmpr cc_UC,0x0c9510
0c94f2  LAB_0c94f2: mov r4,#0x1
0c94f4  mov [-r0],r4
0c94f6  mov r12,#0x50
0c94fa  mov r13,r8
0c94fc  movbz r14,0x172f
0c9500  movbz r15,0x1785
0c9504  calls 0x0ae28c
0c9508  add r0,#0x2
0c950a  movb RL4,#0x0
0c950c  bmov r4.0x0,0xff10.0x6
0c9510  LAB_0c9510: movbs r4,RL4
0c9512  jmpr cc_UC,0x0c9520
0c9514  LAB_0c9514: mov r4,0x663c
0c9518  mov r5,[r4]
0c951a  shr r5,#0x8
0c951c  and r5,#0x1
0c951e  mov r4,r5
0c9520  LAB_0c9520: cmp r4,#0x0
0c9522  bmovn 0xff10.0x6,0xff10.0x3
0c9526  bmov 0xfd50.0x2,0xff10.0x6
0c952a  mov r4,#0x10
0c952e  and r4,r7
0c9530  shr r4,#0x4
0c9532  mov r5,0x6646
0c9536  and r4,#0x1
0c9538  shl r4,#0x4
0c953a  mov r2,[r5]
0c953c  and r2,#0xffef
0c9540  or r2,r4
0c9542  shr r4,#0x4
0c9544  mov [r5],r2
0c9546  cmp r4,#0x0
0c9548  jmpr cc_EQ,0x0c9588
0c954a  jmpr cc_UC,0x0c954c
0c954c  LAB_0c954c: mov r4,0x6646
0c9550  mov r5,[r4]
0c9552  jnb r5.0x9,0x0c9566
0c9556  jmpr cc_UC,0x0c9558
0c9558  LAB_0c9558: mov r4,#0xf
0c955a  and r4,r7
0c955c  cmp r4,#0x0
0c955e  jmpr cc_NE,0x0c9566
0c9560  jmpr cc_UC,0x0c9562
0c9562  LAB_0c9562: movb RL4,#0x0
0c9564  jmpr cc_UC,0x0c9584
0c9566  LAB_0c9566: mov r4,#0x1
0c9568  mov [-r0],r4
0c956a  mov r12,#0x51
0c956e  mov r13,r7
0c9570  movbz r14,0x1730
0c9574  movbz r15,0x1786
0c9578  calls 0x0ae28c
0c957c  add r0,#0x2
0c957e  movb RL4,#0x0
0c9580  bmov r4.0x0,0xff10.0x6
0c9584  LAB_0c9584: movbs r4,RL4
0c9586  jmpr cc_UC,0x0c9594
0c9588  LAB_0c9588: mov r4,0x6646
0c958c  mov r5,[r4]
0c958e  shr r5,#0x8
0c9590  and r5,#0x1
0c9592  mov r4,r5
0c9594  LAB_0c9594: cmp r4,#0x0
0c9596  bmovn 0xff10.0x6,0xff10.0x3
0c959a  bmov 0xfd50.0x3,0xff10.0x6
0c959e  mov r4,#0x10
0c95a2  and r4,r6
0c95a4  shr r4,#0x4
0c95a6  mov r5,0x6650
0c95aa  and r4,#0x1
0c95ac  shl r4,#0x4
0c95ae  mov r2,[r5]
0c95b0  and r2,#0xffef
0c95b4  or r2,r4
0c95b6  shr r4,#0x4
0c95b8  mov [r5],r2
0c95ba  cmp r4,#0x0
0c95bc  jmpr cc_EQ,0x0c95fc
0c95be  jmpr cc_UC,0x0c95c0
0c95c0  LAB_0c95c0: mov r4,0x6650
0c95c4  mov r5,[r4]
0c95c6  jnb r5.0x9,0x0c95da
0c95ca  jmpr cc_UC,0x0c95cc
0c95cc  LAB_0c95cc: mov r4,#0xf
0c95ce  and r4,r6
0c95d0  cmp r4,#0x0
0c95d2  jmpr cc_NE,0x0c95da
0c95d4  jmpr cc_UC,0x0c95d6
0c95d6  LAB_0c95d6: movb RL4,#0x0
0c95d8  jmpr cc_UC,0x0c95f8
0c95da  LAB_0c95da: mov r4,#0x1
0c95dc  mov [-r0],r4
0c95de  mov r12,#0x52
0c95e2  mov r13,r6
0c95e4  movbz r14,0x172e
0c95e8  movbz r15,0x1784
0c95ec  calls 0x0ae28c
0c95f0  add r0,#0x2
0c95f2  movb RL4,#0x0
0c95f4  bmov r4.0x0,0xff10.0x6
0c95f8  LAB_0c95f8: movbs r4,RL4
0c95fa  jmpr cc_UC,0x0c9608
0c95fc  LAB_0c95fc: mov r4,0x6650
0c9600  mov r5,[r4]
0c9602  shr r5,#0x8
0c9604  and r5,#0x1
0c9606  mov r4,r5
0c9608  LAB_0c9608: cmp r4,#0x0
0c960a  bmovn 0xff10.0x6,0xff10.0x3
0c960e  bmov 0xfd50.0x4,0xff10.0x6
0c9612  mov r4,#0x10
0c9616  and r4,r9
0c9618  shr r4,#0x4
0c961a  mov r5,0x665a
0c961e  and r4,#0x1
0c9620  shl r4,#0x4
0c9622  mov r2,[r5]
0c9624  and r2,#0xffef
0c9628  or r2,r4
0c962a  shr r4,#0x4
0c962c  mov [r5],r2
0c962e  cmp r4,#0x0
0c9630  jmpr cc_EQ,0x0c9670
0c9632  jmpr cc_UC,0x0c9634
0c9634  LAB_0c9634: mov r4,0x665a
0c9638  mov r5,[r4]
0c963a  jnb r5.0x9,0x0c964e
0c963e  jmpr cc_UC,0x0c9640
0c9640  LAB_0c9640: mov r4,#0xf
0c9642  and r4,r9
0c9644  cmp r4,#0x0
0c9646  jmpr cc_NE,0x0c964e
0c9648  jmpr cc_UC,0x0c964a
0c964a  LAB_0c964a: movb RL4,#0x0
0c964c  jmpr cc_UC,0x0c966c
0c964e  LAB_0c964e: mov r4,#0x1
0c9650  mov [-r0],r4
0c9652  mov r12,#0x53
0c9656  mov r13,r9
0c9658  movbz r14,0x1729
0c965c  movbz r15,0x177f
0c9660  calls 0x0ae28c
0c9664  add r0,#0x2
0c9666  movb RL4,#0x0
0c9668  bmov r4.0x0,0xff10.0x6
0c966c  LAB_0c966c: movbs r4,RL4
0c966e  jmpr cc_UC,0x0c967c
0c9670  LAB_0c9670: mov r4,0x665a
0c9674  mov r5,[r4]
0c9676  shr r5,#0x8
0c9678  and r5,#0x1
0c967a  mov r4,r5
0c967c  LAB_0c967c: cmp r4,#0x0
0c967e  bmovn 0xff10.0x6,0xff10.0x3
0c9682  bmov 0xfd50.0x5,0xff10.0x6
0c9686  jnb 0xfd50.0x8,0x0c970e
0c968a  mov r4,0x1812
0c968e  mov 0xd0f4,r4
0c9692  bset 0xfd50.0x6
0c9694  jb 0xfd30.0x8,0x0c9708
0c9698  jnb 0xfd78.0xb,0x0c96ca
0c969c  mov r12,#0x11e0
0c96a0  mov r13,#0x3d
0c96a4  mov r14,0xd198
0c96a8  calls 0x09749e
0c96ac  mov r12,#0x1416
0c96b0  mov r13,#0x3c
0c96b4  calls 0x0975ec
0c96b8  movbz r13,RL4
0c96ba  shl r13,#0x2
0c96bc  mov r12,0x1b52
0c96c0  calls 0x098df0
0c96c4  mov 0xd0f2,r4
0c96c8  jmpr cc_UC,0x0c9718
0c96ca  LAB_0c96ca: mov r12,#0x16e6
0c96ce  mov r13,#0x3d
0c96d2  mov r14,0xf6e2
0c96d6  calls 0x09749e
0c96da  mov r12,#0x11e0
0c96de  mov r13,#0x3d
0c96e2  mov r14,0xd198
0c96e6  calls 0x097440
0c96ea  mov r12,#0x142a
0c96ee  mov r13,#0x3c
0c96f2  calls 0x097624
0c96f6  movbz r13,RL4
0c96f8  shl r13,#0x2
0c96fa  mov r12,0x1b52
0c96fe  calls 0x098df0
0c9702  mov 0xd0f2,r4
0c9706  jmpr cc_UC,0x0c9718
0c9708  LAB_0c9708: mov 0xd0f2,0xff1c
0c970c  jmpr cc_UC,0x0c9718
0c970e  LAB_0c970e: mov 0xd0f4,0xff1c
0c9712  mov 0xd0f2,0xff1c
0c9716  bclr 0xfd50.0x6
0c9718  LAB_0c9718: mov r12,0xd0ca
0c971c  calls 0x098f44
0c9720  mov r5,0x203c
0c9724  cmp r4,r5
0c9726  jmpr cc_NC,0x0c9738
0c9728  mov r4,0xd0f6
0c972c  cmp r4,#0x0
0c972e  jmpr cc_EQ,0x0c9740
0c9730  sub r4,#0x1
0c9732  mov 0xd0f6,r4
0c9736  jmpr cc_UC,0x0c9740
0c9738  LAB_0c9738: mov r4,0x1f06
0c973c  mov 0xd0f6,r4
0c9740  LAB_0c9740: mov r12,0xd0ca
0c9744  calls 0x098f44
0c9748  mov r5,0x203a
0c974c  cmp r4,r5
0c974e  jmpr cc_NC,0x0c9760
0c9750  mov r4,0xd0f8
0c9754  cmp r4,#0x0
0c9756  jmpr cc_EQ,0x0c9768
0c9758  sub r4,#0x1
0c975a  mov 0xd0f8,r4
0c975e  jmpr cc_UC,0x0c9768
0c9760  LAB_0c9760: mov r4,0x1f08
0c9764  mov 0xd0f8,r4
0c9768  LAB_0c9768: bxor 0xfd50.0x7,0xfd1e.0x0
0c976c  add r0,#0x2
0c976e  mov r6,[r0+]
0c9770  mov r7,[r0+]
0c9772  mov r8,[r0+]
0c9774  mov r9,[r0+]
0c9776  rets
*/
