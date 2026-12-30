// imm_shutdown_lockout_clr @ 0b5546  (42 bytes)

/* Power-down clear of timed-access lockout flag 0xD7F8.5 and access state when 0xD7DD == 'U' */

void imm_shutdown_lockout_clr(void)

{
  char cVar1;
  byte bVar2;
  ushort uVar3;
  
  cVar1 = v_imm_sec_mode_nvm;
  if (cVar1 == 'U') {
    cVar1 = DAT_00d7dc;
    if ((cVar1 == '\0') && (uVar3 = v_imm_ctrl_flags, (char)((uVar3 & 2) >> 1) == '\x01')) {
      bVar2 = DAT_00d7f8;
      DAT_00d7f8 = bVar2 & 0xdf;
    }
    imm_access_state_clr();
  }
  return;
}


/* ---- disassembly ----
0b5546  movb RL4,0xd7dd
0b554a  cmpb RL4,#0x55
0b554e  jmpr cc_NE,0x0b556e
0b5550  movb RL5,0xd7dc
0b5554  cmpb RL5,#0x0
0b5556  jmpr cc_NE,0x0b556a
0b5558  movb RL3,#0x0
0b555a  bmov r3.0x0,0xfdec.0x1
0b555e  cmpb RL3,#0x1
0b5560  jmpr cc_NE,0x0b556a
0b5562  movb RL3,#0xdf
0b5566  andb 0xd7f8,RL3
0b556a  LAB_0b556a: calls 0x0b558e
0b556e  LAB_0b556e: rets
*/
