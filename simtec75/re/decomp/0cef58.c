// sens_ect_task @ 0cef58  (1216 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* called by 0cf418 case 0 (500 ms): reads filtered ECT 0xE47A -> 0xCB55, P0115 (fault 7
   range/jump/plausibility), substitute fallback 0xCB56; ECT2 0xF9B6 -> 0xCB5C, P2182 (fault 0x67)
   if FD76.0 */

void sens_ect_task(void)

{
  ushort uVar1;
  byte bVar2;
  byte bVar3;
  char cVar4;
  undefined1 uVar5;
  ushort uVar6;
  ushort uVar7;
  ushort uVar8;
  
  uVar6 = v_temp_flags & 0xff7f;
  if ((v_flt_present_bits & 0x80) == 0) {
    if (((v_temp_flags & 4) == 0) || (((v_temp_flags & 1) == 0 && ((v_temp_flags & 0x40) != 0)))) {
      uVar6 = uVar6 | 5;
    }
  }
  else {
    v_temp_flags = uVar6;
    cVar4 = obd_fault_get_symptom(7);
    uVar6 = v_temp_flags;
    if (cVar4 == '\x04') {
      uVar6 = v_temp_flags | 0x80;
    }
  }
  v_temp_flags = uVar6;
  uVar8 = v_ect_q2;
  v_ect_adc = v_ect_adc_filt;
  DAT_00cb52 = (undefined1)(v_ect_adc_filt >> 2);
  v_ect_q2 = lib_map1d_u16_x16(0xa11a,v_ect_adc_filt);
  v_ect_raw = (byte)(v_ect_q2 >> 2);
  uVar6 = v_temp_flags & 0xffdf;
  uVar7 = uVar8;
  v_ect = v_ect_raw;
  if (v_ect_adc < c_ect_adc_min) {
    uVar1 = v_temp_flags & 0x80;
    v_temp_flags = uVar6 | 0x20;
    if (uVar1 == 0) {
      obd_fault_report_deb(7,2);
LAB_0cf004:
      uVar6 = (v_flt_status_tmp & 2) >> 1;
      v_flt_present_bits = v_flt_present_bits & 0xff7f | uVar6 << 7;
      if (uVar6 != 0) {
        v_temp_flags = v_temp_flags & 0xfffe;
      }
    }
  }
  else if (c_ect_adc_max < v_ect_adc) {
    uVar6 = uVar6 | 0x20;
    uVar1 = v_temp_flags & 0x80;
    v_temp_flags = uVar6;
    if ((uVar1 == 0) &&
       (((v_iat < c_ect_iat_thr && ((v_app_flags & 0x200) != 0)) || (c_ect_iat_thr <= v_iat)))) {
      obd_fault_report_deb(7,1);
      goto LAB_0cf004;
    }
  }
  else {
    v_temp_flags = uVar6;
    bVar2 = lib_absdiff_u8(v_ect_q2 >> 2 & 0xff,DAT_00cb61);
    bVar3 = lib_map1d_u8_x8(0xa142,v_ect_raw);
    uVar6 = uVar8;
    if (((bVar3 < bVar2) && ((v_temp_flags & 4) != 0)) && ((v_flt_present_bits & 0x80) == 0)) {
      DAT_00cb62 = DAT_00cb62 + 1;
      if (DAT_00cb62 <= c_ect_jump_cnt) goto LAB_0cf0be;
      DAT_00cb62 = 0;
      v_temp_flags = v_temp_flags & 0xfffb | 0x80;
      sens_ect_plaus_tmr_clr();
      obd_fault_report(7,4);
LAB_0cf0ba:
      v_flt_present_bits = v_flt_present_bits & 0xff7f | ((v_flt_status_tmp & 2) >> 1) << 7;
      uVar8 = uVar6;
    }
    else {
      DAT_00cb62 = 0;
      DAT_00cb61 = v_ect_raw;
      if ((v_flt_present_bits & 0x80) == 0) {
        uVar6 = v_ect_q2;
        if ((c_ect_plaus_min <= v_ect_raw) || (v_ect_sub <= c_ect_sub_plaus_thr)) {
LAB_0cf0b2:
          obd_fault_report_deb(7,0);
          goto LAB_0cf0ba;
        }
        obd_fault_report_deb(7,4);
        uVar6 = v_flt_present_bits & 0x80;
        v_flt_present_bits = v_flt_present_bits & 0xff7f | ((v_flt_status_tmp & 2) >> 1) << 7;
        if (uVar6 == 0x80) {
          v_temp_flags = v_temp_flags & 0xfffb | 0x80;
          sens_ect_plaus_tmr_clr();
          uVar7 = (ushort)v_ect_sub << 2;
        }
      }
      else if ((v_temp_flags & 0x80) == 0) goto LAB_0cf0b2;
    }
  }
LAB_0cf0be:
  if ((v_eng_flags & 1) == 0) {
    if ((v_temp_flags & 1) == 0) goto LAB_0cf17e;
    if ((v_eng_flags & 2) == 0) {
      if ((v_temp_flags & 2) == 0) {
        if ((v_ect_plaus_start < c_ect_plaus_start_max) || ((v_temp_flags & 0x80) != 0)) {
          v_temp_flags = v_temp_flags | 2;
          DAT_00f648 = c_ect_plaus_tmr_init;
        }
        else {
          v_temp_flags = v_temp_flags & 0xfffe;
        }
      }
      else if ((v_eng_flags & 0x20) == 0) {
        if (DAT_00f646 != 0) {
          DAT_00e470 = DAT_00f646;
          DAT_00f646 = 0;
        }
        if ((v_temp_flags & 0x80) == 0) {
          bVar2 = lib_sub_sat_u8(v_ect_raw,v_ect_plaus_start);
        }
        else {
          bVar2 = lib_absdiff_u8(v_ect_raw,v_ect_plaus_start);
        }
        bVar3 = lib_map1d_u8_x8(0xa14a,v_ect_plaus_start);
        if (((bVar3 < bVar2) && (DAT_00cb62 == 0)) && ((v_temp_flags & 0x20) == 0)) {
          sens_ect_plaus_tmr_clr();
          obd_fault_report(7,0);
          v_flt_present_bits = v_flt_present_bits & 0xff7f | ((v_flt_status_tmp & 2) >> 1) << 7;
          v_temp_flags = v_temp_flags & 0xff3f;
        }
      }
      else if (DAT_00f646 == 0) {
        DAT_00f646 = DAT_00e470;
      }
    }
  }
  else {
    DAT_00e470 = c_ect_plaus_fc_tmr_init;
LAB_0cf17e:
    v_temp_flags = v_temp_flags & 0xfffd;
    DAT_00f648 = 0;
    DAT_00f646 = 0;
  }
  if ((v_flt_present_bits & 0x80) != 0) {
    if (((v_temp_flags & 0x4000) == 0) &&
       (v_ect_sub = (byte)(uVar7 >> 2), c_ect_sub_max < v_ect_sub)) {
      v_ect_sub = c_ect_sub_max;
    }
    uVar8 = (ushort)v_ect_sub << 2;
  }
  v_temp_flags = v_temp_flags & 0xbfff | ((v_flt_present_bits & 0x80) >> 7) << 0xe;
  v_ect = (byte)(uVar8 >> 2);
  v_ect_q2 = uVar8;
  cVar4 = lib_sub_u8_sat_s8(uVar8 >> 2 & 0xff,v_ect_start);
  v_ect_rise_from_start = cVar4 + -0x80;
  uVar6 = v_temp_flags & 0xf7ff;
  if ((DAT_00fdaa & 0x80) == 0) {
    if (((v_temp_flags & 0x200) == 0) ||
       (((v_temp_flags & 0x400) == 0 && ((v_temp_flags & 0x100) != 0)))) {
      uVar6 = uVar6 | 0x600;
    }
  }
  else {
    v_temp_flags = uVar6;
    cVar4 = obd_fault_get_symptom(0x67);
    uVar6 = v_temp_flags;
    if (cVar4 == '\x04') {
      uVar6 = v_temp_flags | 0x800;
    }
  }
  v_temp_flags = uVar6;
  if ((DAT_00fd76 & 1) == 0) {
    return;
  }
  DAT_00e47e = v_ect2_q2;
  DAT_00e480 = v_ect2_q2;
  v_ect2_adc = v_adc_ect2 & 0x3ff;
  DAT_00cb5e = (undefined1)(v_ect2_adc >> 2);
  v_ect2_q2 = lib_map1d_u16_x16(0xa12a,v_ect2_adc);
  v_ect2_raw = (undefined1)(v_ect2_q2 >> 2);
  uVar6 = v_temp_flags & 0xefff;
  v_ect2 = v_ect2_raw;
  if (v_ect2_adc < c_ect2_adc_min) {
    uVar8 = v_temp_flags & 0x800;
    v_temp_flags = uVar6 | 0x1000;
    if (uVar8 != 0) goto LAB_0cf326;
    obd_fault_report_deb(0x67,2);
  }
  else {
    if (v_ect2_adc <= _c_ect2_adc_max) {
      v_temp_flags = uVar6;
      bVar2 = lib_absdiff_u8(v_ect2_q2 >> 2 & 0xff,DAT_00cb63);
      bVar3 = lib_map1d_u8_x8(0xa132,v_ect2_raw);
      if (((bVar3 < bVar2) && ((v_temp_flags & 0x200) != 0)) && ((DAT_00fdaa & 0x80) == 0)) {
        DAT_00cb64 = DAT_00cb64 + 1;
        if (DAT_00cb64 <= c_ect2_jump_cnt) goto LAB_0cf326;
        DAT_00cb64 = 0;
        v_temp_flags = v_temp_flags & 0xd9ff | 0x800;
        DAT_00f64a = 0;
        obd_fault_report(0x67,4);
      }
      else {
        DAT_00cb64 = 0;
        DAT_00cb63 = v_ect2_raw;
        if ((DAT_00fdaa & 0x80) == 0) {
          DAT_00e47e = v_ect2_q2;
        }
        else if ((v_temp_flags & 0x800) != 0) goto LAB_0cf326;
        obd_fault_report_deb(0x67,0);
      }
      DAT_00fdaa = DAT_00fdaa & 0xff7f | ((v_flt_status_tmp & 2) >> 1) << 7;
      goto LAB_0cf326;
    }
    uVar6 = uVar6 | 0x1000;
    uVar8 = v_temp_flags & 0x800;
    v_temp_flags = uVar6;
    if (uVar8 != 0) goto LAB_0cf326;
    if (((c_ect2_iat_thr <= v_iat) || ((v_app_flags & 0x200) == 0)) && (v_iat < c_ect2_iat_thr)) {
      DAT_00e47e = DAT_00e480;
      goto LAB_0cf326;
    }
    obd_fault_report_deb(0x67,1);
  }
  uVar6 = (v_flt_status_tmp & 2) >> 1;
  DAT_00fdaa = DAT_00fdaa & 0xff7f | uVar6 << 7;
  DAT_00e47e = DAT_00e480;
  if (uVar6 != 0) {
    v_temp_flags = v_temp_flags & 0xfbff;
  }
LAB_0cf326:
  if (((v_eng_flags & 1) == 0) && ((v_temp_flags & 0x400) != 0)) {
    if (((v_eng_flags & 2) == 0) &&
       (((c_ect2_plaus_ect_min < v_ect && ((v_flt_present_bits & 0x80) == 0)) ||
        ((c_ect2_plaus_thst_duty < v_thst_duty && ((DAT_00fdaa & 0x100) == 0)))))) {
      if ((v_temp_flags & 0x2000) == 0) {
        if ((v_ect2_plaus_start < c_ect2_plaus_start_max) || ((v_temp_flags & 0x800) != 0)) {
          v_temp_flags = v_temp_flags | 0x2000;
          DAT_00f64a = c_ect2_plaus_tmr_init;
        }
        else {
          v_temp_flags = v_temp_flags & 0xfbff;
        }
      }
      else {
        if ((v_temp_flags & 0x800) == 0) {
          bVar2 = lib_sub_sat_u8(v_ect2_raw,v_ect2_plaus_start);
        }
        else {
          bVar2 = lib_absdiff_u8(v_ect2_raw,v_ect2_plaus_start);
        }
        bVar3 = lib_map1d_u8_x8(0xa13a,v_ect2_plaus_start);
        if (((bVar3 < bVar2) && (DAT_00cb64 == 0)) && ((v_temp_flags & 0x1000) == 0)) {
          DAT_00f64a = 0;
          obd_fault_report(0x67,0);
          DAT_00fdaa = DAT_00fdaa & 0xff7f | ((v_flt_status_tmp & 2) >> 1) << 7;
          v_temp_flags = v_temp_flags & 0xd2ff;
        }
      }
    }
  }
  else {
    DAT_00f64a = 0;
    v_temp_flags = v_temp_flags & 0xdfff;
  }
  if ((DAT_00fdaa & 0x80) != 0) {
    uVar5 = lib_sub_sat_u8(v_ect,c_ect2_fallback_ofs);
    uVar6 = lib_add_sat_u8(uVar5,0x40);
    DAT_00e47e = (uVar6 & 0xff) << 2;
  }
  v_ect2_q2 = DAT_00e47e;
  v_ect2 = (undefined1)(DAT_00e47e >> 2);
  v_ect_diff = lib_sub_u8_sat_s8(v_ect,DAT_00e47e >> 2 & 0xff);
  return;
}


