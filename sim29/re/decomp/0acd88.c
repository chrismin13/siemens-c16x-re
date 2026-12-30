// eng_state_sm_seg @ 0acd88  (882 bytes)

/* Segment task 0x08 (sys_task_08_seg_a): master engine-mode state machine (0xE118: 0=stop, 1=crank,
   2=idle, 3=part-load, 4=overrun, 5=WOT); sets 0xFD30.8..15, uses maps 91fcc/91fec/92000, calls
   0dde06/0dddec */

void eng_state_sm_seg(void)

{
  ushort uVar1;
  ushort uVar2;
  undefined2 uVar3;
  byte bVar4;
  undefined1 uVar5;
  byte bVar6;
  undefined1 uVar7;
  byte bVar8;
  short sVar9;
  short sVar10;
  
  uVar7 = v_eng_state;
  switch(uVar7) {
  case 0:
    v_eng_state = 1;
    uVar1 = v_eng_state_flags;
    v_eng_state_flags = uVar1 | 0x200;
    uVar1 = v_eng_state_flags;
    v_eng_state_flags = uVar1 & 0xfeff;
    uVar1 = v_eng_state_flags;
    v_eng_state_flags = uVar1 & 0x7fff;
    break;
  case 1:
    uVar7 = v_ect;
    bVar6 = lib_map1d_u8_x8(0x5fcc,uVar7);
    bVar8 = v_rpm_u8;
    bVar4 = v_rpm_u8;
    if (bVar6 == bVar4 || bVar6 < bVar8) {
      uVar1 = v_mon_flags_fd2c;
      if ((uVar1 & 0x2000) == 0) {
        v_eng_state = 3;
        uVar1 = v_eng_state_flags;
        v_eng_state_flags = uVar1 | 0x800;
      }
      else {
        v_eng_state = 2;
        uVar1 = v_eng_state_flags;
        v_eng_state_flags = uVar1 | 0x400;
      }
      uVar1 = v_eng_state_flags;
      v_eng_state_flags = uVar1 & 0xfdff;
      uVar1 = v_eng_state_flags;
      v_eng_state_flags = uVar1 | 0x8000;
      sys_start_to_run_hook();
      bVar8 = v_ect;
      if (bVar8 < DAT_0f1f59) {
        DAT_00ca76 = DAT_0f1932;
        uVar7 = v_gear_mt;
        uVar7 = lib_step1d_u8_x8(0x5fec,uVar7);
        DAT_00e119 = uVar7;
      }
      else {
        DAT_00e119 = DAT_0f1cd7;
      }
    }
    break;
  case 2:
    bVar8 = v_rpm_u8;
    if (bVar8 < c_eng_stall_rpm_th) {
      v_eng_state = 1;
      uVar1 = v_eng_state_flags;
      v_eng_state_flags = uVar1 & 0xfbff;
      uVar1 = v_eng_state_flags;
      v_eng_state_flags = uVar1 | 0x200;
      uVar1 = v_eng_state_flags;
      v_eng_state_flags = uVar1 & 0x7fff;
      sys_eng_run_exit_hook();
    }
    else {
      uVar1 = v_mon_flags_fd2c;
      if ((((uVar1 & 0x2000) == 0) || (uVar1 = v_mon_state_flags, (uVar1 & 8) != 0)) ||
         (uVar1 = v_can_rx_flags_a, (uVar1 & 0x8000) != 0)) {
        v_eng_state = 3;
        uVar1 = v_eng_state_flags;
        v_eng_state_flags = uVar1 & 0xfbff;
        uVar1 = v_eng_state_flags;
        v_eng_state_flags = uVar1 | 0x800;
      }
      else {
        uVar3 = v_idle_err_neg_pt1;
        sVar9 = lib_mul_s16_u8_shr8(uVar3,DAT_0f1caa);
        sVar10 = v_idle_rpm_err;
        sVar10 = lib_add_u16_s16_sat_s16(DAT_0f1cac,sVar10 - sVar9);
        if (sVar10 < 1) {
          v_eng_state = 4;
          uVar1 = v_eng_state_flags;
          v_eng_state_flags = uVar1 & 0xfbff;
          uVar1 = v_eng_state_flags;
          v_eng_state_flags = uVar1 | 0x1000;
          DAT_00e11f = 0;
          uVar1 = v_baro_hist_flags;
          bVar8 = DAT_0f1ea4;
          if ((uVar1 & 0x1000) != 0) {
            uVar5 = v_rpm_u8;
            uVar7 = v_gear_mt;
            bVar8 = lib_map2d_u8_x8y8(0x6000,uVar5,uVar7);
          }
          uVar1 = v_eng_wot_io_flags;
          v_eng_wot_io_flags = uVar1 & 0xffbf;
          if (bVar8 != 0) {
            DAT_00f7dc = (ushort)bVar8;
            uVar1 = v_eng_wot_io_flags;
            v_eng_wot_io_flags = uVar1 | 0x40;
          }
          uVar1 = v_eng_wot_io_flags;
          v_eng_wot_io_flags = uVar1 & 0xff7f;
          if (DAT_0f1e95 != '\0') {
            eng_overrun_tmr_cb();
            uVar1 = v_eng_wot_io_flags;
            v_eng_wot_io_flags = uVar1 | 0x80;
          }
        }
      }
      eng_cold_delay_dec();
    }
    break;
  case 3:
    bVar8 = v_rpm_u8;
    if (bVar8 < c_eng_stall_rpm_th) {
      v_eng_state = 1;
      uVar1 = v_eng_state_flags;
      v_eng_state_flags = uVar1 & 0xf7ff;
      uVar1 = v_eng_state_flags;
      v_eng_state_flags = uVar1 | 0x200;
      uVar1 = v_eng_state_flags;
      v_eng_state_flags = uVar1 & 0x7fff;
      sys_eng_run_exit_hook();
    }
    else {
      uVar1 = v_mon_flags_fd2c;
      if ((((uVar1 & 0x2000) != 0) && (uVar1 = v_mon_state_flags, (uVar1 & 8) == 0)) &&
         (uVar1 = v_can_rx_flags_a, (uVar1 & 0x8000) == 0)) {
        sVar10 = v_idle_rpm_target;
        uVar1 = v_rpm_u16;
        uVar2 = v_rpm_u16;
        if (sVar10 + DAT_0f1cac == uVar2 || (ushort)(sVar10 + DAT_0f1cac) < uVar1) {
          v_eng_state = 4;
          uVar1 = v_eng_state_flags;
          v_eng_state_flags = uVar1 & 0xf7ff;
          uVar1 = v_eng_state_flags;
          v_eng_state_flags = uVar1 | 0x1000;
          DAT_00e11f = 0;
          uVar1 = v_baro_hist_flags;
          bVar8 = DAT_0f1ea4;
          if ((uVar1 & 0x1000) != 0) {
            uVar5 = v_rpm_u8;
            uVar7 = v_gear_mt;
            bVar8 = lib_map2d_u8_x8y8(0x6000,uVar5,uVar7);
          }
          uVar1 = v_eng_wot_io_flags;
          v_eng_wot_io_flags = uVar1 & 0xffbf;
          if (bVar8 != 0) {
            DAT_00f7dc = (ushort)bVar8;
            uVar1 = v_eng_wot_io_flags;
            v_eng_wot_io_flags = uVar1 | 0x40;
          }
          uVar1 = v_eng_wot_io_flags;
          v_eng_wot_io_flags = uVar1 & 0xff7f;
          if (DAT_0f1e95 != '\0') {
            eng_overrun_tmr_cb();
            uVar1 = v_eng_wot_io_flags;
            v_eng_wot_io_flags = uVar1 | 0x80;
          }
        }
        else {
          v_eng_state = 2;
          uVar1 = v_eng_state_flags;
          v_eng_state_flags = uVar1 & 0xf7ff;
          uVar1 = v_eng_state_flags;
          v_eng_state_flags = uVar1 | 0x400;
        }
      }
      eng_cold_delay_dec();
    }
    break;
  case 4:
    uVar1 = v_baro_hist_flags;
    if (((uVar1 & 0x1000) == 0) && (uVar1 = v_eng_wot_io_flags, (uVar1 & 0x200) != 0)) {
      if (DAT_0f1ea4 == 0) {
        uVar1 = v_eng_wot_io_flags;
        v_eng_wot_io_flags = uVar1 & 0xffbf;
      }
      else {
        DAT_00f7dc = (ushort)DAT_0f1ea4;
        uVar1 = v_eng_wot_io_flags;
        v_eng_wot_io_flags = uVar1 | 0x40;
      }
    }
    uVar1 = v_baro_hist_flags;
    uVar2 = v_eng_wot_io_flags;
    v_eng_wot_io_flags = uVar2 & 0xfdff | ((uVar1 & 0x1000) >> 0xc) << 9;
    uVar1 = v_mon_flags_fd2c;
    if ((((uVar1 & 0x2000) == 0) || (uVar1 = v_mon_state_flags, (uVar1 & 8) != 0)) ||
       (uVar1 = v_can_rx_flags_a, (uVar1 & 0x8000) != 0)) {
      v_eng_state = 3;
      uVar1 = v_eng_state_flags;
      v_eng_state_flags = uVar1 & 0xefff;
      uVar1 = v_eng_state_flags;
      v_eng_state_flags = uVar1 | 0x800;
      uVar1 = v_eng_wot_io_flags;
      v_eng_wot_io_flags = uVar1 & 0xfeff;
      eng_cold_delay_dec();
    }
    else {
      sVar10 = v_idle_rpm_target;
      uVar1 = v_rpm_u16;
      uVar2 = v_rpm_u16;
      if (sVar10 + DAT_0f1cac == uVar2 || (ushort)(sVar10 + DAT_0f1cac) < uVar1) {
        uVar1 = v_eng_wot_io_flags;
        if ((uVar1 & 0x100) == 0) {
          uVar7 = DAT_00e119;
          eng_overrun_rpm_chk(uVar7);
          uVar1 = PSW;
          if ((uVar1 & 0x40) != 0) {
            eng_overrun_exit_chk();
            uVar1 = PSW;
            if ((uVar1 & 0x40) != 0) {
              uVar1 = v_eng_wot_io_flags;
              v_eng_wot_io_flags = uVar1 | 0x100;
            }
          }
        }
        else {
          eng_overrun_rpm_chk(0);
          uVar1 = PSW;
          if (((uVar1 & 0x40) == 0) || (uVar1 = v_eng_wot_io_flags, (uVar1 & 1) != 0)) {
            uVar1 = v_eng_wot_io_flags;
            v_eng_wot_io_flags = uVar1 & 0xfeff;
          }
        }
        uVar1 = v_tq_flags_b;
        if ((((uVar1 & 0x8000) == 0) || (DAT_0f22ce == '\0')) &&
           ((uVar1 = v_eng_wot_io_flags, (uVar1 & 0x80) != 0 &&
            ((uVar1 = v_baro_hist_flags, (uVar1 & 0x1000) != 0 || (DAT_0f226e != '\0')))))) {
          eng_cold_delay_dec();
        }
        else {
          uVar1 = v_eng_wot_io_flags;
          if ((uVar1 & 0x100) == 0) {
            eng_cold_delay_dec();
          }
          else {
            uVar1 = v_eng_wot_io_flags;
            if (((uVar1 & 0x40) == 0) && (uVar1 = DAT_00fd72, (uVar1 & 0x4000) == 0)) {
              v_eng_state = 5;
              uVar1 = v_eng_state_flags;
              v_eng_state_flags = uVar1 & 0xefff;
              uVar1 = v_eng_state_flags;
              v_eng_state_flags = uVar1 | 0x2000;
              uVar1 = v_eng_wot_io_flags;
              v_eng_wot_io_flags = uVar1 & 0xfeff;
              DAT_00ca76 = DAT_0f1930;
              DAT_00e119 = DAT_0f1cd6;
            }
            else {
              eng_cold_delay_dec();
            }
          }
        }
      }
      else {
        v_eng_state = 2;
        uVar1 = v_eng_state_flags;
        v_eng_state_flags = uVar1 & 0xefff;
        uVar1 = v_eng_state_flags;
        v_eng_state_flags = uVar1 | 0x400;
        uVar1 = v_eng_wot_io_flags;
        v_eng_wot_io_flags = uVar1 & 0xfeff;
        eng_cold_delay_dec();
      }
    }
    uVar1 = v_eng_state_flags;
    if ((uVar1 & 0x1000) == 0) {
      DAT_00f7dc = 0;
      uVar1 = v_eng_wot_io_flags;
      v_eng_wot_io_flags = uVar1 & 0xffbf;
      DAT_00f7fe = 0;
      uVar1 = v_eng_wot_io_flags;
      v_eng_wot_io_flags = uVar1 & 0xff7f;
    }
    break;
  case 5:
    uVar1 = v_mon_flags_fd2c;
    if ((((uVar1 & 0x2000) == 0) || (uVar1 = v_mon_state_flags, (uVar1 & 8) != 0)) ||
       (uVar1 = v_can_rx_flags_a, (uVar1 & 0x8000) != 0)) {
      v_eng_state = 3;
      uVar1 = v_eng_state_flags;
      v_eng_state_flags = uVar1 & 0xdfff;
      uVar1 = v_eng_state_flags;
      v_eng_state_flags = uVar1 | 0x800;
    }
    else {
      eng_overrun_rpm_chk(0);
      uVar1 = PSW;
      if (((uVar1 & 0x40) == 0) || (uVar1 = v_eng_wot_io_flags, (uVar1 & 1) != 0)) {
        sVar10 = v_idle_rpm_target;
        uVar1 = v_rpm_u16;
        uVar2 = v_rpm_u16;
        if (sVar10 + DAT_0f1cac == uVar2 || (ushort)(sVar10 + DAT_0f1cac) < uVar1) {
          v_eng_state = 4;
          uVar1 = v_eng_state_flags;
          v_eng_state_flags = uVar1 & 0xdfff;
          uVar1 = v_eng_state_flags;
          v_eng_state_flags = uVar1 | 0x1000;
          DAT_00e11f = 0;
          uVar1 = v_baro_hist_flags;
          bVar8 = DAT_0f1ea4;
          if ((uVar1 & 0x1000) != 0) {
            uVar5 = v_rpm_u8;
            uVar7 = v_gear_mt;
            bVar8 = lib_map2d_u8_x8y8(0x6000,uVar5,uVar7);
          }
          uVar1 = v_eng_wot_io_flags;
          v_eng_wot_io_flags = uVar1 & 0xffbf;
          if (bVar8 != 0) {
            DAT_00f7dc = (ushort)bVar8;
            uVar1 = v_eng_wot_io_flags;
            v_eng_wot_io_flags = uVar1 | 0x40;
          }
          uVar1 = v_eng_wot_io_flags;
          v_eng_wot_io_flags = uVar1 & 0xff7f;
          if (DAT_0f1e95 != '\0') {
            eng_overrun_tmr_cb();
            uVar1 = v_eng_wot_io_flags;
            v_eng_wot_io_flags = uVar1 | 0x80;
          }
        }
        else {
          v_eng_state = 2;
          uVar1 = v_eng_state_flags;
          v_eng_state_flags = uVar1 & 0xdfff;
          uVar1 = v_eng_state_flags;
          v_eng_state_flags = uVar1 | 0x400;
        }
      }
    }
    break;
  default:
    v_eng_state = 0;
    uVar1 = v_eng_state_flags;
    v_eng_state_flags = uVar1 | 0x100;
    uVar1 = v_eng_state_flags;
    v_eng_state_flags = uVar1 & 0xfdff;
    uVar1 = v_eng_state_flags;
    v_eng_state_flags = uVar1 & 0xfbff;
    uVar1 = v_eng_state_flags;
    v_eng_state_flags = uVar1 & 0xf7ff;
    uVar1 = v_eng_state_flags;
    v_eng_state_flags = uVar1 & 0xefff;
    uVar1 = v_eng_state_flags;
    v_eng_state_flags = uVar1 & 0xdfff;
  }
  uVar1 = v_eng_wot_io_flags;
  v_eng_wot_io_flags = uVar1 & 0xfff7;
  return;
}


