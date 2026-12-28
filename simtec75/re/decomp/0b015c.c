// can_tx_status_update @ 0b015c  (1108 bytes)

/* Task 0x5F every 10 ms (queued at 096dc2): builds three HS-CAN messages. 0x300 (0xC761 to 0xC768):
   byte 0 brake switches, limp mode; byte 1 warning lamp, oil level and oil change; byte 2 oil life
   left; byte 3 idle (bit 6), fuel cut (bit 2); byte 4 clutch (bit 6), cruise; bytes 5-6 fuel used;
   byte 7 throttle/pedal fault, ESP or gearbox message bad, starter. Our recordings hold 281,866
   frames of it, and brake, idle, cut and clutch agree with the diagnosis values (note 26). 0x510
   (0xC769 to 0xC76C): A/C compressor state 0xC740, coolant and intake air temperature as in OBD,
   A/C pressure. 0x301 (0xC771 to 0xC778): the constant 0x70166, the oil life value 0xE418, state of
   cam, air sensors and limp mode, one fan flag. A changed status sets 0xFD2E.1/.2/.3 and shortens
   the wait for the next frame (0xC75B/0xC75E/0xC75F). Rpm limit for the idle bit: 0x70287 (13 = 416
   rpm) (0b015c) */

void can_tx_status_update(void)