/* ---- disassembly ----
0cef58  mov [-r0],r9
0cef5a  mov [-r0],r8
0cef5c  mov [-r0],r6
0cef5e  bclr 0xfd68.0x7
0cef60  jnb 0xfd9e.0x7,0x0cef72
0cef64  mov r12,#0x7
0cef66  calls 0x0b7460
0cef6a  cmpb RL4,#0x4
0cef6c  jmpr cc_NE,0x0cef82
0cef6e  bset 0xfd68.0x7
0cef70  jmpr cc_UC,0x0cef82
0cef72  LAB_0cef72: jnb 0xfd68.0x2,0x0cef7e
0cef76  jb 0xfd68.0x0,0x0cef82
0cef7a  jnb 0xfd68.0x6,0x0cef82
0cef7e  LAB_0cef7e: bset 0xfd68.0x2
0cef80  bset 0xfd68.0x0
0cef82  LAB_0cef82: mov r8,0xe46e
0cef86  mov r9,r8
0cef88  mov r6,0xe47a
0cef8c  mov 0xe46c,r6
0cef90  shr r6,#0x2
0cef92  movb 0xcb52,RL6
0cef96  mov r12,#0xa11a
0cef9a  mov r13,0xe46c
0cef9e  calls 0x0a363a
0cefa2  mov 0xe46e,r4
0cefa6  shr r4,#0x2
0cefa8  movb 0xcb55,RL4
0cefac  movb 0xcb53,RL4
0cefb0  bclr 0xfd68.0x5
0cefb2  mov r6,0xe46c
0cefb6  cmp r6,0x824
0cefba  jmpr cc_NC,0x0cefd0
0cefbc  bset 0xfd68.0x5
0cefbe  jnb 0xfd68.0x7,0x0cefc6
0cefc2  jmpa cc_UC,0x0cf0be
0cefc6  LAB_0cefc6: mov r12,#0x7
0cefc8  mov r13,#0x2
0cefca  calls 0x0b6b68
0cefce  jmpr cc_UC,0x0cf004
0cefd0  LAB_0cefd0: mov r6,0xe46c
0cefd4  cmp r6,0x822
0cefd8  jmpr cc_ULE,0x0cf01a
0cefda  bset 0xfd68.0x5
0cefdc  jnb 0xfd68.0x7,0x0cefe4
0cefe0  jmpa cc_UC,0x0cf0be
0cefe4  LAB_0cefe4: movb RL1,0xcb4f
0cefe8  cmpb RL1,0x3be
0cefec  jmpr cc_NC,0x0ceff2
0cefee  jb 0xfdc6.0x9,0x0ceffc
0ceff2  LAB_0ceff2: movb RL6,0xcb4f
0ceff6  cmpb RL6,0x3be
0ceffa  jmpr cc_C,0x0cf014
0ceffc  LAB_0ceffc: mov r12,#0x7
0ceffe  mov r13,#0x1
0cf000  calls 0x0b6b68
0cf004  LAB_0cf004: bmov 0xfd9e.0x7,0xfd9c.0x1
0cf008  mov r9,r8
0cf00a  jnb 0xfd9e.0x7,0x0cf0be
0cf00e  bclr 0xfd68.0x0
0cf010  jmpa cc_UC,0x0cf0be
0cf014  LAB_0cf014: mov r9,r8
0cf016  jmpa cc_UC,0x0cf0be
0cf01a  LAB_0cf01a: movbz r12,0xcb53
0cf01e  movbz r13,0xcb61
0cf022  calls 0x0a4e82
0cf026  movb RL6,RL4
0cf028  mov r12,#0xa142
0cf02c  movbz r13,0xcb53
0cf030  calls 0x0a349a
0cf034  cmpb RL4,RL6
0cf036  jmpr cc_NC,0x0cf066
0cf038  jnb 0xfd68.0x2,0x0cf066
0cf03c  jb 0xfd9e.0x7,0x0cf066
0cf040  subb 0xcb62,0xff1e
0cf044  movb RL6,0xcb62
0cf048  cmpb RL6,0x153
0cf04c  jmpa cc_ULE,0x0cf0be
0cf050  bclr 0xfd68.0x2
0cf052  movb 0xcb62,0xff1c
0cf056  bset 0xfd68.0x7
0cf058  calls 0x0cf6fe
0cf05c  mov r12,#0x7
0cf05e  mov r13,#0x4
0cf060  calls 0x0b6f98
0cf064  jmpr cc_UC,0x0cf0ba
0cf066  LAB_0cf066: movb 0xcb62,0xff1c
0cf06a  movb RL6,0xcb53
0cf06e  movb 0xcb61,RL6
0cf072  jnb 0xfd9e.0x7,0x0cf07c
0cf076  jb 0xfd68.0x7,0x0cf0be
0cf07a  jmpr cc_UC,0x0cf0b2
0cf07c  LAB_0cf07c: movb RL6,0xcb53
0cf080  cmpb RL6,0x376
0cf084  jmpr cc_NC,0x0cf0ae
0cf086  movb RL1,0xcb56
0cf08a  cmpb RL1,0x397
0cf08e  jmpr cc_ULE,0x0cf0ae
0cf090  mov r12,#0x7
0cf092  mov r13,#0x4
0cf094  calls 0x0b6b68
0cf098  bmov 0xfd9e.0x7,0xfd9c.0x1
0cf09c  jmpr cc_NN,0x0cf0be
0cf09e  bset 0xfd68.0x7
0cf0a0  bclr 0xfd68.0x2
0cf0a2  calls 0x0cf6fe
0cf0a6  movbz r8,0xcb56
0cf0aa  shl r8,#0x2
0cf0ac  jmpr cc_UC,0x0cf0be
0cf0ae  LAB_0cf0ae: mov r9,0xe46e
0cf0b2  LAB_0cf0b2: mov r12,#0x7
0cf0b4  mov r13,#0x0
0cf0b6  calls 0x0b6b68
0cf0ba  LAB_0cf0ba: bmov 0xfd9e.0x7,0xfd9c.0x1
0cf0be  LAB_0cf0be: jb 0xfdbe.0x0,0x0cf170
0cf0c2  jnb 0xfd68.0x0,0x0cf168
0cf0c6  jb 0xfdbe.0x1,0x0cf182
0cf0ca  jb 0xfd68.0x1,0x0cf0f0
0cf0ce  movb RL6,0xcb54
0cf0d2  cmpb RL6,0x392
0cf0d6  jmpr cc_C,0x0cf0dc
0cf0d8  jnb 0xfd68.0x7,0x0cf0ea
0cf0dc  LAB_0cf0dc: bset 0xfd68.0x1
0cf0de  mov r6,0x768
0cf0e2  mov 0xf648,r6
0cf0e6  jmpa cc_UC,0x0cf182
0cf0ea  LAB_0cf0ea: bclr 0xfd68.0x0
0cf0ec  jmpa cc_UC,0x0cf182
0cf0f0  LAB_0cf0f0: jnb 0xfdbe.0x5,0x0cf108
0cf0f4  mov r6,0xf646
0cf0f8  jmpa cc_NE,0x0cf182
0cf0fc  mov r12,0xe470
0cf100  mov 0xf646,r12
0cf104  jmpa cc_UC,0x0cf182
0cf108  LAB_0cf108: mov r6,0xf646
0cf10c  jmpr cc_EQ,0x0cf116
0cf10e  mov 0xe470,r6
0cf112  mov 0xf646,0xff1c
0cf116  LAB_0cf116: jnb 0xfd68.0x7,0x0cf12a
0cf11a  movbz r12,0xcb53
0cf11e  movbz r13,0xcb54
0cf122  calls 0x0a4e82
0cf126  movb RL6,RL4
0cf128  jmpr cc_UC,0x0cf138
0cf12a  LAB_0cf12a: movbz r12,0xcb53
0cf12e  movbz r13,0xcb54
0cf132  calls 0x0a4e94
0cf136  movb RL6,RL4
0cf138  LAB_0cf138: mov r12,#0xa14a
0cf13c  movbz r13,0xcb54
0cf140  calls 0x0a349a
0cf144  cmpb RL4,RL6
0cf146  jmpr cc_NC,0x0cf182
0cf148  movb RL6,0xcb62
0cf14c  jmpr cc_NE,0x0cf182
0cf14e  jb 0xfd68.0x5,0x0cf182
0cf152  calls 0x0cf6fe
0cf156  mov r12,#0x7
0cf158  mov r13,#0x0
0cf15a  calls 0x0b6f98
0cf15e  bmov 0xfd9e.0x7,0xfd9c.0x1
0cf162  bclr 0xfd68.0x7
0cf164  bclr 0xfd68.0x6
0cf166  jmpr cc_UC,0x0cf182
0cf168  LAB_0cf168: bclr 0xfd68.0x1
0cf16a  mov 0xf648,0xff1c
0cf16e  jmpr cc_UC,0x0cf17e
0cf170  LAB_0cf170: bclr 0xfd68.0x1
0cf172  mov 0xf648,0xff1c
0cf176  mov r6,0x76a
0cf17a  mov 0xe470,r6
0cf17e  LAB_0cf17e: mov 0xf646,0xff1c
0cf182  LAB_0cf182: jnb 0xfd9e.0x7,0x0cf1aa
0cf186  jb 0xfd68.0xe,0x0cf1a4
0cf18a  mov r12,r8
0cf18c  shr r12,#0x2
0cf18e  mov r6,r12
0cf190  movb RL1,0x398
0cf194  cmpb RL6,RL1
0cf196  jmpr cc_ULE,0x0cf19e
0cf198  movb 0xcb56,RL1
0cf19c  jmpr cc_UC,0x0cf1a4
0cf19e  LAB_0cf19e: mov r6,r12
0cf1a0  movb 0xcb56,RL6
0cf1a4  LAB_0cf1a4: movbz r9,0xcb56
0cf1a8  shl r9,#0x2
0cf1aa  LAB_0cf1aa: bmov 0xfd68.0xe,0xfd9e.0x7
0cf1ae  mov 0xe46e,r9
0cf1b2  shr r9,#0x2
0cf1b4  mov r6,r9
0cf1b6  movb 0xcb55,RL6
0cf1ba  movbz r12,RL6
0cf1bc  movbz r13,0xcb57
0cf1c0  calls 0x0a4e06
0cf1c4  addb RL4,#0x80
0cf1c8  movb 0xcb58,RL4
0cf1cc  bclr 0xfd68.0xb
0cf1ce  jnb 0xfdaa.0x7,0x0cf1e2
0cf1d2  mov r12,#0x67
0cf1d6  calls 0x0b7460
0cf1da  cmpb RL4,#0x4
0cf1dc  jmpr cc_NE,0x0cf1f2
0cf1de  bset 0xfd68.0xb
0cf1e0  jmpr cc_UC,0x0cf1f2
0cf1e2  LAB_0cf1e2: jnb 0xfd68.0x9,0x0cf1ee
0cf1e6  jb 0xfd68.0xa,0x0cf1f2
0cf1ea  jnb 0xfd68.0x8,0x0cf1f2
0cf1ee  LAB_0cf1ee: bset 0xfd68.0x9
0cf1f0  bset 0xfd68.0xa
0cf1f2  LAB_0cf1f2: jb 0xfd76.0x0,0x0cf1fa
0cf1f6  jmpa cc_UC,0x0cf410
0cf1fa  LAB_0cf1fa: mov r8,0xe482
0cf1fe  mov 0xe47e,r8
0cf202  mov 0xe480,r8
0cf206  mov r9,0xf9b6
0cf20a  and r9,#0x3ff
0cf20e  mov 0xe47c,r9
0cf212  shr r9,#0x2
0cf214  mov r6,r9
0cf216  movb 0xcb5e,RL6
0cf21a  mov r12,#0xa12a
0cf21e  mov r13,0xe47c
0cf222  calls 0x0a363a
0cf226  mov 0xe482,r4
0cf22a  shr r4,#0x2
0cf22c  movb 0xcb5c,RL4
0cf230  movb 0xcb5a,RL4
0cf234  bclr 0xfd68.0xc
0cf236  mov r8,0xe47c
0cf23a  cmp r8,0x820
0cf23e  jmpr cc_NC,0x0cf256
0cf240  bset 0xfd68.0xc
0cf242  jnb 0xfd68.0xb,0x0cf24a
0cf246  jmpa cc_UC,0x0cf326
0cf24a  LAB_0cf24a: mov r12,#0x67
0cf24e  mov r13,#0x2
0cf250  calls 0x0b6b68
0cf254  jmpr cc_UC,0x0cf288
0cf256  LAB_0cf256: mov r8,0xe47c
0cf25a  cmp r8,0x81e
0cf25e  jmpr cc_ULE,0x0cf2aa
0cf260  bset 0xfd68.0xc
0cf262  jb 0xfd68.0xb,0x0cf326
0cf266  movb RL6,0xcb4f
0cf26a  cmpb RL6,0x3bd
0cf26e  jmpr cc_NC,0x0cf274
0cf270  jb 0xfdc6.0x9,0x0cf27e
0cf274  LAB_0cf274: movb RL6,0xcb4f
0cf278  cmpb RL6,0x3bd
0cf27c  jmpr cc_C,0x0cf29e
0cf27e  LAB_0cf27e: mov r12,#0x67
0cf282  mov r13,#0x1
0cf284  calls 0x0b6b68
0cf288  LAB_0cf288: bmov 0xfdaa.0x7,0xfd9c.0x1
0cf28c  mov r8,0xe480
0cf290  mov 0xe47e,r8
0cf294  jnb 0xfdaa.0x7,0x0cf326
0cf298  bclr 0xfd68.0xa
0cf29a  jmpa cc_UC,0x0cf326
0cf29e  LAB_0cf29e: mov r8,0xe480
0cf2a2  mov 0xe47e,r8
0cf2a6  jmpa cc_UC,0x0cf326
0cf2aa  LAB_0cf2aa: movbz r12,0xcb5a
0cf2ae  movbz r13,0xcb63
0cf2b2  calls 0x0a4e82
0cf2b6  movb RL6,RL4
0cf2b8  mov r12,#0xa132
0cf2bc  movbz r13,0xcb5a
0cf2c0  calls 0x0a349a
0cf2c4  cmpb RL4,RL6
0cf2c6  jmpr cc_NC,0x0cf2fa
0cf2c8  jnb 0xfd68.0x9,0x0cf2fa
0cf2cc  jb 0xfdaa.0x7,0x0cf2fa
0cf2d0  subb 0xcb64,0xff1e
0cf2d4  movb RL6,0xcb64
0cf2d8  cmpb RL6,0x152
0cf2dc  jmpr cc_ULE,0x0cf326
0cf2de  movb 0xcb64,0xff1c
0cf2e2  bclr 0xfd68.0x9
0cf2e4  bset 0xfd68.0xb
0cf2e6  bclr 0xfd68.0xa
0cf2e8  bclr 0xfd68.0xd
0cf2ea  mov 0xf64a,0xff1c
0cf2ee  mov r12,#0x67
0cf2f2  mov r13,#0x4
0cf2f4  calls 0x0b6f98
0cf2f8  jmpr cc_UC,0x0cf322
0cf2fa  LAB_0cf2fa: movb 0xcb64,0xff1c
0cf2fe  movb RL6,0xcb5a
0cf302  movb 0xcb63,RL6
0cf306  jnb 0xfdaa.0x7,0x0cf310
0cf30a  jb 0xfd68.0xb,0x0cf326
0cf30e  jmpr cc_UC,0x0cf318
0cf310  LAB_0cf310: mov r8,0xe482
0cf314  mov 0xe47e,r8
0cf318  LAB_0cf318: mov r12,#0x67
0cf31c  mov r13,#0x0
0cf31e  calls 0x0b6b68
0cf322  LAB_0cf322: bmov 0xfdaa.0x7,0xfd9c.0x1
0cf326  LAB_0cf326: jb 0xfdbe.0x0,0x0cf3ca
0cf32a  jnb 0xfd68.0xa,0x0cf3ca
0cf32e  jb 0xfdbe.0x1,0x0cf3d0
0cf332  movb RL6,0xcb55
0cf336  cmpb RL6,0x39b
0cf33a  jmpr cc_ULE,0x0cf340
0cf33c  jnb 0xfd9e.0x7,0x0cf350
0cf340  LAB_0cf340: mov r8,0xd1c0
0cf344  cmp r8,0x784
0cf348  jmpa cc_ULE,0x0cf3d0
0cf34c  jb 0xfdaa.0x8,0x0cf3d0
0cf350  LAB_0cf350: jb 0xfd68.0xd,0x0cf372
0cf354  movb RL6,0xcb5b
0cf358  cmpb RL6,0x35a
0cf35c  jmpr cc_C,0x0cf362
0cf35e  jnb 0xfd68.0xb,0x0cf36e
0cf362  LAB_0cf362: bset 0xfd68.0xd
0cf364  mov r8,0x766
0cf368  mov 0xf64a,r8
0cf36c  jmpr cc_UC,0x0cf3d0
0cf36e  LAB_0cf36e: bclr 0xfd68.0xa
0cf370  jmpr cc_UC,0x0cf3d0
0cf372  LAB_0cf372: jnb 0xfd68.0xb,0x0cf386
0cf376  movbz r12,0xcb5a
0cf37a  movbz r13,0xcb5b
0cf37e  calls 0x0a4e82
0cf382  movb RL6,RL4
0cf384  jmpr cc_UC,0x0cf394
0cf386  LAB_0cf386: movbz r12,0xcb5a
0cf38a  movbz r13,0xcb5b
0cf38e  calls 0x0a4e94
0cf392  movb RL6,RL4
0cf394  LAB_0cf394: mov r12,#0xa13a
0cf398  movbz r13,0xcb5b
0cf39c  calls 0x0a349a
0cf3a0  cmpb RL4,RL6
0cf3a2  jmpr cc_NC,0x0cf3d0
0cf3a4  movb RL6,0xcb64
0cf3a8  jmpr cc_NE,0x0cf3d0
0cf3aa  jb 0xfd68.0xc,0x0cf3d0
0cf3ae  mov 0xf64a,0xff1c
0cf3b2  mov r12,#0x67
0cf3b6  mov r13,#0x0
0cf3b8  calls 0x0b6f98
0cf3bc  bmov 0xfdaa.0x7,0xfd9c.0x1
0cf3c0  bclr 0xfd68.0x8
0cf3c2  bclr 0xfd68.0xd
0cf3c4  bclr 0xfd68.0xa
0cf3c6  bclr 0xfd68.0xb
0cf3c8  jmpr cc_UC,0x0cf3d0
0cf3ca  LAB_0cf3ca: mov 0xf64a,0xff1c
0cf3ce  bclr 0xfd68.0xd
0cf3d0  LAB_0cf3d0: jnb 0xfdaa.0x7,0x0cf3f2
0cf3d4  movbz r12,0xcb55
0cf3d8  movbz r13,0x357
0cf3dc  calls 0x0a4e94
0cf3e0  movbz r12,RL4
0cf3e2  mov r13,#0x40
0cf3e6  calls 0x0a42ce
0cf3ea  movbz r8,RL4
0cf3ec  shl r8,#0x2
0cf3ee  mov 0xe47e,r8
0cf3f2  LAB_0cf3f2: mov r8,0xe47e
0cf3f6  mov 0xe482,r8
0cf3fa  shr r8,#0x2
0cf3fc  mov r6,r8
0cf3fe  movb 0xcb5c,RL6
0cf402  movbz r12,0xcb55
0cf406  movbz r13,RL6
0cf408  calls 0x0a4e06
0cf40c  movb 0xcb5f,RL4
0cf410  LAB_0cf410: mov r6,[r0+]
0cf412  mov r8,[r0+]
0cf414  mov r9,[r0+]
0cf416  rets
*/
