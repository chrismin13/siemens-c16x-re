// diag_send_60 @ 0ade48  (48 bytes)

/* send single-byte positive response 0x60 */

void diag_send_60(void)

{
  *(undefined1 *)((uint3)(v_isotp_buf_ptr & 0x3fff) + 0x70000) = 0x60;
  DAT_00f410 = 1;
  DAT_00d120 = 0x19;
  DAT_00d122 = 0x13;
  v_isotp_txstate = 3;
  can_api_request(0xd120);
  return;
}


/* ---- disassembly ----
0ade48  movb RL1,#0x60
0ade4c  mov r12,0xf40c
0ade50  movb [r12],RL1
0ade52  mov r12,#0x1
0ade54  mov 0xf410,r12
0ade58  movb RL2,#0x19
0ade5c  movb 0xd120,RL2
0ade60  movb RL3,#0x13
0ade64  movb 0xd122,RL3
0ade68  mov r13,#0x3
0ade6a  mov 0xf3fa,r13
0ade6e  mov r12,#0xd120
0ade72  calls 0x0981f2
0ade76  rets
*/