/* ---- disassembly ----
0acd88  mov [-r0],r9
0acd8a  mov [-r0],r7
0acd8c  mov [-r0],r6
0acd8e  movb RL7,#0x0
0acd90  movb RL4,0xe118
0acd94  cmpb RL4,#0x5
0acd96  default: jmpa cc_UGT,0x0ad0e0
0acd9a  movbz r4,RL4
0acd9c  shl r4,#0x1
0acd9e  add r4,#0x6028
0acda2  mov r4,[r4]
0acda4  switchD: jmpi cc_UC,[r4]
0acda6  caseD_0: movb RL4,#0x1
0acda8  movb 0xe118,RL4
0acdac  bset 0xfd30.0x9
0acdae  bclr 0xfd30.0x8
0acdb0  bclr 0xfd30.0xf
0acdb2  jmpa cc_UC,0x0ad0f0
0acdb6  caseD_1: mov r12,#0x5fcc
0acdba  movbz r13,0xe30e
0acdbe  calls 0x0979ca
0acdc2  cmpb RL4,0xe2c0
0acdc6  jmpa cc_UGT,0x0ad0f0
0acdca  jnb 0xfd2c.0xd,0x0acdd8
0acdce  movb RL4,#0x2
0acdd0  movb 0xe118,RL4
0acdd4  bset 0xfd30.0xa
0acdd6  jmpr cc_UC,0x0acde0
0acdd8  LAB_0acdd8: movb RL4,#0x3
0acdda  movb 0xe118,RL4
0acdde  bset 0xfd30.0xb
0acde0  LAB_0acde0: bclr 0xfd30.0x9
0acde2  bset 0xfd30.0xf
0acde4  calls 0x0dde06
0acde8  movb RL4,0xe30e
0acdec  cmpb RL4,0x1f59
0acdf0  jmpr cc_NC,0x0ace0e
0acdf2  mov r4,0x1932
0acdf6  mov 0xca76,r4
0acdfa  mov r12,#0x5fec
0acdfe  movbz r13,0xe062
0ace02  calls 0x09836c
0ace06  movb 0xe119,RL4
0ace0a  jmpa cc_UC,0x0ad0f0
0ace0e  LAB_0ace0e: movb RL4,0x1cd7
0ace12  movb 0xe119,RL4
0ace16  jmpa cc_UC,0x0ad0f0
0ace1a  caseD_2: movb RL4,0xe2c0
0ace1e  cmpb RL4,0x1cdc
0ace22  jmpr cc_NC,0x0ace38
0ace24  movb RL5,#0x1
0ace26  movb 0xe118,RL5
0ace2a  bclr 0xfd30.0xa
0ace2c  bset 0xfd30.0x9
0ace2e  bclr 0xfd30.0xf
0ace30  calls 0x0dddec
0ace34  jmpa cc_UC,0x0ad0f0
0ace38  LAB_0ace38: jnb 0xfd2c.0xd,0x0ace48
0ace3c  jb 0xfd5a.0x3,0x0ace48
0ace40  mov r4,0xc946
0ace44  jnb r4.0xf,0x0ace54
0ace48  LAB_0ace48: movb RL4,#0x3
0ace4a  movb 0xe118,RL4
0ace4e  bclr 0xfd30.0xa
0ace50  bset 0xfd30.0xb
0ace52  jmpr cc_UC,0x0acebc
0ace54  LAB_0ace54: mov r12,0xd1b4
0ace58  movbz r13,0x1caa
0ace5c  calls 0x098e22
0ace60  mov r9,0xd1b0
0ace64  sub r9,r4
0ace66  mov r12,0x1cac
0ace6a  mov r13,r9
0ace6c  calls 0x098570
0ace70  cmp r4,#0x0
0ace72  jmpr cc_SGT,0x0acebc
0ace74  movb RL4,#0x4
0ace76  movb 0xe118,RL4
0ace7a  bclr 0xfd30.0xa
0ace7c  bset 0xfd30.0xc
0ace7e  movb 0xe11f,0xff1c
0ace82  jb 0xfd1c.0xc,0x0ace8c
0ace86  movb RL6,0x1ea4
0ace8a  jmpr cc_UC,0x0ace9e
0ace8c  LAB_0ace8c: mov r12,#0x6000
0ace90  movbz r13,0xe2c0
0ace94  movbz r14,0xe062
0ace98  calls 0x0978a6
0ace9c  movb RL6,RL4
0ace9e  LAB_0ace9e: bclr 0xfd32.0x6
0acea0  cmpb RL6,#0x0
0acea2  jmpr cc_ULE,0x0aceac
0acea4  movbz r4,RL6
0acea6  mov 0xf7dc,r4
0aceaa  bset 0xfd32.0x6
0aceac  LAB_0aceac: bclr 0xfd32.0x7
0aceae  movb RL4,0x1e95
0aceb2  cmpb RL4,#0x0
0aceb4  jmpr cc_ULE,0x0acebc
0aceb6  calls 0x0ad0fe
0aceba  bset 0xfd32.0x7
0acebc  LAB_0acebc: calls 0x0ad2dc
0acec0  jmpa cc_UC,0x0ad0f0
0acec4  caseD_3: movb RL4,0xe2c0
0acec8  cmpb RL4,0x1cdc
0acecc  jmpr cc_NC,0x0acee2
0acece  movb RL5,#0x1
0aced0  movb 0xe118,RL5
0aced4  bclr 0xfd30.0xb
0aced6  bset 0xfd30.0x9
0aced8  bclr 0xfd30.0xf
0aceda  calls 0x0dddec
0acede  jmpa cc_UC,0x0ad0f0
0acee2  LAB_0acee2: jnb 0xfd2c.0xd,0x0acf54
0acee6  jb 0xfd5a.0x3,0x0acf54
0aceea  mov r4,0xc946
0aceee  jb r4.0xf,0x0acf54
0acef2  mov r5,0xd1ac
0acef6  add r5,0x1cac
0acefa  cmp r5,0xd198
0acefe  jmpr cc_UGT,0x0acf4a
0acf00  movb RL4,#0x4
0acf02  movb 0xe118,RL4
0acf06  bclr 0xfd30.0xb
0acf08  bset 0xfd30.0xc
0acf0a  movb 0xe11f,0xff1c
0acf0e  jb 0xfd1c.0xc,0x0acf18
0acf12  movb RL6,0x1ea4
0acf16  jmpr cc_UC,0x0acf2a
0acf18  LAB_0acf18: mov r12,#0x6000
0acf1c  movbz r13,0xe2c0
0acf20  movbz r14,0xe062
0acf24  calls 0x0978a6
0acf28  movb RL6,RL4
0acf2a  LAB_0acf2a: bclr 0xfd32.0x6
0acf2c  cmpb RL6,#0x0
0acf2e  jmpr cc_ULE,0x0acf38
0acf30  movbz r4,RL6
0acf32  mov 0xf7dc,r4
0acf36  bset 0xfd32.0x6
0acf38  LAB_0acf38: bclr 0xfd32.0x7
0acf3a  movb RL4,0x1e95
0acf3e  cmpb RL4,#0x0
0acf40  jmpr cc_ULE,0x0acf54
0acf42  calls 0x0ad0fe
0acf46  bset 0xfd32.0x7
0acf48  jmpr cc_UC,0x0acf54
0acf4a  LAB_0acf4a: movb RL4,#0x2
0acf4c  movb 0xe118,RL4
0acf50  bclr 0xfd30.0xb
0acf52  bset 0xfd30.0xa
0acf54  LAB_0acf54: calls 0x0ad2dc
0acf58  jmpa cc_UC,0x0ad0f0
0acf5c  caseD_4: jb 0xfd1c.0xc,0x0acf78
0acf60  jnb 0xfd32.0x9,0x0acf78
0acf64  movb RL6,0x1ea4
0acf68  cmpb RL6,#0x0
0acf6a  jmpr cc_ULE,0x0acf76
0acf6c  movbz r4,RL6
0acf6e  mov 0xf7dc,r4
0acf72  bset 0xfd32.0x6
0acf74  jmpr cc_UC,0x0acf78
0acf76  LAB_0acf76: bclr 0xfd32.0x6
0acf78  LAB_0acf78: bmov 0xfd32.0x9,0xfd1c.0xc
0acf7c  jnb 0xfd2c.0xd,0x0acf8c
0acf80  jb 0xfd5a.0x3,0x0acf8c
0acf84  mov r4,0xc946
0acf88  jnb r4.0xf,0x0acf9e
0acf8c  LAB_0acf8c: movb RL4,#0x3
0acf8e  movb 0xe118,RL4
0acf92  bclr 0xfd30.0xc
0acf94  bset 0xfd30.0xb
0acf96  bclr 0xfd32.0x8
0acf98  calls 0x0ad2dc
0acf9c  jmpr cc_UC,0x0ad040
0acf9e  LAB_0acf9e: mov r4,0xd1ac
0acfa2  add r4,0x1cac
0acfa6  cmp r4,0xd198
0acfaa  jmpr cc_ULE,0x0acfbe
0acfac  movb RL4,#0x2
0acfae  movb 0xe118,RL4
0acfb2  bclr 0xfd30.0xc
0acfb4  bset 0xfd30.0xa
0acfb6  bclr 0xfd32.0x8
0acfb8  calls 0x0ad2dc
0acfbc  jmpr cc_UC,0x0ad040
0acfbe  LAB_0acfbe: jb 0xfd32.0x8,0x0acfda
0acfc2  movbz r12,0xe119
0acfc6  calls 0x0ad2f8
0acfca  jnb 0xff10.0x6,0x0acfea
0acfce  calls 0x0ad362
0acfd2  jnb 0xff10.0x6,0x0acfea
0acfd6  bset 0xfd32.0x8
0acfd8  jmpr cc_UC,0x0acfea
0acfda  LAB_0acfda: movbz r12,RL7
0acfdc  calls 0x0ad2f8
0acfe0  jnb 0xff10.0x6,0x0acfe8
0acfe4  jnb 0xfd32.0x0,0x0acfea
0acfe8  LAB_0acfe8: bclr 0xfd32.0x8
0acfea  LAB_0acfea: jnb 0xfd82.0xf,0x0acff6
0acfee  movb RL4,0x22ce
0acff2  cmpb RL4,#0x0
0acff4  jmpr cc_NE,0x0ad006
0acff6  LAB_0acff6: jnb 0xfd32.0x7,0x0ad006
0acffa  jb 0xfd1c.0xc,0x0ad03c
0acffe  movb RL4,0x226e
0ad002  cmpb RL4,#0x0
0ad004  jmpr cc_NE,0x0ad03c
0ad006  LAB_0ad006: jnb 0xfd32.0x8,0x0ad036
0ad00a  jb 0xfd32.0x6,0x0ad030
0ad00e  jb 0xfd72.0xe,0x0ad030
0ad012  movb RL4,#0x5
0ad014  movb 0xe118,RL4
0ad018  bclr 0xfd30.0xc
0ad01a  bset 0xfd30.0xd
0ad01c  bclr 0xfd32.0x8
0ad01e  mov r4,0x1930
0ad022  mov 0xca76,r4
0ad026  movb RL4,0x1cd6
0ad02a  movb 0xe119,RL4
0ad02e  jmpr cc_UC,0x0ad040
0ad030  LAB_0ad030: calls 0x0ad2dc
0ad034  jmpr cc_UC,0x0ad040
0ad036  LAB_0ad036: calls 0x0ad2dc
0ad03a  jmpr cc_UC,0x0ad040
0ad03c  LAB_0ad03c: calls 0x0ad2dc
0ad040  LAB_0ad040: jb 0xfd30.0xc,0x0ad0f0
0ad044  mov 0xf7dc,0xff1c
0ad048  bclr 0xfd32.0x6
0ad04a  mov 0xf7fe,0xff1c
0ad04e  bclr 0xfd32.0x7
0ad050  jmpr cc_UC,0x0ad0f0
0ad052  caseD_5: jnb 0xfd2c.0xd,0x0ad062
0ad056  jb 0xfd5a.0x3,0x0ad062
0ad05a  mov r4,0xc946
0ad05e  jnb r4.0xf,0x0ad06e
0ad062  LAB_0ad062: movb RL4,#0x3
0ad064  movb 0xe118,RL4
0ad068  bclr 0xfd30.0xd
0ad06a  bset 0xfd30.0xb
0ad06c  jmpr cc_UC,0x0ad0f0
0ad06e  LAB_0ad06e: movbz r12,RL7
0ad070  calls 0x0ad2f8
0ad074  jnb 0xff10.0x6,0x0ad07c
0ad078  jnb 0xfd32.0x0,0x0ad0f0
0ad07c  LAB_0ad07c: mov r4,0xd1ac
0ad080  add r4,0x1cac
0ad084  cmp r4,0xd198
0ad088  jmpr cc_ULE,0x0ad096
0ad08a  movb RL4,#0x2
0ad08c  movb 0xe118,RL4
0ad090  bclr 0xfd30.0xd
0ad092  bset 0xfd30.0xa
0ad094  jmpr cc_UC,0x0ad0f0
0ad096  LAB_0ad096: movb RL4,#0x4
0ad098  movb 0xe118,RL4
0ad09c  bclr 0xfd30.0xd
0ad09e  bset 0xfd30.0xc
0ad0a0  movb 0xe11f,0xff1c
0ad0a4  jb 0xfd1c.0xc,0x0ad0ae
0ad0a8  movb RL6,0x1ea4
0ad0ac  jmpr cc_UC,0x0ad0c0
0ad0ae  LAB_0ad0ae: mov r12,#0x6000
0ad0b2  movbz r13,0xe2c0
0ad0b6  movbz r14,0xe062
0ad0ba  calls 0x0978a6
0ad0be  movb RL6,RL4
0ad0c0  LAB_0ad0c0: bclr 0xfd32.0x6
0ad0c2  cmpb RL6,#0x0
0ad0c4  jmpr cc_ULE,0x0ad0ce
0ad0c6  movbz r4,RL6
0ad0c8  mov 0xf7dc,r4
0ad0cc  bset 0xfd32.0x6
0ad0ce  LAB_0ad0ce: bclr 0xfd32.0x7
0ad0d0  movb RL4,0x1e95
0ad0d4  cmpb RL4,#0x0
0ad0d6  jmpr cc_ULE,0x0ad0f0
0ad0d8  calls 0x0ad0fe
0ad0dc  bset 0xfd32.0x7
0ad0de  jmpr cc_UC,0x0ad0f0
0ad0e0  LAB_0ad0e0: movb 0xe118,0xff1c
0ad0e4  bset 0xfd30.0x8
0ad0e6  bclr 0xfd30.0x9
0ad0e8  bclr 0xfd30.0xa
0ad0ea  bclr 0xfd30.0xb
0ad0ec  bclr 0xfd30.0xc
0ad0ee  bclr 0xfd30.0xd
0ad0f0  LAB_0ad0f0: bclr 0xfd32.0x3
0ad0f2  mov r6,[r0+]
0ad0f4  mov r7,[r0+]
0ad0f6  mov r9,[r0+]
0ad0f8  rets
*/
