// diag_svc_34 @ 0addf4  (10 bytes)

/* $34 request download: always NRC 0x22 (application) */

void diag_svc_34(void)

{
  v_diag_nrc = 0x22;
  return;
}


/* ---- disassembly ----
0addf4  movb RL1,#0x22
0addf8  movb 0xf435,RL1
0addfc  rets
*/
