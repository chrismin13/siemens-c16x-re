// imm_1min_wait_timer @ 0b56b6  (82 bytes)

/* 1 min decrement of PATS security wait timer 0xD7E7 (0xD7F8.5); transitions 0xD7DD & saves to NVM
   on expiry */

void imm_1min_wait_timer(void)

{
  undefined1 uVar1;
  char cVar2;
  byte bVar3;
  ushort uVar4;
  undefined1 auStack_2 [2];
  
  bVar3 = DAT_00d7f8;
  if ((bVar3 & 0x20) == 0x20) {
    cVar2 = DAT_00d7e7;
    DAT_00d7e7 = cVar2 + -1;
    cVar2 = DAT_00d7e7;
    if (cVar2 == '\0') {
      bVar3 = DAT_00d7f8;
      DAT_00d7f8 = bVar3 & 0xdf;
      uVar1 = DAT_00d7de;
      DAT_00d7e7 = uVar1;
      nvm_eeprom_write_field(0xd7dd,auStack_2,1);
      uVar4 = v_imm_ctrl_flags;
      v_imm_ctrl_flags = uVar4 & 0xfffd;
      bVar3 = DAT_00d7f7;
      DAT_00d7f7 = bVar3 | 2;
      uVar4 = DAT_00fdaa;
      if ((uVar4 & 0x4000) == 0) {
        imm_lockout_arm();
      }
    }
  }
  return;
}


/* ---- disassembly ----
0b56b6  sub r0,#0x2
0b56b8  movbz r4,0xd7f8
0b56bc  and r4,#0x20
0b56c0  cmp r4,#0x20
0b56c4  jmpr cc_NE,0x0b5704
0b56c6  addb 0xd7e7,0xff1e
0b56ca  movb RL4,0xd7e7
0b56ce  cmpb RL4,#0x0
0b56d0  jmpr cc_UGT,0x0b5704
0b56d2  movb RL5,#0xdf
0b56d6  andb 0xd7f8,RL5
0b56da  movb RL3,0xd7de
0b56de  movb 0xd7e7,RL3
0b56e2  movb RL4,#0xaa
0b56e6  movb [r0],RL4
0b56e8  mov r12,#0xd7dd
0b56ec  mov r13,r0
0b56ee  mov r14,#0x1
0b56f0  calls 0x09aad2
0b56f4  bclr 0xfdec.0x1
0b56f6  movb RL4,#0x2
0b56f8  orb 0xd7f7,RL4
0b56fc  jb 0xfdaa.0xe,0x0b5704
0b5700  calls 0x0b5404
0b5704  LAB_0b5704: add r0,#0x2
0b5706  rets
*/
