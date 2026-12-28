// diag_svc_36 @ 0addfe  (10 bytes)

/* $36 transfer data: always NRC 0x22 */

void diag_svc_36(void)

{
  v_diag_nrc = 0x22;
  return;
}


/* ---- disassembly ----
0addfe  movb RL1,#0x22
0ade02  movb 0xf435,RL1
0ade06  rets
*/
