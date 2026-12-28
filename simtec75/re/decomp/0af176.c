// drv_brake_switch_plaus @ 0af176  (428 bytes)

/* Checks every 10 ms (task 0x31, ignition on, engine not stopped) that the brake-light switch and
   the brake test switch are believable. (a) cal 0x70465 = 1: after an earlier failure, a switch
   still on for 5 s above 90 km/h (cal 0x70436 x 2; timer restarts below cal 0x70438 x 2 = 10) is
   fault 8 symptom 1 or fault 9 symptom 2. (b) cal 0x70466 = 1: above 50 km/h (cal 0x7042E x 2) a
   braking of 2 s stronger than cal 0x708C0 = -115 (-2.5 m/s2, 0xD180) without the switch counts
   once; 2 of them (cal 0x70144, 0x70147) is symptom 4. Then compares the pair in 0af322. 0xFD2C.8 =
   either fault active: cruise control stops (0b3652) and the booster model freezes (0af5b4) */

void drv_brake_switch_plaus(void)

{
  if ((v_pwr_flags & 0x800) == 0) {
    return;
  }
  if ((v_eng_flags & 1) != 0) {
    return;
  }
  if ((v_pwr_flags & 0x4000) == 0) {
    return;
  }
  if ((c_brake_plaus_stuck_en != '\0') && ((DAT_00fda0 & 8) == 0)) {
    if (((v_flt_present_bits & 0x100) == 0) &&
       (((DAT_00fd2c & 0x200) == 0 && ((DAT_00fd2c & 0x1000) != 0)))) {
      if ((v_drv_flags & 0x100) == 0) {
        DAT_00fd2c = DAT_00fd2c & 0xefff;
      }
      else if (v_veh_speed_f < (ushort)c_brake_plaus_speed_low * 0x100) {
        DAT_00d102 = c_brake_recheck_tmr_light;
      }
      else if (((ushort)c_brake_plaus_speed * 0x100 < v_veh_speed_f) && (DAT_00d102 == 0)) {
        obd_fault_report(8,1);
        v_flt_present_bits = v_flt_present_bits & 0xfeff | ((v_flt_status_tmp & 2) >> 1) << 8;
        DAT_00fd2c = DAT_00fd2c | 0x200;
      }
      else if ((v_veh_speed_f <= (ushort)c_brake_plaus_speed * 0x100) && (DAT_00d102 != 0)) {
        DAT_00d102 = DAT_00d102 + -1;
      }
    }
    if ((((v_flt_present_bits & 0x200) == 0) && ((DAT_00fd2c & 0x400) == 0)) &&
       ((DAT_00fd2c & 0x800) != 0)) {
      if ((v_drv_flags & 0x200) == 0) {
        DAT_00fd2c = DAT_00fd2c & 0xf7ff;
      }
      else if (v_veh_speed_f < (ushort)c_brake_plaus_speed_low * 0x100) {
        DAT_00d104 = c_brake_recheck_tmr_test;
      }
      else if (((ushort)c_brake_plaus_speed * 0x100 < v_veh_speed_f) && (DAT_00d104 == 0)) {
        obd_fault_report(9,2);
        v_flt_present_bits = v_flt_present_bits & 0xfdff | ((v_flt_status_tmp & 2) >> 1) << 9;
        DAT_00fd2c = DAT_00fd2c | 0x400;
      }
      else if ((v_veh_speed_f <= (ushort)c_brake_plaus_speed * 0x100) && (DAT_00d104 != 0)) {
        DAT_00d104 = DAT_00d104 + -1;
      }
    }
  }
  if (((c_brake_plaus_decel_en == '\0') || ((DAT_00fda0 & 8) != 0)) ||
     (v_veh_speed_f <= (ushort)c_brake_decel_diag_vmin * 0x100)) goto LAB_0af308;
  if ((v_flt_present_bits & 0x100) == 0) {
    if (DAT_00c751 < c_brake_light_miss_cnt) {
      if (DAT_00d10a == 0) {
        DAT_00c751 = DAT_00c751 + 1;
      }
      else if ((v_veh_accel < c_brake_decel_diag_accel) && ((v_drv_flags & 0x100) == 0)) {
        DAT_00d10a = DAT_00d10a + -1;
        goto LAB_0af2c2;
      }
    }
    else {
      obd_fault_report(8,4);
      v_flt_present_bits = v_flt_present_bits & 0xfeff | ((v_flt_status_tmp & 2) >> 1) << 8;
      DAT_00c751 = 0;
    }
    DAT_00d10a = c_brake_decel_tmr_light;
  }
LAB_0af2c2:
  if ((v_flt_present_bits & 0x200) == 0) {
    if (DAT_00c752 < c_brake_test_miss_cnt) {
      if (DAT_00d10c == 0) {
        DAT_00c752 = DAT_00c752 + 1;
      }
      else if ((v_veh_accel < c_brake_decel_diag_accel) && ((v_drv_flags & 0x200) == 0)) {
        DAT_00d10c = DAT_00d10c + -1;
        goto LAB_0af308;
      }
    }
    else {
      obd_fault_report(9,4);
      v_flt_present_bits = v_flt_present_bits & 0xfdff | ((v_flt_status_tmp & 2) >> 1) << 9;
      DAT_00c752 = 0;
    }
    DAT_00d10c = c_brake_decel_tmr_test;
  }
LAB_0af308:
  drv_brake_switch_pair();
  if (((v_flt_present_bits & 0x100) == 0) && ((v_flt_present_bits & 0x200) == 0)) {
    PSW = PSW & 0xffbf;
  }
  else {
    PSW = PSW | 0x40;
  }
  DAT_00fd2c = DAT_00fd2c & 0xfeff | ((PSW & 0x40) >> 6) << 8;
  return;
}


