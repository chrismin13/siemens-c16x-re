// nvm_eeprom_sm_event @ 0e97ba  (200 bytes)

/* EEPROM state-machine event trigger: R12=0 stop (state 0), 1 start (state 2/3, arm 60 s verify
   timer), 3 start pending write, 8 start background verify */

void nvm_eeprom_sm_event(short param_1)

{
  short sVar1;
  char cVar2;
  ushort uVar3;
  
  if (param_1 == 0) {
    v_nvm_state = 0;
  }
  else if (param_1 == 1) {
    cVar2 = v_nvm_wr_q_cnt;
    if (cVar2 == '\0') {
      v_nvm_state = 2;
    }
    else {
      v_nvm_state = 3;
      nvm_eeprom_task(1);
    }
    v_swtmr_1s = 0x3c;
  }
  else if (param_1 == 3) {
    sVar1 = v_nvm_state;
    if ((sVar1 == 2) && (cVar2 = v_nvm_wr_q_cnt, cVar2 != '\0')) {
      v_nvm_state = 3;
      nvm_eeprom_task(3);
    }
    else {
      sVar1 = v_nvm_state;
      if ((sVar1 == 8) || (sVar1 == 9)) {
        v_nvm_state = 3;
        *(undefined1 *)((uint3)DAT_00f435 + 0xf4d6) = 2;
        DAT_00f435 = DAT_00f435 + 1 & 0x1f;
        if (DAT_00f435 == v_sched_q3_head) {
          uVar3 = DAT_00fd96;
          DAT_00fd96 = uVar3 | 0x100;
          v_sched_q3_head = v_sched_q3_head + 1 & 0x1f;
        }
        DAT_00f7cc = 0x3c;
      }
    }
  }
  else if (((param_1 == 8) && (sVar1 = v_nvm_state, sVar1 == 2)) &&
          (cVar2 = v_nvm_wr_q_cnt, cVar2 == '\0')) {
    v_nvm_state = 8;
    nvm_eeprom_task(8);
  }
  return;
}


/* ---- disassembly ----
0e97ba  mov [-r0],r12
0e97bc  cmp r12,#0x0
0e97be  jmpr cc_EQ,0x0e987a
0e97c0  cmp r12,#0x1
0e97c2  jmpr cc_EQ,0x0e97d0
0e97c4  cmp r12,#0x3
0e97c6  jmpr cc_EQ,0x0e97f4
0e97c8  cmp r12,#0x8
0e97cc  jmpr cc_EQ,0x0e985e
0e97ce  jmpr cc_UC,0x0e987e
0e97d0  LAB_0e97d0: movb RL4,0xe3b7
0e97d4  cmpb RL4,#0x0
0e97d6  jmpr cc_EQ,0x0e97e4
0e97d8  mov r4,#0x3
0e97da  mov 0xd4aa,r4
0e97de  calls 0x0e8e9e
0e97e2  jmpr cc_UC,0x0e97ea
0e97e4  LAB_0e97e4: mov r4,#0x2
0e97e6  mov 0xd4aa,r4
0e97ea  LAB_0e97ea: mov r4,#0x3c
0e97ee  mov 0xf82c,r4
0e97f2  jmpr cc_UC,0x0e987e
0e97f4  LAB_0e97f4: mov r4,0xd4aa
0e97f8  cmp r4,#0x2
0e97fa  jmpr cc_NE,0x0e9810
0e97fc  movb RL4,0xe3b7
0e9800  cmpb RL4,#0x0
0e9802  jmpr cc_EQ,0x0e9810
0e9804  mov r4,#0x3
0e9806  mov 0xd4aa,r4
0e980a  calls 0x0e8e9e
0e980e  jmpr cc_UC,0x0e987e
0e9810  LAB_0e9810: mov r4,0xd4aa
0e9814  cmp r4,#0x8
0e9818  jmpr cc_EQ,0x0e9820
0e981a  cmp r4,#0x9
0e981e  jmpr cc_NE,0x0e987e
0e9820  LAB_0e9820: mov r4,#0x3
0e9822  mov 0xd4aa,r4
0e9826  movb RL4,#0x2
0e9828  movbz r5,0xf435
0e982c  movb [r5+#0xf4d6],RL4
0e9830  movb RL4,0xf435
0e9834  addb RL4,#0x1
0e9836  andb RL4,#0x1f
0e983a  movb 0xf435,RL4
0e983e  cmpb RL4,0xf434
0e9842  jmpr cc_NE,0x0e9854
0e9844  bset 0xfd96.0x8
0e9846  movb RL5,0xf434
0e984a  addb RL5,#0x1
0e984c  andb RL5,#0x1f
0e9850  movb 0xf434,RL5
0e9854  LAB_0e9854: mov r4,#0x3c
0e9858  mov 0xf7cc,r4
0e985c  jmpr cc_UC,0x0e987e
0e985e  LAB_0e985e: mov r4,0xd4aa
0e9862  cmp r4,#0x2
0e9864  jmpr cc_NE,0x0e987e
0e9866  movb RL4,0xe3b7
0e986a  cmpb RL4,#0x0
0e986c  jmpr cc_NE,0x0e987e
0e986e  mov r4,#0x8
0e9870  mov 0xd4aa,r4
0e9874  calls 0x0e8e9e
0e9878  jmpr cc_UC,0x0e987e
0e987a  LAB_0e987a: mov 0xd4aa,0xff1c
0e987e  LAB_0e987e: add r0,#0x2
0e9880  rets
*/
