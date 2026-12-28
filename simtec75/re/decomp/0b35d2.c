// cru_cancel_conditions @ 0b35d2  (458 bytes)

/* 10 ms cancel/inhibit logic -> FD3C.8 (cancel), FD3C.6 (erase target), FD3C.7 (latched fault),
   reason byte 0xC7C2; checks accel OOR, brake-seen-once, TCS/ESP debounces, limp/faults,
   brake/clutch switches, speed 20..255, rpm<=6816, rpm_grad, FD34.3/.5, P0500 */

void cru_cancel_conditions(void)

{
  if ((v_veh_accel < c_cru_accel_oor_lo) || (c_cru_accel_oor_hi < v_veh_accel)) {
    if (v_cru_accel_oor_cnt != 0xff) {
      v_cru_accel_oor_cnt = v_cru_accel_oor_cnt + 1;
    }
  }
  else {
    v_cru_accel_oor_cnt = 0;
  }
  if ((v_drv_flags & 0x100) != 0) {
    v_cru_flags = v_cru_flags | 0x800;
    v_cru_cancel_reason = v_cru_cancel_reason | 1;
  }
  if ((v_tq_interv_flags & 2) == 0) {
    v_cru_tcs_deb_cnt = 0;
LAB_0b361e:
    v_cru_flags = v_cru_flags & 0xefff;
  }
  else {
    if (v_cru_tcs_deb_cnt < c_cru_tcs_deb) {
      v_cru_tcs_deb_cnt = v_cru_tcs_deb_cnt + 1;
      goto LAB_0b361e;
    }
    v_cru_flags = v_cru_flags | 0x1000;
  }
  if ((((v_drv_misc_flags & 2) == 0) || ((v_drv_misc_flags & 4) != 0)) || (c_cru_esp_deb == 0xff)) {
    v_cru_esp_deb_cnt = 0;
  }
  else {
    if (c_cru_esp_deb <= v_cru_esp_deb_cnt) {
      v_cru_flags = v_cru_flags | 0x2000;
      goto LAB_0b364c;
    }
    v_cru_esp_deb_cnt = v_cru_esp_deb_cnt + 1;
  }
  v_cru_flags = v_cru_flags & 0xdfff;
LAB_0b364c:
  if (((((v_thr_limp_level != '\0') || ((DAT_00fd2c & 0x100) != 0)) ||
       (((v_flt_present_bits & 0x4000) != 0 ||
        (((v_flt_present_bits & 0x8000) != 0 || ((DAT_00fda0 & 1) != 0)))))) ||
      ((v_flt_present_bits & 0x2000) != 0)) || ((v_cru_flags2 & 0x40) != 0)) {
    v_cru_flags = v_cru_flags | 0x80;
  }
  if (((((v_cru_flags & 0x80) == 0) && ((v_flt_present_bits & 0x400) == 0)) &&
      ((v_flt_present_bits & 0x1000) == 0)) && ((DAT_00fda0 & 2) == 0)) {
    if ((((v_eng_flags & 1) != 0) || ((v_eng_flags & 2) != 0)) ||
       (((v_idle_revlim_flags & 0x20) != 0 || (v_cru_start_delay != '\0')))) {
      v_cru_flags = v_cru_flags | 0x40;
      v_cru_cancel_reason = v_cru_cancel_reason & 3 | 0x10;
    }
  }
  else {
    v_cru_flags = v_cru_flags | 0x40;
    v_cru_cancel_reason = v_cru_cancel_reason & 3 | 0x40;
  }
  if ((v_cru_flags & 0x40) != 0) {
    v_cru_flags = v_cru_flags | 0x100;
    return;
  }
  if ((((v_drv_flags & 0x100) != 0) || ((v_drv_flags & 0x200) != 0)) ||
     ((v_trans_mode == '\0' && ((v_drv_flags & 0x80) != 0)))) {
    v_cru_flags = v_cru_flags | 0x100;
    v_cru_cancel_reason = v_cru_cancel_reason & 3 | 4;
    return;
  }
  if ((c_cru_fd34_5_cancel_en != '\0') && ((DAT_00fd34 & 0x20) != 0)) {
    v_cru_flags = v_cru_flags | 0x100;
    v_cru_cancel_reason = v_cru_cancel_reason & 3 | 8;
    return;
  }
  if (((((c_cru_vmin <= v_veh_speed_f) && (v_veh_speed_f <= c_cru_vmax)) &&
       (v_cru_accel_oor_cnt < 0x2c)) &&
      ((v_rpm32 <= c_cru_rpm_max &&
       (((DAT_00fd2e & 0x2000) != 0 || (v_rpm_grad <= c_cru_rpm_grad_max)))))) &&
     (((v_cru_flags & 0x800) != 0 || (c_cru_need_brake_once == '\0')))) {
    if ((((c_cru_config & 4) != 0) &&
        (((v_cru_flags & 0x1000) != 0 || ((v_cru_flags & 0x2000) != 0)))) ||
       (((v_start_gear_flags & 0x40) == 0 && ((v_start_gear_flags & 0x80) != 0)))) {
      v_cru_flags = v_cru_flags | 0x100;
      v_cru_cancel_reason = v_cru_cancel_reason & 3 | 0x20;
      return;
    }
    if ((DAT_00fda0 & 8) != 0) {
      v_cru_flags = v_cru_flags | 0x100;
      v_cru_cancel_reason = v_cru_cancel_reason & 3 | 0x40;
      return;
    }
    if ((DAT_00fd34 & 8) != 0) {
      v_cru_flags = v_cru_flags | 0x100;
      v_cru_cancel_reason = v_cru_cancel_reason & 3 | 0x80;
      return;
    }
    v_cru_flags = v_cru_flags & 0xfeff;
    return;
  }
  v_cru_flags = v_cru_flags | 0x100;
  v_cru_cancel_reason = v_cru_cancel_reason & 3 | 0x10;
  return;
}