{
  byte bVar1;
  ushort uVar2;
  undefined2 local_4;
  
  if (((((DAT_00fda4 & 0x8000) == 0) && ((v_mon_faults_a & 0x800) == 0)) &&
      ((v_tps_start_flags & 0x100) == 0)) && ((v_ped_start_cat_flags & 2) == 0)) {
    PSW = PSW & 0xffbf;
  }
  else {
    PSW = PSW | 0x40;
  }
  uVar2 = PSW & 0x40;
  if (((((v_flt_present_bits & 0x10) == 0) && ((v_air_sens_flags & 0x400) == 0)) &&
      ((v_tps_start_flags & 0x100) == 0)) || (((v_eng_flags & 1) != 0 || ((v_eng_flags & 2) != 0))))
  {
    PSW = PSW | 0x40;
  }
  else {
    PSW = PSW & 0xffbf;
  }
  DAT_00fd2e = DAT_00fd2e & 0xffaf | (uVar2 >> 6) << 4 | PSW & 0x40;
  DAT_00fdb2._0_1_ = 0;
  if ((v_can_flags & 0x2000) != 0) {
    DAT_00fdb2._0_1_ =
         (byte)(((v_flt_present_bits & 0x100) >> 8) << 7) |
         (byte)(((v_flt_present_bits & 0x200) >> 9) << 6);
  }
  if (((v_drv_flags & 0x100) == 0) || ((v_pwr_flags & 0x8000) != 0)) {
    PSW = PSW & 0xffbf;
  }
  else {
    PSW = PSW | 0x40;
  }
  uVar2 = PSW & 0x40;
  if (((v_drv_flags & 0x200) == 0) || ((v_pwr_flags & 0x8000) != 0)) {
    PSW = PSW & 0xffbf;
  }
  else {
    PSW = PSW | 0x40;
  }
  DAT_00fdb2._0_1_ = (byte)DAT_00fdb2 | (byte)((uVar2 >> 6) << 5) | (byte)(((PSW & 0x40) >> 6) << 4)
  ;
  if (v_thr_limp_level != '\0') {
    DAT_00fdb2._0_1_ = (byte)DAT_00fdb2 | 8;
  }
  DAT_00fdb2._0_1_ =
       (byte)DAT_00fdb2 | (byte)(((DAT_00fda0 & 0x100) >> 8) << 1) |
       (byte)((v_misf_ols_ped_flags & 0x10) >> 4);
  if ((byte)DAT_00fdb2 != DAT_00c761) {
    DAT_00fd2e = DAT_00fd2e | 2;
  }
  DAT_00c761 = (byte)DAT_00fdb2;
  DAT_00fdb2 = 0;
  local_4 = 0;
  if (v_flt_count != 0) {
    do {
      bVar1 = obd_fault_symptom_flags((&v_flt_tab)[local_4 << 5]);
      if ((((bVar1 & 1) != 0) && ((bVar1 & 8) != 0)) &&
         (*(char *)((uint3)(local_4 << 5) + 0xd200) != '\0')) {
        DAT_00fdb2 = DAT_00fdb2 | 0x80;
        break;
      }
      local_4 = local_4 + 1;
    } while (local_4 < v_flt_count);
  }
  if ((DAT_00fd78 & 0x8000) == 0) {
    if ((v_eng_flags2 & 1) != 0) {
      DAT_00fdb2._0_1_ = (byte)DAT_00fdb2 | 0x20;
    }
  }
  else {
    DAT_00fdb2._0_1_ = (byte)DAT_00fdb2 | 0x40;
  }
  DAT_00fdb2._0_1_ =
       (byte)DAT_00fdb2 & 0xf0 | (byte)(((v_lam_oil_flags & 0x1000) >> 0xc) << 3) |
       (byte)(((v_start_gear_flags & 0x10) >> 4) << 2) |
       (byte)(((v_misf_ols_ped_flags & 0x80) >> 7) << 1) | (byte)(v_misf_ols_ped_flags >> 8) & 1;
  if ((byte)DAT_00fdb2 != DAT_00c762) {
    DAT_00fd2e = DAT_00fd2e | 2;
  }
  DAT_00c762 = (byte)DAT_00fdb2;
  DAT_00c763 = v_ols_life_pct;
  DAT_00fdb2._0_1_ = 0;
  if (c_can_tx_rpm_thr <= v_rpm32) {
    if (((v_eng_flags & 4) == 0) || ((v_cru_flags & 0x4000) != 0)) {
      DAT_00fdb2._0_1_ = 0x80;
    }
    else {
      DAT_00fdb2._0_1_ = 0x40;
    }
  }
  DAT_00fdb2._0_1_ =
       (byte)DAT_00fdb2 | (byte)((v_start_gear_flags & 1) << 5) |
       (byte)(((v_app_flags & 0x400) >> 10) << 4) | (byte)(((v_eng_flags & 0x20) >> 5) << 2) |
       (byte)((v_misf_ols_ped_flags >> 0xf) << 1);
  if ((byte)DAT_00fdb2 != DAT_00c764) {
    DAT_00fd2e = DAT_00fd2e | 2;
  }
  DAT_00c764 = (byte)DAT_00fdb2;
  DAT_00fdb2 = 0;
  if ((v_cru_state == '\x01') &&
     (uVar2 = lib_absdiff_u16(v_veh_speed_f,v_cru_vtarget), uVar2 < 0x100)) {
    DAT_00fd2e = DAT_00fd2e | 0x20;
  }
  else {
    DAT_00fd2e = DAT_00fd2e & 0xffdf;
  }
  DAT_00fdb2._0_1_ =
       (byte)DAT_00fdb2 & 0x3c | (byte)(((PSW & 4) >> 2) << 7) |
       (byte)(((v_start_gear_flags & 0x20) >> 5) << 6) | (byte)(((DAT_00fd2e & 0x20) >> 5) << 1) |
       (byte)(DAT_00fd46 >> 8) & 1;
  if ((DAT_00fd74 & 0x100) != 0) {
    DAT_00fdb2._0_1_ = (byte)DAT_00fdb2 | v_cru_status << 2;
  }
  if ((byte)DAT_00fdb2 != DAT_00c765) {
    DAT_00fd2e = DAT_00fd2e | 2;
  }
  DAT_00c765 = (byte)DAT_00fdb2;
  local_4._1_1_ = (undefined1)((ushort)DAT_00d1dc >> 8);
  DAT_00c766 = local_4._1_1_;
  local_4._0_1_ = (undefined1)DAT_00d1dc;
  DAT_00c767 = (undefined1)local_4;
  DAT_00fdb2._0_1_ = (byte)(((DAT_00fd2e & 0x10) >> 4) << 7);
  if ((v_can_flags & 0x2000) != 0) {
    if (v_esp_msg_error != '\0') {
      DAT_00fdb2._0_1_ = (byte)DAT_00fdb2 | 0x40;
    }
    if (DAT_00c77e != '\0') {
      DAT_00fdb2._0_1_ = (byte)DAT_00fdb2 | 0x20;
    }
  }
  if ((DAT_00fd46 & 0x400) == 0) {
    if ((v_misf_map_flags & 0x200) == 0) {
      if ((DAT_00fd7a & 1) == 0) {
        if ((v_flt_active_50 & 2) != 0) {
          uVar2 = DAT_00fd30 & 0x40;
          goto joined_r0x0b034e;
        }
        goto LAB_0b0368;
      }
    }
    else {
      DAT_00fdb2._0_1_ = (byte)DAT_00fdb2 | 2;
    }
  }
  else {
    uVar2 = DAT_00fd46 & 0x800;
joined_r0x0b034e:
    if (uVar2 == 0) {
LAB_0b0368:
      DAT_00fdb2._0_1_ = (byte)DAT_00fdb2 | 1;
    }
  }
  if ((byte)DAT_00fdb2 != DAT_00c768) {
    DAT_00fd2e = DAT_00fd2e | 2;
  }
  DAT_00c768 = (byte)DAT_00fdb2;
  if ((DAT_00fd2e & 2) != 0) {
    DAT_00fd2e = DAT_00fd2e & 0xfffd;
    DAT_00d152 = DAT_00d152 | 0x100;
    if (1 < DAT_00c75b) {
      DAT_00c75b = 1;
    }
  }
  DAT_00fdb2 = (v_ac_flags & 1) << 7;
  if (DAT_00c740 == '\x01') {
    DAT_00fdb2 = DAT_00fdb2 | 0x20;
  }
  else {
    if (DAT_00c740 != '\x02') {
      if (DAT_00c740 != '\x03') goto LAB_0b03cc;
      DAT_00fdb2 = DAT_00fdb2 | 0x20;
    }
    DAT_00fdb2 = DAT_00fdb2 | 0x40;
  }
LAB_0b03cc:
  if ((v_can_flags & 0x2000) != 0) {
    DAT_00fdb2 = DAT_00fdb2 | DAT_00fda0 & 0x10;
  }
  if ((DAT_00fd74 & 0x1000) == 0) {
    uVar2 = v_ac_flags & 1 ^ 1;
    PSW = PSW & 0xffbf | uVar2 << 6;
    DAT_00fdb2 = DAT_00fdb2 | uVar2 << 2;
  }
  if ((v_can_flags & 0x2000) != 0) {
    DAT_00fdb2 = DAT_00fdb2 | ((v_flt_present_bits & 0x80) >> 7) << 1 |
                 (v_flt_present_bits & 0x40) >> 6;
  }
  if (((DAT_00c769 ^ DAT_00fdb2) & 0xf0) != 0) {
    DAT_00fd2e = DAT_00fd2e | 4;
  }
  DAT_00c769 = (byte)DAT_00fdb2;
  diag_pid_read(5,0xc76a,1,0);
  diag_pid_read(0xf,0xc76b,1,0);
  bVar1 = lib_mul_u8_shr7_sat(v_ac_pressure,0xb6);
  DAT_00fdb2 = (ushort)bVar1;
  if ((((DAT_00c77c != '\0') && (bVar1 == 0)) || ((DAT_00c77c != -1 && (bVar1 == 0xff)))) ||
     (bVar1 = lib_absdiff_u8(DAT_00fdb2,DAT_00c77c), 0x14 < bVar1)) {
    DAT_00fd2e = DAT_00fd2e | 4;
  }
  DAT_00c76c = (byte)DAT_00fdb2;
  if ((DAT_00fd2e & 4) != 0) {
    DAT_00fd2e = DAT_00fd2e & 0xfffb;
    DAT_00d152 = DAT_00d152 | 0x100;
    if (9 < DAT_00c75e) {
      DAT_00c75e = 9;
    }
  }
  DAT_00c771 = 0;
  DAT_00c772 = 0;
  v_can_tx_byte_c773 = c_can_tx_byte_c773;
  DAT_00c774 = DAT_00e418._1_1_;
  DAT_00c775 = (undefined1)DAT_00e418;
  if ((v_crk_flags2 & 4) == 0) {
    bVar1 = 0x40;
  }
  else {
    bVar1 = 0x80;
  }
  if (((v_air_sens_flags & 4) == 0) && ((v_air_sens_flags & 8) == 0)) {
    DAT_00fdb2._0_1_ = bVar1 | 0x20;
  }
  else {
    DAT_00fdb2._0_1_ = bVar1 | 0x10;
  }
  if (v_thr_limp_level == '\0') {
    DAT_00fdb2._0_1_ = (byte)DAT_00fdb2 | 1;
  }
  else if (v_thr_limp_level == '\x03') {
    DAT_00fdb2._0_1_ = (byte)DAT_00fdb2 | 2;
  }
  else if ((v_thr_limp_level == '\x04') || (v_thr_limp_level == '\x10')) {
    DAT_00fdb2._0_1_ = (byte)DAT_00fdb2 | 4;
  }
  else if (v_thr_limp_level == '\b') {
    DAT_00fdb2._0_1_ = (byte)DAT_00fdb2 | 5;
  }
  else if (v_thr_limp_level == ' ') {
    DAT_00fdb2._0_1_ = (byte)DAT_00fdb2 | 7;
  }
  else if (((v_air_sens_flags & 4) == 0) && ((v_air_sens_flags & 8) == 0)) {
    DAT_00fdb2._0_1_ = (byte)DAT_00fdb2 | 3;
  }
  if ((byte)DAT_00fdb2 != DAT_00c776) {
    DAT_00fd2e = DAT_00fd2e | 8;
  }
  DAT_00c776 = (byte)DAT_00fdb2;
  if ((((v_cyl_cut_flags & 0x1000) == 0) || ((DAT_00fd2a & 0x40) == 0)) ||
     ((v_obd_mon_inhibit & 0x4000) == 0)) {
    PSW = PSW & 0xffbf;
  }
  else {
    PSW = PSW | 0x40;
  }
  uVar2 = (PSW & 0x40) >> 6;
  DAT_00fd2e = DAT_00fd2e & 0xfffe | uVar2;
  if (v_thr_limp_level == '\0') {
    if ((v_tps_start_flags & 0x8000) == 0) {
      DAT_00c77b = 0;
    }
    else {
      DAT_00c77b = 1;
    }
  }
  else {
    DAT_00c77b = 3;
  }
  DAT_00fdb2 = uVar2 | 2 | (ushort)DAT_00c77b << 6;
  uVar2 = DAT_00fdb2;
  if ((byte)DAT_00fdb2 != DAT_00c777) {
    DAT_00fd2e = DAT_00fd2e | 8;
  }
  DAT_00c777 = (byte)DAT_00fdb2;
  DAT_00c778 = 0;
  if ((DAT_00fd2e & 8) != 0) {
    DAT_00fd2e = DAT_00fd2e & 0xfff7;
    DAT_00d152 = DAT_00d152 | 0x100;
    if (1 < DAT_00c75f) {
      DAT_00c75f = 1;
    }
  }
  DAT_00fdb2 = uVar2;
  return;
}


