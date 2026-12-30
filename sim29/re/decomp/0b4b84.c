// imm_can_tx_build_c8 @ 0b4b84  (38 bytes)

/* Build 8-byte PATS CAN TX frame in 0xF3DF..E6 with opcode 0xC8 (running re-verify request) */

void imm_can_tx_build_c8(void)

{
  DAT_00f3df = 200;
  DAT_00f3e0 = 0;
  DAT_00f3e1 = 0;
  DAT_00f3e2 = 0;
  DAT_00f3e3 = 0;
  DAT_00f3e4 = 0;
  DAT_00f3e5 = 0;
  DAT_00f3e6 = 0;
  return;
}


/* ---- disassembly ----
0b4b84  movb RL4,#0xc8
0b4b88  movb 0xf3df,RL4
0b4b8c  movb 0xf3e0,0xff1c
0b4b90  movb 0xf3e1,0xff1c
0b4b94  movb 0xf3e2,0xff1c
0b4b98  movb 0xf3e3,0xff1c
0b4b9c  movb 0xf3e4,0xff1c
0b4ba0  movb 0xf3e5,0xff1c
0b4ba4  movb 0xf3e6,0xff1c
0b4ba8  rets
*/
