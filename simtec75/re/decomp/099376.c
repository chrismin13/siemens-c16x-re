// can_isotp_send_fc @ 099376  (82 bytes)

/* send ISO-TP flow control 0x30 00 02 (BS=0, STmin=2 ms, pad 0x55), id from 0x933B2, arm N_Cr timer
   F606=0x65 */

void can_isotp_send_fc(void)

{
  byte bVar1;
  
  DAT_00f8f3 = 0x30;
  DAT_00f8f4 = 0;
  DAT_00f8f5 = 2;
  bVar1 = 3;
  do {
    (&DAT_00f8f3)[bVar1] = 0x55;
    bVar1 = bVar1 + 1;
  } while (bVar1 < 8);
  DAT_00f8f2 = 8;
  DAT_00f8ee = 0x2a;
  DAT_00f8f0 = DAT_0933b2;
  DAT_00f414 = 0;
  v_isotp_timer = 0x65;
  can_drv_process(0xf8ee);
  return;
}


/* ---- disassembly ----
099376  movb RL1,#0x30
09937a  movb 0xf8f3,RL1
09937e  movb 0xf8f4,0xff1c
099382  movb RL2,#0x2
099384  movb 0xf8f5,RL2
099388  movb RL1,#0x3
09938a  LAB_09938a: movb RL2,#0x55
09938e  movbz r12,RL1
099390  movb [r12+#0xf8f3],RL2
099394  addb RL1,#0x1
099396  cmpb RL1,#0x8
09939a  jmpr cc_C,0x09938a
09939c  movb RL1,#0x8
09939e  movb 0xf8f2,RL1
0993a2  movb RL3,#0x2a
0993a6  movb 0xf8ee,RL3
0993aa  mov r12,0xb3b2
0993ae  mov 0xf8f0,r12
0993b2  mov 0xf414,0xff1c
0993b6  mov r13,#0x65
0993ba  mov 0xf606,r13
0993be  mov r12,#0xf8ee
0993c2  calls 0x098d26
0993c6  rets
*/
