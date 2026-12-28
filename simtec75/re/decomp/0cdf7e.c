// sens_pedal_select @ 0cdf7e  (220 bytes)

/* called by sens_pedal_task_10ms: selects pedal 1 (or min/good sensor in limp, capped 171, slew
   26/10ms, 0 on brake) -> calls BOS -> writes v_pedal_pos */

void sens_pedal_select(void)

{
  byte bVar1;
  
  if ((((DAT_00fda4 & 0x200) == 0) && ((DAT_00fda4 & 0x800) == 0)) && ((DAT_00fda4 & 0x400) == 0)) {
    v_misf_ols_ped_flags = v_misf_ols_ped_flags & 0xbfff | (v_misf_ols_ped_flags >> 0xf) << 0xe;
    v_pedal_sel_raw = v_pedal1_pct;
    if (c_ped_bos_enable == '\0') {
      v_pedal_pos = v_pedal1_pct;
      v_pedal_prev = v_pedal1_pct;
      return;
    }
    v_pedal_pre_bos = v_pedal1_pct;
  }
  else {
    v_misf_ols_ped_flags = v_misf_ols_ped_flags & 0xbfff;
    if ((v_ped_start_cat_flags & 2) == 0) {
      bVar1 = lib_add_sat_u8(v_pedal_prev,c_ped_limp_slew);
      v_pedal_sel_raw = v_pedal1_pct;
      if (((DAT_00fda4 & 0x800) == 0) &&
         (((DAT_00fda4 & 0x200) != 0 || (v_pedal2_pct <= v_pedal1_pct)))) {
        v_pedal_sel_raw = v_pedal2_pct;
      }
      v_pedal_pos = v_pedal_sel_raw;
      if (bVar1 < v_pedal_sel_raw) {
        v_pedal_pos = bVar1;
      }
      if (c_ped_limp_cap < v_pedal_pos) {
        v_pedal_pos = c_ped_limp_cap;
      }
    }
    else {
      v_pedal_pos = 0;
      v_pedal_sel_raw = 0;
    }
    v_pedal_pre_bos = v_pedal_pos;
    if (c_ped_bos_limp_en == '\0') {
      if ((((DAT_00fda4 & 0x200) == 0) && ((DAT_00fda4 & 0x800) == 0)) &&
         ((DAT_00fda4 & 0x400) == 0)) {
        v_pedal_pre_bos = v_pedal_pos;
        v_pedal_prev = v_pedal_pos;
        return;
      }
      if (((v_drv_flags & 0x100) == 0) || ((v_flt_present_bits & 0x100) != 0)) {
        if ((v_drv_flags & 0x200) == 0) {
          v_pedal_pre_bos = v_pedal_pos;
          v_pedal_prev = v_pedal_pos;
          return;
        }
        if ((v_flt_present_bits & 0x200) != 0) {
          v_pedal_pre_bos = v_pedal_pos;
          v_pedal_prev = v_pedal_pos;
          return;
        }
      }
      v_pedal_pos = 0;
      v_pedal_pre_bos = 0;
      v_pedal_prev = 0;
      return;
    }
  }
  v_pedal_pos = v_pedal_pre_bos;
  sens_pedal_bos();
  v_pedal_prev = v_pedal_pos;
  return;
}


/* ---- disassembly ----
0cdf7e  mov [-r0],r6
0cdf80  jb 0xfda4.0x9,0x0cdfac
0cdf84  jb 0xfda4.0xb,0x0cdfac
0cdf88  jb 0xfda4.0xa,0x0cdfac
0cdf8c  bmov 0xfd64.0xe,0xfd64.0xf
0cdf90  movb RL1,0xcb37
0cdf94  movb 0xcb35,RL1
0cdf98  movb 0xcb36,RL1
0cdf9c  movb RL2,0x4bd
0cdfa0  jmpa cc_EQ,0x0ce04e
0cdfa4  movb 0xcb3b,RL1
0cdfa8  jmpa cc_UC,0x0ce024
0cdfac  LAB_0cdfac: bclr 0xfd64.0xe
0cdfae  jnb 0xfd66.0x1,0x0cdfbc
0cdfb2  movb 0xcb35,0xff1c
0cdfb6  movb 0xcb36,0xff1c
0cdfba  jmpr cc_UC,0x0ce016
0cdfbc  LAB_0cdfbc: movbz r12,0xcb3c
0cdfc0  movbz r13,0x2b8
0cdfc4  calls 0x0a42ce
0cdfc8  movb RL6,RL4
0cdfca  jb 0xfda4.0xb,0x0cdfdc
0cdfce  jb 0xfda4.0x9,0x0cdfec
0cdfd2  movb RL1,0xcb37
0cdfd6  cmpb RL1,0xcb38
0cdfda  jmpr cc_NC,0x0cdfec
0cdfdc  LAB_0cdfdc: movb RL1,0xcb37
0cdfe0  movb 0xcb36,RL1
0cdfe4  cmpb RL6,0xcb37
0cdfe8  jmpr cc_C,0x0cdffa
0cdfea  jmpr cc_UC,0x0ce002
0cdfec  LAB_0cdfec: movb RL1,0xcb38
0cdff0  movb 0xcb36,RL1
0cdff4  cmpb RL6,0xcb38
0cdff8  jmpr cc_NC,0x0cdffe
0cdffa  LAB_0cdffa: movb RL1,RL6
0cdffc  jmpr cc_UC,0x0ce002
0cdffe  LAB_0cdffe: movb RL1,0xcb38
0ce002  LAB_0ce002: cmpb RL1,0x2bb
0ce006  jmpr cc_ULE,0x0ce012
0ce008  movb RL6,0x2bb
0ce00c  movb 0xcb35,RL6
0ce010  jmpr cc_UC,0x0ce016
0ce012  LAB_0ce012: movb 0xcb35,RL1
0ce016  LAB_0ce016: movb RL6,0xcb35
0ce01a  movb 0xcb3b,RL6
0ce01e  movb RL1,0x4be
0ce022  jmpr cc_EQ,0x0ce02a
0ce024  LAB_0ce024: calls 0x0cde9c
0ce028  jmpr cc_UC,0x0ce04e
0ce02a  LAB_0ce02a: jb 0xfda4.0x9,0x0ce036
0ce02e  jb 0xfda4.0xb,0x0ce036
0ce032  jnb 0xfda4.0xa,0x0ce04e
0ce036  LAB_0ce036: jnb 0xfd40.0x8,0x0ce03e
0ce03a  jnb 0xfd9e.0x8,0x0ce046
0ce03e  LAB_0ce03e: jnb 0xfd40.0x9,0x0ce04e
0ce042  jb 0xfd9e.0x9,0x0ce04e
0ce046  LAB_0ce046: movb 0xcb3b,0xff1c
0ce04a  movb 0xcb35,0xff1c
0ce04e  LAB_0ce04e: movb RL6,0xcb35
0ce052  movb 0xcb3c,RL6
0ce056  mov r6,[r0+]
0ce058  rets
*/
