// nvm_eeprom_5ms_cb @ 0e96fe  (108 bytes)

/* 5 ms soft-timer 1 callback (0xF7CC, table 0x9077A): queues task 0x00 (if 0xFD90.2 write-wait) or
   task 0x02 (nvm_eeprom_task) into Q3 and reloads 0xF7CC=60 (300 ms) */

void nvm_eeprom_5ms_cb(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd90;
  if ((uVar1 & 4) == 0) {
    *(undefined1 *)((uint3)DAT_00f435 + 0xf4d6) = 2;
    DAT_00f435 = DAT_00f435 + 1 & 0x1f;
    if (DAT_00f435 == v_sched_q3_head) {
      uVar1 = DAT_00fd96;
      DAT_00fd96 = uVar1 | 0x100;
      v_sched_q3_head = v_sched_q3_head + 1 & 0x1f;
    }
  }
  else {
    *(undefined1 *)((uint3)DAT_00f435 + 0xf4d6) = 0;
    DAT_00f435 = DAT_00f435 + 1 & 0x1f;
    if (DAT_00f435 == v_sched_q3_head) {
      uVar1 = DAT_00fd96;
      DAT_00fd96 = uVar1 | 0x100;
      v_sched_q3_head = v_sched_q3_head + 1 & 0x1f;
    }
  }
  DAT_00f7cc = 0x3c;
  return;
}


/* ---- disassembly ----
0e96fe  jnb 0xfd90.0x2,0x0e9732
0e9702  movb RL4,#0x0
0e9704  movbz r5,0xf435
0e9708  movb [r5+#0xf4d6],RL4
0e970c  movb RL4,0xf435
0e9710  addb RL4,#0x1
0e9712  andb RL4,#0x1f
0e9716  movb 0xf435,RL4
0e971a  cmpb RL4,0xf434
0e971e  jmpr cc_NE,0x0e9760
0e9720  bset 0xfd96.0x8
0e9722  movb RL5,0xf434
0e9726  addb RL5,#0x1
0e9728  andb RL5,#0x1f
0e972c  movb 0xf434,RL5
0e9730  jmpr cc_UC,0x0e9760
0e9732  LAB_0e9732: movb RL4,#0x2
0e9734  movbz r5,0xf435
0e9738  movb [r5+#0xf4d6],RL4
0e973c  movb RL4,0xf435
0e9740  addb RL4,#0x1
0e9742  andb RL4,#0x1f
0e9746  movb 0xf435,RL4
0e974a  cmpb RL4,0xf434
0e974e  jmpr cc_NE,0x0e9760
0e9750  bset 0xfd96.0x8
0e9752  movb RL5,0xf434
0e9756  addb RL5,#0x1
0e9758  andb RL5,#0x1f
0e975c  movb 0xf434,RL5
0e9760  LAB_0e9760: mov r4,#0x3c
0e9764  mov 0xf7cc,r4
0e9768  rets
*/
