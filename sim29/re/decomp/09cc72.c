// ac_clutch_sm_task @ 09cc72  (506 bytes)

/* Task 0x29 (100 ms / 10 ms Q2): 5-state A/C compressor clutch controller (v_ac_state 0xC8DA:
   0=start delay, 1=off, 2=engage delay 910b2, 3=release delay 910ba, 4=engaged) with pressure
   range, WOT/ECT/RPM cutouts, cold-start pulse, drives 09d1ee */

void ac_clutch_sm_task(void)

{
  short sVar1;
  ushort uVar2;
  byte bVar3;
  ushort uVar4;
  byte bVar5;
  undefined1 uVar6;
  byte bVar7;
  char cVar8;
  undefined2 uVar9;
  
  ac_req_and_equip_detect();
  ac_rpm_hi_hyst();
  ac_rpm_lo_hyst();
  if (c_ac_tq_mode != '\0') {
    bVar3 = v_ac_press;
    if (bVar3 < c_ac_press_lo_th) {
      uVar2 = v_ac_ctrl_flags;
      v_ac_ctrl_flags = uVar2 | 2;
    }
    else {
      bVar5 = lib_add_sat_u8(c_ac_press_lo_th,DAT_0f17b9);
      bVar3 = v_ac_press;
      if (bVar5 < bVar3) {
        uVar2 = v_ac_ctrl_flags;
        v_ac_ctrl_flags = uVar2 & 0xfffd;
      }
    }
    bVar3 = v_ac_press;
    if (c_ac_press_hi_th < bVar3) {
      uVar2 = v_ac_ctrl_flags;
      v_ac_ctrl_flags = uVar2 | 4;
    }
    else {
      bVar7 = lib_sub_sat_u8(c_ac_press_hi_th,DAT_0f17b8);
      bVar3 = v_ac_press;
      bVar5 = v_ac_press;
      if (bVar7 != bVar5 && bVar3 <= bVar7) {
        uVar2 = v_ac_ctrl_flags;
        v_ac_ctrl_flags = uVar2 & 0xfffb;
      }
    }
  }
  uVar2 = v_ac_ctrl_flags;
  if ((uVar2 & 8) == 0) {
    cVar8 = DAT_00e014;
    DAT_00e014 = cVar8 + '\x01';
    cVar8 = DAT_00e014;
    if (cVar8 == '\n') goto LAB_09ccde;
    bVar3 = DAT_00e014;
    if (10 < bVar3) {
      DAT_00e014 = 1;
    }
  }
  else {
LAB_09ccde:
    uVar2 = v_mon_flags_fd18;
    if ((uVar2 & 0x20) == 0) {
LAB_09ccea:
      uVar2 = v_ac_ctrl_flags;
      if ((uVar2 & 0x2000) != 0) {
        uVar6 = v_amb_temp;
        uVar9 = lib_map1d_u16_x8(0x50d2,uVar6);
        DAT_00c8e6 = uVar9;
      }
    }
    else {
      ac_press_in_range_check();
      uVar2 = PSW;
      if ((uVar2 & 0x40) == 0) goto LAB_09ccea;
    }
    uVar2 = v_ac_ctrl_flags;
    if (((uVar2 & 0x2000) == 0) && (sVar1 = DAT_00c8e6, sVar1 != 0)) {
      uVar9 = lib_sub_sat_u16(sVar1,1);
      DAT_00c8e6 = uVar9;
    }
    uVar2 = v_eng_state_flags;
    if ((uVar2 & 0x20) == 0) {
      uVar2 = v_eng_state_flags;
      if (((uVar2 & 0x100) == 0) && (uVar2 = v_ac_ctrl_flags, (uVar2 & 0x4000) != 0)) {
        DAT_00c8e4 = DAT_0f194c;
      }
    }
    else {
      sVar1 = DAT_00c8e4;
      if (sVar1 != 0) {
        uVar9 = lib_sub_sat_u16(sVar1,1);
        DAT_00c8e4 = uVar9;
      }
    }
    uVar4 = v_eng_state_flags;
    uVar2 = v_ac_ctrl_flags;
    v_ac_ctrl_flags = uVar2 & 0xbfff | ((uVar4 & 0x20) >> 5) << 0xe;
    uVar2 = DAT_00c8de;
    if (uVar2 < 2) {
      v_ac_wot_cut_cnt = 0;
      DAT_00c8de = 0;
    }
    else {
      uVar9 = lib_sub_sat_u16(uVar2,1);
      DAT_00c8de = uVar9;
    }
    sVar1 = v_ac_state;
    if (sVar1 != 0) {
      ac_ect_reengage_ok();
      uVar9 = v_ac_ctrl_flags;
      uVar4 = PSW;
      uVar2 = v_ac_ctrl_flags;
      v_ac_ctrl_flags = uVar2 & 0xffdf | ((uVar4 & 0x40) >> 6) << 5;
      ac_wot_cutout_eval();
      uVar4 = PSW;
      uVar2 = v_ac_ctrl_flags;
      v_ac_ctrl_flags = uVar2 & 0xffbf | uVar4 & 0x40;
    }
    uVar2 = v_can_rx_flags_b;
    if ((uVar2 & 0x40) == 0) {
      DAT_00e01a = 0;
    }
    else {
      uVar2 = v_ac_ctrl_flags;
      if ((uVar2 & 0x8000) == 0) {
        DAT_00e01a = DAT_0f1e61;
      }
      else {
        cVar8 = DAT_00e01a;
        if (cVar8 != '\0') {
          uVar6 = lib_sub_sat_u8(cVar8,1);
          DAT_00e01a = uVar6;
        }
      }
    }
    uVar9 = PSW;
    uVar2 = PSW;
    uVar4 = PSW;
    PSW = uVar4 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
    uVar9 = v_ac_ctrl_flags;
    uVar4 = PSW;
    uVar2 = v_ac_ctrl_flags;
    v_ac_ctrl_flags = uVar2 & 0x7fff | ((uVar4 & 0x40) >> 6) << 0xf;
  }
  uVar2 = v_ac_ctrl_flags;
  if ((uVar2 & 1) == 0) {
    ac_pulse_en_check();
    uVar2 = PSW;
    if ((uVar2 & 0x40) == 0) {
      uVar2 = v_imm_sec_flags;
      if ((uVar2 & 2) != 0) {
        DAT_00f7d4 = 0;
      }
    }
    else {
      uVar2 = v_ac_ctrl_flags;
      v_ac_ctrl_flags = uVar2 | 1;
    }
  }
  else {
    bVar7 = lib_sub_sat_u8(DAT_0f2134,DAT_0f2147);
    bVar3 = v_ubatt;
    bVar5 = v_ubatt;
    if ((bVar7 == bVar5 || bVar7 < bVar3) && (uVar2 = v_eng_state_flags, (uVar2 & 0x100) == 0)) {
      cVar8 = v_ac_pulse_seg_cnt;
      if ((cVar8 == '\0') || (cVar8 = v_ac_pulse_tick_cnt, cVar8 == '\0')) {
        uVar2 = v_ac_ctrl_flags;
        v_ac_ctrl_flags = uVar2 & 0xfffe;
        uVar2 = v_imm_sec_flags;
        v_imm_sec_flags = uVar2 | 2;
        DAT_00e7a2 = 2;
        DAT_00e7a3 = 3;
        DAT_00f7d4 = 0;
      }
    }
    else {
      uVar2 = v_ac_ctrl_flags;
      v_ac_ctrl_flags = uVar2 & 0xfffe;
      DAT_00f7d4 = 0;
    }
  }
  uVar9 = v_ac_state;
  switch(uVar9) {
  case 0:
    uVar2 = v_ac_ctrl_flags;
    v_ac_ctrl_flags = uVar2 | 8;
    uVar2 = v_ac_ctrl_flags;
    if (((uVar2 & 0x1000) == 0) && (uVar2 = v_ac_ctrl_flags, (uVar2 & 1) != 0)) {
      uVar2 = v_ac_ctrl_flags;
      v_ac_ctrl_flags = uVar2 | 0x2000;
      v_ac_state = 4;
    }
    else {
      uVar2 = v_eng_state_flags;
      if ((uVar2 & 0x8000) != 0) {
        uVar2 = v_ac_ctrl_flags;
        if ((uVar2 & 0x10) == 0) {
          uVar2 = v_ac_ctrl_flags;
          v_ac_ctrl_flags = uVar2 | 0x10;
          bVar3 = v_ect_at_start;
          if (bVar3 < bRam0f1f32) {
            DAT_00c8dc = uRam0f1944;
          }
          else {
            DAT_00c8dc = uRam0f1946;
          }
        }
        else {
          sVar1 = DAT_00c8dc;
          if (sVar1 == 0) {
            v_ac_state = 1;
          }
          else {
            uVar9 = lib_sub_sat_u16(sVar1,1);
            DAT_00c8dc = uVar9;
          }
        }
      }
    }
    break;
  case 1:
    uVar2 = v_ac_ctrl_flags;
    if (((uVar2 & 0x1000) == 0) && (uVar2 = v_ac_ctrl_flags, (uVar2 & 1) != 0)) {
      uVar2 = v_ac_ctrl_flags;
      v_ac_ctrl_flags = uVar2 | 0x2000;
      v_ac_state = 4;
      uVar2 = v_ac_ctrl_flags;
      v_ac_ctrl_flags = uVar2 | 8;
    }
    else {
      uVar2 = v_mon_flags_fd18;
      if ((((((uVar2 & 0x10) != 0) && (uVar2 = v_ac_ctrl_flags, (uVar2 & 0x20) != 0)) &&
           (uVar2 = v_mon_flags_fd18, (uVar2 & 0x20) != 0)) &&
          (((uVar2 = v_ac_ctrl_flags, (uVar2 & 0x40) != 0 &&
            (uVar2 = v_ac_ctrl_flags, (uVar2 & 0x80) != 0)) &&
           ((uVar2 = v_ac_ctrl_flags, (uVar2 & 0x800) != 0 &&
            ((uVar2 = v_fan_evap_flags_fd28, (uVar2 & 1) == 0 &&
             (uVar2 = v_eng_state_flags, (uVar2 & 0x20) != 0)))))))) &&
         ((sVar1 = DAT_00c8e4, sVar1 == 0 && (cVar8 = DAT_00e01a, cVar8 == '\0')))) {
        ac_press_in_range_check();
        uVar2 = PSW;
        if ((uVar2 & 0x40) != 0) {
          ac_press_rise_check();
          uVar2 = PSW;
          if (((uVar2 & 0x40) != 0) && (sVar1 = DAT_00c8e6, sVar1 == 0)) {
            uVar6 = v_rpm_u8;
            uVar6 = lib_map1d_u8_x8(0x50b2,uVar6);
            UNK_00e017 = uVar6;
            v_ac_state = 2;
            uVar2 = v_tq_revlim_ac_flags;
            v_tq_revlim_ac_flags = uVar2 | 0x4000;
            DAT_00f7d6 = 1;
            uVar2 = v_ac_ctrl_flags;
            v_ac_ctrl_flags = uVar2 & 0xfff7;
            DAT_00e014 = 0;
            break;
          }
        }
      }
      uVar2 = v_ac_ctrl_flags;
      v_ac_ctrl_flags = uVar2 | 8;
    }
    break;
  case 2:
    uVar2 = v_ac_ctrl_flags;
    if (((uVar2 & 0x1000) == 0) && (uVar2 = v_ac_ctrl_flags, (uVar2 & 1) != 0)) {
      uVar2 = v_ac_ctrl_flags;
      v_ac_ctrl_flags = uVar2 | 0x2000;
      v_ac_state = 4;
      uVar2 = v_ac_ctrl_flags;
      v_ac_ctrl_flags = uVar2 | 8;
    }
    else {
      uVar2 = v_mon_flags_fd18;
      if ((((((uVar2 & 0x10) != 0) && (uVar2 = v_ac_ctrl_flags, (uVar2 & 0x20) != 0)) &&
           (uVar2 = v_mon_flags_fd18, (uVar2 & 0x20) != 0)) &&
          (((uVar2 = v_ac_ctrl_flags, (uVar2 & 0x40) != 0 &&
            (uVar2 = v_ac_ctrl_flags, (uVar2 & 0x80) != 0)) &&
           ((uVar2 = v_ac_ctrl_flags, (uVar2 & 0x800) != 0 &&
            ((uVar2 = v_fan_evap_flags_fd28, (uVar2 & 1) == 0 &&
             (uVar2 = v_eng_state_flags, (uVar2 & 0x20) != 0)))))))) &&
         ((sVar1 = DAT_00c8e4, sVar1 == 0 && (cVar8 = DAT_00e01a, cVar8 == '\0')))) {
        ac_press_in_range_check();
        uVar2 = PSW;
        if ((uVar2 & 0x40) != 0) {
          ac_press_rise_check();
          uVar2 = PSW;
          if (((uVar2 & 0x40) != 0) && (sVar1 = DAT_00c8e6, sVar1 == 0)) {
            cVar8 = UNK_00e017;
            if (cVar8 == '\0') {
              uVar2 = v_ac_ctrl_flags;
              v_ac_ctrl_flags = uVar2 | 0x2000;
              v_ac_state = 4;
              uVar2 = v_ac_ctrl_flags;
              v_ac_ctrl_flags = uVar2 | 8;
            }
            else {
              uVar6 = lib_sub_sat_u8(cVar8,1);
              UNK_00e017 = uVar6;
              DAT_00f7d6 = 1;
            }
            break;
          }
        }
      }
      uVar2 = v_tq_revlim_ac_flags;
      v_tq_revlim_ac_flags = uVar2 & 0xbfff;
      UNK_00e017 = 0;
      v_ac_state = 1;
      uVar2 = v_ac_ctrl_flags;
      v_ac_ctrl_flags = uVar2 | 8;
    }
    break;
  case 3:
    uVar2 = v_ac_ctrl_flags;
    if (((uVar2 & 0x1000) == 0) || (uVar2 = v_ac_ctrl_flags, (uVar2 & 1) != 0)) {
      cVar8 = UNK_00e016;
      if (cVar8 == '\0') {
        uVar2 = v_ac_ctrl_flags;
        v_ac_ctrl_flags = uVar2 & 0xdfff;
        ac_clutch_output_set();
        uVar2 = v_mon_flags_fd18;
        if (((((uVar2 & 0x10) != 0) && (uVar2 = v_ac_ctrl_flags, (uVar2 & 0x20) != 0)) &&
            ((uVar2 = v_mon_flags_fd18, (uVar2 & 0x20) != 0 &&
             (((((uVar2 = v_ac_ctrl_flags, (uVar2 & 0x40) != 0 &&
                 (uVar2 = v_ac_ctrl_flags, (uVar2 & 0x80) != 0)) &&
                (uVar2 = v_ac_ctrl_flags, (uVar2 & 0x800) != 0)) &&
               ((uVar2 = v_fan_evap_flags_fd28, (uVar2 & 1) == 0 &&
                (uVar2 = v_eng_state_flags, (uVar2 & 0x20) != 0)))) &&
              (sVar1 = DAT_00c8e4, sVar1 == 0)))))) && (cVar8 = DAT_00e01a, cVar8 == '\0')) {
          ac_press_in_range_check();
          uVar2 = PSW;
          if ((uVar2 & 0x40) != 0) {
            ac_press_rise_check();
            uVar2 = PSW;
            if (((uVar2 & 0x40) != 0) && (sVar1 = DAT_00c8e6, sVar1 == 0)) {
              uVar6 = v_rpm_u8;
              uVar6 = lib_map1d_u8_x8(0x50b2,uVar6);
              UNK_00e017 = uVar6;
              v_ac_state = 2;
              uVar2 = v_tq_revlim_ac_flags;
              v_tq_revlim_ac_flags = uVar2 | 0x4000;
              DAT_00f7d6 = 1;
              break;
            }
          }
        }
        v_ac_state = 1;
        uVar2 = v_ac_ctrl_flags;
        v_ac_ctrl_flags = uVar2 | 8;
      }
      else {
        uVar6 = lib_sub_sat_u8(cVar8,1);
        UNK_00e016 = uVar6;
        DAT_00f7d6 = 1;
      }
    }
    else {
      uVar2 = v_ac_ctrl_flags;
      v_ac_ctrl_flags = uVar2 & 0xdfff;
      v_ac_state = 1;
      uVar2 = v_ac_ctrl_flags;
      v_ac_ctrl_flags = uVar2 | 8;
    }
    break;
  case 4:
    uVar2 = v_ac_ctrl_flags;
    if (((uVar2 & 0x1000) != 0) && (uVar2 = v_ac_ctrl_flags, (uVar2 & 1) == 0)) {
      uVar2 = v_ac_ctrl_flags;
      v_ac_ctrl_flags = uVar2 & 0xdfff;
      v_ac_state = 1;
      uVar2 = v_ac_ctrl_flags;
      v_ac_ctrl_flags = uVar2 | 8;
      break;
    }
    uVar2 = v_tq_revlim_ac_flags;
    if ((uVar2 & 0x4000) != 0) {
      uVar2 = v_ac_ctrl_flags;
      if (((uVar2 & 0x80) != 0) && (uVar2 = v_ac_ctrl_flags, (uVar2 & 0x800) != 0)) {
        ac_wot_cutout_active();
        uVar2 = PSW;
        if ((uVar2 & 0x40) == 0) {
          ac_press_in_range_check();
          uVar2 = PSW;
          if ((uVar2 & 0x40) != 0) goto code_r0x09d0bc;
        }
      }
      uVar2 = v_tq_revlim_ac_flags;
      v_tq_revlim_ac_flags = uVar2 & 0xbfff;
      uVar2 = v_ac_ctrl_flags;
      v_ac_ctrl_flags = uVar2 & 0xdfff;
      v_ac_state = 1;
      uVar2 = v_ac_ctrl_flags;
      v_ac_ctrl_flags = uVar2 | 8;
      break;
    }
code_r0x09d0bc:
    uVar2 = v_tq_revlim_ac_flags;
    if (((uVar2 & 0x4000) == 0) || (cVar8 = DAT_00e01a, cVar8 != '\0')) {
code_r0x09d124:
      uVar2 = v_ac_ctrl_flags;
      v_ac_ctrl_flags = uVar2 | 8;
    }
    else {
      uVar2 = v_mon_flags_fd18;
      if (((uVar2 & 0x10) != 0) && (uVar2 = v_mon_flags_fd18, (uVar2 & 0x20) != 0)) {
        ac_ect_overheat_cut();
        uVar2 = PSW;
        if ((((uVar2 & 0x40) == 0) && (uVar2 = v_fan_evap_flags_fd28, (uVar2 & 1) == 0)) &&
           (uVar2 = v_eng_state_flags, (uVar2 & 0x20) != 0)) goto code_r0x09d124;
      }
      uVar2 = v_tq_revlim_ac_flags;
      v_tq_revlim_ac_flags = uVar2 & 0xbfff;
      uVar6 = v_rpm_u8;
      uVar6 = lib_map1d_u8_x8(0x50ba,uVar6);
      UNK_00e016 = uVar6;
      v_ac_state = 3;
      DAT_00f7d6 = 1;
      uVar2 = v_ac_ctrl_flags;
      v_ac_ctrl_flags = uVar2 & 0xfff7;
      DAT_00e014 = 0;
      uVar2 = v_ac_ctrl_flags;
      if ((uVar2 & 0x200) != 0) {
        uVar6 = v_ac_wot_cut_cnt;
        cVar8 = lib_add_sat_u8(uVar6,1);
        v_ac_wot_cut_cnt = cVar8;
        if (cVar8 == '\x01') {
          DAT_00c8de = PTR_DAT_0f1959._1_2_;
        }
      }
    }
    break;
  default:
    uVar2 = v_ac_ctrl_flags;
    v_ac_ctrl_flags = uVar2 & 0xdfff;
    ac_clutch_output_set();
    uVar2 = v_tq_revlim_ac_flags;
    v_tq_revlim_ac_flags = uVar2 & 0xbfff;
    v_ac_wot_cut_cnt = 0;
    DAT_00c8de = 0;
    v_ac_wot_cut_tmr_a = 0;
    v_ac_wot_cut_tmr_b = 0;
    DAT_00c8dc = 0;
    uVar2 = v_ac_ctrl_flags;
    v_ac_ctrl_flags = uVar2 & 0xffef;
    v_ac_state = 0;
    uVar2 = v_ac_ctrl_flags;
    v_ac_ctrl_flags = uVar2 | 8;
  }
  uVar9 = v_ac_ctrl_flags;
  uVar2 = v_ac_ctrl_flags;
  uVar4 = v_ac_ctrl_flags;
  v_ac_ctrl_flags = uVar4 & 0xefff | (uVar2 & 1) << 0xc;
  ac_clutch_output_set();
  return;
}


