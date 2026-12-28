// diag_3b_did63 @ 0b831a  (34 bytes)

/* Tester write $3B 63: writes immobiliser data (0b1ed6), but only when boot word 0x03D22 is 0xA8A8.
   Refused on this car with NRC 0x31 (the word is 0) */

void diag_3b_did63(void)

{
  if (DAT_003d22 != -0x5758) {
    v_diag_nrc = 0x31;
    return;
  }
  imm_load_secret_block(v_diag_req_ptr);
  return;
}


/* ---- disassembly ----
0b831a  extp 0x0, #0x1
0b831e  mov r12,0x3d22
0b8322  cmp r12,#0xa8a8
0b8326  jmpr cc_NE,0x0b8332
0b8328  mov r12,0xf422
0b832c  calls 0x0b1ed6
0b8330  rets
0b8332  LAB_0b8332: movb RL1,#0x31
0b8336  movb 0xf435,RL1
0b833a  rets
*/
