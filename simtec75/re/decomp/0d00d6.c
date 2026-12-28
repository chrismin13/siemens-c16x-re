// thr_adapt_learn @ 0d00d6  (1482 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* 5 ms (0d5376/event 15) throttle adaptation SM (E498 states 0..9): quick check (FD6A.4=0:
   0->8->3->7, test 2468) or full stop relearn (FD6A.4=1: 1->2->3->4->5->9->6->7, learns rest E48A/C
   and closed E48E/90, tests 3427/275); FD6A.6 motor off, FD6A.5 inj cut; preconditions
   ubatt/rpm<=192/vss<=2/ECT/IAT (bypassed if 0x3D00==0xFF)/TPS/WDM; P2176 (0x3E) sym 1..8 */

void thr_adapt_learn(void)

{
  undefined1 in_RL1;
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  
  if ((v_pwr_flags & 0x800) == 0) {
    return;
  }
  if ((v_mon_status & 1) != 0) {
    return;
  }
  if (v_ubatt < c_thr_adapt_vbatt_min) {
    _v_thr_adapt_flags = _v_thr_adapt_flags | 0x100;
    in_RL1 = 5;
  }
  if ((v_mon_status & 2) != 0) {
    _v_thr_adapt_flags = _v_thr_adapt_flags | 0x1000;
    in_RL1 = 7;
  }
  if (c_thr_adapt_max_rpm32 < v_rpm32) {
    _v_thr_adapt_flags = _v_thr_adapt_flags | 0x200;
    in_RL1 = 8;
  }
  if (2 < v_vehicle_speed) {
    _v_thr_adapt_flags = _v_thr_adapt_flags | 0x400;
    in_RL1 = 6;
  }
  if ((((v_ect < c_thr_adapt_ect_min) || (c_thr_adapt_ect_max < v_ect)) ||
      (v_iat < c_thr_adapt_iat_min)) && (DAT_003d00 != -1)) {
    _v_thr_adapt_flags = _v_thr_adapt_flags | 0x800;
    in_RL1 = 4;
  }
  if (((DAT_00fda4 & 0x1000) != 0) || ((DAT_00fda4 & 0x2000) != 0)) {
    _v_thr_adapt_flags = _v_thr_adapt_flags | 0x2000;
    in_RL1 = 7;
  }
  if ((((_v_thr_adapt_flags & 0x100) == 0) && ((_v_thr_adapt_flags & 0x1000) == 0)) &&
     (((_v_thr_adapt_flags & 0x200) == 0 &&
      ((((_v_thr_adapt_flags & 0x400) == 0 && ((_v_thr_adapt_flags & 0x800) == 0)) &&
       ((_v_thr_adapt_flags & 0x2000) == 0)))))) {
    _v_thr_adapt_flags = _v_thr_adapt_flags | 1;
  }
  else {
    _v_thr_adapt_flags = _v_thr_adapt_flags & 0xfffe;
    if (((v_tps_start_flags & 0x10) != 0) && ((DAT_00fd16 & 2) == 0)) {
      obd_fault_report(0x3e,in_RL1);
      DAT_00fda4 = DAT_00fda4 & 0xbfff | ((v_flt_status_tmp & 2) >> 1) << 0xe;
    }
    v_thr_adapt_state = 7;
  }
  switch(v_thr_adapt_state) {
  case 0:
  case 3:
  case 6:
    if (((v_tps_start_flags & 0x10) == 0) && ((v_eng_flags & 2) != 0)) {
      v_thr_adapt_state = 7;
      _v_thr_adapt_flags = _v_thr_adapt_flags & 0xfffe;
      return;
    }
    if (DAT_00cb6a == '\0') {
      if (v_thr_adapt_state == 0) {
        DAT_00cb6a = c_thr_adapt_timeout_a;
        DAT_00cb6b = 0;
        v_thr_adapt_state = 1;
        v_tps_start_flags = v_tps_start_flags | 0x10;
        return;
      }
      obd_fault_report(0x3e,3);
      v_thr_adapt_state = 7;
      _v_thr_adapt_flags = _v_thr_adapt_flags & 0xfffd;
      DAT_00fda4 = DAT_00fda4 & 0xbfff | ((v_flt_status_tmp & 2) >> 1) << 0xe;
      return;
    }
    DAT_00cb6a = DAT_00cb6a + -1;
    uVar1 = lib_absdiff_u16(v_thr_rest_tps1,v_tps1_raw);
    if (c_thr_adapt_rest_tol < uVar1) {
      DAT_00cb6b = 0;
      return;
    }
    uVar1 = lib_absdiff_u16(v_thr_rest_tps2,v_tps2_raw);
    if (c_thr_adapt_rest_tol < uVar1) {
      DAT_00cb6b = 0;
      return;
    }
    DAT_00cb6b = DAT_00cb6b + 1;
    if (DAT_00cb6b < c_thr_adapt_stable_rest) {
      return;
    }
    if ((v_tps_start_flags & 0x10) == 0) {
      if (v_thr_adapt_state == 0) {
        v_thr_adapt_state = 8;
        DAT_00cb6a = c_thr_adapt_timeout_c;
        DAT_00cb6b = 0;
LAB_0d025a:
        v_tps_start_flags = v_tps_start_flags & 0xffbf;
        goto LAB_0d0264;
      }
    }
    else if (v_thr_adapt_state == 3) {
      v_thr_adapt_state = 4;
      goto LAB_0d025a;
    }
    v_thr_adapt_state = 7;
LAB_0d0264:
    _v_thr_adapt_flags = _v_thr_adapt_flags | 2;
    return;
  case 1:
    if (DAT_00cb6a != '\0') {
      DAT_00cb6a = DAT_00cb6a + -1;
      uVar1 = lib_absdiff_u16((ushort)c_thr_stop_def_c << 2,v_tps1_raw);
      if ((ushort)c_thr_adapt_rest_win * 2 < uVar1) {
        DAT_00cb6b = 0;
        return;
      }
      uVar1 = lib_absdiff_u16((ushort)c_thr_rest_def_tps2 << 2,v_tps2_raw);
      if (uVar1 <= (ushort)c_thr_adapt_rest_win * 2) {
        if (DAT_00cb6b == '\0') {
          DAT_00e49a = v_tps1_raw;
          DAT_00e49c = v_tps2_raw;
        }
        else {
          uVar1 = lib_absdiff_u16(DAT_00e49a,v_tps1_raw);
          if ((c_thr_adapt_noise_tol < uVar1) ||
             (uVar1 = lib_absdiff_u16(DAT_00e49c,v_tps2_raw), c_thr_adapt_noise_tol < uVar1)) {
            DAT_00e49a = v_tps1_raw;
            DAT_00e49c = v_tps2_raw;
            DAT_00cb6b = '\0';
          }
        }
        if (c_thr_adapt_stable_learn <= (byte)(DAT_00cb6b + 1)) {
          v_thr_rest_tps1 = (ushort)(DAT_00e49a + v_tps1_raw) >> 1;
          v_thr_rest_tps2 = (ushort)(DAT_00e49c + v_tps2_raw) >> 1;
          v_thr_adapt_state = 2;
          DAT_00cb6a = c_thr_adapt_timeout_c;
          DAT_00cb6b = 0;
          v_tps_start_flags = v_tps_start_flags & 0xffbf;
          _v_thr_adapt_flags = _v_thr_adapt_flags | 4;
          return;
        }
        DAT_00cb6b = DAT_00cb6b + 1;
        return;
      }
      DAT_00cb6b = 0;
      return;
    }
    break;
  case 2:
    if (v_thr_adapt_cmd < c_thr_adapt_test_angle_1) {
      if (c_thr_adapt_test_angle_1 < v_thr_adapt_cmd + c_thr_adapt_ramp_up) {
        v_thr_adapt_cmd = c_thr_adapt_test_angle_1;
        return;
      }
      v_thr_adapt_cmd = v_thr_adapt_cmd + c_thr_adapt_ramp_up;
      return;
    }
    if (DAT_00cb6a != '\0') {
      DAT_00cb6a = DAT_00cb6a + -1;
      uVar1 = lib_absdiff_u16(c_thr_adapt_test_angle_1,v_thr_angle);
      if (c_thr_adapt_angle_tol < uVar1) {
        return;
      }
      goto LAB_0d042a;
    }
    obd_fault_report(0x3e,3);
    goto LAB_0d0622;
  case 4:
    if (v_thr_adapt_cmd == 0) {
      v_thr_adapt_state = 5;
      DAT_00cb6a = c_thr_adapt_timeout_a;
      DAT_00cb6b = 0;
      return;
    }
    v_thr_adapt_cmd = lib_sub_sat_u16(c_thr_adapt_ramp_dn);
    return;
  case 5:
    if (DAT_00cb6a != '\0') {
      DAT_00cb6a = DAT_00cb6a + -1;
      uVar1 = lib_absdiff_u16((ushort)c_tps1_min_u8 << 2,v_tps1_raw);
      if ((ushort)c_thr_adapt_stop_win * 2 < uVar1) {
        DAT_00cb6b = 0;
        return;
      }
      uVar1 = lib_absdiff_u16((ushort)c_tps2_max_u8 << 2,v_tps2_raw);
      if ((ushort)c_thr_adapt_stop_win * 2 < uVar1) {
        DAT_00cb6b = 0;
        return;
      }
      if (DAT_00cb6b == '\0') {
        DAT_00e49a = v_tps1_raw;
        DAT_00e49c = v_tps2_raw;
      }
      else {
        uVar1 = lib_absdiff_u16(DAT_00e49a,v_tps1_raw);
        if ((c_thr_adapt_noise_tol < uVar1) ||
           (uVar1 = lib_absdiff_u16(DAT_00e49c,v_tps2_raw), c_thr_adapt_noise_tol < uVar1)) {
          DAT_00e49a = v_tps1_raw;
          DAT_00e49c = v_tps2_raw;
          DAT_00cb6b = '\0';
        }
      }
      DAT_00cb6b = DAT_00cb6b + 1;
      if (c_thr_adapt_stable_learn <= DAT_00cb6b) {
        v_thr_closed_tps1 = (ushort)(DAT_00e49a + v_tps1_raw) >> 1;
        v_thr_closed_tps2 = (ushort)(DAT_00e49c + v_tps2_raw) >> 1;
        v_thr_zero_tps1 = lib_add_sat_u16(c_thr_adapt_zero_margin);
        v_thr_zero_tps2 = lib_sub_sat_u16(v_thr_closed_tps2,c_thr_adapt_zero_margin);
        uVar2 = lib_sub_sat_u16(v_thr_rest_tps1,v_thr_zero_tps1);
        uVar1 = lib_mul_u16_shrn_sat(uVar2,c_thr_angle_gain,10);
        uVar2 = lib_sub_sat_u16(v_thr_zero_tps2,v_thr_rest_tps2);
        uVar3 = lib_mul_u16_shrn_sat(uVar2,c_thr_angle_gain,10);
        v_thr_rest_angle = (uVar1 >> 1) + (uVar3 >> 1);
        v_thr_adapt_state = 9;
        v_tps_start_flags = v_tps_start_flags & 0xffef;
        _v_thr_adapt_flags = _v_thr_adapt_flags | 0x10;
        return;
      }
      return;
    }
    obd_fault_report(0x3e,2);
    goto LAB_0d0622;
  case 7:
    v_tps_start_flags = v_tps_start_flags & 0xff1f;
    fuel_cyl_disable_mask();
    v_thr_zero_tps1 = lib_add_sat_u16(v_thr_closed_tps1,c_thr_adapt_zero_margin);
    v_thr_zero_tps2 = lib_sub_sat_u16(v_thr_closed_tps2,c_thr_adapt_zero_margin);
    uVar2 = lib_sub_sat_u16(v_thr_rest_tps1,v_thr_zero_tps1);
    uVar1 = lib_mul_u16_shrn_sat(uVar2,c_thr_angle_gain,10);
    uVar2 = lib_sub_sat_u16(v_thr_zero_tps2,v_thr_rest_tps2);
    uVar3 = lib_mul_u16_shrn_sat(uVar2,c_thr_angle_gain,10);
    v_thr_rest_angle = (uVar1 >> 1) + (uVar3 >> 1);
    _v_thr_adapt_flags = _v_thr_adapt_flags | 0x80;
    return;
  case 8:
    if ((v_eng_flags & 2) != 0) {
      v_thr_adapt_state = 7;
      _v_thr_adapt_flags = _v_thr_adapt_flags & 0xfffe;
      return;
    }
    if (v_thr_adapt_cmd < c_thr_adapt_test_angle_2) {
      if (c_thr_adapt_test_angle_2 < v_thr_adapt_cmd + c_thr_adapt_ramp_up) {
        v_thr_adapt_cmd = c_thr_adapt_test_angle_2;
        return;
      }
      v_thr_adapt_cmd = v_thr_adapt_cmd + c_thr_adapt_ramp_up;
      return;
    }
    if (DAT_00cb6a == '\0') {
      v_thr_adapt_state = 7;
      return;
    }
    DAT_00cb6a = DAT_00cb6a + -1;
    uVar1 = lib_absdiff_u16(c_thr_adapt_test_angle_2,v_thr_angle);
    if (c_thr_adapt_angle_tol < uVar1) {
      return;
    }
LAB_0d042a:
    v_thr_adapt_state = 3;
    DAT_00cb6a = c_thr_adapt_timeout_b;
    DAT_00cb6b = 0;
    v_tps_start_flags = v_tps_start_flags | 0x40;
    v_thr_adapt_cmd = v_thr_rest_angle;
    _v_thr_adapt_flags = _v_thr_adapt_flags | 8;
    return;
  case 9:
    if (v_thr_adapt_cmd < c_thr_adapt_test_angle_3) {
      if (c_thr_adapt_test_angle_3 < v_thr_adapt_cmd + c_thr_adapt_ramp_up) {
        v_thr_adapt_cmd = c_thr_adapt_test_angle_3;
        return;
      }
      v_thr_adapt_cmd = v_thr_adapt_cmd + c_thr_adapt_ramp_up;
      return;
    }
    if (DAT_00cb6a != '\0') {
      DAT_00cb6a = DAT_00cb6a + -1;
      uVar1 = lib_absdiff_u16(c_thr_adapt_test_angle_3,v_thr_angle);
      if (uVar1 <= c_thr_adapt_angle_tol) {
        v_thr_adapt_state = 6;
        DAT_00cb6a = c_thr_adapt_timeout_b;
        DAT_00cb6b = 0;
        v_tps_start_flags = v_tps_start_flags | 0x40;
        v_thr_adapt_cmd = v_thr_rest_angle;
        return;
      }
      return;
    }
    break;
  default:
    return;
  }
  obd_fault_report(0x3e,1);
LAB_0d0622:
  DAT_00fda4 = DAT_00fda4 & 0xbfff | ((v_flt_status_tmp & 2) >> 1) << 0xe;
  v_thr_adapt_state = 7;
  return;
}


