// can2_mode_sm_a @ 0e3c48  (108 bytes)

/* CAN2 upper layer A state machine (state 0xE6D0: 0 off, 0x20 on): code 0x22 mode 'o' on / 'n' off
   / 'p' passive; bad code counts 0xE402 (S75 09c06a) */

void can2_mode_sm_a(ushort param_1)

{
  char cVar1;
  short sVar2;
  
  sVar2 = DAT_00e6d0;
  if (sVar2 == 0) {
    if ((*(char *)((uint3)(param_1 & 0x3fff) + 0xf0000) == '\"') &&
       (*(char *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000) == 'o')) {
      DAT_00e6d0 = 0x20;
      return;
    }
    cVar1 = DAT_00e402;
    DAT_00e402 = cVar1 + '\x01';
    return;
  }
  if (sVar2 == 0x20) {
    if (*(char *)((uint3)(param_1 & 0x3fff) + 0xf0000) != '\"') {
      cVar1 = DAT_00e402;
      DAT_00e402 = cVar1 + '\x01';
      return;
    }
    cVar1 = *(char *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000);
    if (cVar1 == 'n') {
      DAT_00e6d0 = 0;
      return;
    }
    if ((cVar1 != 'p') && (cVar1 != 'o')) {
      cVar1 = DAT_00e402;
      DAT_00e402 = cVar1 + '\x01';
      return;
    }
  }
  else {
    cVar1 = DAT_00e402;
    DAT_00e402 = cVar1 + '\x01';
  }
  return;
}


/* ---- disassembly ----
0e3c48  mov r4,0xe6d0
0e3c4c  cmp r4,#0x0
0e3c4e  jmpr cc_EQ,0x0e3c58
0e3c50  cmp r4,#0x20
0e3c54  jmpr cc_EQ,0x0e3c7a
0e3c56  jmpr cc_UC,0x0e3cae
0e3c58  LAB_0e3c58: movb RL4,[r12]
0e3c5a  cmpb RL4,#0x22
0e3c5e  jmpr cc_NE,0x0e3c74
0e3c60  movb RL4,[r12+#0x2]
0e3c64  cmpb RL4,#0x6f
0e3c68  jmpr cc_NE,0x0e3c74
0e3c6a  mov r4,#0x20
0e3c6e  mov 0xe6d0,r4
0e3c72  rets
0e3c74  LAB_0e3c74: subb 0xe402,0xff1e
0e3c78  rets
0e3c7a  LAB_0e3c7a: movb RL4,[r12]
0e3c7c  cmpb RL4,#0x22
0e3c80  jmpr cc_EQ,0x0e3c84
0e3c82  jmpr cc_UC,0x0e3ca8
0e3c84  LAB_0e3c84: movb RL4,[r12+#0x2]
0e3c88  cmpb RL4,#0x6e
0e3c8c  jmpr cc_EQ,0x0e3c9c
0e3c8e  cmpb RL4,#0x70
0e3c92  jmpr cc_EQ,0x0e3cb2
0e3c94  cmpb RL4,#0x6f
0e3c98  jmpr cc_EQ,0x0e3cb2
0e3c9a  jmpr cc_UC,0x0e3ca2
0e3c9c  LAB_0e3c9c: mov 0xe6d0,0xff1c
0e3ca0  rets
0e3ca2  LAB_0e3ca2: subb 0xe402,0xff1e
0e3ca6  rets
0e3ca8  LAB_0e3ca8: subb 0xe402,0xff1e
0e3cac  rets
0e3cae  LAB_0e3cae: subb 0xe402,0xff1e
0e3cb2  LAB_0e3cb2: rets
*/
