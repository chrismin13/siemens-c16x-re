// kwp_crank_exit_sess2 @ 0a2cc6  (26 bytes)

/* Crank-start hook (0ddd88): aborts programming/extended session 2 (0xC108==2) on crank start via
   0a21b0 and resets session 0xC108=1 & security 0xC05C=1 */

void kwp_crank_exit_sess2(void)

{
  short sVar1;
  
  sVar1 = v_kwp_session_mask;
  if (sVar1 == 2) {
    kwp_session_exit_hook();
    v_kwp_session_mask = 1;
    v_kwp_sec_mask = 1;
  }
  return;
}


/* ---- disassembly ----
0a2cc6  mov r4,0xc108
0a2cca  cmp r4,#0x2
0a2ccc  jmpr cc_NE,0x0a2cde
0a2cce  calls 0x0a21b0
0a2cd2  mov r4,#0x1
0a2cd4  mov 0xc108,r4
0a2cd8  movb RL4,#0x1
0a2cda  movb 0xc05c,RL4
0a2cde  LAB_0a2cde: rets
*/
