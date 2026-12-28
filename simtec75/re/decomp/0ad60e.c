// diag_send_response @ 0ad60e  (86 bytes)

/* hand response 0xF424/0xF428 to ISO-TP (0xD120 code 0x19); suppressed when 0xFD02.6 */

void diag_send_response(void)

{
  v_isotp_buf_ptr = DAT_00f424 + -1;
  DAT_00f40a = v_diag_req_ptr + -1;
  DAT_00f410 = v_diag_len;
  DAT_00f40e = DAT_00f426;
  if ((DAT_00fd02 & 0x40) == 0) {
    DAT_00d120 = 0x19;
    DAT_00d122 = 0x13;
    can_api_request(0xd120);
    return;
  }
  DAT_00fd02 = DAT_00fd02 & 0xffbf;
  v_isotp_txstate = 0;
  DAT_00f424 = v_diag_req_ptr;
  v_isotp_buf_ptr = DAT_00f40a;
  return;
}


/* ---- disassembly ----
0ad60e  mov r12,0xf424
0ad612  sub r12,#0x1
0ad614  mov 0xf40c,r12
0ad618  mov r13,0xf422
0ad61c  sub r13,#0x1
0ad61e  mov 0xf40a,r13
0ad622  mov r14,0xf428
0ad626  mov 0xf410,r14
0ad62a  mov r15,0xf426
0ad62e  mov 0xf40e,r15
0ad632  jnb 0xfd02.0x6,0x0ad64a
0ad636  bclr 0xfd02.0x6
0ad638  mov 0xf3fa,0xff1c
0ad63c  mov r1,0xf422
0ad640  mov 0xf424,r1
0ad644  mov 0xf40c,r13
0ad648  rets
0ad64a  LAB_0ad64a: movb RL1,#0x19
0ad64e  movb 0xd120,RL1
0ad652  movb RL2,#0x13
0ad656  movb 0xd122,RL2
0ad65a  mov r12,#0xd120
0ad65e  calls 0x0981f2
0ad662  rets
*/
