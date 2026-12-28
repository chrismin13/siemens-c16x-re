// diag_svc_a2 @ 0ade78  (38 bytes)

/* $A2 report programmed state: reply E2 00 */

void diag_svc_a2(void)

{
  if (v_diag_len != 1) {
    v_diag_nrc = 0x12;
    return;
  }
  *(undefined1 *)((uint3)(v_diag_req_ptr & 0x3fff) + 0x70000) = 0;
  v_diag_len = 2;
  v_diag_nrc = 0;
  return;
}


/* ---- disassembly ----
0ade78  mov r12,0xf428
0ade7c  cmp r12,#0x1
0ade7e  jmpr cc_NE,0x0ade94
0ade80  movb RL1,#0x0
0ade82  mov r13,0xf422
0ade86  movb [r13],RL1
0ade88  mov r12,#0x2
0ade8a  mov 0xf428,r12
0ade8e  movb 0xf435,0xff1c
0ade92  rets
0ade94  LAB_0ade94: movb RL1,#0x12
0ade98  movb 0xf435,RL1
0ade9c  rets
*/
