// nvm_eeprom_queue_write @ 0e8e36  (104 bytes)

/* Queues EEPROM block copy index R12 (even=primary, odd=backup) into 5-entry write FIFO 0xF5A0
   (count 0xE3B7, deduplicated) and kicks nvm_eeprom_sm_event(3) 0e97ba */

void nvm_eeprom_queue_write(char param_1)

{
  byte bVar1;
  char cVar2;
  byte bVar3;
  bool bVar4;
  
  bVar1 = v_nvm_wr_q_cnt;
  if (bVar1 < 5) {
    if (bVar1 < 2) {
      bVar1 = v_nvm_wr_q_cnt;
      (&DAT_00f5a0)[bVar1] = param_1;
      cVar2 = v_nvm_wr_q_cnt;
      v_nvm_wr_q_cnt = cVar2 + '\x01';
    }
    else {
      DAT_00e3b8 = 1;
      bVar4 = false;
      while( true ) {
        bVar3 = DAT_00e3b8;
        bVar1 = v_nvm_wr_q_cnt;
        if ((bVar1 <= bVar3) || (bVar4)) break;
        bVar1 = DAT_00e3b8;
        if ((&DAT_00f5a0)[bVar1] == param_1) {
          bVar4 = true;
        }
        else {
          cVar2 = DAT_00e3b8;
          DAT_00e3b8 = cVar2 + '\x01';
        }
      }
      if (!bVar4) {
        bVar1 = v_nvm_wr_q_cnt;
        (&DAT_00f5a0)[bVar1] = param_1;
        cVar2 = v_nvm_wr_q_cnt;
        v_nvm_wr_q_cnt = cVar2 + '\x01';
      }
    }
  }
  nvm_eeprom_sm_event(3);
  return;
}


/* ---- disassembly ----
0e8e36  mov [-r0],r9
0e8e38  mov [-r0],r6
0e8e3a  mov r6,r12
0e8e3c  movb RL4,0xe3b7
0e8e40  cmpb RL4,#0x5
0e8e42  jmpr cc_NC,0x0e8e92
0e8e44  cmpb RL4,#0x1
0e8e46  jmpr cc_ULE,0x0e8e86
0e8e48  movb RL5,#0x1
0e8e4a  movb 0xe3b8,RL5
0e8e4e  bclr r9.0x0
0e8e50  jmpr cc_UC,0x0e8e66
0e8e52  LAB_0e8e52: movbz r4,0xe3b8
0e8e56  movb RL5,[r4+#0xf5a0]
0e8e5a  cmpb RL5,RL6
0e8e5c  jmpr cc_NE,0x0e8e62
0e8e5e  bset r9.0x0
0e8e60  jmpr cc_UC,0x0e8e66
0e8e62  LAB_0e8e62: subb 0xe3b8,0xff1e
0e8e66  LAB_0e8e66: movb RL4,0xe3b8
0e8e6a  cmpb RL4,0xe3b7
0e8e6e  jmpr cc_NC,0x0e8e74
0e8e70  jnb r9.0x0,0x0e8e52
0e8e74  LAB_0e8e74: jb r9.0x0,0x0e8e92
0e8e78  movbz r4,0xe3b7
0e8e7c  movb [r4+#0xf5a0],RL6
0e8e80  subb 0xe3b7,0xff1e
0e8e84  jmpr cc_UC,0x0e8e92
0e8e86  LAB_0e8e86: movbz r4,0xe3b7
0e8e8a  movb [r4+#0xf5a0],RL6
0e8e8e  subb 0xe3b7,0xff1e
0e8e92  LAB_0e8e92: mov r12,#0x3
0e8e94  calls 0x0e97ba
0e8e98  mov r6,[r0+]
0e8e9a  mov r9,[r0+]
0e8e9c  rets
*/
