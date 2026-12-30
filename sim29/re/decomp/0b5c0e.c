// imm_state_pass_enter @ 0b5c0e  (58 bytes)

/* Enter PATS state 3 (auth passed): clear 0xFDFE.6, arm TX 0xFDEC.10, start 10 s limp counter if
   0xFDFE.5 active */

void imm_state_pass_enter(void)

{
  byte bVar1;
  ushort uVar2;
  
  v_imm_state = 3;
  uVar2 = v_imm_sec_flags;
  v_imm_sec_flags = uVar2 & 0xffbf;
  DAT_00e7b2 = 1;
  DAT_00e7b3 = 2;
  DAT_00d7f5 = 2;
  uVar2 = v_imm_ctrl_flags;
  v_imm_ctrl_flags = uVar2 | 0x400;
  bVar1 = DAT_00d7f6;
  DAT_00d7f6 = bVar1 | 1;
  uVar2 = v_imm_sec_flags;
  if ((char)((uVar2 & 0x20) >> 5) == '\x01') {
    bVar1 = DAT_00d7f8;
    DAT_00d7f8 = bVar1 | 8;
    DAT_00d7ee = 10;
  }
  return;
}


/* ---- disassembly ----
0b5c0e  movb RL4,#0x3
0b5c10  movb 0xd7f4,RL4
0b5c14  bclr 0xfdfe.0x6
0b5c16  movb RL5,#0x1
0b5c18  movb 0xe7b2,RL5
0b5c1c  movb RL3,#0x2
0b5c1e  movb 0xe7b3,RL3
0b5c22  movb RL2,#0x2
0b5c24  movb 0xd7f5,RL2
0b5c28  bset 0xfdec.0xa
0b5c2a  movb RL1,#0x1
0b5c2c  orb 0xd7f6,RL1
0b5c30  movb RL4,#0x0
0b5c32  bmov r4.0x0,0xfdfe.0x5
0b5c36  cmpb RL4,#0x1
0b5c38  jmpr cc_NE,0x0b5c46
0b5c3a  movb RL4,#0x8
0b5c3c  orb 0xd7f8,RL4
0b5c40  movb RL4,#0xa
0b5c42  movb 0xd7ee,RL4
0b5c46  LAB_0b5c46: rets
*/
