// crk_diag_1ms_adc_pp @ 0ab30c  (340 bytes)

/* Task 0x49 (1 ms event bit 12): samples injected ADC ch13 0xF90A (CKP bias/signal) over 50 ms
   (0xF1BD2=50), tracks max 0xCA36/min 0xCA38/pp 0xCA3A (lifetime 0xC2B6), flags DTC 0x13 if outside
   [250..509] or pp>66, re-triggers inject 0x4000 */

void crk_diag_1ms_adc_pp(void)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  short sVar4;
  short sVar5;
  char cVar6;
  byte bVar7;
  undefined2 uVar8;
  ushort uVar9;
  
  crk_diag_inhibit_adc_sync();
  uVar1 = DAT_00fdaa;
  if (((uVar1 & 0x1000) == 0) || (uVar1 = v_mon_flags_fd2c, (uVar1 & 0x400) != 0)) {
    uVar9 = 0;
  }
  else {
    uVar9 = 0x10;
    uVar3 = v_adc_ckp_inj;
    uVar1 = v_ckp_adc_max;
    uVar2 = v_ckp_adc_max;
    if (uVar3 != uVar2 && uVar1 <= uVar3) {
      v_ckp_adc_max = uVar3;
    }
    uVar1 = v_ckp_adc_min;
    if (uVar3 < uVar1) {
      v_ckp_adc_min = uVar3;
    }
    sVar4 = v_ckp_adc_max;
    sVar5 = v_ckp_adc_min;
    uVar1 = sVar4 - sVar5;
    v_ckp_adc_pp = uVar1;
    uVar2 = v_ckp_adc_pp_max_nvm;
    uVar3 = v_ckp_adc_pp_max_nvm;
    if (uVar1 != uVar3 && uVar2 <= uVar1) {
      v_ckp_adc_pp_max_nvm = uVar1;
    }
    cVar6 = v_ckp_adc_cnt;
    v_ckp_adc_cnt = cVar6 + '\x01';
    bVar7 = v_ckp_adc_cnt;
    if (bVar7 < c_ckp_adc_win_len) {
      uVar9 = 0;
    }
    else {
      uVar1 = v_ckp_adc_pp;
      if (((c_ckp_adc_pp_max < uVar1) || (uVar1 = v_ckp_adc_min, uVar1 < c_ckp_adc_lo_min)) ||
         (uVar1 = v_ckp_adc_max, c_ckp_adc_hi_max < uVar1)) {
        uVar9 = 0x12;
      }
      v_ckp_adc_cnt = 0;
      v_ckp_adc_max = 0;
      v_ckp_adc_pp = 0;
      v_ckp_adc_min = 0x3ff;
    }
    io_adc_inject_req(0x4000);
  }
  *(ushort *)((uint3)((ushort)PTR_DAT_0923da & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)((ushort)PTR_DAT_0923da & 0x3fff) + 0xf0000) & 0xffef | (uVar9 >> 4) << 4;
  if ((uVar9 >> 4 != 0) &&
     (((*(ushort *)((uint3)((ushort)PTR_DAT_0923da & 0x3fff) + 0xf0000) & 0x200) == 0 ||
      ((uVar9 & 0xf) != 0)))) {
    obd_fault_report_deb(0x13,uVar9,DAT_0f171b,DAT_0f1771,1);
  }
  uVar1 = PSW;
  uVar2 = PSW;
  PSW = uVar2 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
  uVar2 = PSW;
  uVar1 = v_sys_cfg_flags;
  v_sys_cfg_flags = uVar1 & 0xbfff | ((uVar2 & 0x40) >> 6) << 0xe;
  uVar1 = v_mon_flags_fd2c;
  if ((((uVar1 & 0x10) == 0) && (uVar1 = v_mon_flags_fd2c, (uVar1 & 8) == 0)) &&
     ((uVar1 = v_mon_flags_fd2c, (uVar1 & 4) == 0 &&
      (uVar1 = v_sys_cfg_flags, (uVar1 & 0x4000) == 0)))) {
    uVar1 = PSW;
    PSW = uVar1 & 0xffbf;
  }
  else {
    uVar1 = PSW;
    PSW = uVar1 | 0x40;
  }
  uVar2 = PSW;
  uVar1 = v_mon_flags_fd2c;
  v_mon_flags_fd2c = uVar1 & 0xffbf | uVar2 & 0x40;
  uVar1 = v_mon_flags_fd2c;
  if ((((uVar1 & 0x10) == 0) && (uVar1 = v_mon_flags_fd2c, (uVar1 & 4) == 0)) ||
     (c_ckp_limp_bypass != '\0')) {
    uVar1 = PSW;
    PSW = uVar1 & 0xffbf;
  }
  else {
    uVar1 = PSW;
    PSW = uVar1 | 0x40;
  }
  uVar8 = v_cam_crk_flags;
  uVar2 = PSW;
  uVar1 = v_cam_crk_flags;
  v_cam_crk_flags = uVar1 & 0xfbff | ((uVar2 & 0x40) >> 6) << 10;
  uVar1 = v_mon_flags_fd2c;
  v_mon_flags_fd2c = uVar1 & 0xffdf;
  return;
}


