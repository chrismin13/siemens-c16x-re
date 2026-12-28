// diag_svc_10 @ 0ad7fe  (50 bytes)

/* $10 InitiateDiagnosticOperation, only sub 02: 0xFD2A.1, S3 timer */

void diag_svc_10(void)

{
  v_diag_nrc = 0x12;
  if ((v_diag_len == 2) && (*(char *)((uint3)(v_diag_req_ptr & 0x3fff) + 0x70000) == '\x02')) {
    DAT_00fd2a = DAT_00fd2a | 2;
    DAT_00fd02 = DAT_00fd02 | 0x400;
    DAT_00f604 = DAT_00f42e;
    v_diag_len = 1;
    v_diag_nrc = 0;
  }
  return;
}


/* ---- disassembly ----
0ad7fe  movb RL1,#0x12
0ad802  movb 0xf435,RL1
0ad806  mov r12,0xf428
0ad80a  cmp r12,#0x2
0ad80c  jmpr cc_NE,0x0ad82e
0ad80e  mov r12,0xf422
0ad812  movb RL2,[r12]
0ad814  cmpb RL2,#0x2
0ad816  jmpr cc_NE,0x0ad82e
0ad818  bset 0xfd2a.0x1
0ad81a  bset 0xfd02.0xa
0ad81c  mov r12,0xf42e
0ad820  mov 0xf604,r12
0ad824  caseD_7f: mov r13,#0x1
0ad826  mov 0xf428,r13
0ad82a  movb 0xf435,0xff1c
0ad82e  LAB_0ad82e: rets
*/
