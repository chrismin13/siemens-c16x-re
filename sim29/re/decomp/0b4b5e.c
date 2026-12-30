// imm_can_tx_build_c6 @ 0b4b5e  (38 bytes)

/* Build 8-byte PATS CAN TX frame in 0xF3DF..E6 with opcode 0xC6 (init/ready query) */

void imm_can_tx_build_c6(void)

{
  DAT_00f3df = 0xc6;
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
0b4b5e  movb RL4,#0xc6
0b4b62  movb 0xf3df,RL4
0b4b66  movb 0xf3e0,0xff1c
0b4b6a  movb 0xf3e1,0xff1c
0b4b6e  movb 0xf3e2,0xff1c
0b4b72  movb 0xf3e3,0xff1c
0b4b76  movb 0xf3e4,0xff1c
0b4b7a  movb 0xf3e5,0xff1c
0b4b7e  movb 0xf3e6,0xff1c
0b4b82  rets
*/
