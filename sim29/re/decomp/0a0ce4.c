// cam_crk_diag_eng_stop @ 0a0ce4  (14 bytes)

/* Engine-stop hook (0ddcb2): reloads post-start fast-debounce counter 0xE06A=(0xF1765>>1)+1 */

void cam_crk_diag_eng_stop(void)

{
  v_cam_in_fast_deb = (DAT_0f1765 >> 1) + 1;
  return;
}


/* ---- disassembly ----
0a0ce4  movbz r4,0x1765
0a0ce8  shr r4,#0x1
0a0cea  addb RL4,#0x1
0a0cec  movb 0xe06a,RL4
0a0cf0  rets
*/