/* ---- disassembly ----
0ab30c  mov [-r0],r9
0ab30e  mov [-r0],r8
0ab310  calls 0x0ab478
0ab314  jnb 0xfdaa.0xc,0x0ab3a0
0ab318  jb 0xfd2c.0xa,0x0ab3a0
0ab31c  mov r9,#0x10
0ab320  mov r8,0xf90a
0ab324  cmp r8,0xca36
0ab328  jmpr cc_ULE,0x0ab32e
0ab32a  mov 0xca36,r8
0ab32e  LAB_0ab32e: cmp r8,0xca38
0ab332  jmpr cc_NC,0x0ab338
0ab334  mov 0xca38,r8
0ab338  LAB_0ab338: mov r4,0xca36
0ab33c  sub r4,0xca38
0ab340  mov 0xca3a,r4
0ab344  cmp r4,0xc2b6
0ab348  jmpr cc_ULE,0x0ab34e
0ab34a  mov 0xc2b6,r4
0ab34e  LAB_0ab34e: subb 0xe0f1,0xff1e
0ab352  movb RL4,0xe0f1
0ab356  cmpb RL4,0x1bd2
0ab35a  jmpr cc_C,0x0ab394
0ab35c  mov r4,0xca3a
0ab360  cmp r4,0x2100
0ab364  jmpr cc_UGT,0x0ab37a
0ab366  mov r5,0xca38
0ab36a  cmp r5,0x2104
0ab36e  jmpr cc_C,0x0ab37a
0ab370  mov r2,0xca36
0ab374  cmp r2,0x2102
0ab378  jmpr cc_ULE,0x0ab37e
0ab37a  LAB_0ab37a: mov r9,#0x12
0ab37e  LAB_0ab37e: movb 0xe0f1,0xff1c
0ab382  mov 0xca36,0xff1c
0ab386  mov 0xca3a,0xff1c
0ab38a  mov r4,#0x3ff
0ab38e  mov 0xca38,r4
0ab392  jmpr cc_UC,0x0ab396
0ab394  LAB_0ab394: mov r9,#0x0
0ab396  LAB_0ab396: mov r12,#0x4000
0ab39a  calls 0x0e318c
0ab39e  jmpr cc_UC,0x0ab3a2
0ab3a0  LAB_0ab3a0: mov r9,#0x0
0ab3a2  LAB_0ab3a2: mov r4,#0x10
0ab3a6  and r4,r9
0ab3a8  shr r4,#0x4
0ab3aa  mov r5,0x63da
0ab3ae  and r4,#0x1
0ab3b0  shl r4,#0x4
0ab3b2  mov r2,[r5]
0ab3b4  and r2,#0xffef
0ab3b8  or r2,r4
0ab3ba  shr r4,#0x4
0ab3bc  mov [r5],r2
0ab3be  cmp r4,#0x0
0ab3c0  jmpr cc_EQ,0x0ab400
0ab3c2  jmpr cc_UC,0x0ab3c4
0ab3c4  LAB_0ab3c4: mov r4,0x63da
0ab3c8  mov r5,[r4]
0ab3ca  jnb r5.0x9,0x0ab3de
0ab3ce  jmpr cc_UC,0x0ab3d0
0ab3d0  LAB_0ab3d0: mov r4,#0xf
0ab3d2  and r4,r9
0ab3d4  cmp r4,#0x0
0ab3d6  jmpr cc_NE,0x0ab3de
0ab3d8  jmpr cc_UC,0x0ab3da
0ab3da  LAB_0ab3da: movb RL4,#0x0
0ab3dc  jmpr cc_UC,0x0ab3fc
0ab3de  LAB_0ab3de: mov r4,#0x1
0ab3e0  mov [-r0],r4
0ab3e2  mov r12,#0x13
0ab3e6  mov r13,r9
0ab3e8  movbz r14,0x171b
0ab3ec  movbz r15,0x1771
0ab3f0  calls 0x0ae28c
0ab3f4  add r0,#0x2
0ab3f6  movb RL4,#0x0
0ab3f8  bmov r4.0x0,0xff10.0x6
0ab3fc  LAB_0ab3fc: movbs r4,RL4
0ab3fe  jmpr cc_UC,0x0ab40c
0ab400  LAB_0ab400: mov r4,0x63da
0ab404  mov r5,[r4]
0ab406  shr r5,#0x8
0ab408  and r5,#0x1
0ab40a  mov r4,r5
0ab40c  LAB_0ab40c: cmp r4,#0x0
0ab40e  bmovn 0xff10.0x6,0xff10.0x3
0ab412  bmov 0xfdf4.0xe,0xff10.0x6
0ab416  jb 0xfd2c.0x4,0x0ab42e
0ab41a  jmpr cc_UC,0x0ab41c
0ab41c  LAB_0ab41c: jb 0xfd2c.0x3,0x0ab42e
0ab420  jmpr cc_UC,0x0ab422
0ab422  LAB_0ab422: jb 0xfd2c.0x2,0x0ab42e
0ab426  jmpr cc_UC,0x0ab428
0ab428  LAB_0ab428: jb 0xfdf4.0xe,0x0ab42e
0ab42c  jmpr cc_UC,0x0ab432
0ab42e  LAB_0ab42e: bset 0xff10.0x6
0ab430  jmpr cc_UC,0x0ab434
0ab432  LAB_0ab432: bclr 0xff10.0x6
0ab434  LAB_0ab434: bmov 0xfd2c.0x6,0xff10.0x6
0ab438  jb 0xfd2c.0x4,0x0ab444
0ab43c  jmpr cc_UC,0x0ab43e
0ab43e  LAB_0ab43e: jb 0xfd2c.0x2,0x0ab444
0ab442  jmpr cc_UC,0x0ab452
0ab444  LAB_0ab444: movb RL4,0x225e
0ab448  cmpb RL4,#0x0
0ab44a  jmpr cc_EQ,0x0ab44e
0ab44c  jmpr cc_UC,0x0ab452
0ab44e  LAB_0ab44e: bset 0xff10.0x6
0ab450  jmpr cc_UC,0x0ab454
0ab452  LAB_0ab452: bclr 0xff10.0x6
0ab454  LAB_0ab454: bmov 0xfda6.0xa,0xff10.0x6
0ab458  bclr 0xfd2c.0x5
0ab45a  mov r8,[r0+]
0ab45c  mov r9,[r0+]
0ab45e  rets
*/
