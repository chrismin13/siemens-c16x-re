// evap_cond_arbitrate_20ms @ 0a9284  (428 bytes)

/* Called every 20 ms from evap_sm_10ms 0a9b52: computes manifold dP 0xC984=baro-MAP, high-RPM cut
   0xFD28.7, steady-state 0xFD28.5, DFCO/lambda-window timers 0xF81A/1C/34 -> purge mode 0xE0E4
   (0..4) */

void evap_cond_arbitrate_20ms(void)

{
  short sVar1;
  undefined2 uVar2;
  byte bVar3;
  ushort uVar4;
  char cVar5;
  undefined2 uVar6;
  ushort uVar7;
  ushort uVar8;
  
  uVar2 = v_air_p_ambient;
  uVar6 = v_air_map_model;
  uVar6 = lib_sub_u16_sat_s16(uVar2,uVar6);
  v_evap_dp = uVar6;
  uVar7 = lib_sub_sat_u16(DAT_0f1ce0,DAT_0f1cd4);
  uVar8 = v_rpm_u16;
  uVar4 = v_rpm_u16;
  if (uVar7 == uVar4 || uVar7 < uVar8) {
    uVar8 = v_rpm_u16;
    if (DAT_0f1ce0 < uVar8) {
      uVar8 = v_fan_evap_flags_fd28;
      v_fan_evap_flags_fd28 = uVar8 | 0x80;
    }
  }
  else {
    uVar8 = v_fan_evap_flags_fd28;
    v_fan_evap_flags_fd28 = uVar8 & 0xff7f;
  }
  uVar6 = DAT_00c98a;
  uVar2 = v_air_charge;
  uVar8 = lib_absdiff_u16(uVar6,uVar2);
  if (uVar8 < c_evap_chg_delta_max) {
    uVar6 = DAT_00c988;
    uVar2 = v_rpm_u16;
    uVar8 = lib_absdiff_u16(uVar6,uVar2);
    if (uVar8 < DAT_0f1cc2) {
      uVar8 = v_fan_evap_flags_fd28;
      if ((uVar8 & 0x20) == 0) {
        uVar8 = DAT_00c986;
        if (uVar8 < c_evap_steady_cnt) {
          DAT_00c986 = uVar8 + 1;
        }
        else {
          uVar8 = v_fan_evap_flags_fd28;
          v_fan_evap_flags_fd28 = uVar8 | 0x20;
        }
      }
      goto LAB_0a930a;
    }
  }
  uVar8 = v_fan_evap_flags_fd28;
  v_fan_evap_flags_fd28 = uVar8 & 0xffdf;
  DAT_00c986 = 0;
  uVar6 = v_air_charge;
  DAT_00c98a = uVar6;
  uVar6 = v_rpm_u16;
  DAT_00c988 = uVar6;
LAB_0a930a:
  uVar8 = v_eng_state_flags;
  if ((uVar8 & 0x1000) == 0) {
    uVar8 = v_fan_evap_flags_fd28;
    v_fan_evap_flags_fd28 = uVar8 & 0xf7ff;
  }
  else {
    uVar8 = v_fan_evap_flags_fd28;
    if ((uVar8 & 0x800) == 0) {
      uVar8 = v_fan_evap_flags_fd28;
      v_fan_evap_flags_fd28 = uVar8 | 0x40;
      DAT_00f81a = DAT_0f1e3e;
      uVar8 = v_fan_evap_flags_fd28;
      v_fan_evap_flags_fd28 = uVar8 | 0x800;
    }
  }
  uVar8 = v_lam_bank1_struct;
  if (((uVar8 & 4) == 0) && (uVar8 = v_lam_bank1_struct, (uVar8 & 8) == 0)) {
    uVar8 = v_fan_evap_flags_fd28;
    if ((uVar8 & 0x100) == 0) {
      uVar8 = v_fan_evap_flags_fd28;
      v_fan_evap_flags_fd28 = uVar8 | 0x100;
      DAT_00f81c = DAT_0f1e86;
    }
  }
  else {
    uVar8 = v_fan_evap_flags_fd28;
    v_fan_evap_flags_fd28 = uVar8 | 0x200;
    uVar8 = v_fan_evap_flags_fd28;
    v_fan_evap_flags_fd28 = uVar8 & 0xfeff;
  }
  sVar1 = DAT_00ce74;
  if (((sVar1 <= DAT_0f1afe) || (DAT_0f1b00 <= sVar1)) &&
     (uVar8 = v_fan_evap_flags_fd28, (uVar8 & 0x400) == 0)) {
    uVar8 = v_fan_evap_flags_fd28;
    v_fan_evap_flags_fd28 = uVar8 | 0x400;
    DAT_00f834 = DAT_0f1e78;
  }
  uVar6 = v_evap_vapor_conc;
  uVar8 = PSW;
  uVar4 = PSW;
  PSW = uVar4 & 0xffbf | ((uVar8 & 8) >> 3 ^ 1) << 6;
  uVar4 = PSW;
  uVar8 = v_fan_evap_flags_fd28;
  v_fan_evap_flags_fd28 = uVar8 & 0xffef | ((uVar4 & 0x40) >> 6) << 4;
  v_evap_cond_mode = 0;
  uVar8 = v_inj_cut_flags;
  if ((((((uVar8 & 0x20) == 0) && (uVar8 = v_obd_byp_clutch_flags, (uVar8 & 1) == 0)) &&
       ((sVar1 = v_evap_dp, DAT_0f1d52 <= sVar1 &&
        ((uVar8 = v_eng_state_flags, (uVar8 & 0x400) == 0 ||
         (bVar3 = v_air_port_temp_thr, c_evap_idle_temp_min <= bVar3)))))) &&
      (uVar8 = v_fan_evap_flags_fd28, (uVar8 & 0x40) == 0)) &&
     (uVar8 = v_fan_evap_flags_fd28, (uVar8 & 0x80) == 0)) {
    uVar8 = v_lam_bank1_struct;
    if (((((uVar8 & 1) == 0) || (uVar8 = v_obd_byp_clutch_flags, (uVar8 & 2) != 0)) ||
        (uVar8 = v_fan_evap_flags_fd28, (uVar8 & 0x200) != 0)) ||
       (uVar8 = v_eng_state_flags, (uVar8 & 0x1000) != 0)) {
      v_evap_cond_mode = 2;
    }
    else {
      uVar8 = v_fan_evap_flags_fd28;
      if (((uVar8 & 0x400) == 0) && (uVar8 = v_fan_evap_flags_fd28, (uVar8 & 0x20) != 0)) {
        v_evap_cond_mode = 4;
        bVar3 = v_rpm_u8;
        if (((c_evap_rpm_min < bVar3) &&
            ((bVar3 < DAT_0f1c96 && (bVar3 = v_air_charge._1_1_, DAT_0f1b54 < bVar3)))) &&
           (bVar3 < DAT_0f1b55)) {
          v_evap_cond_mode = 3;
          cVar5 = v_evap_sm_state;
          if (cVar5 == '\x03') {
            uVar8 = v_fan_evap_flags_fd28;
            v_fan_evap_flags_fd28 = uVar8 | 0x10;
          }
        }
      }
    }
    uVar8 = v_obd_byp_clutch_flags;
    if ((((uVar8 & 4) != 0) || (uVar8 = v_obd_byp_clutch_flags, (uVar8 & 8) != 0)) ||
       (uVar8 = v_obd_byp_clutch_flags, (uVar8 & 0x10) != 0)) {
      v_evap_cond_mode = 1;
    }
    return;
  }
  v_evap_cond_mode = 1;
  return;
}


