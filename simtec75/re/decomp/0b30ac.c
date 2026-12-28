// crk_sensor_monitor @ 0b30ac  (236 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* P0335 (id 1): crank tooth error count 0xF750/51 -> weight 0xC7BB (+cal 0x700CA=4, decay -1/seg),
   fault sym 2/5/4 against limits 0x700CE=40, 0x700CF=24 (with coil/misfire flags), 0x700D0=8 (with
   0xFDBE.6) */

void crk_sensor_monitor(void)

{
  ushort uVar1;
  
  if ((v_crk_flags2 & 4) != 0) {
    if ((v_flt_present_bits & 2) == 0) {
      if ((v_crk_flags & 0x400) == 0) {
        obd_fault_report(1,3);
      }
      else {
        obd_fault_report(1,4);
      }
      v_flt_present_bits = v_flt_present_bits & 0xfffd | v_flt_status_tmp & 2;
      return;
    }
    return;
  }
  if (_v_crk_sync_err == 0) {
    uVar1 = v_cru_flags & 0xfffe;
    if ((DAT_00fd7a & 0x40) == 0) {
      _DAT_00d17e = _v_crk_sync_err;
      _v_crk_sync_err = 0;
      v_cru_flags = uVar1;
      return;
    }
    if ((v_eng_flags & 2) != 0) {
      _DAT_00d17e = _v_crk_sync_err;
      _v_crk_sync_err = 0;
      v_cru_flags = uVar1;
      return;
    }
    if (v_crk_err_weight != 0) {
      v_crk_err_weight = v_crk_err_weight - 1;
      _DAT_00d17e = _v_crk_sync_err;
      _v_crk_sync_err = 0;
      v_cru_flags = uVar1;
      return;
    }
    v_cru_flags = v_cru_flags & 0xfff6;
    if ((v_eng_flags & 1) != 0) {
      _DAT_00d17e = _v_crk_sync_err;
      _v_crk_sync_err = 0;
      return;
    }
    obd_fault_report_deb(1,0);
    _DAT_00d17e = _v_crk_sync_err;
    _v_crk_sync_err = 0;
    v_flt_present_bits = v_flt_present_bits & 0xfffd | v_flt_status_tmp & 2;
    return;
  }
  v_cru_flags = v_cru_flags | 1;
  if ((1 < DAT_00f751) || (1 < v_crk_sync_err)) {
    obd_fault_report_deb(1,4);
    v_flt_present_bits = v_flt_present_bits & 0xfffd | v_flt_status_tmp & 2;
  }
  if ((v_cru_flags & 8) == 0) {
    v_crk_err_weight = lib_add_sat_u8(v_crk_err_weight,c_coil_fault_fuel_cut_cnt._1_1_);
  }
  if (v_crk_err_weight < c_can380_err_max._1_1_) {
    if ((c_crk_err_misf_lim <= v_crk_err_weight) &&
       (((((DAT_00fda2 & 0x40) != 0 || ((DAT_00fda2 & 0x80) != 0)) || ((DAT_00fda2 & 0x100) != 0))
        || ((DAT_00fda2 & 0x200) != 0)))) {
      obd_fault_report(1,5);
      goto LAB_0b315c;
    }
    if (v_crk_err_weight < c_crk_err_run_lim) {
      _DAT_00d17e = _v_crk_sync_err;
      _v_crk_sync_err = 0;
      return;
    }
    if ((v_eng_flags & 0x40) == 0) {
      _DAT_00d17e = _v_crk_sync_err;
      _v_crk_sync_err = 0;
      return;
    }
  }
  obd_fault_report(1,2);
LAB_0b315c:
  _DAT_00d17e = _v_crk_sync_err;
  v_flt_present_bits = v_flt_present_bits & 0xfffd | v_flt_status_tmp & 2;
  v_cru_flags = v_cru_flags | 8;
  _v_crk_sync_err = 0;
  return;
}


