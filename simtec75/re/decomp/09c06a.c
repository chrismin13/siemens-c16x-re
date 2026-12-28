// can2_mode_sm_a @ 09c06a  (86 bytes)

/* CAN2 upper layer A: state 0xFB70 (0 off, 0x20 on). Mode "o" switches on, "n" off, "p" is accepted
   without effect; anything else lowers 0xCC53 */

void can2_mode_sm_a(ushort param_1)

{
  char cVar1;
  
  if (DAT_00fb70 == 0) {
    if ((*(char *)((uint3)(param_1 & 0x3fff) + 0x70000) == '\"') &&
       (*(char *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) == 'o')) {
      DAT_00fb70 = 0x20;
      return;
    }
  }
  else if ((DAT_00fb70 == 0x20) && (*(char *)((uint3)(param_1 & 0x3fff) + 0x70000) == '\"')) {
    cVar1 = *(char *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000);
    if (cVar1 == 'n') {
      DAT_00fb70 = 0;
      return;
    }
    if (cVar1 == 'p') {
      return;
    }
    if (cVar1 == 'o') {
      return;
    }
  }
  DAT_00cc53 = DAT_00cc53 + '\x01';
  return;
}


/* ---- disassembly ----
09c06a  mov r13,0xfb70
09c06e  jmpr cc_EQ,0x09c078
09c070  cmp r13,#0x20
09c074  jmpr cc_EQ,0x09c094
09c076  jmpr cc_UC,0x09c0ba
09c078  LAB_09c078: movb RL1,[r12]
09c07a  cmpb RL1,#0x22
09c07e  jmpr cc_NE,0x09c0ba
09c080  movb RL1,[r12+#0x2]
09c084  cmpb RL1,#0x6f
09c088  jmpr cc_NE,0x09c0ba
09c08a  mov r12,#0x20
09c08e  mov 0xfb70,r12
09c092  rets
09c094  LAB_09c094: movb RL1,[r12]
09c096  cmpb RL1,#0x22
09c09a  jmpr cc_NE,0x09c0ba
09c09c  movb RL1,[r12+#0x2]
09c0a0  cmpb RL1,#0x6e
09c0a4  jmpr cc_EQ,0x09c0b4
09c0a6  cmpb RL1,#0x70
09c0aa  jmpr cc_EQ,0x09c0be
09c0ac  cmpb RL1,#0x6f
09c0b0  jmpr cc_EQ,0x09c0be
09c0b2  jmpr cc_UC,0x09c0ba
09c0b4  LAB_09c0b4: mov 0xfb70,0xff1c
09c0b8  rets
09c0ba  LAB_09c0ba: subb 0xcc53,0xff1e
09c0be  LAB_09c0be: rets
*/
