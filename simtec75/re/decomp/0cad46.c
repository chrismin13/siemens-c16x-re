// misf_wheel_adapt_enable @ 0cad46  (174 bytes)

/* slot 0: enables crank-wheel adaptation 0xFD62.14 in overrun fuel cut with all 4 cyl unfuelled,
   1888<rpm<4000, |0xE3A8|<76 */

void misf_wheel_adapt_enable(void)

{
  ushort uVar1;
  
  if ((((((((v_eng_flags & 0x20) != 0) && ((v_misf_ols_ped_flags & 4) == 0)) &&
         (v_misf_cyl_unfuelled == '\x0f')) &&
        (((v_rpm32 < c_misf_adapt_rpm_hi && (c_misf_adapt_rpm_lo < v_rpm32)) &&
         ((uVar1 = lib_abs_s16(v_misf_accel_720), uVar1 < c_misf_adapt_max_accel &&
          (((v_misf_map_flags & 0x20) == 0 && ((v_flt_present_bits & 2) == 0)))))))) &&
       ((((v_cru_flags & 2) == 0 &&
         (((((v_air_flags & 0x10) == 0 && ((DAT_00fda0 & 0x400) == 0)) &&
           ((DAT_00fda0 & 0x800) == 0)) &&
          (((DAT_00fda0 & 0x1000) == 0 && ((DAT_00fda0 & 0x2000) == 0)))))) &&
        (((((DAT_00fda0 & 0x20) == 0 && (((v_pwr_flags & 0x4000) != 0 && ((DAT_00fda6 & 4) == 0))))
          && ((DAT_00fda4 & 4) == 0)) &&
         (((v_misf_map_flags & 0x1000) == 0 &&
          ((((v_start_gear_flags & 0x80) != 0 || (v_rpm32 <= c_misf_adapt_dis_lo_m)) ||
           (c_misf_adapt_dis_hi_m <= v_rpm32)))))))))) &&
      ((((v_start_gear_flags & 0x80) == 0 || (v_rpm32 <= c_misf_adapt_dis_lo_a)) ||
       (c_misf_adapt_dis_hi_a <= v_rpm32)))) && (v_misf_adapt_delay == '\0')) {
    v_mon_flags_1 = v_mon_flags_1 | 0x4000;
    return;
  }
  if ((v_mon_flags_1 & 0x4000) != 0) {
    v_misf_adapt_delay = c_misf_adapt_delay;
  }
  v_mon_flags_1 = v_mon_flags_1 & 0xbfff;
  return;
}


/* ---- disassembly ----
0cad46  jnb 0xfdbe.0x5,0x0cade4
0cad4a  jb 0xfd64.0x2,0x0cade4
0cad4e  movb RL1,0xcb05
0cad52  cmpb RL1,#0xf
0cad56  jmpa cc_NE,0x0cade4
0cad5a  movb RL2,0xcada
0cad5e  cmpb RL2,0x299
0cad62  jmpa cc_NC,0x0cade4
0cad66  cmpb RL2,0x29a
0cad6a  jmpa cc_ULE,0x0cade4
0cad6e  mov r12,0xe3a8
0cad72  calls 0x0a4d24
0cad76  cmp r4,0x6d6
0cad7a  jmpa cc_NC,0x0cade4
0cad7e  jb 0xfd58.0x5,0x0cade4
0cad82  jb 0xfd9e.0x1,0x0cade4
0cad86  jb 0xfd3c.0x1,0x0cade4
0cad8a  jb 0xfd54.0x4,0x0cade4
0cad8e  jb 0xfda0.0xa,0x0cade4
0cad92  jb 0xfda0.0xb,0x0cade4
0cad96  jb 0xfda0.0xc,0x0cade4
0cad9a  jb 0xfda0.0xd,0x0cade4
0cad9e  jb 0xfda0.0x5,0x0cade4
0cada2  jnb 0xfd8a.0xe,0x0cade4
0cada6  jb 0xfda6.0x2,0x0cade4
0cadaa  jb 0xfda4.0x2,0x0cade4
0cadae  jb 0xfd58.0xc,0x0cade4
0cadb2  jb 0xfdc4.0x7,0x0cadc6
0cadb6  movb RL1,0xcada
0cadba  cmpb RL1,0x292
0cadbe  jmpr cc_ULE,0x0cadc6
0cadc0  cmpb RL1,0x27f
0cadc4  jmpr cc_C,0x0cade4
0cadc6  LAB_0cadc6: jnb 0xfdc4.0x7,0x0cadda
0cadca  movb RL1,0xcada
0cadce  cmpb RL1,0x291
0cadd2  jmpr cc_ULE,0x0cadda
0cadd4  cmpb RL1,0x27e
0cadd8  jmpr cc_C,0x0cade4
0cadda  LAB_0cadda: movb RL1,0xcb04
0cadde  jmpr cc_NE,0x0cade4
0cade0  bset 0xfd62.0xe
0cade2  ret
0cade4  LAB_0cade4: jnb 0xfd62.0xe,0x0cadf0
0cade8  movb RL1,0x33e
0cadec  movb 0xcb04,RL1
0cadf0  LAB_0cadf0: bclr 0xfd62.0xe
0cadf2  ret
*/
