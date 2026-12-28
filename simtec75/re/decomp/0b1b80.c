// imm_tx_480 @ 0b1b80  (108 bytes)

/* task 0x55: CAN id 0x480 (object 17) = counter 0xCCEC(2) 0xCC9E 0xCC9D + 4-byte challenge
   0xCCBD..0xCCC0 */

void imm_tx_480(void)

{
  v_can_tx_buf = (undefined1)((ushort)DAT_00ccec >> 8);
  DAT_00d125 = (undefined1)DAT_00ccec;
  DAT_00d126 = DAT_00cc9e;
  DAT_00d127 = DAT_00cc9d;
  DAT_00d128 = v_imm_challenge;
  DAT_00d129 = DAT_00ccbe;
  DAT_00d12a = DAT_00ccbf;
  DAT_00d12b = DAT_00ccc0;
  DAT_00d120 = 0x18;
  DAT_00d123 = DAT_093387;
  DAT_00d122 = 0x11;
  can_api_request(0xd120);
  return;
}


/* ---- disassembly ----
0b1b80  mov r12,0xccec
0b1b84  shr r12,#0x8
0b1b86  mov r1,r12
0b1b88  movb 0xd124,RL1
0b1b8c  mov r12,0xccec
0b1b90  and r12,#0xff
0b1b94  mov r2,r12
0b1b96  movb 0xd125,RL2
0b1b9a  movb RL3,0xcc9e
0b1b9e  movb 0xd126,RL3
0b1ba2  movb RL4,0xcc9d
0b1ba6  movb 0xd127,RL4
0b1baa  movb RL5,0xccbd
0b1bae  movb 0xd128,RL5
0b1bb2  movb RL1,0xccbe
0b1bb6  movb 0xd129,RL1
0b1bba  movb RL1,0xccbf
0b1bbe  movb 0xd12a,RL1
0b1bc2  movb RL1,0xccc0
0b1bc6  movb 0xd12b,RL1
0b1bca  movb RL1,#0x18
0b1bce  movb 0xd120,RL1
0b1bd2  movb RL1,0xb387
0b1bd6  movb 0xd123,RL1
0b1bda  movb RL1,#0x11
0b1bde  movb 0xd122,RL1
0b1be2  mov r12,#0xd120
0b1be6  calls 0x0981f2
0b1bea  rets
*/
