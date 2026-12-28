// diag_3b_reject @ 0b8730  (10 bytes)

/* Tester writes $3B 98 and 99 always get NRC 22: these items cannot be written here (table rows
   0x91566 and 0x91578) */

void diag_3b_reject(void)

{
  v_diag_nrc = 0x22;
  return;
}


/* ---- disassembly ----
0b8730  movb RL1,#0x22
0b8734  movb 0xf435,RL1
0b8738  rets
*/
