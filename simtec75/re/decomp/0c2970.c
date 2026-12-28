// lam_ctrl_stop_reset @ 0c2970  (48 bytes)

/* clear closed-loop flags 0xFDB6.4/.7/.8/.10/.15, 0xFD50.15, 0xFD52.0, and lambda object state
   0xF460/66/68/6A/84/86/92/94 */

void lam_ctrl_stop_reset(void)

{
  v_lam_cl_flags = v_lam_cl_flags & 0x7a6f;
  v_lam_obj = 0;
  v_lam_switch_cnt = 0;
  v_lam_fc_cl_dly = 0;
  v_lam_clamp_tmr = 0;
  v_lam_p0170_evap_tmr = 0;
  v_lam_stft_filt = 0;
  v_lam_stft_avg = 0;
  v_lam_stft_prev = 0;
  v_cam_flags = v_cam_flags & 0x7fff;
  v_lam_oil_flags = v_lam_oil_flags & 0xfffe;
  return;
}


/* ---- disassembly ----
0c2970  bclr 0xfdb6.0x7
0c2972  bclr 0xfdb6.0x8
0c2974  bclr 0xfdb6.0xa
0c2976  bclr 0xfdb6.0xf
0c2978  bclr 0xfdb6.0x4
0c297a  mov 0xf460,0xff1c
0c297e  movb 0xf484,0xff1c
0c2982  mov 0xf486,0xff1c
0c2986  mov 0xf492,0xff1c
0c298a  mov 0xf494,0xff1c
0c298e  mov 0xf46a,0xff1c
0c2992  mov 0xf468,0xff1c
0c2996  mov 0xf466,0xff1c
0c299a  bclr 0xfd50.0xf
0c299c  bclr 0xfd52.0x0
0c299e  rets
*/
