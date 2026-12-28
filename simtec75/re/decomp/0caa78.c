// air_p0068_mon @ 0caa78  (244 bytes)

/* task 0x41 (100 ms): MAF/MAP-throttle airflow plausibility monitor (0xE39A filtered to 0xE39C vs
   +/-22938) -> P0068 (fault 0x42) */

void air_p0068_mon(void)

{
  undefined2 uVar1;
  short sVar2;
  short sVar3;
  
  if (((((v_tps_start_flags & 0x200) == 0) || ((DAT_00fda4 & 0x1000) != 0)) ||
      ((DAT_00fda4 & 0x2000) != 0)) &&
     (((v_air_sens_flags & 4) != 0 || ((v_air_sens_flags & 8) != 0)))) {
    v_mon_flags_1 = v_mon_flags_1 & 0xf7ff;
  }
  else {
    v_mon_flags_1 = v_mon_flags_1 | 0x800;
  }
  if (((v_flt_present_bits & 0x40) == 0) && ((v_flt_present_bits & 0x80) == 0)) {
    v_mon_flags_1 = v_mon_flags_1 | 0x1000;
  }
  else {
    v_mon_flags_1 = v_mon_flags_1 & 0xefff;
  }
  if ((v_eng_flags2 & 0x2000) == 0) {
    v_air_p0068_err_filt = 0;
  }
  if (((((v_mon_flags_1 & 0x800) == 0) && ((DAT_00fda6 & 4) == 0)) && (c_p0068_rpm_min < v_rpm32))
     && (((v_rpm32 < c_p0068_rpm_max && (c_p0068_pr_min < v_air_pratio)) &&
         ((v_air_pratio < c_p0068_pr_max &&
          ((c_p0068_dp_min < v_air_p_man_dp && (v_air_p_man_dp < c_p0068_dp_max)))))))) {
    v_mon_flags_1 = v_mon_flags_1 | 0x400;
    uVar1 = lib_muldiv_u16_s16_u16_rnd_sat(0x8000,v_air_adapt_add_nvm,v_air_thr_area_meas);
    v_air_p0068_err = lib_add3_sat_s16(v_air_pi_out,v_air_adapt_mul_nvm,uVar1);
    if ((v_eng_flags2 & 0x2000) != 0) {
      v_air_p0068_err_filt =
           lib_lerp_s16(v_air_p0068_err_filt,v_air_p0068_err,(ushort)(byte)c_p0068_filt << 8);
    }
    sVar2 = c_p0068_lim_lo;
    sVar3 = c_p0068_lim_hi;
    if ((v_mon_flags_1 & 0x1000) == 0) {
      sVar2 = c_p0068_lim_lo_tmpflt;
      sVar3 = c_p0068_lim_hi_tmpflt;
    }
    if ((sVar3 < v_air_p0068_err_filt) || (v_air_p0068_err_filt < sVar2)) {
      obd_fault_report_deb(0x42,1);
    }
    else {
      obd_fault_report_deb(0x42,0);
    }
    DAT_00fda6 = DAT_00fda6 & 0xfffb | ((v_flt_status_tmp & 2) >> 1) << 2;
    return;
  }
  v_mon_flags_1 = v_mon_flags_1 & 0xfbff;
  return;
}


/* ---- disassembly ----
0caa78  jnb 0xfd6a.0x9,0x0caa84
0caa7c  jb 0xfda4.0xc,0x0caa84
0caa80  jnb 0xfda4.0xd,0x0caa8c
0caa84  LAB_0caa84: jb 0xfd56.0x2,0x0caa90
0caa88  jb 0xfd56.0x3,0x0caa90
0caa8c  LAB_0caa8c: bset 0xfd62.0xb
0caa8e  jmpr cc_UC,0x0caa92
0caa90  LAB_0caa90: bclr 0xfd62.0xb
0caa92  LAB_0caa92: jb 0xfd9e.0x6,0x0caa9a
0caa96  jnb 0xfd9e.0x7,0x0caa9e
0caa9a  LAB_0caa9a: bclr 0xfd62.0xc
0caa9c  jmpr cc_UC,0x0caaa0
0caa9e  LAB_0caa9e: bset 0xfd62.0xc
0caaa0  LAB_0caaa0: jb 0xfdc2.0xd,0x0caaa8
0caaa4  mov 0xe39c,0xff1c
0caaa8  LAB_0caaa8: jb 0xfd62.0xb,0x0cab68
0caaac  jb 0xfda6.0x2,0x0cab68
0caab0  movb RL1,0xcada
0caab4  cmpb RL1,0x28b
0caab8  jmpa cc_ULE,0x0cab68
0caabc  cmpb RL1,0x276
0caac0  jmpa cc_NC,0x0cab68
0caac4  mov r12,0xd6fe
0caac8  cmp r12,0x6b2
0caacc  jmpa cc_ULE,0x0cab68
0caad0  cmp r12,0x6b0
0caad4  jmpa cc_NC,0x0cab68
0caad8  mov r13,0xd704
0caadc  cmp r13,0x932
0caae0  jmpa cc_SLE,0x0cab68
0caae4  cmp r13,0x930
0caae8  jmpa cc_SGE,0x0cab68
0caaec  bset 0xfd62.0xa
0caaee  mov r12,#0x8000
0caaf2  mov r13,0xd752
0caaf6  mov r14,0xe092
0caafa  calls 0x0a45be
0caafe  mov r13,r4
0cab00  mov r12,0xd6f6
0cab04  mov r14,r13
0cab06  mov r13,0xd754
0cab0a  calls 0x0a432e
0cab0e  mov 0xe39a,r4
0cab12  jnb 0xfdc2.0xd,0x0cab2a
0cab16  mov r12,0xe39c
0cab1a  mov r13,r4
0cab1c  movbz r14,0x125
0cab20  shl r14,#0x8
0cab22  calls 0x0a4352
0cab26  mov 0xe39c,r4
0cab2a  LAB_0cab2a: jnb 0xfd62.0xc,0x0cab38
0cab2e  mov r12,0x8da
0cab32  mov r13,0x8d6
0cab36  jmpr cc_UC,0x0cab40
0cab38  LAB_0cab38: mov r12,0x8dc
0cab3c  mov r13,0x8d8
0cab40  LAB_0cab40: cmp r13,0xe39c
0cab44  jmpr cc_SLT,0x0cab4c
0cab46  cmp r12,0xe39c
0cab4a  jmpr cc_SLE,0x0cab58
0cab4c  LAB_0cab4c: mov r12,#0x42
0cab50  mov r13,#0x1
0cab52  calls 0x0b6b68
0cab56  jmpr cc_UC,0x0cab62
0cab58  LAB_0cab58: mov r12,#0x42
0cab5c  mov r13,#0x0
0cab5e  calls 0x0b6b68
0cab62  LAB_0cab62: bmov 0xfda6.0x2,0xfd9c.0x1
0cab66  rets
0cab68  LAB_0cab68: bclr 0xfd62.0xa
0cab6a  rets
*/
