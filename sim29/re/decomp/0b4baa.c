// imm_can_tx_build_09 @ 0b4baa  (80 bytes)

/* Build PATS CAN TX frame opcode 0x09 (0xFF if R12==0, else key index 0xD7E4 + 3-byte code
   0xD7FB/FA/F9) */

void imm_can_tx_build_09(char param_1)

{
  DAT_00f3df = 9;
  if (param_1 == '\0') {
    DAT_00f3e0 = 0xff;
    DAT_00f3e1 = 0;
    DAT_00f3e2 = 0;
    DAT_00f3e3 = 0;
  }
  else {
    DAT_00f3e0 = DAT_00d7e4;
    DAT_00f3e1 = DAT_00d7fb;
    DAT_00f3e2 = DAT_00d7fa;
    DAT_00f3e3 = DAT_00d7f9;
  }
  DAT_00f3e4 = 0;
  DAT_00f3e5 = 0;
  DAT_00f3e6 = 0;
  return;
}


/* ---- disassembly ----
0b4baa  movb RL4,#0x9
0b4bac  movb 0xf3df,RL4
0b4bb0  movb 0xf3e4,0xff1c
0b4bb4  mov r5,r12
0b4bb6  cmpb RL5,#0x0
0b4bb8  jmpr cc_NE,0x0b4bcc
0b4bba  movb 0xf3e0,0xff1e
0b4bbe  movb 0xf3e1,0xff1c
0b4bc2  movb 0xf3e2,0xff1c
0b4bc6  movb 0xf3e3,0xff1c
0b4bca  jmpr cc_UC,0x0b4bec
0b4bcc  LAB_0b4bcc: movb RL4,0xd7e4
0b4bd0  movb 0xf3e0,RL4
0b4bd4  movb RL5,0xd7fb
0b4bd8  movb 0xf3e1,RL5
0b4bdc  movb RL3,0xd7fa
0b4be0  movb 0xf3e2,RL3
0b4be4  movb RL2,0xd7f9
0b4be8  movb 0xf3e3,RL2
0b4bec  LAB_0b4bec: movb 0xf3e4,0xff1c
0b4bf0  movb 0xf3e5,0xff1c
0b4bf4  movb 0xf3e6,0xff1c
0b4bf8  rets
*/