/* ---- disassembly ----
0b015c  mov [-r0],r6
0b015e  sub r0,#0x2
0b0160  jb 0xfda4.0xf,0x0b0172
0b0164  jb 0xfd20.0xb,0x0b0172
0b0168  jb 0xfd6a.0x8,0x0b0172
0b016c  jb 0xfd66.0x1,0x0b0172
0b0170  jmpr cc_UC,0x0b0176
0b0172  LAB_0b0172: bset 0xff10.0x6
0b0174  jmpr cc_UC,0x0b0178
0b0176  LAB_0b0176: bclr 0xff10.0x6
0b0178  LAB_0b0178: bmov 0xfd2e.0x4,0xff10.0x6
0b017c  jnb 0xfd9e.0x4,0x0b0182
0b0180  jmpr cc_UC,0x0b018c
0b0182  LAB_0b0182: jb 0xfd56.0xa,0x0b018c
0b0186  jb 0xfd6a.0x8,0x0b018c
0b018a  jmpr cc_UC,0x0b0196
0b018c  LAB_0b018c: jb 0xfdbe.0x0,0x0b0196
0b0190  jb 0xfdbe.0x1,0x0b0196
0b0194  jmpr cc_UC,0x0b019a
0b0196  LAB_0b0196: bset 0xff10.0x6
0b0198  jmpr cc_UC,0x0b019c
0b019a  LAB_0b019a: bclr 0xff10.0x6
0b019c  LAB_0b019c: bmov 0xfd2e.0x6,0xff10.0x6
0b01a0  mov 0xfdb2,0xff1c
0b01a4  jnb 0xfd36.0xd,0x0b01b0
0b01a8  bmov 0xfdb2.0x7,0xfd9e.0x8
0b01ac  bmov 0xfdb2.0x6,0xfd9e.0x9
0b01b0  LAB_0b01b0: jnb 0xfd40.0x8,0x0b01be
0b01b4  jnb 0xfd8a.0xf,0x0b01ba
0b01b8  jmpr cc_UC,0x0b01be
0b01ba  LAB_0b01ba: bset 0xff10.0x6
0b01bc  jmpr cc_UC,0x0b01c0
0b01be  LAB_0b01be: bclr 0xff10.0x6
0b01c0  LAB_0b01c0: bmov 0xfdb2.0x5,0xff10.0x6
0b01c4  jnb 0xfd40.0x9,0x0b01d2
0b01c8  jnb 0xfd8a.0xf,0x0b01ce
0b01cc  jmpr cc_UC,0x0b01d2
0b01ce  LAB_0b01ce: bset 0xff10.0x6
0b01d0  jmpr cc_UC,0x0b01d4
0b01d2  LAB_0b01d2: bclr 0xff10.0x6
0b01d4  LAB_0b01d4: bmov 0xfdb2.0x4,0xff10.0x6
0b01d8  movb RL6,0xc804
0b01dc  jmpr cc_EQ,0x0b01e0
0b01de  bset 0xfdb2.0x3
0b01e0  LAB_0b01e0: bmov 0xfdb2.0x1,0xfda0.0x8
0b01e4  bmov 0xfdb2.0x0,0xfd64.0x4
0b01e8  movb RL6,0xfdb2
0b01ec  cmpb RL6,0xc761
0b01f0  jmpr cc_EQ,0x0b01f4
0b01f2  bset 0xfd2e.0x1
0b01f4  LAB_0b01f4: movb RL6,0xfdb2
0b01f8  movb 0xc761,RL6
0b01fc  mov 0xfdb2,0xff1c
0b0200  mov r12,#0x0
0b0202  mov [r0],r12
0b0204  movbz r13,0xc81a
0b0208  cmp r13,#0x0
0b020a  jmpr cc_ULE,0x0b0240
0b020c  LAB_0b020c: mov r12,[r0]
0b020e  shl r12,#0x5
0b0210  movb RL1,[r12+#0xd1fa]
0b0214  movbz r12,RL1
0b0216  calls 0x0b74aa
0b021a  movb RL6,RL4
0b021c  jnb r6.0x0,0x0b0232
0b0220  jnb r6.0x3,0x0b0232
0b0224  mov r6,[r0]
0b0226  shl r6,#0x5
0b0228  movb RL1,[r6+#0xd200]
0b022c  jmpr cc_EQ,0x0b0232
0b022e  bset 0xfdb2.0x7
0b0230  jmpr cc_UC,0x0b0240
0b0232  LAB_0b0232: mov r6,[r0]
0b0234  add r6,#0x1
0b0236  mov [r0],r6
0b0238  movbz r12,0xc81a
0b023c  cmp r6,r12
0b023e  jmpr cc_C,0x0b020c
0b0240  LAB_0b0240: jnb 0xfd78.0xf,0x0b0248
0b0244  bset 0xfdb2.0x6
0b0246  jmpr cc_UC,0x0b024e
0b0248  LAB_0b0248: jnb 0xfdc2.0x0,0x0b024e
0b024c  bset 0xfdb2.0x5
0b024e  LAB_0b024e: bmov 0xfdb2.0x3,0xfd52.0xc
0b0252  bmov 0xfdb2.0x2,0xfdc4.0x4
0b0256  bmov 0xfdb2.0x1,0xfd64.0x7
0b025a  bmov 0xfdb2.0x0,0xfd64.0x8
0b025e  movb RL6,0xfdb2
0b0262  cmpb RL6,0xc762
0b0266  jmpr cc_EQ,0x0b026a
0b0268  bset 0xfd2e.0x1
0b026a  LAB_0b026a: movb RL6,0xfdb2
0b026e  movb 0xc762,RL6
0b0272  movb RL1,0xcb21
0b0276  movb 0xc763,RL1
0b027a  mov 0xfdb2,0xff1c
0b027e  movb RL2,0xcada
0b0282  cmpb RL2,0x287
0b0286  jmpr cc_C,0x0b0296
0b0288  jnb 0xfdbe.0x2,0x0b0294
0b028c  jb 0xfd3c.0xe,0x0b0294
0b0290  bset 0xfdb2.0x6
0b0292  jmpr cc_UC,0x0b0296
0b0294  LAB_0b0294: bset 0xfdb2.0x7
0b0296  LAB_0b0296: bmov 0xfdb2.0x5,0xfdc4.0x0
0b029a  bmov 0xfdb2.0x4,0xfdc6.0xa
0b029e  bmov 0xfdb2.0x2,0xfdbe.0x5
0b02a2  bmov 0xfdb2.0x1,0xfd64.0xf
0b02a6  movb RL6,0xfdb2
0b02aa  cmpb RL6,0xc764
0b02ae  jmpr cc_EQ,0x0b02b2
0b02b0  bset 0xfd2e.0x1
0b02b2  LAB_0b02b2: movb RL6,0xfdb2
0b02b6  movb 0xc764,RL6
0b02ba  mov 0xfdb2,0xff1c
0b02be  movb RL1,0xc7d8
0b02c2  cmpb RL1,#0x1
0b02c4  jmpr cc_NE,0x0b02dc
0b02c6  mov r12,0xd1ac
0b02ca  mov r13,0xd19c
0b02ce  calls 0x0a4ea8
0b02d2  cmp r4,#0x100
0b02d6  jmpr cc_NC,0x0b02dc
0b02d8  bset 0xfd2e.0x5
0b02da  jmpr cc_UC,0x0b02de
0b02dc  LAB_0b02dc: bclr 0xfd2e.0x5
0b02de  LAB_0b02de: bcmp 0xfd3c.0xe,0xfd3c.0xa
0b02e2  bmov 0xfdb2.0x7,0xff10.0x2
0b02e6  bmov 0xfdb2.0x6,0xfdc4.0x5
0b02ea  bmov 0xfdb2.0x1,0xfd2e.0x5
0b02ee  bmov 0xfdb2.0x0,0xfd46.0x8
0b02f2  jnb 0xfd74.0x8,0x0b0300
0b02f6  movbz r6,0xcb7f
0b02fa  shl r6,#0x2
0b02fc  or 0xfdb2,r6
0b0300  LAB_0b0300: movb RL6,0xfdb2
0b0304  cmpb RL6,0xc765
0b0308  jmpr cc_EQ,0x0b030c
0b030a  bset 0xfd2e.0x1
0b030c  LAB_0b030c: movb RL6,0xfdb2
0b0310  movb 0xc765,RL6
0b0314  mov r12,0xd1da
0b0318  mov r12,0xd1dc
0b031c  mov r13,0xff1c
0b0320  mov [r0],r12
0b0322  movb RL1,[r0+#0x1]
0b0326  movb 0xc766,RL1
0b032a  movb 0xc767,[r0]
0b032e  mov 0xfdb2,0xff1c
0b0332  bmov 0xfdb2.0x7,0xfd2e.0x4
0b0336  jnb 0xfd36.0xd,0x0b034a
0b033a  movb RL2,0xc7af
0b033e  jmpr cc_EQ,0x0b0342
0b0340  bset 0xfdb2.0x6
0b0342  LAB_0b0342: movb RL6,0xc77e
0b0346  jmpr cc_EQ,0x0b034a
0b0348  bset 0xfdb2.0x5
0b034a  LAB_0b034a: jnb 0xfd46.0xa,0x0b0354
0b034e  jb 0xfd46.0xb,0x0b036a
0b0352  jmpr cc_UC,0x0b0368
0b0354  LAB_0b0354: jnb 0xfd58.0x9,0x0b035c
0b0358  bset 0xfdb2.0x1
0b035a  jmpr cc_UC,0x0b036a
0b035c  LAB_0b035c: jb 0xfd7a.0x0,0x0b036a
0b0360  jnb 0xfda8.0x1,0x0b0368
0b0364  jb 0xfd30.0x6,0x0b036a
0b0368  LAB_0b0368: bset 0xfdb2.0x0
0b036a  LAB_0b036a: movb RL6,0xfdb2
0b036e  cmpb RL6,0xc768
0b0372  jmpr cc_EQ,0x0b0376
0b0374  bset 0xfd2e.0x1
0b0376  LAB_0b0376: movb RL6,0xfdb2
0b037a  movb 0xc768,RL6
0b037e  jnb 0xfd2e.0x1,0x0b039a
0b0382  bclr 0xfd2e.0x1
0b0384  mov r12,#0x100
0b0388  or 0xd152,r12
0b038c  movb RL1,0xc75b
0b0390  cmpb RL1,#0x1
0b0392  jmpr cc_ULE,0x0b039a
0b0394  movb RL2,#0x1
0b0396  movb 0xc75b,RL2
0b039a  LAB_0b039a: mov 0xfdb2,0xff1c
0b039e  bmov 0xfdb2.0x7,0xfd9a.0x0
0b03a2  movb RL6,0xc740
0b03a6  cmpb RL6,#0x1
0b03a8  jmpr cc_NE,0x0b03ae
0b03aa  bset 0xfdb2.0x5
0b03ac  jmpr cc_UC,0x0b03ca
0b03ae  LAB_0b03ae: movb RL6,0xc740
0b03b2  cmpb RL6,#0x2
0b03b4  jmpr cc_NE,0x0b03ba
0b03b6  bclr 0xfdb2.0x5
0b03b8  jmpr cc_UC,0x0b03c4
0b03ba  LAB_0b03ba: movb RL6,0xc740
0b03be  cmpb RL6,#0x3
0b03c0  jmpr cc_NE,0x0b03c8
0b03c2  bset 0xfdb2.0x5
0b03c4  LAB_0b03c4: bset 0xfdb2.0x6
0b03c6  jmpr cc_UC,0x0b03cc
0b03c8  LAB_0b03c8: bclr 0xfdb2.0x5
0b03ca  LAB_0b03ca: bclr 0xfdb2.0x6
0b03cc  LAB_0b03cc: jnb 0xfd36.0xd,0x0b03d4
0b03d0  caseD_8d: bmov 0xfdb2.0x4,0xfda0.0x4
0b03d4  LAB_0b03d4: jb 0xfd74.0xc,0x0b03e0
0b03d8  bmovn 0xff10.0x6,0xfd9a.0x0
0b03dc  bmov 0xfdb2.0x2,0xff10.0x6
0b03e0  LAB_0b03e0: jnb 0xfd36.0xd,0x0b03ec
0b03e4  bmov 0xfdb2.0x1,0xfd9e.0x7
0b03e8  bmov 0xfdb2.0x0,0xfd9e.0x6
0b03ec  LAB_0b03ec: movbz r6,0xc769
0b03f0  xor r6,0xfdb2
0b03f4  and r6,#0xf0
0b03f8  jmpr cc_EQ,0x0b03fc
0b03fa  bset 0xfd2e.0x2
0b03fc  LAB_0b03fc: movb RL6,0xfdb2
0b0400  movb 0xc769,RL6
0b0404  mov r12,#0x5
0b0406  mov r13,#0xc76a
0b040a  mov r14,#0x1
0b040c  mov r15,#0x0
0b040e  calls 0x0cc570
0b0412  mov r12,#0xf
0b0414  mov r13,#0xc76b
0b0418  mov r14,#0x1
0b041a  mov r15,#0x0
0b041c  calls 0x0cc570
0b0420  movbz r12,0xc74d
0b0424  mov r13,#0xb6
0b0428  calls 0x0a4ae0
0b042c  movbz r6,RL4
0b042e  mov 0xfdb2,r6
0b0432  movb RL6,0xc77c
0b0436  jmpr cc_EQ,0x0b043e
0b0438  movb RL1,0xfdb2
0b043c  jmpr cc_EQ,0x0b0464
0b043e  LAB_0b043e: movb RL6,0xc77c
0b0442  cmpb RL6,#0xff
0b0446  jmpr cc_EQ,0x0b0452
0b0448  movb RL1,0xfdb2
0b044c  cmpb RL1,#0xff
0b0450  jmpr cc_EQ,0x0b0464
0b0452  LAB_0b0452: mov r12,0xfdb2
0b0456  movbz r13,0xc77c
0b045a  calls 0x0a4e82
0b045e  cmpb RL4,#0x15
0b0462  jmpr cc_C,0x0b0466
0b0464  LAB_0b0464: bset 0xfd2e.0x2
0b0466  LAB_0b0466: movb RL6,0xfdb2
0b046a  movb 0xc76c,RL6
0b046e  jnb 0xfd2e.0x2,0x0b048c
0b0472  bclr 0xfd2e.0x2
0b0474  mov r12,#0x100
0b0478  or 0xd152,r12
0b047c  movb RL1,0xc75e
0b0480  cmpb RL1,#0x9
0b0484  jmpr cc_ULE,0x0b048c
0b0486  movb RL2,#0x9
0b0488  movb 0xc75e,RL2
0b048c  LAB_0b048c: movb 0xc771,0xff1c
0b0490  movb 0xc772,0xff1c
0b0494  movb RL6,0x166
0b0498  movb 0xc773,RL6
0b049c  movb RL1,0xe419
0b04a0  movb 0xc774,RL1
0b04a4  movb RL2,0xe418
0b04a8  movb 0xc775,RL2
0b04ac  mov 0xfdb2,0xff1c
0b04b0  jnb 0xfd8e.0x2,0x0b04b8
0b04b4  bset 0xfdb2.0x7
0b04b6  caseD_5a: jmpr cc_UC,0x0b04ba
0b04b8  LAB_0b04b8: bset 0xfdb2.0x6
0b04ba  LAB_0b04ba: jb 0xfd56.0x2,0x0b04c6
0b04be  jb 0xfd56.0x3,0x0b04c6
0b04c2  bset 0xfdb2.0x5
0b04c4  jmpr cc_UC,0x0b04c8
0b04c6  caseD_64: bset 0xfdb2.0x4
0b04c8  LAB_0b04c8: movb RL6,0xc804
0b04cc  jmpr cc_EQ,0x0b04ea
0b04ce  cmpb RL6,#0x3
0b04d0  jmpr cc_EQ,0x0b04ee
0b04d2  cmpb RL6,#0x4
0b04d4  jmpr cc_EQ,0x0b04f2
0b04d6  cmpb RL6,#0x10
0b04da  jmpr cc_EQ,0x0b04f2
0b04dc  cmpb RL6,#0x8
0b04e0  jmpr cc_EQ,0x0b04f6
0b04e2  cmpb RL6,#0x20
0b04e6  jmpr cc_EQ,0x0b04fe
0b04e8  jmpr cc_UC,0x0b0506
0b04ea  LAB_0b04ea: bset 0xfdb2.0x0
0b04ec  jmpr cc_UC,0x0b0514
0b04ee  caseD_52: bset 0xfdb2.0x1
0b04f0  jmpr cc_UC,0x0b0514
0b04f2  LAB_0b04f2: bset 0xfdb2.0x2
0b04f4  jmpr cc_UC,0x0b0514
0b04f6  LAB_0b04f6: mov r6,#0x5
0b04f8  or 0xfdb2,r6
0b04fc  jmpr cc_UC,0x0b0514
0b04fe  LAB_0b04fe: mov r6,#0x7
0b0500  or 0xfdb2,r6
0b0504  jmpr cc_UC,0x0b0514
0b0506  LAB_0b0506: jb 0xfd56.0x2,0x0b0514
0b050a  jb 0xfd56.0x3,0x0b0514
0b050e  mov r6,#0x3
0b0510  or 0xfdb2,r6
0b0514  LAB_0b0514: movb RL6,0xfdb2
0b0518  cmpb RL6,0xc776
0b051c  jmpr cc_EQ,0x0b0520
0b051e  bset 0xfd2e.0x3
0b0520  LAB_0b0520: movb RL6,0xfdb2
0b0524  movb 0xc776,RL6
0b0528  mov 0xfdb2,0xff1c
0b052c  jnb 0xfd4c.0xc,0x0b053e
0b0530  jb 0xfd2a.0x6,0x0b0536
0b0534  jmpr cc_UC,0x0b053e
0b0536  LAB_0b0536: jnb 0xfd44.0xe,0x0b053e
0b053a  bset 0xff10.0x6
0b053c  jmpr cc_UC,0x0b0540
0b053e  LAB_0b053e: bclr 0xff10.0x6
0b0540  LAB_0b0540: bmov 0xfd2e.0x0,0xff10.0x6
0b0544  bmov 0xfdb2.0x0,0xfd2e.0x0
0b0548  bset 0xfdb2.0x1
0b054a  movb RL6,0xc804
0b054e  jmpr cc_EQ,0x0b0558
0b0550  movb RL1,#0x3
0b0552  movb 0xc77b,RL1
0b0556  jmpr cc_UC,0x0b0568
0b0558  LAB_0b0558: jb 0xfd6a.0xf,0x0b0562
0b055c  movb 0xc77b,0xff1c
0b0560  jmpr cc_UC,0x0b0568
0b0562  LAB_0b0562: movb RL6,#0x1
0b0564  caseD_34: movb 0xc77b,RL6
0b0568  LAB_0b0568: movbz r6,0xc77b
0b056c  shl r6,#0x6
0b056e  and r6,#0xc0
0b0572  or 0xfdb2,r6
0b0576  movb RL6,0xfdb2
0b057a  cmpb RL6,0xc777
0b057e  jmpr cc_EQ,0x0b0582
0b0580  bset 0xfd2e.0x3
0b0582  LAB_0b0582: movb RL6,0xfdb2
0b0586  movb 0xc777,RL6
0b058a  movb 0xc778,0xff1c
0b058e  jnb 0xfd2e.0x3,0x0b05aa
0b0592  bclr 0xfd2e.0x3
0b0594  mov r12,#0x100
0b0598  or 0xd152,r12
0b059c  movb RL1,0xc75f
0b05a0  cmpb RL1,#0x1
0b05a2  jmpr cc_ULE,0x0b05aa
0b05a4  movb RL2,#0x1
0b05a6  movb 0xc75f,RL2
0b05aa  LAB_0b05aa: add r0,#0x2
0b05ac  mov r6,[r0+]
0b05ae  rets
*/
