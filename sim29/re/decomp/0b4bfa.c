// imm_can_tx_build_07 @ 0b4bfa  (70 bytes)

/* Build PATS CAN TX frame opcode 0x07 containing 32-bit big-endian challenge (R13:R12) */

void imm_can_tx_build_07(undefined2 param_1,undefined2 param_2)

{
  DAT_00f3df = 7;
  DAT_00f3e0 = (char)((ushort)param_2 >> 8);
  DAT_00f3e1 = (char)param_2;
  DAT_00f3e2 = (char)((ushort)param_1 >> 8);
  DAT_00f3e3 = (char)param_1;
  DAT_00f3e4 = 0;
  DAT_00f3e5 = 0;
  DAT_00f3e6 = 0;
  return;
}


/* ---- disassembly ----
0b4bfa  movb RL4,#0x7
0b4bfc  movb 0xf3df,RL4
0b4c00  mov r4,r12
0b4c02  mov r5,r13
0b4c04  mov r4,r5
0b4c06  shr r4,#0x8
0b4c08  mov r5,0xff1c
0b4c0c  movb 0xf3e0,RL4
0b4c10  mov r4,r12
0b4c12  mov r5,r13
0b4c14  mov r4,r5
0b4c16  mov r5,0xff1c
0b4c1a  movb 0xf3e1,RL4
0b4c1e  mov r4,r12
0b4c20  mov r5,r13
0b4c22  movb RL4,RH4
0b4c24  movb RH4,RL5
0b4c26  shr r5,#0x8
0b4c28  movb 0xf3e2,RL4
0b4c2c  mov r5,r12
0b4c2e  movb 0xf3e3,RL5
0b4c32  movb 0xf3e4,0xff1c
0b4c36  movb 0xf3e5,0xff1c
0b4c3a  movb 0xf3e6,0xff1c
0b4c3e  rets
*/
