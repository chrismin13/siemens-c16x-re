// imm_can_tx_build_81 @ 0b4c40  (42 bytes)

/* Build PATS CAN TX frame opcode 0x81 (auth pass status + reason 0xD7FC) */

void imm_can_tx_build_81(void)

{
  DAT_00f3df = 0x81;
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
0b4c40  movb RL4,#0x81
0b4c44  movb 0xf3df,RL4
0b4c48  movb RL5,0xd7fc
0b4c4c  movb 0xf3e0,RL5
0b4c50  movb 0xf3e1,0xff1c
0b4c54  movb 0xf3e2,0xff1c
0b4c58  movb 0xf3e3,0xff1c
0b4c5c  movb 0xf3e4,0xff1c
0b4c60  movb 0xf3e5,0xff1c
0b4c64  movb 0xf3e6,0xff1c
0b4c68  rets
*/
