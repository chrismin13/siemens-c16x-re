// cam_diag_nvm_clear @ 0bb7aa  (10 bytes)

/* Clears persistent cam diagnostic counters 0xC326 and 0xC328 on NVM adaptive clear (S75 twin
   0be9c2) */

void cam_diag_nvm_clear(void)

{
  v_cam_in_diag_cnt_nvm = 0;
  v_cam_ex_diag_cnt_nvm = 0;
  return;
}


/* ---- disassembly ----
0bb7aa  mov 0xc326,0xff1c
0bb7ae  mov 0xc328,0xff1c
0bb7b2  rets
*/
