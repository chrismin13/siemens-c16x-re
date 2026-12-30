// imm_reverify_send @ 0b5be2  (44 bytes)

/* Arm re-verify response window 0xD7FD = 0xF1969 (0xD7F7.0) and send CAN 0xC8 (0b4b84) on obj 0x18
    */

void imm_reverify_send(void)

{
  char cVar1;
  byte bVar2;
  
  DAT_00d7fd = DAT_0f1969;
  bVar2 = DAT_00d7f7;
  DAT_00d7f7 = bVar2 | 1;
  bVar2 = DAT_00d7f8;
  DAT_00d7f8 = bVar2 & 0xfb;
  cVar1 = v_imm_paired_nvm;
  if (cVar1 == '\x01') {
    imm_can_tx_build_c8();
    can_tx_send_frame(0x18);
  }
  return;
}


/* ---- disassembly ----
0b5be2  movb RL4,0x1969
0b5be6  movb 0xd7fd,RL4
0b5bea  movb RL5,#0x1
0b5bec  orb 0xd7f7,RL5
0b5bf0  movb RL3,#0xfb
0b5bf4  andb 0xd7f8,RL3
0b5bf8  movb RL2,0xd7d0
0b5bfc  cmpb RL2,#0x1
0b5bfe  jmpr cc_NE,0x0b5c0c
0b5c00  calls 0x0b4b84
0b5c04  mov r12,#0x18
0b5c08  calls 0x0a4ecc
0b5c0c  LAB_0b5c0c: rets
*/