/* ---- disassembly ----
0b35d2  mov r12,0xd180
0b35d6  cmp r12,0x8ba
0b35da  jmpr cc_SLT,0x0b35e2
0b35dc  cmp r12,0x8be
0b35e0  jmpr cc_SLE,0x0b35f2
0b35e2  LAB_0b35e2: movb RL1,0xc7c3
0b35e6  cmpb RL1,#0xff
0b35ea  jmpr cc_NC,0x0b35f6
0b35ec  subb 0xc7c3,0xff1e
0b35f0  jmpr cc_UC,0x0b35f6
0b35f2  LAB_0b35f2: movb 0xc7c3,0xff1c
0b35f6  LAB_0b35f6: jnb 0xfd40.0x8,0x0b3602
0b35fa  bset 0xfd3c.0xb
0b35fc  movb RL1,#0x1
0b35fe  orb 0xc7c2,RL1
0b3602  LAB_0b3602: jnb 0xfd72.0x1,0x0b361a
0b3606  movb RL1,0xc7c4
0b360a  cmpb RL1,0x2da
0b360e  jmpr cc_NC,0x0b3616
0b3610  subb 0xc7c4,0xff1e
0b3614  jmpr cc_UC,0x0b361e
0b3616  LAB_0b3616: bset 0xfd3c.0xc
0b3618  jmpr cc_UC,0x0b3620
0b361a  LAB_0b361a: movb 0xc7c4,0xff1c
0b361e  LAB_0b361e: bclr 0xfd3c.0xc
0b3620  LAB_0b3620: jnb 0xfd3a.0x1,0x0b3646
0b3624  jb 0xfd3a.0x2,0x0b3646
0b3628  movb RL1,0x308
0b362c  cmpb RL1,#0xff
0b3630  jmpr cc_NC,0x0b3646
0b3632  movb RL2,0xc7c6
0b3636  cmpb RL2,0x308
0b363a  jmpr cc_NC,0x0b3642
0b363c  subb 0xc7c6,0xff1e
0b3640  jmpr cc_UC,0x0b364a
0b3642  LAB_0b3642: bset 0xfd3c.0xd
0b3644  jmpr cc_UC,0x0b364c
0b3646  LAB_0b3646: movb 0xc7c6,0xff1c
0b364a  LAB_0b364a: bclr 0xfd3c.0xd
0b364c  LAB_0b364c: movb RL1,0xc804
0b3650  jmpr cc_NE,0x0b366a
0b3652  jb 0xfd2c.0x8,0x0b366a
0b3656  jb 0xfd9e.0xe,0x0b366a
0b365a  jb 0xfd9e.0xf,0x0b366a
0b365e  jb 0xfda0.0x0,0x0b366a
0b3662  jb 0xfd9e.0xd,0x0b366a
0b3666  jnb 0xfd3e.0x6,0x0b366c
0b366a  LAB_0b366a: bset 0xfd3c.0x7
0b366c  LAB_0b366c: jb 0xfd3c.0x7,0x0b367c
0b3670  jb 0xfd9e.0xa,0x0b367c
0b3674  jb 0xfd9e.0xc,0x0b367c
0b3678  jnb 0xfda0.0x1,0x0b368e
0b367c  LAB_0b367c: bset 0xfd3c.0x6
0b367e  movb RL1,#0x3
0b3680  andb 0xc7c2,RL1
0b3684  movb RL2,#0x40
0b3688  orb 0xc7c2,RL2
0b368c  jmpr cc_UC,0x0b36b0
0b368e  LAB_0b368e: jb 0xfdbe.0x0,0x0b36a0
0b3692  jb 0xfdbe.0x1,0x0b36a0
0b3696  jb 0xfd5e.0x5,0x0b36a0
0b369a  movb RL1,0xc7be
0b369e  jmpr cc_EQ,0x0b36b0
0b36a0  LAB_0b36a0: bset 0xfd3c.0x6
0b36a2  movb RL1,#0x3
0b36a4  andb 0xc7c2,RL1
0b36a8  movb RL2,#0x10
0b36ac  orb 0xc7c2,RL2
0b36b0  LAB_0b36b0: jnb 0xfd3c.0x6,0x0b36b8
0b36b4  bset 0xfd3c.0x8
0b36b6  rets
0b36b8  LAB_0b36b8: jb 0xfd40.0x8,0x0b36ca
0b36bc  jb 0xfd40.0x9,0x0b36ca
0b36c0  movb RL1,0xcbba
0b36c4  jmpr cc_NE,0x0b36da
0b36c6  jnb 0xfd40.0x7,0x0b36da
0b36ca  LAB_0b36ca: bset 0xfd3c.0x8
0b36cc  movb RL1,#0x3
0b36ce  andb 0xc7c2,RL1
0b36d2  movb RL2,#0x4
0b36d4  orb 0xc7c2,RL2
0b36d8  rets
0b36da  LAB_0b36da: movb RL1,0x4b6
0b36de  jmpr cc_EQ,0x0b36f4
0b36e0  jnb 0xfd34.0x5,0x0b36f4
0b36e4  bset 0xfd3c.0x8
0b36e6  movb RL2,#0x3
0b36e8  andb 0xc7c2,RL2
0b36ec  movb RL3,#0x8
0b36ee  orb 0xc7c2,RL3
0b36f2  rets
0b36f4  LAB_0b36f4: mov r12,0xd1ac
0b36f8  cmp r12,0x88c
0b36fc  jmpr cc_C,0x0b3730
0b36fe  cmp r12,0x88a
0b3702  jmpr cc_UGT,0x0b3730
0b3704  movbz r13,0xc7c3
0b3708  cmp r13,#0x2b
0b370c  jmpr cc_UGT,0x0b3730
0b370e  movb RL1,0xcada
0b3712  cmpb RL1,0x26e
0b3716  jmpr cc_UGT,0x0b3730
0b3718  jb 0xfd2e.0xd,0x0b3726
0b371c  movb RL2,0xcadb
0b3720  cmpb RL2,0x9ec
0b3724  jmpr cc_SGT,0x0b3730
0b3726  LAB_0b3726: jb 0xfd3c.0xb,0x0b3742
0b372a  movb RL1,0x476
0b372e  jmpr cc_EQ,0x0b3742
0b3730  LAB_0b3730: bset 0xfd3c.0x8
0b3732  movb RL1,#0x3
0b3734  andb 0xc7c2,RL1
0b3738  movb RL2,#0x10
0b373c  orb 0xc7c2,RL2
0b3740  rets
0b3742  LAB_0b3742: mov r12,0x530
0b3746  jnb r12.0x2,0x0b3752
0b374a  jb 0xfd3c.0xc,0x0b375a
0b374e  jb 0xfd3c.0xd,0x0b375a
0b3752  LAB_0b3752: jb 0xfdc4.0x6,0x0b376c
0b3756  jnb 0xfdc4.0x7,0x0b376c
0b375a  LAB_0b375a: bset 0xfd3c.0x8
0b375c  movb RL1,#0x3
0b375e  andb 0xc7c2,RL1
0b3762  movb RL2,#0x20
0b3766  orb 0xc7c2,RL2
0b376a  rets
0b376c  LAB_0b376c: jnb 0xfda0.0x3,0x0b3782
0b3770  bset 0xfd3c.0x8
0b3772  movb RL1,#0x3
0b3774  andb 0xc7c2,RL1
0b3778  movb RL2,#0x40
0b377c  orb 0xc7c2,RL2
0b3780  rets
0b3782  LAB_0b3782: jnb 0xfd34.0x3,0x0b3798
0b3786  bset 0xfd3c.0x8
0b3788  movb RL1,#0x3
0b378a  andb 0xc7c2,RL1
0b378e  movb RL2,#0x80
0b3792  orb 0xc7c2,RL2
0b3796  rets
0b3798  LAB_0b3798: bclr 0xfd3c.0x8
0b379a  rets
*/
