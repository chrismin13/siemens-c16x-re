// can2_mode_sm_b @ 09c0c0  (226 bytes)

/* CAN2 upper layer B: state 0xFB72 (0 off, 0x20 on, 0x30 passive). When on it calls the receive
   functions from table 0x934C6 (codes 0x14, 0x15) and sends the CCP answer (0x30 with 0x8C); FD92.9
   = sending of CCP data allowed */

void can2_mode_sm_b(ushort param_1)

{
  char cVar1;
  
  if (DAT_00fb72 == 0) {
    if ((*(char *)((uint3)(param_1 & 0x3fff) + 0x70000) == '\"') &&
       (*(char *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) == 'o')) {
      DAT_00fd92 = DAT_00fd92 | 0x200;
      DAT_00fb72 = 0x20;
      return;
    }
  }
  else if (DAT_00fb72 == 0x20) {
    cVar1 = *(char *)((uint3)(param_1 & 0x3fff) + 0x70000);
    if (cVar1 == '\"') {
      if (*(char *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) == 'n') {
        DAT_00fd92 = DAT_00fd92 & 0xfdff;
        DAT_00fb72 = 0;
        return;
      }
      if (*(char *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) == 'p') {
        DAT_00fd92 = DAT_00fd92 & 0xfdff;
        DAT_00fb72 = 0x30;
        return;
      }
    }
    else {
      if ((cVar1 == '\x15') || (cVar1 == '\x14')) {
        sys_call_far_r4r5();
        return;
      }
      if ((cVar1 == '0') && (*(char *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) == -0x74)) {
        ccp_crm_build();
        can2_drv_api(0xfb60);
        return;
      }
    }
  }
  else if ((DAT_00fb72 == 0x30) && (*(char *)((uint3)(param_1 & 0x3fff) + 0x70000) == '\"')) {
    if (*(char *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) == 'n') {
      DAT_00fb72 = 0;
      return;
    }
    if (*(char *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) == 'o') {
      DAT_00fd92 = DAT_00fd92 | 0x200;
      can2_buf_reset();
      DAT_00fb72 = 0x20;
      return;
    }
  }
  DAT_00cc54 = DAT_00cc54 + '\x01';
  return;
}


/* ---- disassembly ----
09c0c0  mov r13,0xfb72
09c0c4  jmpr cc_EQ,0x09c0d8
09c0c6  caseD_d9: cmp r13,#0x20
09c0ca  jmpr cc_EQ,0x09c0f4
09c0cc  caseD_e9: cmp r13,#0x30
09c0d0  jmpa cc_EQ,0x09c16a
09c0d4  jmpa cc_UC,0x09c19c
09c0d8  LAB_09c0d8: movb RL1,[r12]
09c0da  cmpb RL1,#0x22
09c0de  jmpa cc_NE,0x09c19c
09c0e2  movb RL1,[r12+#0x2]
09c0e6  cmpb RL1,#0x6f
09c0ea  jmpa cc_NE,0x09c19c
09c0ee  bset 0xfd92.0x9
09c0f0  jmpa cc_UC,0x09c192
09c0f4  LAB_09c0f4: movb RL1,[r12]
09c0f6  cmpb RL1,#0x22
09c0fa  jmpr cc_EQ,0x09c112
09c0fc  cmpb RL1,#0x15
09c100  caseD_c9: jmpr cc_EQ,0x09c136
09c102  cmpb RL1,#0x14
09c106  jmpr cc_EQ,0x09c136
09c108  cmpb RL1,#0x30
09c10c  jmpr cc_EQ,0x09c152
09c10e  jmpa cc_UC,0x09c19c
09c112  LAB_09c112: mov r13,r12
09c114  add r13,#0x2
09c116  movb RL1,[r13]
09c118  cmpb RL1,#0x6e
09c11c  jmpr cc_NE,0x09c122
09c11e  bclr 0xfd92.0x9
09c120  jmpr cc_UC,0x09c17e
09c122  LAB_09c122: movb RL1,[r13]
09c124  cmpb RL1,#0x70
09c128  jmpr cc_NE,0x09c19c
09c12a  bclr 0xfd92.0x9
09c12c  mov r12,#0x30
09c130  mov 0xfb72,r12
09c134  rets
09c136  LAB_09c136: movb RL1,[r12+#0x2]
09c13a  movbz r12,RL1
09c13c  mov r13,r12
09c13e  shl r13,#0x2
09c140  sub r13,r12
09c142  shl r13,#0x2
09c144  mov r4,[r13+#0xb4c6]
09c148  mov r5,[r13+#0xb4c8]
09c14c  calls 0x0bfff8
09c150  rets
09c152  LAB_09c152: movb RL1,[r12+#0x2]
09c156  cmpb RL1,#0x8c
09c15a  jmpr cc_NE,0x09c19c
09c15c  calls 0x09c588
09c160  mov r12,#0xfb60
09c164  calls 0x09b834
09c168  rets
09c16a  LAB_09c16a: movb RL1,[r12]
09c16c  cmpb RL1,#0x22
09c170  jmpr cc_NE,0x09c19c
09c172  mov r13,r12
09c174  add r13,#0x2
09c176  movb RL1,[r13]
09c178  cmpb RL1,#0x6e
09c17c  jmpr cc_NE,0x09c184
09c17e  LAB_09c17e: mov 0xfb72,0xff1c
09c182  rets
09c184  LAB_09c184: movb RL1,[r13]
09c186  cmpb RL1,#0x6f
09c18a  jmpr cc_NE,0x09c19c
09c18c  bset 0xfd92.0x9
09c18e  calls 0x09c548
09c192  LAB_09c192: mov r12,#0x20
09c196  mov 0xfb72,r12
09c19a  rets
09c19c  LAB_09c19c: subb 0xcc54,0xff1e
09c1a0  rets
*/
