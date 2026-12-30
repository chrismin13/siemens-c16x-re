// imm_auth_reset @ 0b5708  (102 bytes)

/* Reset PATS auth flags for new key cycle (0xE7A9=1, timeout 0xD7EF=0xF1955, arm fuel cut 0xFDFE.4
   if paired 0xD7D0==1) */

void imm_auth_reset(void)

{
  char cVar1;
  ushort uVar2;
  undefined2 uVar3;
  ushort uVar4;
  
  sys_triple8_write(0xe7a9,0xe7aa,0xe7ab,1);
  DAT_00d7ef = DAT_0f1955;
  uVar2 = v_imm_ctrl_flags;
  v_imm_ctrl_flags = uVar2 & 0xffdf;
  uVar2 = v_imm_ctrl_flags;
  v_imm_ctrl_flags = uVar2 & 0xffbf;
  uVar2 = v_imm_ctrl_flags;
  v_imm_ctrl_flags = uVar2 & 0xff7f;
  uVar2 = v_imm_ctrl_flags;
  v_imm_ctrl_flags = uVar2 & 0xfeff;
  uVar2 = v_imm_ctrl_flags;
  v_imm_ctrl_flags = uVar2 & 0xfdff;
  uVar2 = v_imm_sec_flags;
  if ((uVar2 & 0x40) == 0) {
    cVar1 = v_imm_paired_nvm;
    if (cVar1 == '\x01') {
      sys_kl15_off_run_flags();
      uVar2 = v_imm_sec_flags;
      v_imm_sec_flags = uVar2 | 0x10;
      DAT_00e7ae = 2;
      DAT_00e7af = 3;
      uVar3 = v_imm_ctrl_flags;
      uVar2 = DAT_00fdaa;
      uVar4 = v_imm_ctrl_flags;
      v_imm_ctrl_flags = uVar4 & 0xffef | ((uVar2 & 0x2000) >> 0xd) << 4;
    }
    else {
      sys_kl15_on_run_flags();
      uVar2 = v_imm_sec_flags;
      v_imm_sec_flags = uVar2 & 0xffef;
      DAT_00e7ae = 1;
      DAT_00e7af = 2;
      uVar2 = v_imm_ctrl_flags;
      v_imm_ctrl_flags = uVar2 | 0x10;
    }
  }
  v_imm_state = 0;
  imm_tx_timer_arm();
  return;
}


/* ---- disassembly ----
0b5708  mov r12,#0xe7a9
0b570c  mov r13,#0xe7aa
0b5710  mov r14,#0xe7ab
0b5714  mov r15,#0x1
0b5716  calls 0x09aab2
0b571a  movb RL4,0x1955
0b571e  movb 0xd7ef,RL4
0b5722  bclr 0xfdec.0x5
0b5724  bclr 0xfdec.0x6
0b5726  bclr 0xfdec.0x7
0b5728  bclr 0xfdec.0x8
0b572a  bclr 0xfdec.0x9
0b572c  jb 0xfdfe.0x6,0x0b5764
0b5730  movb RL5,0xd7d0
0b5734  cmpb RL5,#0x1
0b5736  jmpr cc_EQ,0x0b574e
0b5738  calls 0x09a69e
0b573c  bclr 0xfdfe.0x4
0b573e  movb RL4,#0x1
0b5740  movb 0xe7ae,RL4
0b5744  movb RL5,#0x2
0b5746  movb 0xe7af,RL5
0b574a  bset 0xfdec.0x4
0b574c  jmpr cc_UC,0x0b5764
0b574e  LAB_0b574e: calls 0x09a690
0b5752  bset 0xfdfe.0x4
0b5754  movb RL4,#0x2
0b5756  movb 0xe7ae,RL4
0b575a  movb RL5,#0x3
0b575c  movb 0xe7af,RL5
0b5760  bmov 0xfdec.0x4,0xfdaa.0xd
0b5764  LAB_0b5764: movb 0xd7f4,0xff1c
0b5768  calls 0x0b5b2c
0b576c  rets
*/
