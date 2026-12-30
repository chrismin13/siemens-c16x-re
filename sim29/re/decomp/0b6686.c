// imm_limp_keyon_allow @ 0b6686  (82 bytes)

/* Key-on limp-restart allowance (0xFDFE.5 active): increment restart count 0xD7FF, temporarily
   clear fuel cut 0xFDFE.4, restart auth */

void imm_limp_keyon_allow(void)

{
  char cVar1;
  byte bVar2;
  ushort uVar3;
  
  cVar1 = v_imm_paired_nvm;
  if (cVar1 == '\x01') {
    cVar1 = DAT_00d7ff;
    DAT_00d7ff = cVar1 + '\x01';
  }
  uVar3 = v_imm_sec_flags;
  v_imm_sec_flags = uVar3 | 8;
  DAT_00e7ac = 2;
  DAT_00e7ad = 3;
  uVar3 = v_imm_ctrl_flags;
  v_imm_ctrl_flags = uVar3 | 0x10;
  sys_kl15_on_run_flags();
  uVar3 = v_imm_sec_flags;
  v_imm_sec_flags = uVar3 & 0xffef;
  DAT_00e7ae = 1;
  DAT_00e7af = 2;
  DAT_00d7ef = DAT_0f1955;
  uVar3 = v_imm_ctrl_flags;
  v_imm_ctrl_flags = uVar3 & 0xfdff;
  bVar2 = DAT_00d7f6;
  DAT_00d7f6 = bVar2 & 0x7f;
  DAT_00d7fe = DAT_0f1a9e;
  v_imm_state = 0;
  imm_tx_timer_arm();
  return;
}


/* ---- disassembly ----
0b6686  movb RL4,0xd7d0
0b668a  cmpb RL4,#0x1
0b668c  jmpr cc_NE,0x0b6692
0b668e  subb 0xd7ff,0xff1e
0b6692  LAB_0b6692: bset 0xfdfe.0x3
0b6694  movb RL4,#0x2
0b6696  movb 0xe7ac,RL4
0b669a  movb RL5,#0x3
0b669c  movb 0xe7ad,RL5
0b66a0  bset 0xfdec.0x4
0b66a2  calls 0x09a69e
0b66a6  bclr 0xfdfe.0x4
0b66a8  movb RL4,#0x1
0b66aa  movb 0xe7ae,RL4
0b66ae  movb RL5,#0x2
0b66b0  movb 0xe7af,RL5
0b66b4  movb RL3,0x1955
0b66b8  movb 0xd7ef,RL3
0b66bc  bclr 0xfdec.0x9
0b66be  movb RL2,#0x7f
0b66c2  andb 0xd7f6,RL2
0b66c6  movb RL1,0x1a9e
0b66ca  movb 0xd7fe,RL1
0b66ce  movb 0xd7f4,0xff1c
0b66d2  calls 0x0b5b2c
0b66d6  rets
*/
