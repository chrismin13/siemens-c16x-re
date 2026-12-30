// cam_crk_tooth_nvm_clear @ 0a0c88  (18 bytes)

/* NVM adapt-clear hook (0dde54): resets learned intake cam edge tooth positions
   0xC27B=c_cam_in_tooth_nom0 (0xF185C=12) & 0xC27C=c_cam_in_tooth_nom1 (0xF185D=48) */

void cam_crk_tooth_nvm_clear(void)

{
  v_nvm_cam_in_tooth0 = c_cam_in_tooth_nom0;
  v_nvm_cam_in_tooth1 = c_cam_in_tooth_nom1;
  return;
}


/* ---- disassembly ----
0a0c88  movb RL4,0x185c
0a0c8c  movb 0xc27b,RL4
0a0c90  movb RL5,0x185d
0a0c94  movb 0xc27c,RL5
0a0c98  rets
*/
