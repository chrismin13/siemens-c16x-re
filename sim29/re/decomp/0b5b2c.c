// imm_tx_timer_arm @ 0b5b2c  (16 bytes)

/* Arm PATS CAN TX scheduler (0xD7F6.2, 0xD7F5=2, 0xFDEC.10) */

void imm_tx_timer_arm(void)

{
  byte bVar1;
  ushort uVar2;
  
  bVar1 = DAT_00d7f6;
  DAT_00d7f6 = bVar1 | 4;
  DAT_00d7f5 = 2;
  uVar2 = v_imm_ctrl_flags;
  v_imm_ctrl_flags = uVar2 | 0x400;
  return;
}


/* ---- disassembly ----
0b5b2c  movb RL4,#0x4
0b5b2e  orb 0xd7f6,RL4
0b5b32  movb RL4,#0x2
0b5b34  movb 0xd7f5,RL4
0b5b38  bset 0xfdec.0xa
0b5b3a  rets
*/
