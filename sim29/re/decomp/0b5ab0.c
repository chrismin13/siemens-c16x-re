// imm_shutdown_handler @ 0b5ab0  (30 bytes)

/* Power-down PATS handler (0ddd88): clear reverify flags if state 3 and call 0b5546 */

void imm_shutdown_handler(void)

{
  char cVar1;
  byte bVar2;
  
  cVar1 = v_imm_state;
  if (cVar1 == '\x03') {
    bVar2 = DAT_00d7f7;
    DAT_00d7f7 = bVar2 & 0xfe;
    bVar2 = DAT_00d7f8;
    DAT_00d7f8 = bVar2 & 0xfb;
  }
  imm_shutdown_lockout_clr();
  return;
}


/* ---- disassembly ----
0b5ab0  movb RL4,0xd7f4
0b5ab4  cmpb RL4,#0x3
0b5ab6  jmpr cc_NE,0x0b5ac8
0b5ab8  movb RL5,#0xfe
0b5abc  andb 0xd7f7,RL5
0b5ac0  movb RL3,#0xfb
0b5ac4  andb 0xd7f8,RL3
0b5ac8  LAB_0b5ac8: calls 0x0b5546
0b5acc  rets
*/
