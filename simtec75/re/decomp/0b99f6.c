// diag_ae_cpid80 @ 0b99f6  (16 bytes)

/* Tester $AE 80: does nothing, always answers NRC 31 (request out of range) */

void diag_ae_cpid80(void)

{
  v_diag_len = 2;
  v_diag_nrc = 0x31;
  return;
}


/* ---- disassembly ----
0b99f6  mov r12,#0x2
0b99f8  mov 0xf428,r12
0b99fc  movb RL1,#0x31
0b9a00  movb 0xf435,RL1
0b9a04  rets
*/