/* ---- disassembly ----
09cc72  calls 0x09d6a8
09cc76  calla cc_UC,0x09d364
09cc7a  calla cc_UC,0x09d380
09cc7e  movb RL4,0x2225
09cc82  cmpb RL4,#0x0
09cc84  jmpr cc_EQ,0x09ccca
09cc86  movb RL5,0xe01b
09cc8a  cmpb RL5,0x17be
09cc8e  jmpr cc_NC,0x09cc94
09cc90  bset 0xfd16.0x1
09cc92  jmpr cc_UC,0x09cca8
09cc94  LAB_09cc94: movbz r12,0x17be
09cc98  movbz r13,0x17b9
09cc9c  calls 0x09853e
09cca0  cmpb RL4,0xe01b
09cca4  jmpr cc_NC,0x09cca8
09cca6  bclr 0xfd16.0x1
09cca8  LAB_09cca8: movb RL4,0xe01b
09ccac  cmpb RL4,0x17ba
09ccb0  jmpr cc_ULE,0x09ccb6
09ccb2  bset 0xfd16.0x2
09ccb4  jmpr cc_UC,0x09ccca
09ccb6  LAB_09ccb6: movbz r12,0x17ba
09ccba  movbz r13,0x17b8
09ccbe  calls 0x099064
09ccc2  cmpb RL4,0xe01b
09ccc6  jmpr cc_ULE,0x09ccca
09ccc8  bclr 0xfd16.0x2
09ccca  LAB_09ccca: jb 0xfd16.0x3,0x09ccde
09ccce  subb 0xe014,0xff1e
09ccd2  movb RL4,0xe014
09ccd6  cmpb RL4,#0xa
09ccda  jmpa cc_NE,0x09cdbe
09ccde  LAB_09ccde: jnb 0xfd18.0x5,0x09ccea
09cce2  calls 0x09d400
09cce6  jb 0xff10.0x6,0x09ccfe
09ccea  LAB_09ccea: jnb 0xfd16.0xd,0x09ccfe
09ccee  mov r12,#0x50d2
09ccf2  movbz r13,0xe02f
09ccf6  calls 0x09808a
09ccfa  mov 0xc8e6,r4
09ccfe  LAB_09ccfe: jb 0xfd16.0xd,0x09cd16
09cd02  mov r4,0xc8e6
09cd06  cmp r4,#0x0
09cd08  jmpr cc_ULE,0x09cd16
09cd0a  mov r12,r4
09cd0c  mov r13,#0x1
09cd0e  calls 0x09909e
09cd12  mov 0xc8e6,r4
09cd16  LAB_09cd16: jnb 0xfd30.0x5,0x09cd30
09cd1a  mov r4,0xc8e4
09cd1e  cmp r4,#0x0
09cd20  jmpr cc_ULE,0x09cd40
09cd22  mov r12,r4
09cd24  mov r13,#0x1
09cd26  calls 0x09909e
09cd2a  mov 0xc8e4,r4
09cd2e  jmpr cc_UC,0x09cd40
09cd30  LAB_09cd30: jb 0xfd30.0x8,0x09cd40
09cd34  jnb 0xfd16.0xe,0x09cd40
09cd38  mov r4,0x194c
09cd3c  mov 0xc8e4,r4
09cd40  LAB_09cd40: bmov 0xfd16.0xe,0xfd30.0x5
09cd44  mov r4,0xc8de
09cd48  cmp r4,#0x1
09cd4a  jmpr cc_ULE,0x09cd5a
09cd4c  mov r12,r4
09cd4e  mov r13,#0x1
09cd50  calls 0x09909e
09cd54  mov 0xc8de,r4
09cd58  jmpr cc_UC,0x09cd62
09cd5a  LAB_09cd5a: movb 0xe015,0xff1c
09cd5e  mov 0xc8de,0xff1c
09cd62  LAB_09cd62: mov r4,0xc8da
09cd66  cmp r4,#0x0
09cd68  jmpr cc_EQ,0x09cd7a
09cd6a  calls 0x09d30e
09cd6e  bmov 0xfd16.0x5,0xff10.0x6
09cd72  calls 0x09d232
09cd76  bmov 0xfd16.0x6,0xff10.0x6
09cd7a  LAB_09cd7a: mov r4,0xc948
09cd7e  jnb r4.0x6,0x09cda6
09cd82  jb 0xfd16.0xf,0x09cd90
09cd86  movb RL4,0x1e61
09cd8a  movb 0xe01a,RL4
09cd8e  jmpr cc_UC,0x09cdaa
09cd90  LAB_09cd90: movb RL4,0xe01a
09cd94  cmpb RL4,#0x0
09cd96  jmpr cc_ULE,0x09cdaa
09cd98  movbz r12,RL4
09cd9a  mov r13,#0x1
09cd9c  calls 0x099064
09cda0  movb 0xe01a,RL4
09cda4  jmpr cc_UC,0x09cdaa
09cda6  LAB_09cda6: movb 0xe01a,0xff1c
09cdaa  LAB_09cdaa: mov r4,0xc948
09cdae  shr r4,#0x6
09cdb0  and r4,#0x1
09cdb2  cmp r4,#0x0
09cdb4  bmovn 0xff10.0x6,0xff10.0x3
09cdb8  bmov 0xfd16.0xf,0xff10.0x6
09cdbc  jmpr cc_UC,0x09cdce
09cdbe  LAB_09cdbe: movb RL4,0xe014
09cdc2  cmpb RL4,#0xa
09cdc6  jmpr cc_ULE,0x09cdce
09cdc8  movb RL5,#0x1
09cdca  movb 0xe014,RL5
09cdce  LAB_09cdce: jnb 0xfd16.0x0,0x09ce16
09cdd2  movbz r12,0x2134
09cdd6  movbz r13,0x2147
09cdda  calls 0x099064
09cdde  cmpb RL4,0xe382
09cde2  jmpr cc_UGT,0x09cde8
09cde4  jnb 0xfd30.0x8,0x09cdf0
09cde8  LAB_09cde8: bclr 0xfd16.0x0
09cdea  mov 0xf7d4,0xff1c
09cdee  jmpr cc_UC,0x09ce2a
09cdf0  LAB_09cdf0: movb RL4,0xe018
09cdf4  cmpb RL4,#0x0
09cdf6  jmpr cc_EQ,0x09ce00
09cdf8  movb RL5,0xe019
09cdfc  cmpb RL5,#0x0
09cdfe  jmpr cc_NE,0x09ce2a
09ce00  LAB_09ce00: bclr 0xfd16.0x0
09ce02  bset 0xfdfe.0x1
09ce04  movb RL4,#0x2
09ce06  movb 0xe7a2,RL4
09ce0a  movb RL5,#0x3
09ce0c  movb 0xe7a3,RL5
09ce10  mov 0xf7d4,0xff1c
09ce14  jmpr cc_UC,0x09ce2a
09ce16  LAB_09ce16: calls 0x09d3b6
09ce1a  jnb 0xff10.0x6,0x09ce22
09ce1e  bset 0xfd16.0x0
09ce20  jmpr cc_UC,0x09ce2a
09ce22  LAB_09ce22: jnb 0xfdfe.0x1,0x09ce2a
09ce26  mov 0xf7d4,0xff1c
09ce2a  LAB_09ce2a: mov r4,0xc8da
09ce2e  cmp r4,#0x4
09ce30  jmpa cc_UGT,0x09d128
09ce34  shl r4,#0x1
09ce36  add r4,#0x50da
09ce3a  mov r4,[r4]
09ce3c  jmpi cc_UC,[r4]
09d128  LAB_09d128: bclr 0xfd16.0xd
09d12a  calla cc_UC,0x09d1ee
09d12e  bclr 0xfd14.0xe
09d130  movb 0xe015,0xff1c
09d134  mov 0xc8de,0xff1c
09d138  mov 0xc8e0,0xff1c
09d13c  mov 0xc8e2,0xff1c
09d140  mov 0xc8dc,0xff1c
09d144  bclr 0xfd16.0x4
09d146  mov 0xc8da,0xff1c
09d14a  bset 0xfd16.0x3
09d14c  bmov 0xfd16.0xc,0xfd16.0x0
09d150  calla cc_UC,0x09d1ee
09d154  rets
*/
