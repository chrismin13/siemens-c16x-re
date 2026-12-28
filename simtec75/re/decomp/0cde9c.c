// sens_pedal_bos @ 0cde9c  (226 bytes)

/* brake override: speed >= cal 0x70454 and brake and pedal > cal 0x702B5 for cal 0x70339 passes
   ramps pedal down to the threshold */

void sens_pedal_bos(void)

{
  if ((((c_ped_bos_latch_cfg != '\0') && ((v_ped_start_cat_flags & 1) != 0)) ||
      (v_pedal_pre_bos <= c_ped_bos_thr)) || (v_vehicle_speed < c_ped_bos_spd_thr)) {
    v_pedal_bos_delay_cnt = 0;
    if ((((v_drv_flags & 0x100) == 0) || ((v_flt_present_bits & 0x100) != 0)) &&
       (((v_drv_flags & 0x200) == 0 || ((v_flt_present_bits & 0x200) != 0)))) {
      v_ped_start_cat_flags = v_ped_start_cat_flags & 0xfffe;
      return;
    }
    v_ped_start_cat_flags = v_ped_start_cat_flags | 1;
    return;
  }
  if ((((v_drv_flags & 0x100) == 0) || ((v_flt_present_bits & 0x100) != 0)) &&
     (((v_drv_flags & 0x200) == 0 || ((v_flt_present_bits & 0x200) != 0)))) {
    if (v_pedal_bos_delay_cnt != 0) {
      if (v_pedal_bos_step_cnt == '\0') {
        v_pedal_bos_step_cnt = 10;
        v_misf_ols_ped_flags = v_misf_ols_ped_flags & 0xbfff;
        v_pedal_pos = lib_add_sat_u8(v_pedal_prev,c_ped_bos_ramp_up);
        if (v_pedal_pos < v_pedal_pre_bos) {
          return;
        }
        v_pedal_pos = v_pedal_pre_bos;
        v_pedal_bos_delay_cnt = 0;
        return;
      }
LAB_0cdf62:
      v_misf_ols_ped_flags = v_misf_ols_ped_flags & 0xbfff;
      v_pedal_bos_step_cnt = v_pedal_bos_step_cnt + -1;
      v_pedal_pos = v_pedal_prev;
      return;
    }
  }
  else {
    if ((c_ped_bos_delay <= v_pedal_bos_delay_cnt) || (v_pedal_pos == c_ped_bos_thr)) {
      if (v_pedal_bos_step_cnt == '\0') {
        v_pedal_bos_step_cnt = 10;
        v_misf_ols_ped_flags = v_misf_ols_ped_flags & 0xbfff;
        v_pedal_pos = lib_sub_sat_u8(v_pedal_prev,c_ped_bos_ramp_dn);
        if (c_ped_bos_thr < v_pedal_pos) {
          return;
        }
        v_pedal_pos = c_ped_bos_thr;
        return;
      }
      goto LAB_0cdf62;
    }
    v_pedal_bos_delay_cnt = v_pedal_bos_delay_cnt + 1;
  }
  v_pedal_pos = v_pedal_pre_bos;
  return;
}


/* ---- disassembly ----
0cde9c  movb RL1,0x4bc
0cdea0  jmpr cc_EQ,0x0cdea6
0cdea2  jb 0xfd66.0x0,0x0cdeba
0cdea6  LAB_0cdea6: movb RL1,0xcb3b
0cdeaa  cmpb RL1,0x2b5
0cdeae  jmpr cc_ULE,0x0cdeba
0cdeb0  movb RL2,0xcbc6
0cdeb4  cmpb RL2,0x454
0cdeb8  jmpr cc_NC,0x0cded6
0cdeba  LAB_0cdeba: movb 0xcb39,0xff1c
0cdebe  jnb 0xfd40.0x8,0x0cdec6
0cdec2  jnb 0xfd9e.0x8,0x0cdece
0cdec6  LAB_0cdec6: jnb 0xfd40.0x9,0x0cded2
0cdeca  jb 0xfd9e.0x9,0x0cded2
0cdece  LAB_0cdece: bset 0xfd66.0x0
0cded0  rets
0cded2  LAB_0cded2: bclr 0xfd66.0x0
0cded4  rets
0cded6  LAB_0cded6: jnb 0xfd40.0x8,0x0cdede
0cdeda  jnb 0xfd9e.0x8,0x0cdee6
0cdede  LAB_0cdede: jnb 0xfd40.0x9,0x0cdf2a
0cdee2  jb 0xfd9e.0x9,0x0cdf2a
0cdee6  LAB_0cdee6: movb RL1,0xcb39
0cdeea  cmpb RL1,0x339
0cdeee  jmpr cc_NC,0x0cdefc
0cdef0  movb RL2,0xcb35
0cdef4  cmpb RL2,0x2b5
0cdef8  jmpa cc_NE,0x0cdf70
0cdefc  LAB_0cdefc: bclr 0xfd64.0xe
0cdefe  movb RL1,0xcb3a
0cdf02  jmpr cc_NE,0x0cdf62
0cdf04  movb RL2,#0xa
0cdf06  movb 0xcb3a,RL2
0cdf0a  movbz r12,0xcb3c
0cdf0e  movbz r13,0x1f5
0cdf12  calls 0x0a4e94
0cdf16  movb 0xcb35,RL4
0cdf1a  cmpb RL4,0x2b5
0cdf1e  jmpr cc_UGT,0x0cdf7c
0cdf20  movb RL1,0x2b5
0cdf24  movb 0xcb35,RL1
0cdf28  rets
0cdf2a  LAB_0cdf2a: movb RL1,0xcb39
0cdf2e  jmpr cc_EQ,0x0cdf74
0cdf30  bclr 0xfd64.0xe
0cdf32  movb RL2,0xcb3a
0cdf36  jmpr cc_NE,0x0cdf62
0cdf38  movb RL3,#0xa
0cdf3a  movb 0xcb3a,RL3
0cdf3e  movbz r12,0xcb3c
0cdf42  movbz r13,0x1f6
0cdf46  calls 0x0a42ce
0cdf4a  movb 0xcb35,RL4
0cdf4e  cmpb RL4,0xcb3b
0cdf52  jmpr cc_C,0x0cdf7c
0cdf54  movb RL1,0xcb3b
0cdf58  movb 0xcb35,RL1
0cdf5c  movb 0xcb39,0xff1c
0cdf60  rets
0cdf62  LAB_0cdf62: addb 0xcb3a,0xff1e
0cdf66  movb RL1,0xcb3c
0cdf6a  movb 0xcb35,RL1
0cdf6e  rets
0cdf70  LAB_0cdf70: subb 0xcb39,0xff1e
0cdf74  LAB_0cdf74: movb RL1,0xcb3b
0cdf78  movb 0xcb35,RL1
0cdf7c  LAB_0cdf7c: rets
*/
