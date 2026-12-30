// cam_flush_cnt_clr @ 0bca14  (6 bytes)

/* Hook (0ddb62): zeroes flush post-start counter 0xCB76 = 0 */

void cam_flush_cnt_clr(void)

{
  v_cam_flush_start_cnt = 0;
  return;
}


/* ---- disassembly ----
0bca14  mov 0xcb76,0xff1c
0bca18  rets
*/