/* ---- disassembly ----
0af176  jb 0xfd8a.0xb,0x0af17e
0af17a  jmpa cc_UC,0x0af320
0af17e  LAB_0af17e: jnb 0xfdbe.0x0,0x0af186
0af182  jmpa cc_UC,0x0af320
0af186  LAB_0af186: jb 0xfd8a.0xe,0x0af18e
0af18a  jmpa cc_UC,0x0af320
0af18e  LAB_0af18e: movb RL1,0x465
0af192  jmpa cc_EQ,0x0af262
0af196  jnb 0xfda0.0x3,0x0af19e
0af19a  jmpa cc_UC,0x0af262
0af19e  LAB_0af19e: jb 0xfd9e.0x8,0x0af200
0af1a2  jb 0xfd2c.0x9,0x0af200
0af1a6  jnb 0xfd2c.0xc,0x0af200
0af1aa  jb 0xfd40.0x8,0x0af1b2
0af1ae  bclr 0xfd2c.0xc
0af1b0  jmpr cc_UC,0x0af200
0af1b2  LAB_0af1b2: movbz r12,0x438
0af1b6  shl r12,#0x8
0af1b8  cmp r12,0xd1ac
0af1bc  jmpr cc_ULE,0x0af1c8
0af1be  mov r12,0x702
0af1c2  mov 0xd102,r12
0af1c6  jmpr cc_UC,0x0af200
0af1c8  LAB_0af1c8: movbz r12,0x436
0af1cc  shl r12,#0x8
0af1ce  cmp r12,0xd1ac
0af1d2  jmpr cc_NC,0x0af1ea
0af1d4  mov r12,0xd102
0af1d8  jmpr cc_NE,0x0af1ea
0af1da  mov r12,#0x8
0af1dc  mov r13,#0x1
0af1de  calls 0x0b6f98
0af1e2  bmov 0xfd9e.0x8,0xfd9c.0x1
0af1e6  bset 0xfd2c.0x9
0af1e8  jmpr cc_UC,0x0af200
0af1ea  LAB_0af1ea: movbz r12,0x436
0af1ee  shl r12,#0x8
0af1f0  cmp r12,0xd1ac
0af1f4  jmpr cc_C,0x0af200
0af1f6  mov r12,0xd102
0af1fa  jmpr cc_EQ,0x0af200
0af1fc  add 0xd102,0xff1e
0af200  LAB_0af200: jb 0xfd9e.0x9,0x0af262
0af204  jb 0xfd2c.0xa,0x0af262
0af208  jnb 0xfd2c.0xb,0x0af262
0af20c  jb 0xfd40.0x9,0x0af214
0af210  bclr 0xfd2c.0xb
0af212  jmpr cc_UC,0x0af262
0af214  LAB_0af214: movbz r12,0x438
0af218  shl r12,#0x8
0af21a  cmp r12,0xd1ac
0af21e  jmpr cc_ULE,0x0af22a
0af220  mov r12,0x708
0af224  mov 0xd104,r12
0af228  jmpr cc_UC,0x0af262
0af22a  LAB_0af22a: movbz r12,0x436
0af22e  shl r12,#0x8
0af230  cmp r12,0xd1ac
0af234  jmpr cc_NC,0x0af24c
0af236  mov r12,0xd104
0af23a  jmpr cc_NE,0x0af24c
0af23c  mov r12,#0x9
0af23e  mov r13,#0x2
0af240  calls 0x0b6f98
0af244  bmov 0xfd9e.0x9,0xfd9c.0x1
0af248  bset 0xfd2c.0xa
0af24a  jmpr cc_UC,0x0af262
0af24c  LAB_0af24c: movbz r12,0x436
0af250  shl r12,#0x8
0af252  cmp r12,0xd1ac
0af256  jmpr cc_C,0x0af262
0af258  mov r12,0xd104
0af25c  jmpr cc_EQ,0x0af262
0af25e  add 0xd104,0xff1e
0af262  LAB_0af262: movb RL1,0x466
0af266  jmpa cc_EQ,0x0af308
0af26a  jb 0xfda0.0x3,0x0af308
0af26e  movbz r12,0x42e
0af272  shl r12,#0x8
0af274  cmp r12,0xd1ac
0af278  jmpa cc_NC,0x0af308
0af27c  jb 0xfd9e.0x8,0x0af2c2
0af280  movb RL2,0xc751
0af284  cmpb RL2,0x144
0af288  jmpr cc_NC,0x0af2aa
0af28a  mov r12,0xd10a
0af28e  jmpr cc_NE,0x0af296
0af290  subb 0xc751,0xff1e
0af294  jmpr cc_UC,0x0af2ba
0af296  LAB_0af296: mov r12,0xd180
0af29a  cmp r12,0x8c0
0af29e  jmpr cc_SGE,0x0af2ba
0af2a0  jb 0xfd40.0x8,0x0af2ba
0af2a4  add 0xd10a,0xff1e
0af2a8  jmpr cc_UC,0x0af2c2
0af2aa  LAB_0af2aa: mov r12,#0x8
0af2ac  mov r13,#0x4
0af2ae  calls 0x0b6f98
0af2b2  bmov 0xfd9e.0x8,0xfd9c.0x1
0af2b6  movb 0xc751,0xff1c
0af2ba  LAB_0af2ba: mov r12,0x704
0af2be  mov 0xd10a,r12
0af2c2  LAB_0af2c2: jb 0xfd9e.0x9,0x0af308
0af2c6  movb RL1,0xc752
0af2ca  cmpb RL1,0x147
0af2ce  jmpr cc_NC,0x0af2f0
0af2d0  mov r12,0xd10c
0af2d4  jmpr cc_NE,0x0af2dc
0af2d6  subb 0xc752,0xff1e
0af2da  jmpr cc_UC,0x0af300
0af2dc  LAB_0af2dc: mov r12,0xd180
0af2e0  cmp r12,0x8c0
0af2e4  jmpr cc_SGE,0x0af300
0af2e6  jb 0xfd40.0x9,0x0af300
0af2ea  add 0xd10c,0xff1e
0af2ee  jmpr cc_UC,0x0af308
0af2f0  LAB_0af2f0: mov r12,#0x9
0af2f2  mov r13,#0x4
0af2f4  calls 0x0b6f98
0af2f8  bmov 0xfd9e.0x9,0xfd9c.0x1
0af2fc  movb 0xc752,0xff1c
0af300  LAB_0af300: mov r12,0x70a
0af304  mov 0xd10c,r12
0af308  LAB_0af308: calls 0x0af322
0af30c  jb 0xfd9e.0x8,0x0af316
0af310  jb 0xfd9e.0x9,0x0af316
0af314  jmpr cc_UC,0x0af31a
0af316  LAB_0af316: bset 0xff10.0x6
0af318  jmpr cc_UC,0x0af31c
0af31a  LAB_0af31a: bclr 0xff10.0x6
0af31c  LAB_0af31c: bmov 0xfd2c.0x8,0xff10.0x6
0af320  LAB_0af320: rets
*/