/* ---- disassembly ----
0b30ac  jnb 0xfd8e.0x2,0x0b30d4
0b30b0  jnb 0xfd9e.0x1,0x0b30b8
0b30b4  jmpa cc_UC,0x0b3196
0b30b8  LAB_0b30b8: jnb 0xfd8c.0xa,0x0b30c6
0b30bc  mov r12,#0x1
0b30be  mov r13,#0x4
0b30c0  calls 0x0b6f98
0b30c4  jmpr cc_UC,0x0b30ce
0b30c6  LAB_0b30c6: mov r12,#0x1
0b30c8  mov r13,#0x3
0b30ca  calls 0x0b6f98
0b30ce  LAB_0b30ce: bmov 0xfd9e.0x1,0xfd9c.0x1
0b30d2  rets
0b30d4  LAB_0b30d4: mov r12,0xf750
0b30d8  cmp r12,#0x0
0b30da  jmpr cc_EQ,0x0b30e0
0b30dc  bset 0xfd3c.0x0
0b30de  jmpr cc_UC,0x0b30e2
0b30e0  LAB_0b30e0: bclr 0xfd3c.0x0
0b30e2  LAB_0b30e2: mov r12,0xf750
0b30e6  cmp r12,#0x0
0b30e8  jmpa cc_EQ,0x0b3164
0b30ec  movb RL1,0xf751
0b30f0  cmpb RL1,#0x2
0b30f2  jmpr cc_NC,0x0b30fc
0b30f4  movb RL1,0xf750
0b30f8  cmpb RL1,#0x2
0b30fa  jmpr cc_C,0x0b3108
0b30fc  LAB_0b30fc: mov r12,#0x1
0b30fe  mov r13,#0x4
0b3100  calls 0x0b6b68
0b3104  bmov 0xfd9e.0x1,0xfd9c.0x1
0b3108  LAB_0b3108: jb 0xfd3c.0x3,0x0b311c
0b310c  movbz r12,0xc7bb
0b3110  movbz r13,0xca
0b3114  calls 0x0a42ce
0b3118  movb 0xc7bb,RL4
0b311c  LAB_0b311c: movb RL1,0xc7bb
0b3120  cmpb RL1,0xce
0b3124  jmpr cc_NC,0x0b3154
0b3126  cmpb RL1,0xcf
0b312a  jmpr cc_C,0x0b3146
0b312c  jb 0xfda2.0x6,0x0b313c
0b3130  jb 0xfda2.0x7,0x0b313c
0b3134  jb 0xfda2.0x8,0x0b313c
0b3138  jnb 0xfda2.0x9,0x0b3146
0b313c  LAB_0b313c: mov r12,#0x1
0b313e  mov r13,#0x5
0b3140  calls 0x0b6f98
0b3144  jmpr cc_UC,0x0b315c
0b3146  LAB_0b3146: movb RL1,0xc7bb
0b314a  cmpb RL1,0xd0
0b314e  jmpr cc_C,0x0b318a
0b3150  jnb 0xfdbe.0x6,0x0b318a
0b3154  LAB_0b3154: mov r12,#0x1
0b3156  mov r13,#0x2
0b3158  calls 0x0b6f98
0b315c  LAB_0b315c: bmov 0xfd9e.0x1,0xfd9c.0x1
0b3160  bset 0xfd3c.0x3
0b3162  jmpr cc_UC,0x0b318a
0b3164  LAB_0b3164: jnb 0xfd7a.0x6,0x0b318a
0b3168  jb 0xfdbe.0x1,0x0b318a
0b316c  movb RL1,0xc7bb
0b3170  jmpr cc_EQ,0x0b3178
0b3172  addb 0xc7bb,0xff1e
0b3176  jmpr cc_UC,0x0b318a
0b3178  LAB_0b3178: bclr 0xfd3c.0x3
0b317a  jb 0xfdbe.0x0,0x0b318a
0b317e  mov r12,#0x1
0b3180  mov r13,#0x0
0b3182  calls 0x0b6b68
0b3186  bmov 0xfd9e.0x1,0xfd9c.0x1
0b318a  LAB_0b318a: mov r12,0xf750
0b318e  mov 0xd17e,r12
0b3192  mov 0xf750,0xff1c
0b3196  LAB_0b3196: rets
*/
