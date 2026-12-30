// nvm_eeprom_1s_cb @ 0e9770  (56 bytes)

/* 1 s soft-timer 0 callback (0xF82C, table 0x90840): reloads 0xF82C=60 (60 s) and queues task 0x01
   (nvm_eeprom_verify_task 0e97a8) into Q3 */

void nvm_eeprom_1s_cb(void)

{
  ushort uVar1;
  
  v_swtmr_1s = 0x3c;
  *(undefined1 *)((uint3)DAT_00f435 + 0xf4d6) = 1;
  DAT_00f435 = DAT_00f435 + 1 & 0x1f;
  if (DAT_00f435 == v_sched_q3_head) {
    uVar1 = DAT_00fd96;
    DAT_00fd96 = uVar1 | 0x100;
    v_sched_q3_head = v_sched_q3_head + 1 & 0x1f;
  }
  return;
}


/* ---- disassembly ----
0e9770  mov r4,#0x3c
0e9774  mov 0xf82c,r4
0e9778  movb RL4,#0x1
0e977a  movbz r5,0xf435
0e977e  movb [r5+#0xf4d6],RL4
0e9782  movb RL4,0xf435
0e9786  addb RL4,#0x1
0e9788  andb RL4,#0x1f
0e978c  movb 0xf435,RL4
0e9790  cmpb RL4,0xf434
0e9794  jmpr cc_NE,0x0e97a6
0e9796  bset 0xfd96.0x8
0e9798  movb RL5,0xf434
0e979c  addb RL5,#0x1
0e979e  andb RL5,#0x1f
0e97a2  movb 0xf434,RL5
0e97a6  LAB_0e97a6: rets
*/