/* ---- disassembly ----
0a9284  mov r12,0xd0d8
0a9288  mov r13,0xd05c
0a928c  calls 0x098ffa
0a9290  mov 0xc984,r4
0a9294  mov r12,0x1ce0
0a9298  mov r13,0x1cd4
0a929c  calls 0x09909e
0a92a0  cmp r4,0xd198
0a92a4  jmpr cc_ULE,0x0a92aa
0a92a6  bclr 0xfd28.0x7
0a92a8  jmpr cc_UC,0x0a92b6
0a92aa  LAB_0a92aa: mov r4,0xd198
0a92ae  cmp r4,0x1ce0
0a92b2  jmpr cc_ULE,0x0a92b6
0a92b4  bset 0xfd28.0x7
0a92b6  LAB_0a92b6: mov r12,0xc98a
0a92ba  mov r13,0xd046
0a92be  calls 0x099070
0a92c2  cmp r4,0x1b6c
0a92c6  jmpr cc_NC,0x0a92f4
0a92c8  mov r12,0xc988
0a92cc  mov r13,0xd198
0a92d0  calls 0x099070
0a92d4  cmp r4,0x1cc2
0a92d8  jmpr cc_NC,0x0a92f4
0a92da  jb 0xfd28.0x5,0x0a930a
0a92de  mov r4,0xc986
0a92e2  cmp r4,0x195e
0a92e6  jmpr cc_NC,0x0a92f0
0a92e8  add r4,#0x1
0a92ea  mov 0xc986,r4
0a92ee  jmpr cc_UC,0x0a930a
0a92f0  LAB_0a92f0: bset 0xfd28.0x5
0a92f2  jmpr cc_UC,0x0a930a
0a92f4  LAB_0a92f4: bclr 0xfd28.0x5
0a92f6  mov 0xc986,0xff1c
0a92fa  mov r4,0xd046
0a92fe  mov 0xc98a,r4
0a9302  mov r5,0xd198
0a9306  mov 0xc988,r5
0a930a  LAB_0a930a: jnb 0xfd30.0xc,0x0a9320
0a930e  jb 0xfd28.0xb,0x0a9322
0a9312  bset 0xfd28.0x6
0a9314  mov r4,0x1e3e
0a9318  mov 0xf81a,r4
0a931c  bset 0xfd28.0xb
0a931e  jmpr cc_UC,0x0a9322
0a9320  LAB_0a9320: bclr 0xfd28.0xb
0a9322  LAB_0a9322: mov r4,0xce28
0a9326  and r4,#0x4
0a9328  cmp r4,#0x0
0a932a  jmpr cc_NE,0x0a9348
0a932c  mov r4,0xce28
0a9330  and r4,#0x8
0a9334  cmp r4,#0x0
0a9336  jmpr cc_NE,0x0a9348
0a9338  jb 0xfd28.0x8,0x0a934c
0a933c  bset 0xfd28.0x8
0a933e  mov r4,0x1e86
0a9342  mov 0xf81c,r4
0a9346  jmpr cc_UC,0x0a934c
0a9348  LAB_0a9348: bset 0xfd28.0x9
0a934a  bclr 0xfd28.0x8
0a934c  LAB_0a934c: mov r4,0xce74
0a9350  cmp r4,0x1afe
0a9354  jmpr cc_SLE,0x0a935c
0a9356  cmp r4,0x1b00
0a935a  jmpr cc_SLT,0x0a936a
0a935c  LAB_0a935c: jb 0xfd28.0xa,0x0a936a
0a9360  bset 0xfd28.0xa
0a9362  mov r4,0x1e78
0a9366  mov 0xf834,r4
0a936a  LAB_0a936a: mov r4,0xc9f0
0a936e  cmp r4,0x189a
0a9372  jmpr cc_ULE,0x0a9378
0a9374  movb RL4,#0x1
0a9376  jmpr cc_UC,0x0a937a
0a9378  LAB_0a9378: movb RL4,#0x0
0a937a  LAB_0a937a: movb RL5,#0x0
0a937c  bmov r5.0x0,0xfd28.0xc
0a9380  andb RL5,RL4
0a9382  cmpb RL5,#0x0
0a9384  bmovn 0xff10.0x6,0xff10.0x3
0a9388  bmov 0xfd28.0x4,0xff10.0x6
0a938c  movb 0xe0e4,0xff1c
0a9390  jb 0xfd3e.0x5,0x0a93b8
0a9394  jb 0xfd12.0x0,0x0a93b8
0a9398  mov r4,0xc984
0a939c  cmp r4,0x1d52
0a93a0  jmpr cc_SLT,0x0a93b8
0a93a2  jnb 0xfd30.0xa,0x0a93b0
0a93a6  movb RL4,0xe26b
0a93aa  cmpb RL4,0x200a
0a93ae  jmpr cc_C,0x0a93b8
0a93b0  LAB_0a93b0: jb 0xfd28.0x6,0x0a93b8
0a93b4  jnb 0xfd28.0x7,0x0a93c0
0a93b8  LAB_0a93b8: movb RL4,#0x1
0a93ba  movb 0xe0e4,RL4
0a93be  rets
0a93c0  LAB_0a93c0: mov r4,0xce28
0a93c4  and r4,#0x1
0a93c6  cmp r4,#0x0
0a93c8  jmpr cc_EQ,0x0a93d6
0a93ca  jb 0xfd12.0x1,0x0a93d6
0a93ce  jb 0xfd28.0x9,0x0a93d6
0a93d2  jnb 0xfd30.0xc,0x0a93de
0a93d6  LAB_0a93d6: movb RL4,#0x2
0a93d8  movb 0xe0e4,RL4
0a93dc  jmpr cc_UC,0x0a941c
0a93de  LAB_0a93de: jb 0xfd28.0xa,0x0a941c
0a93e2  jnb 0xfd28.0x5,0x0a941c
0a93e6  movb RL4,#0x4
0a93e8  movb 0xe0e4,RL4
0a93ec  movb RL5,0xe2c0
0a93f0  cmpb RL5,0x1c95
0a93f4  jmpr cc_ULE,0x0a941c
0a93f6  cmpb RL5,0x1c96
0a93fa  jmpr cc_NC,0x0a941c
0a93fc  movb RL3,0xd047
0a9400  cmpb RL3,0x1b54
0a9404  jmpr cc_ULE,0x0a941c
0a9406  cmpb RL3,0x1b55
0a940a  jmpr cc_NC,0x0a941c
0a940c  movb RL2,#0x3
0a940e  movb 0xe0e4,RL2
0a9412  movb RL4,0xe0e9
0a9416  cmpb RL4,#0x3
0a9418  jmpr cc_NE,0x0a941c
0a941a  bset 0xfd28.0x4
0a941c  LAB_0a941c: jb 0xfd12.0x2,0x0a9428
0a9420  jb 0xfd12.0x3,0x0a9428
0a9424  jnb 0xfd12.0x4,0x0a942e
0a9428  LAB_0a9428: movb RL4,#0x1
0a942a  movb 0xe0e4,RL4
0a942e  LAB_0a942e: rets
*/
