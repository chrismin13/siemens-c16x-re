// cam_flush_tmr_stop_clr @ 0bca0e  (6 bytes)

/* Engine-stop hook (0ddcb2): zeroes flush elapsed counter 0xCB7A = 0 */

void cam_flush_tmr_stop_clr(void)

{
  v_cam_flush_elap_cnt = 0;
  return;
}


/* ---- disassembly ----
0bca0e  mov 0xcb7a,0xff1c
0bca12  rets
*/
