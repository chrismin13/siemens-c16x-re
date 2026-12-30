// cam_flush_tmr_boot_init @ 0bca04  (10 bytes)

/* Boot hook (0dd90c): initializes flush elapsed counter 0xCB7A = 0xF1E2A (200) */

void cam_flush_tmr_boot_init(void)

{
  v_cam_flush_elap_cnt = DAT_0f1e2a;
  return;
}


/* ---- disassembly ----
0bca04  mov r4,0x1e2a
0bca08  mov 0xcb7a,r4
0bca0c  rets
*/
