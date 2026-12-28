// misf_drivecycle_init @ 0c6a56  (142 bytes)

/* startup/reset init: clears OBD misfire envelopes 0xE348..E34F, heals P0301-P0304 (0x26..0x29),
   clears counters, sets 1000-rev thresh 0xE112 (0x7065E/0x70660) */

void misf_drivecycle_init(void)

{
  DAT_00e34b = 0;
  DAT_00e349 = 0;
  DAT_00e34a = 0;
  v_obd_env_misf_cat = 0;
  DAT_00e34f = 0;
  DAT_00e34d = 0;
  DAT_00e34e = 0;
  v_obd_env_misf_emiss = 0;
  obd_fault_heal(0x26);
  DAT_00fda2 = DAT_00fda2 & 0xffbf | ((v_flt_status_tmp & 2) >> 1) << 6;
  obd_fault_heal(0x27);
  DAT_00fda2 = DAT_00fda2 & 0xff7f | ((v_flt_status_tmp & 2) >> 1) << 7;
  obd_fault_heal(0x28);
  DAT_00fda2 = DAT_00fda2 & 0xfeff | ((v_flt_status_tmp & 2) >> 1) << 8;
  obd_fault_heal(0x29);
  DAT_00fda2 = DAT_00fda2 & 0xfdff | ((v_flt_status_tmp & 2) >> 1) << 9;
  v_misf_emiss_win_cnt = 0;
  DAT_00ca98 = 0;
  v_misf_cyl_mask = 0;
  v_misf_cyl_unfuelled = 0;
  v_misf_cyl_cut_mask = 0;
  v_misf_cut_cyl_cnt = 0;
  v_misf_cat_cnt_u8 = 0;
  v_misf_confirm_cnt = 0;
  v_misf_cat_fail_cnt = 0;
  v_misf_map_flags = v_misf_map_flags & 0xff7f;
  if ((v_start_gear_flags & 0x80) == 0) {
    v_misf_emiss_thresh = c_misf_emiss_thresh_m;
    return;
  }
  v_misf_emiss_thresh = c_misf_emiss_thresh_a;
  return;
}


/* ---- disassembly ----
0c6a56  movb 0xe34b,0xff1c
0c6a5a  movb 0xe349,0xff1c
0c6a5e  movb 0xe34a,0xff1c
0c6a62  movb 0xe348,0xff1c
0c6a66  movb 0xe34f,0xff1c
0c6a6a  movb 0xe34d,0xff1c
0c6a6e  movb 0xe34e,0xff1c
0c6a72  movb 0xe34c,0xff1c
0c6a76  mov r12,#0x26
0c6a7a  calls 0x0b7548
0c6a7e  bmov 0xfda2.0x6,0xfd9c.0x1
0c6a82  mov r12,#0x27
0c6a86  calls 0x0b7548
0c6a8a  bmov 0xfda2.0x7,0xfd9c.0x1
0c6a8e  mov r12,#0x28
0c6a92  calls 0x0b7548
0c6a96  bmov 0xfda2.0x8,0xfd9c.0x1
0c6a9a  mov r12,#0x29
0c6a9e  calls 0x0b7548
0c6aa2  bmov 0xfda2.0x9,0xfd9c.0x1
0c6aa6  movb 0xca9b,0xff1c
0c6aaa  movb 0xca98,0xff1c
0c6aae  movb 0xcb00,0xff1c
0c6ab2  movb 0xcb05,0xff1c
0c6ab6  movb 0xca93,0xff1c
0c6aba  movb 0xca95,0xff1c
0c6abe  movb 0xca96,0xff1c
0c6ac2  movb 0xca9a,0xff1c
0c6ac6  movb 0xca97,0xff1c
0c6aca  bclr 0xfd58.0x7
0c6acc  jnb 0xfdc4.0x7,0x0c6ada
0c6ad0  mov r12,0x65e
0c6ad4  mov 0xe112,r12
0c6ad8  rets
0c6ada  LAB_0c6ada: mov r12,0x660
0c6ade  mov 0xe112,r12
0c6ae2  rets
*/
