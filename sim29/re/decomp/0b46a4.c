// imm_rx_status_handle @ 0b46a4  (108 bytes)

/* Dispatch PATS CAN RX status byte 0xF3DA (0x7F -> state 2 challenge, 0x01 -> pending/retry, 0x00
   -> auth fail) */

void imm_rx_status_handle(void)

{
  char cVar1;
  byte bVar2;
  ushort uVar3;
  
  if (DAT_00f3da == '\x7f') {
    v_imm_state = 2;
    imm_state_challenge_send();
  }
  else if (DAT_00f3da == '\x01') {
    uVar3 = v_imm_ctrl_flags;
    if ((uVar3 & 0x200) != 0) {
      sys_triple8_write(0xe7a9,0xe7aa,0xe7ab,2);
      bVar2 = DAT_00d7f6;
      DAT_00d7f6 = bVar2 & 0xfb;
      uVar3 = v_imm_ctrl_flags;
      v_imm_ctrl_flags = uVar3 | 0x400;
      return;
    }
    cVar1 = v_imm_state;
    if (cVar1 != '\x04') {
      sys_triple8_write(0xe7a9,0xe7aa,0xe7ab,2);
      bVar2 = DAT_00d7f6;
      DAT_00d7f6 = bVar2 | 4;
      uVar3 = v_imm_ctrl_flags;
      v_imm_ctrl_flags = uVar3 | 0x400;
      return;
    }
  }
  else if (DAT_00f3da == '\0') {
    imm_auth_fail_zero();
    return;
  }
  return;
}


/* ---- disassembly ----
0b46a4  movb RL4,0xf3da
0b46a8  cmpb RL4,#0x7f
0b46ac  jmpr cc_EQ,0x0b4704
0b46ae  cmpb RL4,#0x1
0b46b0  jmpr cc_EQ,0x0b46b8
0b46b2  cmpb RL4,#0x0
0b46b4  jmpr cc_EQ,0x0b46fe
0b46b6  jmpr cc_UC,0x0b470e
0b46b8  LAB_0b46b8: jnb 0xfdec.0x9,0x0b46da
0b46bc  mov r12,#0xe7a9
0b46c0  mov r13,#0xe7aa
0b46c4  mov r14,#0xe7ab
0b46c8  mov r15,#0x2
0b46ca  calls 0x09aab2
0b46ce  movb RL4,#0xfb
0b46d2  andb 0xd7f6,RL4
0b46d6  bset 0xfdec.0xa
0b46d8  rets
0b46da  LAB_0b46da: movb RL4,0xd7f4
0b46de  cmpb RL4,#0x4
0b46e0  jmpr cc_EQ,0x0b470e
0b46e2  mov r12,#0xe7a9
0b46e6  mov r13,#0xe7aa
0b46ea  mov r14,#0xe7ab
0b46ee  mov r15,#0x2
0b46f0  calls 0x09aab2
0b46f4  movb RL4,#0x4
0b46f6  orb 0xd7f6,RL4
0b46fa  bset 0xfdec.0xa
0b46fc  rets
0b46fe  LAB_0b46fe: calls 0x0b4680
0b4702  rets
0b4704  LAB_0b4704: movb RL4,#0x2
0b4706  movb 0xd7f4,RL4
0b470a  calls 0x0b5c48
0b470e  LAB_0b470e: rets
*/
