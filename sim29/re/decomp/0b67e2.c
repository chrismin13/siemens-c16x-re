// imm_reverify_timeout @ 0b67e2  (124 bytes)

/* 1 s decrement of 0xD7FD; on expiry in state 3, assert fuel cut 0xFDFE.4 or trigger re-verify
   0b5be2 */

void imm_reverify_timeout(void)

{
  char cVar1;
  byte bVar2;
  ushort uVar3;
  
  cVar1 = DAT_00d7fd;
  DAT_00d7fd = cVar1 + -1;
  cVar1 = DAT_00d7fd;
  if (cVar1 == '\0') {
    bVar2 = DAT_00d7f7;
    DAT_00d7f7 = bVar2 & 0xfe;
    bVar2 = DAT_00d7f8;
    DAT_00d7f8 = bVar2 & 0xfb;
    cVar1 = v_imm_state;
    if (cVar1 == '\x03') {
      uVar3 = v_imm_ctrl_flags;
      v_imm_ctrl_flags = uVar3 | 0x200;
      uVar3 = v_imm_sec_flags;
      if ((uVar3 & 0x40) == 0) {
        sys_kl15_off_run_flags();
        uVar3 = v_imm_sec_flags;
        v_imm_sec_flags = uVar3 | 0x10;
        DAT_00e7ae = 2;
        DAT_00e7af = 3;
        uVar3 = v_imm_sec_flags;
        v_imm_sec_flags = uVar3 & 0xfff7;
        DAT_00e7ac = 1;
        DAT_00e7ad = 2;
      }
      uVar3 = v_imm_ctrl_flags;
      if ((uVar3 & 0x2000) == 0) {
        uVar3 = v_imm_ctrl_flags;
        v_imm_ctrl_flags = uVar3 | 0x2000;
      }
      uVar3 = v_imm_ctrl_flags;
      v_imm_ctrl_flags = uVar3 & 0xfbff;
      sys_triple8_write(0xe7a9,0xe7aa,0xe7ab,1);
      v_imm_state = 4;
      imm_reverify_send();
      return;
    }
    if (cVar1 == '\x04') {
      imm_reverify_send();
    }
  }
  return;
}


/* ---- disassembly ----
0b67e2  addb 0xd7fd,0xff1e
0b67e6  movb RL4,0xd7fd
0b67ea  cmpb RL4,#0x0
0b67ec  jmpr cc_UGT,0x0b685c
0b67ee  movb RL5,#0xfe
0b67f2  andb 0xd7f7,RL5
0b67f6  movb RL3,#0xfb
0b67fa  andb 0xd7f8,RL3
0b67fe  movb RL2,0xd7f4
0b6802  cmpb RL2,#0x3
0b6804  jmpr cc_EQ,0x0b680c
0b6806  cmpb RL2,#0x4
0b6808  jmpr cc_EQ,0x0b6858
0b680a  jmpr cc_UC,0x0b685c
0b680c  LAB_0b680c: bset 0xfdec.0x9
0b680e  jb 0xfdfe.0x6,0x0b6832
0b6812  calls 0x09a690
0b6816  bset 0xfdfe.0x4
0b6818  movb RL4,#0x2
0b681a  movb 0xe7ae,RL4
0b681e  movb RL5,#0x3
0b6820  movb 0xe7af,RL5
0b6824  bclr 0xfdfe.0x3
0b6826  movb RL3,#0x1
0b6828  movb 0xe7ac,RL3
0b682c  movb RL2,#0x2
0b682e  movb 0xe7ad,RL2
0b6832  LAB_0b6832: jb 0xfdec.0xd,0x0b6838
0b6836  bset 0xfdec.0xd
0b6838  LAB_0b6838: bclr 0xfdec.0xa
0b683a  mov r12,#0xe7a9
0b683e  mov r13,#0xe7aa
0b6842  mov r14,#0xe7ab
0b6846  mov r15,#0x1
0b6848  calls 0x09aab2
0b684c  movb RL4,#0x4
0b684e  movb 0xd7f4,RL4
0b6852  calls 0x0b5be2
0b6856  rets
0b6858  LAB_0b6858: calls 0x0b5be2
0b685c  LAB_0b685c: rets
*/
