// imm_can_tx_build_01 @ 0b4c6a  (40 bytes)

/* Build PATS CAN TX frame opcode 0x01 (auth fail status + reason 0xD7FC) */

void imm_can_tx_build_01(void)

{
  DAT_00f3df = 1;
  DAT_00f3e0 = v_imm_status_code;
  DAT_00f3e1 = 0;
  DAT_00f3e2 = 0;
  DAT_00f3e3 = 0;
  DAT_00f3e4 = 0;
  DAT_00f3e5 = 0;
  DAT_00f3e6 = 0;
  return;
}


/* ---- disassembly ----
0b4c6a  movb RL4,#0x1
0b4c6c  movb 0xf3df,RL4
0b4c70  movb RL5,0xd7fc
0b4c74  movb 0xf3e0,RL5
0b4c78  movb 0xf3e1,0xff1c
0b4c7c  movb 0xf3e2,0xff1c
0b4c80  movb 0xf3e3,0xff1c
0b4c84  movb 0xf3e4,0xff1c
0b4c88  movb 0xf3e5,0xff1c
0b4c8c  movb 0xf3e6,0xff1c
0b4c90  rets
*/