/* ---- disassembly ----
0d00d6  jb 0xfd8a.0xb,0x0d00de
0d00da  jmpa cc_UC,0x0d069e
0d00de  LAB_0d00de: jnb 0xfd94.0x0,0x0d00e6
0d00e2  jmpa cc_UC,0x0d069e
0d00e6  LAB_0d00e6: movb RL2,0xcd3a
0d00ea  cmpb RL2,0x41f
0d00ee  jmpr cc_NC,0x0d00fa
0d00f0  mov r12,#0x100
0d00f4  or 0xe49e,r12
0d00f8  movb RL1,#0x5
0d00fa  LAB_0d00fa: jnb 0xfd94.0x1,0x0d0108
0d00fe  mov r12,#0x1000
0d0102  or 0xe49e,r12
0d0106  movb RL1,#0x7
0d0108  LAB_0d0108: movb RL2,0xcada
0d010c  cmpb RL2,0x282
0d0110  jmpr cc_ULE,0x0d011c
0d0112  mov r12,#0x200
0d0116  or 0xe49e,r12
0d011a  movb RL1,#0x8
0d011c  LAB_0d011c: movb RL2,0xcbc6
0d0120  cmpb RL2,#0x2
0d0122  jmpr cc_ULE,0x0d012e
0d0124  mov r12,#0x400
0d0128  or 0xe49e,r12
0d012c  movb RL1,#0x6
0d012e  LAB_0d012e: movb RL2,0xcb55
0d0132  cmpb RL2,0x386
0d0136  jmpr cc_C,0x0d0148
0d0138  cmpb RL2,0x375
0d013c  jmpr cc_UGT,0x0d0148
0d013e  movb RL3,0xcb4f
0d0142  cmpb RL3,0x3b7
0d0146  jmpr cc_NC,0x0d0160
0d0148  LAB_0d0148: extp 0x0, #0x1
0d014c  movb RL2,0x3d00
0d0150  cmpb RL2,#0xff
0d0154  jmpr cc_EQ,0x0d0160
0d0156  mov r12,#0x800
0d015a  or 0xe49e,r12
0d015e  movb RL1,#0x4
0d0160  LAB_0d0160: jb 0xfda4.0xc,0x0d0168
0d0164  jnb 0xfda4.0xd,0x0d0172
0d0168  LAB_0d0168: mov r12,#0x2000
0d016c  or 0xe49e,r12
0d0170  movb RL1,#0x7
0d0172  LAB_0d0172: mov r12,0xe49e
0d0176  jb r12.0x8,0x0d018e
0d017a  jb r12.0xc,0x0d018e
0d017e  jb r12.0x9,0x0d018e
0d0182  jb r12.0xa,0x0d018e
0d0186  jb r12.0xb,0x0d018e
0d018a  jnb r12.0xd,0x0d01b8
0d018e  LAB_0d018e: mov r12,#0xfffe
0d0192  and 0xe49e,r12
0d0196  jnb 0xfd6a.0x4,0x0d01b0
0d019a  jb 0xfd16.0x1,0x0d01b0
0d019e  mov [-r0],r1
0d01a0  mov r12,#0x3e
0d01a4  mov r1,[r0+]
0d01a6  movbz r13,RL1
0d01a8  calls 0x0b6f98
0d01ac  bmov 0xfda4.0xe,0xfd9c.0x1
0d01b0  LAB_0d01b0: mov r12,#0x7
0d01b2  mov 0xe498,r12
0d01b6  jmpr cc_UC,0x0d01be
0d01b8  LAB_0d01b8: mov r12,#0x1
0d01ba  or 0xe49e,r12
0d01be  LAB_0d01be: mov r12,0xe498
0d01c2  cmp r12,#0x9
0d01c6  jmpa cc_UGT,0x0d069e
0d01ca  shl r12,#0x1
0d01cc  add r12,#0xa19c
0d01d0  mov r12,[r12]
0d01d2  switchD: jmpi cc_UC,[r12]
0d01d4  caseD_0: jb 0xfd6a.0x4,0x0d01e8
0d01d8  jnb 0xfdbe.0x1,0x0d01e8
0d01dc  mov r12,#0xfffe
0d01e0  and 0xe49e,r12
0d01e4  jmpa cc_UC,0x0d0626
0d01e8  LAB_0d01e8: movb RL1,0xcb6a
0d01ec  jmpa cc_EQ,0x0d026c
0d01f0  addb 0xcb6a,0xff1e
0d01f4  mov r12,0xe48a
0d01f8  mov r13,0xd0c6
0d01fc  calls 0x0a4ea8
0d0200  movbz r12,0x402
0d0204  cmp r4,r12
0d0206  jmpa cc_UGT,0x0d05a0
0d020a  mov r12,0xe48c
0d020e  mov r13,0xd0c8
0d0212  calls 0x0a4ea8
0d0216  movbz r12,0x402
0d021a  cmp r4,r12
0d021c  jmpa cc_UGT,0x0d05a0
0d0220  subb 0xcb6b,0xff1e
0d0224  movb RL1,0xcb6b
0d0228  cmpb RL1,0x305
0d022c  jmpa cc_C,0x0d069e
0d0230  jnb 0xfd6a.0x4,0x0d0242
0d0234  mov r12,0xe498
0d0238  cmp r12,#0x3
0d023a  jmpr cc_NE,0x0d025e
0d023c  sub 0xe498,0xff1e
0d0240  jmpr cc_UC,0x0d025a
0d0242  LAB_0d0242: mov r12,0xe498
0d0246  jmpr cc_NE,0x0d025e
0d0248  mov r13,#0x8
0d024a  mov 0xe498,r13
0d024e  movb RL1,0x32b
0d0252  movb 0xcb6a,RL1
0d0256  movb 0xcb6b,0xff1c
0d025a  LAB_0d025a: bclr 0xfd6a.0x6
0d025c  jmpr cc_UC,0x0d0264
0d025e  LAB_0d025e: mov r12,#0x7
0d0260  mov 0xe498,r12
0d0264  LAB_0d0264: mov r12,#0x2
0d0266  or 0xe49e,r12
0d026a  rets
0d026c  LAB_0d026c: mov r12,0xe498
0d0270  jmpr cc_NE,0x0d027e
0d0272  bset 0xfd6a.0x4
0d0274  mov r13,#0x1
0d0276  mov 0xe498,r13
0d027a  jmpa cc_UC,0x0d0598
0d027e  LAB_0d027e: mov r12,#0x3e
0d0282  mov r13,#0x3
0d0284  calls 0x0b6f98
0d0288  bmov 0xfda4.0xe,0xfd9c.0x1
0d028c  mov r12,#0xfffd
0d0290  and 0xe49e,r12
0d0294  jmpa cc_UC,0x0d0626
0d0298  caseD_1: movb RL1,0xcb6a
0d029c  jmpa cc_EQ,0x0d0618
0d02a0  addb 0xcb6a,0xff1e
0d02a4  movbz r12,0x406
0d02a8  shl r12,#0x2
0d02aa  mov r13,0xd0c6
0d02ae  calls 0x0a4ea8
0d02b2  movbz r12,0x400
0d02b6  shl r12,#0x1
0d02b8  cmp r4,r12
0d02ba  jmpa cc_UGT,0x0d05a0
0d02be  movbz r12,0x407
0d02c2  shl r12,#0x2
0d02c4  mov r13,0xd0c8
0d02c8  calls 0x0a4ea8
0d02cc  movbz r12,0x400
0d02d0  shl r12,#0x1
0d02d2  cmp r4,r12
0d02d4  jmpa cc_UGT,0x0d05a0
0d02d8  movb RL1,0xcb6b
0d02dc  jmpr cc_NE,0x0d02f0
0d02de  mov r12,0xd0c6
0d02e2  mov 0xe49a,r12
0d02e6  mov r13,0xd0c8
0d02ea  mov 0xe49c,r13
0d02ee  jmpr cc_UC,0x0d032c
0d02f0  LAB_0d02f0: mov r12,0xe49a
0d02f4  mov r13,0xd0c6
0d02f8  calls 0x0a4ea8
0d02fc  movbz r12,0x3fe
0d0300  cmp r4,r12
0d0302  jmpr cc_UGT,0x0d0318
0d0304  mov r12,0xe49c
0d0308  mov r13,0xd0c8
0d030c  calls 0x0a4ea8
0d0310  movbz r12,0x3fe
0d0314  cmp r4,r12
0d0316  jmpr cc_ULE,0x0d032c
0d0318  LAB_0d0318: mov r12,0xd0c6
0d031c  mov 0xe49a,r12
0d0320  mov r13,0xd0c8
0d0324  mov 0xe49c,r13
0d0328  movb 0xcb6b,0xff1c
0d032c  LAB_0d032c: subb 0xcb6b,0xff1e
0d0330  movb RL1,0xcb6b
0d0334  cmpb RL1,0x345
0d0338  jmpa cc_C,0x0d069e
0d033c  mov r12,0xe49a
0d0340  add r12,0xd0c6
0d0344  shr r12,#0x1
0d0346  mov 0xe48a,r12
0d034a  mov r13,0xe49c
0d034e  add r13,0xd0c8
0d0352  shr r13,#0x1
0d0354  mov 0xe48c,r13
0d0358  mov r14,#0x2
0d035a  mov 0xe498,r14
0d035e  movb RL2,0x32b
0d0362  movb 0xcb6a,RL2
0d0366  movb 0xcb6b,0xff1c
0d036a  bclr 0xfd6a.0x6
0d036c  mov r15,#0x4
0d036e  or 0xe49e,r15
0d0372  rets
0d0374  caseD_2: mov r12,0xe492
0d0378  cmp r12,0x7fc
0d037c  jmpr cc_NC,0x0d039c
0d037e  movbz r13,0x3dc
0d0382  add 0xe492,r13
0d0386  mov r12,0xe492
0d038a  cmp r12,0x7fc
0d038e  jmpa cc_ULE,0x0d069e
0d0392  mov r13,0x7fc
0d0396  mov 0xe492,r13
0d039a  rets
0d039c  LAB_0d039c: movb RL1,0xcb6a
0d03a0  jmpr cc_EQ,0x0d03be
0d03a2  addb 0xcb6a,0xff1e
0d03a6  mov r12,0x7fc
0d03aa  mov r13,0xd0bc
0d03ae  calls 0x0a4ea8
0d03b2  movbz r12,0x3db
0d03b6  cmp r4,r12
0d03b8  jmpa cc_UGT,0x0d069e
0d03bc  jmpr cc_UC,0x0d042a
0d03be  LAB_0d03be: mov r12,#0x3e
0d03c2  mov r13,#0x3
0d03c4  calls 0x0b6f98
0d03c8  jmpa cc_UC,0x0d0622
0d03cc  caseD_8: jnb 0xfdbe.0x1,0x0d03e0
0d03d0  mov r12,#0x7
0d03d2  mov 0xe498,r12
0d03d6  mov r13,#0xfffe
0d03da  and 0xe49e,r13
0d03de  rets
0d03e0  LAB_0d03e0: mov r12,0xe492
0d03e4  cmp r12,0x7fe
0d03e8  jmpr cc_NC,0x0d0408
0d03ea  movbz r13,0x3dc
0d03ee  add 0xe492,r13
0d03f2  mov r12,0xe492
0d03f6  cmp r12,0x7fe
0d03fa  jmpa cc_ULE,0x0d069e
0d03fe  mov r13,0x7fe
0d0402  mov 0xe492,r13
0d0406  rets
0d0408  LAB_0d0408: movb RL1,0xcb6a
0d040c  jmpa cc_EQ,0x0d0626
0d0410  addb 0xcb6a,0xff1e
0d0414  mov r12,0x7fe
0d0418  mov r13,0xd0bc
0d041c  calls 0x0a4ea8
0d0420  movbz r12,0x3db
0d0424  cmp r4,r12
0d0426  jmpa cc_UGT,0x0d069e
0d042a  LAB_0d042a: mov r12,#0x3
0d042c  mov 0xe498,r12
0d0430  movb RL1,0x32a
0d0434  movb 0xcb6a,RL1
0d0438  movb 0xcb6b,0xff1c
0d043c  bset 0xfd6a.0x6
0d043e  mov r13,0xd0c0
0d0442  mov 0xe492,r13
0d0446  mov r14,#0x8
0d0448  or 0xe49e,r14
0d044c  rets
0d044e  caseD_4: mov r12,0xe492
0d0452  cmp r12,#0x0
0d0454  jmpa cc_ULE,0x0d0592
0d0458  movbz r13,0x3da
0d045c  calls 0x0a4eb2
0d0460  mov 0xe492,r4
0d0464  rets
0d0466  caseD_5: movb RL1,0xcb6a
0d046a  jmpa cc_EQ,0x0d05a6
0d046e  addb 0xcb6a,0xff1e
0d0472  movbz r12,0x403
0d0476  shl r12,#0x2
0d0478  mov r13,0xd0c6
0d047c  calls 0x0a4ea8
0d0480  movbz r12,0x3ff
0d0484  shl r12,#0x1
0d0486  cmp r4,r12
0d0488  jmpa cc_UGT,0x0d05a0
0d048c  movbz r12,0x404
0d0490  shl r12,#0x2
0d0492  mov r13,0xd0c8
0d0496  calls 0x0a4ea8
0d049a  movbz r12,0x3ff
0d049e  shl r12,#0x1
0d04a0  cmp r4,r12
0d04a2  jmpa cc_UGT,0x0d05a0
0d04a6  movb RL1,0xcb6b
0d04aa  jmpr cc_NE,0x0d04be
0d04ac  mov r12,0xd0c6
0d04b0  mov 0xe49a,r12
0d04b4  mov r13,0xd0c8
0d04b8  mov 0xe49c,r13
0d04bc  jmpr cc_UC,0x0d04fa
0d04be  LAB_0d04be: mov r12,0xe49a
0d04c2  mov r13,0xd0c6
0d04c6  calls 0x0a4ea8
0d04ca  movbz r12,0x3fe
0d04ce  cmp r4,r12
0d04d0  jmpr cc_UGT,0x0d04e6
0d04d2  mov r12,0xe49c
0d04d6  mov r13,0xd0c8
0d04da  calls 0x0a4ea8
0d04de  movbz r12,0x3fe
0d04e2  cmp r4,r12
0d04e4  jmpr cc_ULE,0x0d04fa
0d04e6  LAB_0d04e6: mov r12,0xd0c6
0d04ea  mov 0xe49a,r12
0d04ee  mov r13,0xd0c8
0d04f2  mov 0xe49c,r13
0d04f6  movb 0xcb6b,0xff1c
0d04fa  LAB_0d04fa: subb 0xcb6b,0xff1e
0d04fe  movb RL1,0xcb6b
0d0502  cmpb RL1,0x345
0d0506  jmpa cc_C,0x0d069e
0d050a  mov r12,0xe49a
0d050e  add r12,0xd0c6
0d0512  shr r12,#0x1
0d0514  mov 0xe48e,r12
0d0518  mov r13,0xe49c
0d051c  add r13,0xd0c8
0d0520  shr r13,#0x1
0d0522  mov 0xe490,r13
0d0526  movbz r13,0x401
0d052a  calls 0x0a42e6
0d052e  mov 0xe494,r4
0d0532  mov r12,0xe490
0d0536  movbz r13,0x401
0d053a  calls 0x0a4eb2
0d053e  mov 0xe496,r4
0d0542  mov r12,0xe48a
0d0546  mov r13,0xe494
0d054a  calls 0x0a4eb2
0d054e  mov r12,r4
0d0550  mov r13,0x7ee
0d0554  mov r14,#0xa
0d0556  calls 0x0a4b52
0d055a  shr r4,#0x1
0d055c  mov [-r0],r4
0d055e  mov r12,0xe496
0d0562  mov r13,0xe48c
0d0566  calls 0x0a4eb2
0d056a  mov r12,r4
0d056c  mov r13,0x7ee
0d0570  mov r14,#0xa
0d0572  calls 0x0a4b52
0d0576  shr r4,#0x1
0d0578  mov r12,[r0+]
0d057a  add r12,r4
0d057c  mov 0xd0c0,r12
0d0580  mov r13,#0x9
0d0582  mov 0xe498,r13
0d0586  bclr 0xfd6a.0x4
0d0588  mov r14,#0x10
0d058c  or 0xe49e,r14
0d0590  rets
0d0592  LAB_0d0592: mov r12,#0x5
0d0594  mov 0xe498,r12
0d0598  LAB_0d0598: movb RL1,0x329
0d059c  movb 0xcb6a,RL1
0d05a0  LAB_0d05a0: movb 0xcb6b,0xff1c
0d05a4  rets
0d05a6  LAB_0d05a6: mov r12,#0x3e
0d05aa  mov r13,#0x2
0d05ac  calls 0x0b6f98
0d05b0  jmpr cc_UC,0x0d0622
0d05b2  caseD_9: mov r12,0xe492
0d05b6  cmp r12,0x800
0d05ba  jmpr cc_NC,0x0d05da
0d05bc  movbz r13,0x3dc
0d05c0  add 0xe492,r13
0d05c4  mov r12,0xe492
0d05c8  cmp r12,0x800
0d05cc  jmpa cc_ULE,0x0d069e
0d05d0  mov r13,0x800
0d05d4  mov 0xe492,r13
0d05d8  rets
0d05da  LAB_0d05da: movb RL1,0xcb6a
0d05de  jmpr cc_EQ,0x0d0618
0d05e0  addb 0xcb6a,0xff1e
0d05e4  mov r12,0x800
0d05e8  mov r13,0xd0bc
0d05ec  calls 0x0a4ea8
0d05f0  movbz r12,0x3db
0d05f4  cmp r4,r12
0d05f6  jmpa cc_UGT,0x0d069e
0d05fa  mov r12,#0x6
0d05fc  mov 0xe498,r12
0d0600  movb RL1,0x32a
0d0604  movb 0xcb6a,RL1
0d0608  movb 0xcb6b,0xff1c
0d060c  bset 0xfd6a.0x6
0d060e  mov r13,0xd0c0
0d0612  mov 0xe492,r13
0d0616  rets
0d0618  LAB_0d0618: mov r12,#0x3e
0d061c  mov r13,#0x1
0d061e  calls 0x0b6f98
0d0622  LAB_0d0622: bmov 0xfda4.0xe,0xfd9c.0x1
0d0626  LAB_0d0626: mov r12,#0x7
0d0628  mov 0xe498,r12
0d062c  rets
0d062e  caseD_7: bclr 0xfd6a.0x7
0d0630  bclr 0xfd6a.0x6
0d0632  bclr 0xfd6a.0x5
0d0634  calls 0x0baece
0d0638  mov r12,0xe48e
0d063c  movbz r13,0x401
0d0640  calls 0x0a42e6
0d0644  mov 0xe494,r4
0d0648  mov r12,0xe490
0d064c  movbz r13,0x401
0d0650  calls 0x0a4eb2
0d0654  mov 0xe496,r4
0d0658  mov r12,0xe48a
0d065c  mov r13,0xe494
0d0660  calls 0x0a4eb2
0d0664  mov r12,r4
0d0666  mov r13,0x7ee
0d066a  mov r14,#0xa
0d066c  calls 0x0a4b52
0d0670  shr r4,#0x1
0d0672  mov [-r0],r4
0d0674  mov r12,0xe496
0d0678  mov r13,0xe48c
0d067c  calls 0x0a4eb2
0d0680  mov r12,r4
0d0682  mov r13,0x7ee
0d0686  mov r14,#0xa
0d0688  calls 0x0a4b52
0d068c  shr r4,#0x1
0d068e  mov r12,[r0+]
0d0690  add r12,r4
0d0692  mov 0xd0c0,r12
0d0696  mov r13,#0x80
0d069a  or 0xe49e,r13
0d069e  default: rets
*/
